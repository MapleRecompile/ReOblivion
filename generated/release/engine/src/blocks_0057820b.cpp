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
__attribute__((noinline)) void fn_0097820b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ddd4u;  /* 0097820b MOV EAX,0xa7ddd4 */
    c->eip = 0x978210u; recomp_jump(c, 0x96059du); return;  /* 00978210 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097822b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ddf8u;  /* 0097822b MOV EAX,0xa7ddf8 */
    c->eip = 0x978230u; recomp_jump(c, 0x96059du); return;  /* 00978230 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097824b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7de1cu;  /* 0097824b MOV EAX,0xa7de1c */
    c->eip = 0x978250u; recomp_jump(c, 0x96059du); return;  /* 00978250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097826e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7de40u;  /* 0097826e MOV EAX,0xa7de40 */
    c->eip = 0x978273u; recomp_jump(c, 0x96059du); return;  /* 00978273 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097828b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7de64u;  /* 0097828b MOV EAX,0xa7de64 */
    c->eip = 0x978290u; recomp_jump(c, 0x96059du); return;  /* 00978290 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009782ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7de88u;  /* 009782ae MOV EAX,0xa7de88 */
    c->eip = 0x9782b3u; recomp_jump(c, 0x96059du); return;  /* 009782b3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009782d9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7deb4u;  /* 009782d9 MOV EAX,0xa7deb4 */
    c->eip = 0x9782deu; recomp_jump(c, 0x96059du); return;  /* 009782de JMP 0x96059d */
}
__attribute__((noinline)) void fn_009782fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ded8u;  /* 009782fe MOV EAX,0xa7ded8 */
    c->eip = 0x978303u; recomp_jump(c, 0x96059du); return;  /* 00978303 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097831e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7defcu;  /* 0097831e MOV EAX,0xa7defc */
    c->eip = 0x978323u; recomp_jump(c, 0x96059du); return;  /* 00978323 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7df20u;  /* 00978338 MOV EAX,0xa7df20 */
    c->eip = 0x97833du; recomp_jump(c, 0x96059du); return;  /* 0097833d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978366(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7df4cu;  /* 00978366 MOV EAX,0xa7df4c */
    c->eip = 0x97836bu; recomp_jump(c, 0x96059du); return;  /* 0097836b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978378(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7df70u;  /* 00978378 MOV EAX,0xa7df70 */
    c->eip = 0x97837du; recomp_jump(c, 0x96059du); return;  /* 0097837d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097839b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7df94u;  /* 0097839b MOV EAX,0xa7df94 */
    c->eip = 0x9783a0u; recomp_jump(c, 0x96059du); return;  /* 009783a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009783bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7dfb8u;  /* 009783bb MOV EAX,0xa7dfb8 */
    c->eip = 0x9783c0u; recomp_jump(c, 0x96059du); return;  /* 009783c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009783db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7dfdcu;  /* 009783db MOV EAX,0xa7dfdc */
    c->eip = 0x9783e0u; recomp_jump(c, 0x96059du); return;  /* 009783e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097840c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e008u;  /* 0097840c MOV EAX,0xa7e008 */
    c->eip = 0x978411u; recomp_jump(c, 0x96059du); return;  /* 00978411 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097842b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e02cu;  /* 0097842b MOV EAX,0xa7e02c */
    c->eip = 0x978430u; recomp_jump(c, 0x96059du); return;  /* 00978430 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978456(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e058u;  /* 00978456 MOV EAX,0xa7e058 */
    c->eip = 0x97845bu; recomp_jump(c, 0x96059du); return;  /* 0097845b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978484(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e08cu;  /* 00978484 MOV EAX,0xa7e08c */
    c->eip = 0x978489u; recomp_jump(c, 0x96059du); return;  /* 00978489 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009784ca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e0d0u;  /* 009784ca MOV EAX,0xa7e0d0 */
    c->eip = 0x9784cfu; recomp_jump(c, 0x96059du); return;  /* 009784cf JMP 0x96059d */
}
__attribute__((noinline)) void fn_009784e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e0f4u;  /* 009784e8 MOV EAX,0xa7e0f4 */
    c->eip = 0x9784edu; recomp_jump(c, 0x96059du); return;  /* 009784ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978537(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e138u;  /* 00978537 MOV EAX,0xa7e138 */
    c->eip = 0x97853cu; recomp_jump(c, 0x96059du); return;  /* 0097853c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978587(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e17cu;  /* 00978587 MOV EAX,0xa7e17c */
    c->eip = 0x97858cu; recomp_jump(c, 0x96059du); return;  /* 0097858c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978600(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e1e0u;  /* 00978600 MOV EAX,0xa7e1e0 */
    c->eip = 0x978605u; recomp_jump(c, 0x96059du); return;  /* 00978605 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097866d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e244u;  /* 0097866d MOV EAX,0xa7e244 */
    c->eip = 0x978672u; recomp_jump(c, 0x96059du); return;  /* 00978672 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009786ba(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e288u;  /* 009786ba MOV EAX,0xa7e288 */
    c->eip = 0x9786bfu; recomp_jump(c, 0x96059du); return;  /* 009786bf JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097872c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e2dcu;  /* 0097872c MOV EAX,0xa7e2dc */
    c->eip = 0x978731u; recomp_jump(c, 0x96059du); return;  /* 00978731 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097874b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e300u;  /* 0097874b MOV EAX,0xa7e300 */
    c->eip = 0x978750u; recomp_jump(c, 0x96059du); return;  /* 00978750 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097876b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e324u;  /* 0097876b MOV EAX,0xa7e324 */
    c->eip = 0x978770u; recomp_jump(c, 0x96059du); return;  /* 00978770 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978788(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e348u;  /* 00978788 MOV EAX,0xa7e348 */
    c->eip = 0x97878du; recomp_jump(c, 0x96059du); return;  /* 0097878d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009787bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e37cu;  /* 009787bb MOV EAX,0xa7e37c */
    c->eip = 0x9787c0u; recomp_jump(c, 0x96059du); return;  /* 009787c0 JMP 0x96059d */
}
bool unit_0097820b(X86* c, uint32_t va) {
    switch (va) {
    case 0x97820b: fn_0097820b(c); return true;
    case 0x97822b: fn_0097822b(c); return true;
    case 0x97824b: fn_0097824b(c); return true;
    case 0x97826e: fn_0097826e(c); return true;
    case 0x97828b: fn_0097828b(c); return true;
    case 0x9782ae: fn_009782ae(c); return true;
    case 0x9782d9: fn_009782d9(c); return true;
    case 0x9782fe: fn_009782fe(c); return true;
    case 0x97831e: fn_0097831e(c); return true;
    case 0x978338: fn_00978338(c); return true;
    case 0x978366: fn_00978366(c); return true;
    case 0x978378: fn_00978378(c); return true;
    case 0x97839b: fn_0097839b(c); return true;
    case 0x9783bb: fn_009783bb(c); return true;
    case 0x9783db: fn_009783db(c); return true;
    case 0x97840c: fn_0097840c(c); return true;
    case 0x97842b: fn_0097842b(c); return true;
    case 0x978456: fn_00978456(c); return true;
    case 0x978484: fn_00978484(c); return true;
    case 0x9784ca: fn_009784ca(c); return true;
    case 0x9784e8: fn_009784e8(c); return true;
    case 0x978537: fn_00978537(c); return true;
    case 0x978587: fn_00978587(c); return true;
    case 0x978600: fn_00978600(c); return true;
    case 0x97866d: fn_0097866d(c); return true;
    case 0x9786ba: fn_009786ba(c); return true;
    case 0x97872c: fn_0097872c(c); return true;
    case 0x97874b: fn_0097874b(c); return true;
    case 0x97876b: fn_0097876b(c); return true;
    case 0x978788: fn_00978788(c); return true;
    case 0x9787bb: fn_009787bb(c); return true;
    default: return false;
    }
}
