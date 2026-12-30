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
__attribute__((noinline)) void fn_00980050(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84fdcu;  /* 00980050 MOV EAX,0xa84fdc */
    c->eip = 0x980055u; recomp_jump(c, 0x96059du); return;  /* 00980055 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980073(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85008u;  /* 00980073 MOV EAX,0xa85008 */
    c->eip = 0x980078u; recomp_jump(c, 0x96059du); return;  /* 00980078 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980096(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85034u;  /* 00980096 MOV EAX,0xa85034 */
    c->eip = 0x98009bu; recomp_jump(c, 0x96059du); return;  /* 0098009b JMP 0x96059d */
}
__attribute__((noinline)) void fn_009800a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85058u;  /* 009800a8 MOV EAX,0xa85058 */
    c->eip = 0x9800adu; recomp_jump(c, 0x96059du); return;  /* 009800ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009800cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8507cu;  /* 009800cb MOV EAX,0xa8507c */
    c->eip = 0x9800d0u; recomp_jump(c, 0x96059du); return;  /* 009800d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009800eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa850a0u;  /* 009800eb MOV EAX,0xa850a0 */
    c->eip = 0x9800f0u; recomp_jump(c, 0x96059du); return;  /* 009800f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980181(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8511cu;  /* 00980181 MOV EAX,0xa8511c */
    c->eip = 0x980186u; recomp_jump(c, 0x96059du); return;  /* 00980186 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098019b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85140u;  /* 0098019b MOV EAX,0xa85140 */
    c->eip = 0x9801a0u; recomp_jump(c, 0x96059du); return;  /* 009801a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098020e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8518cu;  /* 0098020e MOV EAX,0xa8518c */
    c->eip = 0x980213u; recomp_jump(c, 0x96059du); return;  /* 00980213 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980228(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa851b0u;  /* 00980228 MOV EAX,0xa851b0 */
    c->eip = 0x98022du; recomp_jump(c, 0x96059du); return;  /* 0098022d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098028a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85204u;  /* 0098028a MOV EAX,0xa85204 */
    c->eip = 0x98028fu; recomp_jump(c, 0x96059du); return;  /* 0098028f JMP 0x96059d */
}
__attribute__((noinline)) void fn_009802b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85230u;  /* 009802b6 MOV EAX,0xa85230 */
    c->eip = 0x9802bbu; recomp_jump(c, 0x96059du); return;  /* 009802bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009802ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85264u;  /* 009802ec MOV EAX,0xa85264 */
    c->eip = 0x9802f1u; recomp_jump(c, 0x96059du); return;  /* 009802f1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098031b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85298u;  /* 0098031b MOV EAX,0xa85298 */
    c->eip = 0x980320u; recomp_jump(c, 0x96059du); return;  /* 00980320 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980349(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa852c4u;  /* 00980349 MOV EAX,0xa852c4 */
    c->eip = 0x98034eu; recomp_jump(c, 0x96059du); return;  /* 0098034e JMP 0x96059d */
}
__attribute__((noinline)) void fn_009803b5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85320u;  /* 009803b5 MOV EAX,0xa85320 */
    c->eip = 0x9803bau; recomp_jump(c, 0x96059du); return;  /* 009803ba JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098041e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8537cu;  /* 0098041e MOV EAX,0xa8537c */
    c->eip = 0x980423u; recomp_jump(c, 0x96059du); return;  /* 00980423 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098043b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa853a0u;  /* 0098043b MOV EAX,0xa853a0 */
    c->eip = 0x980440u; recomp_jump(c, 0x96059du); return;  /* 00980440 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098045b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa853c4u;  /* 0098045b MOV EAX,0xa853c4 */
    c->eip = 0x980460u; recomp_jump(c, 0x96059du); return;  /* 00980460 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009804f3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85430u;  /* 009804f3 MOV EAX,0xa85430 */
    c->eip = 0x9804f8u; recomp_jump(c, 0x96059du); return;  /* 009804f8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098052f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8546cu;  /* 0098052f MOV EAX,0xa8546c */
    c->eip = 0x980534u; recomp_jump(c, 0x96059du); return;  /* 00980534 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980569(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa854a8u;  /* 00980569 MOV EAX,0xa854a8 */
    c->eip = 0x98056eu; recomp_jump(c, 0x96059du); return;  /* 0098056e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098061f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85524u;  /* 0098061f MOV EAX,0xa85524 */
    c->eip = 0x980624u; recomp_jump(c, 0x96059du); return;  /* 00980624 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098067a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85578u;  /* 0098067a MOV EAX,0xa85578 */
    c->eip = 0x98067fu; recomp_jump(c, 0x96059du); return;  /* 0098067f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098069b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8559cu;  /* 0098069b MOV EAX,0xa8559c */
    c->eip = 0x9806a0u; recomp_jump(c, 0x96059du); return;  /* 009806a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009806b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa855c0u;  /* 009806b8 MOV EAX,0xa855c0 */
    c->eip = 0x9806bdu; recomp_jump(c, 0x96059du); return;  /* 009806bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009806d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa855e4u;  /* 009806d8 MOV EAX,0xa855e4 */
    c->eip = 0x9806ddu; recomp_jump(c, 0x96059du); return;  /* 009806dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009806f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85608u;  /* 009806f8 MOV EAX,0xa85608 */
    c->eip = 0x9806fdu; recomp_jump(c, 0x96059du); return;  /* 009806fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980734(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8563cu;  /* 00980734 MOV EAX,0xa8563c */
    c->eip = 0x980739u; recomp_jump(c, 0x96059du); return;  /* 00980739 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980748(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85660u;  /* 00980748 MOV EAX,0xa85660 */
    c->eip = 0x98074du; recomp_jump(c, 0x96059du); return;  /* 0098074d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009807c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa856c4u;  /* 009807c6 MOV EAX,0xa856c4 */
    c->eip = 0x9807cbu; recomp_jump(c, 0x96059du); return;  /* 009807cb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009807d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa856e8u;  /* 009807d8 MOV EAX,0xa856e8 */
    c->eip = 0x9807ddu; recomp_jump(c, 0x96059du); return;  /* 009807dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009807fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8570cu;  /* 009807fb MOV EAX,0xa8570c */
    c->eip = 0x980800u; recomp_jump(c, 0x96059du); return;  /* 00980800 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980893(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85778u;  /* 00980893 MOV EAX,0xa85778 */
    c->eip = 0x980898u; recomp_jump(c, 0x96059du); return;  /* 00980898 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009808ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8579cu;  /* 009808ab MOV EAX,0xa8579c */
    c->eip = 0x9808b0u; recomp_jump(c, 0x96059du); return;  /* 009808b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009808c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa857c0u;  /* 009808c8 MOV EAX,0xa857c0 */
    c->eip = 0x9808cdu; recomp_jump(c, 0x96059du); return;  /* 009808cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009808e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa857e4u;  /* 009808e8 MOV EAX,0xa857e4 */
    c->eip = 0x9808edu; recomp_jump(c, 0x96059du); return;  /* 009808ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980916(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85810u;  /* 00980916 MOV EAX,0xa85810 */
    c->eip = 0x98091bu; recomp_jump(c, 0x96059du); return;  /* 0098091b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098094c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8585cu;  /* 0098094c MOV EAX,0xa8585c */
    c->eip = 0x980951u; recomp_jump(c, 0x96059du); return;  /* 00980951 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980983(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa858c0u;  /* 00980983 MOV EAX,0xa858c0 */
    c->eip = 0x980988u; recomp_jump(c, 0x96059du); return;  /* 00980988 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009809b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa858fcu;  /* 009809b6 MOV EAX,0xa858fc */
    c->eip = 0x9809bbu; recomp_jump(c, 0x96059du); return;  /* 009809bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009809de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85930u;  /* 009809de MOV EAX,0xa85930 */
    c->eip = 0x9809e3u; recomp_jump(c, 0x96059du); return;  /* 009809e3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009809f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85954u;  /* 009809f8 MOV EAX,0xa85954 */
    c->eip = 0x9809fdu; recomp_jump(c, 0x96059du); return;  /* 009809fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980a1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85978u;  /* 00980a1b MOV EAX,0xa85978 */
    c->eip = 0x980a20u; recomp_jump(c, 0x96059du); return;  /* 00980a20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980a46(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa859a4u;  /* 00980a46 MOV EAX,0xa859a4 */
    c->eip = 0x980a4bu; recomp_jump(c, 0x96059du); return;  /* 00980a4b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980a68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa859d8u;  /* 00980a68 MOV EAX,0xa859d8 */
    c->eip = 0x980a6du; recomp_jump(c, 0x96059du); return;  /* 00980a6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980a93(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85a04u;  /* 00980a93 MOV EAX,0xa85a04 */
    c->eip = 0x980a98u; recomp_jump(c, 0x96059du); return;  /* 00980a98 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980aa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85a28u;  /* 00980aa8 MOV EAX,0xa85a28 */
    c->eip = 0x980aadu; recomp_jump(c, 0x96059du); return;  /* 00980aad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980acb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85a4cu;  /* 00980acb MOV EAX,0xa85a4c */
    c->eip = 0x980ad0u; recomp_jump(c, 0x96059du); return;  /* 00980ad0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980aeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85a70u;  /* 00980aeb MOV EAX,0xa85a70 */
    c->eip = 0x980af0u; recomp_jump(c, 0x96059du); return;  /* 00980af0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980b0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85a94u;  /* 00980b0b MOV EAX,0xa85a94 */
    c->eip = 0x980b10u; recomp_jump(c, 0x96059du); return;  /* 00980b10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980b28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85ab8u;  /* 00980b28 MOV EAX,0xa85ab8 */
    c->eip = 0x980b2du; recomp_jump(c, 0x96059du); return;  /* 00980b2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980b4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85adcu;  /* 00980b4b MOV EAX,0xa85adc */
    c->eip = 0x980b50u; recomp_jump(c, 0x96059du); return;  /* 00980b50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980b68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85b00u;  /* 00980b68 MOV EAX,0xa85b00 */
    c->eip = 0x980b6du; recomp_jump(c, 0x96059du); return;  /* 00980b6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980bb7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85b44u;  /* 00980bb7 MOV EAX,0xa85b44 */
    c->eip = 0x980bbcu; recomp_jump(c, 0x96059du); return;  /* 00980bbc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980bf7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85b78u;  /* 00980bf7 MOV EAX,0xa85b78 */
    c->eip = 0x980bfcu; recomp_jump(c, 0x96059du); return;  /* 00980bfc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980c48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85bb4u;  /* 00980c48 MOV EAX,0xa85bb4 */
    c->eip = 0x980c4du; recomp_jump(c, 0x96059du); return;  /* 00980c4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980c98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85bf0u;  /* 00980c98 MOV EAX,0xa85bf0 */
    c->eip = 0x980c9du; recomp_jump(c, 0x96059du); return;  /* 00980c9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980cd9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85c2cu;  /* 00980cd9 MOV EAX,0xa85c2c */
    c->eip = 0x980cdeu; recomp_jump(c, 0x96059du); return;  /* 00980cde JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980cf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85c7cu;  /* 00980cf8 MOV EAX,0xa85c7c */
    c->eip = 0x980cfdu; recomp_jump(c, 0x96059du); return;  /* 00980cfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980d23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85c58u;  /* 00980d23 MOV EAX,0xa85c58 */
    c->eip = 0x980d28u; recomp_jump(c, 0x96059du); return;  /* 00980d28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980d43(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85ca8u;  /* 00980d43 MOV EAX,0xa85ca8 */
    c->eip = 0x980d48u; recomp_jump(c, 0x96059du); return;  /* 00980d48 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980d58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85cccu;  /* 00980d58 MOV EAX,0xa85ccc */
    c->eip = 0x980d5du; recomp_jump(c, 0x96059du); return;  /* 00980d5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980d83(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85cf8u;  /* 00980d83 MOV EAX,0xa85cf8 */
    c->eip = 0x980d88u; recomp_jump(c, 0x96059du); return;  /* 00980d88 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980da6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85d24u;  /* 00980da6 MOV EAX,0xa85d24 */
    c->eip = 0x980dabu; recomp_jump(c, 0x96059du); return;  /* 00980dab JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980dd4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85d50u;  /* 00980dd4 MOV EAX,0xa85d50 */
    c->eip = 0x980dd9u; recomp_jump(c, 0x96059du); return;  /* 00980dd9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980df3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85d7cu;  /* 00980df3 MOV EAX,0xa85d7c */
    c->eip = 0x980df8u; recomp_jump(c, 0x96059du); return;  /* 00980df8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980e08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85da0u;  /* 00980e08 MOV EAX,0xa85da0 */
    c->eip = 0x980e0du; recomp_jump(c, 0x96059du); return;  /* 00980e0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980e2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85dc4u;  /* 00980e2b MOV EAX,0xa85dc4 */
    c->eip = 0x980e30u; recomp_jump(c, 0x96059du); return;  /* 00980e30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980e6c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85df8u;  /* 00980e6c MOV EAX,0xa85df8 */
    c->eip = 0x980e71u; recomp_jump(c, 0x96059du); return;  /* 00980e71 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980e88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85e1cu;  /* 00980e88 MOV EAX,0xa85e1c */
    c->eip = 0x980e8du; recomp_jump(c, 0x96059du); return;  /* 00980e8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980f0d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85e78u;  /* 00980f0d MOV EAX,0xa85e78 */
    c->eip = 0x980f12u; recomp_jump(c, 0x96059du); return;  /* 00980f12 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980f41(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85eacu;  /* 00980f41 MOV EAX,0xa85eac */
    c->eip = 0x980f46u; recomp_jump(c, 0x96059du); return;  /* 00980f46 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980f97(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85f00u;  /* 00980f97 MOV EAX,0xa85f00 */
    c->eip = 0x980f9cu; recomp_jump(c, 0x96059du); return;  /* 00980f9c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980fcc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85f2cu;  /* 00980fcc MOV EAX,0xa85f2c */
    c->eip = 0x980fd1u; recomp_jump(c, 0x96059du); return;  /* 00980fd1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00980fe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85f50u;  /* 00980fe8 MOV EAX,0xa85f50 */
    c->eip = 0x980fedu; recomp_jump(c, 0x96059du); return;  /* 00980fed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981008(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85f74u;  /* 00981008 MOV EAX,0xa85f74 */
    c->eip = 0x98100du; recomp_jump(c, 0x96059du); return;  /* 0098100d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981028(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85f98u;  /* 00981028 MOV EAX,0xa85f98 */
    c->eip = 0x98102du; recomp_jump(c, 0x96059du); return;  /* 0098102d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981048(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85fbcu;  /* 00981048 MOV EAX,0xa85fbc */
    c->eip = 0x98104du; recomp_jump(c, 0x96059du); return;  /* 0098104d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981076(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa85fe0u;  /* 00981076 MOV EAX,0xa85fe0 */
    c->eip = 0x98107bu; recomp_jump(c, 0x96059du); return;  /* 0098107b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098108b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86004u;  /* 0098108b MOV EAX,0xa86004 */
    c->eip = 0x981090u; recomp_jump(c, 0x96059du); return;  /* 00981090 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009810d7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86048u;  /* 009810d7 MOV EAX,0xa86048 */
    c->eip = 0x9810dcu; recomp_jump(c, 0x96059du); return;  /* 009810dc JMP 0x96059d */
}
__attribute__((noinline)) void fn_009810f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8606cu;  /* 009810f8 MOV EAX,0xa8606c */
    c->eip = 0x9810fdu; recomp_jump(c, 0x96059du); return;  /* 009810fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981118(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86090u;  /* 00981118 MOV EAX,0xa86090 */
    c->eip = 0x98111du; recomp_jump(c, 0x96059du); return;  /* 0098111d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981138(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa860b4u;  /* 00981138 MOV EAX,0xa860b4 */
    c->eip = 0x98113du; recomp_jump(c, 0x96059du); return;  /* 0098113d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098117a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86104u;  /* 0098117a MOV EAX,0xa86104 */
    c->eip = 0x98117fu; recomp_jump(c, 0x96059du); return;  /* 0098117f JMP 0x96059d */
}
__attribute__((noinline)) void fn_009811b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86140u;  /* 009811b6 MOV EAX,0xa86140 */
    c->eip = 0x9811bbu; recomp_jump(c, 0x96059du); return;  /* 009811bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009811cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86164u;  /* 009811cb MOV EAX,0xa86164 */
    c->eip = 0x9811d0u; recomp_jump(c, 0x96059du); return;  /* 009811d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009811eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa860d8u;  /* 009811eb MOV EAX,0xa860d8 */
    c->eip = 0x9811f0u; recomp_jump(c, 0x96059du); return;  /* 009811f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981210(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86190u;  /* 00981210 MOV EAX,0xa86190 */
    c->eip = 0x981215u; recomp_jump(c, 0x96059du); return;  /* 00981215 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098124e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa861d4u;  /* 0098124e MOV EAX,0xa861d4 */
    c->eip = 0x981253u; recomp_jump(c, 0x96059du); return;  /* 00981253 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098128c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86210u;  /* 0098128c MOV EAX,0xa86210 */
    c->eip = 0x981291u; recomp_jump(c, 0x96059du); return;  /* 00981291 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009812b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8623cu;  /* 009812b0 MOV EAX,0xa8623c */
    c->eip = 0x9812b5u; recomp_jump(c, 0x96059du); return;  /* 009812b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009812d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86268u;  /* 009812d6 MOV EAX,0xa86268 */
    c->eip = 0x9812dbu; recomp_jump(c, 0x96059du); return;  /* 009812db JMP 0x96059d */
}
__attribute__((noinline)) void fn_009812f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86294u;  /* 009812f0 MOV EAX,0xa86294 */
    c->eip = 0x9812f5u; recomp_jump(c, 0x96059du); return;  /* 009812f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098130b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa862b8u;  /* 0098130b MOV EAX,0xa862b8 */
    c->eip = 0x981310u; recomp_jump(c, 0x96059du); return;  /* 00981310 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981330(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa862e4u;  /* 00981330 MOV EAX,0xa862e4 */
    c->eip = 0x981335u; recomp_jump(c, 0x96059du); return;  /* 00981335 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009813aa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86358u;  /* 009813aa MOV EAX,0xa86358 */
    c->eip = 0x9813afu; recomp_jump(c, 0x96059du); return;  /* 009813af JMP 0x96059d */
}
__attribute__((noinline)) void fn_009813c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8637cu;  /* 009813c8 MOV EAX,0xa8637c */
    c->eip = 0x9813cdu; recomp_jump(c, 0x96059du); return;  /* 009813cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009813f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa863a8u;  /* 009813f0 MOV EAX,0xa863a8 */
    c->eip = 0x9813f5u; recomp_jump(c, 0x96059du); return;  /* 009813f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981408(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa863ccu;  /* 00981408 MOV EAX,0xa863cc */
    c->eip = 0x98140du; recomp_jump(c, 0x96059du); return;  /* 0098140d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981428(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa863f0u;  /* 00981428 MOV EAX,0xa863f0 */
    c->eip = 0x98142du; recomp_jump(c, 0x96059du); return;  /* 0098142d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981456(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8641cu;  /* 00981456 MOV EAX,0xa8641c */
    c->eip = 0x98145bu; recomp_jump(c, 0x96059du); return;  /* 0098145b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981468(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86440u;  /* 00981468 MOV EAX,0xa86440 */
    c->eip = 0x98146du; recomp_jump(c, 0x96059du); return;  /* 0098146d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981488(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86464u;  /* 00981488 MOV EAX,0xa86464 */
    c->eip = 0x98148du; recomp_jump(c, 0x96059du); return;  /* 0098148d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009814cc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa864a0u;  /* 009814cc MOV EAX,0xa864a0 */
    c->eip = 0x9814d1u; recomp_jump(c, 0x96059du); return;  /* 009814d1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009814e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa864c4u;  /* 009814e8 MOV EAX,0xa864c4 */
    c->eip = 0x9814edu; recomp_jump(c, 0x96059du); return;  /* 009814ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981508(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa864e8u;  /* 00981508 MOV EAX,0xa864e8 */
    c->eip = 0x98150du; recomp_jump(c, 0x96059du); return;  /* 0098150d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981578(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86544u;  /* 00981578 MOV EAX,0xa86544 */
    c->eip = 0x98157du; recomp_jump(c, 0x96059du); return;  /* 0098157d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981598(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86568u;  /* 00981598 MOV EAX,0xa86568 */
    c->eip = 0x98159du; recomp_jump(c, 0x96059du); return;  /* 0098159d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009815c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86594u;  /* 009815c3 MOV EAX,0xa86594 */
    c->eip = 0x9815c8u; recomp_jump(c, 0x96059du); return;  /* 009815c8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981604(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa865d8u;  /* 00981604 MOV EAX,0xa865d8 */
    c->eip = 0x981609u; recomp_jump(c, 0x96059du); return;  /* 00981609 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981639(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86614u;  /* 00981639 MOV EAX,0xa86614 */
    c->eip = 0x98163eu; recomp_jump(c, 0x96059du); return;  /* 0098163e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098165b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86638u;  /* 0098165b MOV EAX,0xa86638 */
    c->eip = 0x981660u; recomp_jump(c, 0x96059du); return;  /* 00981660 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098167b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8665cu;  /* 0098167b MOV EAX,0xa8665c */
    c->eip = 0x981680u; recomp_jump(c, 0x96059du); return;  /* 00981680 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009816ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86690u;  /* 009816ae MOV EAX,0xa86690 */
    c->eip = 0x9816b3u; recomp_jump(c, 0x96059du); return;  /* 009816b3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009816d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa866ccu;  /* 009816d6 MOV EAX,0xa866cc */
    c->eip = 0x9816dbu; recomp_jump(c, 0x96059du); return;  /* 009816db JMP 0x96059d */
}
__attribute__((noinline)) void fn_009816e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa866f0u;  /* 009816e8 MOV EAX,0xa866f0 */
    c->eip = 0x9816edu; recomp_jump(c, 0x96059du); return;  /* 009816ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981708(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86714u;  /* 00981708 MOV EAX,0xa86714 */
    c->eip = 0x98170du; recomp_jump(c, 0x96059du); return;  /* 0098170d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981728(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86738u;  /* 00981728 MOV EAX,0xa86738 */
    c->eip = 0x98172du; recomp_jump(c, 0x96059du); return;  /* 0098172d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098175b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8676cu;  /* 0098175b MOV EAX,0xa8676c */
    c->eip = 0x981760u; recomp_jump(c, 0x96059du); return;  /* 00981760 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098177b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86790u;  /* 0098177b MOV EAX,0xa86790 */
    c->eip = 0x981780u; recomp_jump(c, 0x96059du); return;  /* 00981780 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981798(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa867d8u;  /* 00981798 MOV EAX,0xa867d8 */
    c->eip = 0x98179du; recomp_jump(c, 0x96059du); return;  /* 0098179d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009817d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86814u;  /* 009817d6 MOV EAX,0xa86814 */
    c->eip = 0x9817dbu; recomp_jump(c, 0x96059du); return;  /* 009817db JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981801(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86840u;  /* 00981801 MOV EAX,0xa86840 */
    c->eip = 0x981806u; recomp_jump(c, 0x96059du); return;  /* 00981806 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981826(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8686cu;  /* 00981826 MOV EAX,0xa8686c */
    c->eip = 0x98182bu; recomp_jump(c, 0x96059du); return;  /* 0098182b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098183b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa867b4u;  /* 0098183b MOV EAX,0xa867b4 */
    c->eip = 0x981840u; recomp_jump(c, 0x96059du); return;  /* 00981840 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981866(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86898u;  /* 00981866 MOV EAX,0xa86898 */
    c->eip = 0x98186bu; recomp_jump(c, 0x96059du); return;  /* 0098186b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981878(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa868bcu;  /* 00981878 MOV EAX,0xa868bc */
    c->eip = 0x98187du; recomp_jump(c, 0x96059du); return;  /* 0098187d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009818e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86910u;  /* 009818e0 MOV EAX,0xa86910 */
    c->eip = 0x9818e5u; recomp_jump(c, 0x96059du); return;  /* 009818e5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009818f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86934u;  /* 009818f8 MOV EAX,0xa86934 */
    c->eip = 0x9818fdu; recomp_jump(c, 0x96059du); return;  /* 009818fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981923(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86960u;  /* 00981923 MOV EAX,0xa86960 */
    c->eip = 0x981928u; recomp_jump(c, 0x96059du); return;  /* 00981928 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981938(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86984u;  /* 00981938 MOV EAX,0xa86984 */
    c->eip = 0x98193du; recomp_jump(c, 0x96059du); return;  /* 0098193d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098195b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa869a8u;  /* 0098195b MOV EAX,0xa869a8 */
    c->eip = 0x981960u; recomp_jump(c, 0x96059du); return;  /* 00981960 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981980(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa869d4u;  /* 00981980 MOV EAX,0xa869d4 */
    c->eip = 0x981985u; recomp_jump(c, 0x96059du); return;  /* 00981985 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981b95(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86b68u;  /* 00981b95 MOV EAX,0xa86b68 */
    c->eip = 0x981b9au; recomp_jump(c, 0x96059du); return;  /* 00981b9a JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981ba8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86b8cu;  /* 00981ba8 MOV EAX,0xa86b8c */
    c->eip = 0x981badu; recomp_jump(c, 0x96059du); return;  /* 00981bad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981bc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86bd4u;  /* 00981bc8 MOV EAX,0xa86bd4 */
    c->eip = 0x981bcdu; recomp_jump(c, 0x96059du); return;  /* 00981bcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981be8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86bf8u;  /* 00981be8 MOV EAX,0xa86bf8 */
    c->eip = 0x981bedu; recomp_jump(c, 0x96059du); return;  /* 00981bed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981c13(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86c48u;  /* 00981c13 MOV EAX,0xa86c48 */
    c->eip = 0x981c18u; recomp_jump(c, 0x96059du); return;  /* 00981c18 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981c33(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86c74u;  /* 00981c33 MOV EAX,0xa86c74 */
    c->eip = 0x981c38u; recomp_jump(c, 0x96059du); return;  /* 00981c38 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981c48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86c98u;  /* 00981c48 MOV EAX,0xa86c98 */
    c->eip = 0x981c4du; recomp_jump(c, 0x96059du); return;  /* 00981c4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981c76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86cc4u;  /* 00981c76 MOV EAX,0xa86cc4 */
    c->eip = 0x981c7bu; recomp_jump(c, 0x96059du); return;  /* 00981c7b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981c8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86bb0u;  /* 00981c8b MOV EAX,0xa86bb0 */
    c->eip = 0x981c90u; recomp_jump(c, 0x96059du); return;  /* 00981c90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981ca8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86ce8u;  /* 00981ca8 MOV EAX,0xa86ce8 */
    c->eip = 0x981cadu; recomp_jump(c, 0x96059du); return;  /* 00981cad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981ccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86c1cu;  /* 00981ccb MOV EAX,0xa86c1c */
    c->eip = 0x981cd0u; recomp_jump(c, 0x96059du); return;  /* 00981cd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981d0c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86d24u;  /* 00981d0c MOV EAX,0xa86d24 */
    c->eip = 0x981d11u; recomp_jump(c, 0x96059du); return;  /* 00981d11 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981d48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86d8cu;  /* 00981d48 MOV EAX,0xa86d8c */
    c->eip = 0x981d4du; recomp_jump(c, 0x96059du); return;  /* 00981d4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981d6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86db0u;  /* 00981d6b MOV EAX,0xa86db0 */
    c->eip = 0x981d70u; recomp_jump(c, 0x96059du); return;  /* 00981d70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981db1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86df4u;  /* 00981db1 MOV EAX,0xa86df4 */
    c->eip = 0x981db6u; recomp_jump(c, 0x96059du); return;  /* 00981db6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981dce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86e18u;  /* 00981dce MOV EAX,0xa86e18 */
    c->eip = 0x981dd3u; recomp_jump(c, 0x96059du); return;  /* 00981dd3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981de8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86e3cu;  /* 00981de8 MOV EAX,0xa86e3c */
    c->eip = 0x981dedu; recomp_jump(c, 0x96059du); return;  /* 00981ded JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981e0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86d48u;  /* 00981e0b MOV EAX,0xa86d48 */
    c->eip = 0x981e10u; recomp_jump(c, 0x96059du); return;  /* 00981e10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981e28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86e60u;  /* 00981e28 MOV EAX,0xa86e60 */
    c->eip = 0x981e2du; recomp_jump(c, 0x96059du); return;  /* 00981e2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981e5e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86e94u;  /* 00981e5e MOV EAX,0xa86e94 */
    c->eip = 0x981e63u; recomp_jump(c, 0x96059du); return;  /* 00981e63 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981e83(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86ec0u;  /* 00981e83 MOV EAX,0xa86ec0 */
    c->eip = 0x981e88u; recomp_jump(c, 0x96059du); return;  /* 00981e88 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981ea6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86eecu;  /* 00981ea6 MOV EAX,0xa86eec */
    c->eip = 0x981eabu; recomp_jump(c, 0x96059du); return;  /* 00981eab JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981eb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86f10u;  /* 00981eb8 MOV EAX,0xa86f10 */
    c->eip = 0x981ebdu; recomp_jump(c, 0x96059du); return;  /* 00981ebd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981ed8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86f34u;  /* 00981ed8 MOV EAX,0xa86f34 */
    c->eip = 0x981eddu; recomp_jump(c, 0x96059du); return;  /* 00981edd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981f3a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86f88u;  /* 00981f3a MOV EAX,0xa86f88 */
    c->eip = 0x981f3fu; recomp_jump(c, 0x96059du); return;  /* 00981f3f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981f8a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86fc4u;  /* 00981f8a MOV EAX,0xa86fc4 */
    c->eip = 0x981f8fu; recomp_jump(c, 0x96059du); return;  /* 00981f8f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981fa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa86fe8u;  /* 00981fa8 MOV EAX,0xa86fe8 */
    c->eip = 0x981fadu; recomp_jump(c, 0x96059du); return;  /* 00981fad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00981ff7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8702cu;  /* 00981ff7 MOV EAX,0xa8702c */
    c->eip = 0x981ffcu; recomp_jump(c, 0x96059du); return;  /* 00981ffc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982055(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87078u;  /* 00982055 MOV EAX,0xa87078 */
    c->eip = 0x98205au; recomp_jump(c, 0x96059du); return;  /* 0098205a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098208c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa870b4u;  /* 0098208c MOV EAX,0xa870b4 */
    c->eip = 0x982091u; recomp_jump(c, 0x96059du); return;  /* 00982091 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009820be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa870e8u;  /* 009820be MOV EAX,0xa870e8 */
    c->eip = 0x9820c3u; recomp_jump(c, 0x96059du); return;  /* 009820c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009820d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8710cu;  /* 009820d8 MOV EAX,0xa8710c */
    c->eip = 0x9820ddu; recomp_jump(c, 0x96059du); return;  /* 009820dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982106(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87138u;  /* 00982106 MOV EAX,0xa87138 */
    c->eip = 0x98210bu; recomp_jump(c, 0x96059du); return;  /* 0098210b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982189(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa871acu;  /* 00982189 MOV EAX,0xa871ac */
    c->eip = 0x98218eu; recomp_jump(c, 0x96059du); return;  /* 0098218e JMP 0x96059d */
}
__attribute__((noinline)) void fn_009821ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa871d0u;  /* 009821ab MOV EAX,0xa871d0 */
    c->eip = 0x9821b0u; recomp_jump(c, 0x96059du); return;  /* 009821b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009821c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa871f4u;  /* 009821c8 MOV EAX,0xa871f4 */
    c->eip = 0x9821cdu; recomp_jump(c, 0x96059du); return;  /* 009821cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982201(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87228u;  /* 00982201 MOV EAX,0xa87228 */
    c->eip = 0x982206u; recomp_jump(c, 0x96059du); return;  /* 00982206 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982218(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8724cu;  /* 00982218 MOV EAX,0xa8724c */
    c->eip = 0x98221du; recomp_jump(c, 0x96059du); return;  /* 0098221d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982238(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87270u;  /* 00982238 MOV EAX,0xa87270 */
    c->eip = 0x98223du; recomp_jump(c, 0x96059du); return;  /* 0098223d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982263(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8729cu;  /* 00982263 MOV EAX,0xa8729c */
    c->eip = 0x982268u; recomp_jump(c, 0x96059du); return;  /* 00982268 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982278(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa872c0u;  /* 00982278 MOV EAX,0xa872c0 */
    c->eip = 0x98227du; recomp_jump(c, 0x96059du); return;  /* 0098227d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982298(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa872e4u;  /* 00982298 MOV EAX,0xa872e4 */
    c->eip = 0x98229du; recomp_jump(c, 0x96059du); return;  /* 0098229d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009822c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87310u;  /* 009822c6 MOV EAX,0xa87310 */
    c->eip = 0x9822cbu; recomp_jump(c, 0x96059du); return;  /* 009822cb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009822db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87334u;  /* 009822db MOV EAX,0xa87334 */
    c->eip = 0x9822e0u; recomp_jump(c, 0x96059du); return;  /* 009822e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009822fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87358u;  /* 009822fb MOV EAX,0xa87358 */
    c->eip = 0x982300u; recomp_jump(c, 0x96059du); return;  /* 00982300 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982318(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8737cu;  /* 00982318 MOV EAX,0xa8737c */
    c->eip = 0x98231du; recomp_jump(c, 0x96059du); return;  /* 0098231d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa873a0u;  /* 00982338 MOV EAX,0xa873a0 */
    c->eip = 0x98233du; recomp_jump(c, 0x96059du); return;  /* 0098233d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982358(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa873c4u;  /* 00982358 MOV EAX,0xa873c4 */
    c->eip = 0x98235du; recomp_jump(c, 0x96059du); return;  /* 0098235d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009823af(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87410u;  /* 009823af MOV EAX,0xa87410 */
    c->eip = 0x9823b4u; recomp_jump(c, 0x96059du); return;  /* 009823b4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009823f2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8744cu;  /* 009823f2 MOV EAX,0xa8744c */
    c->eip = 0x9823f7u; recomp_jump(c, 0x96059du); return;  /* 009823f7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982416(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87478u;  /* 00982416 MOV EAX,0xa87478 */
    c->eip = 0x98241bu; recomp_jump(c, 0x96059du); return;  /* 0098241b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982430(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa874a4u;  /* 00982430 MOV EAX,0xa874a4 */
    c->eip = 0x982435u; recomp_jump(c, 0x96059du); return;  /* 00982435 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098246f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa874e0u;  /* 0098246f MOV EAX,0xa874e0 */
    c->eip = 0x982474u; recomp_jump(c, 0x96059du); return;  /* 00982474 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098249e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87514u;  /* 0098249e MOV EAX,0xa87514 */
    c->eip = 0x9824a3u; recomp_jump(c, 0x96059du); return;  /* 009824a3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009824b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87538u;  /* 009824b8 MOV EAX,0xa87538 */
    c->eip = 0x9824bdu; recomp_jump(c, 0x96059du); return;  /* 009824bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009824d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8755cu;  /* 009824d8 MOV EAX,0xa8755c */
    c->eip = 0x9824ddu; recomp_jump(c, 0x96059du); return;  /* 009824dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982506(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87588u;  /* 00982506 MOV EAX,0xa87588 */
    c->eip = 0x98250bu; recomp_jump(c, 0x96059du); return;  /* 0098250b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982531(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa875bcu;  /* 00982531 MOV EAX,0xa875bc */
    c->eip = 0x982536u; recomp_jump(c, 0x96059du); return;  /* 00982536 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982548(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa875e0u;  /* 00982548 MOV EAX,0xa875e0 */
    c->eip = 0x98254du; recomp_jump(c, 0x96059du); return;  /* 0098254d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098256b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87604u;  /* 0098256b MOV EAX,0xa87604 */
    c->eip = 0x982570u; recomp_jump(c, 0x96059du); return;  /* 00982570 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982588(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87628u;  /* 00982588 MOV EAX,0xa87628 */
    c->eip = 0x98258du; recomp_jump(c, 0x96059du); return;  /* 0098258d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009825c1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8765cu;  /* 009825c1 MOV EAX,0xa8765c */
    c->eip = 0x9825c6u; recomp_jump(c, 0x96059du); return;  /* 009825c6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009825d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87680u;  /* 009825d8 MOV EAX,0xa87680 */
    c->eip = 0x9825ddu; recomp_jump(c, 0x96059du); return;  /* 009825dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982603(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa876acu;  /* 00982603 MOV EAX,0xa876ac */
    c->eip = 0x982608u; recomp_jump(c, 0x96059du); return;  /* 00982608 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982638(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa876f0u;  /* 00982638 MOV EAX,0xa876f0 */
    c->eip = 0x98263du; recomp_jump(c, 0x96059du); return;  /* 0098263d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982658(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87714u;  /* 00982658 MOV EAX,0xa87714 */
    c->eip = 0x98265du; recomp_jump(c, 0x96059du); return;  /* 0098265d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982678(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87738u;  /* 00982678 MOV EAX,0xa87738 */
    c->eip = 0x98267du; recomp_jump(c, 0x96059du); return;  /* 0098267d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009826a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87764u;  /* 009826a3 MOV EAX,0xa87764 */
    c->eip = 0x9826a8u; recomp_jump(c, 0x96059du); return;  /* 009826a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009826b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87788u;  /* 009826b8 MOV EAX,0xa87788 */
    c->eip = 0x9826bdu; recomp_jump(c, 0x96059du); return;  /* 009826bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009826f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa877c4u;  /* 009826f0 MOV EAX,0xa877c4 */
    c->eip = 0x9826f5u; recomp_jump(c, 0x96059du); return;  /* 009826f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982708(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa877e8u;  /* 00982708 MOV EAX,0xa877e8 */
    c->eip = 0x98270du; recomp_jump(c, 0x96059du); return;  /* 0098270d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098278e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8785cu;  /* 0098278e MOV EAX,0xa8785c */
    c->eip = 0x982793u; recomp_jump(c, 0x96059du); return;  /* 00982793 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009827b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87888u;  /* 009827b3 MOV EAX,0xa87888 */
    c->eip = 0x9827b8u; recomp_jump(c, 0x96059du); return;  /* 009827b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009827c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa878acu;  /* 009827c8 MOV EAX,0xa878ac */
    c->eip = 0x9827cdu; recomp_jump(c, 0x96059du); return;  /* 009827cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009827f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa878d8u;  /* 009827f6 MOV EAX,0xa878d8 */
    c->eip = 0x9827fbu; recomp_jump(c, 0x96059du); return;  /* 009827fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982808(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa878fcu;  /* 00982808 MOV EAX,0xa878fc */
    c->eip = 0x98280du; recomp_jump(c, 0x96059du); return;  /* 0098280d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982836(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87928u;  /* 00982836 MOV EAX,0xa87928 */
    c->eip = 0x98283bu; recomp_jump(c, 0x96059du); return;  /* 0098283b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982848(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8794cu;  /* 00982848 MOV EAX,0xa8794c */
    c->eip = 0x98284du; recomp_jump(c, 0x96059du); return;  /* 0098284d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982879(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87978u;  /* 00982879 MOV EAX,0xa87978 */
    c->eip = 0x98287eu; recomp_jump(c, 0x96059du); return;  /* 0098287e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098289b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8799cu;  /* 0098289b MOV EAX,0xa8799c */
    c->eip = 0x9828a0u; recomp_jump(c, 0x96059du); return;  /* 009828a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009828b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa879c0u;  /* 009828b8 MOV EAX,0xa879c0 */
    c->eip = 0x9828bdu; recomp_jump(c, 0x96059du); return;  /* 009828bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009828e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa879ecu;  /* 009828e3 MOV EAX,0xa879ec */
    c->eip = 0x9828e8u; recomp_jump(c, 0x96059du); return;  /* 009828e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009828f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87a10u;  /* 009828f8 MOV EAX,0xa87a10 */
    c->eip = 0x9828fdu; recomp_jump(c, 0x96059du); return;  /* 009828fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098291b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87a34u;  /* 0098291b MOV EAX,0xa87a34 */
    c->eip = 0x982920u; recomp_jump(c, 0x96059du); return;  /* 00982920 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098293b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87a58u;  /* 0098293b MOV EAX,0xa87a58 */
    c->eip = 0x982940u; recomp_jump(c, 0x96059du); return;  /* 00982940 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982958(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87a7cu;  /* 00982958 MOV EAX,0xa87a7c */
    c->eip = 0x98295du; recomp_jump(c, 0x96059du); return;  /* 0098295d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982978(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87aa0u;  /* 00982978 MOV EAX,0xa87aa0 */
    c->eip = 0x98297du; recomp_jump(c, 0x96059du); return;  /* 0098297d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982998(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87ac4u;  /* 00982998 MOV EAX,0xa87ac4 */
    c->eip = 0x98299du; recomp_jump(c, 0x96059du); return;  /* 0098299d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009829bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87ae8u;  /* 009829bb MOV EAX,0xa87ae8 */
    c->eip = 0x9829c0u; recomp_jump(c, 0x96059du); return;  /* 009829c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009829e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87b14u;  /* 009829e6 MOV EAX,0xa87b14 */
    c->eip = 0x9829ebu; recomp_jump(c, 0x96059du); return;  /* 009829eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982a3d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87b68u;  /* 00982a3d MOV EAX,0xa87b68 */
    c->eip = 0x982a42u; recomp_jump(c, 0x96059du); return;  /* 00982a42 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982a66(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87b94u;  /* 00982a66 MOV EAX,0xa87b94 */
    c->eip = 0x982a6bu; recomp_jump(c, 0x96059du); return;  /* 00982a6b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982ab2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87be0u;  /* 00982ab2 MOV EAX,0xa87be0 */
    c->eip = 0x982ab7u; recomp_jump(c, 0x96059du); return;  /* 00982ab7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982ac8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87c04u;  /* 00982ac8 MOV EAX,0xa87c04 */
    c->eip = 0x982acdu; recomp_jump(c, 0x96059du); return;  /* 00982acd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982aeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87c28u;  /* 00982aeb MOV EAX,0xa87c28 */
    c->eip = 0x982af0u; recomp_jump(c, 0x96059du); return;  /* 00982af0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982b6f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87c8cu;  /* 00982b6f MOV EAX,0xa87c8c */
    c->eip = 0x982b74u; recomp_jump(c, 0x96059du); return;  /* 00982b74 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982b96(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87cb8u;  /* 00982b96 MOV EAX,0xa87cb8 */
    c->eip = 0x982b9bu; recomp_jump(c, 0x96059du); return;  /* 00982b9b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982ba8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87cdcu;  /* 00982ba8 MOV EAX,0xa87cdc */
    c->eip = 0x982badu; recomp_jump(c, 0x96059du); return;  /* 00982bad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982be0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87d18u;  /* 00982be0 MOV EAX,0xa87d18 */
    c->eip = 0x982be5u; recomp_jump(c, 0x96059du); return;  /* 00982be5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982c1c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87d54u;  /* 00982c1c MOV EAX,0xa87d54 */
    c->eip = 0x982c21u; recomp_jump(c, 0x96059du); return;  /* 00982c21 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982c38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87d78u;  /* 00982c38 MOV EAX,0xa87d78 */
    c->eip = 0x982c3du; recomp_jump(c, 0x96059du); return;  /* 00982c3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982c71(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87dacu;  /* 00982c71 MOV EAX,0xa87dac */
    c->eip = 0x982c76u; recomp_jump(c, 0x96059du); return;  /* 00982c76 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982c98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87de0u;  /* 00982c98 MOV EAX,0xa87de0 */
    c->eip = 0x982c9du; recomp_jump(c, 0x96059du); return;  /* 00982c9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982cb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87e04u;  /* 00982cb8 MOV EAX,0xa87e04 */
    c->eip = 0x982cbdu; recomp_jump(c, 0x96059du); return;  /* 00982cbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982cd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87e28u;  /* 00982cd8 MOV EAX,0xa87e28 */
    c->eip = 0x982cddu; recomp_jump(c, 0x96059du); return;  /* 00982cdd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982d08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87e5cu;  /* 00982d08 MOV EAX,0xa87e5c */
    c->eip = 0x982d0du; recomp_jump(c, 0x96059du); return;  /* 00982d0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982d28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87e80u;  /* 00982d28 MOV EAX,0xa87e80 */
    c->eip = 0x982d2du; recomp_jump(c, 0x96059du); return;  /* 00982d2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982d48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87ea4u;  /* 00982d48 MOV EAX,0xa87ea4 */
    c->eip = 0x982d4du; recomp_jump(c, 0x96059du); return;  /* 00982d4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982d68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87ec8u;  /* 00982d68 MOV EAX,0xa87ec8 */
    c->eip = 0x982d6du; recomp_jump(c, 0x96059du); return;  /* 00982d6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982d88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87eecu;  /* 00982d88 MOV EAX,0xa87eec */
    c->eip = 0x982d8du; recomp_jump(c, 0x96059du); return;  /* 00982d8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982dae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87f10u;  /* 00982dae MOV EAX,0xa87f10 */
    c->eip = 0x982db3u; recomp_jump(c, 0x96059du); return;  /* 00982db3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982dd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87f44u;  /* 00982dd8 MOV EAX,0xa87f44 */
    c->eip = 0x982dddu; recomp_jump(c, 0x96059du); return;  /* 00982ddd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982e10(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87f80u;  /* 00982e10 MOV EAX,0xa87f80 */
    c->eip = 0x982e15u; recomp_jump(c, 0x96059du); return;  /* 00982e15 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982e38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87fb4u;  /* 00982e38 MOV EAX,0xa87fb4 */
    c->eip = 0x982e3du; recomp_jump(c, 0x96059du); return;  /* 00982e3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982e58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa87fd8u;  /* 00982e58 MOV EAX,0xa87fd8 */
    c->eip = 0x982e5du; recomp_jump(c, 0x96059du); return;  /* 00982e5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982ef0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88074u;  /* 00982ef0 MOV EAX,0xa88074 */
    c->eip = 0x982ef5u; recomp_jump(c, 0x96059du); return;  /* 00982ef5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982f3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa880c8u;  /* 00982f3b MOV EAX,0xa880c8 */
    c->eip = 0x982f40u; recomp_jump(c, 0x96059du); return;  /* 00982f40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982f70(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88104u;  /* 00982f70 MOV EAX,0xa88104 */
    c->eip = 0x982f75u; recomp_jump(c, 0x96059du); return;  /* 00982f75 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982fa0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88130u;  /* 00982fa0 MOV EAX,0xa88130 */
    c->eip = 0x982fa5u; recomp_jump(c, 0x96059du); return;  /* 00982fa5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00982ff1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88174u;  /* 00982ff1 MOV EAX,0xa88174 */
    c->eip = 0x982ff6u; recomp_jump(c, 0x96059du); return;  /* 00982ff6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098304d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa881b0u;  /* 0098304d MOV EAX,0xa881b0 */
    c->eip = 0x983052u; recomp_jump(c, 0x96059du); return;  /* 00983052 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009830fa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88234u;  /* 009830fa MOV EAX,0xa88234 */
    c->eip = 0x9830ffu; recomp_jump(c, 0x96059du); return;  /* 009830ff JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098311b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88258u;  /* 0098311b MOV EAX,0xa88258 */
    c->eip = 0x983120u; recomp_jump(c, 0x96059du); return;  /* 00983120 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983158(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8829cu;  /* 00983158 MOV EAX,0xa8829c */
    c->eip = 0x98315du; recomp_jump(c, 0x96059du); return;  /* 0098315d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009831a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa882f0u;  /* 009831a8 MOV EAX,0xa882f0 */
    c->eip = 0x9831adu; recomp_jump(c, 0x96059du); return;  /* 009831ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009831c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88314u;  /* 009831c8 MOV EAX,0xa88314 */
    c->eip = 0x9831cdu; recomp_jump(c, 0x96059du); return;  /* 009831cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098321f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88348u;  /* 0098321f MOV EAX,0xa88348 */
    c->eip = 0x983224u; recomp_jump(c, 0x96059du); return;  /* 00983224 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983243(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8836cu;  /* 00983243 MOV EAX,0xa8836c */
    c->eip = 0x983248u; recomp_jump(c, 0x96059du); return;  /* 00983248 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983260(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88398u;  /* 00983260 MOV EAX,0xa88398 */
    c->eip = 0x983265u; recomp_jump(c, 0x96059du); return;  /* 00983265 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983293(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa883ccu;  /* 00983293 MOV EAX,0xa883cc */
    c->eip = 0x983298u; recomp_jump(c, 0x96059du); return;  /* 00983298 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009833f3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88530u;  /* 009833f3 MOV EAX,0xa88530 */
    c->eip = 0x9833f8u; recomp_jump(c, 0x96059du); return;  /* 009833f8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983410(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8855cu;  /* 00983410 MOV EAX,0xa8855c */
    c->eip = 0x983415u; recomp_jump(c, 0x96059du); return;  /* 00983415 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983440(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88598u;  /* 00983440 MOV EAX,0xa88598 */
    c->eip = 0x983445u; recomp_jump(c, 0x96059du); return;  /* 00983445 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983488(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa885ecu;  /* 00983488 MOV EAX,0xa885ec */
    c->eip = 0x98348du; recomp_jump(c, 0x96059du); return;  /* 0098348d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009835b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88718u;  /* 009835b0 MOV EAX,0xa88718 */
    c->eip = 0x9835b5u; recomp_jump(c, 0x96059du); return;  /* 009835b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983748(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa888bcu;  /* 00983748 MOV EAX,0xa888bc */
    c->eip = 0x98374du; recomp_jump(c, 0x96059du); return;  /* 0098374d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009837c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88938u;  /* 009837c0 MOV EAX,0xa88938 */
    c->eip = 0x9837c5u; recomp_jump(c, 0x96059du); return;  /* 009837c5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009837d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8895cu;  /* 009837d8 MOV EAX,0xa8895c */
    c->eip = 0x9837ddu; recomp_jump(c, 0x96059du); return;  /* 009837dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009837f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88980u;  /* 009837f8 MOV EAX,0xa88980 */
    c->eip = 0x9837fdu; recomp_jump(c, 0x96059du); return;  /* 009837fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098381b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa889a4u;  /* 0098381b MOV EAX,0xa889a4 */
    c->eip = 0x983820u; recomp_jump(c, 0x96059du); return;  /* 00983820 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983838(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa889c8u;  /* 00983838 MOV EAX,0xa889c8 */
    c->eip = 0x98383du; recomp_jump(c, 0x96059du); return;  /* 0098383d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098387c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88a04u;  /* 0098387c MOV EAX,0xa88a04 */
    c->eip = 0x983881u; recomp_jump(c, 0x96059du); return;  /* 00983881 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009838a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88a30u;  /* 009838a0 MOV EAX,0xa88a30 */
    c->eip = 0x9838a5u; recomp_jump(c, 0x96059du); return;  /* 009838a5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009838be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88a54u;  /* 009838be MOV EAX,0xa88a54 */
    c->eip = 0x9838c3u; recomp_jump(c, 0x96059du); return;  /* 009838c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009838d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88a78u;  /* 009838d8 MOV EAX,0xa88a78 */
    c->eip = 0x9838ddu; recomp_jump(c, 0x96059du); return;  /* 009838dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098390b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88aacu;  /* 0098390b MOV EAX,0xa88aac */
    c->eip = 0x983910u; recomp_jump(c, 0x96059du); return;  /* 00983910 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983936(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88ad8u;  /* 00983936 MOV EAX,0xa88ad8 */
    c->eip = 0x98393bu; recomp_jump(c, 0x96059du); return;  /* 0098393b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983956(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88b04u;  /* 00983956 MOV EAX,0xa88b04 */
    c->eip = 0x98395bu; recomp_jump(c, 0x96059du); return;  /* 0098395b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098397c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88b30u;  /* 0098397c MOV EAX,0xa88b30 */
    c->eip = 0x983981u; recomp_jump(c, 0x96059du); return;  /* 00983981 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009839a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88b5cu;  /* 009839a3 MOV EAX,0xa88b5c */
    c->eip = 0x9839a8u; recomp_jump(c, 0x96059du); return;  /* 009839a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009839b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88b80u;  /* 009839b8 MOV EAX,0xa88b80 */
    c->eip = 0x9839bdu; recomp_jump(c, 0x96059du); return;  /* 009839bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009839db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88ba4u;  /* 009839db MOV EAX,0xa88ba4 */
    c->eip = 0x9839e0u; recomp_jump(c, 0x96059du); return;  /* 009839e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983a03(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88bd0u;  /* 00983a03 MOV EAX,0xa88bd0 */
    c->eip = 0x983a08u; recomp_jump(c, 0x96059du); return;  /* 00983a08 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983a18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88bf4u;  /* 00983a18 MOV EAX,0xa88bf4 */
    c->eip = 0x983a1du; recomp_jump(c, 0x96059du); return;  /* 00983a1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983a51(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88c28u;  /* 00983a51 MOV EAX,0xa88c28 */
    c->eip = 0x983a56u; recomp_jump(c, 0x96059du); return;  /* 00983a56 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983a76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88c54u;  /* 00983a76 MOV EAX,0xa88c54 */
    c->eip = 0x983a7bu; recomp_jump(c, 0x96059du); return;  /* 00983a7b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983a88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88c78u;  /* 00983a88 MOV EAX,0xa88c78 */
    c->eip = 0x983a8du; recomp_jump(c, 0x96059du); return;  /* 00983a8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ab6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88ca4u;  /* 00983ab6 MOV EAX,0xa88ca4 */
    c->eip = 0x983abbu; recomp_jump(c, 0x96059du); return;  /* 00983abb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ac8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88cc8u;  /* 00983ac8 MOV EAX,0xa88cc8 */
    c->eip = 0x983acdu; recomp_jump(c, 0x96059du); return;  /* 00983acd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ae8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88cecu;  /* 00983ae8 MOV EAX,0xa88cec */
    c->eip = 0x983aedu; recomp_jump(c, 0x96059du); return;  /* 00983aed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983b10(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88d18u;  /* 00983b10 MOV EAX,0xa88d18 */
    c->eip = 0x983b15u; recomp_jump(c, 0x96059du); return;  /* 00983b15 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983b3e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88d4cu;  /* 00983b3e MOV EAX,0xa88d4c */
    c->eip = 0x983b43u; recomp_jump(c, 0x96059du); return;  /* 00983b43 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983b58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88d70u;  /* 00983b58 MOV EAX,0xa88d70 */
    c->eip = 0x983b5du; recomp_jump(c, 0x96059du); return;  /* 00983b5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983b7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88d94u;  /* 00983b7b MOV EAX,0xa88d94 */
    c->eip = 0x983b80u; recomp_jump(c, 0x96059du); return;  /* 00983b80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983bb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88dc8u;  /* 00983bb1 MOV EAX,0xa88dc8 */
    c->eip = 0x983bb6u; recomp_jump(c, 0x96059du); return;  /* 00983bb6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983bd6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88df4u;  /* 00983bd6 MOV EAX,0xa88df4 */
    c->eip = 0x983bdbu; recomp_jump(c, 0x96059du); return;  /* 00983bdb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983c20(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88e50u;  /* 00983c20 MOV EAX,0xa88e50 */
    c->eip = 0x983c25u; recomp_jump(c, 0x96059du); return;  /* 00983c25 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983c38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88e74u;  /* 00983c38 MOV EAX,0xa88e74 */
    c->eip = 0x983c3du; recomp_jump(c, 0x96059du); return;  /* 00983c3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983c5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88e98u;  /* 00983c5b MOV EAX,0xa88e98 */
    c->eip = 0x983c60u; recomp_jump(c, 0x96059du); return;  /* 00983c60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983c78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88ebcu;  /* 00983c78 MOV EAX,0xa88ebc */
    c->eip = 0x983c7du; recomp_jump(c, 0x96059du); return;  /* 00983c7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983cb0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88ef8u;  /* 00983cb0 MOV EAX,0xa88ef8 */
    c->eip = 0x983cb5u; recomp_jump(c, 0x96059du); return;  /* 00983cb5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983cc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88f1cu;  /* 00983cc8 MOV EAX,0xa88f1c */
    c->eip = 0x983ccdu; recomp_jump(c, 0x96059du); return;  /* 00983ccd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88f40u;  /* 00983ceb MOV EAX,0xa88f40 */
    c->eip = 0x983cf0u; recomp_jump(c, 0x96059du); return;  /* 00983cf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983d37(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88f84u;  /* 00983d37 MOV EAX,0xa88f84 */
    c->eip = 0x983d3cu; recomp_jump(c, 0x96059du); return;  /* 00983d3c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983d5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88fa8u;  /* 00983d5b MOV EAX,0xa88fa8 */
    c->eip = 0x983d60u; recomp_jump(c, 0x96059du); return;  /* 00983d60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983d7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88fccu;  /* 00983d7b MOV EAX,0xa88fcc */
    c->eip = 0x983d80u; recomp_jump(c, 0x96059du); return;  /* 00983d80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983d9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa88ff0u;  /* 00983d9b MOV EAX,0xa88ff0 */
    c->eip = 0x983da0u; recomp_jump(c, 0x96059du); return;  /* 00983da0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983db8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89014u;  /* 00983db8 MOV EAX,0xa89014 */
    c->eip = 0x983dbdu; recomp_jump(c, 0x96059du); return;  /* 00983dbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983e34(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89050u;  /* 00983e34 MOV EAX,0xa89050 */
    c->eip = 0x983e39u; recomp_jump(c, 0x96059du); return;  /* 00983e39 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ea4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8908cu;  /* 00983ea4 MOV EAX,0xa8908c */
    c->eip = 0x983ea9u; recomp_jump(c, 0x96059du); return;  /* 00983ea9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ec3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa890b8u;  /* 00983ec3 MOV EAX,0xa890b8 */
    c->eip = 0x983ec8u; recomp_jump(c, 0x96059du); return;  /* 00983ec8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983edb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa890dcu;  /* 00983edb MOV EAX,0xa890dc */
    c->eip = 0x983ee0u; recomp_jump(c, 0x96059du); return;  /* 00983ee0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983ef8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89100u;  /* 00983ef8 MOV EAX,0xa89100 */
    c->eip = 0x983efdu; recomp_jump(c, 0x96059du); return;  /* 00983efd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983f26(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8912cu;  /* 00983f26 MOV EAX,0xa8912c */
    c->eip = 0x983f2bu; recomp_jump(c, 0x96059du); return;  /* 00983f2b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983f3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89150u;  /* 00983f3b MOV EAX,0xa89150 */
    c->eip = 0x983f40u; recomp_jump(c, 0x96059du); return;  /* 00983f40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983f66(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa891b0u;  /* 00983f66 MOV EAX,0xa891b0 */
    c->eip = 0x983f6bu; recomp_jump(c, 0x96059du); return;  /* 00983f6b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983f86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa892a4u;  /* 00983f86 MOV EAX,0xa892a4 */
    c->eip = 0x983f8bu; recomp_jump(c, 0x96059du); return;  /* 00983f8b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983fb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa891e4u;  /* 00983fb1 MOV EAX,0xa891e4 */
    c->eip = 0x983fb6u; recomp_jump(c, 0x96059du); return;  /* 00983fb6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00983fd6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89210u;  /* 00983fd6 MOV EAX,0xa89210 */
    c->eip = 0x983fdbu; recomp_jump(c, 0x96059du); return;  /* 00983fdb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984001(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89244u;  /* 00984001 MOV EAX,0xa89244 */
    c->eip = 0x984006u; recomp_jump(c, 0x96059du); return;  /* 00984006 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984031(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89278u;  /* 00984031 MOV EAX,0xa89278 */
    c->eip = 0x984036u; recomp_jump(c, 0x96059du); return;  /* 00984036 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984061(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89184u;  /* 00984061 MOV EAX,0xa89184 */
    c->eip = 0x984066u; recomp_jump(c, 0x96059du); return;  /* 00984066 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098407b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa892ecu;  /* 0098407b MOV EAX,0xa892ec */
    c->eip = 0x984080u; recomp_jump(c, 0x96059du); return;  /* 00984080 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098409b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89334u;  /* 0098409b MOV EAX,0xa89334 */
    c->eip = 0x9840a0u; recomp_jump(c, 0x96059du); return;  /* 009840a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009840bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89358u;  /* 009840bb MOV EAX,0xa89358 */
    c->eip = 0x9840c0u; recomp_jump(c, 0x96059du); return;  /* 009840c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009840e9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89384u;  /* 009840e9 MOV EAX,0xa89384 */
    c->eip = 0x9840eeu; recomp_jump(c, 0x96059du); return;  /* 009840ee JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984108(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89310u;  /* 00984108 MOV EAX,0xa89310 */
    c->eip = 0x98410du; recomp_jump(c, 0x96059du); return;  /* 0098410d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098412e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa892c8u;  /* 0098412e MOV EAX,0xa892c8 */
    c->eip = 0x984133u; recomp_jump(c, 0x96059du); return;  /* 00984133 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984153(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa893b0u;  /* 00984153 MOV EAX,0xa893b0 */
    c->eip = 0x984158u; recomp_jump(c, 0x96059du); return;  /* 00984158 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098417c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa893dcu;  /* 0098417c MOV EAX,0xa893dc */
    c->eip = 0x984181u; recomp_jump(c, 0x96059du); return;  /* 00984181 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009841a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89408u;  /* 009841a3 MOV EAX,0xa89408 */
    c->eip = 0x9841a8u; recomp_jump(c, 0x96059du); return;  /* 009841a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009841e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89434u;  /* 009841e0 MOV EAX,0xa89434 */
    c->eip = 0x9841e5u; recomp_jump(c, 0x96059du); return;  /* 009841e5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009841f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89458u;  /* 009841f8 MOV EAX,0xa89458 */
    c->eip = 0x9841fdu; recomp_jump(c, 0x96059du); return;  /* 009841fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984223(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89484u;  /* 00984223 MOV EAX,0xa89484 */
    c->eip = 0x984228u; recomp_jump(c, 0x96059du); return;  /* 00984228 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098423b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa894a8u;  /* 0098423b MOV EAX,0xa894a8 */
    c->eip = 0x984240u; recomp_jump(c, 0x96059du); return;  /* 00984240 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984258(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa894ccu;  /* 00984258 MOV EAX,0xa894cc */
    c->eip = 0x98425du; recomp_jump(c, 0x96059du); return;  /* 0098425d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984297(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89500u;  /* 00984297 MOV EAX,0xa89500 */
    c->eip = 0x98429cu; recomp_jump(c, 0x96059du); return;  /* 0098429c JMP 0x96059d */
}
__attribute__((noinline)) void fn_009842be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89524u;  /* 009842be MOV EAX,0xa89524 */
    c->eip = 0x9842c3u; recomp_jump(c, 0x96059du); return;  /* 009842c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009842db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89548u;  /* 009842db MOV EAX,0xa89548 */
    c->eip = 0x9842e0u; recomp_jump(c, 0x96059du); return;  /* 009842e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098430e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8957cu;  /* 0098430e MOV EAX,0xa8957c */
    c->eip = 0x984313u; recomp_jump(c, 0x96059du); return;  /* 00984313 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098432b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa895a0u;  /* 0098432b MOV EAX,0xa895a0 */
    c->eip = 0x984330u; recomp_jump(c, 0x96059du); return;  /* 00984330 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098434b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa895c4u;  /* 0098434b MOV EAX,0xa895c4 */
    c->eip = 0x984350u; recomp_jump(c, 0x96059du); return;  /* 00984350 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098436b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa895e8u;  /* 0098436b MOV EAX,0xa895e8 */
    c->eip = 0x984370u; recomp_jump(c, 0x96059du); return;  /* 00984370 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009843ac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89624u;  /* 009843ac MOV EAX,0xa89624 */
    c->eip = 0x9843b1u; recomp_jump(c, 0x96059du); return;  /* 009843b1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009843d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89650u;  /* 009843d6 MOV EAX,0xa89650 */
    c->eip = 0x9843dbu; recomp_jump(c, 0x96059du); return;  /* 009843db JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984401(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89684u;  /* 00984401 MOV EAX,0xa89684 */
    c->eip = 0x984406u; recomp_jump(c, 0x96059du); return;  /* 00984406 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984431(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa896b8u;  /* 00984431 MOV EAX,0xa896b8 */
    c->eip = 0x984436u; recomp_jump(c, 0x96059du); return;  /* 00984436 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098445c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89708u;  /* 0098445c MOV EAX,0xa89708 */
    c->eip = 0x984461u; recomp_jump(c, 0x96059du); return;  /* 00984461 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098447e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8972cu;  /* 0098447e MOV EAX,0xa8972c */
    c->eip = 0x984483u; recomp_jump(c, 0x96059du); return;  /* 00984483 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098449e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89750u;  /* 0098449e MOV EAX,0xa89750 */
    c->eip = 0x9844a3u; recomp_jump(c, 0x96059du); return;  /* 009844a3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009844be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89774u;  /* 009844be MOV EAX,0xa89774 */
    c->eip = 0x9844c3u; recomp_jump(c, 0x96059du); return;  /* 009844c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009844de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa896dcu;  /* 009844de MOV EAX,0xa896dc */
    c->eip = 0x9844e3u; recomp_jump(c, 0x96059du); return;  /* 009844e3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984511(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa897a8u;  /* 00984511 MOV EAX,0xa897a8 */
    c->eip = 0x984516u; recomp_jump(c, 0x96059du); return;  /* 00984516 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984528(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa897ccu;  /* 00984528 MOV EAX,0xa897cc */
    c->eip = 0x98452du; recomp_jump(c, 0x96059du); return;  /* 0098452d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098454b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa897f0u;  /* 0098454b MOV EAX,0xa897f0 */
    c->eip = 0x984550u; recomp_jump(c, 0x96059du); return;  /* 00984550 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984568(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89814u;  /* 00984568 MOV EAX,0xa89814 */
    c->eip = 0x98456du; recomp_jump(c, 0x96059du); return;  /* 0098456d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098458b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89838u;  /* 0098458b MOV EAX,0xa89838 */
    c->eip = 0x984590u; recomp_jump(c, 0x96059du); return;  /* 00984590 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009845a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8985cu;  /* 009845a8 MOV EAX,0xa8985c */
    c->eip = 0x9845adu; recomp_jump(c, 0x96059du); return;  /* 009845ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009845c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89880u;  /* 009845c8 MOV EAX,0xa89880 */
    c->eip = 0x9845cdu; recomp_jump(c, 0x96059du); return;  /* 009845cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009845e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa898a4u;  /* 009845e8 MOV EAX,0xa898a4 */
    c->eip = 0x9845edu; recomp_jump(c, 0x96059du); return;  /* 009845ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098460b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa898c8u;  /* 0098460b MOV EAX,0xa898c8 */
    c->eip = 0x984610u; recomp_jump(c, 0x96059du); return;  /* 00984610 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098463e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa898fcu;  /* 0098463e MOV EAX,0xa898fc */
    c->eip = 0x984643u; recomp_jump(c, 0x96059du); return;  /* 00984643 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984658(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89920u;  /* 00984658 MOV EAX,0xa89920 */
    c->eip = 0x98465du; recomp_jump(c, 0x96059du); return;  /* 0098465d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098467b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89944u;  /* 0098467b MOV EAX,0xa89944 */
    c->eip = 0x984680u; recomp_jump(c, 0x96059du); return;  /* 00984680 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984698(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89968u;  /* 00984698 MOV EAX,0xa89968 */
    c->eip = 0x98469du; recomp_jump(c, 0x96059du); return;  /* 0098469d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009846b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8998cu;  /* 009846b8 MOV EAX,0xa8998c */
    c->eip = 0x9846bdu; recomp_jump(c, 0x96059du); return;  /* 009846bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009846ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa899c0u;  /* 009846ee MOV EAX,0xa899c0 */
    c->eip = 0x9846f3u; recomp_jump(c, 0x96059du); return;  /* 009846f3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984708(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa899e4u;  /* 00984708 MOV EAX,0xa899e4 */
    c->eip = 0x98470du; recomp_jump(c, 0x96059du); return;  /* 0098470d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098472b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89a08u;  /* 0098472b MOV EAX,0xa89a08 */
    c->eip = 0x984730u; recomp_jump(c, 0x96059du); return;  /* 00984730 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984756(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89aa8u;  /* 00984756 MOV EAX,0xa89aa8 */
    c->eip = 0x98475bu; recomp_jump(c, 0x96059du); return;  /* 0098475b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984768(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89a2cu;  /* 00984768 MOV EAX,0xa89a2c */
    c->eip = 0x98476du; recomp_jump(c, 0x96059du); return;  /* 0098476d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984788(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89a50u;  /* 00984788 MOV EAX,0xa89a50 */
    c->eip = 0x98478du; recomp_jump(c, 0x96059du); return;  /* 0098478d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009847b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89a7cu;  /* 009847b6 MOV EAX,0xa89a7c */
    c->eip = 0x9847bbu; recomp_jump(c, 0x96059du); return;  /* 009847bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009847cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89accu;  /* 009847cb MOV EAX,0xa89acc */
    c->eip = 0x9847d0u; recomp_jump(c, 0x96059du); return;  /* 009847d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009847fc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89af8u;  /* 009847fc MOV EAX,0xa89af8 */
    c->eip = 0x984801u; recomp_jump(c, 0x96059du); return;  /* 00984801 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984870(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89b5cu;  /* 00984870 MOV EAX,0xa89b5c */
    c->eip = 0x984875u; recomp_jump(c, 0x96059du); return;  /* 00984875 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984893(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89b88u;  /* 00984893 MOV EAX,0xa89b88 */
    c->eip = 0x984898u; recomp_jump(c, 0x96059du); return;  /* 00984898 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009848ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89bacu;  /* 009848ab MOV EAX,0xa89bac */
    c->eip = 0x9848b0u; recomp_jump(c, 0x96059du); return;  /* 009848b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009848d3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89bd8u;  /* 009848d3 MOV EAX,0xa89bd8 */
    c->eip = 0x9848d8u; recomp_jump(c, 0x96059du); return;  /* 009848d8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009848eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89bfcu;  /* 009848eb MOV EAX,0xa89bfc */
    c->eip = 0x9848f0u; recomp_jump(c, 0x96059du); return;  /* 009848f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984908(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89c20u;  /* 00984908 MOV EAX,0xa89c20 */
    c->eip = 0x98490du; recomp_jump(c, 0x96059du); return;  /* 0098490d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984933(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89c4cu;  /* 00984933 MOV EAX,0xa89c4c */
    c->eip = 0x984938u; recomp_jump(c, 0x96059du); return;  /* 00984938 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984948(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89c70u;  /* 00984948 MOV EAX,0xa89c70 */
    c->eip = 0x98494du; recomp_jump(c, 0x96059du); return;  /* 0098494d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984981(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89ca4u;  /* 00984981 MOV EAX,0xa89ca4 */
    c->eip = 0x984986u; recomp_jump(c, 0x96059du); return;  /* 00984986 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984998(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89cc8u;  /* 00984998 MOV EAX,0xa89cc8 */
    c->eip = 0x98499du; recomp_jump(c, 0x96059du); return;  /* 0098499d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009849bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89cecu;  /* 009849bb MOV EAX,0xa89cec */
    c->eip = 0x9849c0u; recomp_jump(c, 0x96059du); return;  /* 009849c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009849e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89d18u;  /* 009849e3 MOV EAX,0xa89d18 */
    c->eip = 0x9849e8u; recomp_jump(c, 0x96059du); return;  /* 009849e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009849f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89d3cu;  /* 009849f8 MOV EAX,0xa89d3c */
    c->eip = 0x9849fdu; recomp_jump(c, 0x96059du); return;  /* 009849fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984a1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89d60u;  /* 00984a1b MOV EAX,0xa89d60 */
    c->eip = 0x984a20u; recomp_jump(c, 0x96059du); return;  /* 00984a20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984a46(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89d8cu;  /* 00984a46 MOV EAX,0xa89d8c */
    c->eip = 0x984a4bu; recomp_jump(c, 0x96059du); return;  /* 00984a4b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984a74(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89dc0u;  /* 00984a74 MOV EAX,0xa89dc0 */
    c->eip = 0x984a79u; recomp_jump(c, 0x96059du); return;  /* 00984a79 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984a88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89de4u;  /* 00984a88 MOV EAX,0xa89de4 */
    c->eip = 0x984a8du; recomp_jump(c, 0x96059du); return;  /* 00984a8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984aa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89e08u;  /* 00984aa8 MOV EAX,0xa89e08 */
    c->eip = 0x984aadu; recomp_jump(c, 0x96059du); return;  /* 00984aad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984acb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89e2cu;  /* 00984acb MOV EAX,0xa89e2c */
    c->eip = 0x984ad0u; recomp_jump(c, 0x96059du); return;  /* 00984ad0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984b0c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89e68u;  /* 00984b0c MOV EAX,0xa89e68 */
    c->eip = 0x984b11u; recomp_jump(c, 0x96059du); return;  /* 00984b11 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984b39(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89e94u;  /* 00984b39 MOV EAX,0xa89e94 */
    c->eip = 0x984b3eu; recomp_jump(c, 0x96059du); return;  /* 00984b3e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984b66(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a128u;  /* 00984b66 MOV EAX,0xa8a128 */
    c->eip = 0x984b6bu; recomp_jump(c, 0x96059du); return;  /* 00984b6b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984b78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89edcu;  /* 00984b78 MOV EAX,0xa89edc */
    c->eip = 0x984b7du; recomp_jump(c, 0x96059du); return;  /* 00984b7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984bb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89f10u;  /* 00984bb1 MOV EAX,0xa89f10 */
    c->eip = 0x984bb6u; recomp_jump(c, 0x96059du); return;  /* 00984bb6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984bc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89f34u;  /* 00984bc8 MOV EAX,0xa89f34 */
    c->eip = 0x984bcdu; recomp_jump(c, 0x96059du); return;  /* 00984bcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984c5d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89fa0u;  /* 00984c5d MOV EAX,0xa89fa0 */
    c->eip = 0x984c62u; recomp_jump(c, 0x96059du); return;  /* 00984c62 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984c7e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89fc4u;  /* 00984c7e MOV EAX,0xa89fc4 */
    c->eip = 0x984c83u; recomp_jump(c, 0x96059du); return;  /* 00984c83 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984ca9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89ff0u;  /* 00984ca9 MOV EAX,0xa89ff0 */
    c->eip = 0x984caeu; recomp_jump(c, 0x96059du); return;  /* 00984cae JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984cfd(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a034u;  /* 00984cfd MOV EAX,0xa8a034 */
    c->eip = 0x984d02u; recomp_jump(c, 0x96059du); return;  /* 00984d02 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984d18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a058u;  /* 00984d18 MOV EAX,0xa8a058 */
    c->eip = 0x984d1du; recomp_jump(c, 0x96059du); return;  /* 00984d1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984d72(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a0a4u;  /* 00984d72 MOV EAX,0xa8a0a4 */
    c->eip = 0x984d77u; recomp_jump(c, 0x96059du); return;  /* 00984d77 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984da1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a0d8u;  /* 00984da1 MOV EAX,0xa8a0d8 */
    c->eip = 0x984da6u; recomp_jump(c, 0x96059du); return;  /* 00984da6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984dbe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a0fcu;  /* 00984dbe MOV EAX,0xa8a0fc */
    c->eip = 0x984dc3u; recomp_jump(c, 0x96059du); return;  /* 00984dc3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984e34(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a184u;  /* 00984e34 MOV EAX,0xa8a184 */
    c->eip = 0x984e39u; recomp_jump(c, 0x96059du); return;  /* 00984e39 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984e48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa89eb8u;  /* 00984e48 MOV EAX,0xa89eb8 */
    c->eip = 0x984e4du; recomp_jump(c, 0x96059du); return;  /* 00984e4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984ea5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a1c0u;  /* 00984ea5 MOV EAX,0xa8a1c0 */
    c->eip = 0x984eaau; recomp_jump(c, 0x96059du); return;  /* 00984eaa JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984ed1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a1f4u;  /* 00984ed1 MOV EAX,0xa8a1f4 */
    c->eip = 0x984ed6u; recomp_jump(c, 0x96059du); return;  /* 00984ed6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984eeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a218u;  /* 00984eeb MOV EAX,0xa8a218 */
    c->eip = 0x984ef0u; recomp_jump(c, 0x96059du); return;  /* 00984ef0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984f3a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a25cu;  /* 00984f3a MOV EAX,0xa8a25c */
    c->eip = 0x984f3fu; recomp_jump(c, 0x96059du); return;  /* 00984f3f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984f9a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a2b0u;  /* 00984f9a MOV EAX,0xa8a2b0 */
    c->eip = 0x984f9fu; recomp_jump(c, 0x96059du); return;  /* 00984f9f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984fc6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a2dcu;  /* 00984fc6 MOV EAX,0xa8a2dc */
    c->eip = 0x984fcbu; recomp_jump(c, 0x96059du); return;  /* 00984fcb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00984fdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a300u;  /* 00984fdb MOV EAX,0xa8a300 */
    c->eip = 0x984fe0u; recomp_jump(c, 0x96059du); return;  /* 00984fe0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985000(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a32cu;  /* 00985000 MOV EAX,0xa8a32c */
    c->eip = 0x985005u; recomp_jump(c, 0x96059du); return;  /* 00985005 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985023(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a358u;  /* 00985023 MOV EAX,0xa8a358 */
    c->eip = 0x985028u; recomp_jump(c, 0x96059du); return;  /* 00985028 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985064(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a39cu;  /* 00985064 MOV EAX,0xa8a39c */
    c->eip = 0x985069u; recomp_jump(c, 0x96059du); return;  /* 00985069 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009850a7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a3e0u;  /* 009850a7 MOV EAX,0xa8a3e0 */
    c->eip = 0x9850acu; recomp_jump(c, 0x96059du); return;  /* 009850ac JMP 0x96059d */
}
__attribute__((noinline)) void fn_009850c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a404u;  /* 009850c8 MOV EAX,0xa8a404 */
    c->eip = 0x9850cdu; recomp_jump(c, 0x96059du); return;  /* 009850cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009850e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a428u;  /* 009850e8 MOV EAX,0xa8a428 */
    c->eip = 0x9850edu; recomp_jump(c, 0x96059du); return;  /* 009850ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098510b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a44cu;  /* 0098510b MOV EAX,0xa8a44c */
    c->eip = 0x985110u; recomp_jump(c, 0x96059du); return;  /* 00985110 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098513e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a480u;  /* 0098513e MOV EAX,0xa8a480 */
    c->eip = 0x985143u; recomp_jump(c, 0x96059du); return;  /* 00985143 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985160(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a4acu;  /* 00985160 MOV EAX,0xa8a4ac */
    c->eip = 0x985165u; recomp_jump(c, 0x96059du); return;  /* 00985165 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985178(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a4d0u;  /* 00985178 MOV EAX,0xa8a4d0 */
    c->eip = 0x98517du; recomp_jump(c, 0x96059du); return;  /* 0098517d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985198(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a4f4u;  /* 00985198 MOV EAX,0xa8a4f4 */
    c->eip = 0x98519du; recomp_jump(c, 0x96059du); return;  /* 0098519d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009851b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a53cu;  /* 009851b8 MOV EAX,0xa8a53c */
    c->eip = 0x9851bdu; recomp_jump(c, 0x96059du); return;  /* 009851bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009851d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a560u;  /* 009851d8 MOV EAX,0xa8a560 */
    c->eip = 0x9851ddu; recomp_jump(c, 0x96059du); return;  /* 009851dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009851fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a584u;  /* 009851fb MOV EAX,0xa8a584 */
    c->eip = 0x985200u; recomp_jump(c, 0x96059du); return;  /* 00985200 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098523c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a5c0u;  /* 0098523c MOV EAX,0xa8a5c0 */
    c->eip = 0x985241u; recomp_jump(c, 0x96059du); return;  /* 00985241 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985258(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a518u;  /* 00985258 MOV EAX,0xa8a518 */
    c->eip = 0x98525du; recomp_jump(c, 0x96059du); return;  /* 0098525d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985278(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a5e4u;  /* 00985278 MOV EAX,0xa8a5e4 */
    c->eip = 0x98527du; recomp_jump(c, 0x96059du); return;  /* 0098527d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985298(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a608u;  /* 00985298 MOV EAX,0xa8a608 */
    c->eip = 0x98529du; recomp_jump(c, 0x96059du); return;  /* 0098529d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009852bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a62cu;  /* 009852bb MOV EAX,0xa8a62c */
    c->eip = 0x9852c0u; recomp_jump(c, 0x96059du); return;  /* 009852c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009852d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a650u;  /* 009852d8 MOV EAX,0xa8a650 */
    c->eip = 0x9852ddu; recomp_jump(c, 0x96059du); return;  /* 009852dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098530c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a67cu;  /* 0098530c MOV EAX,0xa8a67c */
    c->eip = 0x985311u; recomp_jump(c, 0x96059du); return;  /* 00985311 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098532b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a6a0u;  /* 0098532b MOV EAX,0xa8a6a0 */
    c->eip = 0x985330u; recomp_jump(c, 0x96059du); return;  /* 00985330 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985377(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a6e4u;  /* 00985377 MOV EAX,0xa8a6e4 */
    c->eip = 0x98537cu; recomp_jump(c, 0x96059du); return;  /* 0098537c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985398(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a708u;  /* 00985398 MOV EAX,0xa8a708 */
    c->eip = 0x98539du; recomp_jump(c, 0x96059du); return;  /* 0098539d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009853bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a72cu;  /* 009853bb MOV EAX,0xa8a72c */
    c->eip = 0x9853c0u; recomp_jump(c, 0x96059du); return;  /* 009853c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009853ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a760u;  /* 009853ee MOV EAX,0xa8a760 */
    c->eip = 0x9853f3u; recomp_jump(c, 0x96059du); return;  /* 009853f3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985429(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a79cu;  /* 00985429 MOV EAX,0xa8a79c */
    c->eip = 0x98542eu; recomp_jump(c, 0x96059du); return;  /* 0098542e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098544b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a7c0u;  /* 0098544b MOV EAX,0xa8a7c0 */
    c->eip = 0x985450u; recomp_jump(c, 0x96059du); return;  /* 00985450 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098546b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a7e4u;  /* 0098546b MOV EAX,0xa8a7e4 */
    c->eip = 0x985470u; recomp_jump(c, 0x96059du); return;  /* 00985470 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098548b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a808u;  /* 0098548b MOV EAX,0xa8a808 */
    c->eip = 0x985490u; recomp_jump(c, 0x96059du); return;  /* 00985490 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009854b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a858u;  /* 009854b3 MOV EAX,0xa8a858 */
    c->eip = 0x9854b8u; recomp_jump(c, 0x96059du); return;  /* 009854b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009854c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a82cu;  /* 009854c8 MOV EAX,0xa8a82c */
    c->eip = 0x9854cdu; recomp_jump(c, 0x96059du); return;  /* 009854cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009854eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a87cu;  /* 009854eb MOV EAX,0xa8a87c */
    c->eip = 0x9854f0u; recomp_jump(c, 0x96059du); return;  /* 009854f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098553d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a8c0u;  /* 0098553d MOV EAX,0xa8a8c0 */
    c->eip = 0x985542u; recomp_jump(c, 0x96059du); return;  /* 00985542 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985560(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a8ecu;  /* 00985560 MOV EAX,0xa8a8ec */
    c->eip = 0x985565u; recomp_jump(c, 0x96059du); return;  /* 00985565 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985580(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a918u;  /* 00985580 MOV EAX,0xa8a918 */
    c->eip = 0x985585u; recomp_jump(c, 0x96059du); return;  /* 00985585 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098559b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a960u;  /* 0098559b MOV EAX,0xa8a960 */
    c->eip = 0x9855a0u; recomp_jump(c, 0x96059du); return;  /* 009855a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009855b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a93cu;  /* 009855b8 MOV EAX,0xa8a93c */
    c->eip = 0x9855bdu; recomp_jump(c, 0x96059du); return;  /* 009855bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009855db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a984u;  /* 009855db MOV EAX,0xa8a984 */
    c->eip = 0x9855e0u; recomp_jump(c, 0x96059du); return;  /* 009855e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985600(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a9b0u;  /* 00985600 MOV EAX,0xa8a9b0 */
    c->eip = 0x985605u; recomp_jump(c, 0x96059du); return;  /* 00985605 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098561b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a9d4u;  /* 0098561b MOV EAX,0xa8a9d4 */
    c->eip = 0x985620u; recomp_jump(c, 0x96059du); return;  /* 00985620 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098563b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8a9f8u;  /* 0098563b MOV EAX,0xa8a9f8 */
    c->eip = 0x985640u; recomp_jump(c, 0x96059du); return;  /* 00985640 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098565e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aa1cu;  /* 0098565e MOV EAX,0xa8aa1c */
    c->eip = 0x985663u; recomp_jump(c, 0x96059du); return;  /* 00985663 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985678(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aa40u;  /* 00985678 MOV EAX,0xa8aa40 */
    c->eip = 0x98567du; recomp_jump(c, 0x96059du); return;  /* 0098567d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009856a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aa6cu;  /* 009856a3 MOV EAX,0xa8aa6c */
    c->eip = 0x9856a8u; recomp_jump(c, 0x96059du); return;  /* 009856a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009856b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aa90u;  /* 009856b8 MOV EAX,0xa8aa90 */
    c->eip = 0x9856bdu; recomp_jump(c, 0x96059du); return;  /* 009856bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009856db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aab4u;  /* 009856db MOV EAX,0xa8aab4 */
    c->eip = 0x9856e0u; recomp_jump(c, 0x96059du); return;  /* 009856e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985706(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aae0u;  /* 00985706 MOV EAX,0xa8aae0 */
    c->eip = 0x98570bu; recomp_jump(c, 0x96059du); return;  /* 0098570b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985726(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ab0cu;  /* 00985726 MOV EAX,0xa8ab0c */
    c->eip = 0x98572bu; recomp_jump(c, 0x96059du); return;  /* 0098572b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098573b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ab30u;  /* 0098573b MOV EAX,0xa8ab30 */
    c->eip = 0x985740u; recomp_jump(c, 0x96059du); return;  /* 00985740 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098577c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ab6cu;  /* 0098577c MOV EAX,0xa8ab6c */
    c->eip = 0x985781u; recomp_jump(c, 0x96059du); return;  /* 00985781 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009857c4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8abb0u;  /* 009857c4 MOV EAX,0xa8abb0 */
    c->eip = 0x9857c9u; recomp_jump(c, 0x96059du); return;  /* 009857c9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009857db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8abd4u;  /* 009857db MOV EAX,0xa8abd4 */
    c->eip = 0x9857e0u; recomp_jump(c, 0x96059du); return;  /* 009857e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985806(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ac00u;  /* 00985806 MOV EAX,0xa8ac00 */
    c->eip = 0x98580bu; recomp_jump(c, 0x96059du); return;  /* 0098580b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098581b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ac24u;  /* 0098581b MOV EAX,0xa8ac24 */
    c->eip = 0x985820u; recomp_jump(c, 0x96059du); return;  /* 00985820 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985846(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ac50u;  /* 00985846 MOV EAX,0xa8ac50 */
    c->eip = 0x98584bu; recomp_jump(c, 0x96059du); return;  /* 0098584b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985858(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ac74u;  /* 00985858 MOV EAX,0xa8ac74 */
    c->eip = 0x98585du; recomp_jump(c, 0x96059du); return;  /* 0098585d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009858db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ad20u;  /* 009858db MOV EAX,0xa8ad20 */
    c->eip = 0x9858e0u; recomp_jump(c, 0x96059du); return;  /* 009858e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009858f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ad44u;  /* 009858f8 MOV EAX,0xa8ad44 */
    c->eip = 0x9858fdu; recomp_jump(c, 0x96059du); return;  /* 009858fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098591b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ad68u;  /* 0098591b MOV EAX,0xa8ad68 */
    c->eip = 0x985920u; recomp_jump(c, 0x96059du); return;  /* 00985920 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985968(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ada4u;  /* 00985968 MOV EAX,0xa8ada4 */
    c->eip = 0x98596du; recomp_jump(c, 0x96059du); return;  /* 0098596d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098599e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8add8u;  /* 0098599e MOV EAX,0xa8add8 */
    c->eip = 0x9859a3u; recomp_jump(c, 0x96059du); return;  /* 009859a3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009859c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ae04u;  /* 009859c6 MOV EAX,0xa8ae04 */
    c->eip = 0x9859cbu; recomp_jump(c, 0x96059du); return;  /* 009859cb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009859d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ae28u;  /* 009859d8 MOV EAX,0xa8ae28 */
    c->eip = 0x9859ddu; recomp_jump(c, 0x96059du); return;  /* 009859dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985a11(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ae5cu;  /* 00985a11 MOV EAX,0xa8ae5c */
    c->eip = 0x985a16u; recomp_jump(c, 0x96059du); return;  /* 00985a16 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985a36(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ae88u;  /* 00985a36 MOV EAX,0xa8ae88 */
    c->eip = 0x985a3bu; recomp_jump(c, 0x96059du); return;  /* 00985a3b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985a4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aeacu;  /* 00985a4b MOV EAX,0xa8aeac */
    c->eip = 0x985a50u; recomp_jump(c, 0x96059du); return;  /* 00985a50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985a8c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aee8u;  /* 00985a8c MOV EAX,0xa8aee8 */
    c->eip = 0x985a91u; recomp_jump(c, 0x96059du); return;  /* 00985a91 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985aab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8af0cu;  /* 00985aab MOV EAX,0xa8af0c */
    c->eip = 0x985ab0u; recomp_jump(c, 0x96059du); return;  /* 00985ab0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985acb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8af30u;  /* 00985acb MOV EAX,0xa8af30 */
    c->eip = 0x985ad0u; recomp_jump(c, 0x96059du); return;  /* 00985ad0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985aeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8af54u;  /* 00985aeb MOV EAX,0xa8af54 */
    c->eip = 0x985af0u; recomp_jump(c, 0x96059du); return;  /* 00985af0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985b0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8af78u;  /* 00985b0b MOV EAX,0xa8af78 */
    c->eip = 0x985b10u; recomp_jump(c, 0x96059du); return;  /* 00985b10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985b2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8af9cu;  /* 00985b2b MOV EAX,0xa8af9c */
    c->eip = 0x985b30u; recomp_jump(c, 0x96059du); return;  /* 00985b30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985b5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8afd0u;  /* 00985b5b MOV EAX,0xa8afd0 */
    c->eip = 0x985b60u; recomp_jump(c, 0x96059du); return;  /* 00985b60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985b7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8aff4u;  /* 00985b7b MOV EAX,0xa8aff4 */
    c->eip = 0x985b80u; recomp_jump(c, 0x96059du); return;  /* 00985b80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985ba6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b020u;  /* 00985ba6 MOV EAX,0xa8b020 */
    c->eip = 0x985babu; recomp_jump(c, 0x96059du); return;  /* 00985bab JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985bbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b044u;  /* 00985bbb MOV EAX,0xa8b044 */
    c->eip = 0x985bc0u; recomp_jump(c, 0x96059du); return;  /* 00985bc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985bdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b068u;  /* 00985bdb MOV EAX,0xa8b068 */
    c->eip = 0x985be0u; recomp_jump(c, 0x96059du); return;  /* 00985be0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985bfb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b08cu;  /* 00985bfb MOV EAX,0xa8b08c */
    c->eip = 0x985c00u; recomp_jump(c, 0x96059du); return;  /* 00985c00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985c1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b0b0u;  /* 00985c1b MOV EAX,0xa8b0b0 */
    c->eip = 0x985c20u; recomp_jump(c, 0x96059du); return;  /* 00985c20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985c3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b0d4u;  /* 00985c3b MOV EAX,0xa8b0d4 */
    c->eip = 0x985c40u; recomp_jump(c, 0x96059du); return;  /* 00985c40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985c58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b0f8u;  /* 00985c58 MOV EAX,0xa8b0f8 */
    c->eip = 0x985c5du; recomp_jump(c, 0x96059du); return;  /* 00985c5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985c7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b11cu;  /* 00985c7b MOV EAX,0xa8b11c */
    c->eip = 0x985c80u; recomp_jump(c, 0x96059du); return;  /* 00985c80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985c9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b140u;  /* 00985c9b MOV EAX,0xa8b140 */
    c->eip = 0x985ca0u; recomp_jump(c, 0x96059du); return;  /* 00985ca0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985cbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b164u;  /* 00985cbb MOV EAX,0xa8b164 */
    c->eip = 0x985cc0u; recomp_jump(c, 0x96059du); return;  /* 00985cc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985cdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b188u;  /* 00985cdb MOV EAX,0xa8b188 */
    c->eip = 0x985ce0u; recomp_jump(c, 0x96059du); return;  /* 00985ce0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985d03(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b1b4u;  /* 00985d03 MOV EAX,0xa8b1b4 */
    c->eip = 0x985d08u; recomp_jump(c, 0x96059du); return;  /* 00985d08 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985d1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b1d8u;  /* 00985d1b MOV EAX,0xa8b1d8 */
    c->eip = 0x985d20u; recomp_jump(c, 0x96059du); return;  /* 00985d20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985d43(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b204u;  /* 00985d43 MOV EAX,0xa8b204 */
    c->eip = 0x985d48u; recomp_jump(c, 0x96059du); return;  /* 00985d48 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985d58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b228u;  /* 00985d58 MOV EAX,0xa8b228 */
    c->eip = 0x985d5du; recomp_jump(c, 0x96059du); return;  /* 00985d5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985d7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b24cu;  /* 00985d7b MOV EAX,0xa8b24c */
    c->eip = 0x985d80u; recomp_jump(c, 0x96059du); return;  /* 00985d80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985d98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b270u;  /* 00985d98 MOV EAX,0xa8b270 */
    c->eip = 0x985d9du; recomp_jump(c, 0x96059du); return;  /* 00985d9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985dbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b294u;  /* 00985dbb MOV EAX,0xa8b294 */
    c->eip = 0x985dc0u; recomp_jump(c, 0x96059du); return;  /* 00985dc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985df7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b2c8u;  /* 00985df7 MOV EAX,0xa8b2c8 */
    c->eip = 0x985dfcu; recomp_jump(c, 0x96059du); return;  /* 00985dfc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985e3c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b304u;  /* 00985e3c MOV EAX,0xa8b304 */
    c->eip = 0x985e41u; recomp_jump(c, 0x96059du); return;  /* 00985e41 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985e58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b328u;  /* 00985e58 MOV EAX,0xa8b328 */
    c->eip = 0x985e5du; recomp_jump(c, 0x96059du); return;  /* 00985e5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985ebb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b374u;  /* 00985ebb MOV EAX,0xa8b374 */
    c->eip = 0x985ec0u; recomp_jump(c, 0x96059du); return;  /* 00985ec0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985eee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b3a8u;  /* 00985eee MOV EAX,0xa8b3a8 */
    c->eip = 0x985ef3u; recomp_jump(c, 0x96059du); return;  /* 00985ef3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985f21(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b3dcu;  /* 00985f21 MOV EAX,0xa8b3dc */
    c->eip = 0x985f26u; recomp_jump(c, 0x96059du); return;  /* 00985f26 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985f3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b400u;  /* 00985f3b MOV EAX,0xa8b400 */
    c->eip = 0x985f40u; recomp_jump(c, 0x96059du); return;  /* 00985f40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985f5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b424u;  /* 00985f5b MOV EAX,0xa8b424 */
    c->eip = 0x985f60u; recomp_jump(c, 0x96059du); return;  /* 00985f60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00985f97(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b458u;  /* 00985f97 MOV EAX,0xa8b458 */
    c->eip = 0x985f9cu; recomp_jump(c, 0x96059du); return;  /* 00985f9c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986003(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b4acu;  /* 00986003 MOV EAX,0xa8b4ac */
    c->eip = 0x986008u; recomp_jump(c, 0x96059du); return;  /* 00986008 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986018(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b4d0u;  /* 00986018 MOV EAX,0xa8b4d0 */
    c->eip = 0x98601du; recomp_jump(c, 0x96059du); return;  /* 0098601d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986040(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b4fcu;  /* 00986040 MOV EAX,0xa8b4fc */
    c->eip = 0x986045u; recomp_jump(c, 0x96059du); return;  /* 00986045 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098605b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b520u;  /* 0098605b MOV EAX,0xa8b520 */
    c->eip = 0x986060u; recomp_jump(c, 0x96059du); return;  /* 00986060 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986078(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b544u;  /* 00986078 MOV EAX,0xa8b544 */
    c->eip = 0x98607du; recomp_jump(c, 0x96059du); return;  /* 0098607d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986098(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b568u;  /* 00986098 MOV EAX,0xa8b568 */
    c->eip = 0x98609du; recomp_jump(c, 0x96059du); return;  /* 0098609d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009860bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b58cu;  /* 009860bb MOV EAX,0xa8b58c */
    c->eip = 0x9860c0u; recomp_jump(c, 0x96059du); return;  /* 009860c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009860f7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b5c0u;  /* 009860f7 MOV EAX,0xa8b5c0 */
    c->eip = 0x9860fcu; recomp_jump(c, 0x96059du); return;  /* 009860fc JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098613c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b5fcu;  /* 0098613c MOV EAX,0xa8b5fc */
    c->eip = 0x986141u; recomp_jump(c, 0x96059du); return;  /* 00986141 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986158(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b620u;  /* 00986158 MOV EAX,0xa8b620 */
    c->eip = 0x98615du; recomp_jump(c, 0x96059du); return;  /* 0098615d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986178(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b644u;  /* 00986178 MOV EAX,0xa8b644 */
    c->eip = 0x98617du; recomp_jump(c, 0x96059du); return;  /* 0098617d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009861a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b670u;  /* 009861a6 MOV EAX,0xa8b670 */
    c->eip = 0x9861abu; recomp_jump(c, 0x96059du); return;  /* 009861ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_009861bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b694u;  /* 009861bb MOV EAX,0xa8b694 */
    c->eip = 0x9861c0u; recomp_jump(c, 0x96059du); return;  /* 009861c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009861e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b6c0u;  /* 009861e3 MOV EAX,0xa8b6c0 */
    c->eip = 0x9861e8u; recomp_jump(c, 0x96059du); return;  /* 009861e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098620e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b6f4u;  /* 0098620e MOV EAX,0xa8b6f4 */
    c->eip = 0x986213u; recomp_jump(c, 0x96059du); return;  /* 00986213 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098624c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b730u;  /* 0098624c MOV EAX,0xa8b730 */
    c->eip = 0x986251u; recomp_jump(c, 0x96059du); return;  /* 00986251 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098626b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b754u;  /* 0098626b MOV EAX,0xa8b754 */
    c->eip = 0x986270u; recomp_jump(c, 0x96059du); return;  /* 00986270 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986293(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b780u;  /* 00986293 MOV EAX,0xa8b780 */
    c->eip = 0x986298u; recomp_jump(c, 0x96059du); return;  /* 00986298 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009862b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b7acu;  /* 009862b3 MOV EAX,0xa8b7ac */
    c->eip = 0x9862b8u; recomp_jump(c, 0x96059du); return;  /* 009862b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009862c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b7d0u;  /* 009862c8 MOV EAX,0xa8b7d0 */
    c->eip = 0x9862cdu; recomp_jump(c, 0x96059du); return;  /* 009862cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009862e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b7f4u;  /* 009862e8 MOV EAX,0xa8b7f4 */
    c->eip = 0x9862edu; recomp_jump(c, 0x96059du); return;  /* 009862ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098630b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b818u;  /* 0098630b MOV EAX,0xa8b818 */
    c->eip = 0x986310u; recomp_jump(c, 0x96059du); return;  /* 00986310 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098632b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b83cu;  /* 0098632b MOV EAX,0xa8b83c */
    c->eip = 0x986330u; recomp_jump(c, 0x96059du); return;  /* 00986330 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986369(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b878u;  /* 00986369 MOV EAX,0xa8b878 */
    c->eip = 0x98636eu; recomp_jump(c, 0x96059du); return;  /* 0098636e JMP 0x96059d */
}
__attribute__((noinline)) void fn_009863b5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b8b4u;  /* 009863b5 MOV EAX,0xa8b8b4 */
    c->eip = 0x9863bau; recomp_jump(c, 0x96059du); return;  /* 009863ba JMP 0x96059d */
}
__attribute__((noinline)) void fn_009863fa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b8f8u;  /* 009863fa MOV EAX,0xa8b8f8 */
    c->eip = 0x9863ffu; recomp_jump(c, 0x96059du); return;  /* 009863ff JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986418(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b91cu;  /* 00986418 MOV EAX,0xa8b91c */
    c->eip = 0x98641du; recomp_jump(c, 0x96059du); return;  /* 0098641d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986451(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b950u;  /* 00986451 MOV EAX,0xa8b950 */
    c->eip = 0x986456u; recomp_jump(c, 0x96059du); return;  /* 00986456 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098646b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b974u;  /* 0098646b MOV EAX,0xa8b974 */
    c->eip = 0x986470u; recomp_jump(c, 0x96059du); return;  /* 00986470 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986488(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b998u;  /* 00986488 MOV EAX,0xa8b998 */
    c->eip = 0x98648du; recomp_jump(c, 0x96059du); return;  /* 0098648d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009864cf(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b9c4u;  /* 009864cf MOV EAX,0xa8b9c4 */
    c->eip = 0x9864d4u; recomp_jump(c, 0x96059du); return;  /* 009864d4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009864e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8b9e8u;  /* 009864e8 MOV EAX,0xa8b9e8 */
    c->eip = 0x9864edu; recomp_jump(c, 0x96059du); return;  /* 009864ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098650b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ba0cu;  /* 0098650b MOV EAX,0xa8ba0c */
    c->eip = 0x986510u; recomp_jump(c, 0x96059du); return;  /* 00986510 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098652b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ba30u;  /* 0098652b MOV EAX,0xa8ba30 */
    c->eip = 0x986530u; recomp_jump(c, 0x96059du); return;  /* 00986530 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098654b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ba54u;  /* 0098654b MOV EAX,0xa8ba54 */
    c->eip = 0x986550u; recomp_jump(c, 0x96059du); return;  /* 00986550 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098656b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ba9cu;  /* 0098656b MOV EAX,0xa8ba9c */
    c->eip = 0x986570u; recomp_jump(c, 0x96059du); return;  /* 00986570 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986588(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ba78u;  /* 00986588 MOV EAX,0xa8ba78 */
    c->eip = 0x98658du; recomp_jump(c, 0x96059du); return;  /* 0098658d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009865ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bac0u;  /* 009865ab MOV EAX,0xa8bac0 */
    c->eip = 0x9865b0u; recomp_jump(c, 0x96059du); return;  /* 009865b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009865cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bae4u;  /* 009865cb MOV EAX,0xa8bae4 */
    c->eip = 0x9865d0u; recomp_jump(c, 0x96059du); return;  /* 009865d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009865eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bb08u;  /* 009865eb MOV EAX,0xa8bb08 */
    c->eip = 0x9865f0u; recomp_jump(c, 0x96059du); return;  /* 009865f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986608(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bb2cu;  /* 00986608 MOV EAX,0xa8bb2c */
    c->eip = 0x98660du; recomp_jump(c, 0x96059du); return;  /* 0098660d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098662b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bb50u;  /* 0098662b MOV EAX,0xa8bb50 */
    c->eip = 0x986630u; recomp_jump(c, 0x96059du); return;  /* 00986630 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986656(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bb7cu;  /* 00986656 MOV EAX,0xa8bb7c */
    c->eip = 0x98665bu; recomp_jump(c, 0x96059du); return;  /* 0098665b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986668(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bba8u;  /* 00986668 MOV EAX,0xa8bba8 */
    c->eip = 0x98666du; recomp_jump(c, 0x96059du); return;  /* 0098666d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009866ba(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bbecu;  /* 009866ba MOV EAX,0xa8bbec */
    c->eip = 0x9866bfu; recomp_jump(c, 0x96059du); return;  /* 009866bf JMP 0x96059d */
}
__attribute__((noinline)) void fn_009866db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bc10u;  /* 009866db MOV EAX,0xa8bc10 */
    c->eip = 0x9866e0u; recomp_jump(c, 0x96059du); return;  /* 009866e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009866fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bc34u;  /* 009866fb MOV EAX,0xa8bc34 */
    c->eip = 0x986700u; recomp_jump(c, 0x96059du); return;  /* 00986700 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098671b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bc58u;  /* 0098671b MOV EAX,0xa8bc58 */
    c->eip = 0x986720u; recomp_jump(c, 0x96059du); return;  /* 00986720 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986743(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bc84u;  /* 00986743 MOV EAX,0xa8bc84 */
    c->eip = 0x986748u; recomp_jump(c, 0x96059du); return;  /* 00986748 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098675b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bca8u;  /* 0098675b MOV EAX,0xa8bca8 */
    c->eip = 0x986760u; recomp_jump(c, 0x96059du); return;  /* 00986760 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986786(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bcd4u;  /* 00986786 MOV EAX,0xa8bcd4 */
    c->eip = 0x98678bu; recomp_jump(c, 0x96059du); return;  /* 0098678b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986798(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bcf8u;  /* 00986798 MOV EAX,0xa8bcf8 */
    c->eip = 0x98679du; recomp_jump(c, 0x96059du); return;  /* 0098679d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009867bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bd1cu;  /* 009867bb MOV EAX,0xa8bd1c */
    c->eip = 0x9867c0u; recomp_jump(c, 0x96059du); return;  /* 009867c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009867db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bd40u;  /* 009867db MOV EAX,0xa8bd40 */
    c->eip = 0x9867e0u; recomp_jump(c, 0x96059du); return;  /* 009867e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009867fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bd64u;  /* 009867fb MOV EAX,0xa8bd64 */
    c->eip = 0x986800u; recomp_jump(c, 0x96059du); return;  /* 00986800 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098682c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bd90u;  /* 0098682c MOV EAX,0xa8bd90 */
    c->eip = 0x986831u; recomp_jump(c, 0x96059du); return;  /* 00986831 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098684e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bdfcu;  /* 0098684e MOV EAX,0xa8bdfc */
    c->eip = 0x986853u; recomp_jump(c, 0x96059du); return;  /* 00986853 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986868(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8be20u;  /* 00986868 MOV EAX,0xa8be20 */
    c->eip = 0x98686du; recomp_jump(c, 0x96059du); return;  /* 0098686d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986888(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8be44u;  /* 00986888 MOV EAX,0xa8be44 */
    c->eip = 0x98688du; recomp_jump(c, 0x96059du); return;  /* 0098688d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009868bc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8be70u;  /* 009868bc MOV EAX,0xa8be70 */
    c->eip = 0x9868c1u; recomp_jump(c, 0x96059du); return;  /* 009868c1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009868d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bdb4u;  /* 009868d8 MOV EAX,0xa8bdb4 */
    c->eip = 0x9868ddu; recomp_jump(c, 0x96059du); return;  /* 009868dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009868f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bdd8u;  /* 009868f8 MOV EAX,0xa8bdd8 */
    c->eip = 0x9868fdu; recomp_jump(c, 0x96059du); return;  /* 009868fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098692c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bea4u;  /* 0098692c MOV EAX,0xa8bea4 */
    c->eip = 0x986931u; recomp_jump(c, 0x96059du); return;  /* 00986931 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098696a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bed8u;  /* 0098696a MOV EAX,0xa8bed8 */
    c->eip = 0x98696fu; recomp_jump(c, 0x96059du); return;  /* 0098696f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986996(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bf0cu;  /* 00986996 MOV EAX,0xa8bf0c */
    c->eip = 0x98699bu; recomp_jump(c, 0x96059du); return;  /* 0098699b JMP 0x96059d */
}
__attribute__((noinline)) void fn_009869ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bf30u;  /* 009869ab MOV EAX,0xa8bf30 */
    c->eip = 0x9869b0u; recomp_jump(c, 0x96059du); return;  /* 009869b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009869ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bf54u;  /* 009869ce MOV EAX,0xa8bf54 */
    c->eip = 0x9869d3u; recomp_jump(c, 0x96059du); return;  /* 009869d3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009869e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bf78u;  /* 009869e8 MOV EAX,0xa8bf78 */
    c->eip = 0x9869edu; recomp_jump(c, 0x96059du); return;  /* 009869ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986a21(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bfacu;  /* 00986a21 MOV EAX,0xa8bfac */
    c->eip = 0x986a26u; recomp_jump(c, 0x96059du); return;  /* 00986a26 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986a3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bfd0u;  /* 00986a3b MOV EAX,0xa8bfd0 */
    c->eip = 0x986a40u; recomp_jump(c, 0x96059du); return;  /* 00986a40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986a5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8bff4u;  /* 00986a5b MOV EAX,0xa8bff4 */
    c->eip = 0x986a60u; recomp_jump(c, 0x96059du); return;  /* 00986a60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986a83(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c020u;  /* 00986a83 MOV EAX,0xa8c020 */
    c->eip = 0x986a88u; recomp_jump(c, 0x96059du); return;  /* 00986a88 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986a98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c044u;  /* 00986a98 MOV EAX,0xa8c044 */
    c->eip = 0x986a9du; recomp_jump(c, 0x96059du); return;  /* 00986a9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986ac3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c070u;  /* 00986ac3 MOV EAX,0xa8c070 */
    c->eip = 0x986ac8u; recomp_jump(c, 0x96059du); return;  /* 00986ac8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986ae3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c09cu;  /* 00986ae3 MOV EAX,0xa8c09c */
    c->eip = 0x986ae8u; recomp_jump(c, 0x96059du); return;  /* 00986ae8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986af8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c0c0u;  /* 00986af8 MOV EAX,0xa8c0c0 */
    c->eip = 0x986afdu; recomp_jump(c, 0x96059du); return;  /* 00986afd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986b20(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c0ecu;  /* 00986b20 MOV EAX,0xa8c0ec */
    c->eip = 0x986b25u; recomp_jump(c, 0x96059du); return;  /* 00986b25 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986b3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c110u;  /* 00986b3b MOV EAX,0xa8c110 */
    c->eip = 0x986b40u; recomp_jump(c, 0x96059du); return;  /* 00986b40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986b5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c134u;  /* 00986b5b MOV EAX,0xa8c134 */
    c->eip = 0x986b60u; recomp_jump(c, 0x96059du); return;  /* 00986b60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986b7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c158u;  /* 00986b7b MOV EAX,0xa8c158 */
    c->eip = 0x986b80u; recomp_jump(c, 0x96059du); return;  /* 00986b80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986b98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c17cu;  /* 00986b98 MOV EAX,0xa8c17c */
    c->eip = 0x986b9du; recomp_jump(c, 0x96059du); return;  /* 00986b9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986bb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c1a0u;  /* 00986bb8 MOV EAX,0xa8c1a0 */
    c->eip = 0x986bbdu; recomp_jump(c, 0x96059du); return;  /* 00986bbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986bf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c1dcu;  /* 00986bf0 MOV EAX,0xa8c1dc */
    c->eip = 0x986bf5u; recomp_jump(c, 0x96059du); return;  /* 00986bf5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986c1e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c210u;  /* 00986c1e MOV EAX,0xa8c210 */
    c->eip = 0x986c23u; recomp_jump(c, 0x96059du); return;  /* 00986c23 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986c3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c234u;  /* 00986c3b MOV EAX,0xa8c234 */
    c->eip = 0x986c40u; recomp_jump(c, 0x96059du); return;  /* 00986c40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986c5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c258u;  /* 00986c5b MOV EAX,0xa8c258 */
    c->eip = 0x986c60u; recomp_jump(c, 0x96059du); return;  /* 00986c60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986c83(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c284u;  /* 00986c83 MOV EAX,0xa8c284 */
    c->eip = 0x986c88u; recomp_jump(c, 0x96059du); return;  /* 00986c88 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986cab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c2b8u;  /* 00986cab MOV EAX,0xa8c2b8 */
    c->eip = 0x986cb0u; recomp_jump(c, 0x96059du); return;  /* 00986cb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986ccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c2dcu;  /* 00986ccb MOV EAX,0xa8c2dc */
    c->eip = 0x986cd0u; recomp_jump(c, 0x96059du); return;  /* 00986cd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986ceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c300u;  /* 00986ceb MOV EAX,0xa8c300 */
    c->eip = 0x986cf0u; recomp_jump(c, 0x96059du); return;  /* 00986cf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986d0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c324u;  /* 00986d0b MOV EAX,0xa8c324 */
    c->eip = 0x986d10u; recomp_jump(c, 0x96059du); return;  /* 00986d10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986d2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c348u;  /* 00986d2b MOV EAX,0xa8c348 */
    c->eip = 0x986d30u; recomp_jump(c, 0x96059du); return;  /* 00986d30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986d4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c36cu;  /* 00986d4b MOV EAX,0xa8c36c */
    c->eip = 0x986d50u; recomp_jump(c, 0x96059du); return;  /* 00986d50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986d6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c390u;  /* 00986d6b MOV EAX,0xa8c390 */
    c->eip = 0x986d70u; recomp_jump(c, 0x96059du); return;  /* 00986d70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986d8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c3b4u;  /* 00986d8b MOV EAX,0xa8c3b4 */
    c->eip = 0x986d90u; recomp_jump(c, 0x96059du); return;  /* 00986d90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986dab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c3d8u;  /* 00986dab MOV EAX,0xa8c3d8 */
    c->eip = 0x986db0u; recomp_jump(c, 0x96059du); return;  /* 00986db0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986dcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c3fcu;  /* 00986dcb MOV EAX,0xa8c3fc */
    c->eip = 0x986dd0u; recomp_jump(c, 0x96059du); return;  /* 00986dd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986deb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c420u;  /* 00986deb MOV EAX,0xa8c420 */
    c->eip = 0x986df0u; recomp_jump(c, 0x96059du); return;  /* 00986df0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986e0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c444u;  /* 00986e0b MOV EAX,0xa8c444 */
    c->eip = 0x986e10u; recomp_jump(c, 0x96059du); return;  /* 00986e10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986e2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c468u;  /* 00986e2b MOV EAX,0xa8c468 */
    c->eip = 0x986e30u; recomp_jump(c, 0x96059du); return;  /* 00986e30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986e4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c48cu;  /* 00986e4b MOV EAX,0xa8c48c */
    c->eip = 0x986e50u; recomp_jump(c, 0x96059du); return;  /* 00986e50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986e6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c4b0u;  /* 00986e6b MOV EAX,0xa8c4b0 */
    c->eip = 0x986e70u; recomp_jump(c, 0x96059du); return;  /* 00986e70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986e8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c4d4u;  /* 00986e8b MOV EAX,0xa8c4d4 */
    c->eip = 0x986e90u; recomp_jump(c, 0x96059du); return;  /* 00986e90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986eab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c4f8u;  /* 00986eab MOV EAX,0xa8c4f8 */
    c->eip = 0x986eb0u; recomp_jump(c, 0x96059du); return;  /* 00986eb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986ecb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c51cu;  /* 00986ecb MOV EAX,0xa8c51c */
    c->eip = 0x986ed0u; recomp_jump(c, 0x96059du); return;  /* 00986ed0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986eeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c540u;  /* 00986eeb MOV EAX,0xa8c540 */
    c->eip = 0x986ef0u; recomp_jump(c, 0x96059du); return;  /* 00986ef0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986f0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c564u;  /* 00986f0b MOV EAX,0xa8c564 */
    c->eip = 0x986f10u; recomp_jump(c, 0x96059du); return;  /* 00986f10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986f2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c588u;  /* 00986f2b MOV EAX,0xa8c588 */
    c->eip = 0x986f30u; recomp_jump(c, 0x96059du); return;  /* 00986f30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986f4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c5acu;  /* 00986f4b MOV EAX,0xa8c5ac */
    c->eip = 0x986f50u; recomp_jump(c, 0x96059du); return;  /* 00986f50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986f6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c5d0u;  /* 00986f6b MOV EAX,0xa8c5d0 */
    c->eip = 0x986f70u; recomp_jump(c, 0x96059du); return;  /* 00986f70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986f8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c5f4u;  /* 00986f8b MOV EAX,0xa8c5f4 */
    c->eip = 0x986f90u; recomp_jump(c, 0x96059du); return;  /* 00986f90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986fab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c618u;  /* 00986fab MOV EAX,0xa8c618 */
    c->eip = 0x986fb0u; recomp_jump(c, 0x96059du); return;  /* 00986fb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986fcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c63cu;  /* 00986fcb MOV EAX,0xa8c63c */
    c->eip = 0x986fd0u; recomp_jump(c, 0x96059du); return;  /* 00986fd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00986feb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c660u;  /* 00986feb MOV EAX,0xa8c660 */
    c->eip = 0x986ff0u; recomp_jump(c, 0x96059du); return;  /* 00986ff0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098700b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c684u;  /* 0098700b MOV EAX,0xa8c684 */
    c->eip = 0x987010u; recomp_jump(c, 0x96059du); return;  /* 00987010 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098702b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c6a8u;  /* 0098702b MOV EAX,0xa8c6a8 */
    c->eip = 0x987030u; recomp_jump(c, 0x96059du); return;  /* 00987030 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098704b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c6ccu;  /* 0098704b MOV EAX,0xa8c6cc */
    c->eip = 0x987050u; recomp_jump(c, 0x96059du); return;  /* 00987050 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098706b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c6f0u;  /* 0098706b MOV EAX,0xa8c6f0 */
    c->eip = 0x987070u; recomp_jump(c, 0x96059du); return;  /* 00987070 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098708b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c714u;  /* 0098708b MOV EAX,0xa8c714 */
    c->eip = 0x987090u; recomp_jump(c, 0x96059du); return;  /* 00987090 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009870ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c738u;  /* 009870ab MOV EAX,0xa8c738 */
    c->eip = 0x9870b0u; recomp_jump(c, 0x96059du); return;  /* 009870b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009870cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c75cu;  /* 009870cb MOV EAX,0xa8c75c */
    c->eip = 0x9870d0u; recomp_jump(c, 0x96059du); return;  /* 009870d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009870eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c780u;  /* 009870eb MOV EAX,0xa8c780 */
    c->eip = 0x9870f0u; recomp_jump(c, 0x96059du); return;  /* 009870f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098710b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c7a4u;  /* 0098710b MOV EAX,0xa8c7a4 */
    c->eip = 0x987110u; recomp_jump(c, 0x96059du); return;  /* 00987110 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098712b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c7c8u;  /* 0098712b MOV EAX,0xa8c7c8 */
    c->eip = 0x987130u; recomp_jump(c, 0x96059du); return;  /* 00987130 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098714b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c7ecu;  /* 0098714b MOV EAX,0xa8c7ec */
    c->eip = 0x987150u; recomp_jump(c, 0x96059du); return;  /* 00987150 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098716b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c810u;  /* 0098716b MOV EAX,0xa8c810 */
    c->eip = 0x987170u; recomp_jump(c, 0x96059du); return;  /* 00987170 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098718b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c834u;  /* 0098718b MOV EAX,0xa8c834 */
    c->eip = 0x987190u; recomp_jump(c, 0x96059du); return;  /* 00987190 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009871ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c858u;  /* 009871ab MOV EAX,0xa8c858 */
    c->eip = 0x9871b0u; recomp_jump(c, 0x96059du); return;  /* 009871b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009871cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c87cu;  /* 009871cb MOV EAX,0xa8c87c */
    c->eip = 0x9871d0u; recomp_jump(c, 0x96059du); return;  /* 009871d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009871eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c8a0u;  /* 009871eb MOV EAX,0xa8c8a0 */
    c->eip = 0x9871f0u; recomp_jump(c, 0x96059du); return;  /* 009871f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098720b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c8c4u;  /* 0098720b MOV EAX,0xa8c8c4 */
    c->eip = 0x987210u; recomp_jump(c, 0x96059du); return;  /* 00987210 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098722b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c8e8u;  /* 0098722b MOV EAX,0xa8c8e8 */
    c->eip = 0x987230u; recomp_jump(c, 0x96059du); return;  /* 00987230 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098724b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c90cu;  /* 0098724b MOV EAX,0xa8c90c */
    c->eip = 0x987250u; recomp_jump(c, 0x96059du); return;  /* 00987250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098726b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c930u;  /* 0098726b MOV EAX,0xa8c930 */
    c->eip = 0x987270u; recomp_jump(c, 0x96059du); return;  /* 00987270 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098728b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c954u;  /* 0098728b MOV EAX,0xa8c954 */
    c->eip = 0x987290u; recomp_jump(c, 0x96059du); return;  /* 00987290 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009872ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c978u;  /* 009872ab MOV EAX,0xa8c978 */
    c->eip = 0x9872b0u; recomp_jump(c, 0x96059du); return;  /* 009872b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009872ea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c9a4u;  /* 009872ea MOV EAX,0xa8c9a4 */
    c->eip = 0x9872efu; recomp_jump(c, 0x96059du); return;  /* 009872ef JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987308(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c9c8u;  /* 00987308 MOV EAX,0xa8c9c8 */
    c->eip = 0x98730du; recomp_jump(c, 0x96059du); return;  /* 0098730d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987341(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8c9fcu;  /* 00987341 MOV EAX,0xa8c9fc */
    c->eip = 0x987346u; recomp_jump(c, 0x96059du); return;  /* 00987346 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987360(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ca28u;  /* 00987360 MOV EAX,0xa8ca28 */
    c->eip = 0x987365u; recomp_jump(c, 0x96059du); return;  /* 00987365 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098737b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ca4cu;  /* 0098737b MOV EAX,0xa8ca4c */
    c->eip = 0x987380u; recomp_jump(c, 0x96059du); return;  /* 00987380 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987398(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ca70u;  /* 00987398 MOV EAX,0xa8ca70 */
    c->eip = 0x98739du; recomp_jump(c, 0x96059du); return;  /* 0098739d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009873bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ca94u;  /* 009873bb MOV EAX,0xa8ca94 */
    c->eip = 0x9873c0u; recomp_jump(c, 0x96059du); return;  /* 009873c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009873d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cab8u;  /* 009873d8 MOV EAX,0xa8cab8 */
    c->eip = 0x9873ddu; recomp_jump(c, 0x96059du); return;  /* 009873dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987406(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cae4u;  /* 00987406 MOV EAX,0xa8cae4 */
    c->eip = 0x98740bu; recomp_jump(c, 0x96059du); return;  /* 0098740b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098741b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cb08u;  /* 0098741b MOV EAX,0xa8cb08 */
    c->eip = 0x987420u; recomp_jump(c, 0x96059du); return;  /* 00987420 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987438(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cb2cu;  /* 00987438 MOV EAX,0xa8cb2c */
    c->eip = 0x98743du; recomp_jump(c, 0x96059du); return;  /* 0098743d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987479(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cb68u;  /* 00987479 MOV EAX,0xa8cb68 */
    c->eip = 0x98747eu; recomp_jump(c, 0x96059du); return;  /* 0098747e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098749b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cb8cu;  /* 0098749b MOV EAX,0xa8cb8c */
    c->eip = 0x9874a0u; recomp_jump(c, 0x96059du); return;  /* 009874a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009874ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cbc0u;  /* 009874ce MOV EAX,0xa8cbc0 */
    c->eip = 0x9874d3u; recomp_jump(c, 0x96059du); return;  /* 009874d3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009874f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cbecu;  /* 009874f0 MOV EAX,0xa8cbec */
    c->eip = 0x9874f5u; recomp_jump(c, 0x96059du); return;  /* 009874f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987508(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cc10u;  /* 00987508 MOV EAX,0xa8cc10 */
    c->eip = 0x98750du; recomp_jump(c, 0x96059du); return;  /* 0098750d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098753e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cc5cu;  /* 0098753e MOV EAX,0xa8cc5c */
    c->eip = 0x987543u; recomp_jump(c, 0x96059du); return;  /* 00987543 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987558(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cc80u;  /* 00987558 MOV EAX,0xa8cc80 */
    c->eip = 0x98755du; recomp_jump(c, 0x96059du); return;  /* 0098755d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987589(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ccacu;  /* 00987589 MOV EAX,0xa8ccac */
    c->eip = 0x98758eu; recomp_jump(c, 0x96059du); return;  /* 0098758e JMP 0x96059d */
}
__attribute__((noinline)) void fn_009875b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ccd8u;  /* 009875b6 MOV EAX,0xa8ccd8 */
    c->eip = 0x9875bbu; recomp_jump(c, 0x96059du); return;  /* 009875bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009875d3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cd04u;  /* 009875d3 MOV EAX,0xa8cd04 */
    c->eip = 0x9875d8u; recomp_jump(c, 0x96059du); return;  /* 009875d8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009875f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cd80u;  /* 009875f6 MOV EAX,0xa8cd80 */
    c->eip = 0x9875fbu; recomp_jump(c, 0x96059du); return;  /* 009875fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987616(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cd30u;  /* 00987616 MOV EAX,0xa8cd30 */
    c->eip = 0x98761bu; recomp_jump(c, 0x96059du); return;  /* 0098761b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987628(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cd54u;  /* 00987628 MOV EAX,0xa8cd54 */
    c->eip = 0x98762du; recomp_jump(c, 0x96059du); return;  /* 0098762d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098764b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cda4u;  /* 0098764b MOV EAX,0xa8cda4 */
    c->eip = 0x987650u; recomp_jump(c, 0x96059du); return;  /* 00987650 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098766b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cdc8u;  /* 0098766b MOV EAX,0xa8cdc8 */
    c->eip = 0x987670u; recomp_jump(c, 0x96059du); return;  /* 00987670 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009876ac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ce04u;  /* 009876ac MOV EAX,0xa8ce04 */
    c->eip = 0x9876b1u; recomp_jump(c, 0x96059du); return;  /* 009876b1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009876cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ce28u;  /* 009876cb MOV EAX,0xa8ce28 */
    c->eip = 0x9876d0u; recomp_jump(c, 0x96059du); return;  /* 009876d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009876eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ce4cu;  /* 009876eb MOV EAX,0xa8ce4c */
    c->eip = 0x9876f0u; recomp_jump(c, 0x96059du); return;  /* 009876f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098770b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ce70u;  /* 0098770b MOV EAX,0xa8ce70 */
    c->eip = 0x987710u; recomp_jump(c, 0x96059du); return;  /* 00987710 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987728(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ce94u;  /* 00987728 MOV EAX,0xa8ce94 */
    c->eip = 0x98772du; recomp_jump(c, 0x96059du); return;  /* 0098772d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098776c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ced0u;  /* 0098776c MOV EAX,0xa8ced0 */
    c->eip = 0x987771u; recomp_jump(c, 0x96059du); return;  /* 00987771 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098779b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cf04u;  /* 0098779b MOV EAX,0xa8cf04 */
    c->eip = 0x9877a0u; recomp_jump(c, 0x96059du); return;  /* 009877a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009877dc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cf38u;  /* 009877dc MOV EAX,0xa8cf38 */
    c->eip = 0x9877e1u; recomp_jump(c, 0x96059du); return;  /* 009877e1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987800(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cf64u;  /* 00987800 MOV EAX,0xa8cf64 */
    c->eip = 0x987805u; recomp_jump(c, 0x96059du); return;  /* 00987805 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987820(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cf90u;  /* 00987820 MOV EAX,0xa8cf90 */
    c->eip = 0x987825u; recomp_jump(c, 0x96059du); return;  /* 00987825 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987854(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cfc4u;  /* 00987854 MOV EAX,0xa8cfc4 */
    c->eip = 0x987859u; recomp_jump(c, 0x96059du); return;  /* 00987859 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987868(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8cfe8u;  /* 00987868 MOV EAX,0xa8cfe8 */
    c->eip = 0x98786du; recomp_jump(c, 0x96059du); return;  /* 0098786d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987888(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d00cu;  /* 00987888 MOV EAX,0xa8d00c */
    c->eip = 0x98788du; recomp_jump(c, 0x96059du); return;  /* 0098788d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009878d4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d050u;  /* 009878d4 MOV EAX,0xa8d050 */
    c->eip = 0x9878d9u; recomp_jump(c, 0x96059du); return;  /* 009878d9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009878eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d074u;  /* 009878eb MOV EAX,0xa8d074 */
    c->eip = 0x9878f0u; recomp_jump(c, 0x96059du); return;  /* 009878f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987913(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d0a0u;  /* 00987913 MOV EAX,0xa8d0a0 */
    c->eip = 0x987918u; recomp_jump(c, 0x96059du); return;  /* 00987918 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987928(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d0c4u;  /* 00987928 MOV EAX,0xa8d0c4 */
    c->eip = 0x98792du; recomp_jump(c, 0x96059du); return;  /* 0098792d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987956(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d0f0u;  /* 00987956 MOV EAX,0xa8d0f0 */
    c->eip = 0x98795bu; recomp_jump(c, 0x96059du); return;  /* 0098795b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098796b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d114u;  /* 0098796b MOV EAX,0xa8d114 */
    c->eip = 0x987970u; recomp_jump(c, 0x96059du); return;  /* 00987970 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098798b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d138u;  /* 0098798b MOV EAX,0xa8d138 */
    c->eip = 0x987990u; recomp_jump(c, 0x96059du); return;  /* 00987990 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009879a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d15cu;  /* 009879a8 MOV EAX,0xa8d15c */
    c->eip = 0x9879adu; recomp_jump(c, 0x96059du); return;  /* 009879ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009879cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d180u;  /* 009879cb MOV EAX,0xa8d180 */
    c->eip = 0x9879d0u; recomp_jump(c, 0x96059du); return;  /* 009879d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009879eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d1a4u;  /* 009879eb MOV EAX,0xa8d1a4 */
    c->eip = 0x9879f0u; recomp_jump(c, 0x96059du); return;  /* 009879f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987a34(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d1e0u;  /* 00987a34 MOV EAX,0xa8d1e0 */
    c->eip = 0x987a39u; recomp_jump(c, 0x96059du); return;  /* 00987a39 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987a61(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d20cu;  /* 00987a61 MOV EAX,0xa8d20c */
    c->eip = 0x987a66u; recomp_jump(c, 0x96059du); return;  /* 00987a66 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987a78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d230u;  /* 00987a78 MOV EAX,0xa8d230 */
    c->eip = 0x987a7du; recomp_jump(c, 0x96059du); return;  /* 00987a7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987a9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d254u;  /* 00987a9b MOV EAX,0xa8d254 */
    c->eip = 0x987aa0u; recomp_jump(c, 0x96059du); return;  /* 00987aa0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987acb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d288u;  /* 00987acb MOV EAX,0xa8d288 */
    c->eip = 0x987ad0u; recomp_jump(c, 0x96059du); return;  /* 00987ad0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987b09(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d2bcu;  /* 00987b09 MOV EAX,0xa8d2bc */
    c->eip = 0x987b0eu; recomp_jump(c, 0x96059du); return;  /* 00987b0e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987b28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d2e0u;  /* 00987b28 MOV EAX,0xa8d2e0 */
    c->eip = 0x987b2du; recomp_jump(c, 0x96059du); return;  /* 00987b2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987b50(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d30cu;  /* 00987b50 MOV EAX,0xa8d30c */
    c->eip = 0x987b55u; recomp_jump(c, 0x96059du); return;  /* 00987b55 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987b68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d330u;  /* 00987b68 MOV EAX,0xa8d330 */
    c->eip = 0x987b6du; recomp_jump(c, 0x96059du); return;  /* 00987b6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987bb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d36cu;  /* 00987bb1 MOV EAX,0xa8d36c */
    c->eip = 0x987bb6u; recomp_jump(c, 0x96059du); return;  /* 00987bb6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987be9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d3a0u;  /* 00987be9 MOV EAX,0xa8d3a0 */
    c->eip = 0x987beeu; recomp_jump(c, 0x96059du); return;  /* 00987bee JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987c08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d3c4u;  /* 00987c08 MOV EAX,0xa8d3c4 */
    c->eip = 0x987c0du; recomp_jump(c, 0x96059du); return;  /* 00987c0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987c4c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d400u;  /* 00987c4c MOV EAX,0xa8d400 */
    c->eip = 0x987c51u; recomp_jump(c, 0x96059du); return;  /* 00987c51 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987c6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d424u;  /* 00987c6b MOV EAX,0xa8d424 */
    c->eip = 0x987c70u; recomp_jump(c, 0x96059du); return;  /* 00987c70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987c88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d448u;  /* 00987c88 MOV EAX,0xa8d448 */
    c->eip = 0x987c8du; recomp_jump(c, 0x96059du); return;  /* 00987c8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987cab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d46cu;  /* 00987cab MOV EAX,0xa8d46c */
    c->eip = 0x987cb0u; recomp_jump(c, 0x96059du); return;  /* 00987cb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987ccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d490u;  /* 00987ccb MOV EAX,0xa8d490 */
    c->eip = 0x987cd0u; recomp_jump(c, 0x96059du); return;  /* 00987cd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987ceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d4b4u;  /* 00987ceb MOV EAX,0xa8d4b4 */
    c->eip = 0x987cf0u; recomp_jump(c, 0x96059du); return;  /* 00987cf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987d08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d4fcu;  /* 00987d08 MOV EAX,0xa8d4fc */
    c->eip = 0x987d0du; recomp_jump(c, 0x96059du); return;  /* 00987d0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987d3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d530u;  /* 00987d3b MOV EAX,0xa8d530 */
    c->eip = 0x987d40u; recomp_jump(c, 0x96059du); return;  /* 00987d40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987d79(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d564u;  /* 00987d79 MOV EAX,0xa8d564 */
    c->eip = 0x987d7eu; recomp_jump(c, 0x96059du); return;  /* 00987d7e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987d98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d588u;  /* 00987d98 MOV EAX,0xa8d588 */
    c->eip = 0x987d9du; recomp_jump(c, 0x96059du); return;  /* 00987d9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987def(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d5d4u;  /* 00987def MOV EAX,0xa8d5d4 */
    c->eip = 0x987df4u; recomp_jump(c, 0x96059du); return;  /* 00987df4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987e08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d4d8u;  /* 00987e08 MOV EAX,0xa8d4d8 */
    c->eip = 0x987e0du; recomp_jump(c, 0x96059du); return;  /* 00987e0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987e33(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d600u;  /* 00987e33 MOV EAX,0xa8d600 */
    c->eip = 0x987e38u; recomp_jump(c, 0x96059du); return;  /* 00987e38 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987e48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d624u;  /* 00987e48 MOV EAX,0xa8d624 */
    c->eip = 0x987e4du; recomp_jump(c, 0x96059du); return;  /* 00987e4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987e89(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d670u;  /* 00987e89 MOV EAX,0xa8d670 */
    c->eip = 0x987e8eu; recomp_jump(c, 0x96059du); return;  /* 00987e8e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987eea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d6d4u;  /* 00987eea MOV EAX,0xa8d6d4 */
    c->eip = 0x987eefu; recomp_jump(c, 0x96059du); return;  /* 00987eef JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987f08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d6f8u;  /* 00987f08 MOV EAX,0xa8d6f8 */
    c->eip = 0x987f0du; recomp_jump(c, 0x96059du); return;  /* 00987f0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987f3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d72cu;  /* 00987f3b MOV EAX,0xa8d72c */
    c->eip = 0x987f40u; recomp_jump(c, 0x96059du); return;  /* 00987f40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987f5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d750u;  /* 00987f5b MOV EAX,0xa8d750 */
    c->eip = 0x987f60u; recomp_jump(c, 0x96059du); return;  /* 00987f60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987f91(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d77cu;  /* 00987f91 MOV EAX,0xa8d77c */
    c->eip = 0x987f96u; recomp_jump(c, 0x96059du); return;  /* 00987f96 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987fa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d7a0u;  /* 00987fa8 MOV EAX,0xa8d7a0 */
    c->eip = 0x987fadu; recomp_jump(c, 0x96059du); return;  /* 00987fad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00987fe7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d7d4u;  /* 00987fe7 MOV EAX,0xa8d7d4 */
    c->eip = 0x987fecu; recomp_jump(c, 0x96059du); return;  /* 00987fec JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988024(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d808u;  /* 00988024 MOV EAX,0xa8d808 */
    c->eip = 0x988029u; recomp_jump(c, 0x96059du); return;  /* 00988029 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988046(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d834u;  /* 00988046 MOV EAX,0xa8d834 */
    c->eip = 0x98804bu; recomp_jump(c, 0x96059du); return;  /* 0098804b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098805b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d858u;  /* 0098805b MOV EAX,0xa8d858 */
    c->eip = 0x988060u; recomp_jump(c, 0x96059du); return;  /* 00988060 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988078(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d87cu;  /* 00988078 MOV EAX,0xa8d87c */
    c->eip = 0x98807du; recomp_jump(c, 0x96059du); return;  /* 0098807d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098809b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d8a0u;  /* 0098809b MOV EAX,0xa8d8a0 */
    c->eip = 0x9880a0u; recomp_jump(c, 0x96059du); return;  /* 009880a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009880cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d8d4u;  /* 009880cb MOV EAX,0xa8d8d4 */
    c->eip = 0x9880d0u; recomp_jump(c, 0x96059du); return;  /* 009880d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009880fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d908u;  /* 009880fb MOV EAX,0xa8d908 */
    c->eip = 0x988100u; recomp_jump(c, 0x96059du); return;  /* 00988100 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988118(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d92cu;  /* 00988118 MOV EAX,0xa8d92c */
    c->eip = 0x98811du; recomp_jump(c, 0x96059du); return;  /* 0098811d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988138(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d950u;  /* 00988138 MOV EAX,0xa8d950 */
    c->eip = 0x98813du; recomp_jump(c, 0x96059du); return;  /* 0098813d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098815b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d974u;  /* 0098815b MOV EAX,0xa8d974 */
    c->eip = 0x988160u; recomp_jump(c, 0x96059du); return;  /* 00988160 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988178(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d998u;  /* 00988178 MOV EAX,0xa8d998 */
    c->eip = 0x98817du; recomp_jump(c, 0x96059du); return;  /* 0098817d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988198(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d9bcu;  /* 00988198 MOV EAX,0xa8d9bc */
    c->eip = 0x98819du; recomp_jump(c, 0x96059du); return;  /* 0098819d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009881d7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8d9f0u;  /* 009881d7 MOV EAX,0xa8d9f0 */
    c->eip = 0x9881dcu; recomp_jump(c, 0x96059du); return;  /* 009881dc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988209(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8da1cu;  /* 00988209 MOV EAX,0xa8da1c */
    c->eip = 0x98820eu; recomp_jump(c, 0x96059du); return;  /* 0098820e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988233(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8da48u;  /* 00988233 MOV EAX,0xa8da48 */
    c->eip = 0x988238u; recomp_jump(c, 0x96059du); return;  /* 00988238 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098824b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8da6cu;  /* 0098824b MOV EAX,0xa8da6c */
    c->eip = 0x988250u; recomp_jump(c, 0x96059du); return;  /* 00988250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098826b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8da90u;  /* 0098826b MOV EAX,0xa8da90 */
    c->eip = 0x988270u; recomp_jump(c, 0x96059du); return;  /* 00988270 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988288(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dab4u;  /* 00988288 MOV EAX,0xa8dab4 */
    c->eip = 0x98828du; recomp_jump(c, 0x96059du); return;  /* 0098828d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009882ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dad8u;  /* 009882ab MOV EAX,0xa8dad8 */
    c->eip = 0x9882b0u; recomp_jump(c, 0x96059du); return;  /* 009882b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009882c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dafcu;  /* 009882c8 MOV EAX,0xa8dafc */
    c->eip = 0x9882cdu; recomp_jump(c, 0x96059du); return;  /* 009882cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009882e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8db20u;  /* 009882e8 MOV EAX,0xa8db20 */
    c->eip = 0x9882edu; recomp_jump(c, 0x96059du); return;  /* 009882ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988308(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8db44u;  /* 00988308 MOV EAX,0xa8db44 */
    c->eip = 0x98830du; recomp_jump(c, 0x96059du); return;  /* 0098830d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988328(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8db68u;  /* 00988328 MOV EAX,0xa8db68 */
    c->eip = 0x98832du; recomp_jump(c, 0x96059du); return;  /* 0098832d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988348(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8db8cu;  /* 00988348 MOV EAX,0xa8db8c */
    c->eip = 0x98834du; recomp_jump(c, 0x96059du); return;  /* 0098834d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988368(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dbd4u;  /* 00988368 MOV EAX,0xa8dbd4 */
    c->eip = 0x98836du; recomp_jump(c, 0x96059du); return;  /* 0098836d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098838b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dbf8u;  /* 0098838b MOV EAX,0xa8dbf8 */
    c->eip = 0x988390u; recomp_jump(c, 0x96059du); return;  /* 00988390 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988402(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dc5cu;  /* 00988402 MOV EAX,0xa8dc5c */
    c->eip = 0x988407u; recomp_jump(c, 0x96059du); return;  /* 00988407 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988472(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dcb0u;  /* 00988472 MOV EAX,0xa8dcb0 */
    c->eip = 0x988477u; recomp_jump(c, 0x96059du); return;  /* 00988477 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988488(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dbb0u;  /* 00988488 MOV EAX,0xa8dbb0 */
    c->eip = 0x98848du; recomp_jump(c, 0x96059du); return;  /* 0098848d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009884ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dcd4u;  /* 009884ab MOV EAX,0xa8dcd4 */
    c->eip = 0x9884b0u; recomp_jump(c, 0x96059du); return;  /* 009884b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009884cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dcf8u;  /* 009884cb MOV EAX,0xa8dcf8 */
    c->eip = 0x9884d0u; recomp_jump(c, 0x96059du); return;  /* 009884d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009884f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dd24u;  /* 009884f6 MOV EAX,0xa8dd24 */
    c->eip = 0x9884fbu; recomp_jump(c, 0x96059du); return;  /* 009884fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988508(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dd48u;  /* 00988508 MOV EAX,0xa8dd48 */
    c->eip = 0x98850du; recomp_jump(c, 0x96059du); return;  /* 0098850d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988528(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dd6cu;  /* 00988528 MOV EAX,0xa8dd6c */
    c->eip = 0x98852du; recomp_jump(c, 0x96059du); return;  /* 0098852d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098854b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dd90u;  /* 0098854b MOV EAX,0xa8dd90 */
    c->eip = 0x988550u; recomp_jump(c, 0x96059du); return;  /* 00988550 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098856b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ddb4u;  /* 0098856b MOV EAX,0xa8ddb4 */
    c->eip = 0x988570u; recomp_jump(c, 0x96059du); return;  /* 00988570 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098858b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ddd8u;  /* 0098858b MOV EAX,0xa8ddd8 */
    c->eip = 0x988590u; recomp_jump(c, 0x96059du); return;  /* 00988590 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009885a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ddfcu;  /* 009885a8 MOV EAX,0xa8ddfc */
    c->eip = 0x9885adu; recomp_jump(c, 0x96059du); return;  /* 009885ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009885c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8de20u;  /* 009885c8 MOV EAX,0xa8de20 */
    c->eip = 0x9885cdu; recomp_jump(c, 0x96059du); return;  /* 009885cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009885eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8de44u;  /* 009885eb MOV EAX,0xa8de44 */
    c->eip = 0x9885f0u; recomp_jump(c, 0x96059du); return;  /* 009885f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988608(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8de68u;  /* 00988608 MOV EAX,0xa8de68 */
    c->eip = 0x98860du; recomp_jump(c, 0x96059du); return;  /* 0098860d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988641(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8de94u;  /* 00988641 MOV EAX,0xa8de94 */
    c->eip = 0x988646u; recomp_jump(c, 0x96059du); return;  /* 00988646 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988658(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8deb8u;  /* 00988658 MOV EAX,0xa8deb8 */
    c->eip = 0x98865du; recomp_jump(c, 0x96059du); return;  /* 0098865d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988686(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dee4u;  /* 00988686 MOV EAX,0xa8dee4 */
    c->eip = 0x98868bu; recomp_jump(c, 0x96059du); return;  /* 0098868b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098869b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8df08u;  /* 0098869b MOV EAX,0xa8df08 */
    c->eip = 0x9886a0u; recomp_jump(c, 0x96059du); return;  /* 009886a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009886e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8df4cu;  /* 009886e4 MOV EAX,0xa8df4c */
    c->eip = 0x9886e9u; recomp_jump(c, 0x96059du); return;  /* 009886e9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988703(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8df78u;  /* 00988703 MOV EAX,0xa8df78 */
    c->eip = 0x988708u; recomp_jump(c, 0x96059du); return;  /* 00988708 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988726(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dfa4u;  /* 00988726 MOV EAX,0xa8dfa4 */
    c->eip = 0x98872bu; recomp_jump(c, 0x96059du); return;  /* 0098872b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988772(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8dff0u;  /* 00988772 MOV EAX,0xa8dff0 */
    c->eip = 0x988777u; recomp_jump(c, 0x96059du); return;  /* 00988777 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988790(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e01cu;  /* 00988790 MOV EAX,0xa8e01c */
    c->eip = 0x988795u; recomp_jump(c, 0x96059du); return;  /* 00988795 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009887b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e048u;  /* 009887b6 MOV EAX,0xa8e048 */
    c->eip = 0x9887bbu; recomp_jump(c, 0x96059du); return;  /* 009887bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009887de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e07cu;  /* 009887de MOV EAX,0xa8e07c */
    c->eip = 0x9887e3u; recomp_jump(c, 0x96059du); return;  /* 009887e3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988808(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e0b0u;  /* 00988808 MOV EAX,0xa8e0b0 */
    c->eip = 0x98880du; recomp_jump(c, 0x96059du); return;  /* 0098880d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098884c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e0e4u;  /* 0098884c MOV EAX,0xa8e0e4 */
    c->eip = 0x988851u; recomp_jump(c, 0x96059du); return;  /* 00988851 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988891(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e120u;  /* 00988891 MOV EAX,0xa8e120 */
    c->eip = 0x988896u; recomp_jump(c, 0x96059du); return;  /* 00988896 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009888a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e144u;  /* 009888a8 MOV EAX,0xa8e144 */
    c->eip = 0x9888adu; recomp_jump(c, 0x96059du); return;  /* 009888ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009888cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e168u;  /* 009888cb MOV EAX,0xa8e168 */
    c->eip = 0x9888d0u; recomp_jump(c, 0x96059du); return;  /* 009888d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009888f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e194u;  /* 009888f0 MOV EAX,0xa8e194 */
    c->eip = 0x9888f5u; recomp_jump(c, 0x96059du); return;  /* 009888f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988913(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e1c0u;  /* 00988913 MOV EAX,0xa8e1c0 */
    c->eip = 0x988918u; recomp_jump(c, 0x96059du); return;  /* 00988918 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098895f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e20cu;  /* 0098895f MOV EAX,0xa8e20c */
    c->eip = 0x988964u; recomp_jump(c, 0x96059du); return;  /* 00988964 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988978(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e230u;  /* 00988978 MOV EAX,0xa8e230 */
    c->eip = 0x98897du; recomp_jump(c, 0x96059du); return;  /* 0098897d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098899b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e254u;  /* 0098899b MOV EAX,0xa8e254 */
    c->eip = 0x9889a0u; recomp_jump(c, 0x96059du); return;  /* 009889a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009889b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e278u;  /* 009889b8 MOV EAX,0xa8e278 */
    c->eip = 0x9889bdu; recomp_jump(c, 0x96059du); return;  /* 009889bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009889db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e29cu;  /* 009889db MOV EAX,0xa8e29c */
    c->eip = 0x9889e0u; recomp_jump(c, 0x96059du); return;  /* 009889e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009889f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e2c0u;  /* 009889f8 MOV EAX,0xa8e2c0 */
    c->eip = 0x9889fdu; recomp_jump(c, 0x96059du); return;  /* 009889fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988a60(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e314u;  /* 00988a60 MOV EAX,0xa8e314 */
    c->eip = 0x988a65u; recomp_jump(c, 0x96059du); return;  /* 00988a65 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988a7e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e338u;  /* 00988a7e MOV EAX,0xa8e338 */
    c->eip = 0x988a83u; recomp_jump(c, 0x96059du); return;  /* 00988a83 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988a9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e35cu;  /* 00988a9b MOV EAX,0xa8e35c */
    c->eip = 0x988aa0u; recomp_jump(c, 0x96059du); return;  /* 00988aa0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988b4c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e3b0u;  /* 00988b4c MOV EAX,0xa8e3b0 */
    c->eip = 0x988b51u; recomp_jump(c, 0x96059du); return;  /* 00988b51 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988b68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e3d4u;  /* 00988b68 MOV EAX,0xa8e3d4 */
    c->eip = 0x988b6du; recomp_jump(c, 0x96059du); return;  /* 00988b6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988b8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e3f8u;  /* 00988b8b MOV EAX,0xa8e3f8 */
    c->eip = 0x988b90u; recomp_jump(c, 0x96059du); return;  /* 00988b90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988bd7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e43cu;  /* 00988bd7 MOV EAX,0xa8e43c */
    c->eip = 0x988bdcu; recomp_jump(c, 0x96059du); return;  /* 00988bdc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988c03(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e468u;  /* 00988c03 MOV EAX,0xa8e468 */
    c->eip = 0x988c08u; recomp_jump(c, 0x96059du); return;  /* 00988c08 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988c26(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e494u;  /* 00988c26 MOV EAX,0xa8e494 */
    c->eip = 0x988c2bu; recomp_jump(c, 0x96059du); return;  /* 00988c2b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988c3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e4b8u;  /* 00988c3b MOV EAX,0xa8e4b8 */
    c->eip = 0x988c40u; recomp_jump(c, 0x96059du); return;  /* 00988c40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988ca5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e514u;  /* 00988ca5 MOV EAX,0xa8e514 */
    c->eip = 0x988caau; recomp_jump(c, 0x96059du); return;  /* 00988caa JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988cbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e538u;  /* 00988cbb MOV EAX,0xa8e538 */
    c->eip = 0x988cc0u; recomp_jump(c, 0x96059du); return;  /* 00988cc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988ce3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e564u;  /* 00988ce3 MOV EAX,0xa8e564 */
    c->eip = 0x988ce8u; recomp_jump(c, 0x96059du); return;  /* 00988ce8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988d56(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e5b8u;  /* 00988d56 MOV EAX,0xa8e5b8 */
    c->eip = 0x988d5bu; recomp_jump(c, 0x96059du); return;  /* 00988d5b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988d6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e5dcu;  /* 00988d6b MOV EAX,0xa8e5dc */
    c->eip = 0x988d70u; recomp_jump(c, 0x96059du); return;  /* 00988d70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988d8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e600u;  /* 00988d8b MOV EAX,0xa8e600 */
    c->eip = 0x988d90u; recomp_jump(c, 0x96059du); return;  /* 00988d90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988db3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e62cu;  /* 00988db3 MOV EAX,0xa8e62c */
    c->eip = 0x988db8u; recomp_jump(c, 0x96059du); return;  /* 00988db8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988de1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e658u;  /* 00988de1 MOV EAX,0xa8e658 */
    c->eip = 0x988de6u; recomp_jump(c, 0x96059du); return;  /* 00988de6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988df8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e67cu;  /* 00988df8 MOV EAX,0xa8e67c */
    c->eip = 0x988dfdu; recomp_jump(c, 0x96059du); return;  /* 00988dfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988e23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e6a8u;  /* 00988e23 MOV EAX,0xa8e6a8 */
    c->eip = 0x988e28u; recomp_jump(c, 0x96059du); return;  /* 00988e28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988e38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e6ccu;  /* 00988e38 MOV EAX,0xa8e6cc */
    c->eip = 0x988e3du; recomp_jump(c, 0x96059du); return;  /* 00988e3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988e5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e6f0u;  /* 00988e5b MOV EAX,0xa8e6f0 */
    c->eip = 0x988e60u; recomp_jump(c, 0x96059du); return;  /* 00988e60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988e7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e714u;  /* 00988e7b MOV EAX,0xa8e714 */
    c->eip = 0x988e80u; recomp_jump(c, 0x96059du); return;  /* 00988e80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988ea9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e738u;  /* 00988ea9 MOV EAX,0xa8e738 */
    c->eip = 0x988eaeu; recomp_jump(c, 0x96059du); return;  /* 00988eae JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988ecb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e75cu;  /* 00988ecb MOV EAX,0xa8e75c */
    c->eip = 0x988ed0u; recomp_jump(c, 0x96059du); return;  /* 00988ed0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988ee8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e780u;  /* 00988ee8 MOV EAX,0xa8e780 */
    c->eip = 0x988eedu; recomp_jump(c, 0x96059du); return;  /* 00988eed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988f0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e7a4u;  /* 00988f0b MOV EAX,0xa8e7a4 */
    c->eip = 0x988f10u; recomp_jump(c, 0x96059du); return;  /* 00988f10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988f2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e7c8u;  /* 00988f2b MOV EAX,0xa8e7c8 */
    c->eip = 0x988f30u; recomp_jump(c, 0x96059du); return;  /* 00988f30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988f4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e7ecu;  /* 00988f4b MOV EAX,0xa8e7ec */
    c->eip = 0x988f50u; recomp_jump(c, 0x96059du); return;  /* 00988f50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988f68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e810u;  /* 00988f68 MOV EAX,0xa8e810 */
    c->eip = 0x988f6du; recomp_jump(c, 0x96059du); return;  /* 00988f6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988f88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e834u;  /* 00988f88 MOV EAX,0xa8e834 */
    c->eip = 0x988f8du; recomp_jump(c, 0x96059du); return;  /* 00988f8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988fa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e858u;  /* 00988fa8 MOV EAX,0xa8e858 */
    c->eip = 0x988fadu; recomp_jump(c, 0x96059du); return;  /* 00988fad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988fc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e87cu;  /* 00988fc8 MOV EAX,0xa8e87c */
    c->eip = 0x988fcdu; recomp_jump(c, 0x96059du); return;  /* 00988fcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00988feb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e8a0u;  /* 00988feb MOV EAX,0xa8e8a0 */
    c->eip = 0x988ff0u; recomp_jump(c, 0x96059du); return;  /* 00988ff0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098900b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e8c4u;  /* 0098900b MOV EAX,0xa8e8c4 */
    c->eip = 0x989010u; recomp_jump(c, 0x96059du); return;  /* 00989010 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098902b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e8e8u;  /* 0098902b MOV EAX,0xa8e8e8 */
    c->eip = 0x989030u; recomp_jump(c, 0x96059du); return;  /* 00989030 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098904b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e90cu;  /* 0098904b MOV EAX,0xa8e90c */
    c->eip = 0x989050u; recomp_jump(c, 0x96059du); return;  /* 00989050 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098906b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e930u;  /* 0098906b MOV EAX,0xa8e930 */
    c->eip = 0x989070u; recomp_jump(c, 0x96059du); return;  /* 00989070 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098908b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e954u;  /* 0098908b MOV EAX,0xa8e954 */
    c->eip = 0x989090u; recomp_jump(c, 0x96059du); return;  /* 00989090 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009890ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e978u;  /* 009890ab MOV EAX,0xa8e978 */
    c->eip = 0x9890b0u; recomp_jump(c, 0x96059du); return;  /* 009890b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009890c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e99cu;  /* 009890c8 MOV EAX,0xa8e99c */
    c->eip = 0x9890cdu; recomp_jump(c, 0x96059du); return;  /* 009890cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009890f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e9c8u;  /* 009890f6 MOV EAX,0xa8e9c8 */
    c->eip = 0x9890fbu; recomp_jump(c, 0x96059du); return;  /* 009890fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989108(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8e9ecu;  /* 00989108 MOV EAX,0xa8e9ec */
    c->eip = 0x98910du; recomp_jump(c, 0x96059du); return;  /* 0098910d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098912b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ea10u;  /* 0098912b MOV EAX,0xa8ea10 */
    c->eip = 0x989130u; recomp_jump(c, 0x96059du); return;  /* 00989130 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098914b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ea34u;  /* 0098914b MOV EAX,0xa8ea34 */
    c->eip = 0x989150u; recomp_jump(c, 0x96059du); return;  /* 00989150 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098917e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ea68u;  /* 0098917e MOV EAX,0xa8ea68 */
    c->eip = 0x989183u; recomp_jump(c, 0x96059du); return;  /* 00989183 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009891b9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eaa4u;  /* 009891b9 MOV EAX,0xa8eaa4 */
    c->eip = 0x9891beu; recomp_jump(c, 0x96059du); return;  /* 009891be JMP 0x96059d */
}
__attribute__((noinline)) void fn_009891db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eac8u;  /* 009891db MOV EAX,0xa8eac8 */
    c->eip = 0x9891e0u; recomp_jump(c, 0x96059du); return;  /* 009891e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009891fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eaecu;  /* 009891fb MOV EAX,0xa8eaec */
    c->eip = 0x989200u; recomp_jump(c, 0x96059du); return;  /* 00989200 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098921b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eb10u;  /* 0098921b MOV EAX,0xa8eb10 */
    c->eip = 0x989220u; recomp_jump(c, 0x96059du); return;  /* 00989220 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098923b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eb34u;  /* 0098923b MOV EAX,0xa8eb34 */
    c->eip = 0x989240u; recomp_jump(c, 0x96059du); return;  /* 00989240 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989258(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eb58u;  /* 00989258 MOV EAX,0xa8eb58 */
    c->eip = 0x98925du; recomp_jump(c, 0x96059du); return;  /* 0098925d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989278(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eb7cu;  /* 00989278 MOV EAX,0xa8eb7c */
    c->eip = 0x98927du; recomp_jump(c, 0x96059du); return;  /* 0098927d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989298(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eba0u;  /* 00989298 MOV EAX,0xa8eba0 */
    c->eip = 0x98929du; recomp_jump(c, 0x96059du); return;  /* 0098929d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009892bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ebc4u;  /* 009892bb MOV EAX,0xa8ebc4 */
    c->eip = 0x9892c0u; recomp_jump(c, 0x96059du); return;  /* 009892c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009892db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ebe8u;  /* 009892db MOV EAX,0xa8ebe8 */
    c->eip = 0x9892e0u; recomp_jump(c, 0x96059du); return;  /* 009892e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009892f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ec0cu;  /* 009892f8 MOV EAX,0xa8ec0c */
    c->eip = 0x9892fdu; recomp_jump(c, 0x96059du); return;  /* 009892fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098931b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ec30u;  /* 0098931b MOV EAX,0xa8ec30 */
    c->eip = 0x989320u; recomp_jump(c, 0x96059du); return;  /* 00989320 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989346(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ec5cu;  /* 00989346 MOV EAX,0xa8ec5c */
    c->eip = 0x98934bu; recomp_jump(c, 0x96059du); return;  /* 0098934b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989360(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ec88u;  /* 00989360 MOV EAX,0xa8ec88 */
    c->eip = 0x989365u; recomp_jump(c, 0x96059du); return;  /* 00989365 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989378(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ecacu;  /* 00989378 MOV EAX,0xa8ecac */
    c->eip = 0x98937du; recomp_jump(c, 0x96059du); return;  /* 0098937d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098939b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ecd0u;  /* 0098939b MOV EAX,0xa8ecd0 */
    c->eip = 0x9893a0u; recomp_jump(c, 0x96059du); return;  /* 009893a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009893bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ecf4u;  /* 009893bb MOV EAX,0xa8ecf4 */
    c->eip = 0x9893c0u; recomp_jump(c, 0x96059du); return;  /* 009893c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009893de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ed18u;  /* 009893de MOV EAX,0xa8ed18 */
    c->eip = 0x9893e3u; recomp_jump(c, 0x96059du); return;  /* 009893e3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009893f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ed3cu;  /* 009893f8 MOV EAX,0xa8ed3c */
    c->eip = 0x9893fdu; recomp_jump(c, 0x96059du); return;  /* 009893fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989426(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ed68u;  /* 00989426 MOV EAX,0xa8ed68 */
    c->eip = 0x98942bu; recomp_jump(c, 0x96059du); return;  /* 0098942b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098943b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ed8cu;  /* 0098943b MOV EAX,0xa8ed8c */
    c->eip = 0x989440u; recomp_jump(c, 0x96059du); return;  /* 00989440 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989463(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8edb8u;  /* 00989463 MOV EAX,0xa8edb8 */
    c->eip = 0x989468u; recomp_jump(c, 0x96059du); return;  /* 00989468 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989478(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eddcu;  /* 00989478 MOV EAX,0xa8eddc */
    c->eip = 0x98947du; recomp_jump(c, 0x96059du); return;  /* 0098947d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098949b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ee00u;  /* 0098949b MOV EAX,0xa8ee00 */
    c->eip = 0x9894a0u; recomp_jump(c, 0x96059du); return;  /* 009894a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009894bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ee24u;  /* 009894bb MOV EAX,0xa8ee24 */
    c->eip = 0x9894c0u; recomp_jump(c, 0x96059du); return;  /* 009894c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009894d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ee6cu;  /* 009894d8 MOV EAX,0xa8ee6c */
    c->eip = 0x9894ddu; recomp_jump(c, 0x96059du); return;  /* 009894dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009894f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ee48u;  /* 009894f8 MOV EAX,0xa8ee48 */
    c->eip = 0x9894fdu; recomp_jump(c, 0x96059du); return;  /* 009894fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989518(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ee90u;  /* 00989518 MOV EAX,0xa8ee90 */
    c->eip = 0x98951du; recomp_jump(c, 0x96059du); return;  /* 0098951d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989543(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eebcu;  /* 00989543 MOV EAX,0xa8eebc */
    c->eip = 0x989548u; recomp_jump(c, 0x96059du); return;  /* 00989548 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098955b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8eee0u;  /* 0098955b MOV EAX,0xa8eee0 */
    c->eip = 0x989560u; recomp_jump(c, 0x96059du); return;  /* 00989560 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098957b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ef04u;  /* 0098957b MOV EAX,0xa8ef04 */
    c->eip = 0x989580u; recomp_jump(c, 0x96059du); return;  /* 00989580 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009895a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ef30u;  /* 009895a6 MOV EAX,0xa8ef30 */
    c->eip = 0x9895abu; recomp_jump(c, 0x96059du); return;  /* 009895ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_009895b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ef54u;  /* 009895b8 MOV EAX,0xa8ef54 */
    c->eip = 0x9895bdu; recomp_jump(c, 0x96059du); return;  /* 009895bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009895db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ef78u;  /* 009895db MOV EAX,0xa8ef78 */
    c->eip = 0x9895e0u; recomp_jump(c, 0x96059du); return;  /* 009895e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009895f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ef9cu;  /* 009895f8 MOV EAX,0xa8ef9c */
    c->eip = 0x9895fdu; recomp_jump(c, 0x96059du); return;  /* 009895fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098961b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8efc0u;  /* 0098961b MOV EAX,0xa8efc0 */
    c->eip = 0x989620u; recomp_jump(c, 0x96059du); return;  /* 00989620 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989646(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8efecu;  /* 00989646 MOV EAX,0xa8efec */
    c->eip = 0x98964bu; recomp_jump(c, 0x96059du); return;  /* 0098964b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098965b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f010u;  /* 0098965b MOV EAX,0xa8f010 */
    c->eip = 0x989660u; recomp_jump(c, 0x96059du); return;  /* 00989660 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098967b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f034u;  /* 0098967b MOV EAX,0xa8f034 */
    c->eip = 0x989680u; recomp_jump(c, 0x96059du); return;  /* 00989680 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009896b1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f068u;  /* 009896b1 MOV EAX,0xa8f068 */
    c->eip = 0x9896b6u; recomp_jump(c, 0x96059du); return;  /* 009896b6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009896e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f0a4u;  /* 009896e3 MOV EAX,0xa8f0a4 */
    c->eip = 0x9896e8u; recomp_jump(c, 0x96059du); return;  /* 009896e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989727(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f0e8u;  /* 00989727 MOV EAX,0xa8f0e8 */
    c->eip = 0x98972cu; recomp_jump(c, 0x96059du); return;  /* 0098972c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989753(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f114u;  /* 00989753 MOV EAX,0xa8f114 */
    c->eip = 0x989758u; recomp_jump(c, 0x96059du); return;  /* 00989758 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989768(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f138u;  /* 00989768 MOV EAX,0xa8f138 */
    c->eip = 0x98976du; recomp_jump(c, 0x96059du); return;  /* 0098976d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009897ac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f174u;  /* 009897ac MOV EAX,0xa8f174 */
    c->eip = 0x9897b1u; recomp_jump(c, 0x96059du); return;  /* 009897b1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098981b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f1d0u;  /* 0098981b MOV EAX,0xa8f1d0 */
    c->eip = 0x989820u; recomp_jump(c, 0x96059du); return;  /* 00989820 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989838(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f1f4u;  /* 00989838 MOV EAX,0xa8f1f4 */
    c->eip = 0x98983du; recomp_jump(c, 0x96059du); return;  /* 0098983d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098985b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f218u;  /* 0098985b MOV EAX,0xa8f218 */
    c->eip = 0x989860u; recomp_jump(c, 0x96059du); return;  /* 00989860 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989891(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f24cu;  /* 00989891 MOV EAX,0xa8f24c */
    c->eip = 0x989896u; recomp_jump(c, 0x96059du); return;  /* 00989896 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009898ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f270u;  /* 009898ab MOV EAX,0xa8f270 */
    c->eip = 0x9898b0u; recomp_jump(c, 0x96059du); return;  /* 009898b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009898c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f2b8u;  /* 009898c8 MOV EAX,0xa8f2b8 */
    c->eip = 0x9898cdu; recomp_jump(c, 0x96059du); return;  /* 009898cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989901(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f2ecu;  /* 00989901 MOV EAX,0xa8f2ec */
    c->eip = 0x989906u; recomp_jump(c, 0x96059du); return;  /* 00989906 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989918(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f310u;  /* 00989918 MOV EAX,0xa8f310 */
    c->eip = 0x98991du; recomp_jump(c, 0x96059du); return;  /* 0098991d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989938(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f294u;  /* 00989938 MOV EAX,0xa8f294 */
    c->eip = 0x98993du; recomp_jump(c, 0x96059du); return;  /* 0098993d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989958(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f334u;  /* 00989958 MOV EAX,0xa8f334 */
    c->eip = 0x98995du; recomp_jump(c, 0x96059du); return;  /* 0098995d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098998e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f360u;  /* 0098998e MOV EAX,0xa8f360 */
    c->eip = 0x989993u; recomp_jump(c, 0x96059du); return;  /* 00989993 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009899ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f384u;  /* 009899ab MOV EAX,0xa8f384 */
    c->eip = 0x9899b0u; recomp_jump(c, 0x96059du); return;  /* 009899b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009899d3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f3a8u;  /* 009899d3 MOV EAX,0xa8f3a8 */
    c->eip = 0x9899d8u; recomp_jump(c, 0x96059du); return;  /* 009899d8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009899f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f3ccu;  /* 009899f6 MOV EAX,0xa8f3cc */
    c->eip = 0x9899fbu; recomp_jump(c, 0x96059du); return;  /* 009899fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989a19(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f3f8u;  /* 00989a19 MOV EAX,0xa8f3f8 */
    c->eip = 0x989a1eu; recomp_jump(c, 0x96059du); return;  /* 00989a1e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989a38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f41cu;  /* 00989a38 MOV EAX,0xa8f41c */
    c->eip = 0x989a3du; recomp_jump(c, 0x96059du); return;  /* 00989a3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989a5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f440u;  /* 00989a5b MOV EAX,0xa8f440 */
    c->eip = 0x989a60u; recomp_jump(c, 0x96059du); return;  /* 00989a60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989a7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f464u;  /* 00989a7b MOV EAX,0xa8f464 */
    c->eip = 0x989a80u; recomp_jump(c, 0x96059du); return;  /* 00989a80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989a9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f488u;  /* 00989a9b MOV EAX,0xa8f488 */
    c->eip = 0x989aa0u; recomp_jump(c, 0x96059du); return;  /* 00989aa0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989abb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f4acu;  /* 00989abb MOV EAX,0xa8f4ac */
    c->eip = 0x989ac0u; recomp_jump(c, 0x96059du); return;  /* 00989ac0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989b1e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f4f8u;  /* 00989b1e MOV EAX,0xa8f4f8 */
    c->eip = 0x989b23u; recomp_jump(c, 0x96059du); return;  /* 00989b23 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989b56(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f558u;  /* 00989b56 MOV EAX,0xa8f558 */
    c->eip = 0x989b5bu; recomp_jump(c, 0x96059du); return;  /* 00989b5b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989b68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f51cu;  /* 00989b68 MOV EAX,0xa8f51c */
    c->eip = 0x989b6du; recomp_jump(c, 0x96059du); return;  /* 00989b6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989b8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f57cu;  /* 00989b8b MOV EAX,0xa8f57c */
    c->eip = 0x989b90u; recomp_jump(c, 0x96059du); return;  /* 00989b90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989ba8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f5a0u;  /* 00989ba8 MOV EAX,0xa8f5a0 */
    c->eip = 0x989badu; recomp_jump(c, 0x96059du); return;  /* 00989bad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989bcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f5c4u;  /* 00989bcb MOV EAX,0xa8f5c4 */
    c->eip = 0x989bd0u; recomp_jump(c, 0x96059du); return;  /* 00989bd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989beb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f5e8u;  /* 00989beb MOV EAX,0xa8f5e8 */
    c->eip = 0x989bf0u; recomp_jump(c, 0x96059du); return;  /* 00989bf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989c08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f60cu;  /* 00989c08 MOV EAX,0xa8f60c */
    c->eip = 0x989c0du; recomp_jump(c, 0x96059du); return;  /* 00989c0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989c39(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f630u;  /* 00989c39 MOV EAX,0xa8f630 */
    c->eip = 0x989c3eu; recomp_jump(c, 0x96059du); return;  /* 00989c3e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989c5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f654u;  /* 00989c5b MOV EAX,0xa8f654 */
    c->eip = 0x989c60u; recomp_jump(c, 0x96059du); return;  /* 00989c60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989c7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f678u;  /* 00989c7b MOV EAX,0xa8f678 */
    c->eip = 0x989c80u; recomp_jump(c, 0x96059du); return;  /* 00989c80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989c9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f69cu;  /* 00989c9b MOV EAX,0xa8f69c */
    c->eip = 0x989ca0u; recomp_jump(c, 0x96059du); return;  /* 00989ca0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989cc3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f6d0u;  /* 00989cc3 MOV EAX,0xa8f6d0 */
    c->eip = 0x989cc8u; recomp_jump(c, 0x96059du); return;  /* 00989cc8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989cdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f6f4u;  /* 00989cdb MOV EAX,0xa8f6f4 */
    c->eip = 0x989ce0u; recomp_jump(c, 0x96059du); return;  /* 00989ce0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989cfb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f718u;  /* 00989cfb MOV EAX,0xa8f718 */
    c->eip = 0x989d00u; recomp_jump(c, 0x96059du); return;  /* 00989d00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989d18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f73cu;  /* 00989d18 MOV EAX,0xa8f73c */
    c->eip = 0x989d1du; recomp_jump(c, 0x96059du); return;  /* 00989d1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989d3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f760u;  /* 00989d3b MOV EAX,0xa8f760 */
    c->eip = 0x989d40u; recomp_jump(c, 0x96059du); return;  /* 00989d40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989d63(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f78cu;  /* 00989d63 MOV EAX,0xa8f78c */
    c->eip = 0x989d68u; recomp_jump(c, 0x96059du); return;  /* 00989d68 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989d7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f7b0u;  /* 00989d7b MOV EAX,0xa8f7b0 */
    c->eip = 0x989d80u; recomp_jump(c, 0x96059du); return;  /* 00989d80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989d9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f7d4u;  /* 00989d9b MOV EAX,0xa8f7d4 */
    c->eip = 0x989da0u; recomp_jump(c, 0x96059du); return;  /* 00989da0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989dbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f7f8u;  /* 00989dbb MOV EAX,0xa8f7f8 */
    c->eip = 0x989dc0u; recomp_jump(c, 0x96059du); return;  /* 00989dc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989ddb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f81cu;  /* 00989ddb MOV EAX,0xa8f81c */
    c->eip = 0x989de0u; recomp_jump(c, 0x96059du); return;  /* 00989de0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989e03(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f848u;  /* 00989e03 MOV EAX,0xa8f848 */
    c->eip = 0x989e08u; recomp_jump(c, 0x96059du); return;  /* 00989e08 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989e3c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f884u;  /* 00989e3c MOV EAX,0xa8f884 */
    c->eip = 0x989e41u; recomp_jump(c, 0x96059du); return;  /* 00989e41 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989e5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f8a8u;  /* 00989e5b MOV EAX,0xa8f8a8 */
    c->eip = 0x989e60u; recomp_jump(c, 0x96059du); return;  /* 00989e60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989e78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f8ccu;  /* 00989e78 MOV EAX,0xa8f8cc */
    c->eip = 0x989e7du; recomp_jump(c, 0x96059du); return;  /* 00989e7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989ea3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f8f8u;  /* 00989ea3 MOV EAX,0xa8f8f8 */
    c->eip = 0x989ea8u; recomp_jump(c, 0x96059du); return;  /* 00989ea8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989ebb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f91cu;  /* 00989ebb MOV EAX,0xa8f91c */
    c->eip = 0x989ec0u; recomp_jump(c, 0x96059du); return;  /* 00989ec0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989ed8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f948u;  /* 00989ed8 MOV EAX,0xa8f948 */
    c->eip = 0x989eddu; recomp_jump(c, 0x96059du); return;  /* 00989edd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989efb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f96cu;  /* 00989efb MOV EAX,0xa8f96c */
    c->eip = 0x989f00u; recomp_jump(c, 0x96059du); return;  /* 00989f00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989f18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f990u;  /* 00989f18 MOV EAX,0xa8f990 */
    c->eip = 0x989f1du; recomp_jump(c, 0x96059du); return;  /* 00989f1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989f38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f9b4u;  /* 00989f38 MOV EAX,0xa8f9b4 */
    c->eip = 0x989f3du; recomp_jump(c, 0x96059du); return;  /* 00989f3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989f58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f9d8u;  /* 00989f58 MOV EAX,0xa8f9d8 */
    c->eip = 0x989f5du; recomp_jump(c, 0x96059du); return;  /* 00989f5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989f78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8f9fcu;  /* 00989f78 MOV EAX,0xa8f9fc */
    c->eip = 0x989f7du; recomp_jump(c, 0x96059du); return;  /* 00989f7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989f98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fa20u;  /* 00989f98 MOV EAX,0xa8fa20 */
    c->eip = 0x989f9du; recomp_jump(c, 0x96059du); return;  /* 00989f9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989fbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fa44u;  /* 00989fbb MOV EAX,0xa8fa44 */
    c->eip = 0x989fc0u; recomp_jump(c, 0x96059du); return;  /* 00989fc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989fdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fa68u;  /* 00989fdb MOV EAX,0xa8fa68 */
    c->eip = 0x989fe0u; recomp_jump(c, 0x96059du); return;  /* 00989fe0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00989ff8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fa8cu;  /* 00989ff8 MOV EAX,0xa8fa8c */
    c->eip = 0x989ffdu; recomp_jump(c, 0x96059du); return;  /* 00989ffd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a01b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fab0u;  /* 0098a01b MOV EAX,0xa8fab0 */
    c->eip = 0x98a020u; recomp_jump(c, 0x96059du); return;  /* 0098a020 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a03b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fad4u;  /* 0098a03b MOV EAX,0xa8fad4 */
    c->eip = 0x98a040u; recomp_jump(c, 0x96059du); return;  /* 0098a040 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a077(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fb08u;  /* 0098a077 MOV EAX,0xa8fb08 */
    c->eip = 0x98a07cu; recomp_jump(c, 0x96059du); return;  /* 0098a07c JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a098(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fb2cu;  /* 0098a098 MOV EAX,0xa8fb2c */
    c->eip = 0x98a09du; recomp_jump(c, 0x96059du); return;  /* 0098a09d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a0b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fb50u;  /* 0098a0b8 MOV EAX,0xa8fb50 */
    c->eip = 0x98a0bdu; recomp_jump(c, 0x96059du); return;  /* 0098a0bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a0d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fb74u;  /* 0098a0d8 MOV EAX,0xa8fb74 */
    c->eip = 0x98a0ddu; recomp_jump(c, 0x96059du); return;  /* 0098a0dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a0fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fb98u;  /* 0098a0fb MOV EAX,0xa8fb98 */
    c->eip = 0x98a100u; recomp_jump(c, 0x96059du); return;  /* 0098a100 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a131(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fbccu;  /* 0098a131 MOV EAX,0xa8fbcc */
    c->eip = 0x98a136u; recomp_jump(c, 0x96059du); return;  /* 0098a136 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a14b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fbf0u;  /* 0098a14b MOV EAX,0xa8fbf0 */
    c->eip = 0x98a150u; recomp_jump(c, 0x96059du); return;  /* 0098a150 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a168(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fc14u;  /* 0098a168 MOV EAX,0xa8fc14 */
    c->eip = 0x98a16du; recomp_jump(c, 0x96059du); return;  /* 0098a16d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a18b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fc38u;  /* 0098a18b MOV EAX,0xa8fc38 */
    c->eip = 0x98a190u; recomp_jump(c, 0x96059du); return;  /* 0098a190 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a1ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fc5cu;  /* 0098a1ab MOV EAX,0xa8fc5c */
    c->eip = 0x98a1b0u; recomp_jump(c, 0x96059du); return;  /* 0098a1b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a1c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fc80u;  /* 0098a1c8 MOV EAX,0xa8fc80 */
    c->eip = 0x98a1cdu; recomp_jump(c, 0x96059du); return;  /* 0098a1cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a1eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fca4u;  /* 0098a1eb MOV EAX,0xa8fca4 */
    c->eip = 0x98a1f0u; recomp_jump(c, 0x96059du); return;  /* 0098a1f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a20b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fcc8u;  /* 0098a20b MOV EAX,0xa8fcc8 */
    c->eip = 0x98a210u; recomp_jump(c, 0x96059du); return;  /* 0098a210 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a228(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fcecu;  /* 0098a228 MOV EAX,0xa8fcec */
    c->eip = 0x98a22du; recomp_jump(c, 0x96059du); return;  /* 0098a22d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a24b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fd10u;  /* 0098a24b MOV EAX,0xa8fd10 */
    c->eip = 0x98a250u; recomp_jump(c, 0x96059du); return;  /* 0098a250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a26b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fd34u;  /* 0098a26b MOV EAX,0xa8fd34 */
    c->eip = 0x98a270u; recomp_jump(c, 0x96059du); return;  /* 0098a270 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a288(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fd58u;  /* 0098a288 MOV EAX,0xa8fd58 */
    c->eip = 0x98a28du; recomp_jump(c, 0x96059du); return;  /* 0098a28d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a2ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fd7cu;  /* 0098a2ab MOV EAX,0xa8fd7c */
    c->eip = 0x98a2b0u; recomp_jump(c, 0x96059du); return;  /* 0098a2b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a2c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fda0u;  /* 0098a2c8 MOV EAX,0xa8fda0 */
    c->eip = 0x98a2cdu; recomp_jump(c, 0x96059du); return;  /* 0098a2cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a2eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fdc4u;  /* 0098a2eb MOV EAX,0xa8fdc4 */
    c->eip = 0x98a2f0u; recomp_jump(c, 0x96059du); return;  /* 0098a2f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a30b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fde8u;  /* 0098a30b MOV EAX,0xa8fde8 */
    c->eip = 0x98a310u; recomp_jump(c, 0x96059du); return;  /* 0098a310 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a328(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fe0cu;  /* 0098a328 MOV EAX,0xa8fe0c */
    c->eip = 0x98a32du; recomp_jump(c, 0x96059du); return;  /* 0098a32d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a34b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fe30u;  /* 0098a34b MOV EAX,0xa8fe30 */
    c->eip = 0x98a350u; recomp_jump(c, 0x96059du); return;  /* 0098a350 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a36b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fe54u;  /* 0098a36b MOV EAX,0xa8fe54 */
    c->eip = 0x98a370u; recomp_jump(c, 0x96059du); return;  /* 0098a370 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a388(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fe78u;  /* 0098a388 MOV EAX,0xa8fe78 */
    c->eip = 0x98a38du; recomp_jump(c, 0x96059du); return;  /* 0098a38d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a3b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fea4u;  /* 0098a3b0 MOV EAX,0xa8fea4 */
    c->eip = 0x98a3b5u; recomp_jump(c, 0x96059du); return;  /* 0098a3b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a3c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fec8u;  /* 0098a3c8 MOV EAX,0xa8fec8 */
    c->eip = 0x98a3cdu; recomp_jump(c, 0x96059du); return;  /* 0098a3cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a3eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8feecu;  /* 0098a3eb MOV EAX,0xa8feec */
    c->eip = 0x98a3f0u; recomp_jump(c, 0x96059du); return;  /* 0098a3f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a40b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ff10u;  /* 0098a40b MOV EAX,0xa8ff10 */
    c->eip = 0x98a410u; recomp_jump(c, 0x96059du); return;  /* 0098a410 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a43e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ff44u;  /* 0098a43e MOV EAX,0xa8ff44 */
    c->eip = 0x98a443u; recomp_jump(c, 0x96059du); return;  /* 0098a443 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a45b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ff68u;  /* 0098a45b MOV EAX,0xa8ff68 */
    c->eip = 0x98a460u; recomp_jump(c, 0x96059du); return;  /* 0098a460 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a478(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ff8cu;  /* 0098a478 MOV EAX,0xa8ff8c */
    c->eip = 0x98a47du; recomp_jump(c, 0x96059du); return;  /* 0098a47d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a49b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ffb0u;  /* 0098a49b MOV EAX,0xa8ffb0 */
    c->eip = 0x98a4a0u; recomp_jump(c, 0x96059du); return;  /* 0098a4a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a4b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8ffd4u;  /* 0098a4b8 MOV EAX,0xa8ffd4 */
    c->eip = 0x98a4bdu; recomp_jump(c, 0x96059du); return;  /* 0098a4bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a4db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8fff8u;  /* 0098a4db MOV EAX,0xa8fff8 */
    c->eip = 0x98a4e0u; recomp_jump(c, 0x96059du); return;  /* 0098a4e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a510(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90034u;  /* 0098a510 MOV EAX,0xa90034 */
    c->eip = 0x98a515u; recomp_jump(c, 0x96059du); return;  /* 0098a515 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a52b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90058u;  /* 0098a52b MOV EAX,0xa90058 */
    c->eip = 0x98a530u; recomp_jump(c, 0x96059du); return;  /* 0098a530 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a55b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9008cu;  /* 0098a55b MOV EAX,0xa9008c */
    c->eip = 0x98a560u; recomp_jump(c, 0x96059du); return;  /* 0098a560 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a57b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa900b0u;  /* 0098a57b MOV EAX,0xa900b0 */
    c->eip = 0x98a580u; recomp_jump(c, 0x96059du); return;  /* 0098a580 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a598(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa900d4u;  /* 0098a598 MOV EAX,0xa900d4 */
    c->eip = 0x98a59du; recomp_jump(c, 0x96059du); return;  /* 0098a59d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a5b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90100u;  /* 0098a5b8 MOV EAX,0xa90100 */
    c->eip = 0x98a5bdu; recomp_jump(c, 0x96059du); return;  /* 0098a5bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a5e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9012cu;  /* 0098a5e3 MOV EAX,0xa9012c */
    c->eip = 0x98a5e8u; recomp_jump(c, 0x96059du); return;  /* 0098a5e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a5fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90150u;  /* 0098a5fb MOV EAX,0xa90150 */
    c->eip = 0x98a600u; recomp_jump(c, 0x96059du); return;  /* 0098a600 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a61b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90174u;  /* 0098a61b MOV EAX,0xa90174 */
    c->eip = 0x98a620u; recomp_jump(c, 0x96059du); return;  /* 0098a620 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a668(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa901b0u;  /* 0098a668 MOV EAX,0xa901b0 */
    c->eip = 0x98a66du; recomp_jump(c, 0x96059du); return;  /* 0098a66d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a68b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa901d4u;  /* 0098a68b MOV EAX,0xa901d4 */
    c->eip = 0x98a690u; recomp_jump(c, 0x96059du); return;  /* 0098a690 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a6be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90208u;  /* 0098a6be MOV EAX,0xa90208 */
    c->eip = 0x98a6c3u; recomp_jump(c, 0x96059du); return;  /* 0098a6c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a6ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90258u;  /* 0098a6ec MOV EAX,0xa90258 */
    c->eip = 0x98a6f1u; recomp_jump(c, 0x96059du); return;  /* 0098a6f1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a708(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9022cu;  /* 0098a708 MOV EAX,0xa9022c */
    c->eip = 0x98a70du; recomp_jump(c, 0x96059du); return;  /* 0098a70d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a72b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9027cu;  /* 0098a72b MOV EAX,0xa9027c */
    c->eip = 0x98a730u; recomp_jump(c, 0x96059du); return;  /* 0098a730 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a74b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa902a0u;  /* 0098a74b MOV EAX,0xa902a0 */
    c->eip = 0x98a750u; recomp_jump(c, 0x96059du); return;  /* 0098a750 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a773(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa902ccu;  /* 0098a773 MOV EAX,0xa902cc */
    c->eip = 0x98a778u; recomp_jump(c, 0x96059du); return;  /* 0098a778 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a78b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa902f0u;  /* 0098a78b MOV EAX,0xa902f0 */
    c->eip = 0x98a790u; recomp_jump(c, 0x96059du); return;  /* 0098a790 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a7a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90314u;  /* 0098a7a8 MOV EAX,0xa90314 */
    c->eip = 0x98a7adu; recomp_jump(c, 0x96059du); return;  /* 0098a7ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a7cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90338u;  /* 0098a7cb MOV EAX,0xa90338 */
    c->eip = 0x98a7d0u; recomp_jump(c, 0x96059du); return;  /* 0098a7d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a7eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9035cu;  /* 0098a7eb MOV EAX,0xa9035c */
    c->eip = 0x98a7f0u; recomp_jump(c, 0x96059du); return;  /* 0098a7f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a80b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90380u;  /* 0098a80b MOV EAX,0xa90380 */
    c->eip = 0x98a810u; recomp_jump(c, 0x96059du); return;  /* 0098a810 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a828(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa903a4u;  /* 0098a828 MOV EAX,0xa903a4 */
    c->eip = 0x98a82du; recomp_jump(c, 0x96059du); return;  /* 0098a82d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a84b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa903c8u;  /* 0098a84b MOV EAX,0xa903c8 */
    c->eip = 0x98a850u; recomp_jump(c, 0x96059du); return;  /* 0098a850 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a86b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa903ecu;  /* 0098a86b MOV EAX,0xa903ec */
    c->eip = 0x98a870u; recomp_jump(c, 0x96059du); return;  /* 0098a870 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a88b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90410u;  /* 0098a88b MOV EAX,0xa90410 */
    c->eip = 0x98a890u; recomp_jump(c, 0x96059du); return;  /* 0098a890 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a8a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90434u;  /* 0098a8a8 MOV EAX,0xa90434 */
    c->eip = 0x98a8adu; recomp_jump(c, 0x96059du); return;  /* 0098a8ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a8cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90458u;  /* 0098a8cb MOV EAX,0xa90458 */
    c->eip = 0x98a8d0u; recomp_jump(c, 0x96059du); return;  /* 0098a8d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a909(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9048cu;  /* 0098a909 MOV EAX,0xa9048c */
    c->eip = 0x98a90eu; recomp_jump(c, 0x96059du); return;  /* 0098a90e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a928(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa904b0u;  /* 0098a928 MOV EAX,0xa904b0 */
    c->eip = 0x98a92du; recomp_jump(c, 0x96059du); return;  /* 0098a92d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a94b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa904d4u;  /* 0098a94b MOV EAX,0xa904d4 */
    c->eip = 0x98a950u; recomp_jump(c, 0x96059du); return;  /* 0098a950 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a97e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90500u;  /* 0098a97e MOV EAX,0xa90500 */
    c->eip = 0x98a983u; recomp_jump(c, 0x96059du); return;  /* 0098a983 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a9a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9052cu;  /* 0098a9a3 MOV EAX,0xa9052c */
    c->eip = 0x98a9a8u; recomp_jump(c, 0x96059du); return;  /* 0098a9a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a9bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90550u;  /* 0098a9bb MOV EAX,0xa90550 */
    c->eip = 0x98a9c0u; recomp_jump(c, 0x96059du); return;  /* 0098a9c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a9db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90574u;  /* 0098a9db MOV EAX,0xa90574 */
    c->eip = 0x98a9e0u; recomp_jump(c, 0x96059du); return;  /* 0098a9e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098a9f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90598u;  /* 0098a9f8 MOV EAX,0xa90598 */
    c->eip = 0x98a9fdu; recomp_jump(c, 0x96059du); return;  /* 0098a9fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aa18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa905bcu;  /* 0098aa18 MOV EAX,0xa905bc */
    c->eip = 0x98aa1du; recomp_jump(c, 0x96059du); return;  /* 0098aa1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aa3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa905e0u;  /* 0098aa3b MOV EAX,0xa905e0 */
    c->eip = 0x98aa40u; recomp_jump(c, 0x96059du); return;  /* 0098aa40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aa5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90604u;  /* 0098aa5b MOV EAX,0xa90604 */
    c->eip = 0x98aa60u; recomp_jump(c, 0x96059du); return;  /* 0098aa60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aaa4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90648u;  /* 0098aaa4 MOV EAX,0xa90648 */
    c->eip = 0x98aaa9u; recomp_jump(c, 0x96059du); return;  /* 0098aaa9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aace(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9067cu;  /* 0098aace MOV EAX,0xa9067c */
    c->eip = 0x98aad3u; recomp_jump(c, 0x96059du); return;  /* 0098aad3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aaeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa906a0u;  /* 0098aaeb MOV EAX,0xa906a0 */
    c->eip = 0x98aaf0u; recomp_jump(c, 0x96059du); return;  /* 0098aaf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ab0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa906c4u;  /* 0098ab0b MOV EAX,0xa906c4 */
    c->eip = 0x98ab10u; recomp_jump(c, 0x96059du); return;  /* 0098ab10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ab28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa906e8u;  /* 0098ab28 MOV EAX,0xa906e8 */
    c->eip = 0x98ab2du; recomp_jump(c, 0x96059du); return;  /* 0098ab2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ab4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9070cu;  /* 0098ab4b MOV EAX,0xa9070c */
    c->eip = 0x98ab50u; recomp_jump(c, 0x96059du); return;  /* 0098ab50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ab73(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90738u;  /* 0098ab73 MOV EAX,0xa90738 */
    c->eip = 0x98ab78u; recomp_jump(c, 0x96059du); return;  /* 0098ab78 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ab8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9075cu;  /* 0098ab8b MOV EAX,0xa9075c */
    c->eip = 0x98ab90u; recomp_jump(c, 0x96059du); return;  /* 0098ab90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aba8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90780u;  /* 0098aba8 MOV EAX,0xa90780 */
    c->eip = 0x98abadu; recomp_jump(c, 0x96059du); return;  /* 0098abad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098abcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa907a4u;  /* 0098abcb MOV EAX,0xa907a4 */
    c->eip = 0x98abd0u; recomp_jump(c, 0x96059du); return;  /* 0098abd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098abe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa907c8u;  /* 0098abe8 MOV EAX,0xa907c8 */
    c->eip = 0x98abedu; recomp_jump(c, 0x96059du); return;  /* 0098abed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ac0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa907ecu;  /* 0098ac0b MOV EAX,0xa907ec */
    c->eip = 0x98ac10u; recomp_jump(c, 0x96059du); return;  /* 0098ac10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ac2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90810u;  /* 0098ac2b MOV EAX,0xa90810 */
    c->eip = 0x98ac30u; recomp_jump(c, 0x96059du); return;  /* 0098ac30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ac48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90834u;  /* 0098ac48 MOV EAX,0xa90834 */
    c->eip = 0x98ac4du; recomp_jump(c, 0x96059du); return;  /* 0098ac4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ac6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90858u;  /* 0098ac6b MOV EAX,0xa90858 */
    c->eip = 0x98ac70u; recomp_jump(c, 0x96059du); return;  /* 0098ac70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ac8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9087cu;  /* 0098ac8b MOV EAX,0xa9087c */
    c->eip = 0x98ac90u; recomp_jump(c, 0x96059du); return;  /* 0098ac90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098acab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa908a0u;  /* 0098acab MOV EAX,0xa908a0 */
    c->eip = 0x98acb0u; recomp_jump(c, 0x96059du); return;  /* 0098acb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098acc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa908c4u;  /* 0098acc8 MOV EAX,0xa908c4 */
    c->eip = 0x98accdu; recomp_jump(c, 0x96059du); return;  /* 0098accd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa908e8u;  /* 0098aceb MOV EAX,0xa908e8 */
    c->eip = 0x98acf0u; recomp_jump(c, 0x96059du); return;  /* 0098acf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ad0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9090cu;  /* 0098ad0b MOV EAX,0xa9090c */
    c->eip = 0x98ad10u; recomp_jump(c, 0x96059du); return;  /* 0098ad10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ad3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90940u;  /* 0098ad3b MOV EAX,0xa90940 */
    c->eip = 0x98ad40u; recomp_jump(c, 0x96059du); return;  /* 0098ad40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ad79(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90974u;  /* 0098ad79 MOV EAX,0xa90974 */
    c->eip = 0x98ad7eu; recomp_jump(c, 0x96059du); return;  /* 0098ad7e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098adb9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa909b8u;  /* 0098adb9 MOV EAX,0xa909b8 */
    c->eip = 0x98adbeu; recomp_jump(c, 0x96059du); return;  /* 0098adbe JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ae01(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa909fcu;  /* 0098ae01 MOV EAX,0xa909fc */
    c->eip = 0x98ae06u; recomp_jump(c, 0x96059du); return;  /* 0098ae06 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ae18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90a20u;  /* 0098ae18 MOV EAX,0xa90a20 */
    c->eip = 0x98ae1du; recomp_jump(c, 0x96059du); return;  /* 0098ae1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ae3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90a44u;  /* 0098ae3b MOV EAX,0xa90a44 */
    c->eip = 0x98ae40u; recomp_jump(c, 0x96059du); return;  /* 0098ae40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ae58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90a68u;  /* 0098ae58 MOV EAX,0xa90a68 */
    c->eip = 0x98ae5du; recomp_jump(c, 0x96059du); return;  /* 0098ae5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ae8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90a9cu;  /* 0098ae8b MOV EAX,0xa90a9c */
    c->eip = 0x98ae90u; recomp_jump(c, 0x96059du); return;  /* 0098ae90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aec1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90ac8u;  /* 0098aec1 MOV EAX,0xa90ac8 */
    c->eip = 0x98aec6u; recomp_jump(c, 0x96059du); return;  /* 0098aec6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098aefa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90af4u;  /* 0098aefa MOV EAX,0xa90af4 */
    c->eip = 0x98aeffu; recomp_jump(c, 0x96059du); return;  /* 0098aeff JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098af18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90b18u;  /* 0098af18 MOV EAX,0xa90b18 */
    c->eip = 0x98af1du; recomp_jump(c, 0x96059du); return;  /* 0098af1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098af3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90b3cu;  /* 0098af3b MOV EAX,0xa90b3c */
    c->eip = 0x98af40u; recomp_jump(c, 0x96059du); return;  /* 0098af40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098af71(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90b68u;  /* 0098af71 MOV EAX,0xa90b68 */
    c->eip = 0x98af76u; recomp_jump(c, 0x96059du); return;  /* 0098af76 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098af8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90b8cu;  /* 0098af8b MOV EAX,0xa90b8c */
    c->eip = 0x98af90u; recomp_jump(c, 0x96059du); return;  /* 0098af90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098afa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90bb0u;  /* 0098afa8 MOV EAX,0xa90bb0 */
    c->eip = 0x98afadu; recomp_jump(c, 0x96059du); return;  /* 0098afad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098afcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90bd4u;  /* 0098afcb MOV EAX,0xa90bd4 */
    c->eip = 0x98afd0u; recomp_jump(c, 0x96059du); return;  /* 0098afd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098afe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90bf8u;  /* 0098afe8 MOV EAX,0xa90bf8 */
    c->eip = 0x98afedu; recomp_jump(c, 0x96059du); return;  /* 0098afed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b008(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90c1cu;  /* 0098b008 MOV EAX,0xa90c1c */
    c->eip = 0x98b00du; recomp_jump(c, 0x96059du); return;  /* 0098b00d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b02b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90c40u;  /* 0098b02b MOV EAX,0xa90c40 */
    c->eip = 0x98b030u; recomp_jump(c, 0x96059du); return;  /* 0098b030 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b061(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90c6cu;  /* 0098b061 MOV EAX,0xa90c6c */
    c->eip = 0x98b066u; recomp_jump(c, 0x96059du); return;  /* 0098b066 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b078(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90c90u;  /* 0098b078 MOV EAX,0xa90c90 */
    c->eip = 0x98b07du; recomp_jump(c, 0x96059du); return;  /* 0098b07d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b09b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90cb4u;  /* 0098b09b MOV EAX,0xa90cb4 */
    c->eip = 0x98b0a0u; recomp_jump(c, 0x96059du); return;  /* 0098b0a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b0b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90cd8u;  /* 0098b0b8 MOV EAX,0xa90cd8 */
    c->eip = 0x98b0bdu; recomp_jump(c, 0x96059du); return;  /* 0098b0bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b0d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90d30u;  /* 0098b0d8 MOV EAX,0xa90d30 */
    c->eip = 0x98b0ddu; recomp_jump(c, 0x96059du); return;  /* 0098b0dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b10e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90d0cu;  /* 0098b10e MOV EAX,0xa90d0c */
    c->eip = 0x98b113u; recomp_jump(c, 0x96059du); return;  /* 0098b113 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b12b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90d54u;  /* 0098b12b MOV EAX,0xa90d54 */
    c->eip = 0x98b130u; recomp_jump(c, 0x96059du); return;  /* 0098b130 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b15e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90d88u;  /* 0098b15e MOV EAX,0xa90d88 */
    c->eip = 0x98b163u; recomp_jump(c, 0x96059du); return;  /* 0098b163 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b199(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90dc4u;  /* 0098b199 MOV EAX,0xa90dc4 */
    c->eip = 0x98b19eu; recomp_jump(c, 0x96059du); return;  /* 0098b19e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b1bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90de8u;  /* 0098b1bb MOV EAX,0xa90de8 */
    c->eip = 0x98b1c0u; recomp_jump(c, 0x96059du); return;  /* 0098b1c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b1d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90e0cu;  /* 0098b1d8 MOV EAX,0xa90e0c */
    c->eip = 0x98b1ddu; recomp_jump(c, 0x96059du); return;  /* 0098b1dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b20c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90e38u;  /* 0098b20c MOV EAX,0xa90e38 */
    c->eip = 0x98b211u; recomp_jump(c, 0x96059du); return;  /* 0098b211 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b22b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90e5cu;  /* 0098b22b MOV EAX,0xa90e5c */
    c->eip = 0x98b230u; recomp_jump(c, 0x96059du); return;  /* 0098b230 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b24b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90e80u;  /* 0098b24b MOV EAX,0xa90e80 */
    c->eip = 0x98b250u; recomp_jump(c, 0x96059du); return;  /* 0098b250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b27e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90eacu;  /* 0098b27e MOV EAX,0xa90eac */
    c->eip = 0x98b283u; recomp_jump(c, 0x96059du); return;  /* 0098b283 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b29b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90ed0u;  /* 0098b29b MOV EAX,0xa90ed0 */
    c->eip = 0x98b2a0u; recomp_jump(c, 0x96059du); return;  /* 0098b2a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b2bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90ef4u;  /* 0098b2bb MOV EAX,0xa90ef4 */
    c->eip = 0x98b2c0u; recomp_jump(c, 0x96059du); return;  /* 0098b2c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b2db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90f18u;  /* 0098b2db MOV EAX,0xa90f18 */
    c->eip = 0x98b2e0u; recomp_jump(c, 0x96059du); return;  /* 0098b2e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b303(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90f44u;  /* 0098b303 MOV EAX,0xa90f44 */
    c->eip = 0x98b308u; recomp_jump(c, 0x96059du); return;  /* 0098b308 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b31b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90f68u;  /* 0098b31b MOV EAX,0xa90f68 */
    c->eip = 0x98b320u; recomp_jump(c, 0x96059du); return;  /* 0098b320 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b34e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90f9cu;  /* 0098b34e MOV EAX,0xa90f9c */
    c->eip = 0x98b353u; recomp_jump(c, 0x96059du); return;  /* 0098b353 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b368(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90fc0u;  /* 0098b368 MOV EAX,0xa90fc0 */
    c->eip = 0x98b36du; recomp_jump(c, 0x96059du); return;  /* 0098b36d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b388(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa90fe4u;  /* 0098b388 MOV EAX,0xa90fe4 */
    c->eip = 0x98b38du; recomp_jump(c, 0x96059du); return;  /* 0098b38d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b3a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91008u;  /* 0098b3a8 MOV EAX,0xa91008 */
    c->eip = 0x98b3adu; recomp_jump(c, 0x96059du); return;  /* 0098b3ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b3cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9102cu;  /* 0098b3cb MOV EAX,0xa9102c */
    c->eip = 0x98b3d0u; recomp_jump(c, 0x96059du); return;  /* 0098b3d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b3e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91050u;  /* 0098b3e8 MOV EAX,0xa91050 */
    c->eip = 0x98b3edu; recomp_jump(c, 0x96059du); return;  /* 0098b3ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b40b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91074u;  /* 0098b40b MOV EAX,0xa91074 */
    c->eip = 0x98b410u; recomp_jump(c, 0x96059du); return;  /* 0098b410 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b428(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91098u;  /* 0098b428 MOV EAX,0xa91098 */
    c->eip = 0x98b42du; recomp_jump(c, 0x96059du); return;  /* 0098b42d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b461(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa910c4u;  /* 0098b461 MOV EAX,0xa910c4 */
    c->eip = 0x98b466u; recomp_jump(c, 0x96059du); return;  /* 0098b466 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b47b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa910e8u;  /* 0098b47b MOV EAX,0xa910e8 */
    c->eip = 0x98b480u; recomp_jump(c, 0x96059du); return;  /* 0098b480 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b49b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9110cu;  /* 0098b49b MOV EAX,0xa9110c */
    c->eip = 0x98b4a0u; recomp_jump(c, 0x96059du); return;  /* 0098b4a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b4bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91130u;  /* 0098b4bb MOV EAX,0xa91130 */
    c->eip = 0x98b4c0u; recomp_jump(c, 0x96059du); return;  /* 0098b4c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b4db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91154u;  /* 0098b4db MOV EAX,0xa91154 */
    c->eip = 0x98b4e0u; recomp_jump(c, 0x96059du); return;  /* 0098b4e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b4fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91178u;  /* 0098b4fb MOV EAX,0xa91178 */
    c->eip = 0x98b500u; recomp_jump(c, 0x96059du); return;  /* 0098b500 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b51b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9119cu;  /* 0098b51b MOV EAX,0xa9119c */
    c->eip = 0x98b520u; recomp_jump(c, 0x96059du); return;  /* 0098b520 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b538(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa911c0u;  /* 0098b538 MOV EAX,0xa911c0 */
    c->eip = 0x98b53du; recomp_jump(c, 0x96059du); return;  /* 0098b53d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b55b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa911e4u;  /* 0098b55b MOV EAX,0xa911e4 */
    c->eip = 0x98b560u; recomp_jump(c, 0x96059du); return;  /* 0098b560 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b591(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91210u;  /* 0098b591 MOV EAX,0xa91210 */
    c->eip = 0x98b596u; recomp_jump(c, 0x96059du); return;  /* 0098b596 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b5a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91234u;  /* 0098b5a8 MOV EAX,0xa91234 */
    c->eip = 0x98b5adu; recomp_jump(c, 0x96059du); return;  /* 0098b5ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b5cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91258u;  /* 0098b5cb MOV EAX,0xa91258 */
    c->eip = 0x98b5d0u; recomp_jump(c, 0x96059du); return;  /* 0098b5d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b5e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9127cu;  /* 0098b5e8 MOV EAX,0xa9127c */
    c->eip = 0x98b5edu; recomp_jump(c, 0x96059du); return;  /* 0098b5ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b60b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa912a0u;  /* 0098b60b MOV EAX,0xa912a0 */
    c->eip = 0x98b610u; recomp_jump(c, 0x96059du); return;  /* 0098b610 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b62b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa912c4u;  /* 0098b62b MOV EAX,0xa912c4 */
    c->eip = 0x98b630u; recomp_jump(c, 0x96059du); return;  /* 0098b630 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b648(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa912e8u;  /* 0098b648 MOV EAX,0xa912e8 */
    c->eip = 0x98b64du; recomp_jump(c, 0x96059du); return;  /* 0098b64d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b66b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9130cu;  /* 0098b66b MOV EAX,0xa9130c */
    c->eip = 0x98b670u; recomp_jump(c, 0x96059du); return;  /* 0098b670 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b6a1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91338u;  /* 0098b6a1 MOV EAX,0xa91338 */
    c->eip = 0x98b6a6u; recomp_jump(c, 0x96059du); return;  /* 0098b6a6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b6bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9135cu;  /* 0098b6bb MOV EAX,0xa9135c */
    c->eip = 0x98b6c0u; recomp_jump(c, 0x96059du); return;  /* 0098b6c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b6db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91380u;  /* 0098b6db MOV EAX,0xa91380 */
    c->eip = 0x98b6e0u; recomp_jump(c, 0x96059du); return;  /* 0098b6e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b6fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa913a4u;  /* 0098b6fb MOV EAX,0xa913a4 */
    c->eip = 0x98b700u; recomp_jump(c, 0x96059du); return;  /* 0098b700 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b71b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa913c8u;  /* 0098b71b MOV EAX,0xa913c8 */
    c->eip = 0x98b720u; recomp_jump(c, 0x96059du); return;  /* 0098b720 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b73b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa913ecu;  /* 0098b73b MOV EAX,0xa913ec */
    c->eip = 0x98b740u; recomp_jump(c, 0x96059du); return;  /* 0098b740 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b75b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91410u;  /* 0098b75b MOV EAX,0xa91410 */
    c->eip = 0x98b760u; recomp_jump(c, 0x96059du); return;  /* 0098b760 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b77b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91434u;  /* 0098b77b MOV EAX,0xa91434 */
    c->eip = 0x98b780u; recomp_jump(c, 0x96059du); return;  /* 0098b780 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b79b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91458u;  /* 0098b79b MOV EAX,0xa91458 */
    c->eip = 0x98b7a0u; recomp_jump(c, 0x96059du); return;  /* 0098b7a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b7bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9147cu;  /* 0098b7bb MOV EAX,0xa9147c */
    c->eip = 0x98b7c0u; recomp_jump(c, 0x96059du); return;  /* 0098b7c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b7db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa914a0u;  /* 0098b7db MOV EAX,0xa914a0 */
    c->eip = 0x98b7e0u; recomp_jump(c, 0x96059du); return;  /* 0098b7e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b7f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa914c4u;  /* 0098b7f8 MOV EAX,0xa914c4 */
    c->eip = 0x98b7fdu; recomp_jump(c, 0x96059du); return;  /* 0098b7fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b81b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa914e8u;  /* 0098b81b MOV EAX,0xa914e8 */
    c->eip = 0x98b820u; recomp_jump(c, 0x96059du); return;  /* 0098b820 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b838(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9150cu;  /* 0098b838 MOV EAX,0xa9150c */
    c->eip = 0x98b83du; recomp_jump(c, 0x96059du); return;  /* 0098b83d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b85b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91530u;  /* 0098b85b MOV EAX,0xa91530 */
    c->eip = 0x98b860u; recomp_jump(c, 0x96059du); return;  /* 0098b860 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b87b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91554u;  /* 0098b87b MOV EAX,0xa91554 */
    c->eip = 0x98b880u; recomp_jump(c, 0x96059du); return;  /* 0098b880 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b898(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91578u;  /* 0098b898 MOV EAX,0xa91578 */
    c->eip = 0x98b89du; recomp_jump(c, 0x96059du); return;  /* 0098b89d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b8d1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa915a4u;  /* 0098b8d1 MOV EAX,0xa915a4 */
    c->eip = 0x98b8d6u; recomp_jump(c, 0x96059du); return;  /* 0098b8d6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b8fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa915d8u;  /* 0098b8fe MOV EAX,0xa915d8 */
    c->eip = 0x98b903u; recomp_jump(c, 0x96059du); return;  /* 0098b903 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b91b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa915fcu;  /* 0098b91b MOV EAX,0xa915fc */
    c->eip = 0x98b920u; recomp_jump(c, 0x96059du); return;  /* 0098b920 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b946(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91628u;  /* 0098b946 MOV EAX,0xa91628 */
    c->eip = 0x98b94bu; recomp_jump(c, 0x96059du); return;  /* 0098b94b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b966(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91654u;  /* 0098b966 MOV EAX,0xa91654 */
    c->eip = 0x98b96bu; recomp_jump(c, 0x96059du); return;  /* 0098b96b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b999(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91690u;  /* 0098b999 MOV EAX,0xa91690 */
    c->eip = 0x98b99eu; recomp_jump(c, 0x96059du); return;  /* 0098b99e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b9bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa916b4u;  /* 0098b9bb MOV EAX,0xa916b4 */
    c->eip = 0x98b9c0u; recomp_jump(c, 0x96059du); return;  /* 0098b9c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b9db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa916d8u;  /* 0098b9db MOV EAX,0xa916d8 */
    c->eip = 0x98b9e0u; recomp_jump(c, 0x96059du); return;  /* 0098b9e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098b9fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa916fcu;  /* 0098b9fb MOV EAX,0xa916fc */
    c->eip = 0x98ba00u; recomp_jump(c, 0x96059du); return;  /* 0098ba00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ba1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91720u;  /* 0098ba1b MOV EAX,0xa91720 */
    c->eip = 0x98ba20u; recomp_jump(c, 0x96059du); return;  /* 0098ba20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ba3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91744u;  /* 0098ba3b MOV EAX,0xa91744 */
    c->eip = 0x98ba40u; recomp_jump(c, 0x96059du); return;  /* 0098ba40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ba6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91778u;  /* 0098ba6b MOV EAX,0xa91778 */
    c->eip = 0x98ba70u; recomp_jump(c, 0x96059du); return;  /* 0098ba70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ba88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9179cu;  /* 0098ba88 MOV EAX,0xa9179c */
    c->eip = 0x98ba8du; recomp_jump(c, 0x96059du); return;  /* 0098ba8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bab3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa917d0u;  /* 0098bab3 MOV EAX,0xa917d0 */
    c->eip = 0x98bab8u; recomp_jump(c, 0x96059du); return;  /* 0098bab8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bad3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa917fcu;  /* 0098bad3 MOV EAX,0xa917fc */
    c->eip = 0x98bad8u; recomp_jump(c, 0x96059du); return;  /* 0098bad8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bae8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91820u;  /* 0098bae8 MOV EAX,0xa91820 */
    c->eip = 0x98baedu; recomp_jump(c, 0x96059du); return;  /* 0098baed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bb0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91844u;  /* 0098bb0b MOV EAX,0xa91844 */
    c->eip = 0x98bb10u; recomp_jump(c, 0x96059du); return;  /* 0098bb10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bb28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91868u;  /* 0098bb28 MOV EAX,0xa91868 */
    c->eip = 0x98bb2du; recomp_jump(c, 0x96059du); return;  /* 0098bb2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bb4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9188cu;  /* 0098bb4b MOV EAX,0xa9188c */
    c->eip = 0x98bb50u; recomp_jump(c, 0x96059du); return;  /* 0098bb50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bb6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa918b0u;  /* 0098bb6b MOV EAX,0xa918b0 */
    c->eip = 0x98bb70u; recomp_jump(c, 0x96059du); return;  /* 0098bb70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bb88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa918d4u;  /* 0098bb88 MOV EAX,0xa918d4 */
    c->eip = 0x98bb8du; recomp_jump(c, 0x96059du); return;  /* 0098bb8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bbab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa918f8u;  /* 0098bbab MOV EAX,0xa918f8 */
    c->eip = 0x98bbb0u; recomp_jump(c, 0x96059du); return;  /* 0098bbb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bbcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9191cu;  /* 0098bbcb MOV EAX,0xa9191c */
    c->eip = 0x98bbd0u; recomp_jump(c, 0x96059du); return;  /* 0098bbd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bbe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91940u;  /* 0098bbe8 MOV EAX,0xa91940 */
    c->eip = 0x98bbedu; recomp_jump(c, 0x96059du); return;  /* 0098bbed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bc0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91964u;  /* 0098bc0b MOV EAX,0xa91964 */
    c->eip = 0x98bc10u; recomp_jump(c, 0x96059du); return;  /* 0098bc10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bc2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91988u;  /* 0098bc2b MOV EAX,0xa91988 */
    c->eip = 0x98bc30u; recomp_jump(c, 0x96059du); return;  /* 0098bc30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bc48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa919acu;  /* 0098bc48 MOV EAX,0xa919ac */
    c->eip = 0x98bc4du; recomp_jump(c, 0x96059du); return;  /* 0098bc4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bc6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa919d0u;  /* 0098bc6b MOV EAX,0xa919d0 */
    c->eip = 0x98bc70u; recomp_jump(c, 0x96059du); return;  /* 0098bc70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bc8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa919f4u;  /* 0098bc8b MOV EAX,0xa919f4 */
    c->eip = 0x98bc90u; recomp_jump(c, 0x96059du); return;  /* 0098bc90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bca8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91a18u;  /* 0098bca8 MOV EAX,0xa91a18 */
    c->eip = 0x98bcadu; recomp_jump(c, 0x96059du); return;  /* 0098bcad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91a3cu;  /* 0098bccb MOV EAX,0xa91a3c */
    c->eip = 0x98bcd0u; recomp_jump(c, 0x96059du); return;  /* 0098bcd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91a60u;  /* 0098bceb MOV EAX,0xa91a60 */
    c->eip = 0x98bcf0u; recomp_jump(c, 0x96059du); return;  /* 0098bcf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bd08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91a84u;  /* 0098bd08 MOV EAX,0xa91a84 */
    c->eip = 0x98bd0du; recomp_jump(c, 0x96059du); return;  /* 0098bd0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bd2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91aa8u;  /* 0098bd2b MOV EAX,0xa91aa8 */
    c->eip = 0x98bd30u; recomp_jump(c, 0x96059du); return;  /* 0098bd30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bd48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91accu;  /* 0098bd48 MOV EAX,0xa91acc */
    c->eip = 0x98bd4du; recomp_jump(c, 0x96059du); return;  /* 0098bd4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bd68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91af0u;  /* 0098bd68 MOV EAX,0xa91af0 */
    c->eip = 0x98bd6du; recomp_jump(c, 0x96059du); return;  /* 0098bd6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bd8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91b14u;  /* 0098bd8b MOV EAX,0xa91b14 */
    c->eip = 0x98bd90u; recomp_jump(c, 0x96059du); return;  /* 0098bd90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bda8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91b38u;  /* 0098bda8 MOV EAX,0xa91b38 */
    c->eip = 0x98bdadu; recomp_jump(c, 0x96059du); return;  /* 0098bdad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bdcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91b5cu;  /* 0098bdcb MOV EAX,0xa91b5c */
    c->eip = 0x98bdd0u; recomp_jump(c, 0x96059du); return;  /* 0098bdd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bde8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91b80u;  /* 0098bde8 MOV EAX,0xa91b80 */
    c->eip = 0x98bdedu; recomp_jump(c, 0x96059du); return;  /* 0098bded JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098be0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91ba4u;  /* 0098be0b MOV EAX,0xa91ba4 */
    c->eip = 0x98be10u; recomp_jump(c, 0x96059du); return;  /* 0098be10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098be2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91bc8u;  /* 0098be2b MOV EAX,0xa91bc8 */
    c->eip = 0x98be30u; recomp_jump(c, 0x96059du); return;  /* 0098be30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098be4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91becu;  /* 0098be4b MOV EAX,0xa91bec */
    c->eip = 0x98be50u; recomp_jump(c, 0x96059du); return;  /* 0098be50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098be6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91c10u;  /* 0098be6b MOV EAX,0xa91c10 */
    c->eip = 0x98be70u; recomp_jump(c, 0x96059du); return;  /* 0098be70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098be88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91c34u;  /* 0098be88 MOV EAX,0xa91c34 */
    c->eip = 0x98be8du; recomp_jump(c, 0x96059du); return;  /* 0098be8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098beab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91c58u;  /* 0098beab MOV EAX,0xa91c58 */
    c->eip = 0x98beb0u; recomp_jump(c, 0x96059du); return;  /* 0098beb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098becb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91c7cu;  /* 0098becb MOV EAX,0xa91c7c */
    c->eip = 0x98bed0u; recomp_jump(c, 0x96059du); return;  /* 0098bed0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bee8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91ca0u;  /* 0098bee8 MOV EAX,0xa91ca0 */
    c->eip = 0x98beedu; recomp_jump(c, 0x96059du); return;  /* 0098beed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bf0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91cc4u;  /* 0098bf0b MOV EAX,0xa91cc4 */
    c->eip = 0x98bf10u; recomp_jump(c, 0x96059du); return;  /* 0098bf10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bf2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91ce8u;  /* 0098bf2b MOV EAX,0xa91ce8 */
    c->eip = 0x98bf30u; recomp_jump(c, 0x96059du); return;  /* 0098bf30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bf4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91d0cu;  /* 0098bf4b MOV EAX,0xa91d0c */
    c->eip = 0x98bf50u; recomp_jump(c, 0x96059du); return;  /* 0098bf50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bf68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91d30u;  /* 0098bf68 MOV EAX,0xa91d30 */
    c->eip = 0x98bf6du; recomp_jump(c, 0x96059du); return;  /* 0098bf6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bf8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91d54u;  /* 0098bf8b MOV EAX,0xa91d54 */
    c->eip = 0x98bf90u; recomp_jump(c, 0x96059du); return;  /* 0098bf90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bfab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91d78u;  /* 0098bfab MOV EAX,0xa91d78 */
    c->eip = 0x98bfb0u; recomp_jump(c, 0x96059du); return;  /* 0098bfb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bfc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91e08u;  /* 0098bfc8 MOV EAX,0xa91e08 */
    c->eip = 0x98bfcdu; recomp_jump(c, 0x96059du); return;  /* 0098bfcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098bfe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91d9cu;  /* 0098bfe8 MOV EAX,0xa91d9c */
    c->eip = 0x98bfedu; recomp_jump(c, 0x96059du); return;  /* 0098bfed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c00b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91dc0u;  /* 0098c00b MOV EAX,0xa91dc0 */
    c->eip = 0x98c010u; recomp_jump(c, 0x96059du); return;  /* 0098c010 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c02b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91de4u;  /* 0098c02b MOV EAX,0xa91de4 */
    c->eip = 0x98c030u; recomp_jump(c, 0x96059du); return;  /* 0098c030 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c04b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91e2cu;  /* 0098c04b MOV EAX,0xa91e2c */
    c->eip = 0x98c050u; recomp_jump(c, 0x96059du); return;  /* 0098c050 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c086(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91e68u;  /* 0098c086 MOV EAX,0xa91e68 */
    c->eip = 0x98c08bu; recomp_jump(c, 0x96059du); return;  /* 0098c08b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c09b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91e8cu;  /* 0098c09b MOV EAX,0xa91e8c */
    c->eip = 0x98c0a0u; recomp_jump(c, 0x96059du); return;  /* 0098c0a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c0b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91eb0u;  /* 0098c0b8 MOV EAX,0xa91eb0 */
    c->eip = 0x98c0bdu; recomp_jump(c, 0x96059du); return;  /* 0098c0bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c0db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91ed4u;  /* 0098c0db MOV EAX,0xa91ed4 */
    c->eip = 0x98c0e0u; recomp_jump(c, 0x96059du); return;  /* 0098c0e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c0fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91ef8u;  /* 0098c0fb MOV EAX,0xa91ef8 */
    c->eip = 0x98c100u; recomp_jump(c, 0x96059du); return;  /* 0098c100 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c11b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91f1cu;  /* 0098c11b MOV EAX,0xa91f1c */
    c->eip = 0x98c120u; recomp_jump(c, 0x96059du); return;  /* 0098c120 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c13b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91f40u;  /* 0098c13b MOV EAX,0xa91f40 */
    c->eip = 0x98c140u; recomp_jump(c, 0x96059du); return;  /* 0098c140 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c158(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91f64u;  /* 0098c158 MOV EAX,0xa91f64 */
    c->eip = 0x98c15du; recomp_jump(c, 0x96059du); return;  /* 0098c15d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c17b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91f88u;  /* 0098c17b MOV EAX,0xa91f88 */
    c->eip = 0x98c180u; recomp_jump(c, 0x96059du); return;  /* 0098c180 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c198(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91facu;  /* 0098c198 MOV EAX,0xa91fac */
    c->eip = 0x98c19du; recomp_jump(c, 0x96059du); return;  /* 0098c19d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c1bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91fd0u;  /* 0098c1bb MOV EAX,0xa91fd0 */
    c->eip = 0x98c1c0u; recomp_jump(c, 0x96059du); return;  /* 0098c1c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c1db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa91ff4u;  /* 0098c1db MOV EAX,0xa91ff4 */
    c->eip = 0x98c1e0u; recomp_jump(c, 0x96059du); return;  /* 0098c1e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c203(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92020u;  /* 0098c203 MOV EAX,0xa92020 */
    c->eip = 0x98c208u; recomp_jump(c, 0x96059du); return;  /* 0098c208 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c218(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92044u;  /* 0098c218 MOV EAX,0xa92044 */
    c->eip = 0x98c21du; recomp_jump(c, 0x96059du); return;  /* 0098c21d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c23b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92068u;  /* 0098c23b MOV EAX,0xa92068 */
    c->eip = 0x98c240u; recomp_jump(c, 0x96059du); return;  /* 0098c240 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c25b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9208cu;  /* 0098c25b MOV EAX,0xa9208c */
    c->eip = 0x98c260u; recomp_jump(c, 0x96059du); return;  /* 0098c260 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c27b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa920b0u;  /* 0098c27b MOV EAX,0xa920b0 */
    c->eip = 0x98c280u; recomp_jump(c, 0x96059du); return;  /* 0098c280 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c29b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa920d4u;  /* 0098c29b MOV EAX,0xa920d4 */
    c->eip = 0x98c2a0u; recomp_jump(c, 0x96059du); return;  /* 0098c2a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c2c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92100u;  /* 0098c2c3 MOV EAX,0xa92100 */
    c->eip = 0x98c2c8u; recomp_jump(c, 0x96059du); return;  /* 0098c2c8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c2d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92124u;  /* 0098c2d8 MOV EAX,0xa92124 */
    c->eip = 0x98c2ddu; recomp_jump(c, 0x96059du); return;  /* 0098c2dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c2fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92148u;  /* 0098c2fb MOV EAX,0xa92148 */
    c->eip = 0x98c300u; recomp_jump(c, 0x96059du); return;  /* 0098c300 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c31b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9216cu;  /* 0098c31b MOV EAX,0xa9216c */
    c->eip = 0x98c320u; recomp_jump(c, 0x96059du); return;  /* 0098c320 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c33b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92190u;  /* 0098c33b MOV EAX,0xa92190 */
    c->eip = 0x98c340u; recomp_jump(c, 0x96059du); return;  /* 0098c340 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c35b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa921b4u;  /* 0098c35b MOV EAX,0xa921b4 */
    c->eip = 0x98c360u; recomp_jump(c, 0x96059du); return;  /* 0098c360 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c396(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa921f0u;  /* 0098c396 MOV EAX,0xa921f0 */
    c->eip = 0x98c39bu; recomp_jump(c, 0x96059du); return;  /* 0098c39b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c3a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92214u;  /* 0098c3a8 MOV EAX,0xa92214 */
    c->eip = 0x98c3adu; recomp_jump(c, 0x96059du); return;  /* 0098c3ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c3cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92238u;  /* 0098c3cb MOV EAX,0xa92238 */
    c->eip = 0x98c3d0u; recomp_jump(c, 0x96059du); return;  /* 0098c3d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c3eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9225cu;  /* 0098c3eb MOV EAX,0xa9225c */
    c->eip = 0x98c3f0u; recomp_jump(c, 0x96059du); return;  /* 0098c3f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c40b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92280u;  /* 0098c40b MOV EAX,0xa92280 */
    c->eip = 0x98c410u; recomp_jump(c, 0x96059du); return;  /* 0098c410 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c43b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa922b4u;  /* 0098c43b MOV EAX,0xa922b4 */
    c->eip = 0x98c440u; recomp_jump(c, 0x96059du); return;  /* 0098c440 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c458(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa923acu;  /* 0098c458 MOV EAX,0xa923ac */
    c->eip = 0x98c45du; recomp_jump(c, 0x96059du); return;  /* 0098c45d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c47b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa922e0u;  /* 0098c47b MOV EAX,0xa922e0 */
    c->eip = 0x98c480u; recomp_jump(c, 0x96059du); return;  /* 0098c480 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c512(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92354u;  /* 0098c512 MOV EAX,0xa92354 */
    c->eip = 0x98c517u; recomp_jump(c, 0x96059du); return;  /* 0098c517 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c541(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92388u;  /* 0098c541 MOV EAX,0xa92388 */
    c->eip = 0x98c546u; recomp_jump(c, 0x96059du); return;  /* 0098c546 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c558(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa923d8u;  /* 0098c558 MOV EAX,0xa923d8 */
    c->eip = 0x98c55du; recomp_jump(c, 0x96059du); return;  /* 0098c55d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c578(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa923fcu;  /* 0098c578 MOV EAX,0xa923fc */
    c->eip = 0x98c57du; recomp_jump(c, 0x96059du); return;  /* 0098c57d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c59b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92420u;  /* 0098c59b MOV EAX,0xa92420 */
    c->eip = 0x98c5a0u; recomp_jump(c, 0x96059du); return;  /* 0098c5a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c5bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92444u;  /* 0098c5bb MOV EAX,0xa92444 */
    c->eip = 0x98c5c0u; recomp_jump(c, 0x96059du); return;  /* 0098c5c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c5db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92468u;  /* 0098c5db MOV EAX,0xa92468 */
    c->eip = 0x98c5e0u; recomp_jump(c, 0x96059du); return;  /* 0098c5e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c5f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9248cu;  /* 0098c5f8 MOV EAX,0xa9248c */
    c->eip = 0x98c5fdu; recomp_jump(c, 0x96059du); return;  /* 0098c5fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c61b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa924b0u;  /* 0098c61b MOV EAX,0xa924b0 */
    c->eip = 0x98c620u; recomp_jump(c, 0x96059du); return;  /* 0098c620 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c63b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa924d4u;  /* 0098c63b MOV EAX,0xa924d4 */
    c->eip = 0x98c640u; recomp_jump(c, 0x96059du); return;  /* 0098c640 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c65b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa924f8u;  /* 0098c65b MOV EAX,0xa924f8 */
    c->eip = 0x98c660u; recomp_jump(c, 0x96059du); return;  /* 0098c660 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c680(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92524u;  /* 0098c680 MOV EAX,0xa92524 */
    c->eip = 0x98c685u; recomp_jump(c, 0x96059du); return;  /* 0098c685 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c6a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92558u;  /* 0098c6a8 MOV EAX,0xa92558 */
    c->eip = 0x98c6adu; recomp_jump(c, 0x96059du); return;  /* 0098c6ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c6c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9257cu;  /* 0098c6c8 MOV EAX,0xa9257c */
    c->eip = 0x98c6cdu; recomp_jump(c, 0x96059du); return;  /* 0098c6cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c6eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa925a0u;  /* 0098c6eb MOV EAX,0xa925a0 */
    c->eip = 0x98c6f0u; recomp_jump(c, 0x96059du); return;  /* 0098c6f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c70b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa925c4u;  /* 0098c70b MOV EAX,0xa925c4 */
    c->eip = 0x98c710u; recomp_jump(c, 0x96059du); return;  /* 0098c710 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c72e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa925e8u;  /* 0098c72e MOV EAX,0xa925e8 */
    c->eip = 0x98c733u; recomp_jump(c, 0x96059du); return;  /* 0098c733 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c748(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9260cu;  /* 0098c748 MOV EAX,0xa9260c */
    c->eip = 0x98c74du; recomp_jump(c, 0x96059du); return;  /* 0098c74d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c76b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92630u;  /* 0098c76b MOV EAX,0xa92630 */
    c->eip = 0x98c770u; recomp_jump(c, 0x96059du); return;  /* 0098c770 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c78b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92654u;  /* 0098c78b MOV EAX,0xa92654 */
    c->eip = 0x98c790u; recomp_jump(c, 0x96059du); return;  /* 0098c790 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c7a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92680u;  /* 0098c7a8 MOV EAX,0xa92680 */
    c->eip = 0x98c7adu; recomp_jump(c, 0x96059du); return;  /* 0098c7ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c7c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa926a4u;  /* 0098c7c8 MOV EAX,0xa926a4 */
    c->eip = 0x98c7cdu; recomp_jump(c, 0x96059du); return;  /* 0098c7cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c7e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa926c8u;  /* 0098c7e8 MOV EAX,0xa926c8 */
    c->eip = 0x98c7edu; recomp_jump(c, 0x96059du); return;  /* 0098c7ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c80b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa926ecu;  /* 0098c80b MOV EAX,0xa926ec */
    c->eip = 0x98c810u; recomp_jump(c, 0x96059du); return;  /* 0098c810 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c828(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92710u;  /* 0098c828 MOV EAX,0xa92710 */
    c->eip = 0x98c82du; recomp_jump(c, 0x96059du); return;  /* 0098c82d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c84b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92734u;  /* 0098c84b MOV EAX,0xa92734 */
    c->eip = 0x98c850u; recomp_jump(c, 0x96059du); return;  /* 0098c850 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c868(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9277cu;  /* 0098c868 MOV EAX,0xa9277c */
    c->eip = 0x98c86du; recomp_jump(c, 0x96059du); return;  /* 0098c86d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c88b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92758u;  /* 0098c88b MOV EAX,0xa92758 */
    c->eip = 0x98c890u; recomp_jump(c, 0x96059du); return;  /* 0098c890 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c8ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa927a0u;  /* 0098c8ab MOV EAX,0xa927a0 */
    c->eip = 0x98c8b0u; recomp_jump(c, 0x96059du); return;  /* 0098c8b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c8cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa927c4u;  /* 0098c8cb MOV EAX,0xa927c4 */
    c->eip = 0x98c8d0u; recomp_jump(c, 0x96059du); return;  /* 0098c8d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c912(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92800u;  /* 0098c912 MOV EAX,0xa92800 */
    c->eip = 0x98c917u; recomp_jump(c, 0x96059du); return;  /* 0098c917 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c928(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92824u;  /* 0098c928 MOV EAX,0xa92824 */
    c->eip = 0x98c92du; recomp_jump(c, 0x96059du); return;  /* 0098c92d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c953(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92850u;  /* 0098c953 MOV EAX,0xa92850 */
    c->eip = 0x98c958u; recomp_jump(c, 0x96059du); return;  /* 0098c958 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c96b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92874u;  /* 0098c96b MOV EAX,0xa92874 */
    c->eip = 0x98c970u; recomp_jump(c, 0x96059du); return;  /* 0098c970 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c988(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92898u;  /* 0098c988 MOV EAX,0xa92898 */
    c->eip = 0x98c98du; recomp_jump(c, 0x96059du); return;  /* 0098c98d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c9b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa928c4u;  /* 0098c9b3 MOV EAX,0xa928c4 */
    c->eip = 0x98c9b8u; recomp_jump(c, 0x96059du); return;  /* 0098c9b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c9c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa928e8u;  /* 0098c9c8 MOV EAX,0xa928e8 */
    c->eip = 0x98c9cdu; recomp_jump(c, 0x96059du); return;  /* 0098c9cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098c9eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9290cu;  /* 0098c9eb MOV EAX,0xa9290c */
    c->eip = 0x98c9f0u; recomp_jump(c, 0x96059du); return;  /* 0098c9f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ca13(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92938u;  /* 0098ca13 MOV EAX,0xa92938 */
    c->eip = 0x98ca18u; recomp_jump(c, 0x96059du); return;  /* 0098ca18 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ca28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9295cu;  /* 0098ca28 MOV EAX,0xa9295c */
    c->eip = 0x98ca2du; recomp_jump(c, 0x96059du); return;  /* 0098ca2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ca4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92980u;  /* 0098ca4b MOV EAX,0xa92980 */
    c->eip = 0x98ca50u; recomp_jump(c, 0x96059du); return;  /* 0098ca50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ca6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa929a4u;  /* 0098ca6b MOV EAX,0xa929a4 */
    c->eip = 0x98ca70u; recomp_jump(c, 0x96059du); return;  /* 0098ca70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ca88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa929c8u;  /* 0098ca88 MOV EAX,0xa929c8 */
    c->eip = 0x98ca8du; recomp_jump(c, 0x96059du); return;  /* 0098ca8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cabb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa929fcu;  /* 0098cabb MOV EAX,0xa929fc */
    c->eip = 0x98cac0u; recomp_jump(c, 0x96059du); return;  /* 0098cac0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cadb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92a20u;  /* 0098cadb MOV EAX,0xa92a20 */
    c->eip = 0x98cae0u; recomp_jump(c, 0x96059du); return;  /* 0098cae0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098caf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92a44u;  /* 0098caf8 MOV EAX,0xa92a44 */
    c->eip = 0x98cafdu; recomp_jump(c, 0x96059du); return;  /* 0098cafd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cb18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92a68u;  /* 0098cb18 MOV EAX,0xa92a68 */
    c->eip = 0x98cb1du; recomp_jump(c, 0x96059du); return;  /* 0098cb1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cb3e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92a8cu;  /* 0098cb3e MOV EAX,0xa92a8c */
    c->eip = 0x98cb43u; recomp_jump(c, 0x96059du); return;  /* 0098cb43 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cb58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92ab0u;  /* 0098cb58 MOV EAX,0xa92ab0 */
    c->eip = 0x98cb5du; recomp_jump(c, 0x96059du); return;  /* 0098cb5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cb7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92ad4u;  /* 0098cb7b MOV EAX,0xa92ad4 */
    c->eip = 0x98cb80u; recomp_jump(c, 0x96059du); return;  /* 0098cb80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cba6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92b00u;  /* 0098cba6 MOV EAX,0xa92b00 */
    c->eip = 0x98cbabu; recomp_jump(c, 0x96059du); return;  /* 0098cbab JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cbb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92b24u;  /* 0098cbb8 MOV EAX,0xa92b24 */
    c->eip = 0x98cbbdu; recomp_jump(c, 0x96059du); return;  /* 0098cbbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cbdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92b48u;  /* 0098cbdb MOV EAX,0xa92b48 */
    c->eip = 0x98cbe0u; recomp_jump(c, 0x96059du); return;  /* 0098cbe0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cbf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92b6cu;  /* 0098cbf8 MOV EAX,0xa92b6c */
    c->eip = 0x98cbfdu; recomp_jump(c, 0x96059du); return;  /* 0098cbfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cc1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92b90u;  /* 0098cc1b MOV EAX,0xa92b90 */
    c->eip = 0x98cc20u; recomp_jump(c, 0x96059du); return;  /* 0098cc20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cc38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92bb4u;  /* 0098cc38 MOV EAX,0xa92bb4 */
    c->eip = 0x98cc3du; recomp_jump(c, 0x96059du); return;  /* 0098cc3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cc6c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92be0u;  /* 0098cc6c MOV EAX,0xa92be0 */
    c->eip = 0x98cc71u; recomp_jump(c, 0x96059du); return;  /* 0098cc71 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cc8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92c04u;  /* 0098cc8b MOV EAX,0xa92c04 */
    c->eip = 0x98cc90u; recomp_jump(c, 0x96059du); return;  /* 0098cc90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ccab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92c28u;  /* 0098ccab MOV EAX,0xa92c28 */
    c->eip = 0x98ccb0u; recomp_jump(c, 0x96059du); return;  /* 0098ccb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92c4cu;  /* 0098cccb MOV EAX,0xa92c4c */
    c->eip = 0x98ccd0u; recomp_jump(c, 0x96059du); return;  /* 0098ccd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92c70u;  /* 0098cceb MOV EAX,0xa92c70 */
    c->eip = 0x98ccf0u; recomp_jump(c, 0x96059du); return;  /* 0098ccf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cd0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92c94u;  /* 0098cd0b MOV EAX,0xa92c94 */
    c->eip = 0x98cd10u; recomp_jump(c, 0x96059du); return;  /* 0098cd10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cd33(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92cc0u;  /* 0098cd33 MOV EAX,0xa92cc0 */
    c->eip = 0x98cd38u; recomp_jump(c, 0x96059du); return;  /* 0098cd38 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cd4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92ce4u;  /* 0098cd4b MOV EAX,0xa92ce4 */
    c->eip = 0x98cd50u; recomp_jump(c, 0x96059du); return;  /* 0098cd50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cd6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92d08u;  /* 0098cd6b MOV EAX,0xa92d08 */
    c->eip = 0x98cd70u; recomp_jump(c, 0x96059du); return;  /* 0098cd70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cd88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92d2cu;  /* 0098cd88 MOV EAX,0xa92d2c */
    c->eip = 0x98cd8du; recomp_jump(c, 0x96059du); return;  /* 0098cd8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cdab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92d50u;  /* 0098cdab MOV EAX,0xa92d50 */
    c->eip = 0x98cdb0u; recomp_jump(c, 0x96059du); return;  /* 0098cdb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cdcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92d74u;  /* 0098cdcb MOV EAX,0xa92d74 */
    c->eip = 0x98cdd0u; recomp_jump(c, 0x96059du); return;  /* 0098cdd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cdf3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92da0u;  /* 0098cdf3 MOV EAX,0xa92da0 */
    c->eip = 0x98cdf8u; recomp_jump(c, 0x96059du); return;  /* 0098cdf8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ce0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92fd8u;  /* 0098ce0b MOV EAX,0xa92fd8 */
    c->eip = 0x98ce10u; recomp_jump(c, 0x96059du); return;  /* 0098ce10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ce2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92ea8u;  /* 0098ce2b MOV EAX,0xa92ea8 */
    c->eip = 0x98ce30u; recomp_jump(c, 0x96059du); return;  /* 0098ce30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ce48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92dc4u;  /* 0098ce48 MOV EAX,0xa92dc4 */
    c->eip = 0x98ce4du; recomp_jump(c, 0x96059du); return;  /* 0098ce4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ce94(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92e08u;  /* 0098ce94 MOV EAX,0xa92e08 */
    c->eip = 0x98ce99u; recomp_jump(c, 0x96059du); return;  /* 0098ce99 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cea8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92e2cu;  /* 0098cea8 MOV EAX,0xa92e2c */
    c->eip = 0x98ceadu; recomp_jump(c, 0x96059du); return;  /* 0098cead JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cecb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92e50u;  /* 0098cecb MOV EAX,0xa92e50 */
    c->eip = 0x98ced0u; recomp_jump(c, 0x96059du); return;  /* 0098ced0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cefb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92e84u;  /* 0098cefb MOV EAX,0xa92e84 */
    c->eip = 0x98cf00u; recomp_jump(c, 0x96059du); return;  /* 0098cf00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cf18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92eccu;  /* 0098cf18 MOV EAX,0xa92ecc */
    c->eip = 0x98cf1du; recomp_jump(c, 0x96059du); return;  /* 0098cf1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cf38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92ef0u;  /* 0098cf38 MOV EAX,0xa92ef0 */
    c->eip = 0x98cf3du; recomp_jump(c, 0x96059du); return;  /* 0098cf3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cf74(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92f24u;  /* 0098cf74 MOV EAX,0xa92f24 */
    c->eip = 0x98cf79u; recomp_jump(c, 0x96059du); return;  /* 0098cf79 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cfb4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92f68u;  /* 0098cfb4 MOV EAX,0xa92f68 */
    c->eip = 0x98cfb9u; recomp_jump(c, 0x96059du); return;  /* 0098cfb9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098cff0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa92fb4u;  /* 0098cff0 MOV EAX,0xa92fb4 */
    c->eip = 0x98cff5u; recomp_jump(c, 0x96059du); return;  /* 0098cff5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d013(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93004u;  /* 0098d013 MOV EAX,0xa93004 */
    c->eip = 0x98d018u; recomp_jump(c, 0x96059du); return;  /* 0098d018 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d041(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93038u;  /* 0098d041 MOV EAX,0xa93038 */
    c->eip = 0x98d046u; recomp_jump(c, 0x96059du); return;  /* 0098d046 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d05b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9305cu;  /* 0098d05b MOV EAX,0xa9305c */
    c->eip = 0x98d060u; recomp_jump(c, 0x96059du); return;  /* 0098d060 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d07b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93080u;  /* 0098d07b MOV EAX,0xa93080 */
    c->eip = 0x98d080u; recomp_jump(c, 0x96059du); return;  /* 0098d080 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d0a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa930acu;  /* 0098d0a6 MOV EAX,0xa930ac */
    c->eip = 0x98d0abu; recomp_jump(c, 0x96059du); return;  /* 0098d0ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d0bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa930d0u;  /* 0098d0bb MOV EAX,0xa930d0 */
    c->eip = 0x98d0c0u; recomp_jump(c, 0x96059du); return;  /* 0098d0c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d0db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa930f4u;  /* 0098d0db MOV EAX,0xa930f4 */
    c->eip = 0x98d0e0u; recomp_jump(c, 0x96059du); return;  /* 0098d0e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d0fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93118u;  /* 0098d0fb MOV EAX,0xa93118 */
    c->eip = 0x98d100u; recomp_jump(c, 0x96059du); return;  /* 0098d100 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d11b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9313cu;  /* 0098d11b MOV EAX,0xa9313c */
    c->eip = 0x98d120u; recomp_jump(c, 0x96059du); return;  /* 0098d120 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d13b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93160u;  /* 0098d13b MOV EAX,0xa93160 */
    c->eip = 0x98d140u; recomp_jump(c, 0x96059du); return;  /* 0098d140 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d15b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93184u;  /* 0098d15b MOV EAX,0xa93184 */
    c->eip = 0x98d160u; recomp_jump(c, 0x96059du); return;  /* 0098d160 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d17b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93208u;  /* 0098d17b MOV EAX,0xa93208 */
    c->eip = 0x98d180u; recomp_jump(c, 0x96059du); return;  /* 0098d180 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d198(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa931b0u;  /* 0098d198 MOV EAX,0xa931b0 */
    c->eip = 0x98d19du; recomp_jump(c, 0x96059du); return;  /* 0098d19d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d1ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa931e4u;  /* 0098d1ce MOV EAX,0xa931e4 */
    c->eip = 0x98d1d3u; recomp_jump(c, 0x96059du); return;  /* 0098d1d3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d1eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9322cu;  /* 0098d1eb MOV EAX,0xa9322c */
    c->eip = 0x98d1f0u; recomp_jump(c, 0x96059du); return;  /* 0098d1f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d21e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93260u;  /* 0098d21e MOV EAX,0xa93260 */
    c->eip = 0x98d223u; recomp_jump(c, 0x96059du); return;  /* 0098d223 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d243(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9328cu;  /* 0098d243 MOV EAX,0xa9328c */
    c->eip = 0x98d248u; recomp_jump(c, 0x96059du); return;  /* 0098d248 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d258(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa932b0u;  /* 0098d258 MOV EAX,0xa932b0 */
    c->eip = 0x98d25du; recomp_jump(c, 0x96059du); return;  /* 0098d25d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d27b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa932d4u;  /* 0098d27b MOV EAX,0xa932d4 */
    c->eip = 0x98d280u; recomp_jump(c, 0x96059du); return;  /* 0098d280 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d29b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa932f8u;  /* 0098d29b MOV EAX,0xa932f8 */
    c->eip = 0x98d2a0u; recomp_jump(c, 0x96059du); return;  /* 0098d2a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d2bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9331cu;  /* 0098d2bb MOV EAX,0xa9331c */
    c->eip = 0x98d2c0u; recomp_jump(c, 0x96059du); return;  /* 0098d2c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d2db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93340u;  /* 0098d2db MOV EAX,0xa93340 */
    c->eip = 0x98d2e0u; recomp_jump(c, 0x96059du); return;  /* 0098d2e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d2fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93364u;  /* 0098d2fb MOV EAX,0xa93364 */
    c->eip = 0x98d300u; recomp_jump(c, 0x96059du); return;  /* 0098d300 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d318(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93388u;  /* 0098d318 MOV EAX,0xa93388 */
    c->eip = 0x98d31du; recomp_jump(c, 0x96059du); return;  /* 0098d31d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d33b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa933acu;  /* 0098d33b MOV EAX,0xa933ac */
    c->eip = 0x98d340u; recomp_jump(c, 0x96059du); return;  /* 0098d340 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d35b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa933d0u;  /* 0098d35b MOV EAX,0xa933d0 */
    c->eip = 0x98d360u; recomp_jump(c, 0x96059du); return;  /* 0098d360 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d37b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa933f4u;  /* 0098d37b MOV EAX,0xa933f4 */
    c->eip = 0x98d380u; recomp_jump(c, 0x96059du); return;  /* 0098d380 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d39b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93418u;  /* 0098d39b MOV EAX,0xa93418 */
    c->eip = 0x98d3a0u; recomp_jump(c, 0x96059du); return;  /* 0098d3a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d3bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9343cu;  /* 0098d3bb MOV EAX,0xa9343c */
    c->eip = 0x98d3c0u; recomp_jump(c, 0x96059du); return;  /* 0098d3c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d3d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93460u;  /* 0098d3d8 MOV EAX,0xa93460 */
    c->eip = 0x98d3ddu; recomp_jump(c, 0x96059du); return;  /* 0098d3dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d3fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93484u;  /* 0098d3fb MOV EAX,0xa93484 */
    c->eip = 0x98d400u; recomp_jump(c, 0x96059du); return;  /* 0098d400 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d418(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa934a8u;  /* 0098d418 MOV EAX,0xa934a8 */
    c->eip = 0x98d41du; recomp_jump(c, 0x96059du); return;  /* 0098d41d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d438(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa934ccu;  /* 0098d438 MOV EAX,0xa934cc */
    c->eip = 0x98d43du; recomp_jump(c, 0x96059du); return;  /* 0098d43d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d463(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93500u;  /* 0098d463 MOV EAX,0xa93500 */
    c->eip = 0x98d468u; recomp_jump(c, 0x96059du); return;  /* 0098d468 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d478(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93524u;  /* 0098d478 MOV EAX,0xa93524 */
    c->eip = 0x98d47du; recomp_jump(c, 0x96059du); return;  /* 0098d47d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d49b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93548u;  /* 0098d49b MOV EAX,0xa93548 */
    c->eip = 0x98d4a0u; recomp_jump(c, 0x96059du); return;  /* 0098d4a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d4bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9356cu;  /* 0098d4bb MOV EAX,0xa9356c */
    c->eip = 0x98d4c0u; recomp_jump(c, 0x96059du); return;  /* 0098d4c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d4db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93590u;  /* 0098d4db MOV EAX,0xa93590 */
    c->eip = 0x98d4e0u; recomp_jump(c, 0x96059du); return;  /* 0098d4e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d4fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa935b4u;  /* 0098d4fb MOV EAX,0xa935b4 */
    c->eip = 0x98d500u; recomp_jump(c, 0x96059du); return;  /* 0098d500 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d523(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa935e0u;  /* 0098d523 MOV EAX,0xa935e0 */
    c->eip = 0x98d528u; recomp_jump(c, 0x96059du); return;  /* 0098d528 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d53b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93604u;  /* 0098d53b MOV EAX,0xa93604 */
    c->eip = 0x98d540u; recomp_jump(c, 0x96059du); return;  /* 0098d540 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d5a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93660u;  /* 0098d5a8 MOV EAX,0xa93660 */
    c->eip = 0x98d5adu; recomp_jump(c, 0x96059du); return;  /* 0098d5ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d5ea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9368cu;  /* 0098d5ea MOV EAX,0xa9368c */
    c->eip = 0x98d5efu; recomp_jump(c, 0x96059du); return;  /* 0098d5ef JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d6be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93718u;  /* 0098d6be MOV EAX,0xa93718 */
    c->eip = 0x98d6c3u; recomp_jump(c, 0x96059du); return;  /* 0098d6c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d6f1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9374cu;  /* 0098d6f1 MOV EAX,0xa9374c */
    c->eip = 0x98d6f6u; recomp_jump(c, 0x96059du); return;  /* 0098d6f6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d716(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93778u;  /* 0098d716 MOV EAX,0xa93778 */
    c->eip = 0x98d71bu; recomp_jump(c, 0x96059du); return;  /* 0098d71b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d733(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa937a4u;  /* 0098d733 MOV EAX,0xa937a4 */
    c->eip = 0x98d738u; recomp_jump(c, 0x96059du); return;  /* 0098d738 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d895(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93888u;  /* 0098d895 MOV EAX,0xa93888 */
    c->eip = 0x98d89au; recomp_jump(c, 0x96059du); return;  /* 0098d89a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d8b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa938b4u;  /* 0098d8b6 MOV EAX,0xa938b4 */
    c->eip = 0x98d8bbu; recomp_jump(c, 0x96059du); return;  /* 0098d8bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d930(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93940u;  /* 0098d930 MOV EAX,0xa93940 */
    c->eip = 0x98d935u; recomp_jump(c, 0x96059du); return;  /* 0098d935 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d964(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9396cu;  /* 0098d964 MOV EAX,0xa9396c */
    c->eip = 0x98d969u; recomp_jump(c, 0x96059du); return;  /* 0098d969 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d978(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93990u;  /* 0098d978 MOV EAX,0xa93990 */
    c->eip = 0x98d97du; recomp_jump(c, 0x96059du); return;  /* 0098d97d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d99b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa939b4u;  /* 0098d99b MOV EAX,0xa939b4 */
    c->eip = 0x98d9a0u; recomp_jump(c, 0x96059du); return;  /* 0098d9a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d9b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa939d8u;  /* 0098d9b8 MOV EAX,0xa939d8 */
    c->eip = 0x98d9bdu; recomp_jump(c, 0x96059du); return;  /* 0098d9bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d9d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa939fcu;  /* 0098d9d8 MOV EAX,0xa939fc */
    c->eip = 0x98d9ddu; recomp_jump(c, 0x96059du); return;  /* 0098d9dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098d9f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93a20u;  /* 0098d9f8 MOV EAX,0xa93a20 */
    c->eip = 0x98d9fdu; recomp_jump(c, 0x96059du); return;  /* 0098d9fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098da18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93a44u;  /* 0098da18 MOV EAX,0xa93a44 */
    c->eip = 0x98da1du; recomp_jump(c, 0x96059du); return;  /* 0098da1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098da38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93a68u;  /* 0098da38 MOV EAX,0xa93a68 */
    c->eip = 0x98da3du; recomp_jump(c, 0x96059du); return;  /* 0098da3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098da58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93a8cu;  /* 0098da58 MOV EAX,0xa93a8c */
    c->eip = 0x98da5du; recomp_jump(c, 0x96059du); return;  /* 0098da5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098daa1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93ad0u;  /* 0098daa1 MOV EAX,0xa93ad0 */
    c->eip = 0x98daa6u; recomp_jump(c, 0x96059du); return;  /* 0098daa6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dac6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93afcu;  /* 0098dac6 MOV EAX,0xa93afc */
    c->eip = 0x98dacbu; recomp_jump(c, 0x96059du); return;  /* 0098dacb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dadb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93b20u;  /* 0098dadb MOV EAX,0xa93b20 */
    c->eip = 0x98dae0u; recomp_jump(c, 0x96059du); return;  /* 0098dae0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098daf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93b44u;  /* 0098daf8 MOV EAX,0xa93b44 */
    c->eip = 0x98dafdu; recomp_jump(c, 0x96059du); return;  /* 0098dafd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dbd9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93bd8u;  /* 0098dbd9 MOV EAX,0xa93bd8 */
    c->eip = 0x98dbdeu; recomp_jump(c, 0x96059du); return;  /* 0098dbde JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dc24(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93c1cu;  /* 0098dc24 MOV EAX,0xa93c1c */
    c->eip = 0x98dc29u; recomp_jump(c, 0x96059du); return;  /* 0098dc29 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dc38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93c40u;  /* 0098dc38 MOV EAX,0xa93c40 */
    c->eip = 0x98dc3du; recomp_jump(c, 0x96059du); return;  /* 0098dc3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dc5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93c64u;  /* 0098dc5b MOV EAX,0xa93c64 */
    c->eip = 0x98dc60u; recomp_jump(c, 0x96059du); return;  /* 0098dc60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dc7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93c88u;  /* 0098dc7b MOV EAX,0xa93c88 */
    c->eip = 0x98dc80u; recomp_jump(c, 0x96059du); return;  /* 0098dc80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dc98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93cacu;  /* 0098dc98 MOV EAX,0xa93cac */
    c->eip = 0x98dc9du; recomp_jump(c, 0x96059du); return;  /* 0098dc9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dcb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93cd0u;  /* 0098dcb8 MOV EAX,0xa93cd0 */
    c->eip = 0x98dcbdu; recomp_jump(c, 0x96059du); return;  /* 0098dcbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dcd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93cf4u;  /* 0098dcd8 MOV EAX,0xa93cf4 */
    c->eip = 0x98dcddu; recomp_jump(c, 0x96059du); return;  /* 0098dcdd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dcf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93d18u;  /* 0098dcf8 MOV EAX,0xa93d18 */
    c->eip = 0x98dcfdu; recomp_jump(c, 0x96059du); return;  /* 0098dcfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dd18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93d3cu;  /* 0098dd18 MOV EAX,0xa93d3c */
    c->eip = 0x98dd1du; recomp_jump(c, 0x96059du); return;  /* 0098dd1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dd48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93d70u;  /* 0098dd48 MOV EAX,0xa93d70 */
    c->eip = 0x98dd4du; recomp_jump(c, 0x96059du); return;  /* 0098dd4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dd73(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93d9cu;  /* 0098dd73 MOV EAX,0xa93d9c */
    c->eip = 0x98dd78u; recomp_jump(c, 0x96059du); return;  /* 0098dd78 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ddc6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93de0u;  /* 0098ddc6 MOV EAX,0xa93de0 */
    c->eip = 0x98ddcbu; recomp_jump(c, 0x96059du); return;  /* 0098ddcb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ddd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93e04u;  /* 0098ddd8 MOV EAX,0xa93e04 */
    c->eip = 0x98ddddu; recomp_jump(c, 0x96059du); return;  /* 0098dddd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ddf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93e28u;  /* 0098ddf8 MOV EAX,0xa93e28 */
    c->eip = 0x98ddfdu; recomp_jump(c, 0x96059du); return;  /* 0098ddfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098de30(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93e64u;  /* 0098de30 MOV EAX,0xa93e64 */
    c->eip = 0x98de35u; recomp_jump(c, 0x96059du); return;  /* 0098de35 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098debd(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93ee8u;  /* 0098debd MOV EAX,0xa93ee8 */
    c->eip = 0x98dec2u; recomp_jump(c, 0x96059du); return;  /* 0098dec2 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098dfc4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa93f94u;  /* 0098dfc4 MOV EAX,0xa93f94 */
    c->eip = 0x98dfc9u; recomp_jump(c, 0x96059du); return;  /* 0098dfc9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e141(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa940c0u;  /* 0098e141 MOV EAX,0xa940c0 */
    c->eip = 0x98e146u; recomp_jump(c, 0x96059du); return;  /* 0098e146 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e17b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94104u;  /* 0098e17b MOV EAX,0xa94104 */
    c->eip = 0x98e180u; recomp_jump(c, 0x96059du); return;  /* 0098e180 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e1a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94174u;  /* 0098e1a6 MOV EAX,0xa94174 */
    c->eip = 0x98e1abu; recomp_jump(c, 0x96059du); return;  /* 0098e1ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e1d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa941b8u;  /* 0098e1d8 MOV EAX,0xa941b8 */
    c->eip = 0x98e1ddu; recomp_jump(c, 0x96059du); return;  /* 0098e1dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e24e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94148u;  /* 0098e24e MOV EAX,0xa94148 */
    c->eip = 0x98e253u; recomp_jump(c, 0x96059du); return;  /* 0098e253 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e270(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa941e4u;  /* 0098e270 MOV EAX,0xa941e4 */
    c->eip = 0x98e275u; recomp_jump(c, 0x96059du); return;  /* 0098e275 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e2c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94278u;  /* 0098e2c6 MOV EAX,0xa94278 */
    c->eip = 0x98e2cbu; recomp_jump(c, 0x96059du); return;  /* 0098e2cb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e2e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94210u;  /* 0098e2e6 MOV EAX,0xa94210 */
    c->eip = 0x98e2ebu; recomp_jump(c, 0x96059du); return;  /* 0098e2eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e300(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9423cu;  /* 0098e300 MOV EAX,0xa9423c */
    c->eip = 0x98e305u; recomp_jump(c, 0x96059du); return;  /* 0098e305 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e318(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9429cu;  /* 0098e318 MOV EAX,0xa9429c */
    c->eip = 0x98e31du; recomp_jump(c, 0x96059du); return;  /* 0098e31d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e346(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9430cu;  /* 0098e346 MOV EAX,0xa9430c */
    c->eip = 0x98e34bu; recomp_jump(c, 0x96059du); return;  /* 0098e34b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e370(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94348u;  /* 0098e370 MOV EAX,0xa94348 */
    c->eip = 0x98e375u; recomp_jump(c, 0x96059du); return;  /* 0098e375 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e388(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9436cu;  /* 0098e388 MOV EAX,0xa9436c */
    c->eip = 0x98e38du; recomp_jump(c, 0x96059du); return;  /* 0098e38d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e3fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa942e0u;  /* 0098e3fe MOV EAX,0xa942e0 */
    c->eip = 0x98e403u; recomp_jump(c, 0x96059du); return;  /* 0098e403 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e420(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94398u;  /* 0098e420 MOV EAX,0xa94398 */
    c->eip = 0x98e425u; recomp_jump(c, 0x96059du); return;  /* 0098e425 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e438(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa943bcu;  /* 0098e438 MOV EAX,0xa943bc */
    c->eip = 0x98e43du; recomp_jump(c, 0x96059du); return;  /* 0098e43d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e458(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa943e0u;  /* 0098e458 MOV EAX,0xa943e0 */
    c->eip = 0x98e45du; recomp_jump(c, 0x96059du); return;  /* 0098e45d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e483(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9440cu;  /* 0098e483 MOV EAX,0xa9440c */
    c->eip = 0x98e488u; recomp_jump(c, 0x96059du); return;  /* 0098e488 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e498(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94430u;  /* 0098e498 MOV EAX,0xa94430 */
    c->eip = 0x98e49du; recomp_jump(c, 0x96059du); return;  /* 0098e49d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e4b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94454u;  /* 0098e4b8 MOV EAX,0xa94454 */
    c->eip = 0x98e4bdu; recomp_jump(c, 0x96059du); return;  /* 0098e4bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e4f4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94488u;  /* 0098e4f4 MOV EAX,0xa94488 */
    c->eip = 0x98e4f9u; recomp_jump(c, 0x96059du); return;  /* 0098e4f9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e508(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa944acu;  /* 0098e508 MOV EAX,0xa944ac */
    c->eip = 0x98e50du; recomp_jump(c, 0x96059du); return;  /* 0098e50d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e528(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa944d0u;  /* 0098e528 MOV EAX,0xa944d0 */
    c->eip = 0x98e52du; recomp_jump(c, 0x96059du); return;  /* 0098e52d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e548(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa944f4u;  /* 0098e548 MOV EAX,0xa944f4 */
    c->eip = 0x98e54du; recomp_jump(c, 0x96059du); return;  /* 0098e54d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e591(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94538u;  /* 0098e591 MOV EAX,0xa94538 */
    c->eip = 0x98e596u; recomp_jump(c, 0x96059du); return;  /* 0098e596 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e5d7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9457cu;  /* 0098e5d7 MOV EAX,0xa9457c */
    c->eip = 0x98e5dcu; recomp_jump(c, 0x96059du); return;  /* 0098e5dc JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e5fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa945a0u;  /* 0098e5fb MOV EAX,0xa945a0 */
    c->eip = 0x98e600u; recomp_jump(c, 0x96059du); return;  /* 0098e600 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e70b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94654u;  /* 0098e70b MOV EAX,0xa94654 */
    c->eip = 0x98e710u; recomp_jump(c, 0x96059du); return;  /* 0098e710 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e754(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94698u;  /* 0098e754 MOV EAX,0xa94698 */
    c->eip = 0x98e759u; recomp_jump(c, 0x96059du); return;  /* 0098e759 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e768(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa946bcu;  /* 0098e768 MOV EAX,0xa946bc */
    c->eip = 0x98e76du; recomp_jump(c, 0x96059du); return;  /* 0098e76d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e78b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa946e0u;  /* 0098e78b MOV EAX,0xa946e0 */
    c->eip = 0x98e790u; recomp_jump(c, 0x96059du); return;  /* 0098e790 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e7b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9470cu;  /* 0098e7b6 MOV EAX,0xa9470c */
    c->eip = 0x98e7bbu; recomp_jump(c, 0x96059du); return;  /* 0098e7bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e7cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94730u;  /* 0098e7cb MOV EAX,0xa94730 */
    c->eip = 0x98e7d0u; recomp_jump(c, 0x96059du); return;  /* 0098e7d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e7f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9475cu;  /* 0098e7f6 MOV EAX,0xa9475c */
    c->eip = 0x98e7fbu; recomp_jump(c, 0x96059du); return;  /* 0098e7fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e80b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa947c8u;  /* 0098e80b MOV EAX,0xa947c8 */
    c->eip = 0x98e810u; recomp_jump(c, 0x96059du); return;  /* 0098e810 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e828(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94780u;  /* 0098e828 MOV EAX,0xa94780 */
    c->eip = 0x98e82du; recomp_jump(c, 0x96059du); return;  /* 0098e82d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e848(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa947a4u;  /* 0098e848 MOV EAX,0xa947a4 */
    c->eip = 0x98e84du; recomp_jump(c, 0x96059du); return;  /* 0098e84d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e873(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa947f4u;  /* 0098e873 MOV EAX,0xa947f4 */
    c->eip = 0x98e878u; recomp_jump(c, 0x96059du); return;  /* 0098e878 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e8a1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94820u;  /* 0098e8a1 MOV EAX,0xa94820 */
    c->eip = 0x98e8a6u; recomp_jump(c, 0x96059du); return;  /* 0098e8a6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e8c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9484cu;  /* 0098e8c3 MOV EAX,0xa9484c */
    c->eip = 0x98e8c8u; recomp_jump(c, 0x96059du); return;  /* 0098e8c8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e8ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94880u;  /* 0098e8ee MOV EAX,0xa94880 */
    c->eip = 0x98e8f3u; recomp_jump(c, 0x96059du); return;  /* 0098e8f3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e921(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa948acu;  /* 0098e921 MOV EAX,0xa948ac */
    c->eip = 0x98e926u; recomp_jump(c, 0x96059du); return;  /* 0098e926 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e9b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94918u;  /* 0098e9b0 MOV EAX,0xa94918 */
    c->eip = 0x98e9b5u; recomp_jump(c, 0x96059du); return;  /* 0098e9b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e9c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9493cu;  /* 0098e9c8 MOV EAX,0xa9493c */
    c->eip = 0x98e9cdu; recomp_jump(c, 0x96059du); return;  /* 0098e9cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098e9f9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94960u;  /* 0098e9f9 MOV EAX,0xa94960 */
    c->eip = 0x98e9feu; recomp_jump(c, 0x96059du); return;  /* 0098e9fe JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ea18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94984u;  /* 0098ea18 MOV EAX,0xa94984 */
    c->eip = 0x98ea1du; recomp_jump(c, 0x96059du); return;  /* 0098ea1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eaaa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa949f0u;  /* 0098eaaa MOV EAX,0xa949f0 */
    c->eip = 0x98eaafu; recomp_jump(c, 0x96059du); return;  /* 0098eaaf JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eadb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94a24u;  /* 0098eadb MOV EAX,0xa94a24 */
    c->eip = 0x98eae0u; recomp_jump(c, 0x96059du); return;  /* 0098eae0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eb11(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94a50u;  /* 0098eb11 MOV EAX,0xa94a50 */
    c->eip = 0x98eb16u; recomp_jump(c, 0x96059du); return;  /* 0098eb16 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eb28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94a74u;  /* 0098eb28 MOV EAX,0xa94a74 */
    c->eip = 0x98eb2du; recomp_jump(c, 0x96059du); return;  /* 0098eb2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eb48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94a98u;  /* 0098eb48 MOV EAX,0xa94a98 */
    c->eip = 0x98eb4du; recomp_jump(c, 0x96059du); return;  /* 0098eb4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eba9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94accu;  /* 0098eba9 MOV EAX,0xa94acc */
    c->eip = 0x98ebaeu; recomp_jump(c, 0x96059du); return;  /* 0098ebae JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ebcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94af0u;  /* 0098ebcb MOV EAX,0xa94af0 */
    c->eip = 0x98ebd0u; recomp_jump(c, 0x96059du); return;  /* 0098ebd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ec0f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94b2cu;  /* 0098ec0f MOV EAX,0xa94b2c */
    c->eip = 0x98ec14u; recomp_jump(c, 0x96059du); return;  /* 0098ec14 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ec41(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94b58u;  /* 0098ec41 MOV EAX,0xa94b58 */
    c->eip = 0x98ec46u; recomp_jump(c, 0x96059du); return;  /* 0098ec46 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ece6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94bd4u;  /* 0098ece6 MOV EAX,0xa94bd4 */
    c->eip = 0x98ecebu; recomp_jump(c, 0x96059du); return;  /* 0098eceb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ecfb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94bf8u;  /* 0098ecfb MOV EAX,0xa94bf8 */
    c->eip = 0x98ed00u; recomp_jump(c, 0x96059du); return;  /* 0098ed00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ed1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94c1cu;  /* 0098ed1b MOV EAX,0xa94c1c */
    c->eip = 0x98ed20u; recomp_jump(c, 0x96059du); return;  /* 0098ed20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ed49(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94c40u;  /* 0098ed49 MOV EAX,0xa94c40 */
    c->eip = 0x98ed4eu; recomp_jump(c, 0x96059du); return;  /* 0098ed4e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ede6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94cacu;  /* 0098ede6 MOV EAX,0xa94cac */
    c->eip = 0x98edebu; recomp_jump(c, 0x96059du); return;  /* 0098edeb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098edf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94cd0u;  /* 0098edf8 MOV EAX,0xa94cd0 */
    c->eip = 0x98edfdu; recomp_jump(c, 0x96059du); return;  /* 0098edfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ee31(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94cfcu;  /* 0098ee31 MOV EAX,0xa94cfc */
    c->eip = 0x98ee36u; recomp_jump(c, 0x96059du); return;  /* 0098ee36 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ee4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94d20u;  /* 0098ee4b MOV EAX,0xa94d20 */
    c->eip = 0x98ee50u; recomp_jump(c, 0x96059du); return;  /* 0098ee50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ee81(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94d4cu;  /* 0098ee81 MOV EAX,0xa94d4c */
    c->eip = 0x98ee86u; recomp_jump(c, 0x96059du); return;  /* 0098ee86 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ee98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94d70u;  /* 0098ee98 MOV EAX,0xa94d70 */
    c->eip = 0x98ee9du; recomp_jump(c, 0x96059du); return;  /* 0098ee9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eeb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94d94u;  /* 0098eeb8 MOV EAX,0xa94d94 */
    c->eip = 0x98eebdu; recomp_jump(c, 0x96059du); return;  /* 0098eebd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eee0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94dc0u;  /* 0098eee0 MOV EAX,0xa94dc0 */
    c->eip = 0x98eee5u; recomp_jump(c, 0x96059du); return;  /* 0098eee5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098eef8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94de4u;  /* 0098eef8 MOV EAX,0xa94de4 */
    c->eip = 0x98eefdu; recomp_jump(c, 0x96059du); return;  /* 0098eefd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ef4f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94e30u;  /* 0098ef4f MOV EAX,0xa94e30 */
    c->eip = 0x98ef54u; recomp_jump(c, 0x96059du); return;  /* 0098ef54 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098efbf(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94e9cu;  /* 0098efbf MOV EAX,0xa94e9c */
    c->eip = 0x98efc4u; recomp_jump(c, 0x96059du); return;  /* 0098efc4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098efe0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94ec8u;  /* 0098efe0 MOV EAX,0xa94ec8 */
    c->eip = 0x98efe5u; recomp_jump(c, 0x96059du); return;  /* 0098efe5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f006(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94ef4u;  /* 0098f006 MOV EAX,0xa94ef4 */
    c->eip = 0x98f00bu; recomp_jump(c, 0x96059du); return;  /* 0098f00b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f0d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa94fd0u;  /* 0098f0d0 MOV EAX,0xa94fd0 */
    c->eip = 0x98f0d5u; recomp_jump(c, 0x96059du); return;  /* 0098f0d5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f14c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9501cu;  /* 0098f14c MOV EAX,0xa9501c */
    c->eip = 0x98f151u; recomp_jump(c, 0x96059du); return;  /* 0098f151 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f170(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95048u;  /* 0098f170 MOV EAX,0xa95048 */
    c->eip = 0x98f175u; recomp_jump(c, 0x96059du); return;  /* 0098f175 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f18b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9506cu;  /* 0098f18b MOV EAX,0xa9506c */
    c->eip = 0x98f190u; recomp_jump(c, 0x96059du); return;  /* 0098f190 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f215(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa950d0u;  /* 0098f215 MOV EAX,0xa950d0 */
    c->eip = 0x98f21au; recomp_jump(c, 0x96059du); return;  /* 0098f21a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f228(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa950f4u;  /* 0098f228 MOV EAX,0xa950f4 */
    c->eip = 0x98f22du; recomp_jump(c, 0x96059du); return;  /* 0098f22d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f256(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95120u;  /* 0098f256 MOV EAX,0xa95120 */
    c->eip = 0x98f25bu; recomp_jump(c, 0x96059du); return;  /* 0098f25b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f28c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9515cu;  /* 0098f28c MOV EAX,0xa9515c */
    c->eip = 0x98f291u; recomp_jump(c, 0x96059du); return;  /* 0098f291 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f2a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95180u;  /* 0098f2a8 MOV EAX,0xa95180 */
    c->eip = 0x98f2adu; recomp_jump(c, 0x96059du); return;  /* 0098f2ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f2ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa951a4u;  /* 0098f2ce MOV EAX,0xa951a4 */
    c->eip = 0x98f2d3u; recomp_jump(c, 0x96059du); return;  /* 0098f2d3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f2eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa951c8u;  /* 0098f2eb MOV EAX,0xa951c8 */
    c->eip = 0x98f2f0u; recomp_jump(c, 0x96059du); return;  /* 0098f2f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f329(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa951fcu;  /* 0098f329 MOV EAX,0xa951fc */
    c->eip = 0x98f32eu; recomp_jump(c, 0x96059du); return;  /* 0098f32e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f34b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95220u;  /* 0098f34b MOV EAX,0xa95220 */
    c->eip = 0x98f350u; recomp_jump(c, 0x96059du); return;  /* 0098f350 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f384(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95254u;  /* 0098f384 MOV EAX,0xa95254 */
    c->eip = 0x98f389u; recomp_jump(c, 0x96059du); return;  /* 0098f389 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f3a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95280u;  /* 0098f3a3 MOV EAX,0xa95280 */
    c->eip = 0x98f3a8u; recomp_jump(c, 0x96059du); return;  /* 0098f3a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f3d1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa952b4u;  /* 0098f3d1 MOV EAX,0xa952b4 */
    c->eip = 0x98f3d6u; recomp_jump(c, 0x96059du); return;  /* 0098f3d6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f3eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa953a4u;  /* 0098f3eb MOV EAX,0xa953a4 */
    c->eip = 0x98f3f0u; recomp_jump(c, 0x96059du); return;  /* 0098f3f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f42c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa952f0u;  /* 0098f42c MOV EAX,0xa952f0 */
    c->eip = 0x98f431u; recomp_jump(c, 0x96059du); return;  /* 0098f431 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f480(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95334u;  /* 0098f480 MOV EAX,0xa95334 */
    c->eip = 0x98f485u; recomp_jump(c, 0x96059du); return;  /* 0098f485 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f4d5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95380u;  /* 0098f4d5 MOV EAX,0xa95380 */
    c->eip = 0x98f4dau; recomp_jump(c, 0x96059du); return;  /* 0098f4da JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f4ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa953c8u;  /* 0098f4ee MOV EAX,0xa953c8 */
    c->eip = 0x98f4f3u; recomp_jump(c, 0x96059du); return;  /* 0098f4f3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f508(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa953ecu;  /* 0098f508 MOV EAX,0xa953ec */
    c->eip = 0x98f50du; recomp_jump(c, 0x96059du); return;  /* 0098f50d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f528(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95410u;  /* 0098f528 MOV EAX,0xa95410 */
    c->eip = 0x98f52du; recomp_jump(c, 0x96059du); return;  /* 0098f52d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f54b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95434u;  /* 0098f54b MOV EAX,0xa95434 */
    c->eip = 0x98f550u; recomp_jump(c, 0x96059du); return;  /* 0098f550 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f584(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95468u;  /* 0098f584 MOV EAX,0xa95468 */
    c->eip = 0x98f589u; recomp_jump(c, 0x96059du); return;  /* 0098f589 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f5c4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa954acu;  /* 0098f5c4 MOV EAX,0xa954ac */
    c->eip = 0x98f5c9u; recomp_jump(c, 0x96059du); return;  /* 0098f5c9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f5d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa954d0u;  /* 0098f5d8 MOV EAX,0xa954d0 */
    c->eip = 0x98f5ddu; recomp_jump(c, 0x96059du); return;  /* 0098f5dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f603(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa954fcu;  /* 0098f603 MOV EAX,0xa954fc */
    c->eip = 0x98f608u; recomp_jump(c, 0x96059du); return;  /* 0098f608 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f61b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95520u;  /* 0098f61b MOV EAX,0xa95520 */
    c->eip = 0x98f620u; recomp_jump(c, 0x96059du); return;  /* 0098f620 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f643(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9554cu;  /* 0098f643 MOV EAX,0xa9554c */
    c->eip = 0x98f648u; recomp_jump(c, 0x96059du); return;  /* 0098f648 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f666(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95578u;  /* 0098f666 MOV EAX,0xa95578 */
    c->eip = 0x98f66bu; recomp_jump(c, 0x96059du); return;  /* 0098f66b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f690(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa955b4u;  /* 0098f690 MOV EAX,0xa955b4 */
    c->eip = 0x98f695u; recomp_jump(c, 0x96059du); return;  /* 0098f695 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f74c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95630u;  /* 0098f74c MOV EAX,0xa95630 */
    c->eip = 0x98f751u; recomp_jump(c, 0x96059du); return;  /* 0098f751 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f780(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9566cu;  /* 0098f780 MOV EAX,0xa9566c */
    c->eip = 0x98f785u; recomp_jump(c, 0x96059du); return;  /* 0098f785 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f7a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa956a0u;  /* 0098f7a8 MOV EAX,0xa956a0 */
    c->eip = 0x98f7adu; recomp_jump(c, 0x96059du); return;  /* 0098f7ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f858(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9570cu;  /* 0098f858 MOV EAX,0xa9570c */
    c->eip = 0x98f85du; recomp_jump(c, 0x96059du); return;  /* 0098f85d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f886(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95738u;  /* 0098f886 MOV EAX,0xa95738 */
    c->eip = 0x98f88bu; recomp_jump(c, 0x96059du); return;  /* 0098f88b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f8c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95784u;  /* 0098f8c0 MOV EAX,0xa95784 */
    c->eip = 0x98f8c5u; recomp_jump(c, 0x96059du); return;  /* 0098f8c5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f968(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa957f0u;  /* 0098f968 MOV EAX,0xa957f0 */
    c->eip = 0x98f96du; recomp_jump(c, 0x96059du); return;  /* 0098f96d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f988(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95814u;  /* 0098f988 MOV EAX,0xa95814 */
    c->eip = 0x98f98du; recomp_jump(c, 0x96059du); return;  /* 0098f98d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098f9ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95838u;  /* 0098f9ab MOV EAX,0xa95838 */
    c->eip = 0x98f9b0u; recomp_jump(c, 0x96059du); return;  /* 0098f9b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fa4c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9589cu;  /* 0098fa4c MOV EAX,0xa9589c */
    c->eip = 0x98fa51u; recomp_jump(c, 0x96059du); return;  /* 0098fa51 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fa76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9597cu;  /* 0098fa76 MOV EAX,0xa9597c */
    c->eip = 0x98fa7bu; recomp_jump(c, 0x96059du); return;  /* 0098fa7b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fa98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa958d0u;  /* 0098fa98 MOV EAX,0xa958d0 */
    c->eip = 0x98fa9du; recomp_jump(c, 0x96059du); return;  /* 0098fa9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fad0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa958fcu;  /* 0098fad0 MOV EAX,0xa958fc */
    c->eip = 0x98fad5u; recomp_jump(c, 0x96059du); return;  /* 0098fad5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fb18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95950u;  /* 0098fb18 MOV EAX,0xa95950 */
    c->eip = 0x98fb1du; recomp_jump(c, 0x96059du); return;  /* 0098fb1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fb6f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa959c8u;  /* 0098fb6f MOV EAX,0xa959c8 */
    c->eip = 0x98fb74u; recomp_jump(c, 0x96059du); return;  /* 0098fb74 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fbe0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95a2cu;  /* 0098fbe0 MOV EAX,0xa95a2c */
    c->eip = 0x98fbe5u; recomp_jump(c, 0x96059du); return;  /* 0098fbe5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fbfb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95a50u;  /* 0098fbfb MOV EAX,0xa95a50 */
    c->eip = 0x98fc00u; recomp_jump(c, 0x96059du); return;  /* 0098fc00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fc50(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95a94u;  /* 0098fc50 MOV EAX,0xa95a94 */
    c->eip = 0x98fc55u; recomp_jump(c, 0x96059du); return;  /* 0098fc55 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fc6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95ab8u;  /* 0098fc6b MOV EAX,0xa95ab8 */
    c->eip = 0x98fc70u; recomp_jump(c, 0x96059du); return;  /* 0098fc70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fcb2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95af4u;  /* 0098fcb2 MOV EAX,0xa95af4 */
    c->eip = 0x98fcb7u; recomp_jump(c, 0x96059du); return;  /* 0098fcb7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fcd6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95b20u;  /* 0098fcd6 MOV EAX,0xa95b20 */
    c->eip = 0x98fcdbu; recomp_jump(c, 0x96059du); return;  /* 0098fcdb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fcf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95b54u;  /* 0098fcf8 MOV EAX,0xa95b54 */
    c->eip = 0x98fcfdu; recomp_jump(c, 0x96059du); return;  /* 0098fcfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fd23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95b80u;  /* 0098fd23 MOV EAX,0xa95b80 */
    c->eip = 0x98fd28u; recomp_jump(c, 0x96059du); return;  /* 0098fd28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fd62(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95bbcu;  /* 0098fd62 MOV EAX,0xa95bbc */
    c->eip = 0x98fd67u; recomp_jump(c, 0x96059du); return;  /* 0098fd67 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fd78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95be0u;  /* 0098fd78 MOV EAX,0xa95be0 */
    c->eip = 0x98fd7du; recomp_jump(c, 0x96059du); return;  /* 0098fd7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fdc7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95c24u;  /* 0098fdc7 MOV EAX,0xa95c24 */
    c->eip = 0x98fdccu; recomp_jump(c, 0x96059du); return;  /* 0098fdcc JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fdeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95c48u;  /* 0098fdeb MOV EAX,0xa95c48 */
    c->eip = 0x98fdf0u; recomp_jump(c, 0x96059du); return;  /* 0098fdf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fe24(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95c7cu;  /* 0098fe24 MOV EAX,0xa95c7c */
    c->eip = 0x98fe29u; recomp_jump(c, 0x96059du); return;  /* 0098fe29 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fe54(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95cb0u;  /* 0098fe54 MOV EAX,0xa95cb0 */
    c->eip = 0x98fe59u; recomp_jump(c, 0x96059du); return;  /* 0098fe59 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fe6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95cd4u;  /* 0098fe6b MOV EAX,0xa95cd4 */
    c->eip = 0x98fe70u; recomp_jump(c, 0x96059du); return;  /* 0098fe70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098fe88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95cf8u;  /* 0098fe88 MOV EAX,0xa95cf8 */
    c->eip = 0x98fe8du; recomp_jump(c, 0x96059du); return;  /* 0098fe8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098feee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95d34u;  /* 0098feee MOV EAX,0xa95d34 */
    c->eip = 0x98fef3u; recomp_jump(c, 0x96059du); return;  /* 0098fef3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ff58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95da8u;  /* 0098ff58 MOV EAX,0xa95da8 */
    c->eip = 0x98ff5du; recomp_jump(c, 0x96059du); return;  /* 0098ff5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ff80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95dd4u;  /* 0098ff80 MOV EAX,0xa95dd4 */
    c->eip = 0x98ff85u; recomp_jump(c, 0x96059du); return;  /* 0098ff85 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ffa6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95e00u;  /* 0098ffa6 MOV EAX,0xa95e00 */
    c->eip = 0x98ffabu; recomp_jump(c, 0x96059du); return;  /* 0098ffab JMP 0x96059d */
}
__attribute__((noinline)) void fn_0098ffb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95e24u;  /* 0098ffb8 MOV EAX,0xa95e24 */
    c->eip = 0x98ffbdu; recomp_jump(c, 0x96059du); return;  /* 0098ffbd JMP 0x96059d */
}
bool unit_00980050(X86* c, uint32_t va) {
    switch (va) {
    case 0x980050: fn_00980050(c); return true;
    case 0x980073: fn_00980073(c); return true;
    case 0x980096: fn_00980096(c); return true;
    case 0x9800a8: fn_009800a8(c); return true;
    case 0x9800cb: fn_009800cb(c); return true;
    case 0x9800eb: fn_009800eb(c); return true;
    case 0x980181: fn_00980181(c); return true;
    case 0x98019b: fn_0098019b(c); return true;
    case 0x98020e: fn_0098020e(c); return true;
    case 0x980228: fn_00980228(c); return true;
    case 0x98028a: fn_0098028a(c); return true;
    case 0x9802b6: fn_009802b6(c); return true;
    case 0x9802ec: fn_009802ec(c); return true;
    case 0x98031b: fn_0098031b(c); return true;
    case 0x980349: fn_00980349(c); return true;
    case 0x9803b5: fn_009803b5(c); return true;
    case 0x98041e: fn_0098041e(c); return true;
    case 0x98043b: fn_0098043b(c); return true;
    case 0x98045b: fn_0098045b(c); return true;
    case 0x9804f3: fn_009804f3(c); return true;
    case 0x98052f: fn_0098052f(c); return true;
    case 0x980569: fn_00980569(c); return true;
    case 0x98061f: fn_0098061f(c); return true;
    case 0x98067a: fn_0098067a(c); return true;
    case 0x98069b: fn_0098069b(c); return true;
    case 0x9806b8: fn_009806b8(c); return true;
    case 0x9806d8: fn_009806d8(c); return true;
    case 0x9806f8: fn_009806f8(c); return true;
    case 0x980734: fn_00980734(c); return true;
    case 0x980748: fn_00980748(c); return true;
    case 0x9807c6: fn_009807c6(c); return true;
    case 0x9807d8: fn_009807d8(c); return true;
    case 0x9807fb: fn_009807fb(c); return true;
    case 0x980893: fn_00980893(c); return true;
    case 0x9808ab: fn_009808ab(c); return true;
    case 0x9808c8: fn_009808c8(c); return true;
    case 0x9808e8: fn_009808e8(c); return true;
    case 0x980916: fn_00980916(c); return true;
    case 0x98094c: fn_0098094c(c); return true;
    case 0x980983: fn_00980983(c); return true;
    case 0x9809b6: fn_009809b6(c); return true;
    case 0x9809de: fn_009809de(c); return true;
    case 0x9809f8: fn_009809f8(c); return true;
    case 0x980a1b: fn_00980a1b(c); return true;
    case 0x980a46: fn_00980a46(c); return true;
    case 0x980a68: fn_00980a68(c); return true;
    case 0x980a93: fn_00980a93(c); return true;
    case 0x980aa8: fn_00980aa8(c); return true;
    case 0x980acb: fn_00980acb(c); return true;
    case 0x980aeb: fn_00980aeb(c); return true;
    case 0x980b0b: fn_00980b0b(c); return true;
    case 0x980b28: fn_00980b28(c); return true;
    case 0x980b4b: fn_00980b4b(c); return true;
    case 0x980b68: fn_00980b68(c); return true;
    case 0x980bb7: fn_00980bb7(c); return true;
    case 0x980bf7: fn_00980bf7(c); return true;
    case 0x980c48: fn_00980c48(c); return true;
    case 0x980c98: fn_00980c98(c); return true;
    case 0x980cd9: fn_00980cd9(c); return true;
    case 0x980cf8: fn_00980cf8(c); return true;
    case 0x980d23: fn_00980d23(c); return true;
    case 0x980d43: fn_00980d43(c); return true;
    case 0x980d58: fn_00980d58(c); return true;
    case 0x980d83: fn_00980d83(c); return true;
    case 0x980da6: fn_00980da6(c); return true;
    case 0x980dd4: fn_00980dd4(c); return true;
    case 0x980df3: fn_00980df3(c); return true;
    case 0x980e08: fn_00980e08(c); return true;
    case 0x980e2b: fn_00980e2b(c); return true;
    case 0x980e6c: fn_00980e6c(c); return true;
    case 0x980e88: fn_00980e88(c); return true;
    case 0x980f0d: fn_00980f0d(c); return true;
    case 0x980f41: fn_00980f41(c); return true;
    case 0x980f97: fn_00980f97(c); return true;
    case 0x980fcc: fn_00980fcc(c); return true;
    case 0x980fe8: fn_00980fe8(c); return true;
    case 0x981008: fn_00981008(c); return true;
    case 0x981028: fn_00981028(c); return true;
    case 0x981048: fn_00981048(c); return true;
    case 0x981076: fn_00981076(c); return true;
    case 0x98108b: fn_0098108b(c); return true;
    case 0x9810d7: fn_009810d7(c); return true;
    case 0x9810f8: fn_009810f8(c); return true;
    case 0x981118: fn_00981118(c); return true;
    case 0x981138: fn_00981138(c); return true;
    case 0x98117a: fn_0098117a(c); return true;
    case 0x9811b6: fn_009811b6(c); return true;
    case 0x9811cb: fn_009811cb(c); return true;
    case 0x9811eb: fn_009811eb(c); return true;
    case 0x981210: fn_00981210(c); return true;
    case 0x98124e: fn_0098124e(c); return true;
    case 0x98128c: fn_0098128c(c); return true;
    case 0x9812b0: fn_009812b0(c); return true;
    case 0x9812d6: fn_009812d6(c); return true;
    case 0x9812f0: fn_009812f0(c); return true;
    case 0x98130b: fn_0098130b(c); return true;
    case 0x981330: fn_00981330(c); return true;
    case 0x9813aa: fn_009813aa(c); return true;
    case 0x9813c8: fn_009813c8(c); return true;
    case 0x9813f0: fn_009813f0(c); return true;
    case 0x981408: fn_00981408(c); return true;
    case 0x981428: fn_00981428(c); return true;
    case 0x981456: fn_00981456(c); return true;
    case 0x981468: fn_00981468(c); return true;
    case 0x981488: fn_00981488(c); return true;
    case 0x9814cc: fn_009814cc(c); return true;
    case 0x9814e8: fn_009814e8(c); return true;
    case 0x981508: fn_00981508(c); return true;
    case 0x981578: fn_00981578(c); return true;
    case 0x981598: fn_00981598(c); return true;
    case 0x9815c3: fn_009815c3(c); return true;
    case 0x981604: fn_00981604(c); return true;
    case 0x981639: fn_00981639(c); return true;
    case 0x98165b: fn_0098165b(c); return true;
    case 0x98167b: fn_0098167b(c); return true;
    case 0x9816ae: fn_009816ae(c); return true;
    case 0x9816d6: fn_009816d6(c); return true;
    case 0x9816e8: fn_009816e8(c); return true;
    case 0x981708: fn_00981708(c); return true;
    case 0x981728: fn_00981728(c); return true;
    case 0x98175b: fn_0098175b(c); return true;
    case 0x98177b: fn_0098177b(c); return true;
    case 0x981798: fn_00981798(c); return true;
    case 0x9817d6: fn_009817d6(c); return true;
    case 0x981801: fn_00981801(c); return true;
    case 0x981826: fn_00981826(c); return true;
    case 0x98183b: fn_0098183b(c); return true;
    case 0x981866: fn_00981866(c); return true;
    case 0x981878: fn_00981878(c); return true;
    case 0x9818e0: fn_009818e0(c); return true;
    case 0x9818f8: fn_009818f8(c); return true;
    case 0x981923: fn_00981923(c); return true;
    case 0x981938: fn_00981938(c); return true;
    case 0x98195b: fn_0098195b(c); return true;
    case 0x981980: fn_00981980(c); return true;
    case 0x981b95: fn_00981b95(c); return true;
    case 0x981ba8: fn_00981ba8(c); return true;
    case 0x981bc8: fn_00981bc8(c); return true;
    case 0x981be8: fn_00981be8(c); return true;
    case 0x981c13: fn_00981c13(c); return true;
    case 0x981c33: fn_00981c33(c); return true;
    case 0x981c48: fn_00981c48(c); return true;
    case 0x981c76: fn_00981c76(c); return true;
    case 0x981c8b: fn_00981c8b(c); return true;
    case 0x981ca8: fn_00981ca8(c); return true;
    case 0x981ccb: fn_00981ccb(c); return true;
    case 0x981d0c: fn_00981d0c(c); return true;
    case 0x981d48: fn_00981d48(c); return true;
    case 0x981d6b: fn_00981d6b(c); return true;
    case 0x981db1: fn_00981db1(c); return true;
    case 0x981dce: fn_00981dce(c); return true;
    case 0x981de8: fn_00981de8(c); return true;
    case 0x981e0b: fn_00981e0b(c); return true;
    case 0x981e28: fn_00981e28(c); return true;
    case 0x981e5e: fn_00981e5e(c); return true;
    case 0x981e83: fn_00981e83(c); return true;
    case 0x981ea6: fn_00981ea6(c); return true;
    case 0x981eb8: fn_00981eb8(c); return true;
    case 0x981ed8: fn_00981ed8(c); return true;
    case 0x981f3a: fn_00981f3a(c); return true;
    case 0x981f8a: fn_00981f8a(c); return true;
    case 0x981fa8: fn_00981fa8(c); return true;
    case 0x981ff7: fn_00981ff7(c); return true;
    case 0x982055: fn_00982055(c); return true;
    case 0x98208c: fn_0098208c(c); return true;
    case 0x9820be: fn_009820be(c); return true;
    case 0x9820d8: fn_009820d8(c); return true;
    case 0x982106: fn_00982106(c); return true;
    case 0x982189: fn_00982189(c); return true;
    case 0x9821ab: fn_009821ab(c); return true;
    case 0x9821c8: fn_009821c8(c); return true;
    case 0x982201: fn_00982201(c); return true;
    case 0x982218: fn_00982218(c); return true;
    case 0x982238: fn_00982238(c); return true;
    case 0x982263: fn_00982263(c); return true;
    case 0x982278: fn_00982278(c); return true;
    case 0x982298: fn_00982298(c); return true;
    case 0x9822c6: fn_009822c6(c); return true;
    case 0x9822db: fn_009822db(c); return true;
    case 0x9822fb: fn_009822fb(c); return true;
    case 0x982318: fn_00982318(c); return true;
    case 0x982338: fn_00982338(c); return true;
    case 0x982358: fn_00982358(c); return true;
    case 0x9823af: fn_009823af(c); return true;
    case 0x9823f2: fn_009823f2(c); return true;
    case 0x982416: fn_00982416(c); return true;
    case 0x982430: fn_00982430(c); return true;
    case 0x98246f: fn_0098246f(c); return true;
    case 0x98249e: fn_0098249e(c); return true;
    case 0x9824b8: fn_009824b8(c); return true;
    case 0x9824d8: fn_009824d8(c); return true;
    case 0x982506: fn_00982506(c); return true;
    case 0x982531: fn_00982531(c); return true;
    case 0x982548: fn_00982548(c); return true;
    case 0x98256b: fn_0098256b(c); return true;
    case 0x982588: fn_00982588(c); return true;
    case 0x9825c1: fn_009825c1(c); return true;
    case 0x9825d8: fn_009825d8(c); return true;
    case 0x982603: fn_00982603(c); return true;
    case 0x982638: fn_00982638(c); return true;
    case 0x982658: fn_00982658(c); return true;
    case 0x982678: fn_00982678(c); return true;
    case 0x9826a3: fn_009826a3(c); return true;
    case 0x9826b8: fn_009826b8(c); return true;
    case 0x9826f0: fn_009826f0(c); return true;
    case 0x982708: fn_00982708(c); return true;
    case 0x98278e: fn_0098278e(c); return true;
    case 0x9827b3: fn_009827b3(c); return true;
    case 0x9827c8: fn_009827c8(c); return true;
    case 0x9827f6: fn_009827f6(c); return true;
    case 0x982808: fn_00982808(c); return true;
    case 0x982836: fn_00982836(c); return true;
    case 0x982848: fn_00982848(c); return true;
    case 0x982879: fn_00982879(c); return true;
    case 0x98289b: fn_0098289b(c); return true;
    case 0x9828b8: fn_009828b8(c); return true;
    case 0x9828e3: fn_009828e3(c); return true;
    case 0x9828f8: fn_009828f8(c); return true;
    case 0x98291b: fn_0098291b(c); return true;
    case 0x98293b: fn_0098293b(c); return true;
    case 0x982958: fn_00982958(c); return true;
    case 0x982978: fn_00982978(c); return true;
    case 0x982998: fn_00982998(c); return true;
    case 0x9829bb: fn_009829bb(c); return true;
    case 0x9829e6: fn_009829e6(c); return true;
    case 0x982a3d: fn_00982a3d(c); return true;
    case 0x982a66: fn_00982a66(c); return true;
    case 0x982ab2: fn_00982ab2(c); return true;
    case 0x982ac8: fn_00982ac8(c); return true;
    case 0x982aeb: fn_00982aeb(c); return true;
    case 0x982b6f: fn_00982b6f(c); return true;
    case 0x982b96: fn_00982b96(c); return true;
    case 0x982ba8: fn_00982ba8(c); return true;
    case 0x982be0: fn_00982be0(c); return true;
    case 0x982c1c: fn_00982c1c(c); return true;
    case 0x982c38: fn_00982c38(c); return true;
    case 0x982c71: fn_00982c71(c); return true;
    case 0x982c98: fn_00982c98(c); return true;
    case 0x982cb8: fn_00982cb8(c); return true;
    case 0x982cd8: fn_00982cd8(c); return true;
    case 0x982d08: fn_00982d08(c); return true;
    case 0x982d28: fn_00982d28(c); return true;
    case 0x982d48: fn_00982d48(c); return true;
    case 0x982d68: fn_00982d68(c); return true;
    case 0x982d88: fn_00982d88(c); return true;
    case 0x982dae: fn_00982dae(c); return true;
    case 0x982dd8: fn_00982dd8(c); return true;
    case 0x982e10: fn_00982e10(c); return true;
    case 0x982e38: fn_00982e38(c); return true;
    case 0x982e58: fn_00982e58(c); return true;
    case 0x982ef0: fn_00982ef0(c); return true;
    case 0x982f3b: fn_00982f3b(c); return true;
    case 0x982f70: fn_00982f70(c); return true;
    case 0x982fa0: fn_00982fa0(c); return true;
    case 0x982ff1: fn_00982ff1(c); return true;
    case 0x98304d: fn_0098304d(c); return true;
    case 0x9830fa: fn_009830fa(c); return true;
    case 0x98311b: fn_0098311b(c); return true;
    case 0x983158: fn_00983158(c); return true;
    case 0x9831a8: fn_009831a8(c); return true;
    case 0x9831c8: fn_009831c8(c); return true;
    case 0x98321f: fn_0098321f(c); return true;
    case 0x983243: fn_00983243(c); return true;
    case 0x983260: fn_00983260(c); return true;
    case 0x983293: fn_00983293(c); return true;
    case 0x9833f3: fn_009833f3(c); return true;
    case 0x983410: fn_00983410(c); return true;
    case 0x983440: fn_00983440(c); return true;
    case 0x983488: fn_00983488(c); return true;
    case 0x9835b0: fn_009835b0(c); return true;
    case 0x983748: fn_00983748(c); return true;
    case 0x9837c0: fn_009837c0(c); return true;
    case 0x9837d8: fn_009837d8(c); return true;
    case 0x9837f8: fn_009837f8(c); return true;
    case 0x98381b: fn_0098381b(c); return true;
    case 0x983838: fn_00983838(c); return true;
    case 0x98387c: fn_0098387c(c); return true;
    case 0x9838a0: fn_009838a0(c); return true;
    case 0x9838be: fn_009838be(c); return true;
    case 0x9838d8: fn_009838d8(c); return true;
    case 0x98390b: fn_0098390b(c); return true;
    case 0x983936: fn_00983936(c); return true;
    case 0x983956: fn_00983956(c); return true;
    case 0x98397c: fn_0098397c(c); return true;
    case 0x9839a3: fn_009839a3(c); return true;
    case 0x9839b8: fn_009839b8(c); return true;
    case 0x9839db: fn_009839db(c); return true;
    case 0x983a03: fn_00983a03(c); return true;
    case 0x983a18: fn_00983a18(c); return true;
    case 0x983a51: fn_00983a51(c); return true;
    case 0x983a76: fn_00983a76(c); return true;
    case 0x983a88: fn_00983a88(c); return true;
    case 0x983ab6: fn_00983ab6(c); return true;
    case 0x983ac8: fn_00983ac8(c); return true;
    case 0x983ae8: fn_00983ae8(c); return true;
    case 0x983b10: fn_00983b10(c); return true;
    case 0x983b3e: fn_00983b3e(c); return true;
    case 0x983b58: fn_00983b58(c); return true;
    case 0x983b7b: fn_00983b7b(c); return true;
    case 0x983bb1: fn_00983bb1(c); return true;
    case 0x983bd6: fn_00983bd6(c); return true;
    case 0x983c20: fn_00983c20(c); return true;
    case 0x983c38: fn_00983c38(c); return true;
    case 0x983c5b: fn_00983c5b(c); return true;
    case 0x983c78: fn_00983c78(c); return true;
    case 0x983cb0: fn_00983cb0(c); return true;
    case 0x983cc8: fn_00983cc8(c); return true;
    case 0x983ceb: fn_00983ceb(c); return true;
    case 0x983d37: fn_00983d37(c); return true;
    case 0x983d5b: fn_00983d5b(c); return true;
    case 0x983d7b: fn_00983d7b(c); return true;
    case 0x983d9b: fn_00983d9b(c); return true;
    case 0x983db8: fn_00983db8(c); return true;
    case 0x983e34: fn_00983e34(c); return true;
    case 0x983ea4: fn_00983ea4(c); return true;
    case 0x983ec3: fn_00983ec3(c); return true;
    case 0x983edb: fn_00983edb(c); return true;
    case 0x983ef8: fn_00983ef8(c); return true;
    case 0x983f26: fn_00983f26(c); return true;
    case 0x983f3b: fn_00983f3b(c); return true;
    case 0x983f66: fn_00983f66(c); return true;
    case 0x983f86: fn_00983f86(c); return true;
    case 0x983fb1: fn_00983fb1(c); return true;
    case 0x983fd6: fn_00983fd6(c); return true;
    case 0x984001: fn_00984001(c); return true;
    case 0x984031: fn_00984031(c); return true;
    case 0x984061: fn_00984061(c); return true;
    case 0x98407b: fn_0098407b(c); return true;
    case 0x98409b: fn_0098409b(c); return true;
    case 0x9840bb: fn_009840bb(c); return true;
    case 0x9840e9: fn_009840e9(c); return true;
    case 0x984108: fn_00984108(c); return true;
    case 0x98412e: fn_0098412e(c); return true;
    case 0x984153: fn_00984153(c); return true;
    case 0x98417c: fn_0098417c(c); return true;
    case 0x9841a3: fn_009841a3(c); return true;
    case 0x9841e0: fn_009841e0(c); return true;
    case 0x9841f8: fn_009841f8(c); return true;
    case 0x984223: fn_00984223(c); return true;
    case 0x98423b: fn_0098423b(c); return true;
    case 0x984258: fn_00984258(c); return true;
    case 0x984297: fn_00984297(c); return true;
    case 0x9842be: fn_009842be(c); return true;
    case 0x9842db: fn_009842db(c); return true;
    case 0x98430e: fn_0098430e(c); return true;
    case 0x98432b: fn_0098432b(c); return true;
    case 0x98434b: fn_0098434b(c); return true;
    case 0x98436b: fn_0098436b(c); return true;
    case 0x9843ac: fn_009843ac(c); return true;
    case 0x9843d6: fn_009843d6(c); return true;
    case 0x984401: fn_00984401(c); return true;
    case 0x984431: fn_00984431(c); return true;
    case 0x98445c: fn_0098445c(c); return true;
    case 0x98447e: fn_0098447e(c); return true;
    case 0x98449e: fn_0098449e(c); return true;
    case 0x9844be: fn_009844be(c); return true;
    case 0x9844de: fn_009844de(c); return true;
    case 0x984511: fn_00984511(c); return true;
    case 0x984528: fn_00984528(c); return true;
    case 0x98454b: fn_0098454b(c); return true;
    case 0x984568: fn_00984568(c); return true;
    case 0x98458b: fn_0098458b(c); return true;
    case 0x9845a8: fn_009845a8(c); return true;
    case 0x9845c8: fn_009845c8(c); return true;
    case 0x9845e8: fn_009845e8(c); return true;
    case 0x98460b: fn_0098460b(c); return true;
    case 0x98463e: fn_0098463e(c); return true;
    case 0x984658: fn_00984658(c); return true;
    case 0x98467b: fn_0098467b(c); return true;
    case 0x984698: fn_00984698(c); return true;
    case 0x9846b8: fn_009846b8(c); return true;
    case 0x9846ee: fn_009846ee(c); return true;
    case 0x984708: fn_00984708(c); return true;
    case 0x98472b: fn_0098472b(c); return true;
    case 0x984756: fn_00984756(c); return true;
    case 0x984768: fn_00984768(c); return true;
    case 0x984788: fn_00984788(c); return true;
    case 0x9847b6: fn_009847b6(c); return true;
    case 0x9847cb: fn_009847cb(c); return true;
    case 0x9847fc: fn_009847fc(c); return true;
    case 0x984870: fn_00984870(c); return true;
    case 0x984893: fn_00984893(c); return true;
    case 0x9848ab: fn_009848ab(c); return true;
    case 0x9848d3: fn_009848d3(c); return true;
    case 0x9848eb: fn_009848eb(c); return true;
    case 0x984908: fn_00984908(c); return true;
    case 0x984933: fn_00984933(c); return true;
    case 0x984948: fn_00984948(c); return true;
    case 0x984981: fn_00984981(c); return true;
    case 0x984998: fn_00984998(c); return true;
    case 0x9849bb: fn_009849bb(c); return true;
    case 0x9849e3: fn_009849e3(c); return true;
    case 0x9849f8: fn_009849f8(c); return true;
    case 0x984a1b: fn_00984a1b(c); return true;
    case 0x984a46: fn_00984a46(c); return true;
    case 0x984a74: fn_00984a74(c); return true;
    case 0x984a88: fn_00984a88(c); return true;
    case 0x984aa8: fn_00984aa8(c); return true;
    case 0x984acb: fn_00984acb(c); return true;
    case 0x984b0c: fn_00984b0c(c); return true;
    case 0x984b39: fn_00984b39(c); return true;
    case 0x984b66: fn_00984b66(c); return true;
    case 0x984b78: fn_00984b78(c); return true;
    case 0x984bb1: fn_00984bb1(c); return true;
    case 0x984bc8: fn_00984bc8(c); return true;
    case 0x984c5d: fn_00984c5d(c); return true;
    case 0x984c7e: fn_00984c7e(c); return true;
    case 0x984ca9: fn_00984ca9(c); return true;
    case 0x984cfd: fn_00984cfd(c); return true;
    case 0x984d18: fn_00984d18(c); return true;
    case 0x984d72: fn_00984d72(c); return true;
    case 0x984da1: fn_00984da1(c); return true;
    case 0x984dbe: fn_00984dbe(c); return true;
    case 0x984e34: fn_00984e34(c); return true;
    case 0x984e48: fn_00984e48(c); return true;
    case 0x984ea5: fn_00984ea5(c); return true;
    case 0x984ed1: fn_00984ed1(c); return true;
    case 0x984eeb: fn_00984eeb(c); return true;
    case 0x984f3a: fn_00984f3a(c); return true;
    case 0x984f9a: fn_00984f9a(c); return true;
    case 0x984fc6: fn_00984fc6(c); return true;
    case 0x984fdb: fn_00984fdb(c); return true;
    case 0x985000: fn_00985000(c); return true;
    case 0x985023: fn_00985023(c); return true;
    case 0x985064: fn_00985064(c); return true;
    case 0x9850a7: fn_009850a7(c); return true;
    case 0x9850c8: fn_009850c8(c); return true;
    case 0x9850e8: fn_009850e8(c); return true;
    case 0x98510b: fn_0098510b(c); return true;
    case 0x98513e: fn_0098513e(c); return true;
    case 0x985160: fn_00985160(c); return true;
    case 0x985178: fn_00985178(c); return true;
    case 0x985198: fn_00985198(c); return true;
    case 0x9851b8: fn_009851b8(c); return true;
    case 0x9851d8: fn_009851d8(c); return true;
    case 0x9851fb: fn_009851fb(c); return true;
    case 0x98523c: fn_0098523c(c); return true;
    case 0x985258: fn_00985258(c); return true;
    case 0x985278: fn_00985278(c); return true;
    case 0x985298: fn_00985298(c); return true;
    case 0x9852bb: fn_009852bb(c); return true;
    case 0x9852d8: fn_009852d8(c); return true;
    case 0x98530c: fn_0098530c(c); return true;
    case 0x98532b: fn_0098532b(c); return true;
    case 0x985377: fn_00985377(c); return true;
    case 0x985398: fn_00985398(c); return true;
    case 0x9853bb: fn_009853bb(c); return true;
    case 0x9853ee: fn_009853ee(c); return true;
    case 0x985429: fn_00985429(c); return true;
    case 0x98544b: fn_0098544b(c); return true;
    case 0x98546b: fn_0098546b(c); return true;
    case 0x98548b: fn_0098548b(c); return true;
    case 0x9854b3: fn_009854b3(c); return true;
    case 0x9854c8: fn_009854c8(c); return true;
    case 0x9854eb: fn_009854eb(c); return true;
    case 0x98553d: fn_0098553d(c); return true;
    case 0x985560: fn_00985560(c); return true;
    case 0x985580: fn_00985580(c); return true;
    case 0x98559b: fn_0098559b(c); return true;
    case 0x9855b8: fn_009855b8(c); return true;
    case 0x9855db: fn_009855db(c); return true;
    case 0x985600: fn_00985600(c); return true;
    case 0x98561b: fn_0098561b(c); return true;
    case 0x98563b: fn_0098563b(c); return true;
    case 0x98565e: fn_0098565e(c); return true;
    case 0x985678: fn_00985678(c); return true;
    case 0x9856a3: fn_009856a3(c); return true;
    case 0x9856b8: fn_009856b8(c); return true;
    case 0x9856db: fn_009856db(c); return true;
    case 0x985706: fn_00985706(c); return true;
    case 0x985726: fn_00985726(c); return true;
    case 0x98573b: fn_0098573b(c); return true;
    case 0x98577c: fn_0098577c(c); return true;
    case 0x9857c4: fn_009857c4(c); return true;
    case 0x9857db: fn_009857db(c); return true;
    case 0x985806: fn_00985806(c); return true;
    case 0x98581b: fn_0098581b(c); return true;
    case 0x985846: fn_00985846(c); return true;
    case 0x985858: fn_00985858(c); return true;
    case 0x9858db: fn_009858db(c); return true;
    case 0x9858f8: fn_009858f8(c); return true;
    case 0x98591b: fn_0098591b(c); return true;
    case 0x985968: fn_00985968(c); return true;
    case 0x98599e: fn_0098599e(c); return true;
    case 0x9859c6: fn_009859c6(c); return true;
    case 0x9859d8: fn_009859d8(c); return true;
    case 0x985a11: fn_00985a11(c); return true;
    case 0x985a36: fn_00985a36(c); return true;
    case 0x985a4b: fn_00985a4b(c); return true;
    case 0x985a8c: fn_00985a8c(c); return true;
    case 0x985aab: fn_00985aab(c); return true;
    case 0x985acb: fn_00985acb(c); return true;
    case 0x985aeb: fn_00985aeb(c); return true;
    case 0x985b0b: fn_00985b0b(c); return true;
    case 0x985b2b: fn_00985b2b(c); return true;
    case 0x985b5b: fn_00985b5b(c); return true;
    case 0x985b7b: fn_00985b7b(c); return true;
    case 0x985ba6: fn_00985ba6(c); return true;
    case 0x985bbb: fn_00985bbb(c); return true;
    case 0x985bdb: fn_00985bdb(c); return true;
    case 0x985bfb: fn_00985bfb(c); return true;
    case 0x985c1b: fn_00985c1b(c); return true;
    case 0x985c3b: fn_00985c3b(c); return true;
    case 0x985c58: fn_00985c58(c); return true;
    case 0x985c7b: fn_00985c7b(c); return true;
    case 0x985c9b: fn_00985c9b(c); return true;
    case 0x985cbb: fn_00985cbb(c); return true;
    case 0x985cdb: fn_00985cdb(c); return true;
    case 0x985d03: fn_00985d03(c); return true;
    case 0x985d1b: fn_00985d1b(c); return true;
    case 0x985d43: fn_00985d43(c); return true;
    case 0x985d58: fn_00985d58(c); return true;
    case 0x985d7b: fn_00985d7b(c); return true;
    case 0x985d98: fn_00985d98(c); return true;
    case 0x985dbb: fn_00985dbb(c); return true;
    case 0x985df7: fn_00985df7(c); return true;
    case 0x985e3c: fn_00985e3c(c); return true;
    case 0x985e58: fn_00985e58(c); return true;
    case 0x985ebb: fn_00985ebb(c); return true;
    case 0x985eee: fn_00985eee(c); return true;
    case 0x985f21: fn_00985f21(c); return true;
    case 0x985f3b: fn_00985f3b(c); return true;
    case 0x985f5b: fn_00985f5b(c); return true;
    case 0x985f97: fn_00985f97(c); return true;
    case 0x986003: fn_00986003(c); return true;
    case 0x986018: fn_00986018(c); return true;
    case 0x986040: fn_00986040(c); return true;
    case 0x98605b: fn_0098605b(c); return true;
    case 0x986078: fn_00986078(c); return true;
    case 0x986098: fn_00986098(c); return true;
    case 0x9860bb: fn_009860bb(c); return true;
    case 0x9860f7: fn_009860f7(c); return true;
    case 0x98613c: fn_0098613c(c); return true;
    case 0x986158: fn_00986158(c); return true;
    case 0x986178: fn_00986178(c); return true;
    case 0x9861a6: fn_009861a6(c); return true;
    case 0x9861bb: fn_009861bb(c); return true;
    case 0x9861e3: fn_009861e3(c); return true;
    case 0x98620e: fn_0098620e(c); return true;
    case 0x98624c: fn_0098624c(c); return true;
    case 0x98626b: fn_0098626b(c); return true;
    case 0x986293: fn_00986293(c); return true;
    case 0x9862b3: fn_009862b3(c); return true;
    case 0x9862c8: fn_009862c8(c); return true;
    case 0x9862e8: fn_009862e8(c); return true;
    case 0x98630b: fn_0098630b(c); return true;
    case 0x98632b: fn_0098632b(c); return true;
    case 0x986369: fn_00986369(c); return true;
    case 0x9863b5: fn_009863b5(c); return true;
    case 0x9863fa: fn_009863fa(c); return true;
    case 0x986418: fn_00986418(c); return true;
    case 0x986451: fn_00986451(c); return true;
    case 0x98646b: fn_0098646b(c); return true;
    case 0x986488: fn_00986488(c); return true;
    case 0x9864cf: fn_009864cf(c); return true;
    case 0x9864e8: fn_009864e8(c); return true;
    case 0x98650b: fn_0098650b(c); return true;
    case 0x98652b: fn_0098652b(c); return true;
    case 0x98654b: fn_0098654b(c); return true;
    case 0x98656b: fn_0098656b(c); return true;
    case 0x986588: fn_00986588(c); return true;
    case 0x9865ab: fn_009865ab(c); return true;
    case 0x9865cb: fn_009865cb(c); return true;
    case 0x9865eb: fn_009865eb(c); return true;
    case 0x986608: fn_00986608(c); return true;
    case 0x98662b: fn_0098662b(c); return true;
    case 0x986656: fn_00986656(c); return true;
    case 0x986668: fn_00986668(c); return true;
    case 0x9866ba: fn_009866ba(c); return true;
    case 0x9866db: fn_009866db(c); return true;
    case 0x9866fb: fn_009866fb(c); return true;
    case 0x98671b: fn_0098671b(c); return true;
    case 0x986743: fn_00986743(c); return true;
    case 0x98675b: fn_0098675b(c); return true;
    case 0x986786: fn_00986786(c); return true;
    case 0x986798: fn_00986798(c); return true;
    case 0x9867bb: fn_009867bb(c); return true;
    case 0x9867db: fn_009867db(c); return true;
    case 0x9867fb: fn_009867fb(c); return true;
    case 0x98682c: fn_0098682c(c); return true;
    case 0x98684e: fn_0098684e(c); return true;
    case 0x986868: fn_00986868(c); return true;
    case 0x986888: fn_00986888(c); return true;
    case 0x9868bc: fn_009868bc(c); return true;
    case 0x9868d8: fn_009868d8(c); return true;
    case 0x9868f8: fn_009868f8(c); return true;
    case 0x98692c: fn_0098692c(c); return true;
    case 0x98696a: fn_0098696a(c); return true;
    case 0x986996: fn_00986996(c); return true;
    case 0x9869ab: fn_009869ab(c); return true;
    case 0x9869ce: fn_009869ce(c); return true;
    case 0x9869e8: fn_009869e8(c); return true;
    case 0x986a21: fn_00986a21(c); return true;
    case 0x986a3b: fn_00986a3b(c); return true;
    case 0x986a5b: fn_00986a5b(c); return true;
    case 0x986a83: fn_00986a83(c); return true;
    case 0x986a98: fn_00986a98(c); return true;
    case 0x986ac3: fn_00986ac3(c); return true;
    case 0x986ae3: fn_00986ae3(c); return true;
    case 0x986af8: fn_00986af8(c); return true;
    case 0x986b20: fn_00986b20(c); return true;
    case 0x986b3b: fn_00986b3b(c); return true;
    case 0x986b5b: fn_00986b5b(c); return true;
    case 0x986b7b: fn_00986b7b(c); return true;
    case 0x986b98: fn_00986b98(c); return true;
    case 0x986bb8: fn_00986bb8(c); return true;
    case 0x986bf0: fn_00986bf0(c); return true;
    case 0x986c1e: fn_00986c1e(c); return true;
    case 0x986c3b: fn_00986c3b(c); return true;
    case 0x986c5b: fn_00986c5b(c); return true;
    case 0x986c83: fn_00986c83(c); return true;
    case 0x986cab: fn_00986cab(c); return true;
    case 0x986ccb: fn_00986ccb(c); return true;
    case 0x986ceb: fn_00986ceb(c); return true;
    case 0x986d0b: fn_00986d0b(c); return true;
    case 0x986d2b: fn_00986d2b(c); return true;
    case 0x986d4b: fn_00986d4b(c); return true;
    case 0x986d6b: fn_00986d6b(c); return true;
    case 0x986d8b: fn_00986d8b(c); return true;
    case 0x986dab: fn_00986dab(c); return true;
    case 0x986dcb: fn_00986dcb(c); return true;
    case 0x986deb: fn_00986deb(c); return true;
    case 0x986e0b: fn_00986e0b(c); return true;
    case 0x986e2b: fn_00986e2b(c); return true;
    case 0x986e4b: fn_00986e4b(c); return true;
    case 0x986e6b: fn_00986e6b(c); return true;
    case 0x986e8b: fn_00986e8b(c); return true;
    case 0x986eab: fn_00986eab(c); return true;
    case 0x986ecb: fn_00986ecb(c); return true;
    case 0x986eeb: fn_00986eeb(c); return true;
    case 0x986f0b: fn_00986f0b(c); return true;
    case 0x986f2b: fn_00986f2b(c); return true;
    case 0x986f4b: fn_00986f4b(c); return true;
    case 0x986f6b: fn_00986f6b(c); return true;
    case 0x986f8b: fn_00986f8b(c); return true;
    case 0x986fab: fn_00986fab(c); return true;
    case 0x986fcb: fn_00986fcb(c); return true;
    case 0x986feb: fn_00986feb(c); return true;
    case 0x98700b: fn_0098700b(c); return true;
    case 0x98702b: fn_0098702b(c); return true;
    case 0x98704b: fn_0098704b(c); return true;
    case 0x98706b: fn_0098706b(c); return true;
    case 0x98708b: fn_0098708b(c); return true;
    case 0x9870ab: fn_009870ab(c); return true;
    case 0x9870cb: fn_009870cb(c); return true;
    case 0x9870eb: fn_009870eb(c); return true;
    case 0x98710b: fn_0098710b(c); return true;
    case 0x98712b: fn_0098712b(c); return true;
    case 0x98714b: fn_0098714b(c); return true;
    case 0x98716b: fn_0098716b(c); return true;
    case 0x98718b: fn_0098718b(c); return true;
    case 0x9871ab: fn_009871ab(c); return true;
    case 0x9871cb: fn_009871cb(c); return true;
    case 0x9871eb: fn_009871eb(c); return true;
    case 0x98720b: fn_0098720b(c); return true;
    case 0x98722b: fn_0098722b(c); return true;
    case 0x98724b: fn_0098724b(c); return true;
    case 0x98726b: fn_0098726b(c); return true;
    case 0x98728b: fn_0098728b(c); return true;
    case 0x9872ab: fn_009872ab(c); return true;
    case 0x9872ea: fn_009872ea(c); return true;
    case 0x987308: fn_00987308(c); return true;
    case 0x987341: fn_00987341(c); return true;
    case 0x987360: fn_00987360(c); return true;
    case 0x98737b: fn_0098737b(c); return true;
    case 0x987398: fn_00987398(c); return true;
    case 0x9873bb: fn_009873bb(c); return true;
    case 0x9873d8: fn_009873d8(c); return true;
    case 0x987406: fn_00987406(c); return true;
    case 0x98741b: fn_0098741b(c); return true;
    case 0x987438: fn_00987438(c); return true;
    case 0x987479: fn_00987479(c); return true;
    case 0x98749b: fn_0098749b(c); return true;
    case 0x9874ce: fn_009874ce(c); return true;
    case 0x9874f0: fn_009874f0(c); return true;
    case 0x987508: fn_00987508(c); return true;
    case 0x98753e: fn_0098753e(c); return true;
    case 0x987558: fn_00987558(c); return true;
    case 0x987589: fn_00987589(c); return true;
    case 0x9875b6: fn_009875b6(c); return true;
    case 0x9875d3: fn_009875d3(c); return true;
    case 0x9875f6: fn_009875f6(c); return true;
    case 0x987616: fn_00987616(c); return true;
    case 0x987628: fn_00987628(c); return true;
    case 0x98764b: fn_0098764b(c); return true;
    case 0x98766b: fn_0098766b(c); return true;
    case 0x9876ac: fn_009876ac(c); return true;
    case 0x9876cb: fn_009876cb(c); return true;
    case 0x9876eb: fn_009876eb(c); return true;
    case 0x98770b: fn_0098770b(c); return true;
    case 0x987728: fn_00987728(c); return true;
    case 0x98776c: fn_0098776c(c); return true;
    case 0x98779b: fn_0098779b(c); return true;
    case 0x9877dc: fn_009877dc(c); return true;
    case 0x987800: fn_00987800(c); return true;
    case 0x987820: fn_00987820(c); return true;
    case 0x987854: fn_00987854(c); return true;
    case 0x987868: fn_00987868(c); return true;
    case 0x987888: fn_00987888(c); return true;
    case 0x9878d4: fn_009878d4(c); return true;
    case 0x9878eb: fn_009878eb(c); return true;
    case 0x987913: fn_00987913(c); return true;
    case 0x987928: fn_00987928(c); return true;
    case 0x987956: fn_00987956(c); return true;
    case 0x98796b: fn_0098796b(c); return true;
    case 0x98798b: fn_0098798b(c); return true;
    case 0x9879a8: fn_009879a8(c); return true;
    case 0x9879cb: fn_009879cb(c); return true;
    case 0x9879eb: fn_009879eb(c); return true;
    case 0x987a34: fn_00987a34(c); return true;
    case 0x987a61: fn_00987a61(c); return true;
    case 0x987a78: fn_00987a78(c); return true;
    case 0x987a9b: fn_00987a9b(c); return true;
    case 0x987acb: fn_00987acb(c); return true;
    case 0x987b09: fn_00987b09(c); return true;
    case 0x987b28: fn_00987b28(c); return true;
    case 0x987b50: fn_00987b50(c); return true;
    case 0x987b68: fn_00987b68(c); return true;
    case 0x987bb1: fn_00987bb1(c); return true;
    case 0x987be9: fn_00987be9(c); return true;
    case 0x987c08: fn_00987c08(c); return true;
    case 0x987c4c: fn_00987c4c(c); return true;
    case 0x987c6b: fn_00987c6b(c); return true;
    case 0x987c88: fn_00987c88(c); return true;
    case 0x987cab: fn_00987cab(c); return true;
    case 0x987ccb: fn_00987ccb(c); return true;
    case 0x987ceb: fn_00987ceb(c); return true;
    case 0x987d08: fn_00987d08(c); return true;
    case 0x987d3b: fn_00987d3b(c); return true;
    case 0x987d79: fn_00987d79(c); return true;
    case 0x987d98: fn_00987d98(c); return true;
    case 0x987def: fn_00987def(c); return true;
    case 0x987e08: fn_00987e08(c); return true;
    case 0x987e33: fn_00987e33(c); return true;
    case 0x987e48: fn_00987e48(c); return true;
    case 0x987e89: fn_00987e89(c); return true;
    case 0x987eea: fn_00987eea(c); return true;
    case 0x987f08: fn_00987f08(c); return true;
    case 0x987f3b: fn_00987f3b(c); return true;
    case 0x987f5b: fn_00987f5b(c); return true;
    case 0x987f91: fn_00987f91(c); return true;
    case 0x987fa8: fn_00987fa8(c); return true;
    case 0x987fe7: fn_00987fe7(c); return true;
    case 0x988024: fn_00988024(c); return true;
    case 0x988046: fn_00988046(c); return true;
    case 0x98805b: fn_0098805b(c); return true;
    case 0x988078: fn_00988078(c); return true;
    case 0x98809b: fn_0098809b(c); return true;
    case 0x9880cb: fn_009880cb(c); return true;
    case 0x9880fb: fn_009880fb(c); return true;
    case 0x988118: fn_00988118(c); return true;
    case 0x988138: fn_00988138(c); return true;
    case 0x98815b: fn_0098815b(c); return true;
    case 0x988178: fn_00988178(c); return true;
    case 0x988198: fn_00988198(c); return true;
    case 0x9881d7: fn_009881d7(c); return true;
    case 0x988209: fn_00988209(c); return true;
    case 0x988233: fn_00988233(c); return true;
    case 0x98824b: fn_0098824b(c); return true;
    case 0x98826b: fn_0098826b(c); return true;
    case 0x988288: fn_00988288(c); return true;
    case 0x9882ab: fn_009882ab(c); return true;
    case 0x9882c8: fn_009882c8(c); return true;
    case 0x9882e8: fn_009882e8(c); return true;
    case 0x988308: fn_00988308(c); return true;
    case 0x988328: fn_00988328(c); return true;
    case 0x988348: fn_00988348(c); return true;
    case 0x988368: fn_00988368(c); return true;
    case 0x98838b: fn_0098838b(c); return true;
    case 0x988402: fn_00988402(c); return true;
    case 0x988472: fn_00988472(c); return true;
    case 0x988488: fn_00988488(c); return true;
    case 0x9884ab: fn_009884ab(c); return true;
    case 0x9884cb: fn_009884cb(c); return true;
    case 0x9884f6: fn_009884f6(c); return true;
    case 0x988508: fn_00988508(c); return true;
    case 0x988528: fn_00988528(c); return true;
    case 0x98854b: fn_0098854b(c); return true;
    case 0x98856b: fn_0098856b(c); return true;
    case 0x98858b: fn_0098858b(c); return true;
    case 0x9885a8: fn_009885a8(c); return true;
    case 0x9885c8: fn_009885c8(c); return true;
    case 0x9885eb: fn_009885eb(c); return true;
    case 0x988608: fn_00988608(c); return true;
    case 0x988641: fn_00988641(c); return true;
    case 0x988658: fn_00988658(c); return true;
    case 0x988686: fn_00988686(c); return true;
    case 0x98869b: fn_0098869b(c); return true;
    case 0x9886e4: fn_009886e4(c); return true;
    case 0x988703: fn_00988703(c); return true;
    case 0x988726: fn_00988726(c); return true;
    case 0x988772: fn_00988772(c); return true;
    case 0x988790: fn_00988790(c); return true;
    case 0x9887b6: fn_009887b6(c); return true;
    case 0x9887de: fn_009887de(c); return true;
    case 0x988808: fn_00988808(c); return true;
    case 0x98884c: fn_0098884c(c); return true;
    case 0x988891: fn_00988891(c); return true;
    case 0x9888a8: fn_009888a8(c); return true;
    case 0x9888cb: fn_009888cb(c); return true;
    case 0x9888f0: fn_009888f0(c); return true;
    case 0x988913: fn_00988913(c); return true;
    case 0x98895f: fn_0098895f(c); return true;
    case 0x988978: fn_00988978(c); return true;
    case 0x98899b: fn_0098899b(c); return true;
    case 0x9889b8: fn_009889b8(c); return true;
    case 0x9889db: fn_009889db(c); return true;
    case 0x9889f8: fn_009889f8(c); return true;
    case 0x988a60: fn_00988a60(c); return true;
    case 0x988a7e: fn_00988a7e(c); return true;
    case 0x988a9b: fn_00988a9b(c); return true;
    case 0x988b4c: fn_00988b4c(c); return true;
    case 0x988b68: fn_00988b68(c); return true;
    case 0x988b8b: fn_00988b8b(c); return true;
    case 0x988bd7: fn_00988bd7(c); return true;
    case 0x988c03: fn_00988c03(c); return true;
    case 0x988c26: fn_00988c26(c); return true;
    case 0x988c3b: fn_00988c3b(c); return true;
    case 0x988ca5: fn_00988ca5(c); return true;
    case 0x988cbb: fn_00988cbb(c); return true;
    case 0x988ce3: fn_00988ce3(c); return true;
    case 0x988d56: fn_00988d56(c); return true;
    case 0x988d6b: fn_00988d6b(c); return true;
    case 0x988d8b: fn_00988d8b(c); return true;
    case 0x988db3: fn_00988db3(c); return true;
    case 0x988de1: fn_00988de1(c); return true;
    case 0x988df8: fn_00988df8(c); return true;
    case 0x988e23: fn_00988e23(c); return true;
    case 0x988e38: fn_00988e38(c); return true;
    case 0x988e5b: fn_00988e5b(c); return true;
    case 0x988e7b: fn_00988e7b(c); return true;
    case 0x988ea9: fn_00988ea9(c); return true;
    case 0x988ecb: fn_00988ecb(c); return true;
    case 0x988ee8: fn_00988ee8(c); return true;
    case 0x988f0b: fn_00988f0b(c); return true;
    case 0x988f2b: fn_00988f2b(c); return true;
    case 0x988f4b: fn_00988f4b(c); return true;
    case 0x988f68: fn_00988f68(c); return true;
    case 0x988f88: fn_00988f88(c); return true;
    case 0x988fa8: fn_00988fa8(c); return true;
    case 0x988fc8: fn_00988fc8(c); return true;
    case 0x988feb: fn_00988feb(c); return true;
    case 0x98900b: fn_0098900b(c); return true;
    case 0x98902b: fn_0098902b(c); return true;
    case 0x98904b: fn_0098904b(c); return true;
    case 0x98906b: fn_0098906b(c); return true;
    case 0x98908b: fn_0098908b(c); return true;
    case 0x9890ab: fn_009890ab(c); return true;
    case 0x9890c8: fn_009890c8(c); return true;
    case 0x9890f6: fn_009890f6(c); return true;
    case 0x989108: fn_00989108(c); return true;
    case 0x98912b: fn_0098912b(c); return true;
    case 0x98914b: fn_0098914b(c); return true;
    case 0x98917e: fn_0098917e(c); return true;
    case 0x9891b9: fn_009891b9(c); return true;
    case 0x9891db: fn_009891db(c); return true;
    case 0x9891fb: fn_009891fb(c); return true;
    case 0x98921b: fn_0098921b(c); return true;
    case 0x98923b: fn_0098923b(c); return true;
    case 0x989258: fn_00989258(c); return true;
    case 0x989278: fn_00989278(c); return true;
    case 0x989298: fn_00989298(c); return true;
    case 0x9892bb: fn_009892bb(c); return true;
    case 0x9892db: fn_009892db(c); return true;
    case 0x9892f8: fn_009892f8(c); return true;
    case 0x98931b: fn_0098931b(c); return true;
    case 0x989346: fn_00989346(c); return true;
    case 0x989360: fn_00989360(c); return true;
    case 0x989378: fn_00989378(c); return true;
    case 0x98939b: fn_0098939b(c); return true;
    case 0x9893bb: fn_009893bb(c); return true;
    case 0x9893de: fn_009893de(c); return true;
    case 0x9893f8: fn_009893f8(c); return true;
    case 0x989426: fn_00989426(c); return true;
    case 0x98943b: fn_0098943b(c); return true;
    case 0x989463: fn_00989463(c); return true;
    case 0x989478: fn_00989478(c); return true;
    case 0x98949b: fn_0098949b(c); return true;
    case 0x9894bb: fn_009894bb(c); return true;
    case 0x9894d8: fn_009894d8(c); return true;
    case 0x9894f8: fn_009894f8(c); return true;
    case 0x989518: fn_00989518(c); return true;
    case 0x989543: fn_00989543(c); return true;
    case 0x98955b: fn_0098955b(c); return true;
    case 0x98957b: fn_0098957b(c); return true;
    case 0x9895a6: fn_009895a6(c); return true;
    case 0x9895b8: fn_009895b8(c); return true;
    case 0x9895db: fn_009895db(c); return true;
    case 0x9895f8: fn_009895f8(c); return true;
    case 0x98961b: fn_0098961b(c); return true;
    case 0x989646: fn_00989646(c); return true;
    case 0x98965b: fn_0098965b(c); return true;
    case 0x98967b: fn_0098967b(c); return true;
    case 0x9896b1: fn_009896b1(c); return true;
    case 0x9896e3: fn_009896e3(c); return true;
    case 0x989727: fn_00989727(c); return true;
    case 0x989753: fn_00989753(c); return true;
    case 0x989768: fn_00989768(c); return true;
    case 0x9897ac: fn_009897ac(c); return true;
    case 0x98981b: fn_0098981b(c); return true;
    case 0x989838: fn_00989838(c); return true;
    case 0x98985b: fn_0098985b(c); return true;
    case 0x989891: fn_00989891(c); return true;
    case 0x9898ab: fn_009898ab(c); return true;
    case 0x9898c8: fn_009898c8(c); return true;
    case 0x989901: fn_00989901(c); return true;
    case 0x989918: fn_00989918(c); return true;
    case 0x989938: fn_00989938(c); return true;
    case 0x989958: fn_00989958(c); return true;
    case 0x98998e: fn_0098998e(c); return true;
    case 0x9899ab: fn_009899ab(c); return true;
    case 0x9899d3: fn_009899d3(c); return true;
    case 0x9899f6: fn_009899f6(c); return true;
    case 0x989a19: fn_00989a19(c); return true;
    case 0x989a38: fn_00989a38(c); return true;
    case 0x989a5b: fn_00989a5b(c); return true;
    case 0x989a7b: fn_00989a7b(c); return true;
    case 0x989a9b: fn_00989a9b(c); return true;
    case 0x989abb: fn_00989abb(c); return true;
    case 0x989b1e: fn_00989b1e(c); return true;
    case 0x989b56: fn_00989b56(c); return true;
    case 0x989b68: fn_00989b68(c); return true;
    case 0x989b8b: fn_00989b8b(c); return true;
    case 0x989ba8: fn_00989ba8(c); return true;
    case 0x989bcb: fn_00989bcb(c); return true;
    case 0x989beb: fn_00989beb(c); return true;
    case 0x989c08: fn_00989c08(c); return true;
    case 0x989c39: fn_00989c39(c); return true;
    case 0x989c5b: fn_00989c5b(c); return true;
    case 0x989c7b: fn_00989c7b(c); return true;
    case 0x989c9b: fn_00989c9b(c); return true;
    case 0x989cc3: fn_00989cc3(c); return true;
    case 0x989cdb: fn_00989cdb(c); return true;
    case 0x989cfb: fn_00989cfb(c); return true;
    case 0x989d18: fn_00989d18(c); return true;
    case 0x989d3b: fn_00989d3b(c); return true;
    case 0x989d63: fn_00989d63(c); return true;
    case 0x989d7b: fn_00989d7b(c); return true;
    case 0x989d9b: fn_00989d9b(c); return true;
    case 0x989dbb: fn_00989dbb(c); return true;
    case 0x989ddb: fn_00989ddb(c); return true;
    case 0x989e03: fn_00989e03(c); return true;
    case 0x989e3c: fn_00989e3c(c); return true;
    case 0x989e5b: fn_00989e5b(c); return true;
    case 0x989e78: fn_00989e78(c); return true;
    case 0x989ea3: fn_00989ea3(c); return true;
    case 0x989ebb: fn_00989ebb(c); return true;
    case 0x989ed8: fn_00989ed8(c); return true;
    case 0x989efb: fn_00989efb(c); return true;
    case 0x989f18: fn_00989f18(c); return true;
    case 0x989f38: fn_00989f38(c); return true;
    case 0x989f58: fn_00989f58(c); return true;
    case 0x989f78: fn_00989f78(c); return true;
    case 0x989f98: fn_00989f98(c); return true;
    case 0x989fbb: fn_00989fbb(c); return true;
    case 0x989fdb: fn_00989fdb(c); return true;
    case 0x989ff8: fn_00989ff8(c); return true;
    case 0x98a01b: fn_0098a01b(c); return true;
    case 0x98a03b: fn_0098a03b(c); return true;
    case 0x98a077: fn_0098a077(c); return true;
    case 0x98a098: fn_0098a098(c); return true;
    case 0x98a0b8: fn_0098a0b8(c); return true;
    case 0x98a0d8: fn_0098a0d8(c); return true;
    case 0x98a0fb: fn_0098a0fb(c); return true;
    case 0x98a131: fn_0098a131(c); return true;
    case 0x98a14b: fn_0098a14b(c); return true;
    case 0x98a168: fn_0098a168(c); return true;
    case 0x98a18b: fn_0098a18b(c); return true;
    case 0x98a1ab: fn_0098a1ab(c); return true;
    case 0x98a1c8: fn_0098a1c8(c); return true;
    case 0x98a1eb: fn_0098a1eb(c); return true;
    case 0x98a20b: fn_0098a20b(c); return true;
    case 0x98a228: fn_0098a228(c); return true;
    case 0x98a24b: fn_0098a24b(c); return true;
    case 0x98a26b: fn_0098a26b(c); return true;
    case 0x98a288: fn_0098a288(c); return true;
    case 0x98a2ab: fn_0098a2ab(c); return true;
    case 0x98a2c8: fn_0098a2c8(c); return true;
    case 0x98a2eb: fn_0098a2eb(c); return true;
    case 0x98a30b: fn_0098a30b(c); return true;
    case 0x98a328: fn_0098a328(c); return true;
    case 0x98a34b: fn_0098a34b(c); return true;
    case 0x98a36b: fn_0098a36b(c); return true;
    case 0x98a388: fn_0098a388(c); return true;
    case 0x98a3b0: fn_0098a3b0(c); return true;
    case 0x98a3c8: fn_0098a3c8(c); return true;
    case 0x98a3eb: fn_0098a3eb(c); return true;
    case 0x98a40b: fn_0098a40b(c); return true;
    case 0x98a43e: fn_0098a43e(c); return true;
    case 0x98a45b: fn_0098a45b(c); return true;
    case 0x98a478: fn_0098a478(c); return true;
    case 0x98a49b: fn_0098a49b(c); return true;
    case 0x98a4b8: fn_0098a4b8(c); return true;
    case 0x98a4db: fn_0098a4db(c); return true;
    case 0x98a510: fn_0098a510(c); return true;
    case 0x98a52b: fn_0098a52b(c); return true;
    case 0x98a55b: fn_0098a55b(c); return true;
    case 0x98a57b: fn_0098a57b(c); return true;
    case 0x98a598: fn_0098a598(c); return true;
    case 0x98a5b8: fn_0098a5b8(c); return true;
    case 0x98a5e3: fn_0098a5e3(c); return true;
    case 0x98a5fb: fn_0098a5fb(c); return true;
    case 0x98a61b: fn_0098a61b(c); return true;
    case 0x98a668: fn_0098a668(c); return true;
    case 0x98a68b: fn_0098a68b(c); return true;
    case 0x98a6be: fn_0098a6be(c); return true;
    case 0x98a6ec: fn_0098a6ec(c); return true;
    case 0x98a708: fn_0098a708(c); return true;
    case 0x98a72b: fn_0098a72b(c); return true;
    case 0x98a74b: fn_0098a74b(c); return true;
    case 0x98a773: fn_0098a773(c); return true;
    case 0x98a78b: fn_0098a78b(c); return true;
    case 0x98a7a8: fn_0098a7a8(c); return true;
    case 0x98a7cb: fn_0098a7cb(c); return true;
    case 0x98a7eb: fn_0098a7eb(c); return true;
    case 0x98a80b: fn_0098a80b(c); return true;
    case 0x98a828: fn_0098a828(c); return true;
    case 0x98a84b: fn_0098a84b(c); return true;
    case 0x98a86b: fn_0098a86b(c); return true;
    case 0x98a88b: fn_0098a88b(c); return true;
    case 0x98a8a8: fn_0098a8a8(c); return true;
    case 0x98a8cb: fn_0098a8cb(c); return true;
    case 0x98a909: fn_0098a909(c); return true;
    case 0x98a928: fn_0098a928(c); return true;
    case 0x98a94b: fn_0098a94b(c); return true;
    case 0x98a97e: fn_0098a97e(c); return true;
    case 0x98a9a3: fn_0098a9a3(c); return true;
    case 0x98a9bb: fn_0098a9bb(c); return true;
    case 0x98a9db: fn_0098a9db(c); return true;
    case 0x98a9f8: fn_0098a9f8(c); return true;
    case 0x98aa18: fn_0098aa18(c); return true;
    case 0x98aa3b: fn_0098aa3b(c); return true;
    case 0x98aa5b: fn_0098aa5b(c); return true;
    case 0x98aaa4: fn_0098aaa4(c); return true;
    case 0x98aace: fn_0098aace(c); return true;
    case 0x98aaeb: fn_0098aaeb(c); return true;
    case 0x98ab0b: fn_0098ab0b(c); return true;
    case 0x98ab28: fn_0098ab28(c); return true;
    case 0x98ab4b: fn_0098ab4b(c); return true;
    case 0x98ab73: fn_0098ab73(c); return true;
    case 0x98ab8b: fn_0098ab8b(c); return true;
    case 0x98aba8: fn_0098aba8(c); return true;
    case 0x98abcb: fn_0098abcb(c); return true;
    case 0x98abe8: fn_0098abe8(c); return true;
    case 0x98ac0b: fn_0098ac0b(c); return true;
    case 0x98ac2b: fn_0098ac2b(c); return true;
    case 0x98ac48: fn_0098ac48(c); return true;
    case 0x98ac6b: fn_0098ac6b(c); return true;
    case 0x98ac8b: fn_0098ac8b(c); return true;
    case 0x98acab: fn_0098acab(c); return true;
    case 0x98acc8: fn_0098acc8(c); return true;
    case 0x98aceb: fn_0098aceb(c); return true;
    case 0x98ad0b: fn_0098ad0b(c); return true;
    case 0x98ad3b: fn_0098ad3b(c); return true;
    case 0x98ad79: fn_0098ad79(c); return true;
    case 0x98adb9: fn_0098adb9(c); return true;
    case 0x98ae01: fn_0098ae01(c); return true;
    case 0x98ae18: fn_0098ae18(c); return true;
    case 0x98ae3b: fn_0098ae3b(c); return true;
    case 0x98ae58: fn_0098ae58(c); return true;
    case 0x98ae8b: fn_0098ae8b(c); return true;
    case 0x98aec1: fn_0098aec1(c); return true;
    case 0x98aefa: fn_0098aefa(c); return true;
    case 0x98af18: fn_0098af18(c); return true;
    case 0x98af3b: fn_0098af3b(c); return true;
    case 0x98af71: fn_0098af71(c); return true;
    case 0x98af8b: fn_0098af8b(c); return true;
    case 0x98afa8: fn_0098afa8(c); return true;
    case 0x98afcb: fn_0098afcb(c); return true;
    case 0x98afe8: fn_0098afe8(c); return true;
    case 0x98b008: fn_0098b008(c); return true;
    case 0x98b02b: fn_0098b02b(c); return true;
    case 0x98b061: fn_0098b061(c); return true;
    case 0x98b078: fn_0098b078(c); return true;
    case 0x98b09b: fn_0098b09b(c); return true;
    case 0x98b0b8: fn_0098b0b8(c); return true;
    case 0x98b0d8: fn_0098b0d8(c); return true;
    case 0x98b10e: fn_0098b10e(c); return true;
    case 0x98b12b: fn_0098b12b(c); return true;
    case 0x98b15e: fn_0098b15e(c); return true;
    case 0x98b199: fn_0098b199(c); return true;
    case 0x98b1bb: fn_0098b1bb(c); return true;
    case 0x98b1d8: fn_0098b1d8(c); return true;
    case 0x98b20c: fn_0098b20c(c); return true;
    case 0x98b22b: fn_0098b22b(c); return true;
    case 0x98b24b: fn_0098b24b(c); return true;
    case 0x98b27e: fn_0098b27e(c); return true;
    case 0x98b29b: fn_0098b29b(c); return true;
    case 0x98b2bb: fn_0098b2bb(c); return true;
    case 0x98b2db: fn_0098b2db(c); return true;
    case 0x98b303: fn_0098b303(c); return true;
    case 0x98b31b: fn_0098b31b(c); return true;
    case 0x98b34e: fn_0098b34e(c); return true;
    case 0x98b368: fn_0098b368(c); return true;
    case 0x98b388: fn_0098b388(c); return true;
    case 0x98b3a8: fn_0098b3a8(c); return true;
    case 0x98b3cb: fn_0098b3cb(c); return true;
    case 0x98b3e8: fn_0098b3e8(c); return true;
    case 0x98b40b: fn_0098b40b(c); return true;
    case 0x98b428: fn_0098b428(c); return true;
    case 0x98b461: fn_0098b461(c); return true;
    case 0x98b47b: fn_0098b47b(c); return true;
    case 0x98b49b: fn_0098b49b(c); return true;
    case 0x98b4bb: fn_0098b4bb(c); return true;
    case 0x98b4db: fn_0098b4db(c); return true;
    case 0x98b4fb: fn_0098b4fb(c); return true;
    case 0x98b51b: fn_0098b51b(c); return true;
    case 0x98b538: fn_0098b538(c); return true;
    case 0x98b55b: fn_0098b55b(c); return true;
    case 0x98b591: fn_0098b591(c); return true;
    case 0x98b5a8: fn_0098b5a8(c); return true;
    case 0x98b5cb: fn_0098b5cb(c); return true;
    case 0x98b5e8: fn_0098b5e8(c); return true;
    case 0x98b60b: fn_0098b60b(c); return true;
    case 0x98b62b: fn_0098b62b(c); return true;
    case 0x98b648: fn_0098b648(c); return true;
    case 0x98b66b: fn_0098b66b(c); return true;
    case 0x98b6a1: fn_0098b6a1(c); return true;
    case 0x98b6bb: fn_0098b6bb(c); return true;
    case 0x98b6db: fn_0098b6db(c); return true;
    case 0x98b6fb: fn_0098b6fb(c); return true;
    case 0x98b71b: fn_0098b71b(c); return true;
    case 0x98b73b: fn_0098b73b(c); return true;
    case 0x98b75b: fn_0098b75b(c); return true;
    case 0x98b77b: fn_0098b77b(c); return true;
    case 0x98b79b: fn_0098b79b(c); return true;
    case 0x98b7bb: fn_0098b7bb(c); return true;
    case 0x98b7db: fn_0098b7db(c); return true;
    case 0x98b7f8: fn_0098b7f8(c); return true;
    case 0x98b81b: fn_0098b81b(c); return true;
    case 0x98b838: fn_0098b838(c); return true;
    case 0x98b85b: fn_0098b85b(c); return true;
    case 0x98b87b: fn_0098b87b(c); return true;
    case 0x98b898: fn_0098b898(c); return true;
    case 0x98b8d1: fn_0098b8d1(c); return true;
    case 0x98b8fe: fn_0098b8fe(c); return true;
    case 0x98b91b: fn_0098b91b(c); return true;
    case 0x98b946: fn_0098b946(c); return true;
    case 0x98b966: fn_0098b966(c); return true;
    case 0x98b999: fn_0098b999(c); return true;
    case 0x98b9bb: fn_0098b9bb(c); return true;
    case 0x98b9db: fn_0098b9db(c); return true;
    case 0x98b9fb: fn_0098b9fb(c); return true;
    case 0x98ba1b: fn_0098ba1b(c); return true;
    case 0x98ba3b: fn_0098ba3b(c); return true;
    case 0x98ba6b: fn_0098ba6b(c); return true;
    case 0x98ba88: fn_0098ba88(c); return true;
    case 0x98bab3: fn_0098bab3(c); return true;
    case 0x98bad3: fn_0098bad3(c); return true;
    case 0x98bae8: fn_0098bae8(c); return true;
    case 0x98bb0b: fn_0098bb0b(c); return true;
    case 0x98bb28: fn_0098bb28(c); return true;
    case 0x98bb4b: fn_0098bb4b(c); return true;
    case 0x98bb6b: fn_0098bb6b(c); return true;
    case 0x98bb88: fn_0098bb88(c); return true;
    case 0x98bbab: fn_0098bbab(c); return true;
    case 0x98bbcb: fn_0098bbcb(c); return true;
    case 0x98bbe8: fn_0098bbe8(c); return true;
    case 0x98bc0b: fn_0098bc0b(c); return true;
    case 0x98bc2b: fn_0098bc2b(c); return true;
    case 0x98bc48: fn_0098bc48(c); return true;
    case 0x98bc6b: fn_0098bc6b(c); return true;
    case 0x98bc8b: fn_0098bc8b(c); return true;
    case 0x98bca8: fn_0098bca8(c); return true;
    case 0x98bccb: fn_0098bccb(c); return true;
    case 0x98bceb: fn_0098bceb(c); return true;
    case 0x98bd08: fn_0098bd08(c); return true;
    case 0x98bd2b: fn_0098bd2b(c); return true;
    case 0x98bd48: fn_0098bd48(c); return true;
    case 0x98bd68: fn_0098bd68(c); return true;
    case 0x98bd8b: fn_0098bd8b(c); return true;
    case 0x98bda8: fn_0098bda8(c); return true;
    case 0x98bdcb: fn_0098bdcb(c); return true;
    case 0x98bde8: fn_0098bde8(c); return true;
    case 0x98be0b: fn_0098be0b(c); return true;
    case 0x98be2b: fn_0098be2b(c); return true;
    case 0x98be4b: fn_0098be4b(c); return true;
    case 0x98be6b: fn_0098be6b(c); return true;
    case 0x98be88: fn_0098be88(c); return true;
    case 0x98beab: fn_0098beab(c); return true;
    case 0x98becb: fn_0098becb(c); return true;
    case 0x98bee8: fn_0098bee8(c); return true;
    case 0x98bf0b: fn_0098bf0b(c); return true;
    case 0x98bf2b: fn_0098bf2b(c); return true;
    case 0x98bf4b: fn_0098bf4b(c); return true;
    case 0x98bf68: fn_0098bf68(c); return true;
    case 0x98bf8b: fn_0098bf8b(c); return true;
    case 0x98bfab: fn_0098bfab(c); return true;
    case 0x98bfc8: fn_0098bfc8(c); return true;
    case 0x98bfe8: fn_0098bfe8(c); return true;
    case 0x98c00b: fn_0098c00b(c); return true;
    case 0x98c02b: fn_0098c02b(c); return true;
    case 0x98c04b: fn_0098c04b(c); return true;
    case 0x98c086: fn_0098c086(c); return true;
    case 0x98c09b: fn_0098c09b(c); return true;
    case 0x98c0b8: fn_0098c0b8(c); return true;
    case 0x98c0db: fn_0098c0db(c); return true;
    case 0x98c0fb: fn_0098c0fb(c); return true;
    case 0x98c11b: fn_0098c11b(c); return true;
    case 0x98c13b: fn_0098c13b(c); return true;
    case 0x98c158: fn_0098c158(c); return true;
    case 0x98c17b: fn_0098c17b(c); return true;
    case 0x98c198: fn_0098c198(c); return true;
    case 0x98c1bb: fn_0098c1bb(c); return true;
    case 0x98c1db: fn_0098c1db(c); return true;
    case 0x98c203: fn_0098c203(c); return true;
    case 0x98c218: fn_0098c218(c); return true;
    case 0x98c23b: fn_0098c23b(c); return true;
    case 0x98c25b: fn_0098c25b(c); return true;
    case 0x98c27b: fn_0098c27b(c); return true;
    case 0x98c29b: fn_0098c29b(c); return true;
    case 0x98c2c3: fn_0098c2c3(c); return true;
    case 0x98c2d8: fn_0098c2d8(c); return true;
    case 0x98c2fb: fn_0098c2fb(c); return true;
    case 0x98c31b: fn_0098c31b(c); return true;
    case 0x98c33b: fn_0098c33b(c); return true;
    case 0x98c35b: fn_0098c35b(c); return true;
    case 0x98c396: fn_0098c396(c); return true;
    case 0x98c3a8: fn_0098c3a8(c); return true;
    case 0x98c3cb: fn_0098c3cb(c); return true;
    case 0x98c3eb: fn_0098c3eb(c); return true;
    case 0x98c40b: fn_0098c40b(c); return true;
    case 0x98c43b: fn_0098c43b(c); return true;
    case 0x98c458: fn_0098c458(c); return true;
    case 0x98c47b: fn_0098c47b(c); return true;
    case 0x98c512: fn_0098c512(c); return true;
    case 0x98c541: fn_0098c541(c); return true;
    case 0x98c558: fn_0098c558(c); return true;
    case 0x98c578: fn_0098c578(c); return true;
    case 0x98c59b: fn_0098c59b(c); return true;
    case 0x98c5bb: fn_0098c5bb(c); return true;
    case 0x98c5db: fn_0098c5db(c); return true;
    case 0x98c5f8: fn_0098c5f8(c); return true;
    case 0x98c61b: fn_0098c61b(c); return true;
    case 0x98c63b: fn_0098c63b(c); return true;
    case 0x98c65b: fn_0098c65b(c); return true;
    case 0x98c680: fn_0098c680(c); return true;
    case 0x98c6a8: fn_0098c6a8(c); return true;
    case 0x98c6c8: fn_0098c6c8(c); return true;
    case 0x98c6eb: fn_0098c6eb(c); return true;
    case 0x98c70b: fn_0098c70b(c); return true;
    case 0x98c72e: fn_0098c72e(c); return true;
    case 0x98c748: fn_0098c748(c); return true;
    case 0x98c76b: fn_0098c76b(c); return true;
    case 0x98c78b: fn_0098c78b(c); return true;
    case 0x98c7a8: fn_0098c7a8(c); return true;
    case 0x98c7c8: fn_0098c7c8(c); return true;
    case 0x98c7e8: fn_0098c7e8(c); return true;
    case 0x98c80b: fn_0098c80b(c); return true;
    case 0x98c828: fn_0098c828(c); return true;
    case 0x98c84b: fn_0098c84b(c); return true;
    case 0x98c868: fn_0098c868(c); return true;
    case 0x98c88b: fn_0098c88b(c); return true;
    case 0x98c8ab: fn_0098c8ab(c); return true;
    case 0x98c8cb: fn_0098c8cb(c); return true;
    case 0x98c912: fn_0098c912(c); return true;
    case 0x98c928: fn_0098c928(c); return true;
    case 0x98c953: fn_0098c953(c); return true;
    case 0x98c96b: fn_0098c96b(c); return true;
    case 0x98c988: fn_0098c988(c); return true;
    case 0x98c9b3: fn_0098c9b3(c); return true;
    case 0x98c9c8: fn_0098c9c8(c); return true;
    case 0x98c9eb: fn_0098c9eb(c); return true;
    case 0x98ca13: fn_0098ca13(c); return true;
    case 0x98ca28: fn_0098ca28(c); return true;
    case 0x98ca4b: fn_0098ca4b(c); return true;
    case 0x98ca6b: fn_0098ca6b(c); return true;
    case 0x98ca88: fn_0098ca88(c); return true;
    case 0x98cabb: fn_0098cabb(c); return true;
    case 0x98cadb: fn_0098cadb(c); return true;
    case 0x98caf8: fn_0098caf8(c); return true;
    case 0x98cb18: fn_0098cb18(c); return true;
    case 0x98cb3e: fn_0098cb3e(c); return true;
    case 0x98cb58: fn_0098cb58(c); return true;
    case 0x98cb7b: fn_0098cb7b(c); return true;
    case 0x98cba6: fn_0098cba6(c); return true;
    case 0x98cbb8: fn_0098cbb8(c); return true;
    case 0x98cbdb: fn_0098cbdb(c); return true;
    case 0x98cbf8: fn_0098cbf8(c); return true;
    case 0x98cc1b: fn_0098cc1b(c); return true;
    case 0x98cc38: fn_0098cc38(c); return true;
    case 0x98cc6c: fn_0098cc6c(c); return true;
    case 0x98cc8b: fn_0098cc8b(c); return true;
    case 0x98ccab: fn_0098ccab(c); return true;
    case 0x98cccb: fn_0098cccb(c); return true;
    case 0x98cceb: fn_0098cceb(c); return true;
    case 0x98cd0b: fn_0098cd0b(c); return true;
    case 0x98cd33: fn_0098cd33(c); return true;
    case 0x98cd4b: fn_0098cd4b(c); return true;
    case 0x98cd6b: fn_0098cd6b(c); return true;
    case 0x98cd88: fn_0098cd88(c); return true;
    case 0x98cdab: fn_0098cdab(c); return true;
    case 0x98cdcb: fn_0098cdcb(c); return true;
    case 0x98cdf3: fn_0098cdf3(c); return true;
    case 0x98ce0b: fn_0098ce0b(c); return true;
    case 0x98ce2b: fn_0098ce2b(c); return true;
    case 0x98ce48: fn_0098ce48(c); return true;
    case 0x98ce94: fn_0098ce94(c); return true;
    case 0x98cea8: fn_0098cea8(c); return true;
    case 0x98cecb: fn_0098cecb(c); return true;
    case 0x98cefb: fn_0098cefb(c); return true;
    case 0x98cf18: fn_0098cf18(c); return true;
    case 0x98cf38: fn_0098cf38(c); return true;
    case 0x98cf74: fn_0098cf74(c); return true;
    case 0x98cfb4: fn_0098cfb4(c); return true;
    case 0x98cff0: fn_0098cff0(c); return true;
    case 0x98d013: fn_0098d013(c); return true;
    case 0x98d041: fn_0098d041(c); return true;
    case 0x98d05b: fn_0098d05b(c); return true;
    case 0x98d07b: fn_0098d07b(c); return true;
    case 0x98d0a6: fn_0098d0a6(c); return true;
    case 0x98d0bb: fn_0098d0bb(c); return true;
    case 0x98d0db: fn_0098d0db(c); return true;
    case 0x98d0fb: fn_0098d0fb(c); return true;
    case 0x98d11b: fn_0098d11b(c); return true;
    case 0x98d13b: fn_0098d13b(c); return true;
    case 0x98d15b: fn_0098d15b(c); return true;
    case 0x98d17b: fn_0098d17b(c); return true;
    case 0x98d198: fn_0098d198(c); return true;
    case 0x98d1ce: fn_0098d1ce(c); return true;
    case 0x98d1eb: fn_0098d1eb(c); return true;
    case 0x98d21e: fn_0098d21e(c); return true;
    case 0x98d243: fn_0098d243(c); return true;
    case 0x98d258: fn_0098d258(c); return true;
    case 0x98d27b: fn_0098d27b(c); return true;
    case 0x98d29b: fn_0098d29b(c); return true;
    case 0x98d2bb: fn_0098d2bb(c); return true;
    case 0x98d2db: fn_0098d2db(c); return true;
    case 0x98d2fb: fn_0098d2fb(c); return true;
    case 0x98d318: fn_0098d318(c); return true;
    case 0x98d33b: fn_0098d33b(c); return true;
    case 0x98d35b: fn_0098d35b(c); return true;
    case 0x98d37b: fn_0098d37b(c); return true;
    case 0x98d39b: fn_0098d39b(c); return true;
    case 0x98d3bb: fn_0098d3bb(c); return true;
    case 0x98d3d8: fn_0098d3d8(c); return true;
    case 0x98d3fb: fn_0098d3fb(c); return true;
    case 0x98d418: fn_0098d418(c); return true;
    case 0x98d438: fn_0098d438(c); return true;
    case 0x98d463: fn_0098d463(c); return true;
    case 0x98d478: fn_0098d478(c); return true;
    case 0x98d49b: fn_0098d49b(c); return true;
    case 0x98d4bb: fn_0098d4bb(c); return true;
    case 0x98d4db: fn_0098d4db(c); return true;
    case 0x98d4fb: fn_0098d4fb(c); return true;
    case 0x98d523: fn_0098d523(c); return true;
    case 0x98d53b: fn_0098d53b(c); return true;
    case 0x98d5a8: fn_0098d5a8(c); return true;
    case 0x98d5ea: fn_0098d5ea(c); return true;
    case 0x98d6be: fn_0098d6be(c); return true;
    case 0x98d6f1: fn_0098d6f1(c); return true;
    case 0x98d716: fn_0098d716(c); return true;
    case 0x98d733: fn_0098d733(c); return true;
    case 0x98d895: fn_0098d895(c); return true;
    case 0x98d8b6: fn_0098d8b6(c); return true;
    case 0x98d930: fn_0098d930(c); return true;
    case 0x98d964: fn_0098d964(c); return true;
    case 0x98d978: fn_0098d978(c); return true;
    case 0x98d99b: fn_0098d99b(c); return true;
    case 0x98d9b8: fn_0098d9b8(c); return true;
    case 0x98d9d8: fn_0098d9d8(c); return true;
    case 0x98d9f8: fn_0098d9f8(c); return true;
    case 0x98da18: fn_0098da18(c); return true;
    case 0x98da38: fn_0098da38(c); return true;
    case 0x98da58: fn_0098da58(c); return true;
    case 0x98daa1: fn_0098daa1(c); return true;
    case 0x98dac6: fn_0098dac6(c); return true;
    case 0x98dadb: fn_0098dadb(c); return true;
    case 0x98daf8: fn_0098daf8(c); return true;
    case 0x98dbd9: fn_0098dbd9(c); return true;
    case 0x98dc24: fn_0098dc24(c); return true;
    case 0x98dc38: fn_0098dc38(c); return true;
    case 0x98dc5b: fn_0098dc5b(c); return true;
    case 0x98dc7b: fn_0098dc7b(c); return true;
    case 0x98dc98: fn_0098dc98(c); return true;
    case 0x98dcb8: fn_0098dcb8(c); return true;
    case 0x98dcd8: fn_0098dcd8(c); return true;
    case 0x98dcf8: fn_0098dcf8(c); return true;
    case 0x98dd18: fn_0098dd18(c); return true;
    case 0x98dd48: fn_0098dd48(c); return true;
    case 0x98dd73: fn_0098dd73(c); return true;
    case 0x98ddc6: fn_0098ddc6(c); return true;
    case 0x98ddd8: fn_0098ddd8(c); return true;
    case 0x98ddf8: fn_0098ddf8(c); return true;
    case 0x98de30: fn_0098de30(c); return true;
    case 0x98debd: fn_0098debd(c); return true;
    case 0x98dfc4: fn_0098dfc4(c); return true;
    case 0x98e141: fn_0098e141(c); return true;
    case 0x98e17b: fn_0098e17b(c); return true;
    case 0x98e1a6: fn_0098e1a6(c); return true;
    case 0x98e1d8: fn_0098e1d8(c); return true;
    case 0x98e24e: fn_0098e24e(c); return true;
    case 0x98e270: fn_0098e270(c); return true;
    case 0x98e2c6: fn_0098e2c6(c); return true;
    case 0x98e2e6: fn_0098e2e6(c); return true;
    case 0x98e300: fn_0098e300(c); return true;
    case 0x98e318: fn_0098e318(c); return true;
    case 0x98e346: fn_0098e346(c); return true;
    case 0x98e370: fn_0098e370(c); return true;
    case 0x98e388: fn_0098e388(c); return true;
    case 0x98e3fe: fn_0098e3fe(c); return true;
    case 0x98e420: fn_0098e420(c); return true;
    case 0x98e438: fn_0098e438(c); return true;
    case 0x98e458: fn_0098e458(c); return true;
    case 0x98e483: fn_0098e483(c); return true;
    case 0x98e498: fn_0098e498(c); return true;
    case 0x98e4b8: fn_0098e4b8(c); return true;
    case 0x98e4f4: fn_0098e4f4(c); return true;
    case 0x98e508: fn_0098e508(c); return true;
    case 0x98e528: fn_0098e528(c); return true;
    case 0x98e548: fn_0098e548(c); return true;
    case 0x98e591: fn_0098e591(c); return true;
    case 0x98e5d7: fn_0098e5d7(c); return true;
    case 0x98e5fb: fn_0098e5fb(c); return true;
    case 0x98e70b: fn_0098e70b(c); return true;
    case 0x98e754: fn_0098e754(c); return true;
    case 0x98e768: fn_0098e768(c); return true;
    case 0x98e78b: fn_0098e78b(c); return true;
    case 0x98e7b6: fn_0098e7b6(c); return true;
    case 0x98e7cb: fn_0098e7cb(c); return true;
    case 0x98e7f6: fn_0098e7f6(c); return true;
    case 0x98e80b: fn_0098e80b(c); return true;
    case 0x98e828: fn_0098e828(c); return true;
    case 0x98e848: fn_0098e848(c); return true;
    case 0x98e873: fn_0098e873(c); return true;
    case 0x98e8a1: fn_0098e8a1(c); return true;
    case 0x98e8c3: fn_0098e8c3(c); return true;
    case 0x98e8ee: fn_0098e8ee(c); return true;
    case 0x98e921: fn_0098e921(c); return true;
    case 0x98e9b0: fn_0098e9b0(c); return true;
    case 0x98e9c8: fn_0098e9c8(c); return true;
    case 0x98e9f9: fn_0098e9f9(c); return true;
    case 0x98ea18: fn_0098ea18(c); return true;
    case 0x98eaaa: fn_0098eaaa(c); return true;
    case 0x98eadb: fn_0098eadb(c); return true;
    case 0x98eb11: fn_0098eb11(c); return true;
    case 0x98eb28: fn_0098eb28(c); return true;
    case 0x98eb48: fn_0098eb48(c); return true;
    case 0x98eba9: fn_0098eba9(c); return true;
    case 0x98ebcb: fn_0098ebcb(c); return true;
    case 0x98ec0f: fn_0098ec0f(c); return true;
    case 0x98ec41: fn_0098ec41(c); return true;
    case 0x98ece6: fn_0098ece6(c); return true;
    case 0x98ecfb: fn_0098ecfb(c); return true;
    case 0x98ed1b: fn_0098ed1b(c); return true;
    case 0x98ed49: fn_0098ed49(c); return true;
    case 0x98ede6: fn_0098ede6(c); return true;
    case 0x98edf8: fn_0098edf8(c); return true;
    case 0x98ee31: fn_0098ee31(c); return true;
    case 0x98ee4b: fn_0098ee4b(c); return true;
    case 0x98ee81: fn_0098ee81(c); return true;
    case 0x98ee98: fn_0098ee98(c); return true;
    case 0x98eeb8: fn_0098eeb8(c); return true;
    case 0x98eee0: fn_0098eee0(c); return true;
    case 0x98eef8: fn_0098eef8(c); return true;
    case 0x98ef4f: fn_0098ef4f(c); return true;
    case 0x98efbf: fn_0098efbf(c); return true;
    case 0x98efe0: fn_0098efe0(c); return true;
    case 0x98f006: fn_0098f006(c); return true;
    case 0x98f0d0: fn_0098f0d0(c); return true;
    case 0x98f14c: fn_0098f14c(c); return true;
    case 0x98f170: fn_0098f170(c); return true;
    case 0x98f18b: fn_0098f18b(c); return true;
    case 0x98f215: fn_0098f215(c); return true;
    case 0x98f228: fn_0098f228(c); return true;
    case 0x98f256: fn_0098f256(c); return true;
    case 0x98f28c: fn_0098f28c(c); return true;
    case 0x98f2a8: fn_0098f2a8(c); return true;
    case 0x98f2ce: fn_0098f2ce(c); return true;
    case 0x98f2eb: fn_0098f2eb(c); return true;
    case 0x98f329: fn_0098f329(c); return true;
    case 0x98f34b: fn_0098f34b(c); return true;
    case 0x98f384: fn_0098f384(c); return true;
    case 0x98f3a3: fn_0098f3a3(c); return true;
    case 0x98f3d1: fn_0098f3d1(c); return true;
    case 0x98f3eb: fn_0098f3eb(c); return true;
    case 0x98f42c: fn_0098f42c(c); return true;
    case 0x98f480: fn_0098f480(c); return true;
    case 0x98f4d5: fn_0098f4d5(c); return true;
    case 0x98f4ee: fn_0098f4ee(c); return true;
    case 0x98f508: fn_0098f508(c); return true;
    case 0x98f528: fn_0098f528(c); return true;
    case 0x98f54b: fn_0098f54b(c); return true;
    case 0x98f584: fn_0098f584(c); return true;
    case 0x98f5c4: fn_0098f5c4(c); return true;
    case 0x98f5d8: fn_0098f5d8(c); return true;
    case 0x98f603: fn_0098f603(c); return true;
    case 0x98f61b: fn_0098f61b(c); return true;
    case 0x98f643: fn_0098f643(c); return true;
    case 0x98f666: fn_0098f666(c); return true;
    case 0x98f690: fn_0098f690(c); return true;
    case 0x98f74c: fn_0098f74c(c); return true;
    case 0x98f780: fn_0098f780(c); return true;
    case 0x98f7a8: fn_0098f7a8(c); return true;
    case 0x98f858: fn_0098f858(c); return true;
    case 0x98f886: fn_0098f886(c); return true;
    case 0x98f8c0: fn_0098f8c0(c); return true;
    case 0x98f968: fn_0098f968(c); return true;
    case 0x98f988: fn_0098f988(c); return true;
    case 0x98f9ab: fn_0098f9ab(c); return true;
    case 0x98fa4c: fn_0098fa4c(c); return true;
    case 0x98fa76: fn_0098fa76(c); return true;
    case 0x98fa98: fn_0098fa98(c); return true;
    case 0x98fad0: fn_0098fad0(c); return true;
    case 0x98fb18: fn_0098fb18(c); return true;
    case 0x98fb6f: fn_0098fb6f(c); return true;
    case 0x98fbe0: fn_0098fbe0(c); return true;
    case 0x98fbfb: fn_0098fbfb(c); return true;
    case 0x98fc50: fn_0098fc50(c); return true;
    case 0x98fc6b: fn_0098fc6b(c); return true;
    case 0x98fcb2: fn_0098fcb2(c); return true;
    case 0x98fcd6: fn_0098fcd6(c); return true;
    case 0x98fcf8: fn_0098fcf8(c); return true;
    case 0x98fd23: fn_0098fd23(c); return true;
    case 0x98fd62: fn_0098fd62(c); return true;
    case 0x98fd78: fn_0098fd78(c); return true;
    case 0x98fdc7: fn_0098fdc7(c); return true;
    case 0x98fdeb: fn_0098fdeb(c); return true;
    case 0x98fe24: fn_0098fe24(c); return true;
    case 0x98fe54: fn_0098fe54(c); return true;
    case 0x98fe6b: fn_0098fe6b(c); return true;
    case 0x98fe88: fn_0098fe88(c); return true;
    case 0x98feee: fn_0098feee(c); return true;
    case 0x98ff58: fn_0098ff58(c); return true;
    case 0x98ff80: fn_0098ff80(c); return true;
    case 0x98ffa6: fn_0098ffa6(c); return true;
    case 0x98ffb8: fn_0098ffb8(c); return true;
    default: return false;
    }
}
