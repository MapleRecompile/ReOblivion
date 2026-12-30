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
__attribute__((noinline)) void fn_00990008(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95e58u;  /* 00990008 MOV EAX,0xa95e58 */
    c->eip = 0x99000du; recomp_jump(c, 0x96059du); return;  /* 0099000d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990038(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95e8cu;  /* 00990038 MOV EAX,0xa95e8c */
    c->eip = 0x99003du; recomp_jump(c, 0x96059du); return;  /* 0099003d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990058(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95eb0u;  /* 00990058 MOV EAX,0xa95eb0 */
    c->eip = 0x99005du; recomp_jump(c, 0x96059du); return;  /* 0099005d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990086(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95edcu;  /* 00990086 MOV EAX,0xa95edc */
    c->eip = 0x99008bu; recomp_jump(c, 0x96059du); return;  /* 0099008b JMP 0x96059d */
}
__attribute__((noinline)) void fn_009900e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95f20u;  /* 009900e4 MOV EAX,0xa95f20 */
    c->eip = 0x9900e9u; recomp_jump(c, 0x96059du); return;  /* 009900e9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990128(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95f74u;  /* 00990128 MOV EAX,0xa95f74 */
    c->eip = 0x99012du; recomp_jump(c, 0x96059du); return;  /* 0099012d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990160(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95fa0u;  /* 00990160 MOV EAX,0xa95fa0 */
    c->eip = 0x990165u; recomp_jump(c, 0x96059du); return;  /* 00990165 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990178(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95fc4u;  /* 00990178 MOV EAX,0xa95fc4 */
    c->eip = 0x99017du; recomp_jump(c, 0x96059du); return;  /* 0099017d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009901a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa95ff0u;  /* 009901a6 MOV EAX,0xa95ff0 */
    c->eip = 0x9901abu; recomp_jump(c, 0x96059du); return;  /* 009901ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_009901c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9601cu;  /* 009901c6 MOV EAX,0xa9601c */
    c->eip = 0x9901cbu; recomp_jump(c, 0x96059du); return;  /* 009901cb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009901e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96048u;  /* 009901e6 MOV EAX,0xa96048 */
    c->eip = 0x9901ebu; recomp_jump(c, 0x96059du); return;  /* 009901eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990208(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9607cu;  /* 00990208 MOV EAX,0xa9607c */
    c->eip = 0x99020du; recomp_jump(c, 0x96059du); return;  /* 0099020d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990230(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa960a8u;  /* 00990230 MOV EAX,0xa960a8 */
    c->eip = 0x990235u; recomp_jump(c, 0x96059du); return;  /* 00990235 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099024b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa960ccu;  /* 0099024b MOV EAX,0xa960cc */
    c->eip = 0x990250u; recomp_jump(c, 0x96059du); return;  /* 00990250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990276(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa960f8u;  /* 00990276 MOV EAX,0xa960f8 */
    c->eip = 0x99027bu; recomp_jump(c, 0x96059du); return;  /* 0099027b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099028b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9611cu;  /* 0099028b MOV EAX,0xa9611c */
    c->eip = 0x990290u; recomp_jump(c, 0x96059du); return;  /* 00990290 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009902e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96158u;  /* 009902e6 MOV EAX,0xa96158 */
    c->eip = 0x9902ebu; recomp_jump(c, 0x96059du); return;  /* 009902eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009902fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9617cu;  /* 009902fb MOV EAX,0xa9617c */
    c->eip = 0x990300u; recomp_jump(c, 0x96059du); return;  /* 00990300 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990320(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa961a8u;  /* 00990320 MOV EAX,0xa961a8 */
    c->eip = 0x990325u; recomp_jump(c, 0x96059du); return;  /* 00990325 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa961ccu;  /* 00990338 MOV EAX,0xa961cc */
    c->eip = 0x99033du; recomp_jump(c, 0x96059du); return;  /* 0099033d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990370(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa961f8u;  /* 00990370 MOV EAX,0xa961f8 */
    c->eip = 0x990375u; recomp_jump(c, 0x96059du); return;  /* 00990375 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990396(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96224u;  /* 00990396 MOV EAX,0xa96224 */
    c->eip = 0x99039bu; recomp_jump(c, 0x96059du); return;  /* 0099039b JMP 0x96059d */
}
__attribute__((noinline)) void fn_009903a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96248u;  /* 009903a8 MOV EAX,0xa96248 */
    c->eip = 0x9903adu; recomp_jump(c, 0x96059du); return;  /* 009903ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009903d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96274u;  /* 009903d6 MOV EAX,0xa96274 */
    c->eip = 0x9903dbu; recomp_jump(c, 0x96059du); return;  /* 009903db JMP 0x96059d */
}
__attribute__((noinline)) void fn_009903eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96298u;  /* 009903eb MOV EAX,0xa96298 */
    c->eip = 0x9903f0u; recomp_jump(c, 0x96059du); return;  /* 009903f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990416(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa962c4u;  /* 00990416 MOV EAX,0xa962c4 */
    c->eip = 0x99041bu; recomp_jump(c, 0x96059du); return;  /* 0099041b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990436(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa962f0u;  /* 00990436 MOV EAX,0xa962f0 */
    c->eip = 0x99043bu; recomp_jump(c, 0x96059du); return;  /* 0099043b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990464(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96324u;  /* 00990464 MOV EAX,0xa96324 */
    c->eip = 0x990469u; recomp_jump(c, 0x96059du); return;  /* 00990469 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099047b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96348u;  /* 0099047b MOV EAX,0xa96348 */
    c->eip = 0x990480u; recomp_jump(c, 0x96059du); return;  /* 00990480 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099049b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9636cu;  /* 0099049b MOV EAX,0xa9636c */
    c->eip = 0x9904a0u; recomp_jump(c, 0x96059du); return;  /* 009904a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009904e2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa963a8u;  /* 009904e2 MOV EAX,0xa963a8 */
    c->eip = 0x9904e7u; recomp_jump(c, 0x96059du); return;  /* 009904e7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990506(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa963d4u;  /* 00990506 MOV EAX,0xa963d4 */
    c->eip = 0x99050bu; recomp_jump(c, 0x96059du); return;  /* 0099050b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990526(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96400u;  /* 00990526 MOV EAX,0xa96400 */
    c->eip = 0x99052bu; recomp_jump(c, 0x96059du); return;  /* 0099052b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990548(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96434u;  /* 00990548 MOV EAX,0xa96434 */
    c->eip = 0x99054du; recomp_jump(c, 0x96059du); return;  /* 0099054d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990592(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96470u;  /* 00990592 MOV EAX,0xa96470 */
    c->eip = 0x990597u; recomp_jump(c, 0x96059du); return;  /* 00990597 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009905a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96494u;  /* 009905a8 MOV EAX,0xa96494 */
    c->eip = 0x9905adu; recomp_jump(c, 0x96059du); return;  /* 009905ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009905ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa964d0u;  /* 009905ec MOV EAX,0xa964d0 */
    c->eip = 0x9905f1u; recomp_jump(c, 0x96059du); return;  /* 009905f1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099060b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa964f4u;  /* 0099060b MOV EAX,0xa964f4 */
    c->eip = 0x990610u; recomp_jump(c, 0x96059du); return;  /* 00990610 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990628(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96518u;  /* 00990628 MOV EAX,0xa96518 */
    c->eip = 0x99062du; recomp_jump(c, 0x96059du); return;  /* 0099062d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990648(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9653cu;  /* 00990648 MOV EAX,0xa9653c */
    c->eip = 0x99064du; recomp_jump(c, 0x96059du); return;  /* 0099064d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099066b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96560u;  /* 0099066b MOV EAX,0xa96560 */
    c->eip = 0x990670u; recomp_jump(c, 0x96059du); return;  /* 00990670 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990698(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa965d0u;  /* 00990698 MOV EAX,0xa965d0 */
    c->eip = 0x99069du; recomp_jump(c, 0x96059du); return;  /* 0099069d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990700(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9659cu;  /* 00990700 MOV EAX,0xa9659c */
    c->eip = 0x990705u; recomp_jump(c, 0x96059du); return;  /* 00990705 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990720(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa965fcu;  /* 00990720 MOV EAX,0xa965fc */
    c->eip = 0x990725u; recomp_jump(c, 0x96059du); return;  /* 00990725 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990746(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96628u;  /* 00990746 MOV EAX,0xa96628 */
    c->eip = 0x99074bu; recomp_jump(c, 0x96059du); return;  /* 0099074b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990758(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9664cu;  /* 00990758 MOV EAX,0xa9664c */
    c->eip = 0x99075du; recomp_jump(c, 0x96059du); return;  /* 0099075d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990796(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96688u;  /* 00990796 MOV EAX,0xa96688 */
    c->eip = 0x99079bu; recomp_jump(c, 0x96059du); return;  /* 0099079b JMP 0x96059d */
}
__attribute__((noinline)) void fn_009907b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa966b4u;  /* 009907b6 MOV EAX,0xa966b4 */
    c->eip = 0x9907bbu; recomp_jump(c, 0x96059du); return;  /* 009907bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009907d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa966e0u;  /* 009907d0 MOV EAX,0xa966e0 */
    c->eip = 0x9907d5u; recomp_jump(c, 0x96059du); return;  /* 009907d5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009907fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96714u;  /* 009907fe MOV EAX,0xa96714 */
    c->eip = 0x990803u; recomp_jump(c, 0x96059du); return;  /* 00990803 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990885(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96778u;  /* 00990885 MOV EAX,0xa96778 */
    c->eip = 0x99088au; recomp_jump(c, 0x96059du); return;  /* 0099088a JMP 0x96059d */
}
__attribute__((noinline)) void fn_009908a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa967a4u;  /* 009908a6 MOV EAX,0xa967a4 */
    c->eip = 0x9908abu; recomp_jump(c, 0x96059du); return;  /* 009908ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_009908dc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa967e0u;  /* 009908dc MOV EAX,0xa967e0 */
    c->eip = 0x9908e1u; recomp_jump(c, 0x96059du); return;  /* 009908e1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009908f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96804u;  /* 009908f8 MOV EAX,0xa96804 */
    c->eip = 0x9908fdu; recomp_jump(c, 0x96059du); return;  /* 009908fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099091b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96828u;  /* 0099091b MOV EAX,0xa96828 */
    c->eip = 0x990920u; recomp_jump(c, 0x96059du); return;  /* 00990920 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990938(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9684cu;  /* 00990938 MOV EAX,0xa9684c */
    c->eip = 0x99093du; recomp_jump(c, 0x96059du); return;  /* 0099093d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990966(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96904u;  /* 00990966 MOV EAX,0xa96904 */
    c->eip = 0x99096bu; recomp_jump(c, 0x96059du); return;  /* 0099096b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990980(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa968acu;  /* 00990980 MOV EAX,0xa968ac */
    c->eip = 0x990985u; recomp_jump(c, 0x96059du); return;  /* 00990985 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009909c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96880u;  /* 009909c8 MOV EAX,0xa96880 */
    c->eip = 0x9909cdu; recomp_jump(c, 0x96059du); return;  /* 009909cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009909f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa968d8u;  /* 009909f0 MOV EAX,0xa968d8 */
    c->eip = 0x9909f5u; recomp_jump(c, 0x96059du); return;  /* 009909f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990a5e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9697cu;  /* 00990a5e MOV EAX,0xa9697c */
    c->eip = 0x990a63u; recomp_jump(c, 0x96059du); return;  /* 00990a63 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990a86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa969d4u;  /* 00990a86 MOV EAX,0xa969d4 */
    c->eip = 0x990a8bu; recomp_jump(c, 0x96059du); return;  /* 00990a8b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990aa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96938u;  /* 00990aa8 MOV EAX,0xa96938 */
    c->eip = 0x990aadu; recomp_jump(c, 0x96059du); return;  /* 00990aad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990ad0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa969a8u;  /* 00990ad0 MOV EAX,0xa969a8 */
    c->eip = 0x990ad5u; recomp_jump(c, 0x96059du); return;  /* 00990ad5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990af6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96ae8u;  /* 00990af6 MOV EAX,0xa96ae8 */
    c->eip = 0x990afbu; recomp_jump(c, 0x96059du); return;  /* 00990afb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990b08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa969f8u;  /* 00990b08 MOV EAX,0xa969f8 */
    c->eip = 0x990b0du; recomp_jump(c, 0x96059du); return;  /* 00990b0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990b50(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96a44u;  /* 00990b50 MOV EAX,0xa96a44 */
    c->eip = 0x990b55u; recomp_jump(c, 0x96059du); return;  /* 00990b55 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990bd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96a98u;  /* 00990bd8 MOV EAX,0xa96a98 */
    c->eip = 0x990bddu; recomp_jump(c, 0x96059du); return;  /* 00990bdd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990bf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96abcu;  /* 00990bf8 MOV EAX,0xa96abc */
    c->eip = 0x990bfdu; recomp_jump(c, 0x96059du); return;  /* 00990bfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990c1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96b0cu;  /* 00990c1b MOV EAX,0xa96b0c */
    c->eip = 0x990c20u; recomp_jump(c, 0x96059du); return;  /* 00990c20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990c68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96b40u;  /* 00990c68 MOV EAX,0xa96b40 */
    c->eip = 0x990c6du; recomp_jump(c, 0x96059du); return;  /* 00990c6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990c88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96b64u;  /* 00990c88 MOV EAX,0xa96b64 */
    c->eip = 0x990c8du; recomp_jump(c, 0x96059du); return;  /* 00990c8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990cb0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96b90u;  /* 00990cb0 MOV EAX,0xa96b90 */
    c->eip = 0x990cb5u; recomp_jump(c, 0x96059du); return;  /* 00990cb5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990cd6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96bbcu;  /* 00990cd6 MOV EAX,0xa96bbc */
    c->eip = 0x990cdbu; recomp_jump(c, 0x96059du); return;  /* 00990cdb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990ceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96be0u;  /* 00990ceb MOV EAX,0xa96be0 */
    c->eip = 0x990cf0u; recomp_jump(c, 0x96059du); return;  /* 00990cf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990d38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96c14u;  /* 00990d38 MOV EAX,0xa96c14 */
    c->eip = 0x990d3du; recomp_jump(c, 0x96059du); return;  /* 00990d3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990d58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96c38u;  /* 00990d58 MOV EAX,0xa96c38 */
    c->eip = 0x990d5du; recomp_jump(c, 0x96059du); return;  /* 00990d5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990d80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96c64u;  /* 00990d80 MOV EAX,0xa96c64 */
    c->eip = 0x990d85u; recomp_jump(c, 0x96059du); return;  /* 00990d85 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990da6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96c90u;  /* 00990da6 MOV EAX,0xa96c90 */
    c->eip = 0x990dabu; recomp_jump(c, 0x96059du); return;  /* 00990dab JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990dbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96cb4u;  /* 00990dbb MOV EAX,0xa96cb4 */
    c->eip = 0x990dc0u; recomp_jump(c, 0x96059du); return;  /* 00990dc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990e6c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96d90u;  /* 00990e6c MOV EAX,0xa96d90 */
    c->eip = 0x990e71u; recomp_jump(c, 0x96059du); return;  /* 00990e71 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990eb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96d08u;  /* 00990eb8 MOV EAX,0xa96d08 */
    c->eip = 0x990ebdu; recomp_jump(c, 0x96059du); return;  /* 00990ebd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990ee0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96d34u;  /* 00990ee0 MOV EAX,0xa96d34 */
    c->eip = 0x990ee5u; recomp_jump(c, 0x96059du); return;  /* 00990ee5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990f00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96dbcu;  /* 00990f00 MOV EAX,0xa96dbc */
    c->eip = 0x990f05u; recomp_jump(c, 0x96059du); return;  /* 00990f05 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990f26(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96de8u;  /* 00990f26 MOV EAX,0xa96de8 */
    c->eip = 0x990f2bu; recomp_jump(c, 0x96059du); return;  /* 00990f2b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990f3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96e0cu;  /* 00990f3b MOV EAX,0xa96e0c */
    c->eip = 0x990f40u; recomp_jump(c, 0x96059du); return;  /* 00990f40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990f60(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96e7cu;  /* 00990f60 MOV EAX,0xa96e7c */
    c->eip = 0x990f65u; recomp_jump(c, 0x96059du); return;  /* 00990f65 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990f86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96ea8u;  /* 00990f86 MOV EAX,0xa96ea8 */
    c->eip = 0x990f8bu; recomp_jump(c, 0x96059du); return;  /* 00990f8b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00990fd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96e50u;  /* 00990fd8 MOV EAX,0xa96e50 */
    c->eip = 0x990fddu; recomp_jump(c, 0x96059du); return;  /* 00990fdd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991006(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96ed4u;  /* 00991006 MOV EAX,0xa96ed4 */
    c->eip = 0x99100bu; recomp_jump(c, 0x96059du); return;  /* 0099100b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991054(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96f10u;  /* 00991054 MOV EAX,0xa96f10 */
    c->eip = 0x991059u; recomp_jump(c, 0x96059du); return;  /* 00991059 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099106b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96f34u;  /* 0099106b MOV EAX,0xa96f34 */
    c->eip = 0x991070u; recomp_jump(c, 0x96059du); return;  /* 00991070 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991090(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96f60u;  /* 00991090 MOV EAX,0xa96f60 */
    c->eip = 0x991095u; recomp_jump(c, 0x96059du); return;  /* 00991095 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009910be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96f8cu;  /* 009910be MOV EAX,0xa96f8c */
    c->eip = 0x9910c3u; recomp_jump(c, 0x96059du); return;  /* 009910c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009910d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96fb0u;  /* 009910d8 MOV EAX,0xa96fb0 */
    c->eip = 0x9910ddu; recomp_jump(c, 0x96059du); return;  /* 009910dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991106(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa96fdcu;  /* 00991106 MOV EAX,0xa96fdc */
    c->eip = 0x99110bu; recomp_jump(c, 0x96059du); return;  /* 0099110b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991148(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97010u;  /* 00991148 MOV EAX,0xa97010 */
    c->eip = 0x99114du; recomp_jump(c, 0x96059du); return;  /* 0099114d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991168(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97034u;  /* 00991168 MOV EAX,0xa97034 */
    c->eip = 0x99116du; recomp_jump(c, 0x96059du); return;  /* 0099116d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991196(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9708cu;  /* 00991196 MOV EAX,0xa9708c */
    c->eip = 0x99119bu; recomp_jump(c, 0x96059du); return;  /* 0099119b JMP 0x96059d */
}
__attribute__((noinline)) void fn_009911c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97060u;  /* 009911c0 MOV EAX,0xa97060 */
    c->eip = 0x9911c5u; recomp_jump(c, 0x96059du); return;  /* 009911c5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009911d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa970ecu;  /* 009911d8 MOV EAX,0xa970ec */
    c->eip = 0x9911ddu; recomp_jump(c, 0x96059du); return;  /* 009911dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099123e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa970c8u;  /* 0099123e MOV EAX,0xa970c8 */
    c->eip = 0x991243u; recomp_jump(c, 0x96059du); return;  /* 00991243 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991258(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97110u;  /* 00991258 MOV EAX,0xa97110 */
    c->eip = 0x99125du; recomp_jump(c, 0x96059du); return;  /* 0099125d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991286(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9713cu;  /* 00991286 MOV EAX,0xa9713c */
    c->eip = 0x99128bu; recomp_jump(c, 0x96059du); return;  /* 0099128b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991298(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97160u;  /* 00991298 MOV EAX,0xa97160 */
    c->eip = 0x99129du; recomp_jump(c, 0x96059du); return;  /* 0099129d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009912b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa971c0u;  /* 009912b8 MOV EAX,0xa971c0 */
    c->eip = 0x9912bdu; recomp_jump(c, 0x96059du); return;  /* 009912bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009912de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa971e4u;  /* 009912de MOV EAX,0xa971e4 */
    c->eip = 0x9912e3u; recomp_jump(c, 0x96059du); return;  /* 009912e3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099130e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97210u;  /* 0099130e MOV EAX,0xa97210 */
    c->eip = 0x991313u; recomp_jump(c, 0x96059du); return;  /* 00991313 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099132b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97234u;  /* 0099132b MOV EAX,0xa97234 */
    c->eip = 0x991330u; recomp_jump(c, 0x96059du); return;  /* 00991330 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099138a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97288u;  /* 0099138a MOV EAX,0xa97288 */
    c->eip = 0x99138fu; recomp_jump(c, 0x96059du); return;  /* 0099138f JMP 0x96059d */
}
__attribute__((noinline)) void fn_009913be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa972bcu;  /* 009913be MOV EAX,0xa972bc */
    c->eip = 0x9913c3u; recomp_jump(c, 0x96059du); return;  /* 009913c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009913f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97300u;  /* 009913f8 MOV EAX,0xa97300 */
    c->eip = 0x9913fdu; recomp_jump(c, 0x96059du); return;  /* 009913fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991452(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9734cu;  /* 00991452 MOV EAX,0xa9734c */
    c->eip = 0x991457u; recomp_jump(c, 0x96059du); return;  /* 00991457 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009914ad(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa973a0u;  /* 009914ad MOV EAX,0xa973a0 */
    c->eip = 0x9914b2u; recomp_jump(c, 0x96059du); return;  /* 009914b2 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991518(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa973fcu;  /* 00991518 MOV EAX,0xa973fc */
    c->eip = 0x99151du; recomp_jump(c, 0x96059du); return;  /* 0099151d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099157d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97450u;  /* 0099157d MOV EAX,0xa97450 */
    c->eip = 0x991582u; recomp_jump(c, 0x96059du); return;  /* 00991582 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009915c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9749cu;  /* 009915c0 MOV EAX,0xa9749c */
    c->eip = 0x9915c5u; recomp_jump(c, 0x96059du); return;  /* 009915c5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991608(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa974f0u;  /* 00991608 MOV EAX,0xa974f0 */
    c->eip = 0x99160du; recomp_jump(c, 0x96059du); return;  /* 0099160d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991633(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9751cu;  /* 00991633 MOV EAX,0xa9751c */
    c->eip = 0x991638u; recomp_jump(c, 0x96059du); return;  /* 00991638 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099168a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97570u;  /* 0099168a MOV EAX,0xa97570 */
    c->eip = 0x99168fu; recomp_jump(c, 0x96059du); return;  /* 0099168f JMP 0x96059d */
}
__attribute__((noinline)) void fn_009916be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa975a4u;  /* 009916be MOV EAX,0xa975a4 */
    c->eip = 0x9916c3u; recomp_jump(c, 0x96059du); return;  /* 009916c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099170c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa975e0u;  /* 0099170c MOV EAX,0xa975e0 */
    c->eip = 0x991711u; recomp_jump(c, 0x96059du); return;  /* 00991711 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991741(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97614u;  /* 00991741 MOV EAX,0xa97614 */
    c->eip = 0x991746u; recomp_jump(c, 0x96059du); return;  /* 00991746 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991771(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97648u;  /* 00991771 MOV EAX,0xa97648 */
    c->eip = 0x991776u; recomp_jump(c, 0x96059du); return;  /* 00991776 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009917c7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9768cu;  /* 009917c7 MOV EAX,0xa9768c */
    c->eip = 0x9917ccu; recomp_jump(c, 0x96059du); return;  /* 009917cc JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991868(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97730u;  /* 00991868 MOV EAX,0xa97730 */
    c->eip = 0x99186du; recomp_jump(c, 0x96059du); return;  /* 0099186d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991b88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97a54u;  /* 00991b88 MOV EAX,0xa97a54 */
    c->eip = 0x991b8du; recomp_jump(c, 0x96059du); return;  /* 00991b8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991bf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97ac0u;  /* 00991bf0 MOV EAX,0xa97ac0 */
    c->eip = 0x991bf5u; recomp_jump(c, 0x96059du); return;  /* 00991bf5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991c58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97b34u;  /* 00991c58 MOV EAX,0xa97b34 */
    c->eip = 0x991c5du; recomp_jump(c, 0x96059du); return;  /* 00991c5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991cf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97bd0u;  /* 00991cf0 MOV EAX,0xa97bd0 */
    c->eip = 0x991cf5u; recomp_jump(c, 0x96059du); return;  /* 00991cf5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991d60(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97c4cu;  /* 00991d60 MOV EAX,0xa97c4c */
    c->eip = 0x991d65u; recomp_jump(c, 0x96059du); return;  /* 00991d65 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991e00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97cf8u;  /* 00991e00 MOV EAX,0xa97cf8 */
    c->eip = 0x991e05u; recomp_jump(c, 0x96059du); return;  /* 00991e05 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991e80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97dd0u;  /* 00991e80 MOV EAX,0xa97dd0 */
    c->eip = 0x991e85u; recomp_jump(c, 0x96059du); return;  /* 00991e85 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991ec0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97d44u;  /* 00991ec0 MOV EAX,0xa97d44 */
    c->eip = 0x991ec5u; recomp_jump(c, 0x96059du); return;  /* 00991ec5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00991ee0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa97dfcu;  /* 00991ee0 MOV EAX,0xa97dfc */
    c->eip = 0x991ee5u; recomp_jump(c, 0x96059du); return;  /* 00991ee5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00992823(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa98508u;  /* 00992823 MOV EAX,0xa98508 */
    c->eip = 0x992828u; recomp_jump(c, 0x96059du); return;  /* 00992828 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00992d80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa98a74u;  /* 00992d80 MOV EAX,0xa98a74 */
    c->eip = 0x992d85u; recomp_jump(c, 0x96059du); return;  /* 00992d85 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993120(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa98e20u;  /* 00993120 MOV EAX,0xa98e20 */
    c->eip = 0x993125u; recomp_jump(c, 0x96059du); return;  /* 00993125 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009931c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa98eccu;  /* 009931c0 MOV EAX,0xa98ecc */
    c->eip = 0x9931c5u; recomp_jump(c, 0x96059du); return;  /* 009931c5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993420(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99138u;  /* 00993420 MOV EAX,0xa99138 */
    c->eip = 0x993425u; recomp_jump(c, 0x96059du); return;  /* 00993425 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993480(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa991a4u;  /* 00993480 MOV EAX,0xa991a4 */
    c->eip = 0x993485u; recomp_jump(c, 0x96059du); return;  /* 00993485 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993630(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99360u;  /* 00993630 MOV EAX,0xa99360 */
    c->eip = 0x993635u; recomp_jump(c, 0x96059du); return;  /* 00993635 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993670(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa993acu;  /* 00993670 MOV EAX,0xa993ac */
    c->eip = 0x993675u; recomp_jump(c, 0x96059du); return;  /* 00993675 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009936a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa993f0u;  /* 009936a8 MOV EAX,0xa993f0 */
    c->eip = 0x9936adu; recomp_jump(c, 0x96059du); return;  /* 009936ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009936d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9941cu;  /* 009936d0 MOV EAX,0xa9941c */
    c->eip = 0x9936d5u; recomp_jump(c, 0x96059du); return;  /* 009936d5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009936e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99464u;  /* 009936e8 MOV EAX,0xa99464 */
    c->eip = 0x9936edu; recomp_jump(c, 0x96059du); return;  /* 009936ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993708(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99440u;  /* 00993708 MOV EAX,0xa99440 */
    c->eip = 0x99370du; recomp_jump(c, 0x96059du); return;  /* 0099370d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993728(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa994f4u;  /* 00993728 MOV EAX,0xa994f4 */
    c->eip = 0x99372du; recomp_jump(c, 0x96059du); return;  /* 0099372d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099374b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99488u;  /* 0099374b MOV EAX,0xa99488 */
    c->eip = 0x993750u; recomp_jump(c, 0x96059du); return;  /* 00993750 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993768(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa994acu;  /* 00993768 MOV EAX,0xa994ac */
    c->eip = 0x99376du; recomp_jump(c, 0x96059du); return;  /* 0099376d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993788(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa994d0u;  /* 00993788 MOV EAX,0xa994d0 */
    c->eip = 0x99378du; recomp_jump(c, 0x96059du); return;  /* 0099378d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009937a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99518u;  /* 009937a8 MOV EAX,0xa99518 */
    c->eip = 0x9937adu; recomp_jump(c, 0x96059du); return;  /* 009937ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009937c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99560u;  /* 009937c8 MOV EAX,0xa99560 */
    c->eip = 0x9937cdu; recomp_jump(c, 0x96059du); return;  /* 009937cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009937e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99584u;  /* 009937e8 MOV EAX,0xa99584 */
    c->eip = 0x9937edu; recomp_jump(c, 0x96059du); return;  /* 009937ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993808(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9953cu;  /* 00993808 MOV EAX,0xa9953c */
    c->eip = 0x99380du; recomp_jump(c, 0x96059du); return;  /* 0099380d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009938e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99630u;  /* 009938e6 MOV EAX,0xa99630 */
    c->eip = 0x9938ebu; recomp_jump(c, 0x96059du); return;  /* 009938eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009939e2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa996fcu;  /* 009939e2 MOV EAX,0xa996fc */
    c->eip = 0x9939e7u; recomp_jump(c, 0x96059du); return;  /* 009939e7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993b2f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99800u;  /* 00993b2f MOV EAX,0xa99800 */
    c->eip = 0x993b34u; recomp_jump(c, 0x96059du); return;  /* 00993b34 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993c5e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa998ecu;  /* 00993c5e MOV EAX,0xa998ec */
    c->eip = 0x993c63u; recomp_jump(c, 0x96059du); return;  /* 00993c63 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993d62(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa999b8u;  /* 00993d62 MOV EAX,0xa999b8 */
    c->eip = 0x993d67u; recomp_jump(c, 0x96059du); return;  /* 00993d67 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993e62(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99a84u;  /* 00993e62 MOV EAX,0xa99a84 */
    c->eip = 0x993e67u; recomp_jump(c, 0x96059du); return;  /* 00993e67 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993ebd(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99ad8u;  /* 00993ebd MOV EAX,0xa99ad8 */
    c->eip = 0x993ec2u; recomp_jump(c, 0x96059du); return;  /* 00993ec2 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993f1d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99b2cu;  /* 00993f1d MOV EAX,0xa99b2c */
    c->eip = 0x993f22u; recomp_jump(c, 0x96059du); return;  /* 00993f22 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00993f46(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99b58u;  /* 00993f46 MOV EAX,0xa99b58 */
    c->eip = 0x993f4bu; recomp_jump(c, 0x96059du); return;  /* 00993f4b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994037(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99c1cu;  /* 00994037 MOV EAX,0xa99c1c */
    c->eip = 0x99403cu; recomp_jump(c, 0x96059du); return;  /* 0099403c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994087(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99c60u;  /* 00994087 MOV EAX,0xa99c60 */
    c->eip = 0x99408cu; recomp_jump(c, 0x96059du); return;  /* 0099408c JMP 0x96059d */
}
__attribute__((noinline)) void fn_009940b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99c8cu;  /* 009940b6 MOV EAX,0xa99c8c */
    c->eip = 0x9940bbu; recomp_jump(c, 0x96059du); return;  /* 009940bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009940d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99cb8u;  /* 009940d6 MOV EAX,0xa99cb8 */
    c->eip = 0x9940dbu; recomp_jump(c, 0x96059du); return;  /* 009940db JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099410c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99cf4u;  /* 0099410c MOV EAX,0xa99cf4 */
    c->eip = 0x994111u; recomp_jump(c, 0x96059du); return;  /* 00994111 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994141(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99d28u;  /* 00994141 MOV EAX,0xa99d28 */
    c->eip = 0x994146u; recomp_jump(c, 0x96059du); return;  /* 00994146 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994166(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99d54u;  /* 00994166 MOV EAX,0xa99d54 */
    c->eip = 0x99416bu; recomp_jump(c, 0x96059du); return;  /* 0099416b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099418e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99d88u;  /* 0099418e MOV EAX,0xa99d88 */
    c->eip = 0x994193u; recomp_jump(c, 0x96059du); return;  /* 00994193 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994203(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99decu;  /* 00994203 MOV EAX,0xa99dec */
    c->eip = 0x994208u; recomp_jump(c, 0x96059du); return;  /* 00994208 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009943f4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99f68u;  /* 009943f4 MOV EAX,0xa99f68 */
    c->eip = 0x9943f9u; recomp_jump(c, 0x96059du); return;  /* 009943f9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994421(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99f9cu;  /* 00994421 MOV EAX,0xa99f9c */
    c->eip = 0x994426u; recomp_jump(c, 0x96059du); return;  /* 00994426 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994472(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa99fe8u;  /* 00994472 MOV EAX,0xa99fe8 */
    c->eip = 0x994477u; recomp_jump(c, 0x96059du); return;  /* 00994477 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009944fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a04cu;  /* 009944fe MOV EAX,0xa9a04c */
    c->eip = 0x994503u; recomp_jump(c, 0x96059du); return;  /* 00994503 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099453c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a088u;  /* 0099453c MOV EAX,0xa9a088 */
    c->eip = 0x994541u; recomp_jump(c, 0x96059du); return;  /* 00994541 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099457c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a0c4u;  /* 0099457c MOV EAX,0xa9a0c4 */
    c->eip = 0x994581u; recomp_jump(c, 0x96059du); return;  /* 00994581 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009945c7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a108u;  /* 009945c7 MOV EAX,0xa9a108 */
    c->eip = 0x9945ccu; recomp_jump(c, 0x96059du); return;  /* 009945cc JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099464e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a174u;  /* 0099464e MOV EAX,0xa9a174 */
    c->eip = 0x994653u; recomp_jump(c, 0x96059du); return;  /* 00994653 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994681(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a1a8u;  /* 00994681 MOV EAX,0xa9a1a8 */
    c->eip = 0x994686u; recomp_jump(c, 0x96059du); return;  /* 00994686 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009946a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a1d4u;  /* 009946a6 MOV EAX,0xa9a1d4 */
    c->eip = 0x9946abu; recomp_jump(c, 0x96059du); return;  /* 009946ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_009946bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a1f8u;  /* 009946bb MOV EAX,0xa9a1f8 */
    c->eip = 0x9946c0u; recomp_jump(c, 0x96059du); return;  /* 009946c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009946e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a224u;  /* 009946e0 MOV EAX,0xa9a224 */
    c->eip = 0x9946e5u; recomp_jump(c, 0x96059du); return;  /* 009946e5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009947b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a308u;  /* 009947b8 MOV EAX,0xa9a308 */
    c->eip = 0x9947bdu; recomp_jump(c, 0x96059du); return;  /* 009947bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009947e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a334u;  /* 009947e6 MOV EAX,0xa9a334 */
    c->eip = 0x9947ebu; recomp_jump(c, 0x96059du); return;  /* 009947eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009947fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a358u;  /* 009947fb MOV EAX,0xa9a358 */
    c->eip = 0x994800u; recomp_jump(c, 0x96059du); return;  /* 00994800 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099481b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a37cu;  /* 0099481b MOV EAX,0xa9a37c */
    c->eip = 0x994820u; recomp_jump(c, 0x96059du); return;  /* 00994820 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009948d5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a410u;  /* 009948d5 MOV EAX,0xa9a410 */
    c->eip = 0x9948dau; recomp_jump(c, 0x96059du); return;  /* 009948da JMP 0x96059d */
}
__attribute__((noinline)) void fn_009948eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a434u;  /* 009948eb MOV EAX,0xa9a434 */
    c->eip = 0x9948f0u; recomp_jump(c, 0x96059du); return;  /* 009948f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099490b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a458u;  /* 0099490b MOV EAX,0xa9a458 */
    c->eip = 0x994910u; recomp_jump(c, 0x96059du); return;  /* 00994910 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994928(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a47cu;  /* 00994928 MOV EAX,0xa9a47c */
    c->eip = 0x99492du; recomp_jump(c, 0x96059du); return;  /* 0099492d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00994cd0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9a828u;  /* 00994cd0 MOV EAX,0xa9a828 */
    c->eip = 0x994cd5u; recomp_jump(c, 0x96059du); return;  /* 00994cd5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009950f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ac54u;  /* 009950f0 MOV EAX,0xa9ac54 */
    c->eip = 0x9950f5u; recomp_jump(c, 0x96059du); return;  /* 009950f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995490(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b000u;  /* 00995490 MOV EAX,0xa9b000 */
    c->eip = 0x995495u; recomp_jump(c, 0x96059du); return;  /* 00995495 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995530(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b0acu;  /* 00995530 MOV EAX,0xa9b0ac */
    c->eip = 0x995535u; recomp_jump(c, 0x96059du); return;  /* 00995535 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995560(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b0e8u;  /* 00995560 MOV EAX,0xa9b0e8 */
    c->eip = 0x995565u; recomp_jump(c, 0x96059du); return;  /* 00995565 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009956a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b234u;  /* 009956a0 MOV EAX,0xa9b234 */
    c->eip = 0x9956a5u; recomp_jump(c, 0x96059du); return;  /* 009956a5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009956b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b2a0u;  /* 009956b8 MOV EAX,0xa9b2a0 */
    c->eip = 0x9956bdu; recomp_jump(c, 0x96059du); return;  /* 009956bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009956d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b258u;  /* 009956d8 MOV EAX,0xa9b258 */
    c->eip = 0x9956ddu; recomp_jump(c, 0x96059du); return;  /* 009956dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009956f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b27cu;  /* 009956f8 MOV EAX,0xa9b27c */
    c->eip = 0x9956fdu; recomp_jump(c, 0x96059du); return;  /* 009956fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995718(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b2c4u;  /* 00995718 MOV EAX,0xa9b2c4 */
    c->eip = 0x99571du; recomp_jump(c, 0x96059du); return;  /* 0099571d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995b80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b730u;  /* 00995b80 MOV EAX,0xa9b730 */
    c->eip = 0x995b85u; recomp_jump(c, 0x96059du); return;  /* 00995b85 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995b98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b754u;  /* 00995b98 MOV EAX,0xa9b754 */
    c->eip = 0x995b9du; recomp_jump(c, 0x96059du); return;  /* 00995b9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995bb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b778u;  /* 00995bb8 MOV EAX,0xa9b778 */
    c->eip = 0x995bbdu; recomp_jump(c, 0x96059du); return;  /* 00995bbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995c10(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b7bcu;  /* 00995c10 MOV EAX,0xa9b7bc */
    c->eip = 0x995c15u; recomp_jump(c, 0x96059du); return;  /* 00995c15 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995c36(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b7e8u;  /* 00995c36 MOV EAX,0xa9b7e8 */
    c->eip = 0x995c3bu; recomp_jump(c, 0x96059du); return;  /* 00995c3b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995c4b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b80cu;  /* 00995c4b MOV EAX,0xa9b80c */
    c->eip = 0x995c50u; recomp_jump(c, 0x96059du); return;  /* 00995c50 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995c76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b838u;  /* 00995c76 MOV EAX,0xa9b838 */
    c->eip = 0x995c7bu; recomp_jump(c, 0x96059du); return;  /* 00995c7b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995c88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b85cu;  /* 00995c88 MOV EAX,0xa9b85c */
    c->eip = 0x995c8du; recomp_jump(c, 0x96059du); return;  /* 00995c8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00995d58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9b930u;  /* 00995d58 MOV EAX,0xa9b930 */
    c->eip = 0x995d5du; recomp_jump(c, 0x96059du); return;  /* 00995d5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996170(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bd4cu;  /* 00996170 MOV EAX,0xa9bd4c */
    c->eip = 0x996175u; recomp_jump(c, 0x96059du); return;  /* 00996175 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996188(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bd70u;  /* 00996188 MOV EAX,0xa9bd70 */
    c->eip = 0x99618du; recomp_jump(c, 0x96059du); return;  /* 0099618d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009961ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bd94u;  /* 009961ae MOV EAX,0xa9bd94 */
    c->eip = 0x9961b3u; recomp_jump(c, 0x96059du); return;  /* 009961b3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009961ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bdb8u;  /* 009961ce MOV EAX,0xa9bdb8 */
    c->eip = 0x9961d3u; recomp_jump(c, 0x96059du); return;  /* 009961d3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996201(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bde4u;  /* 00996201 MOV EAX,0xa9bde4 */
    c->eip = 0x996206u; recomp_jump(c, 0x96059du); return;  /* 00996206 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996218(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9be70u;  /* 00996218 MOV EAX,0xa9be70 */
    c->eip = 0x99621du; recomp_jump(c, 0x96059du); return;  /* 0099621d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996230(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bef4u;  /* 00996230 MOV EAX,0xa9bef4 */
    c->eip = 0x996235u; recomp_jump(c, 0x96059du); return;  /* 00996235 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996251(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bf4cu;  /* 00996251 MOV EAX,0xa9bf4c */
    c->eip = 0x996256u; recomp_jump(c, 0x96059du); return;  /* 00996256 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996268(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bf70u;  /* 00996268 MOV EAX,0xa9bf70 */
    c->eip = 0x99626du; recomp_jump(c, 0x96059du); return;  /* 0099626d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996288(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bf94u;  /* 00996288 MOV EAX,0xa9bf94 */
    c->eip = 0x99628du; recomp_jump(c, 0x96059du); return;  /* 0099628d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009962cc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9bfd0u;  /* 009962cc MOV EAX,0xa9bfd0 */
    c->eip = 0x9962d1u; recomp_jump(c, 0x96059du); return;  /* 009962d1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996317(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c014u;  /* 00996317 MOV EAX,0xa9c014 */
    c->eip = 0x99631cu; recomp_jump(c, 0x96059du); return;  /* 0099631c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c038u;  /* 00996338 MOV EAX,0xa9c038 */
    c->eip = 0x99633du; recomp_jump(c, 0x96059du); return;  /* 0099633d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996380(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c084u;  /* 00996380 MOV EAX,0xa9c084 */
    c->eip = 0x996385u; recomp_jump(c, 0x96059du); return;  /* 00996385 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996398(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c0a8u;  /* 00996398 MOV EAX,0xa9c0a8 */
    c->eip = 0x99639du; recomp_jump(c, 0x96059du); return;  /* 0099639d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009963b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c0ccu;  /* 009963b8 MOV EAX,0xa9c0cc */
    c->eip = 0x9963bdu; recomp_jump(c, 0x96059du); return;  /* 009963bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996412(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c118u;  /* 00996412 MOV EAX,0xa9c118 */
    c->eip = 0x996417u; recomp_jump(c, 0x96059du); return;  /* 00996417 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996428(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c13cu;  /* 00996428 MOV EAX,0xa9c13c */
    c->eip = 0x99642du; recomp_jump(c, 0x96059du); return;  /* 0099642d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099644b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c160u;  /* 0099644b MOV EAX,0xa9c160 */
    c->eip = 0x996450u; recomp_jump(c, 0x96059du); return;  /* 00996450 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996468(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c184u;  /* 00996468 MOV EAX,0xa9c184 */
    c->eip = 0x99646du; recomp_jump(c, 0x96059du); return;  /* 0099646d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996488(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c1a8u;  /* 00996488 MOV EAX,0xa9c1a8 */
    c->eip = 0x99648du; recomp_jump(c, 0x96059du); return;  /* 0099648d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009964f9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c1ecu;  /* 009964f9 MOV EAX,0xa9c1ec */
    c->eip = 0x9964feu; recomp_jump(c, 0x96059du); return;  /* 009964fe JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099651b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c210u;  /* 0099651b MOV EAX,0xa9c210 */
    c->eip = 0x996520u; recomp_jump(c, 0x96059du); return;  /* 00996520 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996543(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c294u;  /* 00996543 MOV EAX,0xa9c294 */
    c->eip = 0x996548u; recomp_jump(c, 0x96059du); return;  /* 00996548 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996558(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c2b8u;  /* 00996558 MOV EAX,0xa9c2b8 */
    c->eip = 0x99655du; recomp_jump(c, 0x96059du); return;  /* 0099655d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996583(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c2e4u;  /* 00996583 MOV EAX,0xa9c2e4 */
    c->eip = 0x996588u; recomp_jump(c, 0x96059du); return;  /* 00996588 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009965b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c320u;  /* 009965b6 MOV EAX,0xa9c320 */
    c->eip = 0x9965bbu; recomp_jump(c, 0x96059du); return;  /* 009965bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009965c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c344u;  /* 009965c8 MOV EAX,0xa9c344 */
    c->eip = 0x9965cdu; recomp_jump(c, 0x96059du); return;  /* 009965cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009965f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c3b4u;  /* 009965f0 MOV EAX,0xa9c3b4 */
    c->eip = 0x9965f5u; recomp_jump(c, 0x96059du); return;  /* 009965f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996610(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c424u;  /* 00996610 MOV EAX,0xa9c424 */
    c->eip = 0x996615u; recomp_jump(c, 0x96059du); return;  /* 00996615 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996630(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c494u;  /* 00996630 MOV EAX,0xa9c494 */
    c->eip = 0x996635u; recomp_jump(c, 0x96059du); return;  /* 00996635 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996669(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c4d0u;  /* 00996669 MOV EAX,0xa9c4d0 */
    c->eip = 0x99666eu; recomp_jump(c, 0x96059du); return;  /* 0099666e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996680(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c554u;  /* 00996680 MOV EAX,0xa9c554 */
    c->eip = 0x996685u; recomp_jump(c, 0x96059du); return;  /* 00996685 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996690(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c5d8u;  /* 00996690 MOV EAX,0xa9c5d8 */
    c->eip = 0x996695u; recomp_jump(c, 0x96059du); return;  /* 00996695 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009966b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c648u;  /* 009966b0 MOV EAX,0xa9c648 */
    c->eip = 0x9966b5u; recomp_jump(c, 0x96059du); return;  /* 009966b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009966d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c6b8u;  /* 009966d0 MOV EAX,0xa9c6b8 */
    c->eip = 0x9966d5u; recomp_jump(c, 0x96059du); return;  /* 009966d5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009966f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c728u;  /* 009966f0 MOV EAX,0xa9c728 */
    c->eip = 0x9966f5u; recomp_jump(c, 0x96059du); return;  /* 009966f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996710(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c798u;  /* 00996710 MOV EAX,0xa9c798 */
    c->eip = 0x996715u; recomp_jump(c, 0x96059du); return;  /* 00996715 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996730(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c808u;  /* 00996730 MOV EAX,0xa9c808 */
    c->eip = 0x996735u; recomp_jump(c, 0x96059du); return;  /* 00996735 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996750(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c878u;  /* 00996750 MOV EAX,0xa9c878 */
    c->eip = 0x996755u; recomp_jump(c, 0x96059du); return;  /* 00996755 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996770(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c8e8u;  /* 00996770 MOV EAX,0xa9c8e8 */
    c->eip = 0x996775u; recomp_jump(c, 0x96059du); return;  /* 00996775 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996790(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c958u;  /* 00996790 MOV EAX,0xa9c958 */
    c->eip = 0x996795u; recomp_jump(c, 0x96059du); return;  /* 00996795 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009967b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9c9c8u;  /* 009967b0 MOV EAX,0xa9c9c8 */
    c->eip = 0x9967b5u; recomp_jump(c, 0x96059du); return;  /* 009967b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009967d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ca38u;  /* 009967d0 MOV EAX,0xa9ca38 */
    c->eip = 0x9967d5u; recomp_jump(c, 0x96059du); return;  /* 009967d5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009967f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9caa8u;  /* 009967f0 MOV EAX,0xa9caa8 */
    c->eip = 0x9967f5u; recomp_jump(c, 0x96059du); return;  /* 009967f5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996810(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cb18u;  /* 00996810 MOV EAX,0xa9cb18 */
    c->eip = 0x996815u; recomp_jump(c, 0x96059du); return;  /* 00996815 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996830(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cb88u;  /* 00996830 MOV EAX,0xa9cb88 */
    c->eip = 0x996835u; recomp_jump(c, 0x96059du); return;  /* 00996835 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996850(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cbf8u;  /* 00996850 MOV EAX,0xa9cbf8 */
    c->eip = 0x996855u; recomp_jump(c, 0x96059du); return;  /* 00996855 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996870(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cc68u;  /* 00996870 MOV EAX,0xa9cc68 */
    c->eip = 0x996875u; recomp_jump(c, 0x96059du); return;  /* 00996875 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996890(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ccd8u;  /* 00996890 MOV EAX,0xa9ccd8 */
    c->eip = 0x996895u; recomp_jump(c, 0x96059du); return;  /* 00996895 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009968b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cd48u;  /* 009968b0 MOV EAX,0xa9cd48 */
    c->eip = 0x9968b5u; recomp_jump(c, 0x96059du); return;  /* 009968b5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009968d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cdb8u;  /* 009968d0 MOV EAX,0xa9cdb8 */
    c->eip = 0x9968d5u; recomp_jump(c, 0x96059du); return;  /* 009968d5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996903(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ce38u;  /* 00996903 MOV EAX,0xa9ce38 */
    c->eip = 0x996908u; recomp_jump(c, 0x96059du); return;  /* 00996908 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996920(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cea8u;  /* 00996920 MOV EAX,0xa9cea8 */
    c->eip = 0x996925u; recomp_jump(c, 0x96059du); return;  /* 00996925 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996940(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cf18u;  /* 00996940 MOV EAX,0xa9cf18 */
    c->eip = 0x996945u; recomp_jump(c, 0x96059du); return;  /* 00996945 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099695b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cf3cu;  /* 0099695b MOV EAX,0xa9cf3c */
    c->eip = 0x996960u; recomp_jump(c, 0x96059du); return;  /* 00996960 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009969e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9cff4u;  /* 009969e3 MOV EAX,0xa9cff4 */
    c->eip = 0x9969e8u; recomp_jump(c, 0x96059du); return;  /* 009969e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996a00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d064u;  /* 00996a00 MOV EAX,0xa9d064 */
    c->eip = 0x996a05u; recomp_jump(c, 0x96059du); return;  /* 00996a05 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996a2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d0dcu;  /* 00996a2b MOV EAX,0xa9d0dc */
    c->eip = 0x996a30u; recomp_jump(c, 0x96059du); return;  /* 00996a30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996a6f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d118u;  /* 00996a6f MOV EAX,0xa9d118 */
    c->eip = 0x996a74u; recomp_jump(c, 0x96059du); return;  /* 00996a74 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996a98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d190u;  /* 00996a98 MOV EAX,0xa9d190 */
    c->eip = 0x996a9du; recomp_jump(c, 0x96059du); return;  /* 00996a9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996ad8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d230u;  /* 00996ad8 MOV EAX,0xa9d230 */
    c->eip = 0x996addu; recomp_jump(c, 0x96059du); return;  /* 00996add JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996af8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d28cu;  /* 00996af8 MOV EAX,0xa9d28c */
    c->eip = 0x996afdu; recomp_jump(c, 0x96059du); return;  /* 00996afd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996b34(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d2c0u;  /* 00996b34 MOV EAX,0xa9d2c0 */
    c->eip = 0x996b39u; recomp_jump(c, 0x96059du); return;  /* 00996b39 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996b48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d2e4u;  /* 00996b48 MOV EAX,0xa9d2e4 */
    c->eip = 0x996b4du; recomp_jump(c, 0x96059du); return;  /* 00996b4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996b76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d310u;  /* 00996b76 MOV EAX,0xa9d310 */
    c->eip = 0x996b7bu; recomp_jump(c, 0x96059du); return;  /* 00996b7b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996b80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d394u;  /* 00996b80 MOV EAX,0xa9d394 */
    c->eip = 0x996b85u; recomp_jump(c, 0x96059du); return;  /* 00996b85 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996b90(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d418u;  /* 00996b90 MOV EAX,0xa9d418 */
    c->eip = 0x996b95u; recomp_jump(c, 0x96059du); return;  /* 00996b95 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996bab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d43cu;  /* 00996bab MOV EAX,0xa9d43c */
    c->eip = 0x996bb0u; recomp_jump(c, 0x96059du); return;  /* 00996bb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996bcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d460u;  /* 00996bcb MOV EAX,0xa9d460 */
    c->eip = 0x996bd0u; recomp_jump(c, 0x96059du); return;  /* 00996bd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996c0a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d494u;  /* 00996c0a MOV EAX,0xa9d494 */
    c->eip = 0x996c0fu; recomp_jump(c, 0x96059du); return;  /* 00996c0f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996c2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d4b8u;  /* 00996c2b MOV EAX,0xa9d4b8 */
    c->eip = 0x996c30u; recomp_jump(c, 0x96059du); return;  /* 00996c30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996c48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d4dcu;  /* 00996c48 MOV EAX,0xa9d4dc */
    c->eip = 0x996c4du; recomp_jump(c, 0x96059du); return;  /* 00996c4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996c68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d500u;  /* 00996c68 MOV EAX,0xa9d500 */
    c->eip = 0x996c6du; recomp_jump(c, 0x96059du); return;  /* 00996c6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996c88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d524u;  /* 00996c88 MOV EAX,0xa9d524 */
    c->eip = 0x996c8du; recomp_jump(c, 0x96059du); return;  /* 00996c8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996ca0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d5a8u;  /* 00996ca0 MOV EAX,0xa9d5a8 */
    c->eip = 0x996ca5u; recomp_jump(c, 0x96059du); return;  /* 00996ca5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996cb0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d62cu;  /* 00996cb0 MOV EAX,0xa9d62c */
    c->eip = 0x996cb5u; recomp_jump(c, 0x96059du); return;  /* 00996cb5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996cc0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d67cu;  /* 00996cc0 MOV EAX,0xa9d67c */
    c->eip = 0x996cc5u; recomp_jump(c, 0x96059du); return;  /* 00996cc5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996cd0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d6ccu;  /* 00996cd0 MOV EAX,0xa9d6cc */
    c->eip = 0x996cd5u; recomp_jump(c, 0x96059du); return;  /* 00996cd5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996ce0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d71cu;  /* 00996ce0 MOV EAX,0xa9d71c */
    c->eip = 0x996ce5u; recomp_jump(c, 0x96059du); return;  /* 00996ce5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996d01(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d774u;  /* 00996d01 MOV EAX,0xa9d774 */
    c->eip = 0x996d06u; recomp_jump(c, 0x96059du); return;  /* 00996d06 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996d21(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d7ccu;  /* 00996d21 MOV EAX,0xa9d7cc */
    c->eip = 0x996d26u; recomp_jump(c, 0x96059du); return;  /* 00996d26 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996d41(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d824u;  /* 00996d41 MOV EAX,0xa9d824 */
    c->eip = 0x996d46u; recomp_jump(c, 0x96059du); return;  /* 00996d46 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996d61(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d87cu;  /* 00996d61 MOV EAX,0xa9d87c */
    c->eip = 0x996d66u; recomp_jump(c, 0x96059du); return;  /* 00996d66 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996e22(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d908u;  /* 00996e22 MOV EAX,0xa9d908 */
    c->eip = 0x996e27u; recomp_jump(c, 0x96059du); return;  /* 00996e27 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996e30(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d958u;  /* 00996e30 MOV EAX,0xa9d958 */
    c->eip = 0x996e35u; recomp_jump(c, 0x96059du); return;  /* 00996e35 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996e40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9d9a8u;  /* 00996e40 MOV EAX,0xa9d9a8 */
    c->eip = 0x996e45u; recomp_jump(c, 0x96059du); return;  /* 00996e45 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996e58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9da34u;  /* 00996e58 MOV EAX,0xa9da34 */
    c->eip = 0x996e5du; recomp_jump(c, 0x96059du); return;  /* 00996e5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996e78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dac0u;  /* 00996e78 MOV EAX,0xa9dac0 */
    c->eip = 0x996e7du; recomp_jump(c, 0x96059du); return;  /* 00996e7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996e98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dae4u;  /* 00996e98 MOV EAX,0xa9dae4 */
    c->eip = 0x996e9du; recomp_jump(c, 0x96059du); return;  /* 00996e9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996eb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9db08u;  /* 00996eb8 MOV EAX,0xa9db08 */
    c->eip = 0x996ebdu; recomp_jump(c, 0x96059du); return;  /* 00996ebd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996ee8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9db3cu;  /* 00996ee8 MOV EAX,0xa9db3c */
    c->eip = 0x996eedu; recomp_jump(c, 0x96059du); return;  /* 00996eed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996f0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9db60u;  /* 00996f0b MOV EAX,0xa9db60 */
    c->eip = 0x996f10u; recomp_jump(c, 0x96059du); return;  /* 00996f10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996f28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9db84u;  /* 00996f28 MOV EAX,0xa9db84 */
    c->eip = 0x996f2du; recomp_jump(c, 0x96059du); return;  /* 00996f2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996fa8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dbf0u;  /* 00996fa8 MOV EAX,0xa9dbf0 */
    c->eip = 0x996fadu; recomp_jump(c, 0x96059du); return;  /* 00996fad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996fc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dc14u;  /* 00996fc8 MOV EAX,0xa9dc14 */
    c->eip = 0x996fcdu; recomp_jump(c, 0x96059du); return;  /* 00996fcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00996fe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dc38u;  /* 00996fe8 MOV EAX,0xa9dc38 */
    c->eip = 0x996fedu; recomp_jump(c, 0x96059du); return;  /* 00996fed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997000(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dc88u;  /* 00997000 MOV EAX,0xa9dc88 */
    c->eip = 0x997005u; recomp_jump(c, 0x96059du); return;  /* 00997005 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997010(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dd0cu;  /* 00997010 MOV EAX,0xa9dd0c */
    c->eip = 0x997015u; recomp_jump(c, 0x96059du); return;  /* 00997015 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997020(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dd90u;  /* 00997020 MOV EAX,0xa9dd90 */
    c->eip = 0x997025u; recomp_jump(c, 0x96059du); return;  /* 00997025 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997030(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dde0u;  /* 00997030 MOV EAX,0xa9dde0 */
    c->eip = 0x997035u; recomp_jump(c, 0x96059du); return;  /* 00997035 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997040(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9de30u;  /* 00997040 MOV EAX,0xa9de30 */
    c->eip = 0x997045u; recomp_jump(c, 0x96059du); return;  /* 00997045 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997050(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9de80u;  /* 00997050 MOV EAX,0xa9de80 */
    c->eip = 0x997055u; recomp_jump(c, 0x96059du); return;  /* 00997055 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997071(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ded8u;  /* 00997071 MOV EAX,0xa9ded8 */
    c->eip = 0x997076u; recomp_jump(c, 0x96059du); return;  /* 00997076 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997091(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9defcu;  /* 00997091 MOV EAX,0xa9defc */
    c->eip = 0x997096u; recomp_jump(c, 0x96059du); return;  /* 00997096 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009970b1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9df54u;  /* 009970b1 MOV EAX,0xa9df54 */
    c->eip = 0x9970b6u; recomp_jump(c, 0x96059du); return;  /* 009970b6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009970c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dfa4u;  /* 009970c0 MOV EAX,0xa9dfa4 */
    c->eip = 0x9970c5u; recomp_jump(c, 0x96059du); return;  /* 009970c5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009970d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dfc8u;  /* 009970d8 MOV EAX,0xa9dfc8 */
    c->eip = 0x9970ddu; recomp_jump(c, 0x96059du); return;  /* 009970dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997111(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9dffcu;  /* 00997111 MOV EAX,0xa9dffc */
    c->eip = 0x997116u; recomp_jump(c, 0x96059du); return;  /* 00997116 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997128(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e088u;  /* 00997128 MOV EAX,0xa9e088 */
    c->eip = 0x99712du; recomp_jump(c, 0x96059du); return;  /* 0099712d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997140(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e0d8u;  /* 00997140 MOV EAX,0xa9e0d8 */
    c->eip = 0x997145u; recomp_jump(c, 0x96059du); return;  /* 00997145 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997158(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e164u;  /* 00997158 MOV EAX,0xa9e164 */
    c->eip = 0x99715du; recomp_jump(c, 0x96059du); return;  /* 0099715d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997170(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e1b4u;  /* 00997170 MOV EAX,0xa9e1b4 */
    c->eip = 0x997175u; recomp_jump(c, 0x96059du); return;  /* 00997175 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009971ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e1f8u;  /* 009971ae MOV EAX,0xa9e1f8 */
    c->eip = 0x9971b3u; recomp_jump(c, 0x96059du); return;  /* 009971b3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009971c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e284u;  /* 009971c8 MOV EAX,0xa9e284 */
    c->eip = 0x9971cdu; recomp_jump(c, 0x96059du); return;  /* 009971cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997211(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e2c8u;  /* 00997211 MOV EAX,0xa9e2c8 */
    c->eip = 0x997216u; recomp_jump(c, 0x96059du); return;  /* 00997216 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997231(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e320u;  /* 00997231 MOV EAX,0xa9e320 */
    c->eip = 0x997236u; recomp_jump(c, 0x96059du); return;  /* 00997236 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997248(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e344u;  /* 00997248 MOV EAX,0xa9e344 */
    c->eip = 0x99724du; recomp_jump(c, 0x96059du); return;  /* 0099724d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997271(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e39cu;  /* 00997271 MOV EAX,0xa9e39c */
    c->eip = 0x997276u; recomp_jump(c, 0x96059du); return;  /* 00997276 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997288(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e428u;  /* 00997288 MOV EAX,0xa9e428 */
    c->eip = 0x99728du; recomp_jump(c, 0x96059du); return;  /* 0099728d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009972e5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e474u;  /* 009972e5 MOV EAX,0xa9e474 */
    c->eip = 0x9972eau; recomp_jump(c, 0x96059du); return;  /* 009972ea JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997311(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e4a8u;  /* 00997311 MOV EAX,0xa9e4a8 */
    c->eip = 0x997316u; recomp_jump(c, 0x96059du); return;  /* 00997316 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e4dcu;  /* 00997338 MOV EAX,0xa9e4dc */
    c->eip = 0x99733du; recomp_jump(c, 0x96059du); return;  /* 0099733d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997373(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e534u;  /* 00997373 MOV EAX,0xa9e534 */
    c->eip = 0x997378u; recomp_jump(c, 0x96059du); return;  /* 00997378 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099739e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e568u;  /* 0099739e MOV EAX,0xa9e568 */
    c->eip = 0x9973a3u; recomp_jump(c, 0x96059du); return;  /* 009973a3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997431(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e5e4u;  /* 00997431 MOV EAX,0xa9e5e4 */
    c->eip = 0x997436u; recomp_jump(c, 0x96059du); return;  /* 00997436 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997448(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e608u;  /* 00997448 MOV EAX,0xa9e608 */
    c->eip = 0x99744du; recomp_jump(c, 0x96059du); return;  /* 0099744d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997460(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e658u;  /* 00997460 MOV EAX,0xa9e658 */
    c->eip = 0x997465u; recomp_jump(c, 0x96059du); return;  /* 00997465 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009974b2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e6a4u;  /* 009974b2 MOV EAX,0xa9e6a4 */
    c->eip = 0x9974b7u; recomp_jump(c, 0x96059du); return;  /* 009974b7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009974f4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e6e8u;  /* 009974f4 MOV EAX,0xa9e6e8 */
    c->eip = 0x9974f9u; recomp_jump(c, 0x96059du); return;  /* 009974f9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997510(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e714u;  /* 00997510 MOV EAX,0xa9e714 */
    c->eip = 0x997515u; recomp_jump(c, 0x96059du); return;  /* 00997515 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997531(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e76cu;  /* 00997531 MOV EAX,0xa9e76c */
    c->eip = 0x997536u; recomp_jump(c, 0x96059du); return;  /* 00997536 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997558(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e7a0u;  /* 00997558 MOV EAX,0xa9e7a0 */
    c->eip = 0x99755du; recomp_jump(c, 0x96059du); return;  /* 0099755d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997578(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e7c4u;  /* 00997578 MOV EAX,0xa9e7c4 */
    c->eip = 0x99757du; recomp_jump(c, 0x96059du); return;  /* 0099757d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009975b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e800u;  /* 009975b3 MOV EAX,0xa9e800 */
    c->eip = 0x9975b8u; recomp_jump(c, 0x96059du); return;  /* 009975b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009975d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e82cu;  /* 009975d6 MOV EAX,0xa9e82c */
    c->eip = 0x9975dbu; recomp_jump(c, 0x96059du); return;  /* 009975db JMP 0x96059d */
}
__attribute__((noinline)) void fn_009975fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e860u;  /* 009975fb MOV EAX,0xa9e860 */
    c->eip = 0x997600u; recomp_jump(c, 0x96059du); return;  /* 00997600 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997641(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e8a4u;  /* 00997641 MOV EAX,0xa9e8a4 */
    c->eip = 0x997646u; recomp_jump(c, 0x96059du); return;  /* 00997646 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997676(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e8e0u;  /* 00997676 MOV EAX,0xa9e8e0 */
    c->eip = 0x99767bu; recomp_jump(c, 0x96059du); return;  /* 0099767b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997688(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e904u;  /* 00997688 MOV EAX,0xa9e904 */
    c->eip = 0x99768du; recomp_jump(c, 0x96059du); return;  /* 0099768d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009976b1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e95cu;  /* 009976b1 MOV EAX,0xa9e95c */
    c->eip = 0x9976b6u; recomp_jump(c, 0x96059du); return;  /* 009976b6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009976c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9e9e8u;  /* 009976c8 MOV EAX,0xa9e9e8 */
    c->eip = 0x9976cdu; recomp_jump(c, 0x96059du); return;  /* 009976cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009976e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ea0cu;  /* 009976e8 MOV EAX,0xa9ea0c */
    c->eip = 0x9976edu; recomp_jump(c, 0x96059du); return;  /* 009976ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997734(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ea50u;  /* 00997734 MOV EAX,0xa9ea50 */
    c->eip = 0x997739u; recomp_jump(c, 0x96059du); return;  /* 00997739 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997748(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ea74u;  /* 00997748 MOV EAX,0xa9ea74 */
    c->eip = 0x99774du; recomp_jump(c, 0x96059du); return;  /* 0099774d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997781(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eaa0u;  /* 00997781 MOV EAX,0xa9eaa0 */
    c->eip = 0x997786u; recomp_jump(c, 0x96059du); return;  /* 00997786 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997798(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eae0u;  /* 00997798 MOV EAX,0xa9eae0 */
    c->eip = 0x99779du; recomp_jump(c, 0x96059du); return;  /* 0099779d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009977cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eb14u;  /* 009977cb MOV EAX,0xa9eb14 */
    c->eip = 0x9977d0u; recomp_jump(c, 0x96059du); return;  /* 009977d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009977e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eb38u;  /* 009977e8 MOV EAX,0xa9eb38 */
    c->eip = 0x9977edu; recomp_jump(c, 0x96059du); return;  /* 009977ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997842(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eb84u;  /* 00997842 MOV EAX,0xa9eb84 */
    c->eip = 0x997847u; recomp_jump(c, 0x96059du); return;  /* 00997847 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997871(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ebb8u;  /* 00997871 MOV EAX,0xa9ebb8 */
    c->eip = 0x997876u; recomp_jump(c, 0x96059du); return;  /* 00997876 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099788b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ebdcu;  /* 0099788b MOV EAX,0xa9ebdc */
    c->eip = 0x997890u; recomp_jump(c, 0x96059du); return;  /* 00997890 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009978b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ec08u;  /* 009978b3 MOV EAX,0xa9ec08 */
    c->eip = 0x9978b8u; recomp_jump(c, 0x96059du); return;  /* 009978b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009978c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ec2cu;  /* 009978c8 MOV EAX,0xa9ec2c */
    c->eip = 0x9978cdu; recomp_jump(c, 0x96059du); return;  /* 009978cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009978e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ec50u;  /* 009978e8 MOV EAX,0xa9ec50 */
    c->eip = 0x9978edu; recomp_jump(c, 0x96059du); return;  /* 009978ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997900(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ecd4u;  /* 00997900 MOV EAX,0xa9ecd4 */
    c->eip = 0x997905u; recomp_jump(c, 0x96059du); return;  /* 00997905 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997926(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ed00u;  /* 00997926 MOV EAX,0xa9ed00 */
    c->eip = 0x99792bu; recomp_jump(c, 0x96059du); return;  /* 0099792b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997948(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ed34u;  /* 00997948 MOV EAX,0xa9ed34 */
    c->eip = 0x99794du; recomp_jump(c, 0x96059du); return;  /* 0099794d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997978(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ed68u;  /* 00997978 MOV EAX,0xa9ed68 */
    c->eip = 0x99797du; recomp_jump(c, 0x96059du); return;  /* 0099797d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009979a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ed94u;  /* 009979a6 MOV EAX,0xa9ed94 */
    c->eip = 0x9979abu; recomp_jump(c, 0x96059du); return;  /* 009979ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_009979b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9edb8u;  /* 009979b8 MOV EAX,0xa9edb8 */
    c->eip = 0x9979bdu; recomp_jump(c, 0x96059du); return;  /* 009979bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009979d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eddcu;  /* 009979d8 MOV EAX,0xa9eddc */
    c->eip = 0x9979ddu; recomp_jump(c, 0x96059du); return;  /* 009979dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009979f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ee00u;  /* 009979f8 MOV EAX,0xa9ee00 */
    c->eip = 0x9979fdu; recomp_jump(c, 0x96059du); return;  /* 009979fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997a20(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ee2cu;  /* 00997a20 MOV EAX,0xa9ee2c */
    c->eip = 0x997a25u; recomp_jump(c, 0x96059du); return;  /* 00997a25 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997a49(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ee8cu;  /* 00997a49 MOV EAX,0xa9ee8c */
    c->eip = 0x997a4eu; recomp_jump(c, 0x96059du); return;  /* 00997a4e JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997a8e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9eed0u;  /* 00997a8e MOV EAX,0xa9eed0 */
    c->eip = 0x997a93u; recomp_jump(c, 0x96059du); return;  /* 00997a93 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997ab9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ef30u;  /* 00997ab9 MOV EAX,0xa9ef30 */
    c->eip = 0x997abeu; recomp_jump(c, 0x96059du); return;  /* 00997abe JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997ad8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9efbcu;  /* 00997ad8 MOV EAX,0xa9efbc */
    c->eip = 0x997addu; recomp_jump(c, 0x96059du); return;  /* 00997add JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997af8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9efe0u;  /* 00997af8 MOV EAX,0xa9efe0 */
    c->eip = 0x997afdu; recomp_jump(c, 0x96059du); return;  /* 00997afd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997b10(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f064u;  /* 00997b10 MOV EAX,0xa9f064 */
    c->eip = 0x997b15u; recomp_jump(c, 0x96059du); return;  /* 00997b15 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997b31(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f0bcu;  /* 00997b31 MOV EAX,0xa9f0bc */
    c->eip = 0x997b36u; recomp_jump(c, 0x96059du); return;  /* 00997b36 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997b48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f148u;  /* 00997b48 MOV EAX,0xa9f148 */
    c->eip = 0x997b4du; recomp_jump(c, 0x96059du); return;  /* 00997b4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997b68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f16cu;  /* 00997b68 MOV EAX,0xa9f16c */
    c->eip = 0x997b6du; recomp_jump(c, 0x96059du); return;  /* 00997b6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997bac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f1a8u;  /* 00997bac MOV EAX,0xa9f1a8 */
    c->eip = 0x997bb1u; recomp_jump(c, 0x96059du); return;  /* 00997bb1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997bc0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f22cu;  /* 00997bc0 MOV EAX,0xa9f22c */
    c->eip = 0x997bc5u; recomp_jump(c, 0x96059du); return;  /* 00997bc5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997bd0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f27cu;  /* 00997bd0 MOV EAX,0xa9f27c */
    c->eip = 0x997bd5u; recomp_jump(c, 0x96059du); return;  /* 00997bd5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997be8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f308u;  /* 00997be8 MOV EAX,0xa9f308 */
    c->eip = 0x997bedu; recomp_jump(c, 0x96059du); return;  /* 00997bed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997c08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f32cu;  /* 00997c08 MOV EAX,0xa9f32c */
    c->eip = 0x997c0du; recomp_jump(c, 0x96059du); return;  /* 00997c0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997c48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f370u;  /* 00997c48 MOV EAX,0xa9f370 */
    c->eip = 0x997c4du; recomp_jump(c, 0x96059du); return;  /* 00997c4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997c68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f394u;  /* 00997c68 MOV EAX,0xa9f394 */
    c->eip = 0x997c6du; recomp_jump(c, 0x96059du); return;  /* 00997c6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997c91(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f3ecu;  /* 00997c91 MOV EAX,0xa9f3ec */
    c->eip = 0x997c96u; recomp_jump(c, 0x96059du); return;  /* 00997c96 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997cb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f444u;  /* 00997cb1 MOV EAX,0xa9f444 */
    c->eip = 0x997cb6u; recomp_jump(c, 0x96059du); return;  /* 00997cb6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997cc0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f4c8u;  /* 00997cc0 MOV EAX,0xa9f4c8 */
    c->eip = 0x997cc5u; recomp_jump(c, 0x96059du); return;  /* 00997cc5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997cd0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f54cu;  /* 00997cd0 MOV EAX,0xa9f54c */
    c->eip = 0x997cd5u; recomp_jump(c, 0x96059du); return;  /* 00997cd5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997ce0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f5d0u;  /* 00997ce0 MOV EAX,0xa9f5d0 */
    c->eip = 0x997ce5u; recomp_jump(c, 0x96059du); return;  /* 00997ce5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997cf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f620u;  /* 00997cf0 MOV EAX,0xa9f620 */
    c->eip = 0x997cf5u; recomp_jump(c, 0x96059du); return;  /* 00997cf5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997d00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f670u;  /* 00997d00 MOV EAX,0xa9f670 */
    c->eip = 0x997d05u; recomp_jump(c, 0x96059du); return;  /* 00997d05 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997d21(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f6c8u;  /* 00997d21 MOV EAX,0xa9f6c8 */
    c->eip = 0x997d26u; recomp_jump(c, 0x96059du); return;  /* 00997d26 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997d41(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f720u;  /* 00997d41 MOV EAX,0xa9f720 */
    c->eip = 0x997d46u; recomp_jump(c, 0x96059du); return;  /* 00997d46 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997d58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f744u;  /* 00997d58 MOV EAX,0xa9f744 */
    c->eip = 0x997d5du; recomp_jump(c, 0x96059du); return;  /* 00997d5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997d81(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f79cu;  /* 00997d81 MOV EAX,0xa9f79c */
    c->eip = 0x997d86u; recomp_jump(c, 0x96059du); return;  /* 00997d86 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997da1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f7f4u;  /* 00997da1 MOV EAX,0xa9f7f4 */
    c->eip = 0x997da6u; recomp_jump(c, 0x96059du); return;  /* 00997da6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997db8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f880u;  /* 00997db8 MOV EAX,0xa9f880 */
    c->eip = 0x997dbdu; recomp_jump(c, 0x96059du); return;  /* 00997dbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997dd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f90cu;  /* 00997dd8 MOV EAX,0xa9f90c */
    c->eip = 0x997dddu; recomp_jump(c, 0x96059du); return;  /* 00997ddd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997e01(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f964u;  /* 00997e01 MOV EAX,0xa9f964 */
    c->eip = 0x997e06u; recomp_jump(c, 0x96059du); return;  /* 00997e06 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997e21(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f9bcu;  /* 00997e21 MOV EAX,0xa9f9bc */
    c->eip = 0x997e26u; recomp_jump(c, 0x96059du); return;  /* 00997e26 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997e38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9f9e0u;  /* 00997e38 MOV EAX,0xa9f9e0 */
    c->eip = 0x997e3du; recomp_jump(c, 0x96059du); return;  /* 00997e3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997e58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fa04u;  /* 00997e58 MOV EAX,0xa9fa04 */
    c->eip = 0x997e5du; recomp_jump(c, 0x96059du); return;  /* 00997e5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997e78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fa90u;  /* 00997e78 MOV EAX,0xa9fa90 */
    c->eip = 0x997e7du; recomp_jump(c, 0x96059du); return;  /* 00997e7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997e98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fb1cu;  /* 00997e98 MOV EAX,0xa9fb1c */
    c->eip = 0x997e9du; recomp_jump(c, 0x96059du); return;  /* 00997e9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997eb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fb40u;  /* 00997eb8 MOV EAX,0xa9fb40 */
    c->eip = 0x997ebdu; recomp_jump(c, 0x96059du); return;  /* 00997ebd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997ed8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fb64u;  /* 00997ed8 MOV EAX,0xa9fb64 */
    c->eip = 0x997eddu; recomp_jump(c, 0x96059du); return;  /* 00997edd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997ef8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fb88u;  /* 00997ef8 MOV EAX,0xa9fb88 */
    c->eip = 0x997efdu; recomp_jump(c, 0x96059du); return;  /* 00997efd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997fd6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fc34u;  /* 00997fd6 MOV EAX,0xa9fc34 */
    c->eip = 0x997fdbu; recomp_jump(c, 0x96059du); return;  /* 00997fdb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00997ffe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fc68u;  /* 00997ffe MOV EAX,0xa9fc68 */
    c->eip = 0x998003u; recomp_jump(c, 0x96059du); return;  /* 00998003 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998010(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fcb8u;  /* 00998010 MOV EAX,0xa9fcb8 */
    c->eip = 0x998015u; recomp_jump(c, 0x96059du); return;  /* 00998015 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998028(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fcdcu;  /* 00998028 MOV EAX,0xa9fcdc */
    c->eip = 0x99802du; recomp_jump(c, 0x96059du); return;  /* 0099802d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998058(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fd10u;  /* 00998058 MOV EAX,0xa9fd10 */
    c->eip = 0x99805du; recomp_jump(c, 0x96059du); return;  /* 0099805d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998078(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fd34u;  /* 00998078 MOV EAX,0xa9fd34 */
    c->eip = 0x99807du; recomp_jump(c, 0x96059du); return;  /* 0099807d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099809b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fd58u;  /* 0099809b MOV EAX,0xa9fd58 */
    c->eip = 0x9980a0u; recomp_jump(c, 0x96059du); return;  /* 009980a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009980bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fde8u;  /* 009980bb MOV EAX,0xa9fde8 */
    c->eip = 0x9980c0u; recomp_jump(c, 0x96059du); return;  /* 009980c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009980db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fd7cu;  /* 009980db MOV EAX,0xa9fd7c */
    c->eip = 0x9980e0u; recomp_jump(c, 0x96059du); return;  /* 009980e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009980fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fda0u;  /* 009980fb MOV EAX,0xa9fda0 */
    c->eip = 0x998100u; recomp_jump(c, 0x96059du); return;  /* 00998100 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998118(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fdc4u;  /* 00998118 MOV EAX,0xa9fdc4 */
    c->eip = 0x99811du; recomp_jump(c, 0x96059du); return;  /* 0099811d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998138(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fe0cu;  /* 00998138 MOV EAX,0xa9fe0c */
    c->eip = 0x99813du; recomp_jump(c, 0x96059du); return;  /* 0099813d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099816c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fe30u;  /* 0099816c MOV EAX,0xa9fe30 */
    c->eip = 0x998171u; recomp_jump(c, 0x96059du); return;  /* 00998171 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998188(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fe54u;  /* 00998188 MOV EAX,0xa9fe54 */
    c->eip = 0x99818du; recomp_jump(c, 0x96059du); return;  /* 0099818d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009981a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fe78u;  /* 009981a8 MOV EAX,0xa9fe78 */
    c->eip = 0x9981adu; recomp_jump(c, 0x96059du); return;  /* 009981ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_009981ba(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fe9cu;  /* 009981ba MOV EAX,0xa9fe9c */
    c->eip = 0x9981bfu; recomp_jump(c, 0x96059du); return;  /* 009981bf JMP 0x96059d */
}
__attribute__((noinline)) void fn_009981df(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fed0u;  /* 009981df MOV EAX,0xa9fed0 */
    c->eip = 0x9981e4u; recomp_jump(c, 0x96059du); return;  /* 009981e4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009981f1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9fef4u;  /* 009981f1 MOV EAX,0xa9fef4 */
    c->eip = 0x9981f6u; recomp_jump(c, 0x96059du); return;  /* 009981f6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099822f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ff38u;  /* 0099822f MOV EAX,0xa9ff38 */
    c->eip = 0x998234u; recomp_jump(c, 0x96059du); return;  /* 00998234 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0099824b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ff64u;  /* 0099824b MOV EAX,0xa9ff64 */
    c->eip = 0x998250u; recomp_jump(c, 0x96059du); return;  /* 00998250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998270(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa9ffd4u;  /* 00998270 MOV EAX,0xa9ffd4 */
    c->eip = 0x998275u; recomp_jump(c, 0x96059du); return;  /* 00998275 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00998280(X86 *RECOMP_CTX c) {
    {   /* 00998280 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998285u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x998280u; recomp_jump(c, 0x998285u); return;
}
__attribute__((noinline)) void fn_00998285(X86 *RECOMP_CTX c) {
    wr32(0xad4820u, (uint32_t)(c->r[0]));  /* 00998285 MOV dword ptr [0xad4820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099828a RET */
}
__attribute__((noinline)) void fn_00998290(X86 *RECOMP_CTX c) {
    {   /* 00998290 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x998295u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x998290u; recomp_jump(c, 0x998295u); return;
}
__attribute__((noinline)) void fn_00998295(X86 *RECOMP_CTX c) {
    wr32(0xad4804u, (uint32_t)(c->r[0]));  /* 00998295 MOV dword ptr [0xad4804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099829a RET */
}
__attribute__((noinline)) void fn_009982a0(X86 *RECOMP_CTX c) {
    {   /* 009982a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9982a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9982a0u; recomp_jump(c, 0x9982a5u); return;
}
__attribute__((noinline)) void fn_009982a5(X86 *RECOMP_CTX c) {
    wr32(0xad481cu, (uint32_t)(c->r[0]));  /* 009982a5 MOV dword ptr [0xad481c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009982aa RET */
}
__attribute__((noinline)) void fn_009982b0(X86 *RECOMP_CTX c) {
    {   /* 009982b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9982b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9982b0u; recomp_jump(c, 0x9982b5u); return;
}
__attribute__((noinline)) void fn_009982b5(X86 *RECOMP_CTX c) {
    wr32(0xad491cu, (uint32_t)(c->r[0]));  /* 009982b5 MOV dword ptr [0xad491c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009982ba RET */
}
__attribute__((noinline)) void fn_009982c0(X86 *RECOMP_CTX c) {
    {   /* 009982c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9982c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9982c0u; recomp_jump(c, 0x9982c5u); return;
}
__attribute__((noinline)) void fn_009982c5(X86 *RECOMP_CTX c) {
    wr32(0xad4900u, (uint32_t)(c->r[0]));  /* 009982c5 MOV dword ptr [0xad4900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009982ca RET */
}
__attribute__((noinline)) void fn_009982d0(X86 *RECOMP_CTX c) {
    {   /* 009982d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9982d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9982d0u; recomp_jump(c, 0x9982d5u); return;
}
__attribute__((noinline)) void fn_009982d5(X86 *RECOMP_CTX c) {
    wr32(0xad4800u, (uint32_t)(c->r[0]));  /* 009982d5 MOV dword ptr [0xad4800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009982da RET */
}
__attribute__((noinline)) void fn_009982e0(X86 *RECOMP_CTX c) {
    {   /* 009982e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9982e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9982e0u; recomp_jump(c, 0x9982e5u); return;
}
__attribute__((noinline)) void fn_009982e5(X86 *RECOMP_CTX c) {
    wr32(0xad4a04u, (uint32_t)(c->r[0]));  /* 009982e5 MOV dword ptr [0xad4a04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009982ea RET */
}
__attribute__((noinline)) void fn_009982f0(X86 *RECOMP_CTX c) {
    {   /* 009982f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9982f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9982f0u; recomp_jump(c, 0x9982f5u); return;
}
__attribute__((noinline)) void fn_009982f5(X86 *RECOMP_CTX c) {
    wr32(0xad480cu, (uint32_t)(c->r[0]));  /* 009982f5 MOV dword ptr [0xad480c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009982fa RET */
}
__attribute__((noinline)) void fn_00998300(X86 *RECOMP_CTX c) {
    {   /* 00998300 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x998305u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x998300u; recomp_jump(c, 0x998305u); return;
}
__attribute__((noinline)) void fn_00998305(X86 *RECOMP_CTX c) {
    wr32(0xad4814u, (uint32_t)(c->r[0]));  /* 00998305 MOV dword ptr [0xad4814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099830a RET */
}
__attribute__((noinline)) void fn_00998310(X86 *RECOMP_CTX c) {
    {   /* 00998310 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x998315u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x998310u; recomp_jump(c, 0x998315u); return;
}
__attribute__((noinline)) void fn_00998315(X86 *RECOMP_CTX c) {
    wr32(0xad4a08u, (uint32_t)(c->r[0]));  /* 00998315 MOV dword ptr [0xad4a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099831a RET */
}
__attribute__((noinline)) void fn_00998320(X86 *RECOMP_CTX c) {
    {   /* 00998320 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998325u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x998320u; recomp_jump(c, 0x998325u); return;
}
__attribute__((noinline)) void fn_00998325(X86 *RECOMP_CTX c) {
    wr32(0xad4914u, (uint32_t)(c->r[0]));  /* 00998325 MOV dword ptr [0xad4914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099832a RET */
}
__attribute__((noinline)) void fn_00998330(X86 *RECOMP_CTX c) {
    {   /* 00998330 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x998335u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x998330u; recomp_jump(c, 0x998335u); return;
}
__attribute__((noinline)) void fn_00998335(X86 *RECOMP_CTX c) {
    wr32(0xad4810u, (uint32_t)(c->r[0]));  /* 00998335 MOV dword ptr [0xad4810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099833a RET */
}
__attribute__((noinline)) void fn_00998340(X86 *RECOMP_CTX c) {
    {   /* 00998340 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998345u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x998340u; recomp_jump(c, 0x998345u); return;
}
__attribute__((noinline)) void fn_00998345(X86 *RECOMP_CTX c) {
    wr32(0xad4a00u, (uint32_t)(c->r[0]));  /* 00998345 MOV dword ptr [0xad4a00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099834a RET */
}
__attribute__((noinline)) void fn_00998350(X86 *RECOMP_CTX c) {
    {   /* 00998350 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x998355u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x998350u; recomp_jump(c, 0x998355u); return;
}
__attribute__((noinline)) void fn_00998355(X86 *RECOMP_CTX c) {
    wr32(0xad4808u, (uint32_t)(c->r[0]));  /* 00998355 MOV dword ptr [0xad4808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099835a RET */
}
__attribute__((noinline)) void fn_00998360(X86 *RECOMP_CTX c) {
    {   /* 00998360 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x998365u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x998360u; recomp_jump(c, 0x998365u); return;
}
__attribute__((noinline)) void fn_00998365(X86 *RECOMP_CTX c) {
    wr32(0xad4824u, (uint32_t)(c->r[0]));  /* 00998365 MOV dword ptr [0xad4824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099836a RET */
}
__attribute__((noinline)) void fn_00998370(X86 *RECOMP_CTX c) {
    {   /* 00998370 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x998375u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x998370u; recomp_jump(c, 0x998375u); return;
}
__attribute__((noinline)) void fn_00998375(X86 *RECOMP_CTX c) {
    wr32(0xad490cu, (uint32_t)(c->r[0]));  /* 00998375 MOV dword ptr [0xad490c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099837a RET */
}
__attribute__((noinline)) void fn_00998380(X86 *RECOMP_CTX c) {
    {   /* 00998380 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998385u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x998380u; recomp_jump(c, 0x998385u); return;
}
__attribute__((noinline)) void fn_00998385(X86 *RECOMP_CTX c) {
    wr32(0xad4908u, (uint32_t)(c->r[0]));  /* 00998385 MOV dword ptr [0xad4908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099838a RET */
}
__attribute__((noinline)) void fn_00998390(X86 *RECOMP_CTX c) {
    {   /* 00998390 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x998395u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x998390u; recomp_jump(c, 0x998395u); return;
}
__attribute__((noinline)) void fn_00998395(X86 *RECOMP_CTX c) {
    wr32(0xad4910u, (uint32_t)(c->r[0]));  /* 00998395 MOV dword ptr [0xad4910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099839a RET */
}
__attribute__((noinline)) void fn_009983a0(X86 *RECOMP_CTX c) {
    {   /* 009983a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9983a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9983a0u; recomp_jump(c, 0x9983a5u); return;
}
__attribute__((noinline)) void fn_009983a5(X86 *RECOMP_CTX c) {
    wr32(0xad4904u, (uint32_t)(c->r[0]));  /* 009983a5 MOV dword ptr [0xad4904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009983aa RET */
}
__attribute__((noinline)) void fn_009983b0(X86 *RECOMP_CTX c) {
    {   /* 009983b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9983b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9983b0u; recomp_jump(c, 0x9983b5u); return;
}
__attribute__((noinline)) void fn_009983b5(X86 *RECOMP_CTX c) {
    wr32(0xad4818u, (uint32_t)(c->r[0]));  /* 009983b5 MOV dword ptr [0xad4818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009983ba RET */
}
__attribute__((noinline)) void fn_009983c0(X86 *RECOMP_CTX c) {
    {   /* 009983c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9983c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9983c0u; recomp_jump(c, 0x9983c5u); return;
}
__attribute__((noinline)) void fn_009983c5(X86 *RECOMP_CTX c) {
    wr32(0xad4918u, (uint32_t)(c->r[0]));  /* 009983c5 MOV dword ptr [0xad4918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009983ca RET */
}
__attribute__((noinline)) void fn_009983d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad4920u;  /* 009983d0 MOV ECX,0xad4920 */
    c->eip = 0x9983d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009983d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009983e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x9eb620u);  /* 009983e0 MOV EAX,dword ptr [0x9eb620] */
    {   /* 009983e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x14u);  /* 009983e7 SHL EAX,0x14 */
    {   /* 009983ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 009983eb MOV ECX,0xaae940 */
    {   /* 009983f0 CALL 0x4010b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9983f5u);
        recomp_call(c, 0x4010b0u);
    }
    c->eip = 0x9983f0u; recomp_jump(c, 0x9983f5u); return;
}
__attribute__((noinline)) void fn_009983f5(X86 *RECOMP_CTX c) {
    {   /* 009983f5 PUSH 0x9dd970 */
        uint32_t v_ = 0x9dd970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009983fa CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9983ffu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9983fau; recomp_jump(c, 0x9983ffu); return;
}
__attribute__((noinline)) void fn_009983ff(X86 *RECOMP_CTX c) {
    {   /* 009983ff POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998400 RET */
}
__attribute__((noinline)) void fn_00998410(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad4980u;  /* 00998410 MOV ECX,0xad4980 */
    {   /* 00998415 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x99841au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x998415u; recomp_jump(c, 0x99841au); return;
}
__attribute__((noinline)) void fn_0099841a(X86 *RECOMP_CTX c) {
    {   /* 0099841a PUSH 0x9dd950 */
        uint32_t v_ = 0x9dd950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099841f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998424u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99841fu; recomp_jump(c, 0x998424u); return;
}
__attribute__((noinline)) void fn_00998424(X86 *RECOMP_CTX c) {
    {   /* 00998424 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998425 RET */
}
__attribute__((noinline)) void fn_00998430(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad4880u;  /* 00998430 MOV ECX,0xad4880 */
    {   /* 00998435 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x99843au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x998435u; recomp_jump(c, 0x99843au); return;
}
__attribute__((noinline)) void fn_0099843a(X86 *RECOMP_CTX c) {
    {   /* 0099843a PUSH 0x9dd960 */
        uint32_t v_ = 0x9dd960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099843f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998444u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99843fu; recomp_jump(c, 0x998444u); return;
}
__attribute__((noinline)) void fn_00998444(X86 *RECOMP_CTX c) {
    {   /* 00998444 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998445 RET */
}
__attribute__((noinline)) void fn_00998450(X86 *RECOMP_CTX c) {
    {   /* 00998450 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998455u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x998450u; recomp_jump(c, 0x998455u); return;
}
__attribute__((noinline)) void fn_00998455(X86 *RECOMP_CTX c) {
    wr32(0xad5038u, (uint32_t)(c->r[0]));  /* 00998455 MOV dword ptr [0xad5038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099845a RET */
}
__attribute__((noinline)) void fn_00998460(X86 *RECOMP_CTX c) {
    {   /* 00998460 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x998465u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x998460u; recomp_jump(c, 0x998465u); return;
}
__attribute__((noinline)) void fn_00998465(X86 *RECOMP_CTX c) {
    wr32(0xad501cu, (uint32_t)(c->r[0]));  /* 00998465 MOV dword ptr [0xad501c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099846a RET */
}
__attribute__((noinline)) void fn_00998470(X86 *RECOMP_CTX c) {
    {   /* 00998470 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x998475u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x998470u; recomp_jump(c, 0x998475u); return;
}
__attribute__((noinline)) void fn_00998475(X86 *RECOMP_CTX c) {
    wr32(0xad5034u, (uint32_t)(c->r[0]));  /* 00998475 MOV dword ptr [0xad5034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099847a RET */
}
__attribute__((noinline)) void fn_00998480(X86 *RECOMP_CTX c) {
    {   /* 00998480 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x998485u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x998480u; recomp_jump(c, 0x998485u); return;
}
__attribute__((noinline)) void fn_00998485(X86 *RECOMP_CTX c) {
    wr32(0xad505cu, (uint32_t)(c->r[0]));  /* 00998485 MOV dword ptr [0xad505c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099848a RET */
}
__attribute__((noinline)) void fn_00998490(X86 *RECOMP_CTX c) {
    {   /* 00998490 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x998495u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x998490u; recomp_jump(c, 0x998495u); return;
}
__attribute__((noinline)) void fn_00998495(X86 *RECOMP_CTX c) {
    wr32(0xad5040u, (uint32_t)(c->r[0]));  /* 00998495 MOV dword ptr [0xad5040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099849a RET */
}
__attribute__((noinline)) void fn_009984a0(X86 *RECOMP_CTX c) {
    {   /* 009984a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9984a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9984a0u; recomp_jump(c, 0x9984a5u); return;
}
__attribute__((noinline)) void fn_009984a5(X86 *RECOMP_CTX c) {
    wr32(0xad5018u, (uint32_t)(c->r[0]));  /* 009984a5 MOV dword ptr [0xad5018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009984aa RET */
}
__attribute__((noinline)) void fn_009984b0(X86 *RECOMP_CTX c) {
    {   /* 009984b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9984b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9984b0u; recomp_jump(c, 0x9984b5u); return;
}
__attribute__((noinline)) void fn_009984b5(X86 *RECOMP_CTX c) {
    wr32(0xad5080u, (uint32_t)(c->r[0]));  /* 009984b5 MOV dword ptr [0xad5080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009984ba RET */
}
__attribute__((noinline)) void fn_009984c0(X86 *RECOMP_CTX c) {
    {   /* 009984c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9984c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9984c0u; recomp_jump(c, 0x9984c5u); return;
}
__attribute__((noinline)) void fn_009984c5(X86 *RECOMP_CTX c) {
    wr32(0xad5024u, (uint32_t)(c->r[0]));  /* 009984c5 MOV dword ptr [0xad5024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009984ca RET */
}
__attribute__((noinline)) void fn_009984d0(X86 *RECOMP_CTX c) {
    {   /* 009984d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9984d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9984d0u; recomp_jump(c, 0x9984d5u); return;
}
__attribute__((noinline)) void fn_009984d5(X86 *RECOMP_CTX c) {
    wr32(0xad502cu, (uint32_t)(c->r[0]));  /* 009984d5 MOV dword ptr [0xad502c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009984da RET */
}
__attribute__((noinline)) void fn_009984e0(X86 *RECOMP_CTX c) {
    {   /* 009984e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9984e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9984e0u; recomp_jump(c, 0x9984e5u); return;
}
__attribute__((noinline)) void fn_009984e5(X86 *RECOMP_CTX c) {
    wr32(0xad5084u, (uint32_t)(c->r[0]));  /* 009984e5 MOV dword ptr [0xad5084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009984ea RET */
}
__attribute__((noinline)) void fn_009984f0(X86 *RECOMP_CTX c) {
    {   /* 009984f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9984f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9984f0u; recomp_jump(c, 0x9984f5u); return;
}
__attribute__((noinline)) void fn_009984f5(X86 *RECOMP_CTX c) {
    wr32(0xad5054u, (uint32_t)(c->r[0]));  /* 009984f5 MOV dword ptr [0xad5054],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009984fa RET */
}
__attribute__((noinline)) void fn_00998500(X86 *RECOMP_CTX c) {
    {   /* 00998500 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x998505u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x998500u; recomp_jump(c, 0x998505u); return;
}
__attribute__((noinline)) void fn_00998505(X86 *RECOMP_CTX c) {
    wr32(0xad5028u, (uint32_t)(c->r[0]));  /* 00998505 MOV dword ptr [0xad5028],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099850a RET */
}
__attribute__((noinline)) void fn_00998510(X86 *RECOMP_CTX c) {
    {   /* 00998510 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998515u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x998510u; recomp_jump(c, 0x998515u); return;
}
__attribute__((noinline)) void fn_00998515(X86 *RECOMP_CTX c) {
    wr32(0xad507cu, (uint32_t)(c->r[0]));  /* 00998515 MOV dword ptr [0xad507c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099851a RET */
}
__attribute__((noinline)) void fn_00998520(X86 *RECOMP_CTX c) {
    {   /* 00998520 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x998525u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x998520u; recomp_jump(c, 0x998525u); return;
}
__attribute__((noinline)) void fn_00998525(X86 *RECOMP_CTX c) {
    wr32(0xad5020u, (uint32_t)(c->r[0]));  /* 00998525 MOV dword ptr [0xad5020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099852a RET */
}
__attribute__((noinline)) void fn_00998530(X86 *RECOMP_CTX c) {
    {   /* 00998530 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x998535u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x998530u; recomp_jump(c, 0x998535u); return;
}
__attribute__((noinline)) void fn_00998535(X86 *RECOMP_CTX c) {
    wr32(0xad503cu, (uint32_t)(c->r[0]));  /* 00998535 MOV dword ptr [0xad503c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099853a RET */
}
__attribute__((noinline)) void fn_00998540(X86 *RECOMP_CTX c) {
    {   /* 00998540 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x998545u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x998540u; recomp_jump(c, 0x998545u); return;
}
__attribute__((noinline)) void fn_00998545(X86 *RECOMP_CTX c) {
    wr32(0xad504cu, (uint32_t)(c->r[0]));  /* 00998545 MOV dword ptr [0xad504c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099854a RET */
}
__attribute__((noinline)) void fn_00998550(X86 *RECOMP_CTX c) {
    {   /* 00998550 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998555u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x998550u; recomp_jump(c, 0x998555u); return;
}
__attribute__((noinline)) void fn_00998555(X86 *RECOMP_CTX c) {
    wr32(0xad5048u, (uint32_t)(c->r[0]));  /* 00998555 MOV dword ptr [0xad5048],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099855a RET */
}
__attribute__((noinline)) void fn_00998560(X86 *RECOMP_CTX c) {
    {   /* 00998560 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x998565u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x998560u; recomp_jump(c, 0x998565u); return;
}
__attribute__((noinline)) void fn_00998565(X86 *RECOMP_CTX c) {
    wr32(0xad5050u, (uint32_t)(c->r[0]));  /* 00998565 MOV dword ptr [0xad5050],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099856a RET */
}
__attribute__((noinline)) void fn_00998570(X86 *RECOMP_CTX c) {
    {   /* 00998570 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x998575u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x998570u; recomp_jump(c, 0x998575u); return;
}
__attribute__((noinline)) void fn_00998575(X86 *RECOMP_CTX c) {
    wr32(0xad5044u, (uint32_t)(c->r[0]));  /* 00998575 MOV dword ptr [0xad5044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099857a RET */
}
__attribute__((noinline)) void fn_00998580(X86 *RECOMP_CTX c) {
    {   /* 00998580 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x998585u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x998580u; recomp_jump(c, 0x998585u); return;
}
__attribute__((noinline)) void fn_00998585(X86 *RECOMP_CTX c) {
    wr32(0xad5030u, (uint32_t)(c->r[0]));  /* 00998585 MOV dword ptr [0xad5030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099858a RET */
}
__attribute__((noinline)) void fn_00998590(X86 *RECOMP_CTX c) {
    {   /* 00998590 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998595u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x998590u; recomp_jump(c, 0x998595u); return;
}
__attribute__((noinline)) void fn_00998595(X86 *RECOMP_CTX c) {
    wr32(0xad5058u, (uint32_t)(c->r[0]));  /* 00998595 MOV dword ptr [0xad5058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099859a RET */
}
__attribute__((noinline)) void fn_009985a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5060u;  /* 009985a0 MOV ECX,0xad5060 */
    c->eip = 0x9985a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009985a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009985b0(X86 *RECOMP_CTX c) {
    {   /* 009985b0 PUSH 0x9dd990 */
        uint32_t v_ = 0x9dd990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009985b5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9985bau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9985b5u; recomp_jump(c, 0x9985bau); return;
}
__attribute__((noinline)) void fn_009985ba(X86 *RECOMP_CTX c) {
    {   /* 009985ba POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009985bb RET */
}
__attribute__((noinline)) void fn_009985c0(X86 *RECOMP_CTX c) {
    {   /* 009985c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9985c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9985c0u; recomp_jump(c, 0x9985c5u); return;
}
__attribute__((noinline)) void fn_009985c5(X86 *RECOMP_CTX c) {
    wr32(0xad50b8u, (uint32_t)(c->r[0]));  /* 009985c5 MOV dword ptr [0xad50b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009985ca RET */
}
__attribute__((noinline)) void fn_009985d0(X86 *RECOMP_CTX c) {
    {   /* 009985d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9985d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9985d0u; recomp_jump(c, 0x9985d5u); return;
}
__attribute__((noinline)) void fn_009985d5(X86 *RECOMP_CTX c) {
    wr32(0xad5094u, (uint32_t)(c->r[0]));  /* 009985d5 MOV dword ptr [0xad5094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009985da RET */
}
__attribute__((noinline)) void fn_009985e0(X86 *RECOMP_CTX c) {
    {   /* 009985e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9985e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9985e0u; recomp_jump(c, 0x9985e5u); return;
}
__attribute__((noinline)) void fn_009985e5(X86 *RECOMP_CTX c) {
    wr32(0xad50acu, (uint32_t)(c->r[0]));  /* 009985e5 MOV dword ptr [0xad50ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009985ea RET */
}
__attribute__((noinline)) void fn_009985f0(X86 *RECOMP_CTX c) {
    {   /* 009985f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9985f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9985f0u; recomp_jump(c, 0x9985f5u); return;
}
__attribute__((noinline)) void fn_009985f5(X86 *RECOMP_CTX c) {
    wr32(0xad50f4u, (uint32_t)(c->r[0]));  /* 009985f5 MOV dword ptr [0xad50f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009985fa RET */
}
__attribute__((noinline)) void fn_00998600(X86 *RECOMP_CTX c) {
    {   /* 00998600 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x998605u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x998600u; recomp_jump(c, 0x998605u); return;
}
__attribute__((noinline)) void fn_00998605(X86 *RECOMP_CTX c) {
    wr32(0xad50d0u, (uint32_t)(c->r[0]));  /* 00998605 MOV dword ptr [0xad50d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099860a RET */
}
__attribute__((noinline)) void fn_00998610(X86 *RECOMP_CTX c) {
    {   /* 00998610 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998615u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x998610u; recomp_jump(c, 0x998615u); return;
}
__attribute__((noinline)) void fn_00998615(X86 *RECOMP_CTX c) {
    wr32(0xad5090u, (uint32_t)(c->r[0]));  /* 00998615 MOV dword ptr [0xad5090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099861a RET */
}
__attribute__((noinline)) void fn_00998620(X86 *RECOMP_CTX c) {
    {   /* 00998620 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x998625u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x998620u; recomp_jump(c, 0x998625u); return;
}
__attribute__((noinline)) void fn_00998625(X86 *RECOMP_CTX c) {
    wr32(0xad5100u, (uint32_t)(c->r[0]));  /* 00998625 MOV dword ptr [0xad5100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099862a RET */
}
__attribute__((noinline)) void fn_00998630(X86 *RECOMP_CTX c) {
    {   /* 00998630 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x998635u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x998630u; recomp_jump(c, 0x998635u); return;
}
__attribute__((noinline)) void fn_00998635(X86 *RECOMP_CTX c) {
    wr32(0xad509cu, (uint32_t)(c->r[0]));  /* 00998635 MOV dword ptr [0xad509c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099863a RET */
}
__attribute__((noinline)) void fn_00998640(X86 *RECOMP_CTX c) {
    {   /* 00998640 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x998645u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x998640u; recomp_jump(c, 0x998645u); return;
}
__attribute__((noinline)) void fn_00998645(X86 *RECOMP_CTX c) {
    wr32(0xad50a4u, (uint32_t)(c->r[0]));  /* 00998645 MOV dword ptr [0xad50a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099864a RET */
}
__attribute__((noinline)) void fn_00998650(X86 *RECOMP_CTX c) {
    {   /* 00998650 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x998655u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x998650u; recomp_jump(c, 0x998655u); return;
}
__attribute__((noinline)) void fn_00998655(X86 *RECOMP_CTX c) {
    wr32(0xad5104u, (uint32_t)(c->r[0]));  /* 00998655 MOV dword ptr [0xad5104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099865a RET */
}
__attribute__((noinline)) void fn_00998660(X86 *RECOMP_CTX c) {
    {   /* 00998660 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998665u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x998660u; recomp_jump(c, 0x998665u); return;
}
__attribute__((noinline)) void fn_00998665(X86 *RECOMP_CTX c) {
    wr32(0xad50ecu, (uint32_t)(c->r[0]));  /* 00998665 MOV dword ptr [0xad50ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099866a RET */
}
__attribute__((noinline)) void fn_00998670(X86 *RECOMP_CTX c) {
    {   /* 00998670 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x998675u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x998670u; recomp_jump(c, 0x998675u); return;
}
__attribute__((noinline)) void fn_00998675(X86 *RECOMP_CTX c) {
    wr32(0xad50a0u, (uint32_t)(c->r[0]));  /* 00998675 MOV dword ptr [0xad50a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099867a RET */
}
__attribute__((noinline)) void fn_00998680(X86 *RECOMP_CTX c) {
    {   /* 00998680 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998685u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x998680u; recomp_jump(c, 0x998685u); return;
}
__attribute__((noinline)) void fn_00998685(X86 *RECOMP_CTX c) {
    wr32(0xad50fcu, (uint32_t)(c->r[0]));  /* 00998685 MOV dword ptr [0xad50fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099868a RET */
}
__attribute__((noinline)) void fn_00998690(X86 *RECOMP_CTX c) {
    {   /* 00998690 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x998695u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x998690u; recomp_jump(c, 0x998695u); return;
}
__attribute__((noinline)) void fn_00998695(X86 *RECOMP_CTX c) {
    wr32(0xad5098u, (uint32_t)(c->r[0]));  /* 00998695 MOV dword ptr [0xad5098],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099869a RET */
}
__attribute__((noinline)) void fn_009986a0(X86 *RECOMP_CTX c) {
    {   /* 009986a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9986a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9986a0u; recomp_jump(c, 0x9986a5u); return;
}
__attribute__((noinline)) void fn_009986a5(X86 *RECOMP_CTX c) {
    wr32(0xad50bcu, (uint32_t)(c->r[0]));  /* 009986a5 MOV dword ptr [0xad50bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009986aa RET */
}
__attribute__((noinline)) void fn_009986b0(X86 *RECOMP_CTX c) {
    {   /* 009986b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9986b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9986b0u; recomp_jump(c, 0x9986b5u); return;
}
__attribute__((noinline)) void fn_009986b5(X86 *RECOMP_CTX c) {
    wr32(0xad50dcu, (uint32_t)(c->r[0]));  /* 009986b5 MOV dword ptr [0xad50dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009986ba RET */
}
__attribute__((noinline)) void fn_009986c0(X86 *RECOMP_CTX c) {
    {   /* 009986c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9986c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9986c0u; recomp_jump(c, 0x9986c5u); return;
}
__attribute__((noinline)) void fn_009986c5(X86 *RECOMP_CTX c) {
    wr32(0xad50d8u, (uint32_t)(c->r[0]));  /* 009986c5 MOV dword ptr [0xad50d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009986ca RET */
}
__attribute__((noinline)) void fn_009986d0(X86 *RECOMP_CTX c) {
    {   /* 009986d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9986d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9986d0u; recomp_jump(c, 0x9986d5u); return;
}
__attribute__((noinline)) void fn_009986d5(X86 *RECOMP_CTX c) {
    wr32(0xad50e8u, (uint32_t)(c->r[0]));  /* 009986d5 MOV dword ptr [0xad50e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009986da RET */
}
__attribute__((noinline)) void fn_009986e0(X86 *RECOMP_CTX c) {
    {   /* 009986e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9986e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9986e0u; recomp_jump(c, 0x9986e5u); return;
}
__attribute__((noinline)) void fn_009986e5(X86 *RECOMP_CTX c) {
    wr32(0xad50d4u, (uint32_t)(c->r[0]));  /* 009986e5 MOV dword ptr [0xad50d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009986ea RET */
}
__attribute__((noinline)) void fn_009986f0(X86 *RECOMP_CTX c) {
    {   /* 009986f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9986f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9986f0u; recomp_jump(c, 0x9986f5u); return;
}
__attribute__((noinline)) void fn_009986f5(X86 *RECOMP_CTX c) {
    wr32(0xad50a8u, (uint32_t)(c->r[0]));  /* 009986f5 MOV dword ptr [0xad50a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009986fa RET */
}
__attribute__((noinline)) void fn_00998700(X86 *RECOMP_CTX c) {
    {   /* 00998700 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998705u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x998700u; recomp_jump(c, 0x998705u); return;
}
__attribute__((noinline)) void fn_00998705(X86 *RECOMP_CTX c) {
    wr32(0xad50f0u, (uint32_t)(c->r[0]));  /* 00998705 MOV dword ptr [0xad50f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099870a RET */
}
__attribute__((noinline)) void fn_00998710(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad50f8u;  /* 00998710 MOV ECX,0xad50f8 */
    c->eip = 0x998715u; recomp_jump(c, 0x6f0c20u); return;  /* 00998715 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00998720(X86 *RECOMP_CTX c) {
    {   /* 00998720 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998722 PUSH 0x9eb598 */
        uint32_t v_ = 0x9eb598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad50e0u;  /* 00998727 MOV ECX,0xad50e0 */
    {   /* 0099872c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998731u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99872cu; recomp_jump(c, 0x998731u); return;
}
__attribute__((noinline)) void fn_00998731(X86 *RECOMP_CTX c) {
    {   /* 00998731 PUSH 0x9dd9a0 */
        uint32_t v_ = 0x9dd9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998736 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99873bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998736u; recomp_jump(c, 0x99873bu); return;
}
__attribute__((noinline)) void fn_0099873b(X86 *RECOMP_CTX c) {
    {   /* 0099873b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099873c RET */
}
__attribute__((noinline)) void fn_00998740(X86 *RECOMP_CTX c) {
    {   /* 00998740 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998742 PUSH 0x9eb5b0 */
        uint32_t v_ = 0x9eb5b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad50c8u;  /* 00998747 MOV ECX,0xad50c8 */
    {   /* 0099874c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998751u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99874cu; recomp_jump(c, 0x998751u); return;
}
__attribute__((noinline)) void fn_00998751(X86 *RECOMP_CTX c) {
    {   /* 00998751 PUSH 0x9dd9b0 */
        uint32_t v_ = 0x9dd9b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998756 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99875bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998756u; recomp_jump(c, 0x99875bu); return;
}
__attribute__((noinline)) void fn_0099875b(X86 *RECOMP_CTX c) {
    {   /* 0099875b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099875c RET */
}
__attribute__((noinline)) void fn_00998760(X86 *RECOMP_CTX c) {
    {   /* 00998760 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998762 PUSH 0x9eb5d0 */
        uint32_t v_ = 0x9eb5d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad50c0u;  /* 00998767 MOV ECX,0xad50c0 */
    {   /* 0099876c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998771u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99876cu; recomp_jump(c, 0x998771u); return;
}
__attribute__((noinline)) void fn_00998771(X86 *RECOMP_CTX c) {
    {   /* 00998771 PUSH 0x9dd9c0 */
        uint32_t v_ = 0x9dd9c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998776 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99877bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998776u; recomp_jump(c, 0x99877bu); return;
}
__attribute__((noinline)) void fn_0099877b(X86 *RECOMP_CTX c) {
    {   /* 0099877b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099877c RET */
}
__attribute__((noinline)) void fn_00998780(X86 *RECOMP_CTX c) {
    {   /* 00998780 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998782 PUSH 0x9eb5ec */
        uint32_t v_ = 0x9eb5ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad50b0u;  /* 00998787 MOV ECX,0xad50b0 */
    {   /* 0099878c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998791u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99878cu; recomp_jump(c, 0x998791u); return;
}
__attribute__((noinline)) void fn_00998791(X86 *RECOMP_CTX c) {
    {   /* 00998791 PUSH 0x9dd9d0 */
        uint32_t v_ = 0x9dd9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998796 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99879bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998796u; recomp_jump(c, 0x99879bu); return;
}
__attribute__((noinline)) void fn_0099879b(X86 *RECOMP_CTX c) {
    {   /* 0099879b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099879c RET */
}
__attribute__((noinline)) void fn_009987a0(X86 *RECOMP_CTX c) {
    {   /* 009987a0 PUSH 0x3fd9999a */
        uint32_t v_ = 0x3fd9999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009987a5 PUSH 0x9eb600 */
        uint32_t v_ = 0x9eb600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5088u;  /* 009987aa MOV ECX,0xad5088 */
    {   /* 009987af CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9987b4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9987afu; recomp_jump(c, 0x9987b4u); return;
}
__attribute__((noinline)) void fn_009987b4(X86 *RECOMP_CTX c) {
    {   /* 009987b4 PUSH 0x9dd9e0 */
        uint32_t v_ = 0x9dd9e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009987b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9987beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9987b9u; recomp_jump(c, 0x9987beu); return;
}
__attribute__((noinline)) void fn_009987be(X86 *RECOMP_CTX c) {
    {   /* 009987be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009987bf RET */
}
__attribute__((noinline)) void fn_009987c0(X86 *RECOMP_CTX c) {
    {   /* 009987c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9987c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9987c0u; recomp_jump(c, 0x9987c5u); return;
}
__attribute__((noinline)) void fn_009987c5(X86 *RECOMP_CTX c) {
    wr32(0xad524cu, (uint32_t)(c->r[0]));  /* 009987c5 MOV dword ptr [0xad524c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009987ca RET */
}
__attribute__((noinline)) void fn_009987d0(X86 *RECOMP_CTX c) {
    {   /* 009987d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9987d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9987d0u; recomp_jump(c, 0x9987d5u); return;
}
__attribute__((noinline)) void fn_009987d5(X86 *RECOMP_CTX c) {
    wr32(0xad5220u, (uint32_t)(c->r[0]));  /* 009987d5 MOV dword ptr [0xad5220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009987da RET */
}
__attribute__((noinline)) void fn_009987e0(X86 *RECOMP_CTX c) {
    {   /* 009987e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9987e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9987e0u; recomp_jump(c, 0x9987e5u); return;
}
__attribute__((noinline)) void fn_009987e5(X86 *RECOMP_CTX c) {
    wr32(0xad5240u, (uint32_t)(c->r[0]));  /* 009987e5 MOV dword ptr [0xad5240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009987ea RET */
}
__attribute__((noinline)) void fn_009987f0(X86 *RECOMP_CTX c) {
    {   /* 009987f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9987f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9987f0u; recomp_jump(c, 0x9987f5u); return;
}
__attribute__((noinline)) void fn_009987f5(X86 *RECOMP_CTX c) {
    wr32(0xad536cu, (uint32_t)(c->r[0]));  /* 009987f5 MOV dword ptr [0xad536c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009987fa RET */
}
__attribute__((noinline)) void fn_00998800(X86 *RECOMP_CTX c) {
    {   /* 00998800 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x998805u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x998800u; recomp_jump(c, 0x998805u); return;
}
__attribute__((noinline)) void fn_00998805(X86 *RECOMP_CTX c) {
    wr32(0xad52bcu, (uint32_t)(c->r[0]));  /* 00998805 MOV dword ptr [0xad52bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099880a RET */
}
__attribute__((noinline)) void fn_00998810(X86 *RECOMP_CTX c) {
    {   /* 00998810 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998815u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x998810u; recomp_jump(c, 0x998815u); return;
}
__attribute__((noinline)) void fn_00998815(X86 *RECOMP_CTX c) {
    wr32(0xad5210u, (uint32_t)(c->r[0]));  /* 00998815 MOV dword ptr [0xad5210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099881a RET */
}
__attribute__((noinline)) void fn_00998820(X86 *RECOMP_CTX c) {
    {   /* 00998820 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x998825u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x998820u; recomp_jump(c, 0x998825u); return;
}
__attribute__((noinline)) void fn_00998825(X86 *RECOMP_CTX c) {
    wr32(0xad53dcu, (uint32_t)(c->r[0]));  /* 00998825 MOV dword ptr [0xad53dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099882a RET */
}
__attribute__((noinline)) void fn_00998830(X86 *RECOMP_CTX c) {
    {   /* 00998830 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x998835u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x998830u; recomp_jump(c, 0x998835u); return;
}
__attribute__((noinline)) void fn_00998835(X86 *RECOMP_CTX c) {
    wr32(0xad5230u, (uint32_t)(c->r[0]));  /* 00998835 MOV dword ptr [0xad5230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099883a RET */
}
__attribute__((noinline)) void fn_00998840(X86 *RECOMP_CTX c) {
    {   /* 00998840 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x998845u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x998840u; recomp_jump(c, 0x998845u); return;
}
__attribute__((noinline)) void fn_00998845(X86 *RECOMP_CTX c) {
    wr32(0xad5238u, (uint32_t)(c->r[0]));  /* 00998845 MOV dword ptr [0xad5238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099884a RET */
}
__attribute__((noinline)) void fn_00998850(X86 *RECOMP_CTX c) {
    {   /* 00998850 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x998855u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x998850u; recomp_jump(c, 0x998855u); return;
}
__attribute__((noinline)) void fn_00998855(X86 *RECOMP_CTX c) {
    wr32(0xad53f0u, (uint32_t)(c->r[0]));  /* 00998855 MOV dword ptr [0xad53f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099885a RET */
}
__attribute__((noinline)) void fn_00998860(X86 *RECOMP_CTX c) {
    {   /* 00998860 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998865u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x998860u; recomp_jump(c, 0x998865u); return;
}
__attribute__((noinline)) void fn_00998865(X86 *RECOMP_CTX c) {
    wr32(0xad5348u, (uint32_t)(c->r[0]));  /* 00998865 MOV dword ptr [0xad5348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099886a RET */
}
__attribute__((noinline)) void fn_00998870(X86 *RECOMP_CTX c) {
    {   /* 00998870 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x998875u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x998870u; recomp_jump(c, 0x998875u); return;
}
__attribute__((noinline)) void fn_00998875(X86 *RECOMP_CTX c) {
    wr32(0xad5234u, (uint32_t)(c->r[0]));  /* 00998875 MOV dword ptr [0xad5234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099887a RET */
}
__attribute__((noinline)) void fn_00998880(X86 *RECOMP_CTX c) {
    {   /* 00998880 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998885u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x998880u; recomp_jump(c, 0x998885u); return;
}
__attribute__((noinline)) void fn_00998885(X86 *RECOMP_CTX c) {
    wr32(0xad53d8u, (uint32_t)(c->r[0]));  /* 00998885 MOV dword ptr [0xad53d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099888a RET */
}
__attribute__((noinline)) void fn_00998890(X86 *RECOMP_CTX c) {
    {   /* 00998890 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x998895u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x998890u; recomp_jump(c, 0x998895u); return;
}
__attribute__((noinline)) void fn_00998895(X86 *RECOMP_CTX c) {
    wr32(0xad5224u, (uint32_t)(c->r[0]));  /* 00998895 MOV dword ptr [0xad5224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099889a RET */
}
__attribute__((noinline)) void fn_009988a0(X86 *RECOMP_CTX c) {
    {   /* 009988a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9988a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9988a0u; recomp_jump(c, 0x9988a5u); return;
}
__attribute__((noinline)) void fn_009988a5(X86 *RECOMP_CTX c) {
    wr32(0xad528cu, (uint32_t)(c->r[0]));  /* 009988a5 MOV dword ptr [0xad528c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009988aa RET */
}
__attribute__((noinline)) void fn_009988b0(X86 *RECOMP_CTX c) {
    {   /* 009988b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9988b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9988b0u; recomp_jump(c, 0x9988b5u); return;
}
__attribute__((noinline)) void fn_009988b5(X86 *RECOMP_CTX c) {
    wr32(0xad52d0u, (uint32_t)(c->r[0]));  /* 009988b5 MOV dword ptr [0xad52d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009988ba RET */
}
__attribute__((noinline)) void fn_009988c0(X86 *RECOMP_CTX c) {
    {   /* 009988c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9988c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9988c0u; recomp_jump(c, 0x9988c5u); return;
}
__attribute__((noinline)) void fn_009988c5(X86 *RECOMP_CTX c) {
    wr32(0xad52ccu, (uint32_t)(c->r[0]));  /* 009988c5 MOV dword ptr [0xad52cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009988ca RET */
}
__attribute__((noinline)) void fn_009988d0(X86 *RECOMP_CTX c) {
    {   /* 009988d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9988d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9988d0u; recomp_jump(c, 0x9988d5u); return;
}
__attribute__((noinline)) void fn_009988d5(X86 *RECOMP_CTX c) {
    wr32(0xad5344u, (uint32_t)(c->r[0]));  /* 009988d5 MOV dword ptr [0xad5344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009988da RET */
}
__attribute__((noinline)) void fn_009988e0(X86 *RECOMP_CTX c) {
    {   /* 009988e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9988e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9988e0u; recomp_jump(c, 0x9988e5u); return;
}
__attribute__((noinline)) void fn_009988e5(X86 *RECOMP_CTX c) {
    wr32(0xad52c8u, (uint32_t)(c->r[0]));  /* 009988e5 MOV dword ptr [0xad52c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009988ea RET */
}
__attribute__((noinline)) void fn_009988f0(X86 *RECOMP_CTX c) {
    {   /* 009988f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9988f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9988f0u; recomp_jump(c, 0x9988f5u); return;
}
__attribute__((noinline)) void fn_009988f5(X86 *RECOMP_CTX c) {
    wr32(0xad523cu, (uint32_t)(c->r[0]));  /* 009988f5 MOV dword ptr [0xad523c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009988fa RET */
}
__attribute__((noinline)) void fn_00998900(X86 *RECOMP_CTX c) {
    {   /* 00998900 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998905u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x998900u; recomp_jump(c, 0x998905u); return;
}
__attribute__((noinline)) void fn_00998905(X86 *RECOMP_CTX c) {
    wr32(0xad5358u, (uint32_t)(c->r[0]));  /* 00998905 MOV dword ptr [0xad5358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099890a RET */
}
__attribute__((noinline)) void fn_00998910(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5398u;  /* 00998910 MOV ECX,0xad5398 */
    c->eip = 0x998915u; recomp_jump(c, 0x6f0c20u); return;  /* 00998915 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00998920(X86 *RECOMP_CTX c) {
    {   /* 00998920 PUSH 0x9dd9f0 */
        uint32_t v_ = 0x9dd9f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998925 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99892au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998925u; recomp_jump(c, 0x99892au); return;
}
__attribute__((noinline)) void fn_0099892a(X86 *RECOMP_CTX c) {
    {   /* 0099892a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099892b RET */
}
__attribute__((noinline)) void fn_00998930(X86 *RECOMP_CTX c) {
    {   /* 00998930 PUSH 0x9dda20 */
        uint32_t v_ = 0x9dda20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998935 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99893au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998935u; recomp_jump(c, 0x99893au); return;
}
__attribute__((noinline)) void fn_0099893a(X86 *RECOMP_CTX c) {
    {   /* 0099893a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099893b RET */
}
__attribute__((noinline)) void fn_00998940(X86 *RECOMP_CTX c) {
    {   /* 00998940 PUSH 0x9dda50 */
        uint32_t v_ = 0x9dda50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998945 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99894au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998945u; recomp_jump(c, 0x99894au); return;
}
__attribute__((noinline)) void fn_0099894a(X86 *RECOMP_CTX c) {
    {   /* 0099894a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099894b RET */
}
__attribute__((noinline)) void fn_00998950(X86 *RECOMP_CTX c) {
    {   /* 00998950 PUSH 0x9dda80 */
        uint32_t v_ = 0x9dda80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998955 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99895au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998955u; recomp_jump(c, 0x99895au); return;
}
__attribute__((noinline)) void fn_0099895a(X86 *RECOMP_CTX c) {
    {   /* 0099895a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099895b RET */
}
__attribute__((noinline)) void fn_00998960(X86 *RECOMP_CTX c) {
    {   /* 00998960 PUSH 0x9ddab0 */
        uint32_t v_ = 0x9ddab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998965 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99896au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998965u; recomp_jump(c, 0x99896au); return;
}
__attribute__((noinline)) void fn_0099896a(X86 *RECOMP_CTX c) {
    {   /* 0099896a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099896b RET */
}
__attribute__((noinline)) void fn_00998970(X86 *RECOMP_CTX c) {
    {   /* 00998970 PUSH 0x9ddae0 */
        uint32_t v_ = 0x9ddae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998975 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99897au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998975u; recomp_jump(c, 0x99897au); return;
}
__attribute__((noinline)) void fn_0099897a(X86 *RECOMP_CTX c) {
    {   /* 0099897a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099897b RET */
}
__attribute__((noinline)) void fn_00998980(X86 *RECOMP_CTX c) {
    {   /* 00998980 PUSH 0x9ddb10 */
        uint32_t v_ = 0x9ddb10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998985 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99898au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998985u; recomp_jump(c, 0x99898au); return;
}
__attribute__((noinline)) void fn_0099898a(X86 *RECOMP_CTX c) {
    {   /* 0099898a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099898b RET */
}
__attribute__((noinline)) void fn_00998990(X86 *RECOMP_CTX c) {
    {   /* 00998990 PUSH 0x9ddb40 */
        uint32_t v_ = 0x9ddb40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998995 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99899au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998995u; recomp_jump(c, 0x99899au); return;
}
__attribute__((noinline)) void fn_0099899a(X86 *RECOMP_CTX c) {
    {   /* 0099899a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099899b RET */
}
__attribute__((noinline)) void fn_009989a0(X86 *RECOMP_CTX c) {
    {   /* 009989a0 PUSH 0x9ddb70 */
        uint32_t v_ = 0x9ddb70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009989a5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9989aau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9989a5u; recomp_jump(c, 0x9989aau); return;
}
__attribute__((noinline)) void fn_009989aa(X86 *RECOMP_CTX c) {
    {   /* 009989aa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009989ab RET */
}
__attribute__((noinline)) void fn_009989b0(X86 *RECOMP_CTX c) {
    {   /* 009989b0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009989b5 PUSH 0x9ed200 */
        uint32_t v_ = 0x9ed200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5260u;  /* 009989ba MOV ECX,0xad5260 */
    {   /* 009989bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9989c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9989bfu; recomp_jump(c, 0x9989c4u); return;
}
__attribute__((noinline)) void fn_009989c4(X86 *RECOMP_CTX c) {
    {   /* 009989c4 PUSH 0x9ddbd0 */
        uint32_t v_ = 0x9ddbd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009989c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9989ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9989c9u; recomp_jump(c, 0x9989ceu); return;
}
__attribute__((noinline)) void fn_009989ce(X86 *RECOMP_CTX c) {
    {   /* 009989ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009989cf RET */
}
__attribute__((noinline)) void fn_009989d0(X86 *RECOMP_CTX c) {
    {   /* 009989d0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009989d5 PUSH 0x9ed214 */
        uint32_t v_ = 0x9ed214u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad51ecu;  /* 009989da MOV ECX,0xad51ec */
    {   /* 009989df CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9989e4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9989dfu; recomp_jump(c, 0x9989e4u); return;
}
__attribute__((noinline)) void fn_009989e4(X86 *RECOMP_CTX c) {
    {   /* 009989e4 PUSH 0x9ddbe0 */
        uint32_t v_ = 0x9ddbe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009989e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9989eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9989e9u; recomp_jump(c, 0x9989eeu); return;
}
__attribute__((noinline)) void fn_009989ee(X86 *RECOMP_CTX c) {
    {   /* 009989ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009989ef RET */
}
__attribute__((noinline)) void fn_009989f0(X86 *RECOMP_CTX c) {
    {   /* 009989f0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009989f5 PUSH 0x9ed228 */
        uint32_t v_ = 0x9ed228u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5308u;  /* 009989fa MOV ECX,0xad5308 */
    {   /* 009989ff CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998a04u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9989ffu; recomp_jump(c, 0x998a04u); return;
}
__attribute__((noinline)) void fn_00998a04(X86 *RECOMP_CTX c) {
    {   /* 00998a04 PUSH 0x9ddbf0 */
        uint32_t v_ = 0x9ddbf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998a0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998a09u; recomp_jump(c, 0x998a0eu); return;
}
__attribute__((noinline)) void fn_00998a0e(X86 *RECOMP_CTX c) {
    {   /* 00998a0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998a0f RET */
}
__attribute__((noinline)) void fn_00998a10(X86 *RECOMP_CTX c) {
    {   /* 00998a10 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a15 PUSH 0x9ed23c */
        uint32_t v_ = 0x9ed23cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5228u;  /* 00998a1a MOV ECX,0xad5228 */
    {   /* 00998a1f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998a24u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998a1fu; recomp_jump(c, 0x998a24u); return;
}
__attribute__((noinline)) void fn_00998a24(X86 *RECOMP_CTX c) {
    {   /* 00998a24 PUSH 0x9ddc00 */
        uint32_t v_ = 0x9ddc00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998a2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998a29u; recomp_jump(c, 0x998a2eu); return;
}
__attribute__((noinline)) void fn_00998a2e(X86 *RECOMP_CTX c) {
    {   /* 00998a2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998a2f RET */
}
__attribute__((noinline)) void fn_00998a30(X86 *RECOMP_CTX c) {
    {   /* 00998a30 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a35 PUSH 0x9ed250 */
        uint32_t v_ = 0x9ed250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5298u;  /* 00998a3a MOV ECX,0xad5298 */
    {   /* 00998a3f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998a44u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998a3fu; recomp_jump(c, 0x998a44u); return;
}
__attribute__((noinline)) void fn_00998a44(X86 *RECOMP_CTX c) {
    {   /* 00998a44 PUSH 0x9ddc10 */
        uint32_t v_ = 0x9ddc10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998a4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998a49u; recomp_jump(c, 0x998a4eu); return;
}
__attribute__((noinline)) void fn_00998a4e(X86 *RECOMP_CTX c) {
    {   /* 00998a4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998a4f RET */
}
__attribute__((noinline)) void fn_00998a50(X86 *RECOMP_CTX c) {
    {   /* 00998a50 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a55 PUSH 0x9ed264 */
        uint32_t v_ = 0x9ed264u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5390u;  /* 00998a5a MOV ECX,0xad5390 */
    {   /* 00998a5f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998a64u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998a5fu; recomp_jump(c, 0x998a64u); return;
}
__attribute__((noinline)) void fn_00998a64(X86 *RECOMP_CTX c) {
    {   /* 00998a64 PUSH 0x9ddc20 */
        uint32_t v_ = 0x9ddc20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998a6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998a69u; recomp_jump(c, 0x998a6eu); return;
}
__attribute__((noinline)) void fn_00998a6e(X86 *RECOMP_CTX c) {
    {   /* 00998a6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998a6f RET */
}
__attribute__((noinline)) void fn_00998a70(X86 *RECOMP_CTX c) {
    {   /* 00998a70 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a75 PUSH 0x9ed278 */
        uint32_t v_ = 0x9ed278u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad533cu;  /* 00998a7a MOV ECX,0xad533c */
    {   /* 00998a7f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998a84u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998a7fu; recomp_jump(c, 0x998a84u); return;
}
__attribute__((noinline)) void fn_00998a84(X86 *RECOMP_CTX c) {
    {   /* 00998a84 PUSH 0x9ddc30 */
        uint32_t v_ = 0x9ddc30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998a8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998a89u; recomp_jump(c, 0x998a8eu); return;
}
__attribute__((noinline)) void fn_00998a8e(X86 *RECOMP_CTX c) {
    {   /* 00998a8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998a8f RET */
}
__attribute__((noinline)) void fn_00998a90(X86 *RECOMP_CTX c) {
    {   /* 00998a90 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998a95 PUSH 0x9ed28c */
        uint32_t v_ = 0x9ed28cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53b4u;  /* 00998a9a MOV ECX,0xad53b4 */
    {   /* 00998a9f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998aa4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998a9fu; recomp_jump(c, 0x998aa4u); return;
}
__attribute__((noinline)) void fn_00998aa4(X86 *RECOMP_CTX c) {
    {   /* 00998aa4 PUSH 0x9ddc40 */
        uint32_t v_ = 0x9ddc40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998aa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998aaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998aa9u; recomp_jump(c, 0x998aaeu); return;
}
__attribute__((noinline)) void fn_00998aae(X86 *RECOMP_CTX c) {
    {   /* 00998aae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998aaf RET */
}
__attribute__((noinline)) void fn_00998ab0(X86 *RECOMP_CTX c) {
    {   /* 00998ab0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ab5 PUSH 0x9ed2a0 */
        uint32_t v_ = 0x9ed2a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52c0u;  /* 00998aba MOV ECX,0xad52c0 */
    {   /* 00998abf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ac4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998abfu; recomp_jump(c, 0x998ac4u); return;
}
__attribute__((noinline)) void fn_00998ac4(X86 *RECOMP_CTX c) {
    {   /* 00998ac4 PUSH 0x9ddc50 */
        uint32_t v_ = 0x9ddc50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ac9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998aceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ac9u; recomp_jump(c, 0x998aceu); return;
}
__attribute__((noinline)) void fn_00998ace(X86 *RECOMP_CTX c) {
    {   /* 00998ace POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998acf RET */
}
__attribute__((noinline)) void fn_00998ad0(X86 *RECOMP_CTX c) {
    {   /* 00998ad0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ad5 PUSH 0x9ed2b4 */
        uint32_t v_ = 0x9ed2b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5370u;  /* 00998ada MOV ECX,0xad5370 */
    {   /* 00998adf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ae4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998adfu; recomp_jump(c, 0x998ae4u); return;
}
__attribute__((noinline)) void fn_00998ae4(X86 *RECOMP_CTX c) {
    {   /* 00998ae4 PUSH 0x9ddc60 */
        uint32_t v_ = 0x9ddc60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ae9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998aeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ae9u; recomp_jump(c, 0x998aeeu); return;
}
__attribute__((noinline)) void fn_00998aee(X86 *RECOMP_CTX c) {
    {   /* 00998aee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998aef RET */
}
__attribute__((noinline)) void fn_00998af0(X86 *RECOMP_CTX c) {
    {   /* 00998af0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998af5 PUSH 0x9ed2c8 */
        uint32_t v_ = 0x9ed2c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad531cu;  /* 00998afa MOV ECX,0xad531c */
    {   /* 00998aff CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998b04u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998affu; recomp_jump(c, 0x998b04u); return;
}
__attribute__((noinline)) void fn_00998b04(X86 *RECOMP_CTX c) {
    {   /* 00998b04 PUSH 0x9ddc70 */
        uint32_t v_ = 0x9ddc70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998b0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998b09u; recomp_jump(c, 0x998b0eu); return;
}
__attribute__((noinline)) void fn_00998b0e(X86 *RECOMP_CTX c) {
    {   /* 00998b0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998b0f RET */
}
__attribute__((noinline)) void fn_00998b10(X86 *RECOMP_CTX c) {
    {   /* 00998b10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b12 PUSH 0x9ed2e0 */
        uint32_t v_ = 0x9ed2e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5214u;  /* 00998b17 MOV ECX,0xad5214 */
    {   /* 00998b1c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998b21u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998b1cu; recomp_jump(c, 0x998b21u); return;
}
__attribute__((noinline)) void fn_00998b21(X86 *RECOMP_CTX c) {
    {   /* 00998b21 PUSH 0x9ddc80 */
        uint32_t v_ = 0x9ddc80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998b2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998b26u; recomp_jump(c, 0x998b2bu); return;
}
__attribute__((noinline)) void fn_00998b2b(X86 *RECOMP_CTX c) {
    {   /* 00998b2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998b2c RET */
}
__attribute__((noinline)) void fn_00998b30(X86 *RECOMP_CTX c) {
    {   /* 00998b30 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b35 PUSH 0x9ed300 */
        uint32_t v_ = 0x9ed300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52b4u;  /* 00998b3a MOV ECX,0xad52b4 */
    {   /* 00998b3f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998b44u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998b3fu; recomp_jump(c, 0x998b44u); return;
}
__attribute__((noinline)) void fn_00998b44(X86 *RECOMP_CTX c) {
    {   /* 00998b44 PUSH 0x9ddc90 */
        uint32_t v_ = 0x9ddc90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998b4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998b49u; recomp_jump(c, 0x998b4eu); return;
}
__attribute__((noinline)) void fn_00998b4e(X86 *RECOMP_CTX c) {
    {   /* 00998b4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998b4f RET */
}
__attribute__((noinline)) void fn_00998b50(X86 *RECOMP_CTX c) {
    {   /* 00998b50 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b55 PUSH 0x9ed318 */
        uint32_t v_ = 0x9ed318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5290u;  /* 00998b5a MOV ECX,0xad5290 */
    {   /* 00998b5f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998b64u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998b5fu; recomp_jump(c, 0x998b64u); return;
}
__attribute__((noinline)) void fn_00998b64(X86 *RECOMP_CTX c) {
    {   /* 00998b64 PUSH 0x9ddca0 */
        uint32_t v_ = 0x9ddca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998b6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998b69u; recomp_jump(c, 0x998b6eu); return;
}
__attribute__((noinline)) void fn_00998b6e(X86 *RECOMP_CTX c) {
    {   /* 00998b6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998b6f RET */
}
__attribute__((noinline)) void fn_00998b70(X86 *RECOMP_CTX c) {
    {   /* 00998b70 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b75 PUSH 0x9ed330 */
        uint32_t v_ = 0x9ed330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5258u;  /* 00998b7a MOV ECX,0xad5258 */
    {   /* 00998b7f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998b84u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998b7fu; recomp_jump(c, 0x998b84u); return;
}
__attribute__((noinline)) void fn_00998b84(X86 *RECOMP_CTX c) {
    {   /* 00998b84 PUSH 0x9ddcb0 */
        uint32_t v_ = 0x9ddcb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998b8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998b89u; recomp_jump(c, 0x998b8eu); return;
}
__attribute__((noinline)) void fn_00998b8e(X86 *RECOMP_CTX c) {
    {   /* 00998b8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998b8f RET */
}
__attribute__((noinline)) void fn_00998b90(X86 *RECOMP_CTX c) {
    {   /* 00998b90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998b92 PUSH 0x9ed348 */
        uint32_t v_ = 0x9ed348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5250u;  /* 00998b97 MOV ECX,0xad5250 */
    {   /* 00998b9c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ba1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998b9cu; recomp_jump(c, 0x998ba1u); return;
}
__attribute__((noinline)) void fn_00998ba1(X86 *RECOMP_CTX c) {
    {   /* 00998ba1 PUSH 0x9ddcc0 */
        uint32_t v_ = 0x9ddcc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ba6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998babu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ba6u; recomp_jump(c, 0x998babu); return;
}
__attribute__((noinline)) void fn_00998bab(X86 *RECOMP_CTX c) {
    {   /* 00998bab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998bac RET */
}
__attribute__((noinline)) void fn_00998bb0(X86 *RECOMP_CTX c) {
    {   /* 00998bb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998bb2 PUSH 0x9ed360 */
        uint32_t v_ = 0x9ed360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53c4u;  /* 00998bb7 MOV ECX,0xad53c4 */
    {   /* 00998bbc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998bc1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998bbcu; recomp_jump(c, 0x998bc1u); return;
}
__attribute__((noinline)) void fn_00998bc1(X86 *RECOMP_CTX c) {
    {   /* 00998bc1 PUSH 0x9ddcd0 */
        uint32_t v_ = 0x9ddcd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998bc6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998bcbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998bc6u; recomp_jump(c, 0x998bcbu); return;
}
__attribute__((noinline)) void fn_00998bcb(X86 *RECOMP_CTX c) {
    {   /* 00998bcb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998bcc RET */
}
__attribute__((noinline)) void fn_00998bd0(X86 *RECOMP_CTX c) {
    {   /* 00998bd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998bd2 PUSH 0x9ed374 */
        uint32_t v_ = 0x9ed374u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52e8u;  /* 00998bd7 MOV ECX,0xad52e8 */
    {   /* 00998bdc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998be1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998bdcu; recomp_jump(c, 0x998be1u); return;
}
__attribute__((noinline)) void fn_00998be1(X86 *RECOMP_CTX c) {
    {   /* 00998be1 PUSH 0x9ddce0 */
        uint32_t v_ = 0x9ddce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998be6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998bebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998be6u; recomp_jump(c, 0x998bebu); return;
}
__attribute__((noinline)) void fn_00998beb(X86 *RECOMP_CTX c) {
    {   /* 00998beb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998bec RET */
}
__attribute__((noinline)) void fn_00998bf0(X86 *RECOMP_CTX c) {
    {   /* 00998bf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998bf2 PUSH 0x9ed398 */
        uint32_t v_ = 0x9ed398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5300u;  /* 00998bf7 MOV ECX,0xad5300 */
    {   /* 00998bfc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998c01u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998bfcu; recomp_jump(c, 0x998c01u); return;
}
__attribute__((noinline)) void fn_00998c01(X86 *RECOMP_CTX c) {
    {   /* 00998c01 PUSH 0x9ddcf0 */
        uint32_t v_ = 0x9ddcf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998c0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998c06u; recomp_jump(c, 0x998c0bu); return;
}
__attribute__((noinline)) void fn_00998c0b(X86 *RECOMP_CTX c) {
    {   /* 00998c0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998c0c RET */
}
__attribute__((noinline)) void fn_00998c10(X86 *RECOMP_CTX c) {
    {   /* 00998c10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c12 PUSH 0x9ed3b4 */
        uint32_t v_ = 0x9ed3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad539cu;  /* 00998c17 MOV ECX,0xad539c */
    {   /* 00998c1c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998c21u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998c1cu; recomp_jump(c, 0x998c21u); return;
}
__attribute__((noinline)) void fn_00998c21(X86 *RECOMP_CTX c) {
    {   /* 00998c21 PUSH 0x9ddd00 */
        uint32_t v_ = 0x9ddd00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998c2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998c26u; recomp_jump(c, 0x998c2bu); return;
}
__attribute__((noinline)) void fn_00998c2b(X86 *RECOMP_CTX c) {
    {   /* 00998c2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998c2c RET */
}
__attribute__((noinline)) void fn_00998c30(X86 *RECOMP_CTX c) {
    {   /* 00998c30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c32 PUSH 0x9ed3d4 */
        uint32_t v_ = 0x9ed3d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5278u;  /* 00998c37 MOV ECX,0xad5278 */
    {   /* 00998c3c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998c41u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998c3cu; recomp_jump(c, 0x998c41u); return;
}
__attribute__((noinline)) void fn_00998c41(X86 *RECOMP_CTX c) {
    {   /* 00998c41 PUSH 0x9ddd10 */
        uint32_t v_ = 0x9ddd10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998c4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998c46u; recomp_jump(c, 0x998c4bu); return;
}
__attribute__((noinline)) void fn_00998c4b(X86 *RECOMP_CTX c) {
    {   /* 00998c4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998c4c RET */
}
__attribute__((noinline)) void fn_00998c50(X86 *RECOMP_CTX c) {
    {   /* 00998c50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c52 PUSH 0x9ed3f4 */
        uint32_t v_ = 0x9ed3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52f0u;  /* 00998c57 MOV ECX,0xad52f0 */
    {   /* 00998c5c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998c61u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998c5cu; recomp_jump(c, 0x998c61u); return;
}
__attribute__((noinline)) void fn_00998c61(X86 *RECOMP_CTX c) {
    {   /* 00998c61 PUSH 0x9ddd20 */
        uint32_t v_ = 0x9ddd20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998c6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998c66u; recomp_jump(c, 0x998c6bu); return;
}
__attribute__((noinline)) void fn_00998c6b(X86 *RECOMP_CTX c) {
    {   /* 00998c6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998c6c RET */
}
__attribute__((noinline)) void fn_00998c70(X86 *RECOMP_CTX c) {
    {   /* 00998c70 PUSH 0x9ed42c */
        uint32_t v_ = 0x9ed42cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c75 PUSH 0x9ed41c */
        uint32_t v_ = 0x9ed41cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53acu;  /* 00998c7a MOV ECX,0xad53ac */
    {   /* 00998c7f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998c84u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998c7fu; recomp_jump(c, 0x998c84u); return;
}
__attribute__((noinline)) void fn_00998c84(X86 *RECOMP_CTX c) {
    {   /* 00998c84 PUSH 0x9ddd30 */
        uint32_t v_ = 0x9ddd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998c8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998c89u; recomp_jump(c, 0x998c8eu); return;
}
__attribute__((noinline)) void fn_00998c8e(X86 *RECOMP_CTX c) {
    {   /* 00998c8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998c8f RET */
}
__attribute__((noinline)) void fn_00998c90(X86 *RECOMP_CTX c) {
    {   /* 00998c90 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998c92 PUSH 0x9ed440 */
        uint32_t v_ = 0x9ed440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad535cu;  /* 00998c97 MOV ECX,0xad535c */
    {   /* 00998c9c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ca1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998c9cu; recomp_jump(c, 0x998ca1u); return;
}
__attribute__((noinline)) void fn_00998ca1(X86 *RECOMP_CTX c) {
    {   /* 00998ca1 PUSH 0x9ddd40 */
        uint32_t v_ = 0x9ddd40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ca6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998cabu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ca6u; recomp_jump(c, 0x998cabu); return;
}
__attribute__((noinline)) void fn_00998cab(X86 *RECOMP_CTX c) {
    {   /* 00998cab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998cac RET */
}
__attribute__((noinline)) void fn_00998cb0(X86 *RECOMP_CTX c) {
    {   /* 00998cb0 PUSH 0x9ed46c */
        uint32_t v_ = 0x9ed46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998cb5 PUSH 0x9ed450 */
        uint32_t v_ = 0x9ed450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5314u;  /* 00998cba MOV ECX,0xad5314 */
    {   /* 00998cbf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998cc4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998cbfu; recomp_jump(c, 0x998cc4u); return;
}
__attribute__((noinline)) void fn_00998cc4(X86 *RECOMP_CTX c) {
    {   /* 00998cc4 PUSH 0x9ddd50 */
        uint32_t v_ = 0x9ddd50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998cc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998cceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998cc9u; recomp_jump(c, 0x998cceu); return;
}
__attribute__((noinline)) void fn_00998cce(X86 *RECOMP_CTX c) {
    {   /* 00998cce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998ccf RET */
}
__attribute__((noinline)) void fn_00998cd0(X86 *RECOMP_CTX c) {
    {   /* 00998cd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998cd2 PUSH 0x9ed47c */
        uint32_t v_ = 0x9ed47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5350u;  /* 00998cd7 MOV ECX,0xad5350 */
    {   /* 00998cdc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ce1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998cdcu; recomp_jump(c, 0x998ce1u); return;
}
__attribute__((noinline)) void fn_00998ce1(X86 *RECOMP_CTX c) {
    {   /* 00998ce1 PUSH 0x9ddd60 */
        uint32_t v_ = 0x9ddd60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ce6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998cebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ce6u; recomp_jump(c, 0x998cebu); return;
}
__attribute__((noinline)) void fn_00998ceb(X86 *RECOMP_CTX c) {
    {   /* 00998ceb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998cec RET */
}
__attribute__((noinline)) void fn_00998cf0(X86 *RECOMP_CTX c) {
    {   /* 00998cf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998cf2 PUSH 0x9ed490 */
        uint32_t v_ = 0x9ed490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5284u;  /* 00998cf7 MOV ECX,0xad5284 */
    {   /* 00998cfc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998d01u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998cfcu; recomp_jump(c, 0x998d01u); return;
}
__attribute__((noinline)) void fn_00998d01(X86 *RECOMP_CTX c) {
    {   /* 00998d01 PUSH 0x9ddd70 */
        uint32_t v_ = 0x9ddd70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998d0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998d06u; recomp_jump(c, 0x998d0bu); return;
}
__attribute__((noinline)) void fn_00998d0b(X86 *RECOMP_CTX c) {
    {   /* 00998d0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998d0c RET */
}
__attribute__((noinline)) void fn_00998d10(X86 *RECOMP_CTX c) {
    {   /* 00998d10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d12 PUSH 0x9ed4ac */
        uint32_t v_ = 0x9ed4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53f4u;  /* 00998d17 MOV ECX,0xad53f4 */
    {   /* 00998d1c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998d21u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998d1cu; recomp_jump(c, 0x998d21u); return;
}
__attribute__((noinline)) void fn_00998d21(X86 *RECOMP_CTX c) {
    {   /* 00998d21 PUSH 0x9ddd80 */
        uint32_t v_ = 0x9ddd80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998d2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998d26u; recomp_jump(c, 0x998d2bu); return;
}
__attribute__((noinline)) void fn_00998d2b(X86 *RECOMP_CTX c) {
    {   /* 00998d2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998d2c RET */
}
__attribute__((noinline)) void fn_00998d30(X86 *RECOMP_CTX c) {
    {   /* 00998d30 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d32 PUSH 0x9ed4c8 */
        uint32_t v_ = 0x9ed4c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5208u;  /* 00998d37 MOV ECX,0xad5208 */
    {   /* 00998d3c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998d41u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998d3cu; recomp_jump(c, 0x998d41u); return;
}
__attribute__((noinline)) void fn_00998d41(X86 *RECOMP_CTX c) {
    {   /* 00998d41 PUSH 0x9ddd90 */
        uint32_t v_ = 0x9ddd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998d4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998d46u; recomp_jump(c, 0x998d4bu); return;
}
__attribute__((noinline)) void fn_00998d4b(X86 *RECOMP_CTX c) {
    {   /* 00998d4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998d4c RET */
}
__attribute__((noinline)) void fn_00998d50(X86 *RECOMP_CTX c) {
    {   /* 00998d50 PUSH 0xbe800000 */
        uint32_t v_ = 0xbe800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d55 PUSH 0x9ed4dc */
        uint32_t v_ = 0x9ed4dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53a4u;  /* 00998d5a MOV ECX,0xad53a4 */
    {   /* 00998d5f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998d64u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998d5fu; recomp_jump(c, 0x998d64u); return;
}
__attribute__((noinline)) void fn_00998d64(X86 *RECOMP_CTX c) {
    {   /* 00998d64 PUSH 0x9ddda0 */
        uint32_t v_ = 0x9ddda0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998d6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998d69u; recomp_jump(c, 0x998d6eu); return;
}
__attribute__((noinline)) void fn_00998d6e(X86 *RECOMP_CTX c) {
    {   /* 00998d6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998d6f RET */
}
__attribute__((noinline)) void fn_00998d70(X86 *RECOMP_CTX c) {
    {   /* 00998d70 PUSH 0xbf400000 */
        uint32_t v_ = 0xbf400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d75 PUSH 0x9ed500 */
        uint32_t v_ = 0x9ed500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5364u;  /* 00998d7a MOV ECX,0xad5364 */
    {   /* 00998d7f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998d84u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998d7fu; recomp_jump(c, 0x998d84u); return;
}
__attribute__((noinline)) void fn_00998d84(X86 *RECOMP_CTX c) {
    {   /* 00998d84 PUSH 0x9dddb0 */
        uint32_t v_ = 0x9dddb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998d8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998d89u; recomp_jump(c, 0x998d8eu); return;
}
__attribute__((noinline)) void fn_00998d8e(X86 *RECOMP_CTX c) {
    {   /* 00998d8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998d8f RET */
}
__attribute__((noinline)) void fn_00998d90(X86 *RECOMP_CTX c) {
    {   /* 00998d90 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998d95 PUSH 0x9ed520 */
        uint32_t v_ = 0x9ed520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5388u;  /* 00998d9a MOV ECX,0xad5388 */
    {   /* 00998d9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998da4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998d9fu; recomp_jump(c, 0x998da4u); return;
}
__attribute__((noinline)) void fn_00998da4(X86 *RECOMP_CTX c) {
    {   /* 00998da4 PUSH 0x9dddc0 */
        uint32_t v_ = 0x9dddc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998da9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998daeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998da9u; recomp_jump(c, 0x998daeu); return;
}
__attribute__((noinline)) void fn_00998dae(X86 *RECOMP_CTX c) {
    {   /* 00998dae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998daf RET */
}
__attribute__((noinline)) void fn_00998db0(X86 *RECOMP_CTX c) {
    {   /* 00998db0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998db5 PUSH 0x9ed53c */
        uint32_t v_ = 0x9ed53cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52a8u;  /* 00998dba MOV ECX,0xad52a8 */
    {   /* 00998dbf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998dc4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998dbfu; recomp_jump(c, 0x998dc4u); return;
}
__attribute__((noinline)) void fn_00998dc4(X86 *RECOMP_CTX c) {
    {   /* 00998dc4 PUSH 0x9dddd0 */
        uint32_t v_ = 0x9dddd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998dc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998dceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998dc9u; recomp_jump(c, 0x998dceu); return;
}
__attribute__((noinline)) void fn_00998dce(X86 *RECOMP_CTX c) {
    {   /* 00998dce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998dcf RET */
}
__attribute__((noinline)) void fn_00998dd0(X86 *RECOMP_CTX c) {
    {   /* 00998dd0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998dd5 PUSH 0x9ed560 */
        uint32_t v_ = 0x9ed560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53ccu;  /* 00998dda MOV ECX,0xad53cc */
    {   /* 00998ddf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998de4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998ddfu; recomp_jump(c, 0x998de4u); return;
}
__attribute__((noinline)) void fn_00998de4(X86 *RECOMP_CTX c) {
    {   /* 00998de4 PUSH 0x9ddde0 */
        uint32_t v_ = 0x9ddde0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998de9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998deeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998de9u; recomp_jump(c, 0x998deeu); return;
}
__attribute__((noinline)) void fn_00998dee(X86 *RECOMP_CTX c) {
    {   /* 00998dee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998def RET */
}
__attribute__((noinline)) void fn_00998df0(X86 *RECOMP_CTX c) {
    {   /* 00998df0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998df5 PUSH 0x9ed580 */
        uint32_t v_ = 0x9ed580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad532cu;  /* 00998dfa MOV ECX,0xad532c */
    {   /* 00998dff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998e04u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998dffu; recomp_jump(c, 0x998e04u); return;
}
__attribute__((noinline)) void fn_00998e04(X86 *RECOMP_CTX c) {
    {   /* 00998e04 PUSH 0x9dddf0 */
        uint32_t v_ = 0x9dddf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998e0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998e09u; recomp_jump(c, 0x998e0eu); return;
}
__attribute__((noinline)) void fn_00998e0e(X86 *RECOMP_CTX c) {
    {   /* 00998e0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998e0f RET */
}
__attribute__((noinline)) void fn_00998e10(X86 *RECOMP_CTX c) {
    {   /* 00998e10 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e15 PUSH 0x9ed5a0 */
        uint32_t v_ = 0x9ed5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5200u;  /* 00998e1a MOV ECX,0xad5200 */
    {   /* 00998e1f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998e24u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998e1fu; recomp_jump(c, 0x998e24u); return;
}
__attribute__((noinline)) void fn_00998e24(X86 *RECOMP_CTX c) {
    {   /* 00998e24 PUSH 0x9dde00 */
        uint32_t v_ = 0x9dde00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998e2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998e29u; recomp_jump(c, 0x998e2eu); return;
}
__attribute__((noinline)) void fn_00998e2e(X86 *RECOMP_CTX c) {
    {   /* 00998e2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998e2f RET */
}
__attribute__((noinline)) void fn_00998e30(X86 *RECOMP_CTX c) {
    {   /* 00998e30 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e35 PUSH 0x9ed5c0 */
        uint32_t v_ = 0x9ed5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5324u;  /* 00998e3a MOV ECX,0xad5324 */
    {   /* 00998e3f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998e44u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998e3fu; recomp_jump(c, 0x998e44u); return;
}
__attribute__((noinline)) void fn_00998e44(X86 *RECOMP_CTX c) {
    {   /* 00998e44 PUSH 0x9dde10 */
        uint32_t v_ = 0x9dde10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998e4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998e49u; recomp_jump(c, 0x998e4eu); return;
}
__attribute__((noinline)) void fn_00998e4e(X86 *RECOMP_CTX c) {
    {   /* 00998e4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998e4f RET */
}
__attribute__((noinline)) void fn_00998e50(X86 *RECOMP_CTX c) {
    {   /* 00998e50 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e55 PUSH 0x9ed5dc */
        uint32_t v_ = 0x9ed5dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5334u;  /* 00998e5a MOV ECX,0xad5334 */
    {   /* 00998e5f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998e64u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998e5fu; recomp_jump(c, 0x998e64u); return;
}
__attribute__((noinline)) void fn_00998e64(X86 *RECOMP_CTX c) {
    {   /* 00998e64 PUSH 0x9dde20 */
        uint32_t v_ = 0x9dde20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998e6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998e69u; recomp_jump(c, 0x998e6eu); return;
}
__attribute__((noinline)) void fn_00998e6e(X86 *RECOMP_CTX c) {
    {   /* 00998e6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998e6f RET */
}
__attribute__((noinline)) void fn_00998e70(X86 *RECOMP_CTX c) {
    {   /* 00998e70 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e75 PUSH 0x9ed5fc */
        uint32_t v_ = 0x9ed5fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad51f8u;  /* 00998e7a MOV ECX,0xad51f8 */
    {   /* 00998e7f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998e84u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998e7fu; recomp_jump(c, 0x998e84u); return;
}
__attribute__((noinline)) void fn_00998e84(X86 *RECOMP_CTX c) {
    {   /* 00998e84 PUSH 0x9dde30 */
        uint32_t v_ = 0x9dde30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998e8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998e89u; recomp_jump(c, 0x998e8eu); return;
}
__attribute__((noinline)) void fn_00998e8e(X86 *RECOMP_CTX c) {
    {   /* 00998e8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998e8f RET */
}
__attribute__((noinline)) void fn_00998e90(X86 *RECOMP_CTX c) {
    {   /* 00998e90 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998e95 PUSH 0x9ed620 */
        uint32_t v_ = 0x9ed620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5378u;  /* 00998e9a MOV ECX,0xad5378 */
    {   /* 00998e9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ea4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998e9fu; recomp_jump(c, 0x998ea4u); return;
}
__attribute__((noinline)) void fn_00998ea4(X86 *RECOMP_CTX c) {
    {   /* 00998ea4 PUSH 0x9dde40 */
        uint32_t v_ = 0x9dde40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ea9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998eaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ea9u; recomp_jump(c, 0x998eaeu); return;
}
__attribute__((noinline)) void fn_00998eae(X86 *RECOMP_CTX c) {
    {   /* 00998eae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998eaf RET */
}
__attribute__((noinline)) void fn_00998eb0(X86 *RECOMP_CTX c) {
    {   /* 00998eb0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998eb5 PUSH 0x9ed640 */
        uint32_t v_ = 0x9ed640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad51e0u;  /* 00998eba MOV ECX,0xad51e0 */
    {   /* 00998ebf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ec4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998ebfu; recomp_jump(c, 0x998ec4u); return;
}
__attribute__((noinline)) void fn_00998ec4(X86 *RECOMP_CTX c) {
    {   /* 00998ec4 PUSH 0x9dde50 */
        uint32_t v_ = 0x9dde50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ec9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998eceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ec9u; recomp_jump(c, 0x998eceu); return;
}
__attribute__((noinline)) void fn_00998ece(X86 *RECOMP_CTX c) {
    {   /* 00998ece POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998ecf RET */
}
__attribute__((noinline)) void fn_00998ed0(X86 *RECOMP_CTX c) {
    {   /* 00998ed0 PUSH 0x9ed690 */
        uint32_t v_ = 0x9ed690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ed5 PUSH 0x9ed664 */
        uint32_t v_ = 0x9ed664u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52f8u;  /* 00998eda MOV ECX,0xad52f8 */
    {   /* 00998edf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998ee4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998edfu; recomp_jump(c, 0x998ee4u); return;
}
__attribute__((noinline)) void fn_00998ee4(X86 *RECOMP_CTX c) {
    {   /* 00998ee4 PUSH 0x9dde60 */
        uint32_t v_ = 0x9dde60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ee9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998eeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998ee9u; recomp_jump(c, 0x998eeeu); return;
}
__attribute__((noinline)) void fn_00998eee(X86 *RECOMP_CTX c) {
    {   /* 00998eee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998eef RET */
}
__attribute__((noinline)) void fn_00998ef0(X86 *RECOMP_CTX c) {
    {   /* 00998ef0 PUSH 0x9ed6d8 */
        uint32_t v_ = 0x9ed6d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ef5 PUSH 0x9ed6a8 */
        uint32_t v_ = 0x9ed6a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53e0u;  /* 00998efa MOV ECX,0xad53e0 */
    {   /* 00998eff CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998f04u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998effu; recomp_jump(c, 0x998f04u); return;
}
__attribute__((noinline)) void fn_00998f04(X86 *RECOMP_CTX c) {
    {   /* 00998f04 PUSH 0x9dde70 */
        uint32_t v_ = 0x9dde70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998f0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998f09u; recomp_jump(c, 0x998f0eu); return;
}
__attribute__((noinline)) void fn_00998f0e(X86 *RECOMP_CTX c) {
    {   /* 00998f0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f0f RET */
}
__attribute__((noinline)) void fn_00998f10(X86 *RECOMP_CTX c) {
    {   /* 00998f10 PUSH 0x9ed738 */
        uint32_t v_ = 0x9ed738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f15 PUSH 0x9ed70c */
        uint32_t v_ = 0x9ed70cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52d4u;  /* 00998f1a MOV ECX,0xad52d4 */
    {   /* 00998f1f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998f24u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998f1fu; recomp_jump(c, 0x998f24u); return;
}
__attribute__((noinline)) void fn_00998f24(X86 *RECOMP_CTX c) {
    {   /* 00998f24 PUSH 0x9dde80 */
        uint32_t v_ = 0x9dde80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998f2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998f29u; recomp_jump(c, 0x998f2eu); return;
}
__attribute__((noinline)) void fn_00998f2e(X86 *RECOMP_CTX c) {
    {   /* 00998f2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f2f RET */
}
__attribute__((noinline)) void fn_00998f30(X86 *RECOMP_CTX c) {
    {   /* 00998f30 PUSH 0x9ed780 */
        uint32_t v_ = 0x9ed780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f35 PUSH 0x9ed750 */
        uint32_t v_ = 0x9ed750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53bcu;  /* 00998f3a MOV ECX,0xad53bc */
    {   /* 00998f3f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x998f44u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x998f3fu; recomp_jump(c, 0x998f44u); return;
}
__attribute__((noinline)) void fn_00998f44(X86 *RECOMP_CTX c) {
    {   /* 00998f44 PUSH 0x9dde90 */
        uint32_t v_ = 0x9dde90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998f4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998f49u; recomp_jump(c, 0x998f4eu); return;
}
__attribute__((noinline)) void fn_00998f4e(X86 *RECOMP_CTX c) {
    {   /* 00998f4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f4f RET */
}
__attribute__((noinline)) void fn_00998f50(X86 *RECOMP_CTX c) {
    {   /* 00998f50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f52 PUSH 0x9ed79c */
        uint32_t v_ = 0x9ed79cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5268u;  /* 00998f57 MOV ECX,0xad5268 */
    {   /* 00998f5c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998f61u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998f5cu; recomp_jump(c, 0x998f61u); return;
}
__attribute__((noinline)) void fn_00998f61(X86 *RECOMP_CTX c) {
    {   /* 00998f61 PUSH 0x9ddea0 */
        uint32_t v_ = 0x9ddea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998f6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998f66u; recomp_jump(c, 0x998f6bu); return;
}
__attribute__((noinline)) void fn_00998f6b(X86 *RECOMP_CTX c) {
    {   /* 00998f6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f6c RET */
}
__attribute__((noinline)) void fn_00998f70(X86 *RECOMP_CTX c) {
    {   /* 00998f70 PUSH 0x9ddba0 */
        uint32_t v_ = 0x9ddba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998f75 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998f7au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998f75u; recomp_jump(c, 0x998f7au); return;
}
__attribute__((noinline)) void fn_00998f7a(X86 *RECOMP_CTX c) {
    {   /* 00998f7a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f7b RET */
}
__attribute__((noinline)) void fn_00998f80(X86 *RECOMP_CTX c) {
    wr32(0xad52e0u, (uint32_t)(0x3fc90fdbu));  /* 00998f80 MOV dword ptr [0xad52e0],0x3fc90fdb */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f8a RET */
}
__attribute__((noinline)) void fn_00998f90(X86 *RECOMP_CTX c) {
    wr32(0xad5310u, (uint32_t)(0x3f490fdbu));  /* 00998f90 MOV dword ptr [0xad5310],0x3f490fdb */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998f9a RET */
}
__attribute__((noinline)) void fn_00998fa0(X86 *RECOMP_CTX c) {
    wr32(0xad5280u, (uint32_t)(0x40c90fdbu));  /* 00998fa0 MOV dword ptr [0xad5280],0x40c90fdb */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998faa RET */
}
__attribute__((noinline)) void fn_00998fb0(X86 *RECOMP_CTX c) {
    {   /* 00998fb0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998fb2 PUSH 0x9ed7c4 */
        uint32_t v_ = 0x9ed7c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5270u;  /* 00998fb7 MOV ECX,0xad5270 */
    {   /* 00998fbc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x998fc1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998fbcu; recomp_jump(c, 0x998fc1u); return;
}
__attribute__((noinline)) void fn_00998fc1(X86 *RECOMP_CTX c) {
    {   /* 00998fc1 PUSH 0x9ddeb0 */
        uint32_t v_ = 0x9ddeb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998fc6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998fcbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998fc6u; recomp_jump(c, 0x998fcbu); return;
}
__attribute__((noinline)) void fn_00998fcb(X86 *RECOMP_CTX c) {
    {   /* 00998fcb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998fcc RET */
}
__attribute__((noinline)) void fn_00998fd0(X86 *RECOMP_CTX c) {
    {   /* 00998fd0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998fd2 PUSH 0x9ed7d8 */
        uint32_t v_ = 0x9ed7d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5380u;  /* 00998fd7 MOV ECX,0xad5380 */
    {   /* 00998fdc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x998fe1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x998fdcu; recomp_jump(c, 0x998fe1u); return;
}
__attribute__((noinline)) void fn_00998fe1(X86 *RECOMP_CTX c) {
    {   /* 00998fe1 PUSH 0x9ddec0 */
        uint32_t v_ = 0x9ddec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998fe6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x998febu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x998fe6u; recomp_jump(c, 0x998febu); return;
}
__attribute__((noinline)) void fn_00998feb(X86 *RECOMP_CTX c) {
    {   /* 00998feb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00998fec RET */
}
__attribute__((noinline)) void fn_00998ff0(X86 *RECOMP_CTX c) {
    {   /* 00998ff0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00998ff2 PUSH 0x9ed7f4 */
        uint32_t v_ = 0x9ed7f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5244u;  /* 00998ff7 MOV ECX,0xad5244 */
    {   /* 00998ffc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999001u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x998ffcu; recomp_jump(c, 0x999001u); return;
}
__attribute__((noinline)) void fn_00999001(X86 *RECOMP_CTX c) {
    {   /* 00999001 PUSH 0x9dded0 */
        uint32_t v_ = 0x9dded0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999006 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99900bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999006u; recomp_jump(c, 0x99900bu); return;
}
__attribute__((noinline)) void fn_0099900b(X86 *RECOMP_CTX c) {
    {   /* 0099900b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099900c RET */
}
__attribute__((noinline)) void fn_00999010(X86 *RECOMP_CTX c) {
    {   /* 00999010 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999012 PUSH 0x9ed818 */
        uint32_t v_ = 0x9ed818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad53e8u;  /* 00999017 MOV ECX,0xad53e8 */
    {   /* 0099901c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999021u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99901cu; recomp_jump(c, 0x999021u); return;
}
__attribute__((noinline)) void fn_00999021(X86 *RECOMP_CTX c) {
    {   /* 00999021 PUSH 0x9ddee0 */
        uint32_t v_ = 0x9ddee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999026 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99902bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999026u; recomp_jump(c, 0x99902bu); return;
}
__attribute__((noinline)) void fn_0099902b(X86 *RECOMP_CTX c) {
    {   /* 0099902b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099902c RET */
}
__attribute__((noinline)) void fn_00999030(X86 *RECOMP_CTX c) {
    {   /* 00999030 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999035u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x999030u; recomp_jump(c, 0x999035u); return;
}
__attribute__((noinline)) void fn_00999035(X86 *RECOMP_CTX c) {
    wr32(0xad548cu, (uint32_t)(c->r[0]));  /* 00999035 MOV dword ptr [0xad548c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099903a RET */
}
__attribute__((noinline)) void fn_00999040(X86 *RECOMP_CTX c) {
    {   /* 00999040 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x999045u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x999040u; recomp_jump(c, 0x999045u); return;
}
__attribute__((noinline)) void fn_00999045(X86 *RECOMP_CTX c) {
    wr32(0xad5470u, (uint32_t)(c->r[0]));  /* 00999045 MOV dword ptr [0xad5470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099904a RET */
}
__attribute__((noinline)) void fn_00999050(X86 *RECOMP_CTX c) {
    {   /* 00999050 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999055u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x999050u; recomp_jump(c, 0x999055u); return;
}
__attribute__((noinline)) void fn_00999055(X86 *RECOMP_CTX c) {
    wr32(0xad5488u, (uint32_t)(c->r[0]));  /* 00999055 MOV dword ptr [0xad5488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099905a RET */
}
__attribute__((noinline)) void fn_00999060(X86 *RECOMP_CTX c) {
    {   /* 00999060 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x999065u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x999060u; recomp_jump(c, 0x999065u); return;
}
__attribute__((noinline)) void fn_00999065(X86 *RECOMP_CTX c) {
    wr32(0xad54f0u, (uint32_t)(c->r[0]));  /* 00999065 MOV dword ptr [0xad54f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099906a RET */
}
__attribute__((noinline)) void fn_00999070(X86 *RECOMP_CTX c) {
    {   /* 00999070 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999075u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x999070u; recomp_jump(c, 0x999075u); return;
}
__attribute__((noinline)) void fn_00999075(X86 *RECOMP_CTX c) {
    wr32(0xad54acu, (uint32_t)(c->r[0]));  /* 00999075 MOV dword ptr [0xad54ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099907a RET */
}
__attribute__((noinline)) void fn_00999080(X86 *RECOMP_CTX c) {
    {   /* 00999080 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999085u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x999080u; recomp_jump(c, 0x999085u); return;
}
__attribute__((noinline)) void fn_00999085(X86 *RECOMP_CTX c) {
    wr32(0xad5464u, (uint32_t)(c->r[0]));  /* 00999085 MOV dword ptr [0xad5464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099908a RET */
}
__attribute__((noinline)) void fn_00999090(X86 *RECOMP_CTX c) {
    {   /* 00999090 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x999095u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x999090u; recomp_jump(c, 0x999095u); return;
}
__attribute__((noinline)) void fn_00999095(X86 *RECOMP_CTX c) {
    wr32(0xad54fcu, (uint32_t)(c->r[0]));  /* 00999095 MOV dword ptr [0xad54fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099909a RET */
}
__attribute__((noinline)) void fn_009990a0(X86 *RECOMP_CTX c) {
    {   /* 009990a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9990a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9990a0u; recomp_jump(c, 0x9990a5u); return;
}
__attribute__((noinline)) void fn_009990a5(X86 *RECOMP_CTX c) {
    wr32(0xad5478u, (uint32_t)(c->r[0]));  /* 009990a5 MOV dword ptr [0xad5478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009990aa RET */
}
__attribute__((noinline)) void fn_009990b0(X86 *RECOMP_CTX c) {
    {   /* 009990b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9990b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9990b0u; recomp_jump(c, 0x9990b5u); return;
}
__attribute__((noinline)) void fn_009990b5(X86 *RECOMP_CTX c) {
    wr32(0xad5480u, (uint32_t)(c->r[0]));  /* 009990b5 MOV dword ptr [0xad5480],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009990ba RET */
}
__attribute__((noinline)) void fn_009990c0(X86 *RECOMP_CTX c) {
    {   /* 009990c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9990c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9990c0u; recomp_jump(c, 0x9990c5u); return;
}
__attribute__((noinline)) void fn_009990c5(X86 *RECOMP_CTX c) {
    wr32(0xad5500u, (uint32_t)(c->r[0]));  /* 009990c5 MOV dword ptr [0xad5500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009990ca RET */
}
__attribute__((noinline)) void fn_009990d0(X86 *RECOMP_CTX c) {
    {   /* 009990d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9990d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9990d0u; recomp_jump(c, 0x9990d5u); return;
}
__attribute__((noinline)) void fn_009990d5(X86 *RECOMP_CTX c) {
    wr32(0xad54e0u, (uint32_t)(c->r[0]));  /* 009990d5 MOV dword ptr [0xad54e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009990da RET */
}
__attribute__((noinline)) void fn_009990e0(X86 *RECOMP_CTX c) {
    {   /* 009990e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9990e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9990e0u; recomp_jump(c, 0x9990e5u); return;
}
__attribute__((noinline)) void fn_009990e5(X86 *RECOMP_CTX c) {
    wr32(0xad547cu, (uint32_t)(c->r[0]));  /* 009990e5 MOV dword ptr [0xad547c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009990ea RET */
}
__attribute__((noinline)) void fn_009990f0(X86 *RECOMP_CTX c) {
    {   /* 009990f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9990f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9990f0u; recomp_jump(c, 0x9990f5u); return;
}
__attribute__((noinline)) void fn_009990f5(X86 *RECOMP_CTX c) {
    wr32(0xad54f8u, (uint32_t)(c->r[0]));  /* 009990f5 MOV dword ptr [0xad54f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009990fa RET */
}
__attribute__((noinline)) void fn_00999100(X86 *RECOMP_CTX c) {
    {   /* 00999100 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x999105u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x999100u; recomp_jump(c, 0x999105u); return;
}
__attribute__((noinline)) void fn_00999105(X86 *RECOMP_CTX c) {
    wr32(0xad5474u, (uint32_t)(c->r[0]));  /* 00999105 MOV dword ptr [0xad5474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099910a RET */
}
__attribute__((noinline)) void fn_00999110(X86 *RECOMP_CTX c) {
    {   /* 00999110 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x999115u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x999110u; recomp_jump(c, 0x999115u); return;
}
__attribute__((noinline)) void fn_00999115(X86 *RECOMP_CTX c) {
    wr32(0xad5490u, (uint32_t)(c->r[0]));  /* 00999115 MOV dword ptr [0xad5490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099911a RET */
}
__attribute__((noinline)) void fn_00999120(X86 *RECOMP_CTX c) {
    {   /* 00999120 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999125u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x999120u; recomp_jump(c, 0x999125u); return;
}
__attribute__((noinline)) void fn_00999125(X86 *RECOMP_CTX c) {
    wr32(0xad54c0u, (uint32_t)(c->r[0]));  /* 00999125 MOV dword ptr [0xad54c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099912a RET */
}
__attribute__((noinline)) void fn_00999130(X86 *RECOMP_CTX c) {
    {   /* 00999130 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999135u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x999130u; recomp_jump(c, 0x999135u); return;
}
__attribute__((noinline)) void fn_00999135(X86 *RECOMP_CTX c) {
    wr32(0xad54bcu, (uint32_t)(c->r[0]));  /* 00999135 MOV dword ptr [0xad54bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099913a RET */
}
__attribute__((noinline)) void fn_00999140(X86 *RECOMP_CTX c) {
    {   /* 00999140 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x999145u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x999140u; recomp_jump(c, 0x999145u); return;
}
__attribute__((noinline)) void fn_00999145(X86 *RECOMP_CTX c) {
    wr32(0xad54dcu, (uint32_t)(c->r[0]));  /* 00999145 MOV dword ptr [0xad54dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099914a RET */
}
__attribute__((noinline)) void fn_00999150(X86 *RECOMP_CTX c) {
    {   /* 00999150 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x999155u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x999150u; recomp_jump(c, 0x999155u); return;
}
__attribute__((noinline)) void fn_00999155(X86 *RECOMP_CTX c) {
    wr32(0xad54b0u, (uint32_t)(c->r[0]));  /* 00999155 MOV dword ptr [0xad54b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099915a RET */
}
__attribute__((noinline)) void fn_00999160(X86 *RECOMP_CTX c) {
    {   /* 00999160 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999165u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x999160u; recomp_jump(c, 0x999165u); return;
}
__attribute__((noinline)) void fn_00999165(X86 *RECOMP_CTX c) {
    wr32(0xad5484u, (uint32_t)(c->r[0]));  /* 00999165 MOV dword ptr [0xad5484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099916a RET */
}
__attribute__((noinline)) void fn_00999170(X86 *RECOMP_CTX c) {
    {   /* 00999170 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999175u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x999170u; recomp_jump(c, 0x999175u); return;
}
__attribute__((noinline)) void fn_00999175(X86 *RECOMP_CTX c) {
    wr32(0xad54e4u, (uint32_t)(c->r[0]));  /* 00999175 MOV dword ptr [0xad54e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099917a RET */
}
__attribute__((noinline)) void fn_00999180(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad54f4u;  /* 00999180 MOV ECX,0xad54f4 */
    c->eip = 0x999185u; recomp_jump(c, 0x6f0c20u); return;  /* 00999185 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00999190(X86 *RECOMP_CTX c) {
    {   /* 00999190 PUSH 0x9ed9a8 */
        uint32_t v_ = 0x9ed9a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999195 PUSH 0x9ed98c */
        uint32_t v_ = 0x9ed98cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad54d4u;  /* 0099919a MOV ECX,0xad54d4 */
    {   /* 0099919f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9991a4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99919fu; recomp_jump(c, 0x9991a4u); return;
}
__attribute__((noinline)) void fn_009991a4(X86 *RECOMP_CTX c) {
    {   /* 009991a4 PUSH 0x9ddef0 */
        uint32_t v_ = 0x9ddef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009991a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9991aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9991a9u; recomp_jump(c, 0x9991aeu); return;
}
__attribute__((noinline)) void fn_009991ae(X86 *RECOMP_CTX c) {
    {   /* 009991ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009991af RET */
}
__attribute__((noinline)) void fn_009991b0(X86 *RECOMP_CTX c) {
    {   /* 009991b0 PUSH 0x9eda14 */
        uint32_t v_ = 0x9eda14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009991b5 PUSH 0x9ed9f8 */
        uint32_t v_ = 0x9ed9f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad54a4u;  /* 009991ba MOV ECX,0xad54a4 */
    {   /* 009991bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9991c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9991bfu; recomp_jump(c, 0x9991c4u); return;
}
__attribute__((noinline)) void fn_009991c4(X86 *RECOMP_CTX c) {
    {   /* 009991c4 PUSH 0x9ddf00 */
        uint32_t v_ = 0x9ddf00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009991c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9991ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9991c9u; recomp_jump(c, 0x9991ceu); return;
}
__attribute__((noinline)) void fn_009991ce(X86 *RECOMP_CTX c) {
    {   /* 009991ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009991cf RET */
}
__attribute__((noinline)) void fn_009991d0(X86 *RECOMP_CTX c) {
    {   /* 009991d0 PUSH 0x9eda44 */
        uint32_t v_ = 0x9eda44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009991d5 PUSH 0x9eda2c */
        uint32_t v_ = 0x9eda2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5494u;  /* 009991da MOV ECX,0xad5494 */
    {   /* 009991df CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9991e4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9991dfu; recomp_jump(c, 0x9991e4u); return;
}
__attribute__((noinline)) void fn_009991e4(X86 *RECOMP_CTX c) {
    {   /* 009991e4 PUSH 0x9ddf10 */
        uint32_t v_ = 0x9ddf10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009991e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9991eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9991e9u; recomp_jump(c, 0x9991eeu); return;
}
__attribute__((noinline)) void fn_009991ee(X86 *RECOMP_CTX c) {
    {   /* 009991ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009991ef RET */
}
__attribute__((noinline)) void fn_009991f0(X86 *RECOMP_CTX c) {
    {   /* 009991f0 PUSH 0x9eda70 */
        uint32_t v_ = 0x9eda70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009991f5 PUSH 0x9eda54 */
        uint32_t v_ = 0x9eda54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad54e8u;  /* 009991fa MOV ECX,0xad54e8 */
    {   /* 009991ff CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x999204u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9991ffu; recomp_jump(c, 0x999204u); return;
}
__attribute__((noinline)) void fn_00999204(X86 *RECOMP_CTX c) {
    {   /* 00999204 PUSH 0x9ddf20 */
        uint32_t v_ = 0x9ddf20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999209 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99920eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999209u; recomp_jump(c, 0x99920eu); return;
}
__attribute__((noinline)) void fn_0099920e(X86 *RECOMP_CTX c) {
    {   /* 0099920e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099920f RET */
}
__attribute__((noinline)) void fn_00999210(X86 *RECOMP_CTX c) {
    {   /* 00999210 PUSH 0x9eda98 */
        uint32_t v_ = 0x9eda98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999215 PUSH 0x9eda80 */
        uint32_t v_ = 0x9eda80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad549cu;  /* 0099921a MOV ECX,0xad549c */
    {   /* 0099921f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x999224u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99921fu; recomp_jump(c, 0x999224u); return;
}
__attribute__((noinline)) void fn_00999224(X86 *RECOMP_CTX c) {
    {   /* 00999224 PUSH 0x9ddf30 */
        uint32_t v_ = 0x9ddf30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999229 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99922eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999229u; recomp_jump(c, 0x99922eu); return;
}
__attribute__((noinline)) void fn_0099922e(X86 *RECOMP_CTX c) {
    {   /* 0099922e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099922f RET */
}
__attribute__((noinline)) void fn_00999230(X86 *RECOMP_CTX c) {
    {   /* 00999230 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999235 PUSH 0x9edaac */
        uint32_t v_ = 0x9edaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad54c4u;  /* 0099923a MOV ECX,0xad54c4 */
    {   /* 0099923f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999244u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99923fu; recomp_jump(c, 0x999244u); return;
}
__attribute__((noinline)) void fn_00999244(X86 *RECOMP_CTX c) {
    {   /* 00999244 PUSH 0x9ddf40 */
        uint32_t v_ = 0x9ddf40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999249 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99924eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999249u; recomp_jump(c, 0x99924eu); return;
}
__attribute__((noinline)) void fn_0099924e(X86 *RECOMP_CTX c) {
    {   /* 0099924e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099924f RET */
}
__attribute__((noinline)) void fn_00999250(X86 *RECOMP_CTX c) {
    {   /* 00999250 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999252 PUSH 0x9edacc */
        uint32_t v_ = 0x9edaccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5468u;  /* 00999257 MOV ECX,0xad5468 */
    {   /* 0099925c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999261u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99925cu; recomp_jump(c, 0x999261u); return;
}
__attribute__((noinline)) void fn_00999261(X86 *RECOMP_CTX c) {
    {   /* 00999261 PUSH 0x9ddf50 */
        uint32_t v_ = 0x9ddf50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999266 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99926bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999266u; recomp_jump(c, 0x99926bu); return;
}
__attribute__((noinline)) void fn_0099926b(X86 *RECOMP_CTX c) {
    {   /* 0099926b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099926c RET */
}
__attribute__((noinline)) void fn_00999270(X86 *RECOMP_CTX c) {
    {   /* 00999270 PUSH 0x1900000 */
        uint32_t v_ = 0x1900000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999275 PUSH 0x9edaec */
        uint32_t v_ = 0x9edaecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad54b4u;  /* 0099927a MOV ECX,0xad54b4 */
    {   /* 0099927f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999284u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99927fu; recomp_jump(c, 0x999284u); return;
}
__attribute__((noinline)) void fn_00999284(X86 *RECOMP_CTX c) {
    {   /* 00999284 PUSH 0x9ddf60 */
        uint32_t v_ = 0x9ddf60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99928eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999289u; recomp_jump(c, 0x99928eu); return;
}
__attribute__((noinline)) void fn_0099928e(X86 *RECOMP_CTX c) {
    {   /* 0099928e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099928f RET */
}
__attribute__((noinline)) void fn_00999290(X86 *RECOMP_CTX c) {
    {   /* 00999290 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999292 PUSH 0x9edb08 */
        uint32_t v_ = 0x9edb08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad54ccu;  /* 00999297 MOV ECX,0xad54cc */
    {   /* 0099929c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9992a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99929cu; recomp_jump(c, 0x9992a1u); return;
}
__attribute__((noinline)) void fn_009992a1(X86 *RECOMP_CTX c) {
    {   /* 009992a1 PUSH 0x9ddf70 */
        uint32_t v_ = 0x9ddf70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009992a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9992abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9992a6u; recomp_jump(c, 0x9992abu); return;
}
__attribute__((noinline)) void fn_009992ab(X86 *RECOMP_CTX c) {
    {   /* 009992ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009992ac RET */
}
__attribute__((noinline)) void fn_009992b0(X86 *RECOMP_CTX c) {
    {   /* 009992b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9992b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9992b0u; recomp_jump(c, 0x9992b5u); return;
}
__attribute__((noinline)) void fn_009992b5(X86 *RECOMP_CTX c) {
    wr32(0xad553cu, (uint32_t)(c->r[0]));  /* 009992b5 MOV dword ptr [0xad553c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009992ba RET */
}
__attribute__((noinline)) void fn_009992c0(X86 *RECOMP_CTX c) {
    {   /* 009992c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9992c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9992c0u; recomp_jump(c, 0x9992c5u); return;
}
__attribute__((noinline)) void fn_009992c5(X86 *RECOMP_CTX c) {
    wr32(0xad5520u, (uint32_t)(c->r[0]));  /* 009992c5 MOV dword ptr [0xad5520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009992ca RET */
}
__attribute__((noinline)) void fn_009992d0(X86 *RECOMP_CTX c) {
    {   /* 009992d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9992d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9992d0u; recomp_jump(c, 0x9992d5u); return;
}
__attribute__((noinline)) void fn_009992d5(X86 *RECOMP_CTX c) {
    wr32(0xad5538u, (uint32_t)(c->r[0]));  /* 009992d5 MOV dword ptr [0xad5538],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009992da RET */
}
__attribute__((noinline)) void fn_009992e0(X86 *RECOMP_CTX c) {
    {   /* 009992e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9992e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9992e0u; recomp_jump(c, 0x9992e5u); return;
}
__attribute__((noinline)) void fn_009992e5(X86 *RECOMP_CTX c) {
    wr32(0xad5590u, (uint32_t)(c->r[0]));  /* 009992e5 MOV dword ptr [0xad5590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009992ea RET */
}
__attribute__((noinline)) void fn_009992f0(X86 *RECOMP_CTX c) {
    {   /* 009992f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9992f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9992f0u; recomp_jump(c, 0x9992f5u); return;
}
__attribute__((noinline)) void fn_009992f5(X86 *RECOMP_CTX c) {
    wr32(0xad5554u, (uint32_t)(c->r[0]));  /* 009992f5 MOV dword ptr [0xad5554],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009992fa RET */
}
__attribute__((noinline)) void fn_00999300(X86 *RECOMP_CTX c) {
    {   /* 00999300 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999305u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x999300u; recomp_jump(c, 0x999305u); return;
}
__attribute__((noinline)) void fn_00999305(X86 *RECOMP_CTX c) {
    wr32(0xad551cu, (uint32_t)(c->r[0]));  /* 00999305 MOV dword ptr [0xad551c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099930a RET */
}
__attribute__((noinline)) void fn_00999310(X86 *RECOMP_CTX c) {
    {   /* 00999310 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x999315u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x999310u; recomp_jump(c, 0x999315u); return;
}
__attribute__((noinline)) void fn_00999315(X86 *RECOMP_CTX c) {
    wr32(0xad55acu, (uint32_t)(c->r[0]));  /* 00999315 MOV dword ptr [0xad55ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099931a RET */
}
__attribute__((noinline)) void fn_00999320(X86 *RECOMP_CTX c) {
    {   /* 00999320 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x999325u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x999320u; recomp_jump(c, 0x999325u); return;
}
__attribute__((noinline)) void fn_00999325(X86 *RECOMP_CTX c) {
    wr32(0xad5528u, (uint32_t)(c->r[0]));  /* 00999325 MOV dword ptr [0xad5528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099932a RET */
}
__attribute__((noinline)) void fn_00999330(X86 *RECOMP_CTX c) {
    {   /* 00999330 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x999335u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x999330u; recomp_jump(c, 0x999335u); return;
}
__attribute__((noinline)) void fn_00999335(X86 *RECOMP_CTX c) {
    wr32(0xad5530u, (uint32_t)(c->r[0]));  /* 00999335 MOV dword ptr [0xad5530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099933a RET */
}
__attribute__((noinline)) void fn_00999340(X86 *RECOMP_CTX c) {
    {   /* 00999340 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x999345u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x999340u; recomp_jump(c, 0x999345u); return;
}
__attribute__((noinline)) void fn_00999345(X86 *RECOMP_CTX c) {
    wr32(0xad55b0u, (uint32_t)(c->r[0]));  /* 00999345 MOV dword ptr [0xad55b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099934a RET */
}
__attribute__((noinline)) void fn_00999350(X86 *RECOMP_CTX c) {
    {   /* 00999350 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999355u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x999350u; recomp_jump(c, 0x999355u); return;
}
__attribute__((noinline)) void fn_00999355(X86 *RECOMP_CTX c) {
    wr32(0xad5588u, (uint32_t)(c->r[0]));  /* 00999355 MOV dword ptr [0xad5588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099935a RET */
}
__attribute__((noinline)) void fn_00999360(X86 *RECOMP_CTX c) {
    {   /* 00999360 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x999365u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x999360u; recomp_jump(c, 0x999365u); return;
}
__attribute__((noinline)) void fn_00999365(X86 *RECOMP_CTX c) {
    wr32(0xad552cu, (uint32_t)(c->r[0]));  /* 00999365 MOV dword ptr [0xad552c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099936a RET */
}
__attribute__((noinline)) void fn_00999370(X86 *RECOMP_CTX c) {
    {   /* 00999370 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999375u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x999370u; recomp_jump(c, 0x999375u); return;
}
__attribute__((noinline)) void fn_00999375(X86 *RECOMP_CTX c) {
    wr32(0xad55a8u, (uint32_t)(c->r[0]));  /* 00999375 MOV dword ptr [0xad55a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099937a RET */
}
__attribute__((noinline)) void fn_00999380(X86 *RECOMP_CTX c) {
    {   /* 00999380 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x999385u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x999380u; recomp_jump(c, 0x999385u); return;
}
__attribute__((noinline)) void fn_00999385(X86 *RECOMP_CTX c) {
    wr32(0xad5524u, (uint32_t)(c->r[0]));  /* 00999385 MOV dword ptr [0xad5524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099938a RET */
}
__attribute__((noinline)) void fn_00999390(X86 *RECOMP_CTX c) {
    {   /* 00999390 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x999395u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x999390u; recomp_jump(c, 0x999395u); return;
}
__attribute__((noinline)) void fn_00999395(X86 *RECOMP_CTX c) {
    wr32(0xad5540u, (uint32_t)(c->r[0]));  /* 00999395 MOV dword ptr [0xad5540],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099939a RET */
}
__attribute__((noinline)) void fn_009993a0(X86 *RECOMP_CTX c) {
    {   /* 009993a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9993a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9993a0u; recomp_jump(c, 0x9993a5u); return;
}
__attribute__((noinline)) void fn_009993a5(X86 *RECOMP_CTX c) {
    wr32(0xad5560u, (uint32_t)(c->r[0]));  /* 009993a5 MOV dword ptr [0xad5560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009993aa RET */
}
__attribute__((noinline)) void fn_009993b0(X86 *RECOMP_CTX c) {
    {   /* 009993b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9993b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9993b0u; recomp_jump(c, 0x9993b5u); return;
}
__attribute__((noinline)) void fn_009993b5(X86 *RECOMP_CTX c) {
    wr32(0xad555cu, (uint32_t)(c->r[0]));  /* 009993b5 MOV dword ptr [0xad555c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009993ba RET */
}
__attribute__((noinline)) void fn_009993c0(X86 *RECOMP_CTX c) {
    {   /* 009993c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9993c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9993c0u; recomp_jump(c, 0x9993c5u); return;
}
__attribute__((noinline)) void fn_009993c5(X86 *RECOMP_CTX c) {
    wr32(0xad5584u, (uint32_t)(c->r[0]));  /* 009993c5 MOV dword ptr [0xad5584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009993ca RET */
}
__attribute__((noinline)) void fn_009993d0(X86 *RECOMP_CTX c) {
    {   /* 009993d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9993d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9993d0u; recomp_jump(c, 0x9993d5u); return;
}
__attribute__((noinline)) void fn_009993d5(X86 *RECOMP_CTX c) {
    wr32(0xad5558u, (uint32_t)(c->r[0]));  /* 009993d5 MOV dword ptr [0xad5558],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009993da RET */
}
__attribute__((noinline)) void fn_009993e0(X86 *RECOMP_CTX c) {
    {   /* 009993e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9993e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9993e0u; recomp_jump(c, 0x9993e5u); return;
}
__attribute__((noinline)) void fn_009993e5(X86 *RECOMP_CTX c) {
    wr32(0xad5534u, (uint32_t)(c->r[0]));  /* 009993e5 MOV dword ptr [0xad5534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009993ea RET */
}
__attribute__((noinline)) void fn_009993f0(X86 *RECOMP_CTX c) {
    {   /* 009993f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9993f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9993f0u; recomp_jump(c, 0x9993f5u); return;
}
__attribute__((noinline)) void fn_009993f5(X86 *RECOMP_CTX c) {
    wr32(0xad558cu, (uint32_t)(c->r[0]));  /* 009993f5 MOV dword ptr [0xad558c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009993fa RET */
}
__attribute__((noinline)) void fn_00999400(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad559cu;  /* 00999400 MOV ECX,0xad559c */
    c->eip = 0x999405u; recomp_jump(c, 0x6f0c20u); return;  /* 00999405 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00999410(X86 *RECOMP_CTX c) {
    {   /* 00999410 PUSH 0x44d48000 */
        uint32_t v_ = 0x44d48000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999415 PUSH 0x9edc70 */
        uint32_t v_ = 0x9edc70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5564u;  /* 0099941a MOV ECX,0xad5564 */
    {   /* 0099941f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999424u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99941fu; recomp_jump(c, 0x999424u); return;
}
__attribute__((noinline)) void fn_00999424(X86 *RECOMP_CTX c) {
    {   /* 00999424 PUSH 0x9ddf80 */
        uint32_t v_ = 0x9ddf80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999429 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99942eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999429u; recomp_jump(c, 0x99942eu); return;
}
__attribute__((noinline)) void fn_0099942e(X86 *RECOMP_CTX c) {
    {   /* 0099942e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099942f RET */
}
__attribute__((noinline)) void fn_00999430(X86 *RECOMP_CTX c) {
    {   /* 00999430 PUSH 0x46200000 */
        uint32_t v_ = 0x46200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999435 PUSH 0x9edc90 */
        uint32_t v_ = 0x9edc90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5594u;  /* 0099943a MOV ECX,0xad5594 */
    {   /* 0099943f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999444u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99943fu; recomp_jump(c, 0x999444u); return;
}
__attribute__((noinline)) void fn_00999444(X86 *RECOMP_CTX c) {
    {   /* 00999444 PUSH 0x9ddf90 */
        uint32_t v_ = 0x9ddf90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999449 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99944eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999449u; recomp_jump(c, 0x99944eu); return;
}
__attribute__((noinline)) void fn_0099944e(X86 *RECOMP_CTX c) {
    {   /* 0099944e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099944f RET */
}
__attribute__((noinline)) void fn_00999450(X86 *RECOMP_CTX c) {
    {   /* 00999450 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999455 PUSH 0x9edcb0 */
        uint32_t v_ = 0x9edcb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5544u;  /* 0099945a MOV ECX,0xad5544 */
    {   /* 0099945f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999464u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99945fu; recomp_jump(c, 0x999464u); return;
}
__attribute__((noinline)) void fn_00999464(X86 *RECOMP_CTX c) {
    {   /* 00999464 PUSH 0x9ddfa0 */
        uint32_t v_ = 0x9ddfa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999469 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99946eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999469u; recomp_jump(c, 0x99946eu); return;
}
__attribute__((noinline)) void fn_0099946e(X86 *RECOMP_CTX c) {
    {   /* 0099946e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099946f RET */
}
__attribute__((noinline)) void fn_00999470(X86 *RECOMP_CTX c) {
    {   /* 00999470 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999475 PUSH 0x9edcd0 */
        uint32_t v_ = 0x9edcd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5574u;  /* 0099947a MOV ECX,0xad5574 */
    {   /* 0099947f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999484u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99947fu; recomp_jump(c, 0x999484u); return;
}
__attribute__((noinline)) void fn_00999484(X86 *RECOMP_CTX c) {
    {   /* 00999484 PUSH 0x9ddfb0 */
        uint32_t v_ = 0x9ddfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999489 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99948eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999489u; recomp_jump(c, 0x99948eu); return;
}
__attribute__((noinline)) void fn_0099948e(X86 *RECOMP_CTX c) {
    {   /* 0099948e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099948f RET */
}
__attribute__((noinline)) void fn_00999490(X86 *RECOMP_CTX c) {
    {   /* 00999490 PUSH 0x42960000 */
        uint32_t v_ = 0x42960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999495 PUSH 0x9edce8 */
        uint32_t v_ = 0x9edce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad557cu;  /* 0099949a MOV ECX,0xad557c */
    {   /* 0099949f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9994a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99949fu; recomp_jump(c, 0x9994a4u); return;
}
__attribute__((noinline)) void fn_009994a4(X86 *RECOMP_CTX c) {
    {   /* 009994a4 PUSH 0x9ddfc0 */
        uint32_t v_ = 0x9ddfc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009994a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9994aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9994a9u; recomp_jump(c, 0x9994aeu); return;
}
__attribute__((noinline)) void fn_009994ae(X86 *RECOMP_CTX c) {
    {   /* 009994ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009994af RET */
}
__attribute__((noinline)) void fn_009994b0(X86 *RECOMP_CTX c) {
    {   /* 009994b0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009994b5 PUSH 0x9edcfc */
        uint32_t v_ = 0x9edcfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad55a0u;  /* 009994ba MOV ECX,0xad55a0 */
    {   /* 009994bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9994c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9994bfu; recomp_jump(c, 0x9994c4u); return;
}
__attribute__((noinline)) void fn_009994c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009994c4 RET */
}
__attribute__((noinline)) void fn_009994d0(X86 *RECOMP_CTX c) {
    {   /* 009994d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009994d2 PUSH 0x9edd08 */
        uint32_t v_ = 0x9edd08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad550cu;  /* 009994d7 MOV ECX,0xad550c */
    {   /* 009994dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9994e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9994dcu; recomp_jump(c, 0x9994e1u); return;
}
__attribute__((noinline)) void fn_009994e1(X86 *RECOMP_CTX c) {
    {   /* 009994e1 PUSH 0x9ddfd0 */
        uint32_t v_ = 0x9ddfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009994e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9994ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9994e6u; recomp_jump(c, 0x9994ebu); return;
}
__attribute__((noinline)) void fn_009994eb(X86 *RECOMP_CTX c) {
    {   /* 009994eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009994ec RET */
}
__attribute__((noinline)) void fn_009994f0(X86 *RECOMP_CTX c) {
    {   /* 009994f0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009994f2 PUSH 0x9edd24 */
        uint32_t v_ = 0x9edd24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad556cu;  /* 009994f7 MOV ECX,0xad556c */
    {   /* 009994fc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999501u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9994fcu; recomp_jump(c, 0x999501u); return;
}
__attribute__((noinline)) void fn_00999501(X86 *RECOMP_CTX c) {
    {   /* 00999501 PUSH 0x9ddfe0 */
        uint32_t v_ = 0x9ddfe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999506 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99950bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999506u; recomp_jump(c, 0x99950bu); return;
}
__attribute__((noinline)) void fn_0099950b(X86 *RECOMP_CTX c) {
    {   /* 0099950b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099950c RET */
}
__attribute__((noinline)) void fn_00999510(X86 *RECOMP_CTX c) {
    {   /* 00999510 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999512 PUSH 0x9edd44 */
        uint32_t v_ = 0x9edd44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad554cu;  /* 00999517 MOV ECX,0xad554c */
    {   /* 0099951c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999521u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99951cu; recomp_jump(c, 0x999521u); return;
}
__attribute__((noinline)) void fn_00999521(X86 *RECOMP_CTX c) {
    {   /* 00999521 PUSH 0x9ddff0 */
        uint32_t v_ = 0x9ddff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999526 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99952bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999526u; recomp_jump(c, 0x99952bu); return;
}
__attribute__((noinline)) void fn_0099952b(X86 *RECOMP_CTX c) {
    {   /* 0099952b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099952c RET */
}
__attribute__((noinline)) void fn_00999530(X86 *RECOMP_CTX c) {
    {   /* 00999530 PUSH 0x7d0 */
        uint32_t v_ = 0x7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999535 PUSH 0x9edd64 */
        uint32_t v_ = 0x9edd64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5514u;  /* 0099953a MOV ECX,0xad5514 */
    {   /* 0099953f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999544u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99953fu; recomp_jump(c, 0x999544u); return;
}
__attribute__((noinline)) void fn_00999544(X86 *RECOMP_CTX c) {
    {   /* 00999544 PUSH 0x9de000 */
        uint32_t v_ = 0x9de000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999549 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99954eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999549u; recomp_jump(c, 0x99954eu); return;
}
__attribute__((noinline)) void fn_0099954e(X86 *RECOMP_CTX c) {
    {   /* 0099954e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099954f RET */
}
__attribute__((noinline)) void fn_00999550(X86 *RECOMP_CTX c) {
    {   /* 00999550 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999555u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x999550u; recomp_jump(c, 0x999555u); return;
}
__attribute__((noinline)) void fn_00999555(X86 *RECOMP_CTX c) {
    wr32(0xad55d4u, (uint32_t)(c->r[0]));  /* 00999555 MOV dword ptr [0xad55d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099955a RET */
}
__attribute__((noinline)) void fn_00999560(X86 *RECOMP_CTX c) {
    {   /* 00999560 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x999565u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x999560u; recomp_jump(c, 0x999565u); return;
}
__attribute__((noinline)) void fn_00999565(X86 *RECOMP_CTX c) {
    wr32(0xad55b8u, (uint32_t)(c->r[0]));  /* 00999565 MOV dword ptr [0xad55b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099956a RET */
}
__attribute__((noinline)) void fn_00999570(X86 *RECOMP_CTX c) {
    {   /* 00999570 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999575u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x999570u; recomp_jump(c, 0x999575u); return;
}
__attribute__((noinline)) void fn_00999575(X86 *RECOMP_CTX c) {
    wr32(0xad55d0u, (uint32_t)(c->r[0]));  /* 00999575 MOV dword ptr [0xad55d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099957a RET */
}
__attribute__((noinline)) void fn_00999580(X86 *RECOMP_CTX c) {
    {   /* 00999580 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x999585u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x999580u; recomp_jump(c, 0x999585u); return;
}
__attribute__((noinline)) void fn_00999585(X86 *RECOMP_CTX c) {
    wr32(0xad5608u, (uint32_t)(c->r[0]));  /* 00999585 MOV dword ptr [0xad5608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099958a RET */
}
__attribute__((noinline)) void fn_00999590(X86 *RECOMP_CTX c) {
    {   /* 00999590 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999595u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x999590u; recomp_jump(c, 0x999595u); return;
}
__attribute__((noinline)) void fn_00999595(X86 *RECOMP_CTX c) {
    wr32(0xad55e4u, (uint32_t)(c->r[0]));  /* 00999595 MOV dword ptr [0xad55e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099959a RET */
}
__attribute__((noinline)) void fn_009995a0(X86 *RECOMP_CTX c) {
    {   /* 009995a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9995a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9995a0u; recomp_jump(c, 0x9995a5u); return;
}
__attribute__((noinline)) void fn_009995a5(X86 *RECOMP_CTX c) {
    wr32(0xad55b4u, (uint32_t)(c->r[0]));  /* 009995a5 MOV dword ptr [0xad55b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009995aa RET */
}
__attribute__((noinline)) void fn_009995b0(X86 *RECOMP_CTX c) {
    {   /* 009995b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9995b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9995b0u; recomp_jump(c, 0x9995b5u); return;
}
__attribute__((noinline)) void fn_009995b5(X86 *RECOMP_CTX c) {
    wr32(0xad5614u, (uint32_t)(c->r[0]));  /* 009995b5 MOV dword ptr [0xad5614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009995ba RET */
}
__attribute__((noinline)) void fn_009995c0(X86 *RECOMP_CTX c) {
    {   /* 009995c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9995c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9995c0u; recomp_jump(c, 0x9995c5u); return;
}
__attribute__((noinline)) void fn_009995c5(X86 *RECOMP_CTX c) {
    wr32(0xad55c0u, (uint32_t)(c->r[0]));  /* 009995c5 MOV dword ptr [0xad55c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009995ca RET */
}
__attribute__((noinline)) void fn_009995d0(X86 *RECOMP_CTX c) {
    {   /* 009995d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9995d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9995d0u; recomp_jump(c, 0x9995d5u); return;
}
__attribute__((noinline)) void fn_009995d5(X86 *RECOMP_CTX c) {
    wr32(0xad55c8u, (uint32_t)(c->r[0]));  /* 009995d5 MOV dword ptr [0xad55c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009995da RET */
}
__attribute__((noinline)) void fn_009995e0(X86 *RECOMP_CTX c) {
    {   /* 009995e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9995e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9995e0u; recomp_jump(c, 0x9995e5u); return;
}
__attribute__((noinline)) void fn_009995e5(X86 *RECOMP_CTX c) {
    wr32(0xad5618u, (uint32_t)(c->r[0]));  /* 009995e5 MOV dword ptr [0xad5618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009995ea RET */
}
__attribute__((noinline)) void fn_009995f0(X86 *RECOMP_CTX c) {
    {   /* 009995f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9995f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9995f0u; recomp_jump(c, 0x9995f5u); return;
}
__attribute__((noinline)) void fn_009995f5(X86 *RECOMP_CTX c) {
    wr32(0xad5600u, (uint32_t)(c->r[0]));  /* 009995f5 MOV dword ptr [0xad5600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009995fa RET */
}
__attribute__((noinline)) void fn_00999600(X86 *RECOMP_CTX c) {
    {   /* 00999600 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x999605u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x999600u; recomp_jump(c, 0x999605u); return;
}
__attribute__((noinline)) void fn_00999605(X86 *RECOMP_CTX c) {
    wr32(0xad55c4u, (uint32_t)(c->r[0]));  /* 00999605 MOV dword ptr [0xad55c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099960a RET */
}
__attribute__((noinline)) void fn_00999610(X86 *RECOMP_CTX c) {
    {   /* 00999610 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999615u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x999610u; recomp_jump(c, 0x999615u); return;
}
__attribute__((noinline)) void fn_00999615(X86 *RECOMP_CTX c) {
    wr32(0xad5610u, (uint32_t)(c->r[0]));  /* 00999615 MOV dword ptr [0xad5610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099961a RET */
}
__attribute__((noinline)) void fn_00999620(X86 *RECOMP_CTX c) {
    {   /* 00999620 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x999625u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x999620u; recomp_jump(c, 0x999625u); return;
}
__attribute__((noinline)) void fn_00999625(X86 *RECOMP_CTX c) {
    wr32(0xad55bcu, (uint32_t)(c->r[0]));  /* 00999625 MOV dword ptr [0xad55bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099962a RET */
}
__attribute__((noinline)) void fn_00999630(X86 *RECOMP_CTX c) {
    {   /* 00999630 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x999635u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x999630u; recomp_jump(c, 0x999635u); return;
}
__attribute__((noinline)) void fn_00999635(X86 *RECOMP_CTX c) {
    wr32(0xad55d8u, (uint32_t)(c->r[0]));  /* 00999635 MOV dword ptr [0xad55d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099963a RET */
}
__attribute__((noinline)) void fn_00999640(X86 *RECOMP_CTX c) {
    {   /* 00999640 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999645u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x999640u; recomp_jump(c, 0x999645u); return;
}
__attribute__((noinline)) void fn_00999645(X86 *RECOMP_CTX c) {
    wr32(0xad55f0u, (uint32_t)(c->r[0]));  /* 00999645 MOV dword ptr [0xad55f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099964a RET */
}
__attribute__((noinline)) void fn_00999650(X86 *RECOMP_CTX c) {
    {   /* 00999650 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999655u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x999650u; recomp_jump(c, 0x999655u); return;
}
__attribute__((noinline)) void fn_00999655(X86 *RECOMP_CTX c) {
    wr32(0xad55ecu, (uint32_t)(c->r[0]));  /* 00999655 MOV dword ptr [0xad55ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099965a RET */
}
__attribute__((noinline)) void fn_00999660(X86 *RECOMP_CTX c) {
    {   /* 00999660 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x999665u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x999660u; recomp_jump(c, 0x999665u); return;
}
__attribute__((noinline)) void fn_00999665(X86 *RECOMP_CTX c) {
    wr32(0xad55fcu, (uint32_t)(c->r[0]));  /* 00999665 MOV dword ptr [0xad55fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099966a RET */
}
__attribute__((noinline)) void fn_00999670(X86 *RECOMP_CTX c) {
    {   /* 00999670 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x999675u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x999670u; recomp_jump(c, 0x999675u); return;
}
__attribute__((noinline)) void fn_00999675(X86 *RECOMP_CTX c) {
    wr32(0xad55e8u, (uint32_t)(c->r[0]));  /* 00999675 MOV dword ptr [0xad55e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099967a RET */
}
__attribute__((noinline)) void fn_00999680(X86 *RECOMP_CTX c) {
    {   /* 00999680 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999685u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x999680u; recomp_jump(c, 0x999685u); return;
}
__attribute__((noinline)) void fn_00999685(X86 *RECOMP_CTX c) {
    wr32(0xad55ccu, (uint32_t)(c->r[0]));  /* 00999685 MOV dword ptr [0xad55cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099968a RET */
}
__attribute__((noinline)) void fn_00999690(X86 *RECOMP_CTX c) {
    {   /* 00999690 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999695u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x999690u; recomp_jump(c, 0x999695u); return;
}
__attribute__((noinline)) void fn_00999695(X86 *RECOMP_CTX c) {
    wr32(0xad5604u, (uint32_t)(c->r[0]));  /* 00999695 MOV dword ptr [0xad5604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099969a RET */
}
__attribute__((noinline)) void fn_009996a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad560cu;  /* 009996a0 MOV ECX,0xad560c */
    c->eip = 0x9996a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009996a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009996b0(X86 *RECOMP_CTX c) {
    {   /* 009996b0 PUSH 0x9edf78 */
        uint32_t v_ = 0x9edf78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009996b5 PUSH 0x9edf5c */
        uint32_t v_ = 0x9edf5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad55f4u;  /* 009996ba MOV ECX,0xad55f4 */
    {   /* 009996bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9996c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9996bfu; recomp_jump(c, 0x9996c4u); return;
}
__attribute__((noinline)) void fn_009996c4(X86 *RECOMP_CTX c) {
    {   /* 009996c4 PUSH 0x9de010 */
        uint32_t v_ = 0x9de010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009996c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9996ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9996c9u; recomp_jump(c, 0x9996ceu); return;
}
__attribute__((noinline)) void fn_009996ce(X86 *RECOMP_CTX c) {
    {   /* 009996ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009996cf RET */
}
__attribute__((noinline)) void fn_009996d0(X86 *RECOMP_CTX c) {
    {   /* 009996d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009996d2 PUSH 0x9edf84 */
        uint32_t v_ = 0x9edf84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad55dcu;  /* 009996d7 MOV ECX,0xad55dc */
    {   /* 009996dc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9996e1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9996dcu; recomp_jump(c, 0x9996e1u); return;
}
__attribute__((noinline)) void fn_009996e1(X86 *RECOMP_CTX c) {
    {   /* 009996e1 PUSH 0x9de020 */
        uint32_t v_ = 0x9de020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009996e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9996ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9996e6u; recomp_jump(c, 0x9996ebu); return;
}
__attribute__((noinline)) void fn_009996eb(X86 *RECOMP_CTX c) {
    {   /* 009996eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009996ec RET */
}
__attribute__((noinline)) void fn_009996f0(X86 *RECOMP_CTX c) {
    {   /* 009996f0 PUSH 0xf8 */
        uint32_t v_ = 0xf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009996f5 PUSH 0x9edfdc */
        uint32_t v_ = 0x9edfdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad561cu;  /* 009996fa MOV ECX,0xad561c */
    {   /* 009996ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x999704u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9996ffu; recomp_jump(c, 0x999704u); return;
}
__attribute__((noinline)) void fn_00999704(X86 *RECOMP_CTX c) {
    {   /* 00999704 PUSH 0x9de030 */
        uint32_t v_ = 0x9de030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999709 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99970eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999709u; recomp_jump(c, 0x99970eu); return;
}
__attribute__((noinline)) void fn_0099970e(X86 *RECOMP_CTX c) {
    {   /* 0099970e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099970f RET */
}
__attribute__((noinline)) void fn_00999710(X86 *RECOMP_CTX c) {
    {   /* 00999710 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999715u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x999710u; recomp_jump(c, 0x999715u); return;
}
__attribute__((noinline)) void fn_00999715(X86 *RECOMP_CTX c) {
    wr32(0xad5650u, (uint32_t)(c->r[0]));  /* 00999715 MOV dword ptr [0xad5650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099971a RET */
}
__attribute__((noinline)) void fn_00999720(X86 *RECOMP_CTX c) {
    {   /* 00999720 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x999725u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x999720u; recomp_jump(c, 0x999725u); return;
}
__attribute__((noinline)) void fn_00999725(X86 *RECOMP_CTX c) {
    wr32(0xad562cu, (uint32_t)(c->r[0]));  /* 00999725 MOV dword ptr [0xad562c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099972a RET */
}
__attribute__((noinline)) void fn_00999730(X86 *RECOMP_CTX c) {
    {   /* 00999730 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999735u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x999730u; recomp_jump(c, 0x999735u); return;
}
__attribute__((noinline)) void fn_00999735(X86 *RECOMP_CTX c) {
    wr32(0xad564cu, (uint32_t)(c->r[0]));  /* 00999735 MOV dword ptr [0xad564c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099973a RET */
}
__attribute__((noinline)) void fn_00999740(X86 *RECOMP_CTX c) {
    {   /* 00999740 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x999745u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x999740u; recomp_jump(c, 0x999745u); return;
}
__attribute__((noinline)) void fn_00999745(X86 *RECOMP_CTX c) {
    wr32(0xad56e4u, (uint32_t)(c->r[0]));  /* 00999745 MOV dword ptr [0xad56e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099974a RET */
}
__attribute__((noinline)) void fn_00999750(X86 *RECOMP_CTX c) {
    {   /* 00999750 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999755u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x999750u; recomp_jump(c, 0x999755u); return;
}
__attribute__((noinline)) void fn_00999755(X86 *RECOMP_CTX c) {
    wr32(0xad5688u, (uint32_t)(c->r[0]));  /* 00999755 MOV dword ptr [0xad5688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099975a RET */
}
__attribute__((noinline)) void fn_00999760(X86 *RECOMP_CTX c) {
    {   /* 00999760 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999765u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x999760u; recomp_jump(c, 0x999765u); return;
}
__attribute__((noinline)) void fn_00999765(X86 *RECOMP_CTX c) {
    wr32(0xad5628u, (uint32_t)(c->r[0]));  /* 00999765 MOV dword ptr [0xad5628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099976a RET */
}
__attribute__((noinline)) void fn_00999770(X86 *RECOMP_CTX c) {
    {   /* 00999770 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x999775u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x999770u; recomp_jump(c, 0x999775u); return;
}
__attribute__((noinline)) void fn_00999775(X86 *RECOMP_CTX c) {
    wr32(0xad5700u, (uint32_t)(c->r[0]));  /* 00999775 MOV dword ptr [0xad5700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099977a RET */
}
__attribute__((noinline)) void fn_00999780(X86 *RECOMP_CTX c) {
    {   /* 00999780 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x999785u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x999780u; recomp_jump(c, 0x999785u); return;
}
__attribute__((noinline)) void fn_00999785(X86 *RECOMP_CTX c) {
    wr32(0xad5634u, (uint32_t)(c->r[0]));  /* 00999785 MOV dword ptr [0xad5634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099978a RET */
}
__attribute__((noinline)) void fn_00999790(X86 *RECOMP_CTX c) {
    {   /* 00999790 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x999795u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x999790u; recomp_jump(c, 0x999795u); return;
}
__attribute__((noinline)) void fn_00999795(X86 *RECOMP_CTX c) {
    wr32(0xad563cu, (uint32_t)(c->r[0]));  /* 00999795 MOV dword ptr [0xad563c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099979a RET */
}
__attribute__((noinline)) void fn_009997a0(X86 *RECOMP_CTX c) {
    {   /* 009997a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9997a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9997a0u; recomp_jump(c, 0x9997a5u); return;
}
__attribute__((noinline)) void fn_009997a5(X86 *RECOMP_CTX c) {
    wr32(0xad570cu, (uint32_t)(c->r[0]));  /* 009997a5 MOV dword ptr [0xad570c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009997aa RET */
}
__attribute__((noinline)) void fn_009997b0(X86 *RECOMP_CTX c) {
    {   /* 009997b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9997b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9997b0u; recomp_jump(c, 0x9997b5u); return;
}
__attribute__((noinline)) void fn_009997b5(X86 *RECOMP_CTX c) {
    wr32(0xad56d4u, (uint32_t)(c->r[0]));  /* 009997b5 MOV dword ptr [0xad56d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009997ba RET */
}
__attribute__((noinline)) void fn_009997c0(X86 *RECOMP_CTX c) {
    {   /* 009997c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9997c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9997c0u; recomp_jump(c, 0x9997c5u); return;
}
__attribute__((noinline)) void fn_009997c5(X86 *RECOMP_CTX c) {
    wr32(0xad5638u, (uint32_t)(c->r[0]));  /* 009997c5 MOV dword ptr [0xad5638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009997ca RET */
}
__attribute__((noinline)) void fn_009997d0(X86 *RECOMP_CTX c) {
    {   /* 009997d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9997d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9997d0u; recomp_jump(c, 0x9997d5u); return;
}
__attribute__((noinline)) void fn_009997d5(X86 *RECOMP_CTX c) {
    wr32(0xad56f4u, (uint32_t)(c->r[0]));  /* 009997d5 MOV dword ptr [0xad56f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009997da RET */
}
__attribute__((noinline)) void fn_009997e0(X86 *RECOMP_CTX c) {
    {   /* 009997e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9997e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9997e0u; recomp_jump(c, 0x9997e5u); return;
}
__attribute__((noinline)) void fn_009997e5(X86 *RECOMP_CTX c) {
    wr32(0xad5630u, (uint32_t)(c->r[0]));  /* 009997e5 MOV dword ptr [0xad5630],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009997ea RET */
}
__attribute__((noinline)) void fn_009997f0(X86 *RECOMP_CTX c) {
    {   /* 009997f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9997f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9997f0u; recomp_jump(c, 0x9997f5u); return;
}
__attribute__((noinline)) void fn_009997f5(X86 *RECOMP_CTX c) {
    wr32(0xad5664u, (uint32_t)(c->r[0]));  /* 009997f5 MOV dword ptr [0xad5664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009997fa RET */
}
__attribute__((noinline)) void fn_00999800(X86 *RECOMP_CTX c) {
    {   /* 00999800 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999805u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x999800u; recomp_jump(c, 0x999805u); return;
}
__attribute__((noinline)) void fn_00999805(X86 *RECOMP_CTX c) {
    wr32(0xad569cu, (uint32_t)(c->r[0]));  /* 00999805 MOV dword ptr [0xad569c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099980a RET */
}
__attribute__((noinline)) void fn_00999810(X86 *RECOMP_CTX c) {
    {   /* 00999810 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999815u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x999810u; recomp_jump(c, 0x999815u); return;
}
__attribute__((noinline)) void fn_00999815(X86 *RECOMP_CTX c) {
    wr32(0xad5698u, (uint32_t)(c->r[0]));  /* 00999815 MOV dword ptr [0xad5698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099981a RET */
}
__attribute__((noinline)) void fn_00999820(X86 *RECOMP_CTX c) {
    {   /* 00999820 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x999825u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x999820u; recomp_jump(c, 0x999825u); return;
}
__attribute__((noinline)) void fn_00999825(X86 *RECOMP_CTX c) {
    wr32(0xad56d0u, (uint32_t)(c->r[0]));  /* 00999825 MOV dword ptr [0xad56d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099982a RET */
}
__attribute__((noinline)) void fn_00999830(X86 *RECOMP_CTX c) {
    {   /* 00999830 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x999835u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x999830u; recomp_jump(c, 0x999835u); return;
}
__attribute__((noinline)) void fn_00999835(X86 *RECOMP_CTX c) {
    wr32(0xad568cu, (uint32_t)(c->r[0]));  /* 00999835 MOV dword ptr [0xad568c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099983a RET */
}
__attribute__((noinline)) void fn_00999840(X86 *RECOMP_CTX c) {
    {   /* 00999840 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999845u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x999840u; recomp_jump(c, 0x999845u); return;
}
__attribute__((noinline)) void fn_00999845(X86 *RECOMP_CTX c) {
    wr32(0xad5640u, (uint32_t)(c->r[0]));  /* 00999845 MOV dword ptr [0xad5640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099984a RET */
}
__attribute__((noinline)) void fn_00999850(X86 *RECOMP_CTX c) {
    {   /* 00999850 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999855u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x999850u; recomp_jump(c, 0x999855u); return;
}
__attribute__((noinline)) void fn_00999855(X86 *RECOMP_CTX c) {
    wr32(0xad56d8u, (uint32_t)(c->r[0]));  /* 00999855 MOV dword ptr [0xad56d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099985a RET */
}
__attribute__((noinline)) void fn_00999860(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad56f0u;  /* 00999860 MOV ECX,0xad56f0 */
    c->eip = 0x999865u; recomp_jump(c, 0x6f0c20u); return;  /* 00999865 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00999870(X86 *RECOMP_CTX c) {
    {   /* 00999870 PUSH 0x9ee5c0 */
        uint32_t v_ = 0x9ee5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999875 PUSH 0x9ee5ac */
        uint32_t v_ = 0x9ee5acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56a8u;  /* 0099987a MOV ECX,0xad56a8 */
    {   /* 0099987f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999884u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99987fu; recomp_jump(c, 0x999884u); return;
}
__attribute__((noinline)) void fn_00999884(X86 *RECOMP_CTX c) {
    {   /* 00999884 PUSH 0x9de040 */
        uint32_t v_ = 0x9de040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999889 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99988eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999889u; recomp_jump(c, 0x99988eu); return;
}
__attribute__((noinline)) void fn_0099988e(X86 *RECOMP_CTX c) {
    {   /* 0099988e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099988f RET */
}
__attribute__((noinline)) void fn_00999890(X86 *RECOMP_CTX c) {
    {   /* 00999890 PUSH 0x9ee5d8 */
        uint32_t v_ = 0x9ee5d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999895 PUSH 0x9ee5c4 */
        uint32_t v_ = 0x9ee5c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5678u;  /* 0099989a MOV ECX,0xad5678 */
    {   /* 0099989f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9998a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99989fu; recomp_jump(c, 0x9998a4u); return;
}
__attribute__((noinline)) void fn_009998a4(X86 *RECOMP_CTX c) {
    {   /* 009998a4 PUSH 0x9de050 */
        uint32_t v_ = 0x9de050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009998a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9998aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9998a9u; recomp_jump(c, 0x9998aeu); return;
}
__attribute__((noinline)) void fn_009998ae(X86 *RECOMP_CTX c) {
    {   /* 009998ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009998af RET */
}
__attribute__((noinline)) void fn_009998b0(X86 *RECOMP_CTX c) {
    {   /* 009998b0 PUSH 0x9ee5f0 */
        uint32_t v_ = 0x9ee5f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009998b5 PUSH 0x9ee5dc */
        uint32_t v_ = 0x9ee5dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5670u;  /* 009998ba MOV ECX,0xad5670 */
    {   /* 009998bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9998c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9998bfu; recomp_jump(c, 0x9998c4u); return;
}
__attribute__((noinline)) void fn_009998c4(X86 *RECOMP_CTX c) {
    {   /* 009998c4 PUSH 0x9de060 */
        uint32_t v_ = 0x9de060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009998c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9998ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9998c9u; recomp_jump(c, 0x9998ceu); return;
}
__attribute__((noinline)) void fn_009998ce(X86 *RECOMP_CTX c) {
    {   /* 009998ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009998cf RET */
}
__attribute__((noinline)) void fn_009998d0(X86 *RECOMP_CTX c) {
    {   /* 009998d0 PUSH 0x9ee614 */
        uint32_t v_ = 0x9ee614u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009998d5 PUSH 0x9ee5f4 */
        uint32_t v_ = 0x9ee5f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56b8u;  /* 009998da MOV ECX,0xad56b8 */
    {   /* 009998df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9998e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9998dfu; recomp_jump(c, 0x9998e4u); return;
}
__attribute__((noinline)) void fn_009998e4(X86 *RECOMP_CTX c) {
    {   /* 009998e4 PUSH 0x9de070 */
        uint32_t v_ = 0x9de070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009998e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9998eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9998e9u; recomp_jump(c, 0x9998eeu); return;
}
__attribute__((noinline)) void fn_009998ee(X86 *RECOMP_CTX c) {
    {   /* 009998ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009998ef RET */
}
__attribute__((noinline)) void fn_009998f0(X86 *RECOMP_CTX c) {
    {   /* 009998f0 PUSH 0x9ee630 */
        uint32_t v_ = 0x9ee630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009998f5 PUSH 0x9ee618 */
        uint32_t v_ = 0x9ee618u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5644u;  /* 009998fa MOV ECX,0xad5644 */
    {   /* 009998ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999904u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9998ffu; recomp_jump(c, 0x999904u); return;
}
__attribute__((noinline)) void fn_00999904(X86 *RECOMP_CTX c) {
    {   /* 00999904 PUSH 0x9de080 */
        uint32_t v_ = 0x9de080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999909 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99990eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999909u; recomp_jump(c, 0x99990eu); return;
}
__attribute__((noinline)) void fn_0099990e(X86 *RECOMP_CTX c) {
    {   /* 0099990e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099990f RET */
}
__attribute__((noinline)) void fn_00999910(X86 *RECOMP_CTX c) {
    {   /* 00999910 PUSH 0x9ee654 */
        uint32_t v_ = 0x9ee654u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999915 PUSH 0x9ee634 */
        uint32_t v_ = 0x9ee634u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5680u;  /* 0099991a MOV ECX,0xad5680 */
    {   /* 0099991f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999924u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99991fu; recomp_jump(c, 0x999924u); return;
}
__attribute__((noinline)) void fn_00999924(X86 *RECOMP_CTX c) {
    {   /* 00999924 PUSH 0x9de090 */
        uint32_t v_ = 0x9de090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99992eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999929u; recomp_jump(c, 0x99992eu); return;
}
__attribute__((noinline)) void fn_0099992e(X86 *RECOMP_CTX c) {
    {   /* 0099992e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099992f RET */
}
__attribute__((noinline)) void fn_00999930(X86 *RECOMP_CTX c) {
    {   /* 00999930 PUSH 0x9ee678 */
        uint32_t v_ = 0x9ee678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999935 PUSH 0x9ee658 */
        uint32_t v_ = 0x9ee658u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56a0u;  /* 0099993a MOV ECX,0xad56a0 */
    {   /* 0099993f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999944u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99993fu; recomp_jump(c, 0x999944u); return;
}
__attribute__((noinline)) void fn_00999944(X86 *RECOMP_CTX c) {
    {   /* 00999944 PUSH 0x9de0a0 */
        uint32_t v_ = 0x9de0a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999949 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99994eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999949u; recomp_jump(c, 0x99994eu); return;
}
__attribute__((noinline)) void fn_0099994e(X86 *RECOMP_CTX c) {
    {   /* 0099994e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099994f RET */
}
__attribute__((noinline)) void fn_00999950(X86 *RECOMP_CTX c) {
    {   /* 00999950 PUSH 0x9ee6a0 */
        uint32_t v_ = 0x9ee6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999955 PUSH 0x9ee680 */
        uint32_t v_ = 0x9ee680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5690u;  /* 0099995a MOV ECX,0xad5690 */
    {   /* 0099995f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999964u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99995fu; recomp_jump(c, 0x999964u); return;
}
__attribute__((noinline)) void fn_00999964(X86 *RECOMP_CTX c) {
    {   /* 00999964 PUSH 0x9de0b0 */
        uint32_t v_ = 0x9de0b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99996eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999969u; recomp_jump(c, 0x99996eu); return;
}
__attribute__((noinline)) void fn_0099996e(X86 *RECOMP_CTX c) {
    {   /* 0099996e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099996f RET */
}
__attribute__((noinline)) void fn_00999970(X86 *RECOMP_CTX c) {
    {   /* 00999970 PUSH 0x9ee6bc */
        uint32_t v_ = 0x9ee6bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999975 PUSH 0x9ee6a4 */
        uint32_t v_ = 0x9ee6a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56f8u;  /* 0099997a MOV ECX,0xad56f8 */
    {   /* 0099997f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999984u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99997fu; recomp_jump(c, 0x999984u); return;
}
__attribute__((noinline)) void fn_00999984(X86 *RECOMP_CTX c) {
    {   /* 00999984 PUSH 0x9de0c0 */
        uint32_t v_ = 0x9de0c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999989 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99998eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999989u; recomp_jump(c, 0x99998eu); return;
}
__attribute__((noinline)) void fn_0099998e(X86 *RECOMP_CTX c) {
    {   /* 0099998e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099998f RET */
}
__attribute__((noinline)) void fn_00999990(X86 *RECOMP_CTX c) {
    {   /* 00999990 PUSH 0x9ee6d8 */
        uint32_t v_ = 0x9ee6d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999995 PUSH 0x9ee6c0 */
        uint32_t v_ = 0x9ee6c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56b0u;  /* 0099999a MOV ECX,0xad56b0 */
    {   /* 0099999f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9999a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99999fu; recomp_jump(c, 0x9999a4u); return;
}
__attribute__((noinline)) void fn_009999a4(X86 *RECOMP_CTX c) {
    {   /* 009999a4 PUSH 0x9de0d0 */
        uint32_t v_ = 0x9de0d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009999a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9999aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9999a9u; recomp_jump(c, 0x9999aeu); return;
}
__attribute__((noinline)) void fn_009999ae(X86 *RECOMP_CTX c) {
    {   /* 009999ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009999af RET */
}
__attribute__((noinline)) void fn_009999b0(X86 *RECOMP_CTX c) {
    {   /* 009999b0 PUSH 0x9ee6fc */
        uint32_t v_ = 0x9ee6fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009999b5 PUSH 0x9ee6e0 */
        uint32_t v_ = 0x9ee6e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5654u;  /* 009999ba MOV ECX,0xad5654 */
    {   /* 009999bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9999c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9999bfu; recomp_jump(c, 0x9999c4u); return;
}
__attribute__((noinline)) void fn_009999c4(X86 *RECOMP_CTX c) {
    {   /* 009999c4 PUSH 0x9de0e0 */
        uint32_t v_ = 0x9de0e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009999c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9999ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9999c9u; recomp_jump(c, 0x9999ceu); return;
}
__attribute__((noinline)) void fn_009999ce(X86 *RECOMP_CTX c) {
    {   /* 009999ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009999cf RET */
}
__attribute__((noinline)) void fn_009999d0(X86 *RECOMP_CTX c) {
    {   /* 009999d0 PUSH 0x9ee720 */
        uint32_t v_ = 0x9ee720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009999d5 PUSH 0x9ee704 */
        uint32_t v_ = 0x9ee704u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56c0u;  /* 009999da MOV ECX,0xad56c0 */
    {   /* 009999df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9999e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9999dfu; recomp_jump(c, 0x9999e4u); return;
}
__attribute__((noinline)) void fn_009999e4(X86 *RECOMP_CTX c) {
    {   /* 009999e4 PUSH 0x9de0f0 */
        uint32_t v_ = 0x9de0f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009999e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9999eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9999e9u; recomp_jump(c, 0x9999eeu); return;
}
__attribute__((noinline)) void fn_009999ee(X86 *RECOMP_CTX c) {
    {   /* 009999ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009999ef RET */
}
__attribute__((noinline)) void fn_009999f0(X86 *RECOMP_CTX c) {
    {   /* 009999f0 PUSH 0x9ee744 */
        uint32_t v_ = 0x9ee744u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009999f5 PUSH 0x9ee72c */
        uint32_t v_ = 0x9ee72cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56dcu;  /* 009999fa MOV ECX,0xad56dc */
    {   /* 009999ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999a04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9999ffu; recomp_jump(c, 0x999a04u); return;
}
__attribute__((noinline)) void fn_00999a04(X86 *RECOMP_CTX c) {
    {   /* 00999a04 PUSH 0x9de100 */
        uint32_t v_ = 0x9de100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999a0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999a09u; recomp_jump(c, 0x999a0eu); return;
}
__attribute__((noinline)) void fn_00999a0e(X86 *RECOMP_CTX c) {
    {   /* 00999a0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999a0f RET */
}
__attribute__((noinline)) void fn_00999a10(X86 *RECOMP_CTX c) {
    {   /* 00999a10 PUSH 0x9ee764 */
        uint32_t v_ = 0x9ee764u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a15 PUSH 0x9ee74c */
        uint32_t v_ = 0x9ee74cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5668u;  /* 00999a1a MOV ECX,0xad5668 */
    {   /* 00999a1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999a24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999a1fu; recomp_jump(c, 0x999a24u); return;
}
__attribute__((noinline)) void fn_00999a24(X86 *RECOMP_CTX c) {
    {   /* 00999a24 PUSH 0x9de110 */
        uint32_t v_ = 0x9de110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999a2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999a29u; recomp_jump(c, 0x999a2eu); return;
}
__attribute__((noinline)) void fn_00999a2e(X86 *RECOMP_CTX c) {
    {   /* 00999a2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999a2f RET */
}
__attribute__((noinline)) void fn_00999a30(X86 *RECOMP_CTX c) {
    {   /* 00999a30 PUSH 0x9ee784 */
        uint32_t v_ = 0x9ee784u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a35 PUSH 0x9ee76c */
        uint32_t v_ = 0x9ee76cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad565cu;  /* 00999a3a MOV ECX,0xad565c */
    {   /* 00999a3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999a44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999a3fu; recomp_jump(c, 0x999a44u); return;
}
__attribute__((noinline)) void fn_00999a44(X86 *RECOMP_CTX c) {
    {   /* 00999a44 PUSH 0x9de120 */
        uint32_t v_ = 0x9de120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999a4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999a49u; recomp_jump(c, 0x999a4eu); return;
}
__attribute__((noinline)) void fn_00999a4e(X86 *RECOMP_CTX c) {
    {   /* 00999a4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999a4f RET */
}
__attribute__((noinline)) void fn_00999a50(X86 *RECOMP_CTX c) {
    {   /* 00999a50 PUSH 0x9ee7a4 */
        uint32_t v_ = 0x9ee7a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a55 PUSH 0x9ee78c */
        uint32_t v_ = 0x9ee78cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56c8u;  /* 00999a5a MOV ECX,0xad56c8 */
    {   /* 00999a5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999a64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999a5fu; recomp_jump(c, 0x999a64u); return;
}
__attribute__((noinline)) void fn_00999a64(X86 *RECOMP_CTX c) {
    {   /* 00999a64 PUSH 0x9de130 */
        uint32_t v_ = 0x9de130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999a6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999a69u; recomp_jump(c, 0x999a6eu); return;
}
__attribute__((noinline)) void fn_00999a6e(X86 *RECOMP_CTX c) {
    {   /* 00999a6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999a6f RET */
}
__attribute__((noinline)) void fn_00999a70(X86 *RECOMP_CTX c) {
    {   /* 00999a70 PUSH 0x9ee7c4 */
        uint32_t v_ = 0x9ee7c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a75 PUSH 0x9ee7ac */
        uint32_t v_ = 0x9ee7acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad56e8u;  /* 00999a7a MOV ECX,0xad56e8 */
    {   /* 00999a7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999a84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999a7fu; recomp_jump(c, 0x999a84u); return;
}
__attribute__((noinline)) void fn_00999a84(X86 *RECOMP_CTX c) {
    {   /* 00999a84 PUSH 0x9de140 */
        uint32_t v_ = 0x9de140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999a8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999a89u; recomp_jump(c, 0x999a8eu); return;
}
__attribute__((noinline)) void fn_00999a8e(X86 *RECOMP_CTX c) {
    {   /* 00999a8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999a8f RET */
}
__attribute__((noinline)) void fn_00999a90(X86 *RECOMP_CTX c) {
    {   /* 00999a90 PUSH 0x9ee7e0 */
        uint32_t v_ = 0x9ee7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999a95 PUSH 0x9ee7cc */
        uint32_t v_ = 0x9ee7ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5704u;  /* 00999a9a MOV ECX,0xad5704 */
    {   /* 00999a9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999aa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999a9fu; recomp_jump(c, 0x999aa4u); return;
}
__attribute__((noinline)) void fn_00999aa4(X86 *RECOMP_CTX c) {
    {   /* 00999aa4 PUSH 0x9de150 */
        uint32_t v_ = 0x9de150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999aa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999aaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999aa9u; recomp_jump(c, 0x999aaeu); return;
}
__attribute__((noinline)) void fn_00999aae(X86 *RECOMP_CTX c) {
    {   /* 00999aae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999aaf RET */
}
__attribute__((noinline)) void fn_00999ab0(X86 *RECOMP_CTX c) {
    {   /* 00999ab0 PUSH 0x9eea04 */
        uint32_t v_ = 0x9eea04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ab5 PUSH 0x9ee9e4 */
        uint32_t v_ = 0x9ee9e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5710u;  /* 00999aba MOV ECX,0xad5710 */
    {   /* 00999abf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ac4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999abfu; recomp_jump(c, 0x999ac4u); return;
}
__attribute__((noinline)) void fn_00999ac4(X86 *RECOMP_CTX c) {
    {   /* 00999ac4 PUSH 0x9de160 */
        uint32_t v_ = 0x9de160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ac9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999aceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999ac9u; recomp_jump(c, 0x999aceu); return;
}
__attribute__((noinline)) void fn_00999ace(X86 *RECOMP_CTX c) {
    {   /* 00999ace POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999acf RET */
}
__attribute__((noinline)) void fn_00999ad0(X86 *RECOMP_CTX c) {
    {   /* 00999ad0 PUSH 0x9eea30 */
        uint32_t v_ = 0x9eea30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ad5 PUSH 0x9eea10 */
        uint32_t v_ = 0x9eea10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5720u;  /* 00999ada MOV ECX,0xad5720 */
    {   /* 00999adf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ae4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999adfu; recomp_jump(c, 0x999ae4u); return;
}
__attribute__((noinline)) void fn_00999ae4(X86 *RECOMP_CTX c) {
    {   /* 00999ae4 PUSH 0x9de170 */
        uint32_t v_ = 0x9de170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ae9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999aeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999ae9u; recomp_jump(c, 0x999aeeu); return;
}
__attribute__((noinline)) void fn_00999aee(X86 *RECOMP_CTX c) {
    {   /* 00999aee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999aef RET */
}
__attribute__((noinline)) void fn_00999af0(X86 *RECOMP_CTX c) {
    {   /* 00999af0 PUSH 0x9eea4c */
        uint32_t v_ = 0x9eea4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999af5 PUSH 0x9eea3c */
        uint32_t v_ = 0x9eea3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5718u;  /* 00999afa MOV ECX,0xad5718 */
    {   /* 00999aff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999affu; recomp_jump(c, 0x999b04u); return;
}
__attribute__((noinline)) void fn_00999b04(X86 *RECOMP_CTX c) {
    {   /* 00999b04 PUSH 0x9de180 */
        uint32_t v_ = 0x9de180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999b09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999b0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999b09u; recomp_jump(c, 0x999b0eu); return;
}
__attribute__((noinline)) void fn_00999b0e(X86 *RECOMP_CTX c) {
    {   /* 00999b0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b0f RET */
}
__attribute__((noinline)) void fn_00999b10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5728u;  /* 00999b10 MOV ECX,0xad5728 */
    {   /* 00999b15 CALL 0x417dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b1au);
        recomp_call(c, 0x417dd0u);
    }
    c->eip = 0x999b15u; recomp_jump(c, 0x999b1au); return;
}
__attribute__((noinline)) void fn_00999b1a(X86 *RECOMP_CTX c) {
    {   /* 00999b1a PUSH 0x9de190 */
        uint32_t v_ = 0x9de190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999b1f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999b24u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999b1fu; recomp_jump(c, 0x999b24u); return;
}
__attribute__((noinline)) void fn_00999b24(X86 *RECOMP_CTX c) {
    {   /* 00999b24 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b25 RET */
}
__attribute__((noinline)) void fn_00999b30(X86 *RECOMP_CTX c) {
    {   /* 00999b30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x999b30u; recomp_jump(c, 0x999b35u); return;
}
__attribute__((noinline)) void fn_00999b35(X86 *RECOMP_CTX c) {
    wr32(0xad576cu, (uint32_t)(c->r[0]));  /* 00999b35 MOV dword ptr [0xad576c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b3a RET */
}
__attribute__((noinline)) void fn_00999b40(X86 *RECOMP_CTX c) {
    {   /* 00999b40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x999b40u; recomp_jump(c, 0x999b45u); return;
}
__attribute__((noinline)) void fn_00999b45(X86 *RECOMP_CTX c) {
    wr32(0xad5748u, (uint32_t)(c->r[0]));  /* 00999b45 MOV dword ptr [0xad5748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b4a RET */
}
__attribute__((noinline)) void fn_00999b50(X86 *RECOMP_CTX c) {
    {   /* 00999b50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x999b50u; recomp_jump(c, 0x999b55u); return;
}
__attribute__((noinline)) void fn_00999b55(X86 *RECOMP_CTX c) {
    wr32(0xad5760u, (uint32_t)(c->r[0]));  /* 00999b55 MOV dword ptr [0xad5760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b5a RET */
}
__attribute__((noinline)) void fn_00999b60(X86 *RECOMP_CTX c) {
    {   /* 00999b60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x999b60u; recomp_jump(c, 0x999b65u); return;
}
__attribute__((noinline)) void fn_00999b65(X86 *RECOMP_CTX c) {
    wr32(0xad57b8u, (uint32_t)(c->r[0]));  /* 00999b65 MOV dword ptr [0xad57b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b6a RET */
}
__attribute__((noinline)) void fn_00999b70(X86 *RECOMP_CTX c) {
    {   /* 00999b70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x999b70u; recomp_jump(c, 0x999b75u); return;
}
__attribute__((noinline)) void fn_00999b75(X86 *RECOMP_CTX c) {
    wr32(0xad5784u, (uint32_t)(c->r[0]));  /* 00999b75 MOV dword ptr [0xad5784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b7a RET */
}
__attribute__((noinline)) void fn_00999b80(X86 *RECOMP_CTX c) {
    {   /* 00999b80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x999b80u; recomp_jump(c, 0x999b85u); return;
}
__attribute__((noinline)) void fn_00999b85(X86 *RECOMP_CTX c) {
    wr32(0xad5744u, (uint32_t)(c->r[0]));  /* 00999b85 MOV dword ptr [0xad5744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b8a RET */
}
__attribute__((noinline)) void fn_00999b90(X86 *RECOMP_CTX c) {
    {   /* 00999b90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x999b95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x999b90u; recomp_jump(c, 0x999b95u); return;
}
__attribute__((noinline)) void fn_00999b95(X86 *RECOMP_CTX c) {
    wr32(0xad57ccu, (uint32_t)(c->r[0]));  /* 00999b95 MOV dword ptr [0xad57cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999b9a RET */
}
__attribute__((noinline)) void fn_00999ba0(X86 *RECOMP_CTX c) {
    {   /* 00999ba0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ba5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x999ba0u; recomp_jump(c, 0x999ba5u); return;
}
__attribute__((noinline)) void fn_00999ba5(X86 *RECOMP_CTX c) {
    wr32(0xad5750u, (uint32_t)(c->r[0]));  /* 00999ba5 MOV dword ptr [0xad5750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999baa RET */
}
__attribute__((noinline)) void fn_00999bb0(X86 *RECOMP_CTX c) {
    {   /* 00999bb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x999bb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x999bb0u; recomp_jump(c, 0x999bb5u); return;
}
__attribute__((noinline)) void fn_00999bb5(X86 *RECOMP_CTX c) {
    wr32(0xad5758u, (uint32_t)(c->r[0]));  /* 00999bb5 MOV dword ptr [0xad5758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999bba RET */
}
__attribute__((noinline)) void fn_00999bc0(X86 *RECOMP_CTX c) {
    {   /* 00999bc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x999bc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x999bc0u; recomp_jump(c, 0x999bc5u); return;
}
__attribute__((noinline)) void fn_00999bc5(X86 *RECOMP_CTX c) {
    wr32(0xad57d0u, (uint32_t)(c->r[0]));  /* 00999bc5 MOV dword ptr [0xad57d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999bca RET */
}
__attribute__((noinline)) void fn_00999bd0(X86 *RECOMP_CTX c) {
    {   /* 00999bd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999bd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x999bd0u; recomp_jump(c, 0x999bd5u); return;
}
__attribute__((noinline)) void fn_00999bd5(X86 *RECOMP_CTX c) {
    wr32(0xad57b0u, (uint32_t)(c->r[0]));  /* 00999bd5 MOV dword ptr [0xad57b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999bda RET */
}
__attribute__((noinline)) void fn_00999be0(X86 *RECOMP_CTX c) {
    {   /* 00999be0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x999be5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x999be0u; recomp_jump(c, 0x999be5u); return;
}
__attribute__((noinline)) void fn_00999be5(X86 *RECOMP_CTX c) {
    wr32(0xad5754u, (uint32_t)(c->r[0]));  /* 00999be5 MOV dword ptr [0xad5754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999bea RET */
}
__attribute__((noinline)) void fn_00999bf0(X86 *RECOMP_CTX c) {
    {   /* 00999bf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999bf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x999bf0u; recomp_jump(c, 0x999bf5u); return;
}
__attribute__((noinline)) void fn_00999bf5(X86 *RECOMP_CTX c) {
    wr32(0xad57c8u, (uint32_t)(c->r[0]));  /* 00999bf5 MOV dword ptr [0xad57c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999bfa RET */
}
__attribute__((noinline)) void fn_00999c00(X86 *RECOMP_CTX c) {
    {   /* 00999c00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x999c00u; recomp_jump(c, 0x999c05u); return;
}
__attribute__((noinline)) void fn_00999c05(X86 *RECOMP_CTX c) {
    wr32(0xad574cu, (uint32_t)(c->r[0]));  /* 00999c05 MOV dword ptr [0xad574c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c0a RET */
}
__attribute__((noinline)) void fn_00999c10(X86 *RECOMP_CTX c) {
    {   /* 00999c10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x999c10u; recomp_jump(c, 0x999c15u); return;
}
__attribute__((noinline)) void fn_00999c15(X86 *RECOMP_CTX c) {
    wr32(0xad5770u, (uint32_t)(c->r[0]));  /* 00999c15 MOV dword ptr [0xad5770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c1a RET */
}
__attribute__((noinline)) void fn_00999c20(X86 *RECOMP_CTX c) {
    {   /* 00999c20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x999c20u; recomp_jump(c, 0x999c25u); return;
}
__attribute__((noinline)) void fn_00999c25(X86 *RECOMP_CTX c) {
    wr32(0xad5790u, (uint32_t)(c->r[0]));  /* 00999c25 MOV dword ptr [0xad5790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c2a RET */
}
__attribute__((noinline)) void fn_00999c30(X86 *RECOMP_CTX c) {
    {   /* 00999c30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x999c30u; recomp_jump(c, 0x999c35u); return;
}
__attribute__((noinline)) void fn_00999c35(X86 *RECOMP_CTX c) {
    wr32(0xad578cu, (uint32_t)(c->r[0]));  /* 00999c35 MOV dword ptr [0xad578c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c3a RET */
}
__attribute__((noinline)) void fn_00999c40(X86 *RECOMP_CTX c) {
    {   /* 00999c40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x999c40u; recomp_jump(c, 0x999c45u); return;
}
__attribute__((noinline)) void fn_00999c45(X86 *RECOMP_CTX c) {
    wr32(0xad57acu, (uint32_t)(c->r[0]));  /* 00999c45 MOV dword ptr [0xad57ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c4a RET */
}
__attribute__((noinline)) void fn_00999c50(X86 *RECOMP_CTX c) {
    {   /* 00999c50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x999c50u; recomp_jump(c, 0x999c55u); return;
}
__attribute__((noinline)) void fn_00999c55(X86 *RECOMP_CTX c) {
    wr32(0xad5788u, (uint32_t)(c->r[0]));  /* 00999c55 MOV dword ptr [0xad5788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c5a RET */
}
__attribute__((noinline)) void fn_00999c60(X86 *RECOMP_CTX c) {
    {   /* 00999c60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x999c60u; recomp_jump(c, 0x999c65u); return;
}
__attribute__((noinline)) void fn_00999c65(X86 *RECOMP_CTX c) {
    wr32(0xad575cu, (uint32_t)(c->r[0]));  /* 00999c65 MOV dword ptr [0xad575c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c6a RET */
}
__attribute__((noinline)) void fn_00999c70(X86 *RECOMP_CTX c) {
    {   /* 00999c70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999c75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x999c70u; recomp_jump(c, 0x999c75u); return;
}
__attribute__((noinline)) void fn_00999c75(X86 *RECOMP_CTX c) {
    wr32(0xad57b4u, (uint32_t)(c->r[0]));  /* 00999c75 MOV dword ptr [0xad57b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999c7a RET */
}
__attribute__((noinline)) void fn_00999c80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad57bcu;  /* 00999c80 MOV ECX,0xad57bc */
    c->eip = 0x999c85u; recomp_jump(c, 0x6f0c20u); return;  /* 00999c85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00999c90(X86 *RECOMP_CTX c) {
    {   /* 00999c90 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999c95 PUSH 0x9efe38 */
        uint32_t v_ = 0x9efe38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad579cu;  /* 00999c9a MOV ECX,0xad579c */
    {   /* 00999c9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ca4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999c9fu; recomp_jump(c, 0x999ca4u); return;
}
__attribute__((noinline)) void fn_00999ca4(X86 *RECOMP_CTX c) {
    {   /* 00999ca4 PUSH 0x9de1a0 */
        uint32_t v_ = 0x9de1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ca9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999caeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999ca9u; recomp_jump(c, 0x999caeu); return;
}
__attribute__((noinline)) void fn_00999cae(X86 *RECOMP_CTX c) {
    {   /* 00999cae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999caf RET */
}
__attribute__((noinline)) void fn_00999cb0(X86 *RECOMP_CTX c) {
    {   /* 00999cb0 PUSH 0x9efe6c */
        uint32_t v_ = 0x9efe6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999cb5 PUSH 0x9efe4c */
        uint32_t v_ = 0x9efe4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad57a4u;  /* 00999cba MOV ECX,0xad57a4 */
    {   /* 00999cbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999cc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999cbfu; recomp_jump(c, 0x999cc4u); return;
}
__attribute__((noinline)) void fn_00999cc4(X86 *RECOMP_CTX c) {
    {   /* 00999cc4 PUSH 0x9de1b0 */
        uint32_t v_ = 0x9de1b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999cc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999cceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999cc9u; recomp_jump(c, 0x999cceu); return;
}
__attribute__((noinline)) void fn_00999cce(X86 *RECOMP_CTX c) {
    {   /* 00999cce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999ccf RET */
}
__attribute__((noinline)) void fn_00999cd0(X86 *RECOMP_CTX c) {
    {   /* 00999cd0 PUSH 0x9efea8 */
        uint32_t v_ = 0x9efea8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999cd5 PUSH 0x9efe8c */
        uint32_t v_ = 0x9efe8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5774u;  /* 00999cda MOV ECX,0xad5774 */
    {   /* 00999cdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ce4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999cdfu; recomp_jump(c, 0x999ce4u); return;
}
__attribute__((noinline)) void fn_00999ce4(X86 *RECOMP_CTX c) {
    {   /* 00999ce4 PUSH 0x9de1c0 */
        uint32_t v_ = 0x9de1c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ce9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999ceeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999ce9u; recomp_jump(c, 0x999ceeu); return;
}
__attribute__((noinline)) void fn_00999cee(X86 *RECOMP_CTX c) {
    {   /* 00999cee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999cef RET */
}
__attribute__((noinline)) void fn_00999cf0(X86 *RECOMP_CTX c) {
    {   /* 00999cf0 PUSH 0x9efed8 */
        uint32_t v_ = 0x9efed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999cf5 PUSH 0x9efec4 */
        uint32_t v_ = 0x9efec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad573cu;  /* 00999cfa MOV ECX,0xad573c */
    {   /* 00999cff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999d04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999cffu; recomp_jump(c, 0x999d04u); return;
}
__attribute__((noinline)) void fn_00999d04(X86 *RECOMP_CTX c) {
    {   /* 00999d04 PUSH 0x9de1d0 */
        uint32_t v_ = 0x9de1d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999d0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999d09u; recomp_jump(c, 0x999d0eu); return;
}
__attribute__((noinline)) void fn_00999d0e(X86 *RECOMP_CTX c) {
    {   /* 00999d0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999d0f RET */
}
__attribute__((noinline)) void fn_00999d10(X86 *RECOMP_CTX c) {
    {   /* 00999d10 PUSH 0x9eff08 */
        uint32_t v_ = 0x9eff08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d15 PUSH 0x9efef4 */
        uint32_t v_ = 0x9efef4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5794u;  /* 00999d1a MOV ECX,0xad5794 */
    {   /* 00999d1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999d24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999d1fu; recomp_jump(c, 0x999d24u); return;
}
__attribute__((noinline)) void fn_00999d24(X86 *RECOMP_CTX c) {
    {   /* 00999d24 PUSH 0x9de1e0 */
        uint32_t v_ = 0x9de1e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999d2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999d29u; recomp_jump(c, 0x999d2eu); return;
}
__attribute__((noinline)) void fn_00999d2e(X86 *RECOMP_CTX c) {
    {   /* 00999d2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999d2f RET */
}
__attribute__((noinline)) void fn_00999d30(X86 *RECOMP_CTX c) {
    {   /* 00999d30 PUSH 0x9eff50 */
        uint32_t v_ = 0x9eff50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d35 PUSH 0x9eff30 */
        uint32_t v_ = 0x9eff30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad577cu;  /* 00999d3a MOV ECX,0xad577c */
    {   /* 00999d3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999d44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999d3fu; recomp_jump(c, 0x999d44u); return;
}
__attribute__((noinline)) void fn_00999d44(X86 *RECOMP_CTX c) {
    {   /* 00999d44 PUSH 0x9de1f0 */
        uint32_t v_ = 0x9de1f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999d4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999d49u; recomp_jump(c, 0x999d4eu); return;
}
__attribute__((noinline)) void fn_00999d4e(X86 *RECOMP_CTX c) {
    {   /* 00999d4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999d4f RET */
}
__attribute__((noinline)) void fn_00999d50(X86 *RECOMP_CTX c) {
    {   /* 00999d50 PUSH 0x9eff98 */
        uint32_t v_ = 0x9eff98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d55 PUSH 0x9eff7c */
        uint32_t v_ = 0x9eff7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5764u;  /* 00999d5a MOV ECX,0xad5764 */
    {   /* 00999d5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999d64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999d5fu; recomp_jump(c, 0x999d64u); return;
}
__attribute__((noinline)) void fn_00999d64(X86 *RECOMP_CTX c) {
    {   /* 00999d64 PUSH 0x9de200 */
        uint32_t v_ = 0x9de200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999d6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999d69u; recomp_jump(c, 0x999d6eu); return;
}
__attribute__((noinline)) void fn_00999d6e(X86 *RECOMP_CTX c) {
    {   /* 00999d6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999d6f RET */
}
__attribute__((noinline)) void fn_00999d70(X86 *RECOMP_CTX c) {
    {   /* 00999d70 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d72 PUSH 0x9effc4 */
        uint32_t v_ = 0x9effc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad57c0u;  /* 00999d77 MOV ECX,0xad57c0 */
    {   /* 00999d7c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x999d81u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x999d7cu; recomp_jump(c, 0x999d81u); return;
}
__attribute__((noinline)) void fn_00999d81(X86 *RECOMP_CTX c) {
    {   /* 00999d81 PUSH 0x9de210 */
        uint32_t v_ = 0x9de210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999d86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999d8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999d86u; recomp_jump(c, 0x999d8bu); return;
}
__attribute__((noinline)) void fn_00999d8b(X86 *RECOMP_CTX c) {
    {   /* 00999d8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999d8c RET */
}
__attribute__((noinline)) void fn_00999d90(X86 *RECOMP_CTX c) {
    {   /* 00999d90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999d95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x999d90u; recomp_jump(c, 0x999d95u); return;
}
__attribute__((noinline)) void fn_00999d95(X86 *RECOMP_CTX c) {
    wr32(0xad58bcu, (uint32_t)(c->r[0]));  /* 00999d95 MOV dword ptr [0xad58bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999d9a RET */
}
__attribute__((noinline)) void fn_00999da0(X86 *RECOMP_CTX c) {
    {   /* 00999da0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x999da5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x999da0u; recomp_jump(c, 0x999da5u); return;
}
__attribute__((noinline)) void fn_00999da5(X86 *RECOMP_CTX c) {
    wr32(0xad5878u, (uint32_t)(c->r[0]));  /* 00999da5 MOV dword ptr [0xad5878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999daa RET */
}
__attribute__((noinline)) void fn_00999db0(X86 *RECOMP_CTX c) {
    {   /* 00999db0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999db5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x999db0u; recomp_jump(c, 0x999db5u); return;
}
__attribute__((noinline)) void fn_00999db5(X86 *RECOMP_CTX c) {
    wr32(0xad58b0u, (uint32_t)(c->r[0]));  /* 00999db5 MOV dword ptr [0xad58b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999dba RET */
}
__attribute__((noinline)) void fn_00999dc0(X86 *RECOMP_CTX c) {
    {   /* 00999dc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x999dc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x999dc0u; recomp_jump(c, 0x999dc5u); return;
}
__attribute__((noinline)) void fn_00999dc5(X86 *RECOMP_CTX c) {
    wr32(0xad5998u, (uint32_t)(c->r[0]));  /* 00999dc5 MOV dword ptr [0xad5998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999dca RET */
}
__attribute__((noinline)) void fn_00999dd0(X86 *RECOMP_CTX c) {
    {   /* 00999dd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x999dd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x999dd0u; recomp_jump(c, 0x999dd5u); return;
}
__attribute__((noinline)) void fn_00999dd5(X86 *RECOMP_CTX c) {
    wr32(0xad58f4u, (uint32_t)(c->r[0]));  /* 00999dd5 MOV dword ptr [0xad58f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999dda RET */
}
__attribute__((noinline)) void fn_00999de0(X86 *RECOMP_CTX c) {
    {   /* 00999de0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999de5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x999de0u; recomp_jump(c, 0x999de5u); return;
}
__attribute__((noinline)) void fn_00999de5(X86 *RECOMP_CTX c) {
    wr32(0xad586cu, (uint32_t)(c->r[0]));  /* 00999de5 MOV dword ptr [0xad586c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999dea RET */
}
__attribute__((noinline)) void fn_00999df0(X86 *RECOMP_CTX c) {
    {   /* 00999df0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x999df5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x999df0u; recomp_jump(c, 0x999df5u); return;
}
__attribute__((noinline)) void fn_00999df5(X86 *RECOMP_CTX c) {
    wr32(0xad59d4u, (uint32_t)(c->r[0]));  /* 00999df5 MOV dword ptr [0xad59d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999dfa RET */
}
__attribute__((noinline)) void fn_00999e00(X86 *RECOMP_CTX c) {
    {   /* 00999e00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x999e00u; recomp_jump(c, 0x999e05u); return;
}
__attribute__((noinline)) void fn_00999e05(X86 *RECOMP_CTX c) {
    wr32(0xad5890u, (uint32_t)(c->r[0]));  /* 00999e05 MOV dword ptr [0xad5890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e0a RET */
}
__attribute__((noinline)) void fn_00999e10(X86 *RECOMP_CTX c) {
    {   /* 00999e10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x999e10u; recomp_jump(c, 0x999e15u); return;
}
__attribute__((noinline)) void fn_00999e15(X86 *RECOMP_CTX c) {
    wr32(0xad5898u, (uint32_t)(c->r[0]));  /* 00999e15 MOV dword ptr [0xad5898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e1a RET */
}
__attribute__((noinline)) void fn_00999e20(X86 *RECOMP_CTX c) {
    {   /* 00999e20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x999e20u; recomp_jump(c, 0x999e25u); return;
}
__attribute__((noinline)) void fn_00999e25(X86 *RECOMP_CTX c) {
    wr32(0xad59e0u, (uint32_t)(c->r[0]));  /* 00999e25 MOV dword ptr [0xad59e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e2a RET */
}
__attribute__((noinline)) void fn_00999e30(X86 *RECOMP_CTX c) {
    {   /* 00999e30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x999e30u; recomp_jump(c, 0x999e35u); return;
}
__attribute__((noinline)) void fn_00999e35(X86 *RECOMP_CTX c) {
    wr32(0xad5988u, (uint32_t)(c->r[0]));  /* 00999e35 MOV dword ptr [0xad5988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e3a RET */
}
__attribute__((noinline)) void fn_00999e40(X86 *RECOMP_CTX c) {
    {   /* 00999e40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x999e40u; recomp_jump(c, 0x999e45u); return;
}
__attribute__((noinline)) void fn_00999e45(X86 *RECOMP_CTX c) {
    wr32(0xad5894u, (uint32_t)(c->r[0]));  /* 00999e45 MOV dword ptr [0xad5894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e4a RET */
}
__attribute__((noinline)) void fn_00999e50(X86 *RECOMP_CTX c) {
    {   /* 00999e50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x999e50u; recomp_jump(c, 0x999e55u); return;
}
__attribute__((noinline)) void fn_00999e55(X86 *RECOMP_CTX c) {
    wr32(0xad59c8u, (uint32_t)(c->r[0]));  /* 00999e55 MOV dword ptr [0xad59c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e5a RET */
}
__attribute__((noinline)) void fn_00999e60(X86 *RECOMP_CTX c) {
    {   /* 00999e60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x999e60u; recomp_jump(c, 0x999e65u); return;
}
__attribute__((noinline)) void fn_00999e65(X86 *RECOMP_CTX c) {
    wr32(0xad587cu, (uint32_t)(c->r[0]));  /* 00999e65 MOV dword ptr [0xad587c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e6a RET */
}
__attribute__((noinline)) void fn_00999e70(X86 *RECOMP_CTX c) {
    {   /* 00999e70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x999e70u; recomp_jump(c, 0x999e75u); return;
}
__attribute__((noinline)) void fn_00999e75(X86 *RECOMP_CTX c) {
    wr32(0xad58d0u, (uint32_t)(c->r[0]));  /* 00999e75 MOV dword ptr [0xad58d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e7a RET */
}
__attribute__((noinline)) void fn_00999e80(X86 *RECOMP_CTX c) {
    {   /* 00999e80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x999e80u; recomp_jump(c, 0x999e85u); return;
}
__attribute__((noinline)) void fn_00999e85(X86 *RECOMP_CTX c) {
    wr32(0xad5918u, (uint32_t)(c->r[0]));  /* 00999e85 MOV dword ptr [0xad5918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e8a RET */
}
__attribute__((noinline)) void fn_00999e90(X86 *RECOMP_CTX c) {
    {   /* 00999e90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999e95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x999e90u; recomp_jump(c, 0x999e95u); return;
}
__attribute__((noinline)) void fn_00999e95(X86 *RECOMP_CTX c) {
    wr32(0xad5914u, (uint32_t)(c->r[0]));  /* 00999e95 MOV dword ptr [0xad5914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999e9a RET */
}
__attribute__((noinline)) void fn_00999ea0(X86 *RECOMP_CTX c) {
    {   /* 00999ea0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ea5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x999ea0u; recomp_jump(c, 0x999ea5u); return;
}
__attribute__((noinline)) void fn_00999ea5(X86 *RECOMP_CTX c) {
    wr32(0xad5984u, (uint32_t)(c->r[0]));  /* 00999ea5 MOV dword ptr [0xad5984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999eaa RET */
}
__attribute__((noinline)) void fn_00999eb0(X86 *RECOMP_CTX c) {
    {   /* 00999eb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x999eb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x999eb0u; recomp_jump(c, 0x999eb5u); return;
}
__attribute__((noinline)) void fn_00999eb5(X86 *RECOMP_CTX c) {
    wr32(0xad5908u, (uint32_t)(c->r[0]));  /* 00999eb5 MOV dword ptr [0xad5908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999eba RET */
}
__attribute__((noinline)) void fn_00999ec0(X86 *RECOMP_CTX c) {
    {   /* 00999ec0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ec5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x999ec0u; recomp_jump(c, 0x999ec5u); return;
}
__attribute__((noinline)) void fn_00999ec5(X86 *RECOMP_CTX c) {
    wr32(0xad589cu, (uint32_t)(c->r[0]));  /* 00999ec5 MOV dword ptr [0xad589c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999eca RET */
}
__attribute__((noinline)) void fn_00999ed0(X86 *RECOMP_CTX c) {
    {   /* 00999ed0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999ed5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x999ed0u; recomp_jump(c, 0x999ed5u); return;
}
__attribute__((noinline)) void fn_00999ed5(X86 *RECOMP_CTX c) {
    wr32(0xad598cu, (uint32_t)(c->r[0]));  /* 00999ed5 MOV dword ptr [0xad598c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999eda RET */
}
__attribute__((noinline)) void fn_00999ee0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad59acu;  /* 00999ee0 MOV ECX,0xad59ac */
    c->eip = 0x999ee5u; recomp_jump(c, 0x6f0c20u); return;  /* 00999ee5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_00999ef0(X86 *RECOMP_CTX c) {
    {   /* 00999ef0 PUSH 0x9f0470 */
        uint32_t v_ = 0x9f0470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ef5 PUSH 0x9f0458 */
        uint32_t v_ = 0x9f0458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5924u;  /* 00999efa MOV ECX,0xad5924 */
    {   /* 00999eff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999f04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999effu; recomp_jump(c, 0x999f04u); return;
}
__attribute__((noinline)) void fn_00999f04(X86 *RECOMP_CTX c) {
    {   /* 00999f04 PUSH 0x9de220 */
        uint32_t v_ = 0x9de220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999f0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999f09u; recomp_jump(c, 0x999f0eu); return;
}
__attribute__((noinline)) void fn_00999f0e(X86 *RECOMP_CTX c) {
    {   /* 00999f0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999f0f RET */
}
__attribute__((noinline)) void fn_00999f10(X86 *RECOMP_CTX c) {
    {   /* 00999f10 PUSH 0x9f0494 */
        uint32_t v_ = 0x9f0494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f15 PUSH 0x9f047c */
        uint32_t v_ = 0x9f047cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad596cu;  /* 00999f1a MOV ECX,0xad596c */
    {   /* 00999f1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999f24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999f1fu; recomp_jump(c, 0x999f24u); return;
}
__attribute__((noinline)) void fn_00999f24(X86 *RECOMP_CTX c) {
    {   /* 00999f24 PUSH 0x9de230 */
        uint32_t v_ = 0x9de230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999f2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999f29u; recomp_jump(c, 0x999f2eu); return;
}
__attribute__((noinline)) void fn_00999f2e(X86 *RECOMP_CTX c) {
    {   /* 00999f2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999f2f RET */
}
__attribute__((noinline)) void fn_00999f30(X86 *RECOMP_CTX c) {
    {   /* 00999f30 PUSH 0x9f04b8 */
        uint32_t v_ = 0x9f04b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f35 PUSH 0x9f04a0 */
        uint32_t v_ = 0x9f04a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58dcu;  /* 00999f3a MOV ECX,0xad58dc */
    {   /* 00999f3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999f44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999f3fu; recomp_jump(c, 0x999f44u); return;
}
__attribute__((noinline)) void fn_00999f44(X86 *RECOMP_CTX c) {
    {   /* 00999f44 PUSH 0x9de240 */
        uint32_t v_ = 0x9de240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999f4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999f49u; recomp_jump(c, 0x999f4eu); return;
}
__attribute__((noinline)) void fn_00999f4e(X86 *RECOMP_CTX c) {
    {   /* 00999f4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999f4f RET */
}
__attribute__((noinline)) void fn_00999f50(X86 *RECOMP_CTX c) {
    {   /* 00999f50 PUSH 0x9f04dc */
        uint32_t v_ = 0x9f04dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f55 PUSH 0x9f04c4 */
        uint32_t v_ = 0x9f04c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad585cu;  /* 00999f5a MOV ECX,0xad585c */
    {   /* 00999f5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999f64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999f5fu; recomp_jump(c, 0x999f64u); return;
}
__attribute__((noinline)) void fn_00999f64(X86 *RECOMP_CTX c) {
    {   /* 00999f64 PUSH 0x9de250 */
        uint32_t v_ = 0x9de250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999f6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999f69u; recomp_jump(c, 0x999f6eu); return;
}
__attribute__((noinline)) void fn_00999f6e(X86 *RECOMP_CTX c) {
    {   /* 00999f6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999f6f RET */
}
__attribute__((noinline)) void fn_00999f70(X86 *RECOMP_CTX c) {
    {   /* 00999f70 PUSH 0x9f0500 */
        uint32_t v_ = 0x9f0500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f75 PUSH 0x9f04e8 */
        uint32_t v_ = 0x9f04e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5834u;  /* 00999f7a MOV ECX,0xad5834 */
    {   /* 00999f7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999f84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999f7fu; recomp_jump(c, 0x999f84u); return;
}
__attribute__((noinline)) void fn_00999f84(X86 *RECOMP_CTX c) {
    {   /* 00999f84 PUSH 0x9de260 */
        uint32_t v_ = 0x9de260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999f8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999f89u; recomp_jump(c, 0x999f8eu); return;
}
__attribute__((noinline)) void fn_00999f8e(X86 *RECOMP_CTX c) {
    {   /* 00999f8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999f8f RET */
}
__attribute__((noinline)) void fn_00999f90(X86 *RECOMP_CTX c) {
    {   /* 00999f90 PUSH 0x9f0524 */
        uint32_t v_ = 0x9f0524u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999f95 PUSH 0x9f050c */
        uint32_t v_ = 0x9f050cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58d4u;  /* 00999f9a MOV ECX,0xad58d4 */
    {   /* 00999f9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999fa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999f9fu; recomp_jump(c, 0x999fa4u); return;
}
__attribute__((noinline)) void fn_00999fa4(X86 *RECOMP_CTX c) {
    {   /* 00999fa4 PUSH 0x9de270 */
        uint32_t v_ = 0x9de270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999fa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999faeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999fa9u; recomp_jump(c, 0x999faeu); return;
}
__attribute__((noinline)) void fn_00999fae(X86 *RECOMP_CTX c) {
    {   /* 00999fae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999faf RET */
}
__attribute__((noinline)) void fn_00999fb0(X86 *RECOMP_CTX c) {
    {   /* 00999fb0 PUSH 0x9f0540 */
        uint32_t v_ = 0x9f0540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999fb5 PUSH 0x9f0530 */
        uint32_t v_ = 0x9f0530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5870u;  /* 00999fba MOV ECX,0xad5870 */
    {   /* 00999fbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999fc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999fbfu; recomp_jump(c, 0x999fc4u); return;
}
__attribute__((noinline)) void fn_00999fc4(X86 *RECOMP_CTX c) {
    {   /* 00999fc4 PUSH 0x9de280 */
        uint32_t v_ = 0x9de280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999fc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999fceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999fc9u; recomp_jump(c, 0x999fceu); return;
}
__attribute__((noinline)) void fn_00999fce(X86 *RECOMP_CTX c) {
    {   /* 00999fce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999fcf RET */
}
__attribute__((noinline)) void fn_00999fd0(X86 *RECOMP_CTX c) {
    {   /* 00999fd0 PUSH 0x9f055c */
        uint32_t v_ = 0x9f055cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999fd5 PUSH 0x9f0548 */
        uint32_t v_ = 0x9f0548u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad590cu;  /* 00999fda MOV ECX,0xad590c */
    {   /* 00999fdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x999fe4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999fdfu; recomp_jump(c, 0x999fe4u); return;
}
__attribute__((noinline)) void fn_00999fe4(X86 *RECOMP_CTX c) {
    {   /* 00999fe4 PUSH 0x9de290 */
        uint32_t v_ = 0x9de290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999fe9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x999feeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x999fe9u; recomp_jump(c, 0x999feeu); return;
}
__attribute__((noinline)) void fn_00999fee(X86 *RECOMP_CTX c) {
    {   /* 00999fee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00999fef RET */
}
__attribute__((noinline)) void fn_00999ff0(X86 *RECOMP_CTX c) {
    {   /* 00999ff0 PUSH 0x9f0578 */
        uint32_t v_ = 0x9f0578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00999ff5 PUSH 0x9f0564 */
        uint32_t v_ = 0x9f0564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5854u;  /* 00999ffa MOV ECX,0xad5854 */
    {   /* 00999fff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a004u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x999fffu; recomp_jump(c, 0x99a004u); return;
}
__attribute__((noinline)) void fn_0099a004(X86 *RECOMP_CTX c) {
    {   /* 0099a004 PUSH 0x9de2a0 */
        uint32_t v_ = 0x9de2a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a009 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a00eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a009u; recomp_jump(c, 0x99a00eu); return;
}
__attribute__((noinline)) void fn_0099a00e(X86 *RECOMP_CTX c) {
    {   /* 0099a00e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a00f RET */
}
__attribute__((noinline)) void fn_0099a010(X86 *RECOMP_CTX c) {
    {   /* 0099a010 PUSH 0x9f0598 */
        uint32_t v_ = 0x9f0598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a015 PUSH 0x9f0580 */
        uint32_t v_ = 0x9f0580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad59c0u;  /* 0099a01a MOV ECX,0xad59c0 */
    {   /* 0099a01f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a024u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a01fu; recomp_jump(c, 0x99a024u); return;
}
__attribute__((noinline)) void fn_0099a024(X86 *RECOMP_CTX c) {
    {   /* 0099a024 PUSH 0x9de2b0 */
        uint32_t v_ = 0x9de2b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a029 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a02eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a029u; recomp_jump(c, 0x99a02eu); return;
}
__attribute__((noinline)) void fn_0099a02e(X86 *RECOMP_CTX c) {
    {   /* 0099a02e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a02f RET */
}
__attribute__((noinline)) void fn_0099a030(X86 *RECOMP_CTX c) {
    {   /* 0099a030 PUSH 0x9f05b8 */
        uint32_t v_ = 0x9f05b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a035 PUSH 0x9f05a8 */
        uint32_t v_ = 0x9f05a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad583cu;  /* 0099a03a MOV ECX,0xad583c */
    {   /* 0099a03f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a044u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a03fu; recomp_jump(c, 0x99a044u); return;
}
__attribute__((noinline)) void fn_0099a044(X86 *RECOMP_CTX c) {
    {   /* 0099a044 PUSH 0x9de2c0 */
        uint32_t v_ = 0x9de2c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a049 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a04eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a049u; recomp_jump(c, 0x99a04eu); return;
}
__attribute__((noinline)) void fn_0099a04e(X86 *RECOMP_CTX c) {
    {   /* 0099a04e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a04f RET */
}
__attribute__((noinline)) void fn_0099a050(X86 *RECOMP_CTX c) {
    {   /* 0099a050 PUSH 0x9f05d4 */
        uint32_t v_ = 0x9f05d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a055 PUSH 0x9f05c0 */
        uint32_t v_ = 0x9f05c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5954u;  /* 0099a05a MOV ECX,0xad5954 */
    {   /* 0099a05f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a064u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a05fu; recomp_jump(c, 0x99a064u); return;
}
__attribute__((noinline)) void fn_0099a064(X86 *RECOMP_CTX c) {
    {   /* 0099a064 PUSH 0x9de2d0 */
        uint32_t v_ = 0x9de2d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a069 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a06eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a069u; recomp_jump(c, 0x99a06eu); return;
}
__attribute__((noinline)) void fn_0099a06e(X86 *RECOMP_CTX c) {
    {   /* 0099a06e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a06f RET */
}
__attribute__((noinline)) void fn_0099a070(X86 *RECOMP_CTX c) {
    {   /* 0099a070 PUSH 0x9f05f4 */
        uint32_t v_ = 0x9f05f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a075 PUSH 0x9f05dc */
        uint32_t v_ = 0x9f05dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5888u;  /* 0099a07a MOV ECX,0xad5888 */
    {   /* 0099a07f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a084u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a07fu; recomp_jump(c, 0x99a084u); return;
}
__attribute__((noinline)) void fn_0099a084(X86 *RECOMP_CTX c) {
    {   /* 0099a084 PUSH 0x9de2e0 */
        uint32_t v_ = 0x9de2e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a089 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a08eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a089u; recomp_jump(c, 0x99a08eu); return;
}
__attribute__((noinline)) void fn_0099a08e(X86 *RECOMP_CTX c) {
    {   /* 0099a08e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a08f RET */
}
__attribute__((noinline)) void fn_0099a090(X86 *RECOMP_CTX c) {
    {   /* 0099a090 PUSH 0x9f0614 */
        uint32_t v_ = 0x9f0614u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a095 PUSH 0x9f0600 */
        uint32_t v_ = 0x9f0600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5944u;  /* 0099a09a MOV ECX,0xad5944 */
    {   /* 0099a09f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a0a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a09fu; recomp_jump(c, 0x99a0a4u); return;
}
__attribute__((noinline)) void fn_0099a0a4(X86 *RECOMP_CTX c) {
    {   /* 0099a0a4 PUSH 0x9de2f0 */
        uint32_t v_ = 0x9de2f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a0a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a0aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a0a9u; recomp_jump(c, 0x99a0aeu); return;
}
__attribute__((noinline)) void fn_0099a0ae(X86 *RECOMP_CTX c) {
    {   /* 0099a0ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a0af RET */
}
__attribute__((noinline)) void fn_0099a0b0(X86 *RECOMP_CTX c) {
    {   /* 0099a0b0 PUSH 0x9f0630 */
        uint32_t v_ = 0x9f0630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a0b5 PUSH 0x9f061c */
        uint32_t v_ = 0x9f061cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58a0u;  /* 0099a0ba MOV ECX,0xad58a0 */
    {   /* 0099a0bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a0c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a0bfu; recomp_jump(c, 0x99a0c4u); return;
}
__attribute__((noinline)) void fn_0099a0c4(X86 *RECOMP_CTX c) {
    {   /* 0099a0c4 PUSH 0x9de300 */
        uint32_t v_ = 0x9de300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a0c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a0ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a0c9u; recomp_jump(c, 0x99a0ceu); return;
}
__attribute__((noinline)) void fn_0099a0ce(X86 *RECOMP_CTX c) {
    {   /* 0099a0ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a0cf RET */
}
__attribute__((noinline)) void fn_0099a0d0(X86 *RECOMP_CTX c) {
    {   /* 0099a0d0 PUSH 0x9f064c */
        uint32_t v_ = 0x9f064cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a0d5 PUSH 0x9f063c */
        uint32_t v_ = 0x9f063cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad597cu;  /* 0099a0da MOV ECX,0xad597c */
    {   /* 0099a0df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a0e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a0dfu; recomp_jump(c, 0x99a0e4u); return;
}
__attribute__((noinline)) void fn_0099a0e4(X86 *RECOMP_CTX c) {
    {   /* 0099a0e4 PUSH 0x9de310 */
        uint32_t v_ = 0x9de310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a0e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a0eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a0e9u; recomp_jump(c, 0x99a0eeu); return;
}
__attribute__((noinline)) void fn_0099a0ee(X86 *RECOMP_CTX c) {
    {   /* 0099a0ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a0ef RET */
}
__attribute__((noinline)) void fn_0099a0f0(X86 *RECOMP_CTX c) {
    {   /* 0099a0f0 PUSH 0x9f066c */
        uint32_t v_ = 0x9f066cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a0f5 PUSH 0x9f0654 */
        uint32_t v_ = 0x9f0654u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad594cu;  /* 0099a0fa MOV ECX,0xad594c */
    {   /* 0099a0ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a104u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a0ffu; recomp_jump(c, 0x99a104u); return;
}
__attribute__((noinline)) void fn_0099a104(X86 *RECOMP_CTX c) {
    {   /* 0099a104 PUSH 0x9de320 */
        uint32_t v_ = 0x9de320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a109 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a10eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a109u; recomp_jump(c, 0x99a10eu); return;
}
__attribute__((noinline)) void fn_0099a10e(X86 *RECOMP_CTX c) {
    {   /* 0099a10e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a10f RET */
}
__attribute__((noinline)) void fn_0099a110(X86 *RECOMP_CTX c) {
    {   /* 0099a110 PUSH 0x9f0688 */
        uint32_t v_ = 0x9f0688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a115 PUSH 0x9f0674 */
        uint32_t v_ = 0x9f0674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58f8u;  /* 0099a11a MOV ECX,0xad58f8 */
    {   /* 0099a11f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a124u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a11fu; recomp_jump(c, 0x99a124u); return;
}
__attribute__((noinline)) void fn_0099a124(X86 *RECOMP_CTX c) {
    {   /* 0099a124 PUSH 0x9de330 */
        uint32_t v_ = 0x9de330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a129 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a12eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a129u; recomp_jump(c, 0x99a12eu); return;
}
__attribute__((noinline)) void fn_0099a12e(X86 *RECOMP_CTX c) {
    {   /* 0099a12e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a12f RET */
}
__attribute__((noinline)) void fn_0099a130(X86 *RECOMP_CTX c) {
    {   /* 0099a130 PUSH 0x9f06a4 */
        uint32_t v_ = 0x9f06a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a135 PUSH 0x9f0690 */
        uint32_t v_ = 0x9f0690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad599cu;  /* 0099a13a MOV ECX,0xad599c */
    {   /* 0099a13f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a144u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a13fu; recomp_jump(c, 0x99a144u); return;
}
__attribute__((noinline)) void fn_0099a144(X86 *RECOMP_CTX c) {
    {   /* 0099a144 PUSH 0x9de340 */
        uint32_t v_ = 0x9de340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a149 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a14eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a149u; recomp_jump(c, 0x99a14eu); return;
}
__attribute__((noinline)) void fn_0099a14e(X86 *RECOMP_CTX c) {
    {   /* 0099a14e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a14f RET */
}
__attribute__((noinline)) void fn_0099a150(X86 *RECOMP_CTX c) {
    {   /* 0099a150 PUSH 0x9f06bc */
        uint32_t v_ = 0x9f06bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a155 PUSH 0x9f06ac */
        uint32_t v_ = 0x9f06acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58e4u;  /* 0099a15a MOV ECX,0xad58e4 */
    {   /* 0099a15f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a164u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a15fu; recomp_jump(c, 0x99a164u); return;
}
__attribute__((noinline)) void fn_0099a164(X86 *RECOMP_CTX c) {
    {   /* 0099a164 PUSH 0x9de350 */
        uint32_t v_ = 0x9de350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a169 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a16eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a169u; recomp_jump(c, 0x99a16eu); return;
}
__attribute__((noinline)) void fn_0099a16e(X86 *RECOMP_CTX c) {
    {   /* 0099a16e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a16f RET */
}
__attribute__((noinline)) void fn_0099a170(X86 *RECOMP_CTX c) {
    {   /* 0099a170 PUSH 0x9f06d8 */
        uint32_t v_ = 0x9f06d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a175 PUSH 0x9f06c4 */
        uint32_t v_ = 0x9f06c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5844u;  /* 0099a17a MOV ECX,0xad5844 */
    {   /* 0099a17f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a184u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a17fu; recomp_jump(c, 0x99a184u); return;
}
__attribute__((noinline)) void fn_0099a184(X86 *RECOMP_CTX c) {
    {   /* 0099a184 PUSH 0x9de360 */
        uint32_t v_ = 0x9de360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a189 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a18eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a189u; recomp_jump(c, 0x99a18eu); return;
}
__attribute__((noinline)) void fn_0099a18e(X86 *RECOMP_CTX c) {
    {   /* 0099a18e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a18f RET */
}
__attribute__((noinline)) void fn_0099a190(X86 *RECOMP_CTX c) {
    {   /* 0099a190 PUSH 0x9f06f4 */
        uint32_t v_ = 0x9f06f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a195 PUSH 0x9f06e0 */
        uint32_t v_ = 0x9f06e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58ecu;  /* 0099a19a MOV ECX,0xad58ec */
    {   /* 0099a19f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a1a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a19fu; recomp_jump(c, 0x99a1a4u); return;
}
__attribute__((noinline)) void fn_0099a1a4(X86 *RECOMP_CTX c) {
    {   /* 0099a1a4 PUSH 0x9de370 */
        uint32_t v_ = 0x9de370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a1a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a1aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a1a9u; recomp_jump(c, 0x99a1aeu); return;
}
__attribute__((noinline)) void fn_0099a1ae(X86 *RECOMP_CTX c) {
    {   /* 0099a1ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a1af RET */
}
__attribute__((noinline)) void fn_0099a1b0(X86 *RECOMP_CTX c) {
    {   /* 0099a1b0 PUSH 0x9f0718 */
        uint32_t v_ = 0x9f0718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a1b5 PUSH 0x9f06fc */
        uint32_t v_ = 0x9f06fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58a8u;  /* 0099a1ba MOV ECX,0xad58a8 */
    {   /* 0099a1bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a1c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a1bfu; recomp_jump(c, 0x99a1c4u); return;
}
__attribute__((noinline)) void fn_0099a1c4(X86 *RECOMP_CTX c) {
    {   /* 0099a1c4 PUSH 0x9de380 */
        uint32_t v_ = 0x9de380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a1c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a1ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a1c9u; recomp_jump(c, 0x99a1ceu); return;
}
__attribute__((noinline)) void fn_0099a1ce(X86 *RECOMP_CTX c) {
    {   /* 0099a1ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a1cf RET */
}
__attribute__((noinline)) void fn_0099a1d0(X86 *RECOMP_CTX c) {
    {   /* 0099a1d0 PUSH 0x9f073c */
        uint32_t v_ = 0x9f073cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a1d5 PUSH 0x9f0720 */
        uint32_t v_ = 0x9f0720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5880u;  /* 0099a1da MOV ECX,0xad5880 */
    {   /* 0099a1df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a1e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a1dfu; recomp_jump(c, 0x99a1e4u); return;
}
__attribute__((noinline)) void fn_0099a1e4(X86 *RECOMP_CTX c) {
    {   /* 0099a1e4 PUSH 0x9de390 */
        uint32_t v_ = 0x9de390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a1e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a1eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a1e9u; recomp_jump(c, 0x99a1eeu); return;
}
__attribute__((noinline)) void fn_0099a1ee(X86 *RECOMP_CTX c) {
    {   /* 0099a1ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a1ef RET */
}
__attribute__((noinline)) void fn_0099a1f0(X86 *RECOMP_CTX c) {
    {   /* 0099a1f0 PUSH 0x9f0760 */
        uint32_t v_ = 0x9f0760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a1f5 PUSH 0x9f0744 */
        uint32_t v_ = 0x9f0744u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58c0u;  /* 0099a1fa MOV ECX,0xad58c0 */
    {   /* 0099a1ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a204u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a1ffu; recomp_jump(c, 0x99a204u); return;
}
__attribute__((noinline)) void fn_0099a204(X86 *RECOMP_CTX c) {
    {   /* 0099a204 PUSH 0x9de3a0 */
        uint32_t v_ = 0x9de3a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a209 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a20eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a209u; recomp_jump(c, 0x99a20eu); return;
}
__attribute__((noinline)) void fn_0099a20e(X86 *RECOMP_CTX c) {
    {   /* 0099a20e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a20f RET */
}
__attribute__((noinline)) void fn_0099a210(X86 *RECOMP_CTX c) {
    {   /* 0099a210 PUSH 0x9f0780 */
        uint32_t v_ = 0x9f0780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a215 PUSH 0x9f0768 */
        uint32_t v_ = 0x9f0768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad59a4u;  /* 0099a21a MOV ECX,0xad59a4 */
    {   /* 0099a21f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a224u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a21fu; recomp_jump(c, 0x99a224u); return;
}
__attribute__((noinline)) void fn_0099a224(X86 *RECOMP_CTX c) {
    {   /* 0099a224 PUSH 0x9de3b0 */
        uint32_t v_ = 0x9de3b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a229 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a22eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a229u; recomp_jump(c, 0x99a22eu); return;
}
__attribute__((noinline)) void fn_0099a22e(X86 *RECOMP_CTX c) {
    {   /* 0099a22e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a22f RET */
}
__attribute__((noinline)) void fn_0099a230(X86 *RECOMP_CTX c) {
    {   /* 0099a230 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a235 PUSH 0x9f0784 */
        uint32_t v_ = 0x9f0784u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5934u;  /* 0099a23a MOV ECX,0xad5934 */
    {   /* 0099a23f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a244u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a23fu; recomp_jump(c, 0x99a244u); return;
}
__attribute__((noinline)) void fn_0099a244(X86 *RECOMP_CTX c) {
    {   /* 0099a244 PUSH 0x9de3c0 */
        uint32_t v_ = 0x9de3c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a249 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a24eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a249u; recomp_jump(c, 0x99a24eu); return;
}
__attribute__((noinline)) void fn_0099a24e(X86 *RECOMP_CTX c) {
    {   /* 0099a24e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a24f RET */
}
__attribute__((noinline)) void fn_0099a250(X86 *RECOMP_CTX c) {
    {   /* 0099a250 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a255 PUSH 0x9f07a0 */
        uint32_t v_ = 0x9f07a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58b4u;  /* 0099a25a MOV ECX,0xad58b4 */
    {   /* 0099a25f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a264u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a25fu; recomp_jump(c, 0x99a264u); return;
}
__attribute__((noinline)) void fn_0099a264(X86 *RECOMP_CTX c) {
    {   /* 0099a264 PUSH 0x9de3d0 */
        uint32_t v_ = 0x9de3d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a269 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a26eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a269u; recomp_jump(c, 0x99a26eu); return;
}
__attribute__((noinline)) void fn_0099a26e(X86 *RECOMP_CTX c) {
    {   /* 0099a26e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a26f RET */
}
__attribute__((noinline)) void fn_0099a270(X86 *RECOMP_CTX c) {
    {   /* 0099a270 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a275 PUSH 0x9f07bc */
        uint32_t v_ = 0x9f07bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad59b0u;  /* 0099a27a MOV ECX,0xad59b0 */
    {   /* 0099a27f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a284u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a27fu; recomp_jump(c, 0x99a284u); return;
}
__attribute__((noinline)) void fn_0099a284(X86 *RECOMP_CTX c) {
    {   /* 0099a284 PUSH 0x9de3e0 */
        uint32_t v_ = 0x9de3e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a28eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a289u; recomp_jump(c, 0x99a28eu); return;
}
__attribute__((noinline)) void fn_0099a28e(X86 *RECOMP_CTX c) {
    {   /* 0099a28e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a28f RET */
}
__attribute__((noinline)) void fn_0099a290(X86 *RECOMP_CTX c) {
    {   /* 0099a290 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a295 PUSH 0x9f07d8 */
        uint32_t v_ = 0x9f07d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad591cu;  /* 0099a29a MOV ECX,0xad591c */
    {   /* 0099a29f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a2a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a29fu; recomp_jump(c, 0x99a2a4u); return;
}
__attribute__((noinline)) void fn_0099a2a4(X86 *RECOMP_CTX c) {
    {   /* 0099a2a4 PUSH 0x9de3f0 */
        uint32_t v_ = 0x9de3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a2a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a2aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a2a9u; recomp_jump(c, 0x99a2aeu); return;
}
__attribute__((noinline)) void fn_0099a2ae(X86 *RECOMP_CTX c) {
    {   /* 0099a2ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a2af RET */
}
__attribute__((noinline)) void fn_0099a2b0(X86 *RECOMP_CTX c) {
    {   /* 0099a2b0 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a2b5 PUSH 0x9f07f4 */
        uint32_t v_ = 0x9f07f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5864u;  /* 0099a2ba MOV ECX,0xad5864 */
    {   /* 0099a2bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a2c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a2bfu; recomp_jump(c, 0x99a2c4u); return;
}
__attribute__((noinline)) void fn_0099a2c4(X86 *RECOMP_CTX c) {
    {   /* 0099a2c4 PUSH 0x9de400 */
        uint32_t v_ = 0x9de400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a2c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a2ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a2c9u; recomp_jump(c, 0x99a2ceu); return;
}
__attribute__((noinline)) void fn_0099a2ce(X86 *RECOMP_CTX c) {
    {   /* 0099a2ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a2cf RET */
}
__attribute__((noinline)) void fn_0099a2d0(X86 *RECOMP_CTX c) {
    {   /* 0099a2d0 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a2d5 PUSH 0x9f0810 */
        uint32_t v_ = 0x9f0810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad584cu;  /* 0099a2da MOV ECX,0xad584c */
    {   /* 0099a2df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a2e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a2dfu; recomp_jump(c, 0x99a2e4u); return;
}
__attribute__((noinline)) void fn_0099a2e4(X86 *RECOMP_CTX c) {
    {   /* 0099a2e4 PUSH 0x9de410 */
        uint32_t v_ = 0x9de410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a2e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a2eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a2e9u; recomp_jump(c, 0x99a2eeu); return;
}
__attribute__((noinline)) void fn_0099a2ee(X86 *RECOMP_CTX c) {
    {   /* 0099a2ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a2ef RET */
}
__attribute__((noinline)) void fn_0099a2f0(X86 *RECOMP_CTX c) {
    {   /* 0099a2f0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a2f5 PUSH 0x9f082c */
        uint32_t v_ = 0x9f082cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5964u;  /* 0099a2fa MOV ECX,0xad5964 */
    {   /* 0099a2ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a304u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a2ffu; recomp_jump(c, 0x99a304u); return;
}
__attribute__((noinline)) void fn_0099a304(X86 *RECOMP_CTX c) {
    {   /* 0099a304 PUSH 0x9de420 */
        uint32_t v_ = 0x9de420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a309 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a30eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a309u; recomp_jump(c, 0x99a30eu); return;
}
__attribute__((noinline)) void fn_0099a30e(X86 *RECOMP_CTX c) {
    {   /* 0099a30e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a30f RET */
}
__attribute__((noinline)) void fn_0099a310(X86 *RECOMP_CTX c) {
    {   /* 0099a310 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a315 PUSH 0x9f0848 */
        uint32_t v_ = 0x9f0848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad595cu;  /* 0099a31a MOV ECX,0xad595c */
    {   /* 0099a31f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a324u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a31fu; recomp_jump(c, 0x99a324u); return;
}
__attribute__((noinline)) void fn_0099a324(X86 *RECOMP_CTX c) {
    {   /* 0099a324 PUSH 0x9de430 */
        uint32_t v_ = 0x9de430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a329 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a32eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a329u; recomp_jump(c, 0x99a32eu); return;
}
__attribute__((noinline)) void fn_0099a32e(X86 *RECOMP_CTX c) {
    {   /* 0099a32e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a32f RET */
}
__attribute__((noinline)) void fn_0099a330(X86 *RECOMP_CTX c) {
    {   /* 0099a330 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a332 PUSH 0x9f0864 */
        uint32_t v_ = 0x9f0864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5974u;  /* 0099a337 MOV ECX,0xad5974 */
    {   /* 0099a33c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a341u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a33cu; recomp_jump(c, 0x99a341u); return;
}
__attribute__((noinline)) void fn_0099a341(X86 *RECOMP_CTX c) {
    {   /* 0099a341 PUSH 0x9de440 */
        uint32_t v_ = 0x9de440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a346 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a34bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a346u; recomp_jump(c, 0x99a34bu); return;
}
__attribute__((noinline)) void fn_0099a34b(X86 *RECOMP_CTX c) {
    {   /* 0099a34b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a34c RET */
}
__attribute__((noinline)) void fn_0099a350(X86 *RECOMP_CTX c) {
    {   /* 0099a350 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a352 PUSH 0x9f0880 */
        uint32_t v_ = 0x9f0880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad592cu;  /* 0099a357 MOV ECX,0xad592c */
    {   /* 0099a35c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a361u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a35cu; recomp_jump(c, 0x99a361u); return;
}
__attribute__((noinline)) void fn_0099a361(X86 *RECOMP_CTX c) {
    {   /* 0099a361 PUSH 0x9de450 */
        uint32_t v_ = 0x9de450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a366 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a36bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a366u; recomp_jump(c, 0x99a36bu); return;
}
__attribute__((noinline)) void fn_0099a36b(X86 *RECOMP_CTX c) {
    {   /* 0099a36b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a36c RET */
}
__attribute__((noinline)) void fn_0099a370(X86 *RECOMP_CTX c) {
    {   /* 0099a370 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a372 PUSH 0x9f08a0 */
        uint32_t v_ = 0x9f08a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad593cu;  /* 0099a377 MOV ECX,0xad593c */
    {   /* 0099a37c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a381u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a37cu; recomp_jump(c, 0x99a381u); return;
}
__attribute__((noinline)) void fn_0099a381(X86 *RECOMP_CTX c) {
    {   /* 0099a381 PUSH 0x9de460 */
        uint32_t v_ = 0x9de460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a386 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a38bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a386u; recomp_jump(c, 0x99a38bu); return;
}
__attribute__((noinline)) void fn_0099a38b(X86 *RECOMP_CTX c) {
    {   /* 0099a38b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a38c RET */
}
__attribute__((noinline)) void fn_0099a390(X86 *RECOMP_CTX c) {
    {   /* 0099a390 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a392 PUSH 0x9f08c0 */
        uint32_t v_ = 0x9f08c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad59d8u;  /* 0099a397 MOV ECX,0xad59d8 */
    {   /* 0099a39c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a3a1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a39cu; recomp_jump(c, 0x99a3a1u); return;
}
__attribute__((noinline)) void fn_0099a3a1(X86 *RECOMP_CTX c) {
    {   /* 0099a3a1 PUSH 0x9de470 */
        uint32_t v_ = 0x9de470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a3a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a3abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a3a6u; recomp_jump(c, 0x99a3abu); return;
}
__attribute__((noinline)) void fn_0099a3ab(X86 *RECOMP_CTX c) {
    {   /* 0099a3ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a3ac RET */
}
__attribute__((noinline)) void fn_0099a3b0(X86 *RECOMP_CTX c) {
    {   /* 0099a3b0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a3b2 PUSH 0x9f08dc */
        uint32_t v_ = 0x9f08dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad59b8u;  /* 0099a3b7 MOV ECX,0xad59b8 */
    {   /* 0099a3bc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a3c1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a3bcu; recomp_jump(c, 0x99a3c1u); return;
}
__attribute__((noinline)) void fn_0099a3c1(X86 *RECOMP_CTX c) {
    {   /* 0099a3c1 PUSH 0x9de480 */
        uint32_t v_ = 0x9de480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a3c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a3cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a3c6u; recomp_jump(c, 0x99a3cbu); return;
}
__attribute__((noinline)) void fn_0099a3cb(X86 *RECOMP_CTX c) {
    {   /* 0099a3cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a3cc RET */
}
__attribute__((noinline)) void fn_0099a3d0(X86 *RECOMP_CTX c) {
    {   /* 0099a3d0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a3d5 PUSH 0x9f08f8 */
        uint32_t v_ = 0x9f08f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5990u;  /* 0099a3da MOV ECX,0xad5990 */
    {   /* 0099a3df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a3e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a3dfu; recomp_jump(c, 0x99a3e4u); return;
}
__attribute__((noinline)) void fn_0099a3e4(X86 *RECOMP_CTX c) {
    {   /* 0099a3e4 PUSH 0x9de490 */
        uint32_t v_ = 0x9de490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a3e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a3eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a3e9u; recomp_jump(c, 0x99a3eeu); return;
}
__attribute__((noinline)) void fn_0099a3ee(X86 *RECOMP_CTX c) {
    {   /* 0099a3ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a3ef RET */
}
__attribute__((noinline)) void fn_0099a3f0(X86 *RECOMP_CTX c) {
    {   /* 0099a3f0 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a3f5 PUSH 0x9f0910 */
        uint32_t v_ = 0x9f0910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad58c8u;  /* 0099a3fa MOV ECX,0xad58c8 */
    {   /* 0099a3ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a404u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a3ffu; recomp_jump(c, 0x99a404u); return;
}
__attribute__((noinline)) void fn_0099a404(X86 *RECOMP_CTX c) {
    {   /* 0099a404 PUSH 0x9de4a0 */
        uint32_t v_ = 0x9de4a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a409 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a40eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a409u; recomp_jump(c, 0x99a40eu); return;
}
__attribute__((noinline)) void fn_0099a40e(X86 *RECOMP_CTX c) {
    {   /* 0099a40e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a40f RET */
}
__attribute__((noinline)) void fn_0099a410(X86 *RECOMP_CTX c) {
    {   /* 0099a410 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a415 PUSH 0x9f0928 */
        uint32_t v_ = 0x9f0928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5900u;  /* 0099a41a MOV ECX,0xad5900 */
    {   /* 0099a41f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a424u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a41fu; recomp_jump(c, 0x99a424u); return;
}
__attribute__((noinline)) void fn_0099a424(X86 *RECOMP_CTX c) {
    {   /* 0099a424 PUSH 0x9de4b0 */
        uint32_t v_ = 0x9de4b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a429 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a42eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a429u; recomp_jump(c, 0x99a42eu); return;
}
__attribute__((noinline)) void fn_0099a42e(X86 *RECOMP_CTX c) {
    {   /* 0099a42e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a42f RET */
}
__attribute__((noinline)) void fn_0099a430(X86 *RECOMP_CTX c) {
    {   /* 0099a430 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a435 PUSH 0x9f0948 */
        uint32_t v_ = 0x9f0948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad59ccu;  /* 0099a43a MOV ECX,0xad59cc */
    {   /* 0099a43f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a444u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a43fu; recomp_jump(c, 0x99a444u); return;
}
__attribute__((noinline)) void fn_0099a444(X86 *RECOMP_CTX c) {
    {   /* 0099a444 PUSH 0x9de4c0 */
        uint32_t v_ = 0x9de4c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a449 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a44eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a449u; recomp_jump(c, 0x99a44eu); return;
}
__attribute__((noinline)) void fn_0099a44e(X86 *RECOMP_CTX c) {
    {   /* 0099a44e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a44f RET */
}
__attribute__((noinline)) void fn_0099a450(X86 *RECOMP_CTX c) {
    {   /* 0099a450 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a455u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99a450u; recomp_jump(c, 0x99a455u); return;
}
__attribute__((noinline)) void fn_0099a455(X86 *RECOMP_CTX c) {
    wr32(0xad5a04u, (uint32_t)(c->r[0]));  /* 0099a455 MOV dword ptr [0xad5a04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a45a RET */
}
__attribute__((noinline)) void fn_0099a460(X86 *RECOMP_CTX c) {
    {   /* 0099a460 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a465u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99a460u; recomp_jump(c, 0x99a465u); return;
}
__attribute__((noinline)) void fn_0099a465(X86 *RECOMP_CTX c) {
    wr32(0xad59e8u, (uint32_t)(c->r[0]));  /* 0099a465 MOV dword ptr [0xad59e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a46a RET */
}
__attribute__((noinline)) void fn_0099a470(X86 *RECOMP_CTX c) {
    {   /* 0099a470 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a475u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99a470u; recomp_jump(c, 0x99a475u); return;
}
__attribute__((noinline)) void fn_0099a475(X86 *RECOMP_CTX c) {
    wr32(0xad5a00u, (uint32_t)(c->r[0]));  /* 0099a475 MOV dword ptr [0xad5a00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a47a RET */
}
__attribute__((noinline)) void fn_0099a480(X86 *RECOMP_CTX c) {
    {   /* 0099a480 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a485u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99a480u; recomp_jump(c, 0x99a485u); return;
}
__attribute__((noinline)) void fn_0099a485(X86 *RECOMP_CTX c) {
    wr32(0xad5a28u, (uint32_t)(c->r[0]));  /* 0099a485 MOV dword ptr [0xad5a28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a48a RET */
}
__attribute__((noinline)) void fn_0099a490(X86 *RECOMP_CTX c) {
    {   /* 0099a490 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a495u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99a490u; recomp_jump(c, 0x99a495u); return;
}
__attribute__((noinline)) void fn_0099a495(X86 *RECOMP_CTX c) {
    wr32(0xad5a0cu, (uint32_t)(c->r[0]));  /* 0099a495 MOV dword ptr [0xad5a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a49a RET */
}
__attribute__((noinline)) void fn_0099a4a0(X86 *RECOMP_CTX c) {
    {   /* 0099a4a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a4a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99a4a0u; recomp_jump(c, 0x99a4a5u); return;
}
__attribute__((noinline)) void fn_0099a4a5(X86 *RECOMP_CTX c) {
    wr32(0xad59e4u, (uint32_t)(c->r[0]));  /* 0099a4a5 MOV dword ptr [0xad59e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a4aa RET */
}
__attribute__((noinline)) void fn_0099a4b0(X86 *RECOMP_CTX c) {
    {   /* 0099a4b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a4b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99a4b0u; recomp_jump(c, 0x99a4b5u); return;
}
__attribute__((noinline)) void fn_0099a4b5(X86 *RECOMP_CTX c) {
    wr32(0xad5a34u, (uint32_t)(c->r[0]));  /* 0099a4b5 MOV dword ptr [0xad5a34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a4ba RET */
}
__attribute__((noinline)) void fn_0099a4c0(X86 *RECOMP_CTX c) {
    {   /* 0099a4c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a4c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99a4c0u; recomp_jump(c, 0x99a4c5u); return;
}
__attribute__((noinline)) void fn_0099a4c5(X86 *RECOMP_CTX c) {
    wr32(0xad59f0u, (uint32_t)(c->r[0]));  /* 0099a4c5 MOV dword ptr [0xad59f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a4ca RET */
}
__attribute__((noinline)) void fn_0099a4d0(X86 *RECOMP_CTX c) {
    {   /* 0099a4d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a4d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99a4d0u; recomp_jump(c, 0x99a4d5u); return;
}
__attribute__((noinline)) void fn_0099a4d5(X86 *RECOMP_CTX c) {
    wr32(0xad59f8u, (uint32_t)(c->r[0]));  /* 0099a4d5 MOV dword ptr [0xad59f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a4da RET */
}
__attribute__((noinline)) void fn_0099a4e0(X86 *RECOMP_CTX c) {
    {   /* 0099a4e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a4e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99a4e0u; recomp_jump(c, 0x99a4e5u); return;
}
__attribute__((noinline)) void fn_0099a4e5(X86 *RECOMP_CTX c) {
    wr32(0xad5a38u, (uint32_t)(c->r[0]));  /* 0099a4e5 MOV dword ptr [0xad5a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a4ea RET */
}
__attribute__((noinline)) void fn_0099a4f0(X86 *RECOMP_CTX c) {
    {   /* 0099a4f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a4f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99a4f0u; recomp_jump(c, 0x99a4f5u); return;
}
__attribute__((noinline)) void fn_0099a4f5(X86 *RECOMP_CTX c) {
    wr32(0xad5a20u, (uint32_t)(c->r[0]));  /* 0099a4f5 MOV dword ptr [0xad5a20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a4fa RET */
}
__attribute__((noinline)) void fn_0099a500(X86 *RECOMP_CTX c) {
    {   /* 0099a500 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a505u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99a500u; recomp_jump(c, 0x99a505u); return;
}
__attribute__((noinline)) void fn_0099a505(X86 *RECOMP_CTX c) {
    wr32(0xad59f4u, (uint32_t)(c->r[0]));  /* 0099a505 MOV dword ptr [0xad59f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a50a RET */
}
__attribute__((noinline)) void fn_0099a510(X86 *RECOMP_CTX c) {
    {   /* 0099a510 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a515u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99a510u; recomp_jump(c, 0x99a515u); return;
}
__attribute__((noinline)) void fn_0099a515(X86 *RECOMP_CTX c) {
    wr32(0xad5a30u, (uint32_t)(c->r[0]));  /* 0099a515 MOV dword ptr [0xad5a30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a51a RET */
}
__attribute__((noinline)) void fn_0099a520(X86 *RECOMP_CTX c) {
    {   /* 0099a520 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a525u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99a520u; recomp_jump(c, 0x99a525u); return;
}
__attribute__((noinline)) void fn_0099a525(X86 *RECOMP_CTX c) {
    wr32(0xad59ecu, (uint32_t)(c->r[0]));  /* 0099a525 MOV dword ptr [0xad59ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a52a RET */
}
__attribute__((noinline)) void fn_0099a530(X86 *RECOMP_CTX c) {
    {   /* 0099a530 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a535u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99a530u; recomp_jump(c, 0x99a535u); return;
}
__attribute__((noinline)) void fn_0099a535(X86 *RECOMP_CTX c) {
    wr32(0xad5a08u, (uint32_t)(c->r[0]));  /* 0099a535 MOV dword ptr [0xad5a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a53a RET */
}
__attribute__((noinline)) void fn_0099a540(X86 *RECOMP_CTX c) {
    {   /* 0099a540 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a545u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99a540u; recomp_jump(c, 0x99a545u); return;
}
__attribute__((noinline)) void fn_0099a545(X86 *RECOMP_CTX c) {
    wr32(0xad5a18u, (uint32_t)(c->r[0]));  /* 0099a545 MOV dword ptr [0xad5a18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a54a RET */
}
__attribute__((noinline)) void fn_0099a550(X86 *RECOMP_CTX c) {
    {   /* 0099a550 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a555u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99a550u; recomp_jump(c, 0x99a555u); return;
}
__attribute__((noinline)) void fn_0099a555(X86 *RECOMP_CTX c) {
    wr32(0xad5a14u, (uint32_t)(c->r[0]));  /* 0099a555 MOV dword ptr [0xad5a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a55a RET */
}
__attribute__((noinline)) void fn_0099a560(X86 *RECOMP_CTX c) {
    {   /* 0099a560 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a565u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99a560u; recomp_jump(c, 0x99a565u); return;
}
__attribute__((noinline)) void fn_0099a565(X86 *RECOMP_CTX c) {
    wr32(0xad5a1cu, (uint32_t)(c->r[0]));  /* 0099a565 MOV dword ptr [0xad5a1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a56a RET */
}
__attribute__((noinline)) void fn_0099a570(X86 *RECOMP_CTX c) {
    {   /* 0099a570 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a575u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99a570u; recomp_jump(c, 0x99a575u); return;
}
__attribute__((noinline)) void fn_0099a575(X86 *RECOMP_CTX c) {
    wr32(0xad5a10u, (uint32_t)(c->r[0]));  /* 0099a575 MOV dword ptr [0xad5a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a57a RET */
}
__attribute__((noinline)) void fn_0099a580(X86 *RECOMP_CTX c) {
    {   /* 0099a580 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a585u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99a580u; recomp_jump(c, 0x99a585u); return;
}
__attribute__((noinline)) void fn_0099a585(X86 *RECOMP_CTX c) {
    wr32(0xad59fcu, (uint32_t)(c->r[0]));  /* 0099a585 MOV dword ptr [0xad59fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a58a RET */
}
__attribute__((noinline)) void fn_0099a590(X86 *RECOMP_CTX c) {
    {   /* 0099a590 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a595u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99a590u; recomp_jump(c, 0x99a595u); return;
}
__attribute__((noinline)) void fn_0099a595(X86 *RECOMP_CTX c) {
    wr32(0xad5a24u, (uint32_t)(c->r[0]));  /* 0099a595 MOV dword ptr [0xad5a24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a59a RET */
}
__attribute__((noinline)) void fn_0099a5a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5a2cu;  /* 0099a5a0 MOV ECX,0xad5a2c */
    c->eip = 0x99a5a5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099a5a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099a5b0(X86 *RECOMP_CTX c) {
    {   /* 0099a5b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a5b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99a5b0u; recomp_jump(c, 0x99a5b5u); return;
}
__attribute__((noinline)) void fn_0099a5b5(X86 *RECOMP_CTX c) {
    wr32(0xad5aa4u, (uint32_t)(c->r[0]));  /* 0099a5b5 MOV dword ptr [0xad5aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a5ba RET */
}
__attribute__((noinline)) void fn_0099a5c0(X86 *RECOMP_CTX c) {
    {   /* 0099a5c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a5c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99a5c0u; recomp_jump(c, 0x99a5c5u); return;
}
__attribute__((noinline)) void fn_0099a5c5(X86 *RECOMP_CTX c) {
    wr32(0xad5a88u, (uint32_t)(c->r[0]));  /* 0099a5c5 MOV dword ptr [0xad5a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a5ca RET */
}
__attribute__((noinline)) void fn_0099a5d0(X86 *RECOMP_CTX c) {
    {   /* 0099a5d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a5d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99a5d0u; recomp_jump(c, 0x99a5d5u); return;
}
__attribute__((noinline)) void fn_0099a5d5(X86 *RECOMP_CTX c) {
    wr32(0xad5aa0u, (uint32_t)(c->r[0]));  /* 0099a5d5 MOV dword ptr [0xad5aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a5da RET */
}
__attribute__((noinline)) void fn_0099a5e0(X86 *RECOMP_CTX c) {
    {   /* 0099a5e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a5e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99a5e0u; recomp_jump(c, 0x99a5e5u); return;
}
__attribute__((noinline)) void fn_0099a5e5(X86 *RECOMP_CTX c) {
    wr32(0xad5b8cu, (uint32_t)(c->r[0]));  /* 0099a5e5 MOV dword ptr [0xad5b8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a5ea RET */
}
__attribute__((noinline)) void fn_0099a5f0(X86 *RECOMP_CTX c) {
    {   /* 0099a5f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a5f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99a5f0u; recomp_jump(c, 0x99a5f5u); return;
}
__attribute__((noinline)) void fn_0099a5f5(X86 *RECOMP_CTX c) {
    wr32(0xad5aacu, (uint32_t)(c->r[0]));  /* 0099a5f5 MOV dword ptr [0xad5aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a5fa RET */
}
__attribute__((noinline)) void fn_0099a600(X86 *RECOMP_CTX c) {
    {   /* 0099a600 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a605u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99a600u; recomp_jump(c, 0x99a605u); return;
}
__attribute__((noinline)) void fn_0099a605(X86 *RECOMP_CTX c) {
    wr32(0xad5a84u, (uint32_t)(c->r[0]));  /* 0099a605 MOV dword ptr [0xad5a84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a60a RET */
}
__attribute__((noinline)) void fn_0099a610(X86 *RECOMP_CTX c) {
    {   /* 0099a610 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a615u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99a610u; recomp_jump(c, 0x99a615u); return;
}
__attribute__((noinline)) void fn_0099a615(X86 *RECOMP_CTX c) {
    wr32(0xad5b98u, (uint32_t)(c->r[0]));  /* 0099a615 MOV dword ptr [0xad5b98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a61a RET */
}
__attribute__((noinline)) void fn_0099a620(X86 *RECOMP_CTX c) {
    {   /* 0099a620 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a625u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99a620u; recomp_jump(c, 0x99a625u); return;
}
__attribute__((noinline)) void fn_0099a625(X86 *RECOMP_CTX c) {
    wr32(0xad5a90u, (uint32_t)(c->r[0]));  /* 0099a625 MOV dword ptr [0xad5a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a62a RET */
}
__attribute__((noinline)) void fn_0099a630(X86 *RECOMP_CTX c) {
    {   /* 0099a630 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a635u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99a630u; recomp_jump(c, 0x99a635u); return;
}
__attribute__((noinline)) void fn_0099a635(X86 *RECOMP_CTX c) {
    wr32(0xad5a98u, (uint32_t)(c->r[0]));  /* 0099a635 MOV dword ptr [0xad5a98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a63a RET */
}
__attribute__((noinline)) void fn_0099a640(X86 *RECOMP_CTX c) {
    {   /* 0099a640 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a645u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99a640u; recomp_jump(c, 0x99a645u); return;
}
__attribute__((noinline)) void fn_0099a645(X86 *RECOMP_CTX c) {
    wr32(0xad5b9cu, (uint32_t)(c->r[0]));  /* 0099a645 MOV dword ptr [0xad5b9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a64a RET */
}
__attribute__((noinline)) void fn_0099a650(X86 *RECOMP_CTX c) {
    {   /* 0099a650 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a655u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99a650u; recomp_jump(c, 0x99a655u); return;
}
__attribute__((noinline)) void fn_0099a655(X86 *RECOMP_CTX c) {
    wr32(0xad5b84u, (uint32_t)(c->r[0]));  /* 0099a655 MOV dword ptr [0xad5b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a65a RET */
}
__attribute__((noinline)) void fn_0099a660(X86 *RECOMP_CTX c) {
    {   /* 0099a660 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a665u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99a660u; recomp_jump(c, 0x99a665u); return;
}
__attribute__((noinline)) void fn_0099a665(X86 *RECOMP_CTX c) {
    wr32(0xad5a94u, (uint32_t)(c->r[0]));  /* 0099a665 MOV dword ptr [0xad5a94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a66a RET */
}
__attribute__((noinline)) void fn_0099a670(X86 *RECOMP_CTX c) {
    {   /* 0099a670 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a675u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99a670u; recomp_jump(c, 0x99a675u); return;
}
__attribute__((noinline)) void fn_0099a675(X86 *RECOMP_CTX c) {
    wr32(0xad5b94u, (uint32_t)(c->r[0]));  /* 0099a675 MOV dword ptr [0xad5b94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a67a RET */
}
__attribute__((noinline)) void fn_0099a680(X86 *RECOMP_CTX c) {
    {   /* 0099a680 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a685u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99a680u; recomp_jump(c, 0x99a685u); return;
}
__attribute__((noinline)) void fn_0099a685(X86 *RECOMP_CTX c) {
    wr32(0xad5a8cu, (uint32_t)(c->r[0]));  /* 0099a685 MOV dword ptr [0xad5a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a68a RET */
}
__attribute__((noinline)) void fn_0099a690(X86 *RECOMP_CTX c) {
    {   /* 0099a690 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a695u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99a690u; recomp_jump(c, 0x99a695u); return;
}
__attribute__((noinline)) void fn_0099a695(X86 *RECOMP_CTX c) {
    wr32(0xad5aa8u, (uint32_t)(c->r[0]));  /* 0099a695 MOV dword ptr [0xad5aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a69a RET */
}
__attribute__((noinline)) void fn_0099a6a0(X86 *RECOMP_CTX c) {
    {   /* 0099a6a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a6a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99a6a0u; recomp_jump(c, 0x99a6a5u); return;
}
__attribute__((noinline)) void fn_0099a6a5(X86 *RECOMP_CTX c) {
    wr32(0xad5ab8u, (uint32_t)(c->r[0]));  /* 0099a6a5 MOV dword ptr [0xad5ab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a6aa RET */
}
__attribute__((noinline)) void fn_0099a6b0(X86 *RECOMP_CTX c) {
    {   /* 0099a6b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a6b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99a6b0u; recomp_jump(c, 0x99a6b5u); return;
}
__attribute__((noinline)) void fn_0099a6b5(X86 *RECOMP_CTX c) {
    wr32(0xad5ab4u, (uint32_t)(c->r[0]));  /* 0099a6b5 MOV dword ptr [0xad5ab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a6ba RET */
}
__attribute__((noinline)) void fn_0099a6c0(X86 *RECOMP_CTX c) {
    {   /* 0099a6c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a6c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99a6c0u; recomp_jump(c, 0x99a6c5u); return;
}
__attribute__((noinline)) void fn_0099a6c5(X86 *RECOMP_CTX c) {
    wr32(0xad5b80u, (uint32_t)(c->r[0]));  /* 0099a6c5 MOV dword ptr [0xad5b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a6ca RET */
}
__attribute__((noinline)) void fn_0099a6d0(X86 *RECOMP_CTX c) {
    {   /* 0099a6d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a6d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99a6d0u; recomp_jump(c, 0x99a6d5u); return;
}
__attribute__((noinline)) void fn_0099a6d5(X86 *RECOMP_CTX c) {
    wr32(0xad5ab0u, (uint32_t)(c->r[0]));  /* 0099a6d5 MOV dword ptr [0xad5ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a6da RET */
}
__attribute__((noinline)) void fn_0099a6e0(X86 *RECOMP_CTX c) {
    {   /* 0099a6e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a6e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99a6e0u; recomp_jump(c, 0x99a6e5u); return;
}
__attribute__((noinline)) void fn_0099a6e5(X86 *RECOMP_CTX c) {
    wr32(0xad5a9cu, (uint32_t)(c->r[0]));  /* 0099a6e5 MOV dword ptr [0xad5a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a6ea RET */
}
__attribute__((noinline)) void fn_0099a6f0(X86 *RECOMP_CTX c) {
    {   /* 0099a6f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a6f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99a6f0u; recomp_jump(c, 0x99a6f5u); return;
}
__attribute__((noinline)) void fn_0099a6f5(X86 *RECOMP_CTX c) {
    wr32(0xad5b88u, (uint32_t)(c->r[0]));  /* 0099a6f5 MOV dword ptr [0xad5b88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a6fa RET */
}
__attribute__((noinline)) void fn_0099a700(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b90u;  /* 0099a700 MOV ECX,0xad5b90 */
    c->eip = 0x99a705u; recomp_jump(c, 0x6f0c20u); return;  /* 0099a705 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099a710(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0099a710 MOV ECX,0xad5b00 */
    {   /* 0099a715 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a71au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x99a715u; recomp_jump(c, 0x99a71au); return;
}
__attribute__((noinline)) void fn_0099a71a(X86 *RECOMP_CTX c) {
    {   /* 0099a71a PUSH 0x9de4d0 */
        uint32_t v_ = 0x9de4d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a71f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a724u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a71fu; recomp_jump(c, 0x99a724u); return;
}
__attribute__((noinline)) void fn_0099a724(X86 *RECOMP_CTX c) {
    {   /* 0099a724 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a725 RET */
}
__attribute__((noinline)) void fn_0099a730(X86 *RECOMP_CTX c) {
    {   /* 0099a730 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a735u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99a730u; recomp_jump(c, 0x99a735u); return;
}
__attribute__((noinline)) void fn_0099a735(X86 *RECOMP_CTX c) {
    wr32(0xad5bc8u, (uint32_t)(c->r[0]));  /* 0099a735 MOV dword ptr [0xad5bc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a73a RET */
}
__attribute__((noinline)) void fn_0099a740(X86 *RECOMP_CTX c) {
    {   /* 0099a740 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a745u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99a740u; recomp_jump(c, 0x99a745u); return;
}
__attribute__((noinline)) void fn_0099a745(X86 *RECOMP_CTX c) {
    wr32(0xad5bacu, (uint32_t)(c->r[0]));  /* 0099a745 MOV dword ptr [0xad5bac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a74a RET */
}
__attribute__((noinline)) void fn_0099a750(X86 *RECOMP_CTX c) {
    {   /* 0099a750 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a755u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99a750u; recomp_jump(c, 0x99a755u); return;
}
__attribute__((noinline)) void fn_0099a755(X86 *RECOMP_CTX c) {
    wr32(0xad5bc4u, (uint32_t)(c->r[0]));  /* 0099a755 MOV dword ptr [0xad5bc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a75a RET */
}
__attribute__((noinline)) void fn_0099a760(X86 *RECOMP_CTX c) {
    {   /* 0099a760 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a765u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99a760u; recomp_jump(c, 0x99a765u); return;
}
__attribute__((noinline)) void fn_0099a765(X86 *RECOMP_CTX c) {
    wr32(0xad5c44u, (uint32_t)(c->r[0]));  /* 0099a765 MOV dword ptr [0xad5c44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a76a RET */
}
__attribute__((noinline)) void fn_0099a770(X86 *RECOMP_CTX c) {
    {   /* 0099a770 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a775u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99a770u; recomp_jump(c, 0x99a775u); return;
}
__attribute__((noinline)) void fn_0099a775(X86 *RECOMP_CTX c) {
    wr32(0xad5bf0u, (uint32_t)(c->r[0]));  /* 0099a775 MOV dword ptr [0xad5bf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a77a RET */
}
__attribute__((noinline)) void fn_0099a780(X86 *RECOMP_CTX c) {
    {   /* 0099a780 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a785u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99a780u; recomp_jump(c, 0x99a785u); return;
}
__attribute__((noinline)) void fn_0099a785(X86 *RECOMP_CTX c) {
    wr32(0xad5ba8u, (uint32_t)(c->r[0]));  /* 0099a785 MOV dword ptr [0xad5ba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a78a RET */
}
__attribute__((noinline)) void fn_0099a790(X86 *RECOMP_CTX c) {
    {   /* 0099a790 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a795u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99a790u; recomp_jump(c, 0x99a795u); return;
}
__attribute__((noinline)) void fn_0099a795(X86 *RECOMP_CTX c) {
    wr32(0xad5c50u, (uint32_t)(c->r[0]));  /* 0099a795 MOV dword ptr [0xad5c50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a79a RET */
}
__attribute__((noinline)) void fn_0099a7a0(X86 *RECOMP_CTX c) {
    {   /* 0099a7a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a7a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99a7a0u; recomp_jump(c, 0x99a7a5u); return;
}
__attribute__((noinline)) void fn_0099a7a5(X86 *RECOMP_CTX c) {
    wr32(0xad5bb4u, (uint32_t)(c->r[0]));  /* 0099a7a5 MOV dword ptr [0xad5bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a7aa RET */
}
__attribute__((noinline)) void fn_0099a7b0(X86 *RECOMP_CTX c) {
    {   /* 0099a7b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a7b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99a7b0u; recomp_jump(c, 0x99a7b5u); return;
}
__attribute__((noinline)) void fn_0099a7b5(X86 *RECOMP_CTX c) {
    wr32(0xad5bbcu, (uint32_t)(c->r[0]));  /* 0099a7b5 MOV dword ptr [0xad5bbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a7ba RET */
}
__attribute__((noinline)) void fn_0099a7c0(X86 *RECOMP_CTX c) {
    {   /* 0099a7c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a7c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99a7c0u; recomp_jump(c, 0x99a7c5u); return;
}
__attribute__((noinline)) void fn_0099a7c5(X86 *RECOMP_CTX c) {
    wr32(0xad5c54u, (uint32_t)(c->r[0]));  /* 0099a7c5 MOV dword ptr [0xad5c54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a7ca RET */
}
__attribute__((noinline)) void fn_0099a7d0(X86 *RECOMP_CTX c) {
    {   /* 0099a7d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a7d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99a7d0u; recomp_jump(c, 0x99a7d5u); return;
}
__attribute__((noinline)) void fn_0099a7d5(X86 *RECOMP_CTX c) {
    wr32(0xad5c34u, (uint32_t)(c->r[0]));  /* 0099a7d5 MOV dword ptr [0xad5c34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a7da RET */
}
__attribute__((noinline)) void fn_0099a7e0(X86 *RECOMP_CTX c) {
    {   /* 0099a7e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a7e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99a7e0u; recomp_jump(c, 0x99a7e5u); return;
}
__attribute__((noinline)) void fn_0099a7e5(X86 *RECOMP_CTX c) {
    wr32(0xad5bb8u, (uint32_t)(c->r[0]));  /* 0099a7e5 MOV dword ptr [0xad5bb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a7ea RET */
}
__attribute__((noinline)) void fn_0099a7f0(X86 *RECOMP_CTX c) {
    {   /* 0099a7f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a7f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99a7f0u; recomp_jump(c, 0x99a7f5u); return;
}
__attribute__((noinline)) void fn_0099a7f5(X86 *RECOMP_CTX c) {
    wr32(0xad5c4cu, (uint32_t)(c->r[0]));  /* 0099a7f5 MOV dword ptr [0xad5c4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a7fa RET */
}
__attribute__((noinline)) void fn_0099a800(X86 *RECOMP_CTX c) {
    {   /* 0099a800 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a805u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99a800u; recomp_jump(c, 0x99a805u); return;
}
__attribute__((noinline)) void fn_0099a805(X86 *RECOMP_CTX c) {
    wr32(0xad5bb0u, (uint32_t)(c->r[0]));  /* 0099a805 MOV dword ptr [0xad5bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a80a RET */
}
__attribute__((noinline)) void fn_0099a810(X86 *RECOMP_CTX c) {
    {   /* 0099a810 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a815u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99a810u; recomp_jump(c, 0x99a815u); return;
}
__attribute__((noinline)) void fn_0099a815(X86 *RECOMP_CTX c) {
    wr32(0xad5bd4u, (uint32_t)(c->r[0]));  /* 0099a815 MOV dword ptr [0xad5bd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a81a RET */
}
__attribute__((noinline)) void fn_0099a820(X86 *RECOMP_CTX c) {
    {   /* 0099a820 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a825u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99a820u; recomp_jump(c, 0x99a825u); return;
}
__attribute__((noinline)) void fn_0099a825(X86 *RECOMP_CTX c) {
    wr32(0xad5bfcu, (uint32_t)(c->r[0]));  /* 0099a825 MOV dword ptr [0xad5bfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a82a RET */
}
__attribute__((noinline)) void fn_0099a830(X86 *RECOMP_CTX c) {
    {   /* 0099a830 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a835u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99a830u; recomp_jump(c, 0x99a835u); return;
}
__attribute__((noinline)) void fn_0099a835(X86 *RECOMP_CTX c) {
    wr32(0xad5bf8u, (uint32_t)(c->r[0]));  /* 0099a835 MOV dword ptr [0xad5bf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a83a RET */
}
__attribute__((noinline)) void fn_0099a840(X86 *RECOMP_CTX c) {
    {   /* 0099a840 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a845u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99a840u; recomp_jump(c, 0x99a845u); return;
}
__attribute__((noinline)) void fn_0099a845(X86 *RECOMP_CTX c) {
    wr32(0xad5c30u, (uint32_t)(c->r[0]));  /* 0099a845 MOV dword ptr [0xad5c30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a84a RET */
}
__attribute__((noinline)) void fn_0099a850(X86 *RECOMP_CTX c) {
    {   /* 0099a850 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a855u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99a850u; recomp_jump(c, 0x99a855u); return;
}
__attribute__((noinline)) void fn_0099a855(X86 *RECOMP_CTX c) {
    wr32(0xad5bf4u, (uint32_t)(c->r[0]));  /* 0099a855 MOV dword ptr [0xad5bf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a85a RET */
}
__attribute__((noinline)) void fn_0099a860(X86 *RECOMP_CTX c) {
    {   /* 0099a860 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a865u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99a860u; recomp_jump(c, 0x99a865u); return;
}
__attribute__((noinline)) void fn_0099a865(X86 *RECOMP_CTX c) {
    wr32(0xad5bc0u, (uint32_t)(c->r[0]));  /* 0099a865 MOV dword ptr [0xad5bc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a86a RET */
}
__attribute__((noinline)) void fn_0099a870(X86 *RECOMP_CTX c) {
    {   /* 0099a870 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a875u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99a870u; recomp_jump(c, 0x99a875u); return;
}
__attribute__((noinline)) void fn_0099a875(X86 *RECOMP_CTX c) {
    wr32(0xad5c38u, (uint32_t)(c->r[0]));  /* 0099a875 MOV dword ptr [0xad5c38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a87a RET */
}
__attribute__((noinline)) void fn_0099a880(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5c48u;  /* 0099a880 MOV ECX,0xad5c48 */
    c->eip = 0x99a885u; recomp_jump(c, 0x6f0c20u); return;  /* 0099a885 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099a890(X86 *RECOMP_CTX c) {
    {   /* 0099a890 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a895 PUSH 0x9f1858 */
        uint32_t v_ = 0x9f1858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c08u;  /* 0099a89a MOV ECX,0xad5c08 */
    {   /* 0099a89f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a8a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99a89fu; recomp_jump(c, 0x99a8a4u); return;
}
__attribute__((noinline)) void fn_0099a8a4(X86 *RECOMP_CTX c) {
    {   /* 0099a8a4 PUSH 0x9de4e0 */
        uint32_t v_ = 0x9de4e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a8a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a8aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a8a9u; recomp_jump(c, 0x99a8aeu); return;
}
__attribute__((noinline)) void fn_0099a8ae(X86 *RECOMP_CTX c) {
    {   /* 0099a8ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a8af RET */
}
__attribute__((noinline)) void fn_0099a8b0(X86 *RECOMP_CTX c) {
    {   /* 0099a8b0 PUSH 0x9f1884 */
        uint32_t v_ = 0x9f1884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a8b5 PUSH 0x9f186c */
        uint32_t v_ = 0x9f186cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5bd8u;  /* 0099a8ba MOV ECX,0xad5bd8 */
    {   /* 0099a8bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a8c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a8bfu; recomp_jump(c, 0x99a8c4u); return;
}
__attribute__((noinline)) void fn_0099a8c4(X86 *RECOMP_CTX c) {
    {   /* 0099a8c4 PUSH 0x9de4f0 */
        uint32_t v_ = 0x9de4f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a8c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a8ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a8c9u; recomp_jump(c, 0x99a8ceu); return;
}
__attribute__((noinline)) void fn_0099a8ce(X86 *RECOMP_CTX c) {
    {   /* 0099a8ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a8cf RET */
}
__attribute__((noinline)) void fn_0099a8d0(X86 *RECOMP_CTX c) {
    {   /* 0099a8d0 PUSH 0x9f18a4 */
        uint32_t v_ = 0x9f18a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a8d5 PUSH 0x9f1890 */
        uint32_t v_ = 0x9f1890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5be0u;  /* 0099a8da MOV ECX,0xad5be0 */
    {   /* 0099a8df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a8e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a8dfu; recomp_jump(c, 0x99a8e4u); return;
}
__attribute__((noinline)) void fn_0099a8e4(X86 *RECOMP_CTX c) {
    {   /* 0099a8e4 PUSH 0x9de500 */
        uint32_t v_ = 0x9de500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a8e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a8eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a8e9u; recomp_jump(c, 0x99a8eeu); return;
}
__attribute__((noinline)) void fn_0099a8ee(X86 *RECOMP_CTX c) {
    {   /* 0099a8ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a8ef RET */
}
__attribute__((noinline)) void fn_0099a8f0(X86 *RECOMP_CTX c) {
    {   /* 0099a8f0 PUSH 0x9f18c4 */
        uint32_t v_ = 0x9f18c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a8f5 PUSH 0x9f18ac */
        uint32_t v_ = 0x9f18acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c00u;  /* 0099a8fa MOV ECX,0xad5c00 */
    {   /* 0099a8ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a904u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a8ffu; recomp_jump(c, 0x99a904u); return;
}
__attribute__((noinline)) void fn_0099a904(X86 *RECOMP_CTX c) {
    {   /* 0099a904 PUSH 0x9de510 */
        uint32_t v_ = 0x9de510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a909 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a90eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a909u; recomp_jump(c, 0x99a90eu); return;
}
__attribute__((noinline)) void fn_0099a90e(X86 *RECOMP_CTX c) {
    {   /* 0099a90e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a90f RET */
}
__attribute__((noinline)) void fn_0099a910(X86 *RECOMP_CTX c) {
    {   /* 0099a910 PUSH 0x9f18e0 */
        uint32_t v_ = 0x9f18e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a915 PUSH 0x9f18cc */
        uint32_t v_ = 0x9f18ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c3cu;  /* 0099a91a MOV ECX,0xad5c3c */
    {   /* 0099a91f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a924u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a91fu; recomp_jump(c, 0x99a924u); return;
}
__attribute__((noinline)) void fn_0099a924(X86 *RECOMP_CTX c) {
    {   /* 0099a924 PUSH 0x9de520 */
        uint32_t v_ = 0x9de520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a92eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a929u; recomp_jump(c, 0x99a92eu); return;
}
__attribute__((noinline)) void fn_0099a92e(X86 *RECOMP_CTX c) {
    {   /* 0099a92e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a92f RET */
}
__attribute__((noinline)) void fn_0099a930(X86 *RECOMP_CTX c) {
    {   /* 0099a930 PUSH 0x9f1900 */
        uint32_t v_ = 0x9f1900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a935 PUSH 0x9f18e8 */
        uint32_t v_ = 0x9f18e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5be8u;  /* 0099a93a MOV ECX,0xad5be8 */
    {   /* 0099a93f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a944u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a93fu; recomp_jump(c, 0x99a944u); return;
}
__attribute__((noinline)) void fn_0099a944(X86 *RECOMP_CTX c) {
    {   /* 0099a944 PUSH 0x9de530 */
        uint32_t v_ = 0x9de530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a949 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a94eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a949u; recomp_jump(c, 0x99a94eu); return;
}
__attribute__((noinline)) void fn_0099a94e(X86 *RECOMP_CTX c) {
    {   /* 0099a94e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a94f RET */
}
__attribute__((noinline)) void fn_0099a950(X86 *RECOMP_CTX c) {
    {   /* 0099a950 PUSH 0x9f1928 */
        uint32_t v_ = 0x9f1928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a955 PUSH 0x9f190c */
        uint32_t v_ = 0x9f190cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c18u;  /* 0099a95a MOV ECX,0xad5c18 */
    {   /* 0099a95f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a964u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99a95fu; recomp_jump(c, 0x99a964u); return;
}
__attribute__((noinline)) void fn_0099a964(X86 *RECOMP_CTX c) {
    {   /* 0099a964 PUSH 0x9de540 */
        uint32_t v_ = 0x9de540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a96eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a969u; recomp_jump(c, 0x99a96eu); return;
}
__attribute__((noinline)) void fn_0099a96e(X86 *RECOMP_CTX c) {
    {   /* 0099a96e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a96f RET */
}
__attribute__((noinline)) void fn_0099a970(X86 *RECOMP_CTX c) {
    {   /* 0099a970 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a972 PUSH 0x9f1934 */
        uint32_t v_ = 0x9f1934u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c20u;  /* 0099a977 MOV ECX,0xad5c20 */
    {   /* 0099a97c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a981u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a97cu; recomp_jump(c, 0x99a981u); return;
}
__attribute__((noinline)) void fn_0099a981(X86 *RECOMP_CTX c) {
    {   /* 0099a981 PUSH 0x9de550 */
        uint32_t v_ = 0x9de550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a986 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a98bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a986u; recomp_jump(c, 0x99a98bu); return;
}
__attribute__((noinline)) void fn_0099a98b(X86 *RECOMP_CTX c) {
    {   /* 0099a98b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a98c RET */
}
__attribute__((noinline)) void fn_0099a990(X86 *RECOMP_CTX c) {
    {   /* 0099a990 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a992 PUSH 0x9f194c */
        uint32_t v_ = 0x9f194cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c10u;  /* 0099a997 MOV ECX,0xad5c10 */
    {   /* 0099a99c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a9a1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a99cu; recomp_jump(c, 0x99a9a1u); return;
}
__attribute__((noinline)) void fn_0099a9a1(X86 *RECOMP_CTX c) {
    {   /* 0099a9a1 PUSH 0x9de560 */
        uint32_t v_ = 0x9de560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a9a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a9abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a9a6u; recomp_jump(c, 0x99a9abu); return;
}
__attribute__((noinline)) void fn_0099a9ab(X86 *RECOMP_CTX c) {
    {   /* 0099a9ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a9ac RET */
}
__attribute__((noinline)) void fn_0099a9b0(X86 *RECOMP_CTX c) {
    {   /* 0099a9b0 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a9b2 PUSH 0x9f1960 */
        uint32_t v_ = 0x9f1960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5bccu;  /* 0099a9b7 MOV ECX,0xad5bcc */
    {   /* 0099a9bc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a9c1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a9bcu; recomp_jump(c, 0x99a9c1u); return;
}
__attribute__((noinline)) void fn_0099a9c1(X86 *RECOMP_CTX c) {
    {   /* 0099a9c1 PUSH 0x9de570 */
        uint32_t v_ = 0x9de570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a9c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a9cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a9c6u; recomp_jump(c, 0x99a9cbu); return;
}
__attribute__((noinline)) void fn_0099a9cb(X86 *RECOMP_CTX c) {
    {   /* 0099a9cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a9cc RET */
}
__attribute__((noinline)) void fn_0099a9d0(X86 *RECOMP_CTX c) {
    {   /* 0099a9d0 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a9d2 PUSH 0x9f1978 */
        uint32_t v_ = 0x9f1978u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5ba0u;  /* 0099a9d7 MOV ECX,0xad5ba0 */
    {   /* 0099a9dc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99a9e1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a9dcu; recomp_jump(c, 0x99a9e1u); return;
}
__attribute__((noinline)) void fn_0099a9e1(X86 *RECOMP_CTX c) {
    {   /* 0099a9e1 PUSH 0x9de580 */
        uint32_t v_ = 0x9de580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a9e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99a9ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99a9e6u; recomp_jump(c, 0x99a9ebu); return;
}
__attribute__((noinline)) void fn_0099a9eb(X86 *RECOMP_CTX c) {
    {   /* 0099a9eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099a9ec RET */
}
__attribute__((noinline)) void fn_0099a9f0(X86 *RECOMP_CTX c) {
    {   /* 0099a9f0 PUSH 0x63 */
        uint32_t v_ = 0x63u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099a9f2 PUSH 0x9f198c */
        uint32_t v_ = 0x9f198cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5c28u;  /* 0099a9f7 MOV ECX,0xad5c28 */
    {   /* 0099a9fc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa01u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99a9fcu; recomp_jump(c, 0x99aa01u); return;
}
__attribute__((noinline)) void fn_0099aa01(X86 *RECOMP_CTX c) {
    {   /* 0099aa01 PUSH 0x9de590 */
        uint32_t v_ = 0x9de590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aa06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99aa06u; recomp_jump(c, 0x99aa0bu); return;
}
__attribute__((noinline)) void fn_0099aa0b(X86 *RECOMP_CTX c) {
    {   /* 0099aa0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa0c RET */
}
__attribute__((noinline)) void fn_0099aa10(X86 *RECOMP_CTX c) {
    {   /* 0099aa10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99aa10u; recomp_jump(c, 0x99aa15u); return;
}
__attribute__((noinline)) void fn_0099aa15(X86 *RECOMP_CTX c) {
    wr32(0xad5c78u, (uint32_t)(c->r[0]));  /* 0099aa15 MOV dword ptr [0xad5c78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa1a RET */
}
__attribute__((noinline)) void fn_0099aa20(X86 *RECOMP_CTX c) {
    {   /* 0099aa20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99aa20u; recomp_jump(c, 0x99aa25u); return;
}
__attribute__((noinline)) void fn_0099aa25(X86 *RECOMP_CTX c) {
    wr32(0xad5c5cu, (uint32_t)(c->r[0]));  /* 0099aa25 MOV dword ptr [0xad5c5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa2a RET */
}
__attribute__((noinline)) void fn_0099aa30(X86 *RECOMP_CTX c) {
    {   /* 0099aa30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99aa30u; recomp_jump(c, 0x99aa35u); return;
}
__attribute__((noinline)) void fn_0099aa35(X86 *RECOMP_CTX c) {
    wr32(0xad5c74u, (uint32_t)(c->r[0]));  /* 0099aa35 MOV dword ptr [0xad5c74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa3a RET */
}
__attribute__((noinline)) void fn_0099aa40(X86 *RECOMP_CTX c) {
    {   /* 0099aa40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99aa40u; recomp_jump(c, 0x99aa45u); return;
}
__attribute__((noinline)) void fn_0099aa45(X86 *RECOMP_CTX c) {
    wr32(0xad5c9cu, (uint32_t)(c->r[0]));  /* 0099aa45 MOV dword ptr [0xad5c9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa4a RET */
}
__attribute__((noinline)) void fn_0099aa50(X86 *RECOMP_CTX c) {
    {   /* 0099aa50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99aa50u; recomp_jump(c, 0x99aa55u); return;
}
__attribute__((noinline)) void fn_0099aa55(X86 *RECOMP_CTX c) {
    wr32(0xad5c80u, (uint32_t)(c->r[0]));  /* 0099aa55 MOV dword ptr [0xad5c80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa5a RET */
}
__attribute__((noinline)) void fn_0099aa60(X86 *RECOMP_CTX c) {
    {   /* 0099aa60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99aa60u; recomp_jump(c, 0x99aa65u); return;
}
__attribute__((noinline)) void fn_0099aa65(X86 *RECOMP_CTX c) {
    wr32(0xad5c58u, (uint32_t)(c->r[0]));  /* 0099aa65 MOV dword ptr [0xad5c58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa6a RET */
}
__attribute__((noinline)) void fn_0099aa70(X86 *RECOMP_CTX c) {
    {   /* 0099aa70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99aa70u; recomp_jump(c, 0x99aa75u); return;
}
__attribute__((noinline)) void fn_0099aa75(X86 *RECOMP_CTX c) {
    wr32(0xad5ca8u, (uint32_t)(c->r[0]));  /* 0099aa75 MOV dword ptr [0xad5ca8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa7a RET */
}
__attribute__((noinline)) void fn_0099aa80(X86 *RECOMP_CTX c) {
    {   /* 0099aa80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99aa80u; recomp_jump(c, 0x99aa85u); return;
}
__attribute__((noinline)) void fn_0099aa85(X86 *RECOMP_CTX c) {
    wr32(0xad5c64u, (uint32_t)(c->r[0]));  /* 0099aa85 MOV dword ptr [0xad5c64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa8a RET */
}
__attribute__((noinline)) void fn_0099aa90(X86 *RECOMP_CTX c) {
    {   /* 0099aa90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aa95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99aa90u; recomp_jump(c, 0x99aa95u); return;
}
__attribute__((noinline)) void fn_0099aa95(X86 *RECOMP_CTX c) {
    wr32(0xad5c6cu, (uint32_t)(c->r[0]));  /* 0099aa95 MOV dword ptr [0xad5c6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aa9a RET */
}
__attribute__((noinline)) void fn_0099aaa0(X86 *RECOMP_CTX c) {
    {   /* 0099aaa0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aaa5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99aaa0u; recomp_jump(c, 0x99aaa5u); return;
}
__attribute__((noinline)) void fn_0099aaa5(X86 *RECOMP_CTX c) {
    wr32(0xad5cacu, (uint32_t)(c->r[0]));  /* 0099aaa5 MOV dword ptr [0xad5cac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aaaa RET */
}
__attribute__((noinline)) void fn_0099aab0(X86 *RECOMP_CTX c) {
    {   /* 0099aab0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aab5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99aab0u; recomp_jump(c, 0x99aab5u); return;
}
__attribute__((noinline)) void fn_0099aab5(X86 *RECOMP_CTX c) {
    wr32(0xad5c94u, (uint32_t)(c->r[0]));  /* 0099aab5 MOV dword ptr [0xad5c94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aaba RET */
}
__attribute__((noinline)) void fn_0099aac0(X86 *RECOMP_CTX c) {
    {   /* 0099aac0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aac5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99aac0u; recomp_jump(c, 0x99aac5u); return;
}
__attribute__((noinline)) void fn_0099aac5(X86 *RECOMP_CTX c) {
    wr32(0xad5c68u, (uint32_t)(c->r[0]));  /* 0099aac5 MOV dword ptr [0xad5c68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aaca RET */
}
__attribute__((noinline)) void fn_0099aad0(X86 *RECOMP_CTX c) {
    {   /* 0099aad0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aad5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99aad0u; recomp_jump(c, 0x99aad5u); return;
}
__attribute__((noinline)) void fn_0099aad5(X86 *RECOMP_CTX c) {
    wr32(0xad5ca4u, (uint32_t)(c->r[0]));  /* 0099aad5 MOV dword ptr [0xad5ca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aada RET */
}
__attribute__((noinline)) void fn_0099aae0(X86 *RECOMP_CTX c) {
    {   /* 0099aae0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aae5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99aae0u; recomp_jump(c, 0x99aae5u); return;
}
__attribute__((noinline)) void fn_0099aae5(X86 *RECOMP_CTX c) {
    wr32(0xad5c60u, (uint32_t)(c->r[0]));  /* 0099aae5 MOV dword ptr [0xad5c60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aaea RET */
}
__attribute__((noinline)) void fn_0099aaf0(X86 *RECOMP_CTX c) {
    {   /* 0099aaf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aaf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99aaf0u; recomp_jump(c, 0x99aaf5u); return;
}
__attribute__((noinline)) void fn_0099aaf5(X86 *RECOMP_CTX c) {
    wr32(0xad5c7cu, (uint32_t)(c->r[0]));  /* 0099aaf5 MOV dword ptr [0xad5c7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aafa RET */
}
__attribute__((noinline)) void fn_0099ab00(X86 *RECOMP_CTX c) {
    {   /* 0099ab00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99ab00u; recomp_jump(c, 0x99ab05u); return;
}
__attribute__((noinline)) void fn_0099ab05(X86 *RECOMP_CTX c) {
    wr32(0xad5c8cu, (uint32_t)(c->r[0]));  /* 0099ab05 MOV dword ptr [0xad5c8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab0a RET */
}
__attribute__((noinline)) void fn_0099ab10(X86 *RECOMP_CTX c) {
    {   /* 0099ab10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99ab10u; recomp_jump(c, 0x99ab15u); return;
}
__attribute__((noinline)) void fn_0099ab15(X86 *RECOMP_CTX c) {
    wr32(0xad5c88u, (uint32_t)(c->r[0]));  /* 0099ab15 MOV dword ptr [0xad5c88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab1a RET */
}
__attribute__((noinline)) void fn_0099ab20(X86 *RECOMP_CTX c) {
    {   /* 0099ab20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99ab20u; recomp_jump(c, 0x99ab25u); return;
}
__attribute__((noinline)) void fn_0099ab25(X86 *RECOMP_CTX c) {
    wr32(0xad5c90u, (uint32_t)(c->r[0]));  /* 0099ab25 MOV dword ptr [0xad5c90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab2a RET */
}
__attribute__((noinline)) void fn_0099ab30(X86 *RECOMP_CTX c) {
    {   /* 0099ab30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99ab30u; recomp_jump(c, 0x99ab35u); return;
}
__attribute__((noinline)) void fn_0099ab35(X86 *RECOMP_CTX c) {
    wr32(0xad5c84u, (uint32_t)(c->r[0]));  /* 0099ab35 MOV dword ptr [0xad5c84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab3a RET */
}
__attribute__((noinline)) void fn_0099ab40(X86 *RECOMP_CTX c) {
    {   /* 0099ab40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99ab40u; recomp_jump(c, 0x99ab45u); return;
}
__attribute__((noinline)) void fn_0099ab45(X86 *RECOMP_CTX c) {
    wr32(0xad5c70u, (uint32_t)(c->r[0]));  /* 0099ab45 MOV dword ptr [0xad5c70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab4a RET */
}
__attribute__((noinline)) void fn_0099ab50(X86 *RECOMP_CTX c) {
    {   /* 0099ab50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99ab50u; recomp_jump(c, 0x99ab55u); return;
}
__attribute__((noinline)) void fn_0099ab55(X86 *RECOMP_CTX c) {
    wr32(0xad5c98u, (uint32_t)(c->r[0]));  /* 0099ab55 MOV dword ptr [0xad5c98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab5a RET */
}
__attribute__((noinline)) void fn_0099ab60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5ca0u;  /* 0099ab60 MOV ECX,0xad5ca0 */
    c->eip = 0x99ab65u; recomp_jump(c, 0x6f0c20u); return;  /* 0099ab65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099ab70(X86 *RECOMP_CTX c) {
    {   /* 0099ab70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ab72 PUSH 0x9f1f4c */
        uint32_t v_ = 0x9f1f4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d10u;  /* 0099ab77 MOV ECX,0xad5d10 */
    {   /* 0099ab7c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab81u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99ab7cu; recomp_jump(c, 0x99ab81u); return;
}
__attribute__((noinline)) void fn_0099ab81(X86 *RECOMP_CTX c) {
    {   /* 0099ab81 PUSH 0x9de5a0 */
        uint32_t v_ = 0x9de5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ab86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ab8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ab86u; recomp_jump(c, 0x99ab8bu); return;
}
__attribute__((noinline)) void fn_0099ab8b(X86 *RECOMP_CTX c) {
    {   /* 0099ab8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ab8c RET */
}
__attribute__((noinline)) void fn_0099ab90(X86 *RECOMP_CTX c) {
    {   /* 0099ab90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ab92 PUSH 0x9f1f64 */
        uint32_t v_ = 0x9f1f64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d18u;  /* 0099ab97 MOV ECX,0xad5d18 */
    {   /* 0099ab9c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aba1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99ab9cu; recomp_jump(c, 0x99aba1u); return;
}
__attribute__((noinline)) void fn_0099aba1(X86 *RECOMP_CTX c) {
    {   /* 0099aba1 PUSH 0x9de5b0 */
        uint32_t v_ = 0x9de5b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aba6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ababu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99aba6u; recomp_jump(c, 0x99ababu); return;
}
__attribute__((noinline)) void fn_0099abab(X86 *RECOMP_CTX c) {
    {   /* 0099abab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099abac RET */
}
__attribute__((noinline)) void fn_0099abb0(X86 *RECOMP_CTX c) {
    {   /* 0099abb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099abb2 PUSH 0x9f1f84 */
        uint32_t v_ = 0x9f1f84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d20u;  /* 0099abb7 MOV ECX,0xad5d20 */
    {   /* 0099abbc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99abc1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99abbcu; recomp_jump(c, 0x99abc1u); return;
}
__attribute__((noinline)) void fn_0099abc1(X86 *RECOMP_CTX c) {
    {   /* 0099abc1 PUSH 0x9de5c0 */
        uint32_t v_ = 0x9de5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099abc6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99abcbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99abc6u; recomp_jump(c, 0x99abcbu); return;
}
__attribute__((noinline)) void fn_0099abcb(X86 *RECOMP_CTX c) {
    {   /* 0099abcb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099abcc RET */
}
__attribute__((noinline)) void fn_0099abd0(X86 *RECOMP_CTX c) {
    {   /* 0099abd0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099abd2 PUSH 0x9f1fa8 */
        uint32_t v_ = 0x9f1fa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d08u;  /* 0099abd7 MOV ECX,0xad5d08 */
    {   /* 0099abdc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99abe1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99abdcu; recomp_jump(c, 0x99abe1u); return;
}
__attribute__((noinline)) void fn_0099abe1(X86 *RECOMP_CTX c) {
    {   /* 0099abe1 PUSH 0x9de5d0 */
        uint32_t v_ = 0x9de5d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099abe6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99abebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99abe6u; recomp_jump(c, 0x99abebu); return;
}
__attribute__((noinline)) void fn_0099abeb(X86 *RECOMP_CTX c) {
    {   /* 0099abeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099abec RET */
}
__attribute__((noinline)) void fn_0099abf0(X86 *RECOMP_CTX c) {
    {   /* 0099abf0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099abf2 PUSH 0x9f1fcc */
        uint32_t v_ = 0x9f1fccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d28u;  /* 0099abf7 MOV ECX,0xad5d28 */
    {   /* 0099abfc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac01u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99abfcu; recomp_jump(c, 0x99ac01u); return;
}
__attribute__((noinline)) void fn_0099ac01(X86 *RECOMP_CTX c) {
    {   /* 0099ac01 PUSH 0x9de5e0 */
        uint32_t v_ = 0x9de5e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ac06u; recomp_jump(c, 0x99ac0bu); return;
}
__attribute__((noinline)) void fn_0099ac0b(X86 *RECOMP_CTX c) {
    {   /* 0099ac0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ac0c RET */
}
__attribute__((noinline)) void fn_0099ac10(X86 *RECOMP_CTX c) {
    {   /* 0099ac10 PUSH 0x9f200c */
        uint32_t v_ = 0x9f200cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac15 PUSH 0x9f1ff0 */
        uint32_t v_ = 0x9f1ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d40u;  /* 0099ac1a MOV ECX,0xad5d40 */
    {   /* 0099ac1f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac24u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99ac1fu; recomp_jump(c, 0x99ac24u); return;
}
__attribute__((noinline)) void fn_0099ac24(X86 *RECOMP_CTX c) {
    {   /* 0099ac24 PUSH 0x9de5f0 */
        uint32_t v_ = 0x9de5f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ac29u; recomp_jump(c, 0x99ac2eu); return;
}
__attribute__((noinline)) void fn_0099ac2e(X86 *RECOMP_CTX c) {
    {   /* 0099ac2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ac2f RET */
}
__attribute__((noinline)) void fn_0099ac30(X86 *RECOMP_CTX c) {
    {   /* 0099ac30 PUSH 0x9f2040 */
        uint32_t v_ = 0x9f2040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac35 PUSH 0x9f2024 */
        uint32_t v_ = 0x9f2024u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d38u;  /* 0099ac3a MOV ECX,0xad5d38 */
    {   /* 0099ac3f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac44u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99ac3fu; recomp_jump(c, 0x99ac44u); return;
}
__attribute__((noinline)) void fn_0099ac44(X86 *RECOMP_CTX c) {
    {   /* 0099ac44 PUSH 0x9de600 */
        uint32_t v_ = 0x9de600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ac49u; recomp_jump(c, 0x99ac4eu); return;
}
__attribute__((noinline)) void fn_0099ac4e(X86 *RECOMP_CTX c) {
    {   /* 0099ac4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ac4f RET */
}
__attribute__((noinline)) void fn_0099ac50(X86 *RECOMP_CTX c) {
    {   /* 0099ac50 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac52 PUSH 0x9f20d8 */
        uint32_t v_ = 0x9f20d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5d30u;  /* 0099ac57 MOV ECX,0xad5d30 */
    {   /* 0099ac5c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac61u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99ac5cu; recomp_jump(c, 0x99ac61u); return;
}
__attribute__((noinline)) void fn_0099ac61(X86 *RECOMP_CTX c) {
    {   /* 0099ac61 PUSH 0x9de610 */
        uint32_t v_ = 0x9de610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ac66u; recomp_jump(c, 0x99ac6bu); return;
}
__attribute__((noinline)) void fn_0099ac6b(X86 *RECOMP_CTX c) {
    {   /* 0099ac6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ac6c RET */
}
__attribute__((noinline)) void fn_0099ac70(X86 *RECOMP_CTX c) {
    {   /* 0099ac70 PUSH 0xab0fb8 */
        uint32_t v_ = 0xab0fb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac75 PUSH 0x9f23d0 */
        uint32_t v_ = 0x9f23d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5e08u;  /* 0099ac7a MOV ECX,0xad5e08 */
    {   /* 0099ac7f CALL 0x4321a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac84u);
        recomp_call(c, 0x4321a0u);
    }
    c->eip = 0x99ac7fu; recomp_jump(c, 0x99ac84u); return;
}
__attribute__((noinline)) void fn_0099ac84(X86 *RECOMP_CTX c) {
    {   /* 0099ac84 PUSH 0x9de630 */
        uint32_t v_ = 0x9de630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ac89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ac89u; recomp_jump(c, 0x99ac8eu); return;
}
__attribute__((noinline)) void fn_0099ac8e(X86 *RECOMP_CTX c) {
    {   /* 0099ac8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ac8f RET */
}
__attribute__((noinline)) void fn_0099ac90(X86 *RECOMP_CTX c) {
    {   /* 0099ac90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ac95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ac90u; recomp_jump(c, 0x99ac95u); return;
}
__attribute__((noinline)) void fn_0099ac95(X86 *RECOMP_CTX c) {
    wr32(0xad6fe4u, (uint32_t)(c->r[0]));  /* 0099ac95 MOV dword ptr [0xad6fe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ac9a RET */
}
__attribute__((noinline)) void fn_0099aca0(X86 *RECOMP_CTX c) {
    {   /* 0099aca0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aca5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99aca0u; recomp_jump(c, 0x99aca5u); return;
}
__attribute__((noinline)) void fn_0099aca5(X86 *RECOMP_CTX c) {
    wr32(0xad6fb8u, (uint32_t)(c->r[0]));  /* 0099aca5 MOV dword ptr [0xad6fb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099acaa RET */
}
__attribute__((noinline)) void fn_0099acb0(X86 *RECOMP_CTX c) {
    {   /* 0099acb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99acb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99acb0u; recomp_jump(c, 0x99acb5u); return;
}
__attribute__((noinline)) void fn_0099acb5(X86 *RECOMP_CTX c) {
    wr32(0xad6fe0u, (uint32_t)(c->r[0]));  /* 0099acb5 MOV dword ptr [0xad6fe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099acba RET */
}
__attribute__((noinline)) void fn_0099acc0(X86 *RECOMP_CTX c) {
    {   /* 0099acc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99acc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99acc0u; recomp_jump(c, 0x99acc5u); return;
}
__attribute__((noinline)) void fn_0099acc5(X86 *RECOMP_CTX c) {
    wr32(0xad7048u, (uint32_t)(c->r[0]));  /* 0099acc5 MOV dword ptr [0xad7048],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099acca RET */
}
__attribute__((noinline)) void fn_0099acd0(X86 *RECOMP_CTX c) {
    {   /* 0099acd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99acd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99acd0u; recomp_jump(c, 0x99acd5u); return;
}
__attribute__((noinline)) void fn_0099acd5(X86 *RECOMP_CTX c) {
    wr32(0xad7014u, (uint32_t)(c->r[0]));  /* 0099acd5 MOV dword ptr [0xad7014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099acda RET */
}
__attribute__((noinline)) void fn_0099ace0(X86 *RECOMP_CTX c) {
    {   /* 0099ace0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ace5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99ace0u; recomp_jump(c, 0x99ace5u); return;
}
__attribute__((noinline)) void fn_0099ace5(X86 *RECOMP_CTX c) {
    wr32(0xad6fb4u, (uint32_t)(c->r[0]));  /* 0099ace5 MOV dword ptr [0xad6fb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099acea RET */
}
__attribute__((noinline)) void fn_0099acf0(X86 *RECOMP_CTX c) {
    {   /* 0099acf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99acf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99acf0u; recomp_jump(c, 0x99acf5u); return;
}
__attribute__((noinline)) void fn_0099acf5(X86 *RECOMP_CTX c) {
    wr32(0xad7064u, (uint32_t)(c->r[0]));  /* 0099acf5 MOV dword ptr [0xad7064],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099acfa RET */
}
__attribute__((noinline)) void fn_0099ad00(X86 *RECOMP_CTX c) {
    {   /* 0099ad00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99ad00u; recomp_jump(c, 0x99ad05u); return;
}
__attribute__((noinline)) void fn_0099ad05(X86 *RECOMP_CTX c) {
    wr32(0xad6fd0u, (uint32_t)(c->r[0]));  /* 0099ad05 MOV dword ptr [0xad6fd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad0a RET */
}
__attribute__((noinline)) void fn_0099ad10(X86 *RECOMP_CTX c) {
    {   /* 0099ad10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99ad10u; recomp_jump(c, 0x99ad15u); return;
}
__attribute__((noinline)) void fn_0099ad15(X86 *RECOMP_CTX c) {
    wr32(0xad6fd8u, (uint32_t)(c->r[0]));  /* 0099ad15 MOV dword ptr [0xad6fd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad1a RET */
}
__attribute__((noinline)) void fn_0099ad20(X86 *RECOMP_CTX c) {
    {   /* 0099ad20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99ad20u; recomp_jump(c, 0x99ad25u); return;
}
__attribute__((noinline)) void fn_0099ad25(X86 *RECOMP_CTX c) {
    wr32(0xad7068u, (uint32_t)(c->r[0]));  /* 0099ad25 MOV dword ptr [0xad7068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad2a RET */
}
__attribute__((noinline)) void fn_0099ad30(X86 *RECOMP_CTX c) {
    {   /* 0099ad30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99ad30u; recomp_jump(c, 0x99ad35u); return;
}
__attribute__((noinline)) void fn_0099ad35(X86 *RECOMP_CTX c) {
    wr32(0xad7040u, (uint32_t)(c->r[0]));  /* 0099ad35 MOV dword ptr [0xad7040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad3a RET */
}
__attribute__((noinline)) void fn_0099ad40(X86 *RECOMP_CTX c) {
    {   /* 0099ad40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99ad40u; recomp_jump(c, 0x99ad45u); return;
}
__attribute__((noinline)) void fn_0099ad45(X86 *RECOMP_CTX c) {
    wr32(0xad6fd4u, (uint32_t)(c->r[0]));  /* 0099ad45 MOV dword ptr [0xad6fd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad4a RET */
}
__attribute__((noinline)) void fn_0099ad50(X86 *RECOMP_CTX c) {
    {   /* 0099ad50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99ad50u; recomp_jump(c, 0x99ad55u); return;
}
__attribute__((noinline)) void fn_0099ad55(X86 *RECOMP_CTX c) {
    wr32(0xad7058u, (uint32_t)(c->r[0]));  /* 0099ad55 MOV dword ptr [0xad7058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad5a RET */
}
__attribute__((noinline)) void fn_0099ad60(X86 *RECOMP_CTX c) {
    {   /* 0099ad60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99ad60u; recomp_jump(c, 0x99ad65u); return;
}
__attribute__((noinline)) void fn_0099ad65(X86 *RECOMP_CTX c) {
    wr32(0xad6fbcu, (uint32_t)(c->r[0]));  /* 0099ad65 MOV dword ptr [0xad6fbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad6a RET */
}
__attribute__((noinline)) void fn_0099ad70(X86 *RECOMP_CTX c) {
    {   /* 0099ad70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99ad70u; recomp_jump(c, 0x99ad75u); return;
}
__attribute__((noinline)) void fn_0099ad75(X86 *RECOMP_CTX c) {
    wr32(0xad6ff0u, (uint32_t)(c->r[0]));  /* 0099ad75 MOV dword ptr [0xad6ff0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad7a RET */
}
__attribute__((noinline)) void fn_0099ad80(X86 *RECOMP_CTX c) {
    {   /* 0099ad80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99ad80u; recomp_jump(c, 0x99ad85u); return;
}
__attribute__((noinline)) void fn_0099ad85(X86 *RECOMP_CTX c) {
    wr32(0xad7028u, (uint32_t)(c->r[0]));  /* 0099ad85 MOV dword ptr [0xad7028],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad8a RET */
}
__attribute__((noinline)) void fn_0099ad90(X86 *RECOMP_CTX c) {
    {   /* 0099ad90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ad95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99ad90u; recomp_jump(c, 0x99ad95u); return;
}
__attribute__((noinline)) void fn_0099ad95(X86 *RECOMP_CTX c) {
    wr32(0xad7024u, (uint32_t)(c->r[0]));  /* 0099ad95 MOV dword ptr [0xad7024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ad9a RET */
}
__attribute__((noinline)) void fn_0099ada0(X86 *RECOMP_CTX c) {
    {   /* 0099ada0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ada5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99ada0u; recomp_jump(c, 0x99ada5u); return;
}
__attribute__((noinline)) void fn_0099ada5(X86 *RECOMP_CTX c) {
    wr32(0xad703cu, (uint32_t)(c->r[0]));  /* 0099ada5 MOV dword ptr [0xad703c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099adaa RET */
}
__attribute__((noinline)) void fn_0099adb0(X86 *RECOMP_CTX c) {
    {   /* 0099adb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99adb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99adb0u; recomp_jump(c, 0x99adb5u); return;
}
__attribute__((noinline)) void fn_0099adb5(X86 *RECOMP_CTX c) {
    wr32(0xad7018u, (uint32_t)(c->r[0]));  /* 0099adb5 MOV dword ptr [0xad7018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099adba RET */
}
__attribute__((noinline)) void fn_0099adc0(X86 *RECOMP_CTX c) {
    {   /* 0099adc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99adc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99adc0u; recomp_jump(c, 0x99adc5u); return;
}
__attribute__((noinline)) void fn_0099adc5(X86 *RECOMP_CTX c) {
    wr32(0xad6fdcu, (uint32_t)(c->r[0]));  /* 0099adc5 MOV dword ptr [0xad6fdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099adca RET */
}
__attribute__((noinline)) void fn_0099add0(X86 *RECOMP_CTX c) {
    {   /* 0099add0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99add5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99add0u; recomp_jump(c, 0x99add5u); return;
}
__attribute__((noinline)) void fn_0099add5(X86 *RECOMP_CTX c) {
    wr32(0xad7044u, (uint32_t)(c->r[0]));  /* 0099add5 MOV dword ptr [0xad7044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099adda RET */
}
__attribute__((noinline)) void fn_0099ade0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad704cu;  /* 0099ade0 MOV ECX,0xad704c */
    c->eip = 0x99ade5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099ade5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099adf0(X86 *RECOMP_CTX c) {
    {   /* 0099adf0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099adf2 PUSH 0x9f2bcc */
        uint32_t v_ = 0x9f2bccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad702cu;  /* 0099adf7 MOV ECX,0xad702c */
    {   /* 0099adfc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae01u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99adfcu; recomp_jump(c, 0x99ae01u); return;
}
__attribute__((noinline)) void fn_0099ae01(X86 *RECOMP_CTX c) {
    {   /* 0099ae01 PUSH 0x9de650 */
        uint32_t v_ = 0x9de650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ae06u; recomp_jump(c, 0x99ae0bu); return;
}
__attribute__((noinline)) void fn_0099ae0b(X86 *RECOMP_CTX c) {
    {   /* 0099ae0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ae0c RET */
}
__attribute__((noinline)) void fn_0099ae10(X86 *RECOMP_CTX c) {
    {   /* 0099ae10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae12 PUSH 0x9f2bf4 */
        uint32_t v_ = 0x9f2bf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7004u;  /* 0099ae17 MOV ECX,0xad7004 */
    {   /* 0099ae1c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae21u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ae1cu; recomp_jump(c, 0x99ae21u); return;
}
__attribute__((noinline)) void fn_0099ae21(X86 *RECOMP_CTX c) {
    {   /* 0099ae21 PUSH 0x9de660 */
        uint32_t v_ = 0x9de660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ae26u; recomp_jump(c, 0x99ae2bu); return;
}
__attribute__((noinline)) void fn_0099ae2b(X86 *RECOMP_CTX c) {
    {   /* 0099ae2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ae2c RET */
}
__attribute__((noinline)) void fn_0099ae30(X86 *RECOMP_CTX c) {
    {   /* 0099ae30 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae32 PUSH 0x9f2c20 */
        uint32_t v_ = 0x9f2c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6ffcu;  /* 0099ae37 MOV ECX,0xad6ffc */
    {   /* 0099ae3c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae41u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ae3cu; recomp_jump(c, 0x99ae41u); return;
}
__attribute__((noinline)) void fn_0099ae41(X86 *RECOMP_CTX c) {
    {   /* 0099ae41 PUSH 0x9de670 */
        uint32_t v_ = 0x9de670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ae46u; recomp_jump(c, 0x99ae4bu); return;
}
__attribute__((noinline)) void fn_0099ae4b(X86 *RECOMP_CTX c) {
    {   /* 0099ae4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ae4c RET */
}
__attribute__((noinline)) void fn_0099ae50(X86 *RECOMP_CTX c) {
    {   /* 0099ae50 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae52 PUSH 0x9f2c50 */
        uint32_t v_ = 0x9f2c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7034u;  /* 0099ae57 MOV ECX,0xad7034 */
    {   /* 0099ae5c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae61u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ae5cu; recomp_jump(c, 0x99ae61u); return;
}
__attribute__((noinline)) void fn_0099ae61(X86 *RECOMP_CTX c) {
    {   /* 0099ae61 PUSH 0x9de680 */
        uint32_t v_ = 0x9de680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ae66u; recomp_jump(c, 0x99ae6bu); return;
}
__attribute__((noinline)) void fn_0099ae6b(X86 *RECOMP_CTX c) {
    {   /* 0099ae6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ae6c RET */
}
__attribute__((noinline)) void fn_0099ae70(X86 *RECOMP_CTX c) {
    {   /* 0099ae70 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae72 PUSH 0x9f2c80 */
        uint32_t v_ = 0x9f2c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6fa4u;  /* 0099ae77 MOV ECX,0xad6fa4 */
    {   /* 0099ae7c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae81u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ae7cu; recomp_jump(c, 0x99ae81u); return;
}
__attribute__((noinline)) void fn_0099ae81(X86 *RECOMP_CTX c) {
    {   /* 0099ae81 PUSH 0x9de690 */
        uint32_t v_ = 0x9de690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ae8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ae86u; recomp_jump(c, 0x99ae8bu); return;
}
__attribute__((noinline)) void fn_0099ae8b(X86 *RECOMP_CTX c) {
    {   /* 0099ae8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ae8c RET */
}
__attribute__((noinline)) void fn_0099ae90(X86 *RECOMP_CTX c) {
    {   /* 0099ae90 PUSH 0xbb8 */
        uint32_t v_ = 0xbb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ae95 PUSH 0x9f2ca8 */
        uint32_t v_ = 0x9f2ca8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad705cu;  /* 0099ae9a MOV ECX,0xad705c */
    {   /* 0099ae9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aea4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ae9fu; recomp_jump(c, 0x99aea4u); return;
}
__attribute__((noinline)) void fn_0099aea4(X86 *RECOMP_CTX c) {
    {   /* 0099aea4 PUSH 0x9de6a0 */
        uint32_t v_ = 0x9de6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aea9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99aeaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99aea9u; recomp_jump(c, 0x99aeaeu); return;
}
__attribute__((noinline)) void fn_0099aeae(X86 *RECOMP_CTX c) {
    {   /* 0099aeae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aeaf RET */
}
__attribute__((noinline)) void fn_0099aeb0(X86 *RECOMP_CTX c) {
    {   /* 0099aeb0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aeb2 PUSH 0x9f2cd0 */
        uint32_t v_ = 0x9f2cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6fc8u;  /* 0099aeb7 MOV ECX,0xad6fc8 */
    {   /* 0099aebc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aec1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99aebcu; recomp_jump(c, 0x99aec1u); return;
}
__attribute__((noinline)) void fn_0099aec1(X86 *RECOMP_CTX c) {
    {   /* 0099aec1 PUSH 0x9de6b0 */
        uint32_t v_ = 0x9de6b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aec6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99aecbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99aec6u; recomp_jump(c, 0x99aecbu); return;
}
__attribute__((noinline)) void fn_0099aecb(X86 *RECOMP_CTX c) {
    {   /* 0099aecb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aecc RET */
}
__attribute__((noinline)) void fn_0099aed0(X86 *RECOMP_CTX c) {
    {   /* 0099aed0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aed2 PUSH 0x9f2cfc */
        uint32_t v_ = 0x9f2cfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad701cu;  /* 0099aed7 MOV ECX,0xad701c */
    {   /* 0099aedc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aee1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99aedcu; recomp_jump(c, 0x99aee1u); return;
}
__attribute__((noinline)) void fn_0099aee1(X86 *RECOMP_CTX c) {
    {   /* 0099aee1 PUSH 0x9de6c0 */
        uint32_t v_ = 0x9de6c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aee6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99aeebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99aee6u; recomp_jump(c, 0x99aeebu); return;
}
__attribute__((noinline)) void fn_0099aeeb(X86 *RECOMP_CTX c) {
    {   /* 0099aeeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099aeec RET */
}
__attribute__((noinline)) void fn_0099aef0(X86 *RECOMP_CTX c) {
    {   /* 0099aef0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099aef5 PUSH 0x9f2d28 */
        uint32_t v_ = 0x9f2d28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6facu;  /* 0099aefa MOV ECX,0xad6fac */
    {   /* 0099aeff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99af04u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99aeffu; recomp_jump(c, 0x99af04u); return;
}
__attribute__((noinline)) void fn_0099af04(X86 *RECOMP_CTX c) {
    {   /* 0099af04 PUSH 0x9de6d0 */
        uint32_t v_ = 0x9de6d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99af0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99af09u; recomp_jump(c, 0x99af0eu); return;
}
__attribute__((noinline)) void fn_0099af0e(X86 *RECOMP_CTX c) {
    {   /* 0099af0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099af0f RET */
}
__attribute__((noinline)) void fn_0099af10(X86 *RECOMP_CTX c) {
    {   /* 0099af10 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af15 PUSH 0x9f2d54 */
        uint32_t v_ = 0x9f2d54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6fe8u;  /* 0099af1a MOV ECX,0xad6fe8 */
    {   /* 0099af1f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99af24u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99af1fu; recomp_jump(c, 0x99af24u); return;
}
__attribute__((noinline)) void fn_0099af24(X86 *RECOMP_CTX c) {
    {   /* 0099af24 PUSH 0x9de6e0 */
        uint32_t v_ = 0x9de6e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99af2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99af29u; recomp_jump(c, 0x99af2eu); return;
}
__attribute__((noinline)) void fn_0099af2e(X86 *RECOMP_CTX c) {
    {   /* 0099af2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099af2f RET */
}
__attribute__((noinline)) void fn_0099af30(X86 *RECOMP_CTX c) {
    {   /* 0099af30 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af35 PUSH 0x9f2d80 */
        uint32_t v_ = 0x9f2d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6fc0u;  /* 0099af3a MOV ECX,0xad6fc0 */
    {   /* 0099af3f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99af44u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99af3fu; recomp_jump(c, 0x99af44u); return;
}
__attribute__((noinline)) void fn_0099af44(X86 *RECOMP_CTX c) {
    {   /* 0099af44 PUSH 0x9de6f0 */
        uint32_t v_ = 0x9de6f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99af4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99af49u; recomp_jump(c, 0x99af4eu); return;
}
__attribute__((noinline)) void fn_0099af4e(X86 *RECOMP_CTX c) {
    {   /* 0099af4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099af4f RET */
}
__attribute__((noinline)) void fn_0099af50(X86 *RECOMP_CTX c) {
    {   /* 0099af50 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af55 PUSH 0x9f2da8 */
        uint32_t v_ = 0x9f2da8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7050u;  /* 0099af5a MOV ECX,0xad7050 */
    {   /* 0099af5f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99af64u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99af5fu; recomp_jump(c, 0x99af64u); return;
}
__attribute__((noinline)) void fn_0099af64(X86 *RECOMP_CTX c) {
    {   /* 0099af64 PUSH 0x9de700 */
        uint32_t v_ = 0x9de700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99af6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99af69u; recomp_jump(c, 0x99af6eu); return;
}
__attribute__((noinline)) void fn_0099af6e(X86 *RECOMP_CTX c) {
    {   /* 0099af6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099af6f RET */
}
__attribute__((noinline)) void fn_0099af70(X86 *RECOMP_CTX c) {
    {   /* 0099af70 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af75 PUSH 0x9f2dc0 */
        uint32_t v_ = 0x9f2dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad700cu;  /* 0099af7a MOV ECX,0xad700c */
    {   /* 0099af7f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99af84u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99af7fu; recomp_jump(c, 0x99af84u); return;
}
__attribute__((noinline)) void fn_0099af84(X86 *RECOMP_CTX c) {
    {   /* 0099af84 PUSH 0x9de710 */
        uint32_t v_ = 0x9de710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99af8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99af89u; recomp_jump(c, 0x99af8eu); return;
}
__attribute__((noinline)) void fn_0099af8e(X86 *RECOMP_CTX c) {
    {   /* 0099af8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099af8f RET */
}
__attribute__((noinline)) void fn_0099af90(X86 *RECOMP_CTX c) {
    {   /* 0099af90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099af92 PUSH 0x9f2dd8 */
        uint32_t v_ = 0x9f2dd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad6ff4u;  /* 0099af97 MOV ECX,0xad6ff4 */
    {   /* 0099af9c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99afa1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99af9cu; recomp_jump(c, 0x99afa1u); return;
}
__attribute__((noinline)) void fn_0099afa1(X86 *RECOMP_CTX c) {
    {   /* 0099afa1 PUSH 0x9de720 */
        uint32_t v_ = 0x9de720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099afa6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99afabu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99afa6u; recomp_jump(c, 0x99afabu); return;
}
__attribute__((noinline)) void fn_0099afab(X86 *RECOMP_CTX c) {
    {   /* 0099afab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099afac RET */
}
__attribute__((noinline)) void fn_0099afb0(X86 *RECOMP_CTX c) {
    {   /* 0099afb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99afb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99afb0u; recomp_jump(c, 0x99afb5u); return;
}
__attribute__((noinline)) void fn_0099afb5(X86 *RECOMP_CTX c) {
    wr32(0xad738cu, (uint32_t)(c->r[0]));  /* 0099afb5 MOV dword ptr [0xad738c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099afba RET */
}
__attribute__((noinline)) void fn_0099afc0(X86 *RECOMP_CTX c) {
    {   /* 0099afc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99afc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99afc0u; recomp_jump(c, 0x99afc5u); return;
}
__attribute__((noinline)) void fn_0099afc5(X86 *RECOMP_CTX c) {
    wr32(0xad7338u, (uint32_t)(c->r[0]));  /* 0099afc5 MOV dword ptr [0xad7338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099afca RET */
}
__attribute__((noinline)) void fn_0099afd0(X86 *RECOMP_CTX c) {
    {   /* 0099afd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99afd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99afd0u; recomp_jump(c, 0x99afd5u); return;
}
__attribute__((noinline)) void fn_0099afd5(X86 *RECOMP_CTX c) {
    wr32(0xad7368u, (uint32_t)(c->r[0]));  /* 0099afd5 MOV dword ptr [0xad7368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099afda RET */
}
__attribute__((noinline)) void fn_0099afe0(X86 *RECOMP_CTX c) {
    {   /* 0099afe0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99afe5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99afe0u; recomp_jump(c, 0x99afe5u); return;
}
__attribute__((noinline)) void fn_0099afe5(X86 *RECOMP_CTX c) {
    wr32(0xad73f8u, (uint32_t)(c->r[0]));  /* 0099afe5 MOV dword ptr [0xad73f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099afea RET */
}
__attribute__((noinline)) void fn_0099aff0(X86 *RECOMP_CTX c) {
    {   /* 0099aff0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99aff5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99aff0u; recomp_jump(c, 0x99aff5u); return;
}
__attribute__((noinline)) void fn_0099aff5(X86 *RECOMP_CTX c) {
    wr32(0xad739cu, (uint32_t)(c->r[0]));  /* 0099aff5 MOV dword ptr [0xad739c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099affa RET */
}
__attribute__((noinline)) void fn_0099b000(X86 *RECOMP_CTX c) {
    {   /* 0099b000 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b005u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99b000u; recomp_jump(c, 0x99b005u); return;
}
__attribute__((noinline)) void fn_0099b005(X86 *RECOMP_CTX c) {
    wr32(0xad732cu, (uint32_t)(c->r[0]));  /* 0099b005 MOV dword ptr [0xad732c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b00a RET */
}
__attribute__((noinline)) void fn_0099b010(X86 *RECOMP_CTX c) {
    {   /* 0099b010 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b015u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99b010u; recomp_jump(c, 0x99b015u); return;
}
__attribute__((noinline)) void fn_0099b015(X86 *RECOMP_CTX c) {
    wr32(0xad741cu, (uint32_t)(c->r[0]));  /* 0099b015 MOV dword ptr [0xad741c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b01a RET */
}
__attribute__((noinline)) void fn_0099b020(X86 *RECOMP_CTX c) {
    {   /* 0099b020 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b025u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99b020u; recomp_jump(c, 0x99b025u); return;
}
__attribute__((noinline)) void fn_0099b025(X86 *RECOMP_CTX c) {
    wr32(0xad7348u, (uint32_t)(c->r[0]));  /* 0099b025 MOV dword ptr [0xad7348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b02a RET */
}
__attribute__((noinline)) void fn_0099b030(X86 *RECOMP_CTX c) {
    {   /* 0099b030 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b035u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99b030u; recomp_jump(c, 0x99b035u); return;
}
__attribute__((noinline)) void fn_0099b035(X86 *RECOMP_CTX c) {
    wr32(0xad7350u, (uint32_t)(c->r[0]));  /* 0099b035 MOV dword ptr [0xad7350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b03a RET */
}
__attribute__((noinline)) void fn_0099b040(X86 *RECOMP_CTX c) {
    {   /* 0099b040 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b045u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99b040u; recomp_jump(c, 0x99b045u); return;
}
__attribute__((noinline)) void fn_0099b045(X86 *RECOMP_CTX c) {
    wr32(0xad7420u, (uint32_t)(c->r[0]));  /* 0099b045 MOV dword ptr [0xad7420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b04a RET */
}
__attribute__((noinline)) void fn_0099b050(X86 *RECOMP_CTX c) {
    {   /* 0099b050 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b055u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99b050u; recomp_jump(c, 0x99b055u); return;
}
__attribute__((noinline)) void fn_0099b055(X86 *RECOMP_CTX c) {
    wr32(0xad73e8u, (uint32_t)(c->r[0]));  /* 0099b055 MOV dword ptr [0xad73e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b05a RET */
}
__attribute__((noinline)) void fn_0099b060(X86 *RECOMP_CTX c) {
    {   /* 0099b060 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b065u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99b060u; recomp_jump(c, 0x99b065u); return;
}
__attribute__((noinline)) void fn_0099b065(X86 *RECOMP_CTX c) {
    wr32(0xad734cu, (uint32_t)(c->r[0]));  /* 0099b065 MOV dword ptr [0xad734c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b06a RET */
}
__attribute__((noinline)) void fn_0099b070(X86 *RECOMP_CTX c) {
    {   /* 0099b070 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b075u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99b070u; recomp_jump(c, 0x99b075u); return;
}
__attribute__((noinline)) void fn_0099b075(X86 *RECOMP_CTX c) {
    wr32(0xad7410u, (uint32_t)(c->r[0]));  /* 0099b075 MOV dword ptr [0xad7410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b07a RET */
}
__attribute__((noinline)) void fn_0099b080(X86 *RECOMP_CTX c) {
    {   /* 0099b080 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b085u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99b080u; recomp_jump(c, 0x99b085u); return;
}
__attribute__((noinline)) void fn_0099b085(X86 *RECOMP_CTX c) {
    wr32(0xad733cu, (uint32_t)(c->r[0]));  /* 0099b085 MOV dword ptr [0xad733c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b08a RET */
}
__attribute__((noinline)) void fn_0099b090(X86 *RECOMP_CTX c) {
    {   /* 0099b090 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b095u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99b090u; recomp_jump(c, 0x99b095u); return;
}
__attribute__((noinline)) void fn_0099b095(X86 *RECOMP_CTX c) {
    wr32(0xad7390u, (uint32_t)(c->r[0]));  /* 0099b095 MOV dword ptr [0xad7390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b09a RET */
}
__attribute__((noinline)) void fn_0099b0a0(X86 *RECOMP_CTX c) {
    {   /* 0099b0a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b0a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99b0a0u; recomp_jump(c, 0x99b0a5u); return;
}
__attribute__((noinline)) void fn_0099b0a5(X86 *RECOMP_CTX c) {
    wr32(0xad73b0u, (uint32_t)(c->r[0]));  /* 0099b0a5 MOV dword ptr [0xad73b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b0aa RET */
}
__attribute__((noinline)) void fn_0099b0b0(X86 *RECOMP_CTX c) {
    {   /* 0099b0b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b0b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99b0b0u; recomp_jump(c, 0x99b0b5u); return;
}
__attribute__((noinline)) void fn_0099b0b5(X86 *RECOMP_CTX c) {
    wr32(0xad73acu, (uint32_t)(c->r[0]));  /* 0099b0b5 MOV dword ptr [0xad73ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b0ba RET */
}
__attribute__((noinline)) void fn_0099b0c0(X86 *RECOMP_CTX c) {
    {   /* 0099b0c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b0c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99b0c0u; recomp_jump(c, 0x99b0c5u); return;
}
__attribute__((noinline)) void fn_0099b0c5(X86 *RECOMP_CTX c) {
    wr32(0xad73e4u, (uint32_t)(c->r[0]));  /* 0099b0c5 MOV dword ptr [0xad73e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b0ca RET */
}
__attribute__((noinline)) void fn_0099b0d0(X86 *RECOMP_CTX c) {
    {   /* 0099b0d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b0d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99b0d0u; recomp_jump(c, 0x99b0d5u); return;
}
__attribute__((noinline)) void fn_0099b0d5(X86 *RECOMP_CTX c) {
    wr32(0xad73a8u, (uint32_t)(c->r[0]));  /* 0099b0d5 MOV dword ptr [0xad73a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b0da RET */
}
__attribute__((noinline)) void fn_0099b0e0(X86 *RECOMP_CTX c) {
    {   /* 0099b0e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b0e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99b0e0u; recomp_jump(c, 0x99b0e5u); return;
}
__attribute__((noinline)) void fn_0099b0e5(X86 *RECOMP_CTX c) {
    wr32(0xad7354u, (uint32_t)(c->r[0]));  /* 0099b0e5 MOV dword ptr [0xad7354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b0ea RET */
}
__attribute__((noinline)) void fn_0099b0f0(X86 *RECOMP_CTX c) {
    {   /* 0099b0f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b0f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99b0f0u; recomp_jump(c, 0x99b0f5u); return;
}
__attribute__((noinline)) void fn_0099b0f5(X86 *RECOMP_CTX c) {
    wr32(0xad73ecu, (uint32_t)(c->r[0]));  /* 0099b0f5 MOV dword ptr [0xad73ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b0fa RET */
}
__attribute__((noinline)) void fn_0099b100(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad73fcu;  /* 0099b100 MOV ECX,0xad73fc */
    c->eip = 0x99b105u; recomp_jump(c, 0x6f0c20u); return;  /* 0099b105 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099b110(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7328u;  /* 0099b110 MOV ECX,0xad7328 */
    c->eip = 0x99b115u; recomp_jump(c, 0x721d00u); return;  /* 0099b115 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_0099b120(X86 *RECOMP_CTX c) {
    {   /* 0099b120 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b122 PUSH 0x9f33ec */
        uint32_t v_ = 0x9f33ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7310u;  /* 0099b127 MOV ECX,0xad7310 */
    {   /* 0099b12c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b131u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b12cu; recomp_jump(c, 0x99b131u); return;
}
__attribute__((noinline)) void fn_0099b131(X86 *RECOMP_CTX c) {
    {   /* 0099b131 PUSH 0x9de760 */
        uint32_t v_ = 0x9de760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b136 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b13bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b136u; recomp_jump(c, 0x99b13bu); return;
}
__attribute__((noinline)) void fn_0099b13b(X86 *RECOMP_CTX c) {
    {   /* 0099b13b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b13c RET */
}
__attribute__((noinline)) void fn_0099b140(X86 *RECOMP_CTX c) {
    {   /* 0099b140 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b142 PUSH 0x9f3410 */
        uint32_t v_ = 0x9f3410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7384u;  /* 0099b147 MOV ECX,0xad7384 */
    {   /* 0099b14c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b151u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b14cu; recomp_jump(c, 0x99b151u); return;
}
__attribute__((noinline)) void fn_0099b151(X86 *RECOMP_CTX c) {
    {   /* 0099b151 PUSH 0x9de770 */
        uint32_t v_ = 0x9de770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b156 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b15bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b156u; recomp_jump(c, 0x99b15bu); return;
}
__attribute__((noinline)) void fn_0099b15b(X86 *RECOMP_CTX c) {
    {   /* 0099b15b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b15c RET */
}
__attribute__((noinline)) void fn_0099b160(X86 *RECOMP_CTX c) {
    {   /* 0099b160 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b162 PUSH 0x9f3434 */
        uint32_t v_ = 0x9f3434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7408u;  /* 0099b167 MOV ECX,0xad7408 */
    {   /* 0099b16c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b171u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99b16cu; recomp_jump(c, 0x99b171u); return;
}
__attribute__((noinline)) void fn_0099b171(X86 *RECOMP_CTX c) {
    {   /* 0099b171 PUSH 0x9de780 */
        uint32_t v_ = 0x9de780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b176 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b17bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b176u; recomp_jump(c, 0x99b17bu); return;
}
__attribute__((noinline)) void fn_0099b17b(X86 *RECOMP_CTX c) {
    {   /* 0099b17b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b17c RET */
}
__attribute__((noinline)) void fn_0099b180(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad84c0u);  /* 0099b180 MOV EAX,dword ptr [0xad84c0] */
    c->r[1] = (c->r[0] + 0x2u);  /* 0099b185 LEA ECX,dword ptr [EAX + 0x2] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[0]);  /* 0099b188 IMUL ECX,EAX */
    {   /* 0099b18b INC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0099b18c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b18d PUSH 0x9f3454 */
        uint32_t v_ = 0x9f3454u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7360u;  /* 0099b192 MOV ECX,0xad7360 */
    {   /* 0099b197 CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b19cu);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99b197u; recomp_jump(c, 0x99b19cu); return;
}
__attribute__((noinline)) void fn_0099b19c(X86 *RECOMP_CTX c) {
    {   /* 0099b19c PUSH 0x9de790 */
        uint32_t v_ = 0x9de790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b1a1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b1a6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b1a1u; recomp_jump(c, 0x99b1a6u); return;
}
__attribute__((noinline)) void fn_0099b1a6(X86 *RECOMP_CTX c) {
    {   /* 0099b1a6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b1a7 RET */
}
__attribute__((noinline)) void fn_0099b1b0(X86 *RECOMP_CTX c) {
    {   /* 0099b1b0 PUSH 0x9f348c */
        uint32_t v_ = 0x9f348cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b1b5 PUSH 0x9f3474 */
        uint32_t v_ = 0x9f3474u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7358u;  /* 0099b1ba MOV ECX,0xad7358 */
    {   /* 0099b1bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b1c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b1bfu; recomp_jump(c, 0x99b1c4u); return;
}
__attribute__((noinline)) void fn_0099b1c4(X86 *RECOMP_CTX c) {
    {   /* 0099b1c4 PUSH 0x9de7a0 */
        uint32_t v_ = 0x9de7a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b1c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b1ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b1c9u; recomp_jump(c, 0x99b1ceu); return;
}
__attribute__((noinline)) void fn_0099b1ce(X86 *RECOMP_CTX c) {
    {   /* 0099b1ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b1cf RET */
}
__attribute__((noinline)) void fn_0099b1d0(X86 *RECOMP_CTX c) {
    {   /* 0099b1d0 PUSH 0x9f348c */
        uint32_t v_ = 0x9f348cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b1d5 PUSH 0x9f349c */
        uint32_t v_ = 0x9f349cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7318u;  /* 0099b1da MOV ECX,0xad7318 */
    {   /* 0099b1df CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b1e4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b1dfu; recomp_jump(c, 0x99b1e4u); return;
}
__attribute__((noinline)) void fn_0099b1e4(X86 *RECOMP_CTX c) {
    {   /* 0099b1e4 PUSH 0x9de7b0 */
        uint32_t v_ = 0x9de7b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b1e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b1eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b1e9u; recomp_jump(c, 0x99b1eeu); return;
}
__attribute__((noinline)) void fn_0099b1ee(X86 *RECOMP_CTX c) {
    {   /* 0099b1ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b1ef RET */
}
__attribute__((noinline)) void fn_0099b1f0(X86 *RECOMP_CTX c) {
    {   /* 0099b1f0 PUSH 0x9f348c */
        uint32_t v_ = 0x9f348cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b1f5 PUSH 0x9f34b4 */
        uint32_t v_ = 0x9f34b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73f0u;  /* 0099b1fa MOV ECX,0xad73f0 */
    {   /* 0099b1ff CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b204u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b1ffu; recomp_jump(c, 0x99b204u); return;
}
__attribute__((noinline)) void fn_0099b204(X86 *RECOMP_CTX c) {
    {   /* 0099b204 PUSH 0x9de7c0 */
        uint32_t v_ = 0x9de7c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b209 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b20eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b209u; recomp_jump(c, 0x99b20eu); return;
}
__attribute__((noinline)) void fn_0099b20e(X86 *RECOMP_CTX c) {
    {   /* 0099b20e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b20f RET */
}
__attribute__((noinline)) void fn_0099b210(X86 *RECOMP_CTX c) {
    {   /* 0099b210 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b215 PUSH 0x9f34cc */
        uint32_t v_ = 0x9f34ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7394u;  /* 0099b21a MOV ECX,0xad7394 */
    {   /* 0099b21f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b224u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b21fu; recomp_jump(c, 0x99b224u); return;
}
__attribute__((noinline)) void fn_0099b224(X86 *RECOMP_CTX c) {
    {   /* 0099b224 PUSH 0x9de7d0 */
        uint32_t v_ = 0x9de7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b229 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b22eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b229u; recomp_jump(c, 0x99b22eu); return;
}
__attribute__((noinline)) void fn_0099b22e(X86 *RECOMP_CTX c) {
    {   /* 0099b22e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b22f RET */
}
__attribute__((noinline)) void fn_0099b230(X86 *RECOMP_CTX c) {
    {   /* 0099b230 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b232 PUSH 0x9f34e4 */
        uint32_t v_ = 0x9f34e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad737cu;  /* 0099b237 MOV ECX,0xad737c */
    {   /* 0099b23c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b241u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b23cu; recomp_jump(c, 0x99b241u); return;
}
__attribute__((noinline)) void fn_0099b241(X86 *RECOMP_CTX c) {
    {   /* 0099b241 PUSH 0x9de7e0 */
        uint32_t v_ = 0x9de7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b246 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b24bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b246u; recomp_jump(c, 0x99b24bu); return;
}
__attribute__((noinline)) void fn_0099b24b(X86 *RECOMP_CTX c) {
    {   /* 0099b24b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b24c RET */
}
__attribute__((noinline)) void fn_0099b250(X86 *RECOMP_CTX c) {
    {   /* 0099b250 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b252 PUSH 0x9f34f8 */
        uint32_t v_ = 0x9f34f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad736cu;  /* 0099b257 MOV ECX,0xad736c */
    {   /* 0099b25c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b261u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b25cu; recomp_jump(c, 0x99b261u); return;
}
__attribute__((noinline)) void fn_0099b261(X86 *RECOMP_CTX c) {
    {   /* 0099b261 PUSH 0x9de7f0 */
        uint32_t v_ = 0x9de7f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b266 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b26bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b266u; recomp_jump(c, 0x99b26bu); return;
}
__attribute__((noinline)) void fn_0099b26b(X86 *RECOMP_CTX c) {
    {   /* 0099b26b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b26c RET */
}
__attribute__((noinline)) void fn_0099b270(X86 *RECOMP_CTX c) {
    {   /* 0099b270 PUSH 0x42be0000 */
        uint32_t v_ = 0x42be0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b275 PUSH 0x9f350c */
        uint32_t v_ = 0x9f350cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7414u;  /* 0099b27a MOV ECX,0xad7414 */
    {   /* 0099b27f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b284u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b27fu; recomp_jump(c, 0x99b284u); return;
}
__attribute__((noinline)) void fn_0099b284(X86 *RECOMP_CTX c) {
    {   /* 0099b284 PUSH 0x9de800 */
        uint32_t v_ = 0x9de800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b28eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b289u; recomp_jump(c, 0x99b28eu); return;
}
__attribute__((noinline)) void fn_0099b28e(X86 *RECOMP_CTX c) {
    {   /* 0099b28e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b28f RET */
}
__attribute__((noinline)) void fn_0099b290(X86 *RECOMP_CTX c) {
    {   /* 0099b290 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b292 PUSH 0x9f3524 */
        uint32_t v_ = 0x9f3524u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73bcu;  /* 0099b297 MOV ECX,0xad73bc */
    {   /* 0099b29c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b2a1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b29cu; recomp_jump(c, 0x99b2a1u); return;
}
__attribute__((noinline)) void fn_0099b2a1(X86 *RECOMP_CTX c) {
    {   /* 0099b2a1 PUSH 0x9de810 */
        uint32_t v_ = 0x9de810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b2a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b2abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b2a6u; recomp_jump(c, 0x99b2abu); return;
}
__attribute__((noinline)) void fn_0099b2ab(X86 *RECOMP_CTX c) {
    {   /* 0099b2ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b2ac RET */
}
__attribute__((noinline)) void fn_0099b2b0(X86 *RECOMP_CTX c) {
    {   /* 0099b2b0 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b2b2 PUSH 0x9f3544 */
        uint32_t v_ = 0x9f3544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73b4u;  /* 0099b2b7 MOV ECX,0xad73b4 */
    {   /* 0099b2bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b2c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b2bcu; recomp_jump(c, 0x99b2c1u); return;
}
__attribute__((noinline)) void fn_0099b2c1(X86 *RECOMP_CTX c) {
    {   /* 0099b2c1 PUSH 0x9de820 */
        uint32_t v_ = 0x9de820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b2c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b2cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b2c6u; recomp_jump(c, 0x99b2cbu); return;
}
__attribute__((noinline)) void fn_0099b2cb(X86 *RECOMP_CTX c) {
    {   /* 0099b2cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b2cc RET */
}
__attribute__((noinline)) void fn_0099b2d0(X86 *RECOMP_CTX c) {
    {   /* 0099b2d0 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b2d2 PUSH 0x9f3554 */
        uint32_t v_ = 0x9f3554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7340u;  /* 0099b2d7 MOV ECX,0xad7340 */
    {   /* 0099b2dc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b2e1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b2dcu; recomp_jump(c, 0x99b2e1u); return;
}
__attribute__((noinline)) void fn_0099b2e1(X86 *RECOMP_CTX c) {
    {   /* 0099b2e1 PUSH 0x9de830 */
        uint32_t v_ = 0x9de830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b2e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b2ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b2e6u; recomp_jump(c, 0x99b2ebu); return;
}
__attribute__((noinline)) void fn_0099b2eb(X86 *RECOMP_CTX c) {
    {   /* 0099b2eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b2ec RET */
}
__attribute__((noinline)) void fn_0099b2f0(X86 *RECOMP_CTX c) {
    {   /* 0099b2f0 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b2f5 PUSH 0x9f3574 */
        uint32_t v_ = 0x9f3574u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7330u;  /* 0099b2fa MOV ECX,0xad7330 */
    {   /* 0099b2ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b304u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b2ffu; recomp_jump(c, 0x99b304u); return;
}
__attribute__((noinline)) void fn_0099b304(X86 *RECOMP_CTX c) {
    {   /* 0099b304 PUSH 0x9de840 */
        uint32_t v_ = 0x9de840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b309 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b30eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b309u; recomp_jump(c, 0x99b30eu); return;
}
__attribute__((noinline)) void fn_0099b30e(X86 *RECOMP_CTX c) {
    {   /* 0099b30e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b30f RET */
}
__attribute__((noinline)) void fn_0099b310(X86 *RECOMP_CTX c) {
    {   /* 0099b310 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b315 PUSH 0x9f358c */
        uint32_t v_ = 0x9f358cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73c4u;  /* 0099b31a MOV ECX,0xad73c4 */
    {   /* 0099b31f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b324u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99b31fu; recomp_jump(c, 0x99b324u); return;
}
__attribute__((noinline)) void fn_0099b324(X86 *RECOMP_CTX c) {
    {   /* 0099b324 PUSH 0x9de850 */
        uint32_t v_ = 0x9de850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b329 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b32eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b329u; recomp_jump(c, 0x99b32eu); return;
}
__attribute__((noinline)) void fn_0099b32e(X86 *RECOMP_CTX c) {
    {   /* 0099b32e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b32f RET */
}
__attribute__((noinline)) void fn_0099b330(X86 *RECOMP_CTX c) {
    {   /* 0099b330 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b335 PUSH 0x9f35a0 */
        uint32_t v_ = 0x9f35a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7424u;  /* 0099b33a MOV ECX,0xad7424 */
    {   /* 0099b33f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b344u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99b33fu; recomp_jump(c, 0x99b344u); return;
}
__attribute__((noinline)) void fn_0099b344(X86 *RECOMP_CTX c) {
    {   /* 0099b344 PUSH 0x9de860 */
        uint32_t v_ = 0x9de860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b349 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b34eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b349u; recomp_jump(c, 0x99b34eu); return;
}
__attribute__((noinline)) void fn_0099b34e(X86 *RECOMP_CTX c) {
    {   /* 0099b34e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b34f RET */
}
__attribute__((noinline)) void fn_0099b350(X86 *RECOMP_CTX c) {
    {   /* 0099b350 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b352 PUSH 0x9f35b4 */
        uint32_t v_ = 0x9f35b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73a0u;  /* 0099b357 MOV ECX,0xad73a0 */
    {   /* 0099b35c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b361u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b35cu; recomp_jump(c, 0x99b361u); return;
}
__attribute__((noinline)) void fn_0099b361(X86 *RECOMP_CTX c) {
    {   /* 0099b361 PUSH 0x9de870 */
        uint32_t v_ = 0x9de870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b366 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b36bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b366u; recomp_jump(c, 0x99b36bu); return;
}
__attribute__((noinline)) void fn_0099b36b(X86 *RECOMP_CTX c) {
    {   /* 0099b36b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b36c RET */
}
__attribute__((noinline)) void fn_0099b370(X86 *RECOMP_CTX c) {
    {   /* 0099b370 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b372 PUSH 0x9f35dc */
        uint32_t v_ = 0x9f35dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73ccu;  /* 0099b377 MOV ECX,0xad73cc */
    {   /* 0099b37c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b381u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b37cu; recomp_jump(c, 0x99b381u); return;
}
__attribute__((noinline)) void fn_0099b381(X86 *RECOMP_CTX c) {
    {   /* 0099b381 PUSH 0x9de880 */
        uint32_t v_ = 0x9de880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b386 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b38bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b386u; recomp_jump(c, 0x99b38bu); return;
}
__attribute__((noinline)) void fn_0099b38b(X86 *RECOMP_CTX c) {
    {   /* 0099b38b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b38c RET */
}
__attribute__((noinline)) void fn_0099b390(X86 *RECOMP_CTX c) {
    {   /* 0099b390 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b392 PUSH 0x9f35f4 */
        uint32_t v_ = 0x9f35f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7400u;  /* 0099b397 MOV ECX,0xad7400 */
    {   /* 0099b39c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b3a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b39cu; recomp_jump(c, 0x99b3a1u); return;
}
__attribute__((noinline)) void fn_0099b3a1(X86 *RECOMP_CTX c) {
    {   /* 0099b3a1 PUSH 0x9de890 */
        uint32_t v_ = 0x9de890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b3a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b3abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b3a6u; recomp_jump(c, 0x99b3abu); return;
}
__attribute__((noinline)) void fn_0099b3ab(X86 *RECOMP_CTX c) {
    {   /* 0099b3ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b3ac RET */
}
__attribute__((noinline)) void fn_0099b3b0(X86 *RECOMP_CTX c) {
    {   /* 0099b3b0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b3b2 PUSH 0x9f3608 */
        uint32_t v_ = 0x9f3608u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73d4u;  /* 0099b3b7 MOV ECX,0xad73d4 */
    {   /* 0099b3bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b3c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b3bcu; recomp_jump(c, 0x99b3c1u); return;
}
__attribute__((noinline)) void fn_0099b3c1(X86 *RECOMP_CTX c) {
    {   /* 0099b3c1 PUSH 0x9de8a0 */
        uint32_t v_ = 0x9de8a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b3c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b3cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b3c6u; recomp_jump(c, 0x99b3cbu); return;
}
__attribute__((noinline)) void fn_0099b3cb(X86 *RECOMP_CTX c) {
    {   /* 0099b3cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b3cc RET */
}
__attribute__((noinline)) void fn_0099b3d0(X86 *RECOMP_CTX c) {
    {   /* 0099b3d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b3d2 PUSH 0x9f3618 */
        uint32_t v_ = 0x9f3618u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7374u;  /* 0099b3d7 MOV ECX,0xad7374 */
    {   /* 0099b3dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b3e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b3dcu; recomp_jump(c, 0x99b3e1u); return;
}
__attribute__((noinline)) void fn_0099b3e1(X86 *RECOMP_CTX c) {
    {   /* 0099b3e1 PUSH 0x9de8b0 */
        uint32_t v_ = 0x9de8b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b3e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b3ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b3e6u; recomp_jump(c, 0x99b3ebu); return;
}
__attribute__((noinline)) void fn_0099b3eb(X86 *RECOMP_CTX c) {
    {   /* 0099b3eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b3ec RET */
}
__attribute__((noinline)) void fn_0099b3f0(X86 *RECOMP_CTX c) {
    {   /* 0099b3f0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b3f5 PUSH 0x9f364c */
        uint32_t v_ = 0x9f364cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad73dcu;  /* 0099b3fa MOV ECX,0xad73dc */
    {   /* 0099b3ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b404u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99b3ffu; recomp_jump(c, 0x99b404u); return;
}
__attribute__((noinline)) void fn_0099b404(X86 *RECOMP_CTX c) {
    {   /* 0099b404 PUSH 0x9de8c0 */
        uint32_t v_ = 0x9de8c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b409 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b40eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b409u; recomp_jump(c, 0x99b40eu); return;
}
__attribute__((noinline)) void fn_0099b40e(X86 *RECOMP_CTX c) {
    {   /* 0099b40e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b40f RET */
}
__attribute__((noinline)) void fn_0099b410(X86 *RECOMP_CTX c) {
    {   /* 0099b410 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b415 PUSH 0x9f3664 */
        uint32_t v_ = 0x9f3664u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7320u;  /* 0099b41a MOV ECX,0xad7320 */
    {   /* 0099b41f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b424u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99b41fu; recomp_jump(c, 0x99b424u); return;
}
__attribute__((noinline)) void fn_0099b424(X86 *RECOMP_CTX c) {
    {   /* 0099b424 PUSH 0x9de8d0 */
        uint32_t v_ = 0x9de8d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b429 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b42eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b429u; recomp_jump(c, 0x99b42eu); return;
}
__attribute__((noinline)) void fn_0099b42e(X86 *RECOMP_CTX c) {
    {   /* 0099b42e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b42f RET */
}
__attribute__((noinline)) void fn_0099b430(X86 *RECOMP_CTX c) {
    {   /* 0099b430 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b435u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99b430u; recomp_jump(c, 0x99b435u); return;
}
__attribute__((noinline)) void fn_0099b435(X86 *RECOMP_CTX c) {
    wr32(0xad770cu, (uint32_t)(c->r[0]));  /* 0099b435 MOV dword ptr [0xad770c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b43a RET */
}
__attribute__((noinline)) void fn_0099b440(X86 *RECOMP_CTX c) {
    {   /* 0099b440 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b445u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99b440u; recomp_jump(c, 0x99b445u); return;
}
__attribute__((noinline)) void fn_0099b445(X86 *RECOMP_CTX c) {
    wr32(0xad76e0u, (uint32_t)(c->r[0]));  /* 0099b445 MOV dword ptr [0xad76e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b44a RET */
}
__attribute__((noinline)) void fn_0099b450(X86 *RECOMP_CTX c) {
    {   /* 0099b450 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b455u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99b450u; recomp_jump(c, 0x99b455u); return;
}
__attribute__((noinline)) void fn_0099b455(X86 *RECOMP_CTX c) {
    wr32(0xad7700u, (uint32_t)(c->r[0]));  /* 0099b455 MOV dword ptr [0xad7700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b45a RET */
}
__attribute__((noinline)) void fn_0099b460(X86 *RECOMP_CTX c) {
    {   /* 0099b460 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b465u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99b460u; recomp_jump(c, 0x99b465u); return;
}
__attribute__((noinline)) void fn_0099b465(X86 *RECOMP_CTX c) {
    wr32(0xad7768u, (uint32_t)(c->r[0]));  /* 0099b465 MOV dword ptr [0xad7768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b46a RET */
}
__attribute__((noinline)) void fn_0099b470(X86 *RECOMP_CTX c) {
    {   /* 0099b470 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b475u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99b470u; recomp_jump(c, 0x99b475u); return;
}
__attribute__((noinline)) void fn_0099b475(X86 *RECOMP_CTX c) {
    wr32(0xad772cu, (uint32_t)(c->r[0]));  /* 0099b475 MOV dword ptr [0xad772c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b47a RET */
}
__attribute__((noinline)) void fn_0099b480(X86 *RECOMP_CTX c) {
    {   /* 0099b480 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b485u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99b480u; recomp_jump(c, 0x99b485u); return;
}
__attribute__((noinline)) void fn_0099b485(X86 *RECOMP_CTX c) {
    wr32(0xad76dcu, (uint32_t)(c->r[0]));  /* 0099b485 MOV dword ptr [0xad76dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b48a RET */
}
__attribute__((noinline)) void fn_0099b490(X86 *RECOMP_CTX c) {
    {   /* 0099b490 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b495u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99b490u; recomp_jump(c, 0x99b495u); return;
}
__attribute__((noinline)) void fn_0099b495(X86 *RECOMP_CTX c) {
    wr32(0xad778cu, (uint32_t)(c->r[0]));  /* 0099b495 MOV dword ptr [0xad778c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b49a RET */
}
__attribute__((noinline)) void fn_0099b4a0(X86 *RECOMP_CTX c) {
    {   /* 0099b4a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b4a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99b4a0u; recomp_jump(c, 0x99b4a5u); return;
}
__attribute__((noinline)) void fn_0099b4a5(X86 *RECOMP_CTX c) {
    wr32(0xad76e8u, (uint32_t)(c->r[0]));  /* 0099b4a5 MOV dword ptr [0xad76e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b4aa RET */
}
__attribute__((noinline)) void fn_0099b4b0(X86 *RECOMP_CTX c) {
    {   /* 0099b4b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b4b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99b4b0u; recomp_jump(c, 0x99b4b5u); return;
}
__attribute__((noinline)) void fn_0099b4b5(X86 *RECOMP_CTX c) {
    wr32(0xad76f8u, (uint32_t)(c->r[0]));  /* 0099b4b5 MOV dword ptr [0xad76f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b4ba RET */
}
__attribute__((noinline)) void fn_0099b4c0(X86 *RECOMP_CTX c) {
    {   /* 0099b4c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b4c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99b4c0u; recomp_jump(c, 0x99b4c5u); return;
}
__attribute__((noinline)) void fn_0099b4c5(X86 *RECOMP_CTX c) {
    wr32(0xad77a8u, (uint32_t)(c->r[0]));  /* 0099b4c5 MOV dword ptr [0xad77a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b4ca RET */
}
__attribute__((noinline)) void fn_0099b4d0(X86 *RECOMP_CTX c) {
    {   /* 0099b4d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b4d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99b4d0u; recomp_jump(c, 0x99b4d5u); return;
}
__attribute__((noinline)) void fn_0099b4d5(X86 *RECOMP_CTX c) {
    wr32(0xad7760u, (uint32_t)(c->r[0]));  /* 0099b4d5 MOV dword ptr [0xad7760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b4da RET */
}
__attribute__((noinline)) void fn_0099b4e0(X86 *RECOMP_CTX c) {
    {   /* 0099b4e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b4e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99b4e0u; recomp_jump(c, 0x99b4e5u); return;
}
__attribute__((noinline)) void fn_0099b4e5(X86 *RECOMP_CTX c) {
    wr32(0xad76ecu, (uint32_t)(c->r[0]));  /* 0099b4e5 MOV dword ptr [0xad76ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b4ea RET */
}
__attribute__((noinline)) void fn_0099b4f0(X86 *RECOMP_CTX c) {
    {   /* 0099b4f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b4f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99b4f0u; recomp_jump(c, 0x99b4f5u); return;
}
__attribute__((noinline)) void fn_0099b4f5(X86 *RECOMP_CTX c) {
    wr32(0xad7788u, (uint32_t)(c->r[0]));  /* 0099b4f5 MOV dword ptr [0xad7788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b4fa RET */
}
__attribute__((noinline)) void fn_0099b500(X86 *RECOMP_CTX c) {
    {   /* 0099b500 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b505u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99b500u; recomp_jump(c, 0x99b505u); return;
}
__attribute__((noinline)) void fn_0099b505(X86 *RECOMP_CTX c) {
    wr32(0xad76e4u, (uint32_t)(c->r[0]));  /* 0099b505 MOV dword ptr [0xad76e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b50a RET */
}
__attribute__((noinline)) void fn_0099b510(X86 *RECOMP_CTX c) {
    {   /* 0099b510 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b515u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99b510u; recomp_jump(c, 0x99b515u); return;
}
__attribute__((noinline)) void fn_0099b515(X86 *RECOMP_CTX c) {
    wr32(0xad7718u, (uint32_t)(c->r[0]));  /* 0099b515 MOV dword ptr [0xad7718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b51a RET */
}
__attribute__((noinline)) void fn_0099b520(X86 *RECOMP_CTX c) {
    {   /* 0099b520 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b525u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99b520u; recomp_jump(c, 0x99b525u); return;
}
__attribute__((noinline)) void fn_0099b525(X86 *RECOMP_CTX c) {
    wr32(0xad7738u, (uint32_t)(c->r[0]));  /* 0099b525 MOV dword ptr [0xad7738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b52a RET */
}
__attribute__((noinline)) void fn_0099b530(X86 *RECOMP_CTX c) {
    {   /* 0099b530 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b535u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99b530u; recomp_jump(c, 0x99b535u); return;
}
__attribute__((noinline)) void fn_0099b535(X86 *RECOMP_CTX c) {
    wr32(0xad7734u, (uint32_t)(c->r[0]));  /* 0099b535 MOV dword ptr [0xad7734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b53a RET */
}
__attribute__((noinline)) void fn_0099b540(X86 *RECOMP_CTX c) {
    {   /* 0099b540 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b545u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99b540u; recomp_jump(c, 0x99b545u); return;
}
__attribute__((noinline)) void fn_0099b545(X86 *RECOMP_CTX c) {
    wr32(0xad775cu, (uint32_t)(c->r[0]));  /* 0099b545 MOV dword ptr [0xad775c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b54a RET */
}
__attribute__((noinline)) void fn_0099b550(X86 *RECOMP_CTX c) {
    {   /* 0099b550 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b555u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99b550u; recomp_jump(c, 0x99b555u); return;
}
__attribute__((noinline)) void fn_0099b555(X86 *RECOMP_CTX c) {
    wr32(0xad7730u, (uint32_t)(c->r[0]));  /* 0099b555 MOV dword ptr [0xad7730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b55a RET */
}
__attribute__((noinline)) void fn_0099b560(X86 *RECOMP_CTX c) {
    {   /* 0099b560 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b565u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99b560u; recomp_jump(c, 0x99b565u); return;
}
__attribute__((noinline)) void fn_0099b565(X86 *RECOMP_CTX c) {
    wr32(0xad76fcu, (uint32_t)(c->r[0]));  /* 0099b565 MOV dword ptr [0xad76fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b56a RET */
}
__attribute__((noinline)) void fn_0099b570(X86 *RECOMP_CTX c) {
    {   /* 0099b570 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b575u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99b570u; recomp_jump(c, 0x99b575u); return;
}
__attribute__((noinline)) void fn_0099b575(X86 *RECOMP_CTX c) {
    wr32(0xad7764u, (uint32_t)(c->r[0]));  /* 0099b575 MOV dword ptr [0xad7764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b57a RET */
}
__attribute__((noinline)) void fn_0099b580(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad777cu;  /* 0099b580 MOV ECX,0xad777c */
    c->eip = 0x99b585u; recomp_jump(c, 0x6f0c20u); return;  /* 0099b585 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099b590(X86 *RECOMP_CTX c) {
    {   /* 0099b590 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b592 PUSH 0x9f4478 */
        uint32_t v_ = 0x9f4478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad773cu;  /* 0099b597 MOV ECX,0xad773c */
    {   /* 0099b59c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b5a1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b59cu; recomp_jump(c, 0x99b5a1u); return;
}
__attribute__((noinline)) void fn_0099b5a1(X86 *RECOMP_CTX c) {
    {   /* 0099b5a1 PUSH 0x9de8f0 */
        uint32_t v_ = 0x9de8f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b5a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b5abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b5a6u; recomp_jump(c, 0x99b5abu); return;
}
__attribute__((noinline)) void fn_0099b5ab(X86 *RECOMP_CTX c) {
    {   /* 0099b5ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b5ac RET */
}
__attribute__((noinline)) void fn_0099b5b0(X86 *RECOMP_CTX c) {
    {   /* 0099b5b0 PUSH 0x9ebeec */
        uint32_t v_ = 0x9ebeecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b5b5 PUSH 0x9f44a0 */
        uint32_t v_ = 0x9f44a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7754u;  /* 0099b5ba MOV ECX,0xad7754 */
    {   /* 0099b5bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b5c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b5bfu; recomp_jump(c, 0x99b5c4u); return;
}
__attribute__((noinline)) void fn_0099b5c4(X86 *RECOMP_CTX c) {
    {   /* 0099b5c4 PUSH 0x9de900 */
        uint32_t v_ = 0x9de900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b5c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b5ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b5c9u; recomp_jump(c, 0x99b5ceu); return;
}
__attribute__((noinline)) void fn_0099b5ce(X86 *RECOMP_CTX c) {
    {   /* 0099b5ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b5cf RET */
}
__attribute__((noinline)) void fn_0099b5d0(X86 *RECOMP_CTX c) {
    {   /* 0099b5d0 PUSH 0x9f44d4 */
        uint32_t v_ = 0x9f44d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b5d5 PUSH 0x9f44bc */
        uint32_t v_ = 0x9f44bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7724u;  /* 0099b5da MOV ECX,0xad7724 */
    {   /* 0099b5df CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b5e4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b5dfu; recomp_jump(c, 0x99b5e4u); return;
}
__attribute__((noinline)) void fn_0099b5e4(X86 *RECOMP_CTX c) {
    {   /* 0099b5e4 PUSH 0x9de910 */
        uint32_t v_ = 0x9de910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b5e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b5eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b5e9u; recomp_jump(c, 0x99b5eeu); return;
}
__attribute__((noinline)) void fn_0099b5ee(X86 *RECOMP_CTX c) {
    {   /* 0099b5ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b5ef RET */
}
__attribute__((noinline)) void fn_0099b5f0(X86 *RECOMP_CTX c) {
    {   /* 0099b5f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b5f2 PUSH 0x9f44dc */
        uint32_t v_ = 0x9f44dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7710u;  /* 0099b5f7 MOV ECX,0xad7710 */
    {   /* 0099b5fc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b601u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b5fcu; recomp_jump(c, 0x99b601u); return;
}
__attribute__((noinline)) void fn_0099b601(X86 *RECOMP_CTX c) {
    {   /* 0099b601 PUSH 0x9de920 */
        uint32_t v_ = 0x9de920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b606 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b60bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b606u; recomp_jump(c, 0x99b60bu); return;
}
__attribute__((noinline)) void fn_0099b60b(X86 *RECOMP_CTX c) {
    {   /* 0099b60b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b60c RET */
}
__attribute__((noinline)) void fn_0099b610(X86 *RECOMP_CTX c) {
    {   /* 0099b610 PUSH 0x9f4520 */
        uint32_t v_ = 0x9f4520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b615 PUSH 0x9f44f8 */
        uint32_t v_ = 0x9f44f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7774u;  /* 0099b61a MOV ECX,0xad7774 */
    {   /* 0099b61f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b624u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b61fu; recomp_jump(c, 0x99b624u); return;
}
__attribute__((noinline)) void fn_0099b624(X86 *RECOMP_CTX c) {
    {   /* 0099b624 PUSH 0x9de930 */
        uint32_t v_ = 0x9de930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b629 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b62eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b629u; recomp_jump(c, 0x99b62eu); return;
}
__attribute__((noinline)) void fn_0099b62e(X86 *RECOMP_CTX c) {
    {   /* 0099b62e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b62f RET */
}
__attribute__((noinline)) void fn_0099b630(X86 *RECOMP_CTX c) {
    {   /* 0099b630 PUSH 0x9f45a0 */
        uint32_t v_ = 0x9f45a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b635 PUSH 0x9f456c */
        uint32_t v_ = 0x9f456cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7780u;  /* 0099b63a MOV ECX,0xad7780 */
    {   /* 0099b63f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b644u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b63fu; recomp_jump(c, 0x99b644u); return;
}
__attribute__((noinline)) void fn_0099b644(X86 *RECOMP_CTX c) {
    {   /* 0099b644 PUSH 0x9de940 */
        uint32_t v_ = 0x9de940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b649 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b64eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b649u; recomp_jump(c, 0x99b64eu); return;
}
__attribute__((noinline)) void fn_0099b64e(X86 *RECOMP_CTX c) {
    {   /* 0099b64e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b64f RET */
}
__attribute__((noinline)) void fn_0099b650(X86 *RECOMP_CTX c) {
    {   /* 0099b650 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b652 PUSH 0x9f4660 */
        uint32_t v_ = 0x9f4660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7798u;  /* 0099b657 MOV ECX,0xad7798 */
    {   /* 0099b65c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b661u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b65cu; recomp_jump(c, 0x99b661u); return;
}
__attribute__((noinline)) void fn_0099b661(X86 *RECOMP_CTX c) {
    {   /* 0099b661 PUSH 0x9de950 */
        uint32_t v_ = 0x9de950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b666 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b66bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b666u; recomp_jump(c, 0x99b66bu); return;
}
__attribute__((noinline)) void fn_0099b66b(X86 *RECOMP_CTX c) {
    {   /* 0099b66b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b66c RET */
}
__attribute__((noinline)) void fn_0099b670(X86 *RECOMP_CTX c) {
    {   /* 0099b670 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b672 PUSH 0x9f4684 */
        uint32_t v_ = 0x9f4684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7790u;  /* 0099b677 MOV ECX,0xad7790 */
    {   /* 0099b67c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b681u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b67cu; recomp_jump(c, 0x99b681u); return;
}
__attribute__((noinline)) void fn_0099b681(X86 *RECOMP_CTX c) {
    {   /* 0099b681 PUSH 0x9de960 */
        uint32_t v_ = 0x9de960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b686 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b68bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b686u; recomp_jump(c, 0x99b68bu); return;
}
__attribute__((noinline)) void fn_0099b68b(X86 *RECOMP_CTX c) {
    {   /* 0099b68b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b68c RET */
}
__attribute__((noinline)) void fn_0099b690(X86 *RECOMP_CTX c) {
    {   /* 0099b690 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b692 PUSH 0x9f46ac */
        uint32_t v_ = 0x9f46acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad774cu;  /* 0099b697 MOV ECX,0xad774c */
    {   /* 0099b69c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b6a1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b69cu; recomp_jump(c, 0x99b6a1u); return;
}
__attribute__((noinline)) void fn_0099b6a1(X86 *RECOMP_CTX c) {
    {   /* 0099b6a1 PUSH 0x9de970 */
        uint32_t v_ = 0x9de970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b6a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b6abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b6a6u; recomp_jump(c, 0x99b6abu); return;
}
__attribute__((noinline)) void fn_0099b6ab(X86 *RECOMP_CTX c) {
    {   /* 0099b6ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b6ac RET */
}
__attribute__((noinline)) void fn_0099b6b0(X86 *RECOMP_CTX c) {
    {   /* 0099b6b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b6b2 PUSH 0x9f46cc */
        uint32_t v_ = 0x9f46ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad776cu;  /* 0099b6b7 MOV ECX,0xad776c */
    {   /* 0099b6bc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b6c1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b6bcu; recomp_jump(c, 0x99b6c1u); return;
}
__attribute__((noinline)) void fn_0099b6c1(X86 *RECOMP_CTX c) {
    {   /* 0099b6c1 PUSH 0x9de980 */
        uint32_t v_ = 0x9de980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b6c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b6cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b6c6u; recomp_jump(c, 0x99b6cbu); return;
}
__attribute__((noinline)) void fn_0099b6cb(X86 *RECOMP_CTX c) {
    {   /* 0099b6cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b6cc RET */
}
__attribute__((noinline)) void fn_0099b6d0(X86 *RECOMP_CTX c) {
    {   /* 0099b6d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b6d2 PUSH 0x9f46ec */
        uint32_t v_ = 0x9f46ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad76f0u;  /* 0099b6d7 MOV ECX,0xad76f0 */
    {   /* 0099b6dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b6e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b6dcu; recomp_jump(c, 0x99b6e1u); return;
}
__attribute__((noinline)) void fn_0099b6e1(X86 *RECOMP_CTX c) {
    {   /* 0099b6e1 PUSH 0x9de990 */
        uint32_t v_ = 0x9de990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b6e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b6ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b6e6u; recomp_jump(c, 0x99b6ebu); return;
}
__attribute__((noinline)) void fn_0099b6eb(X86 *RECOMP_CTX c) {
    {   /* 0099b6eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b6ec RET */
}
__attribute__((noinline)) void fn_0099b6f0(X86 *RECOMP_CTX c) {
    {   /* 0099b6f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b6f2 PUSH 0x9f4708 */
        uint32_t v_ = 0x9f4708u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7744u;  /* 0099b6f7 MOV ECX,0xad7744 */
    {   /* 0099b6fc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b701u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b6fcu; recomp_jump(c, 0x99b701u); return;
}
__attribute__((noinline)) void fn_0099b701(X86 *RECOMP_CTX c) {
    {   /* 0099b701 PUSH 0x9de9a0 */
        uint32_t v_ = 0x9de9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b706 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b70bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b706u; recomp_jump(c, 0x99b70bu); return;
}
__attribute__((noinline)) void fn_0099b70b(X86 *RECOMP_CTX c) {
    {   /* 0099b70b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b70c RET */
}
__attribute__((noinline)) void fn_0099b710(X86 *RECOMP_CTX c) {
    {   /* 0099b710 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b712 PUSH 0x9f472c */
        uint32_t v_ = 0x9f472cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7704u;  /* 0099b717 MOV ECX,0xad7704 */
    {   /* 0099b71c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b721u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b71cu; recomp_jump(c, 0x99b721u); return;
}
__attribute__((noinline)) void fn_0099b721(X86 *RECOMP_CTX c) {
    {   /* 0099b721 PUSH 0x9de9b0 */
        uint32_t v_ = 0x9de9b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b726 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b72bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b726u; recomp_jump(c, 0x99b72bu); return;
}
__attribute__((noinline)) void fn_0099b72b(X86 *RECOMP_CTX c) {
    {   /* 0099b72b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b72c RET */
}
__attribute__((noinline)) void fn_0099b730(X86 *RECOMP_CTX c) {
    {   /* 0099b730 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b732 PUSH 0x9f4748 */
        uint32_t v_ = 0x9f4748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad771cu;  /* 0099b737 MOV ECX,0xad771c */
    {   /* 0099b73c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b741u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b73cu; recomp_jump(c, 0x99b741u); return;
}
__attribute__((noinline)) void fn_0099b741(X86 *RECOMP_CTX c) {
    {   /* 0099b741 PUSH 0x9de9c0 */
        uint32_t v_ = 0x9de9c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b746 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b74bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b746u; recomp_jump(c, 0x99b74bu); return;
}
__attribute__((noinline)) void fn_0099b74b(X86 *RECOMP_CTX c) {
    {   /* 0099b74b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b74c RET */
}
__attribute__((noinline)) void fn_0099b750(X86 *RECOMP_CTX c) {
    {   /* 0099b750 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b752 PUSH 0x9f4768 */
        uint32_t v_ = 0x9f4768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad77a0u;  /* 0099b757 MOV ECX,0xad77a0 */
    {   /* 0099b75c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b761u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b75cu; recomp_jump(c, 0x99b761u); return;
}
__attribute__((noinline)) void fn_0099b761(X86 *RECOMP_CTX c) {
    {   /* 0099b761 PUSH 0x9de9d0 */
        uint32_t v_ = 0x9de9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b766 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b76bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b766u; recomp_jump(c, 0x99b76bu); return;
}
__attribute__((noinline)) void fn_0099b76b(X86 *RECOMP_CTX c) {
    {   /* 0099b76b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b76c RET */
}
__attribute__((noinline)) void fn_0099b770(X86 *RECOMP_CTX c) {
    {   /* 0099b770 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b775u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99b770u; recomp_jump(c, 0x99b775u); return;
}
__attribute__((noinline)) void fn_0099b775(X86 *RECOMP_CTX c) {
    wr32(0xad7834u, (uint32_t)(c->r[0]));  /* 0099b775 MOV dword ptr [0xad7834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b77a RET */
}
__attribute__((noinline)) void fn_0099b780(X86 *RECOMP_CTX c) {
    {   /* 0099b780 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b785u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99b780u; recomp_jump(c, 0x99b785u); return;
}
__attribute__((noinline)) void fn_0099b785(X86 *RECOMP_CTX c) {
    wr32(0xad7818u, (uint32_t)(c->r[0]));  /* 0099b785 MOV dword ptr [0xad7818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b78a RET */
}
__attribute__((noinline)) void fn_0099b790(X86 *RECOMP_CTX c) {
    {   /* 0099b790 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b795u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99b790u; recomp_jump(c, 0x99b795u); return;
}
__attribute__((noinline)) void fn_0099b795(X86 *RECOMP_CTX c) {
    wr32(0xad7830u, (uint32_t)(c->r[0]));  /* 0099b795 MOV dword ptr [0xad7830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b79a RET */
}
__attribute__((noinline)) void fn_0099b7a0(X86 *RECOMP_CTX c) {
    {   /* 0099b7a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b7a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99b7a0u; recomp_jump(c, 0x99b7a5u); return;
}
__attribute__((noinline)) void fn_0099b7a5(X86 *RECOMP_CTX c) {
    wr32(0xad790cu, (uint32_t)(c->r[0]));  /* 0099b7a5 MOV dword ptr [0xad790c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b7aa RET */
}
__attribute__((noinline)) void fn_0099b7b0(X86 *RECOMP_CTX c) {
    {   /* 0099b7b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b7b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99b7b0u; recomp_jump(c, 0x99b7b5u); return;
}
__attribute__((noinline)) void fn_0099b7b5(X86 *RECOMP_CTX c) {
    wr32(0xad785cu, (uint32_t)(c->r[0]));  /* 0099b7b5 MOV dword ptr [0xad785c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b7ba RET */
}
__attribute__((noinline)) void fn_0099b7c0(X86 *RECOMP_CTX c) {
    {   /* 0099b7c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b7c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99b7c0u; recomp_jump(c, 0x99b7c5u); return;
}
__attribute__((noinline)) void fn_0099b7c5(X86 *RECOMP_CTX c) {
    wr32(0xad780cu, (uint32_t)(c->r[0]));  /* 0099b7c5 MOV dword ptr [0xad780c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b7ca RET */
}
__attribute__((noinline)) void fn_0099b7d0(X86 *RECOMP_CTX c) {
    {   /* 0099b7d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b7d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99b7d0u; recomp_jump(c, 0x99b7d5u); return;
}
__attribute__((noinline)) void fn_0099b7d5(X86 *RECOMP_CTX c) {
    wr32(0xad7918u, (uint32_t)(c->r[0]));  /* 0099b7d5 MOV dword ptr [0xad7918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b7da RET */
}
__attribute__((noinline)) void fn_0099b7e0(X86 *RECOMP_CTX c) {
    {   /* 0099b7e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b7e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99b7e0u; recomp_jump(c, 0x99b7e5u); return;
}
__attribute__((noinline)) void fn_0099b7e5(X86 *RECOMP_CTX c) {
    wr32(0xad7820u, (uint32_t)(c->r[0]));  /* 0099b7e5 MOV dword ptr [0xad7820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b7ea RET */
}
__attribute__((noinline)) void fn_0099b7f0(X86 *RECOMP_CTX c) {
    {   /* 0099b7f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b7f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99b7f0u; recomp_jump(c, 0x99b7f5u); return;
}
__attribute__((noinline)) void fn_0099b7f5(X86 *RECOMP_CTX c) {
    wr32(0xad7828u, (uint32_t)(c->r[0]));  /* 0099b7f5 MOV dword ptr [0xad7828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b7fa RET */
}
__attribute__((noinline)) void fn_0099b800(X86 *RECOMP_CTX c) {
    {   /* 0099b800 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b805u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99b800u; recomp_jump(c, 0x99b805u); return;
}
__attribute__((noinline)) void fn_0099b805(X86 *RECOMP_CTX c) {
    wr32(0xad791cu, (uint32_t)(c->r[0]));  /* 0099b805 MOV dword ptr [0xad791c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b80a RET */
}
__attribute__((noinline)) void fn_0099b810(X86 *RECOMP_CTX c) {
    {   /* 0099b810 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b815u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99b810u; recomp_jump(c, 0x99b815u); return;
}
__attribute__((noinline)) void fn_0099b815(X86 *RECOMP_CTX c) {
    wr32(0xad7904u, (uint32_t)(c->r[0]));  /* 0099b815 MOV dword ptr [0xad7904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b81a RET */
}
__attribute__((noinline)) void fn_0099b820(X86 *RECOMP_CTX c) {
    {   /* 0099b820 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b825u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99b820u; recomp_jump(c, 0x99b825u); return;
}
__attribute__((noinline)) void fn_0099b825(X86 *RECOMP_CTX c) {
    wr32(0xad7824u, (uint32_t)(c->r[0]));  /* 0099b825 MOV dword ptr [0xad7824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b82a RET */
}
__attribute__((noinline)) void fn_0099b830(X86 *RECOMP_CTX c) {
    {   /* 0099b830 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b835u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99b830u; recomp_jump(c, 0x99b835u); return;
}
__attribute__((noinline)) void fn_0099b835(X86 *RECOMP_CTX c) {
    wr32(0xad7914u, (uint32_t)(c->r[0]));  /* 0099b835 MOV dword ptr [0xad7914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b83a RET */
}
__attribute__((noinline)) void fn_0099b840(X86 *RECOMP_CTX c) {
    {   /* 0099b840 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b845u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99b840u; recomp_jump(c, 0x99b845u); return;
}
__attribute__((noinline)) void fn_0099b845(X86 *RECOMP_CTX c) {
    wr32(0xad781cu, (uint32_t)(c->r[0]));  /* 0099b845 MOV dword ptr [0xad781c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b84a RET */
}
__attribute__((noinline)) void fn_0099b850(X86 *RECOMP_CTX c) {
    {   /* 0099b850 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b855u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99b850u; recomp_jump(c, 0x99b855u); return;
}
__attribute__((noinline)) void fn_0099b855(X86 *RECOMP_CTX c) {
    wr32(0xad7840u, (uint32_t)(c->r[0]));  /* 0099b855 MOV dword ptr [0xad7840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b85a RET */
}
__attribute__((noinline)) void fn_0099b860(X86 *RECOMP_CTX c) {
    {   /* 0099b860 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b865u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99b860u; recomp_jump(c, 0x99b865u); return;
}
__attribute__((noinline)) void fn_0099b865(X86 *RECOMP_CTX c) {
    wr32(0xad7870u, (uint32_t)(c->r[0]));  /* 0099b865 MOV dword ptr [0xad7870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b86a RET */
}
__attribute__((noinline)) void fn_0099b870(X86 *RECOMP_CTX c) {
    {   /* 0099b870 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b875u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99b870u; recomp_jump(c, 0x99b875u); return;
}
__attribute__((noinline)) void fn_0099b875(X86 *RECOMP_CTX c) {
    wr32(0xad7864u, (uint32_t)(c->r[0]));  /* 0099b875 MOV dword ptr [0xad7864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b87a RET */
}
__attribute__((noinline)) void fn_0099b880(X86 *RECOMP_CTX c) {
    {   /* 0099b880 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b885u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99b880u; recomp_jump(c, 0x99b885u); return;
}
__attribute__((noinline)) void fn_0099b885(X86 *RECOMP_CTX c) {
    wr32(0xad7900u, (uint32_t)(c->r[0]));  /* 0099b885 MOV dword ptr [0xad7900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b88a RET */
}
__attribute__((noinline)) void fn_0099b890(X86 *RECOMP_CTX c) {
    {   /* 0099b890 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b895u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99b890u; recomp_jump(c, 0x99b895u); return;
}
__attribute__((noinline)) void fn_0099b895(X86 *RECOMP_CTX c) {
    wr32(0xad7860u, (uint32_t)(c->r[0]));  /* 0099b895 MOV dword ptr [0xad7860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b89a RET */
}
__attribute__((noinline)) void fn_0099b8a0(X86 *RECOMP_CTX c) {
    {   /* 0099b8a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b8a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99b8a0u; recomp_jump(c, 0x99b8a5u); return;
}
__attribute__((noinline)) void fn_0099b8a5(X86 *RECOMP_CTX c) {
    wr32(0xad782cu, (uint32_t)(c->r[0]));  /* 0099b8a5 MOV dword ptr [0xad782c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b8aa RET */
}
__attribute__((noinline)) void fn_0099b8b0(X86 *RECOMP_CTX c) {
    {   /* 0099b8b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b8b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99b8b0u; recomp_jump(c, 0x99b8b5u); return;
}
__attribute__((noinline)) void fn_0099b8b5(X86 *RECOMP_CTX c) {
    wr32(0xad7908u, (uint32_t)(c->r[0]));  /* 0099b8b5 MOV dword ptr [0xad7908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b8ba RET */
}
__attribute__((noinline)) void fn_0099b8c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7910u;  /* 0099b8c0 MOV ECX,0xad7910 */
    c->eip = 0x99b8c5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099b8c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099b8d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7880u;  /* 0099b8d0 MOV ECX,0xad7880 */
    {   /* 0099b8d5 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b8dau);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x99b8d5u; recomp_jump(c, 0x99b8dau); return;
}
__attribute__((noinline)) void fn_0099b8da(X86 *RECOMP_CTX c) {
    {   /* 0099b8da PUSH 0x9de9e0 */
        uint32_t v_ = 0x9de9e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b8df CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b8e4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b8dfu; recomp_jump(c, 0x99b8e4u); return;
}
__attribute__((noinline)) void fn_0099b8e4(X86 *RECOMP_CTX c) {
    {   /* 0099b8e4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b8e5 RET */
}
__attribute__((noinline)) void fn_0099b8f0(X86 *RECOMP_CTX c) {
    {   /* 0099b8f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b8f2 PUSH 0x9f7064 */
        uint32_t v_ = 0x9f7064u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad784cu;  /* 0099b8f7 MOV ECX,0xad784c */
    {   /* 0099b8fc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b901u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b8fcu; recomp_jump(c, 0x99b901u); return;
}
__attribute__((noinline)) void fn_0099b901(X86 *RECOMP_CTX c) {
    {   /* 0099b901 PUSH 0x9de9f0 */
        uint32_t v_ = 0x9de9f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b906 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b90bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b906u; recomp_jump(c, 0x99b90bu); return;
}
__attribute__((noinline)) void fn_0099b90b(X86 *RECOMP_CTX c) {
    {   /* 0099b90b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b90c RET */
}
__attribute__((noinline)) void fn_0099b910(X86 *RECOMP_CTX c) {
    {   /* 0099b910 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b912 PUSH 0x9f7094 */
        uint32_t v_ = 0x9f7094u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7844u;  /* 0099b917 MOV ECX,0xad7844 */
    {   /* 0099b91c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b921u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b91cu; recomp_jump(c, 0x99b921u); return;
}
__attribute__((noinline)) void fn_0099b921(X86 *RECOMP_CTX c) {
    {   /* 0099b921 PUSH 0x9dea00 */
        uint32_t v_ = 0x9dea00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b926 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b92bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b926u; recomp_jump(c, 0x99b92bu); return;
}
__attribute__((noinline)) void fn_0099b92b(X86 *RECOMP_CTX c) {
    {   /* 0099b92b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b92c RET */
}
__attribute__((noinline)) void fn_0099b930(X86 *RECOMP_CTX c) {
    {   /* 0099b930 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b932 PUSH 0x9f70b4 */
        uint32_t v_ = 0x9f70b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7838u;  /* 0099b937 MOV ECX,0xad7838 */
    {   /* 0099b93c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b941u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b93cu; recomp_jump(c, 0x99b941u); return;
}
__attribute__((noinline)) void fn_0099b941(X86 *RECOMP_CTX c) {
    {   /* 0099b941 PUSH 0x9dea10 */
        uint32_t v_ = 0x9dea10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b946 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b94bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b946u; recomp_jump(c, 0x99b94bu); return;
}
__attribute__((noinline)) void fn_0099b94b(X86 *RECOMP_CTX c) {
    {   /* 0099b94b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b94c RET */
}
__attribute__((noinline)) void fn_0099b950(X86 *RECOMP_CTX c) {
    {   /* 0099b950 PUSH 0x9f70e8 */
        uint32_t v_ = 0x9f70e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b955 PUSH 0x9f70cc */
        uint32_t v_ = 0x9f70ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7868u;  /* 0099b95a MOV ECX,0xad7868 */
    {   /* 0099b95f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b964u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99b95fu; recomp_jump(c, 0x99b964u); return;
}
__attribute__((noinline)) void fn_0099b964(X86 *RECOMP_CTX c) {
    {   /* 0099b964 PUSH 0x9dea20 */
        uint32_t v_ = 0x9dea20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b96eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b969u; recomp_jump(c, 0x99b96eu); return;
}
__attribute__((noinline)) void fn_0099b96e(X86 *RECOMP_CTX c) {
    {   /* 0099b96e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b96f RET */
}
__attribute__((noinline)) void fn_0099b970(X86 *RECOMP_CTX c) {
    {   /* 0099b970 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b972 PUSH 0x9f70f0 */
        uint32_t v_ = 0x9f70f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7854u;  /* 0099b977 MOV ECX,0xad7854 */
    {   /* 0099b97c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b981u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99b97cu; recomp_jump(c, 0x99b981u); return;
}
__attribute__((noinline)) void fn_0099b981(X86 *RECOMP_CTX c) {
    {   /* 0099b981 PUSH 0x9dea30 */
        uint32_t v_ = 0x9dea30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b986 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b98bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b986u; recomp_jump(c, 0x99b98bu); return;
}
__attribute__((noinline)) void fn_0099b98b(X86 *RECOMP_CTX c) {
    {   /* 0099b98b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b98c RET */
}
__attribute__((noinline)) void fn_0099b990(X86 *RECOMP_CTX c) {
    {   /* 0099b990 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b992 PUSH 0x9f7118 */
        uint32_t v_ = 0x9f7118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7810u;  /* 0099b997 MOV ECX,0xad7810 */
    {   /* 0099b99c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99b99cu; recomp_jump(c, 0x99b9a1u); return;
}
__attribute__((noinline)) void fn_0099b9a1(X86 *RECOMP_CTX c) {
    {   /* 0099b9a1 PUSH 0x9dea40 */
        uint32_t v_ = 0x9dea40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099b9a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99b9a6u; recomp_jump(c, 0x99b9abu); return;
}
__attribute__((noinline)) void fn_0099b9ab(X86 *RECOMP_CTX c) {
    {   /* 0099b9ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b9ac RET */
}
__attribute__((noinline)) void fn_0099b9b0(X86 *RECOMP_CTX c) {
    {   /* 0099b9b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99b9b0u; recomp_jump(c, 0x99b9b5u); return;
}
__attribute__((noinline)) void fn_0099b9b5(X86 *RECOMP_CTX c) {
    wr32(0xad7944u, (uint32_t)(c->r[0]));  /* 0099b9b5 MOV dword ptr [0xad7944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b9ba RET */
}
__attribute__((noinline)) void fn_0099b9c0(X86 *RECOMP_CTX c) {
    {   /* 0099b9c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99b9c0u; recomp_jump(c, 0x99b9c5u); return;
}
__attribute__((noinline)) void fn_0099b9c5(X86 *RECOMP_CTX c) {
    wr32(0xad7928u, (uint32_t)(c->r[0]));  /* 0099b9c5 MOV dword ptr [0xad7928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b9ca RET */
}
__attribute__((noinline)) void fn_0099b9d0(X86 *RECOMP_CTX c) {
    {   /* 0099b9d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99b9d0u; recomp_jump(c, 0x99b9d5u); return;
}
__attribute__((noinline)) void fn_0099b9d5(X86 *RECOMP_CTX c) {
    wr32(0xad7940u, (uint32_t)(c->r[0]));  /* 0099b9d5 MOV dword ptr [0xad7940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b9da RET */
}
__attribute__((noinline)) void fn_0099b9e0(X86 *RECOMP_CTX c) {
    {   /* 0099b9e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99b9e0u; recomp_jump(c, 0x99b9e5u); return;
}
__attribute__((noinline)) void fn_0099b9e5(X86 *RECOMP_CTX c) {
    wr32(0xad7968u, (uint32_t)(c->r[0]));  /* 0099b9e5 MOV dword ptr [0xad7968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b9ea RET */
}
__attribute__((noinline)) void fn_0099b9f0(X86 *RECOMP_CTX c) {
    {   /* 0099b9f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99b9f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99b9f0u; recomp_jump(c, 0x99b9f5u); return;
}
__attribute__((noinline)) void fn_0099b9f5(X86 *RECOMP_CTX c) {
    wr32(0xad794cu, (uint32_t)(c->r[0]));  /* 0099b9f5 MOV dword ptr [0xad794c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099b9fa RET */
}
__attribute__((noinline)) void fn_0099ba00(X86 *RECOMP_CTX c) {
    {   /* 0099ba00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99ba00u; recomp_jump(c, 0x99ba05u); return;
}
__attribute__((noinline)) void fn_0099ba05(X86 *RECOMP_CTX c) {
    wr32(0xad7924u, (uint32_t)(c->r[0]));  /* 0099ba05 MOV dword ptr [0xad7924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba0a RET */
}
__attribute__((noinline)) void fn_0099ba10(X86 *RECOMP_CTX c) {
    {   /* 0099ba10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99ba10u; recomp_jump(c, 0x99ba15u); return;
}
__attribute__((noinline)) void fn_0099ba15(X86 *RECOMP_CTX c) {
    wr32(0xad7974u, (uint32_t)(c->r[0]));  /* 0099ba15 MOV dword ptr [0xad7974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba1a RET */
}
__attribute__((noinline)) void fn_0099ba20(X86 *RECOMP_CTX c) {
    {   /* 0099ba20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99ba20u; recomp_jump(c, 0x99ba25u); return;
}
__attribute__((noinline)) void fn_0099ba25(X86 *RECOMP_CTX c) {
    wr32(0xad7930u, (uint32_t)(c->r[0]));  /* 0099ba25 MOV dword ptr [0xad7930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba2a RET */
}
__attribute__((noinline)) void fn_0099ba30(X86 *RECOMP_CTX c) {
    {   /* 0099ba30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99ba30u; recomp_jump(c, 0x99ba35u); return;
}
__attribute__((noinline)) void fn_0099ba35(X86 *RECOMP_CTX c) {
    wr32(0xad7938u, (uint32_t)(c->r[0]));  /* 0099ba35 MOV dword ptr [0xad7938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba3a RET */
}
__attribute__((noinline)) void fn_0099ba40(X86 *RECOMP_CTX c) {
    {   /* 0099ba40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99ba40u; recomp_jump(c, 0x99ba45u); return;
}
__attribute__((noinline)) void fn_0099ba45(X86 *RECOMP_CTX c) {
    wr32(0xad7978u, (uint32_t)(c->r[0]));  /* 0099ba45 MOV dword ptr [0xad7978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba4a RET */
}
__attribute__((noinline)) void fn_0099ba50(X86 *RECOMP_CTX c) {
    {   /* 0099ba50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99ba50u; recomp_jump(c, 0x99ba55u); return;
}
__attribute__((noinline)) void fn_0099ba55(X86 *RECOMP_CTX c) {
    wr32(0xad7960u, (uint32_t)(c->r[0]));  /* 0099ba55 MOV dword ptr [0xad7960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba5a RET */
}
__attribute__((noinline)) void fn_0099ba60(X86 *RECOMP_CTX c) {
    {   /* 0099ba60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99ba60u; recomp_jump(c, 0x99ba65u); return;
}
__attribute__((noinline)) void fn_0099ba65(X86 *RECOMP_CTX c) {
    wr32(0xad7934u, (uint32_t)(c->r[0]));  /* 0099ba65 MOV dword ptr [0xad7934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba6a RET */
}
__attribute__((noinline)) void fn_0099ba70(X86 *RECOMP_CTX c) {
    {   /* 0099ba70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99ba70u; recomp_jump(c, 0x99ba75u); return;
}
__attribute__((noinline)) void fn_0099ba75(X86 *RECOMP_CTX c) {
    wr32(0xad7970u, (uint32_t)(c->r[0]));  /* 0099ba75 MOV dword ptr [0xad7970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba7a RET */
}
__attribute__((noinline)) void fn_0099ba80(X86 *RECOMP_CTX c) {
    {   /* 0099ba80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99ba80u; recomp_jump(c, 0x99ba85u); return;
}
__attribute__((noinline)) void fn_0099ba85(X86 *RECOMP_CTX c) {
    wr32(0xad792cu, (uint32_t)(c->r[0]));  /* 0099ba85 MOV dword ptr [0xad792c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba8a RET */
}
__attribute__((noinline)) void fn_0099ba90(X86 *RECOMP_CTX c) {
    {   /* 0099ba90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ba95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99ba90u; recomp_jump(c, 0x99ba95u); return;
}
__attribute__((noinline)) void fn_0099ba95(X86 *RECOMP_CTX c) {
    wr32(0xad7948u, (uint32_t)(c->r[0]));  /* 0099ba95 MOV dword ptr [0xad7948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ba9a RET */
}
__attribute__((noinline)) void fn_0099baa0(X86 *RECOMP_CTX c) {
    {   /* 0099baa0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99baa5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99baa0u; recomp_jump(c, 0x99baa5u); return;
}
__attribute__((noinline)) void fn_0099baa5(X86 *RECOMP_CTX c) {
    wr32(0xad7958u, (uint32_t)(c->r[0]));  /* 0099baa5 MOV dword ptr [0xad7958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099baaa RET */
}
__attribute__((noinline)) void fn_0099bab0(X86 *RECOMP_CTX c) {
    {   /* 0099bab0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bab5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99bab0u; recomp_jump(c, 0x99bab5u); return;
}
__attribute__((noinline)) void fn_0099bab5(X86 *RECOMP_CTX c) {
    wr32(0xad7954u, (uint32_t)(c->r[0]));  /* 0099bab5 MOV dword ptr [0xad7954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099baba RET */
}
__attribute__((noinline)) void fn_0099bac0(X86 *RECOMP_CTX c) {
    {   /* 0099bac0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bac5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99bac0u; recomp_jump(c, 0x99bac5u); return;
}
__attribute__((noinline)) void fn_0099bac5(X86 *RECOMP_CTX c) {
    wr32(0xad795cu, (uint32_t)(c->r[0]));  /* 0099bac5 MOV dword ptr [0xad795c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099baca RET */
}
__attribute__((noinline)) void fn_0099bad0(X86 *RECOMP_CTX c) {
    {   /* 0099bad0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bad5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99bad0u; recomp_jump(c, 0x99bad5u); return;
}
__attribute__((noinline)) void fn_0099bad5(X86 *RECOMP_CTX c) {
    wr32(0xad7950u, (uint32_t)(c->r[0]));  /* 0099bad5 MOV dword ptr [0xad7950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bada RET */
}
__attribute__((noinline)) void fn_0099bae0(X86 *RECOMP_CTX c) {
    {   /* 0099bae0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bae5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99bae0u; recomp_jump(c, 0x99bae5u); return;
}
__attribute__((noinline)) void fn_0099bae5(X86 *RECOMP_CTX c) {
    wr32(0xad793cu, (uint32_t)(c->r[0]));  /* 0099bae5 MOV dword ptr [0xad793c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099baea RET */
}
__attribute__((noinline)) void fn_0099baf0(X86 *RECOMP_CTX c) {
    {   /* 0099baf0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99baf5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99baf0u; recomp_jump(c, 0x99baf5u); return;
}
__attribute__((noinline)) void fn_0099baf5(X86 *RECOMP_CTX c) {
    wr32(0xad7964u, (uint32_t)(c->r[0]));  /* 0099baf5 MOV dword ptr [0xad7964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bafa RET */
}
__attribute__((noinline)) void fn_0099bb00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad796cu;  /* 0099bb00 MOV ECX,0xad796c */
    c->eip = 0x99bb05u; recomp_jump(c, 0x6f0c20u); return;  /* 0099bb05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099bb10(X86 *RECOMP_CTX c) {
    {   /* 0099bb10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99bb10u; recomp_jump(c, 0x99bb15u); return;
}
__attribute__((noinline)) void fn_0099bb15(X86 *RECOMP_CTX c) {
    wr32(0xad799cu, (uint32_t)(c->r[0]));  /* 0099bb15 MOV dword ptr [0xad799c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb1a RET */
}
__attribute__((noinline)) void fn_0099bb20(X86 *RECOMP_CTX c) {
    {   /* 0099bb20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99bb20u; recomp_jump(c, 0x99bb25u); return;
}
__attribute__((noinline)) void fn_0099bb25(X86 *RECOMP_CTX c) {
    wr32(0xad7980u, (uint32_t)(c->r[0]));  /* 0099bb25 MOV dword ptr [0xad7980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb2a RET */
}
__attribute__((noinline)) void fn_0099bb30(X86 *RECOMP_CTX c) {
    {   /* 0099bb30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99bb30u; recomp_jump(c, 0x99bb35u); return;
}
__attribute__((noinline)) void fn_0099bb35(X86 *RECOMP_CTX c) {
    wr32(0xad7998u, (uint32_t)(c->r[0]));  /* 0099bb35 MOV dword ptr [0xad7998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb3a RET */
}
__attribute__((noinline)) void fn_0099bb40(X86 *RECOMP_CTX c) {
    {   /* 0099bb40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99bb40u; recomp_jump(c, 0x99bb45u); return;
}
__attribute__((noinline)) void fn_0099bb45(X86 *RECOMP_CTX c) {
    wr32(0xad79c8u, (uint32_t)(c->r[0]));  /* 0099bb45 MOV dword ptr [0xad79c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb4a RET */
}
__attribute__((noinline)) void fn_0099bb50(X86 *RECOMP_CTX c) {
    {   /* 0099bb50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99bb50u; recomp_jump(c, 0x99bb55u); return;
}
__attribute__((noinline)) void fn_0099bb55(X86 *RECOMP_CTX c) {
    wr32(0xad79a4u, (uint32_t)(c->r[0]));  /* 0099bb55 MOV dword ptr [0xad79a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb5a RET */
}
__attribute__((noinline)) void fn_0099bb60(X86 *RECOMP_CTX c) {
    {   /* 0099bb60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99bb60u; recomp_jump(c, 0x99bb65u); return;
}
__attribute__((noinline)) void fn_0099bb65(X86 *RECOMP_CTX c) {
    wr32(0xad797cu, (uint32_t)(c->r[0]));  /* 0099bb65 MOV dword ptr [0xad797c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb6a RET */
}
__attribute__((noinline)) void fn_0099bb70(X86 *RECOMP_CTX c) {
    {   /* 0099bb70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99bb70u; recomp_jump(c, 0x99bb75u); return;
}
__attribute__((noinline)) void fn_0099bb75(X86 *RECOMP_CTX c) {
    wr32(0xad79d4u, (uint32_t)(c->r[0]));  /* 0099bb75 MOV dword ptr [0xad79d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb7a RET */
}
__attribute__((noinline)) void fn_0099bb80(X86 *RECOMP_CTX c) {
    {   /* 0099bb80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99bb80u; recomp_jump(c, 0x99bb85u); return;
}
__attribute__((noinline)) void fn_0099bb85(X86 *RECOMP_CTX c) {
    wr32(0xad7988u, (uint32_t)(c->r[0]));  /* 0099bb85 MOV dword ptr [0xad7988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb8a RET */
}
__attribute__((noinline)) void fn_0099bb90(X86 *RECOMP_CTX c) {
    {   /* 0099bb90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bb95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99bb90u; recomp_jump(c, 0x99bb95u); return;
}
bool unit_00990008(X86* c, uint32_t va) {
    switch (va) {
    case 0x990008: fn_00990008(c); return true;
    case 0x990038: fn_00990038(c); return true;
    case 0x990058: fn_00990058(c); return true;
    case 0x990086: fn_00990086(c); return true;
    case 0x9900e4: fn_009900e4(c); return true;
    case 0x990128: fn_00990128(c); return true;
    case 0x990160: fn_00990160(c); return true;
    case 0x990178: fn_00990178(c); return true;
    case 0x9901a6: fn_009901a6(c); return true;
    case 0x9901c6: fn_009901c6(c); return true;
    case 0x9901e6: fn_009901e6(c); return true;
    case 0x990208: fn_00990208(c); return true;
    case 0x990230: fn_00990230(c); return true;
    case 0x99024b: fn_0099024b(c); return true;
    case 0x990276: fn_00990276(c); return true;
    case 0x99028b: fn_0099028b(c); return true;
    case 0x9902e6: fn_009902e6(c); return true;
    case 0x9902fb: fn_009902fb(c); return true;
    case 0x990320: fn_00990320(c); return true;
    case 0x990338: fn_00990338(c); return true;
    case 0x990370: fn_00990370(c); return true;
    case 0x990396: fn_00990396(c); return true;
    case 0x9903a8: fn_009903a8(c); return true;
    case 0x9903d6: fn_009903d6(c); return true;
    case 0x9903eb: fn_009903eb(c); return true;
    case 0x990416: fn_00990416(c); return true;
    case 0x990436: fn_00990436(c); return true;
    case 0x990464: fn_00990464(c); return true;
    case 0x99047b: fn_0099047b(c); return true;
    case 0x99049b: fn_0099049b(c); return true;
    case 0x9904e2: fn_009904e2(c); return true;
    case 0x990506: fn_00990506(c); return true;
    case 0x990526: fn_00990526(c); return true;
    case 0x990548: fn_00990548(c); return true;
    case 0x990592: fn_00990592(c); return true;
    case 0x9905a8: fn_009905a8(c); return true;
    case 0x9905ec: fn_009905ec(c); return true;
    case 0x99060b: fn_0099060b(c); return true;
    case 0x990628: fn_00990628(c); return true;
    case 0x990648: fn_00990648(c); return true;
    case 0x99066b: fn_0099066b(c); return true;
    case 0x990698: fn_00990698(c); return true;
    case 0x990700: fn_00990700(c); return true;
    case 0x990720: fn_00990720(c); return true;
    case 0x990746: fn_00990746(c); return true;
    case 0x990758: fn_00990758(c); return true;
    case 0x990796: fn_00990796(c); return true;
    case 0x9907b6: fn_009907b6(c); return true;
    case 0x9907d0: fn_009907d0(c); return true;
    case 0x9907fe: fn_009907fe(c); return true;
    case 0x990885: fn_00990885(c); return true;
    case 0x9908a6: fn_009908a6(c); return true;
    case 0x9908dc: fn_009908dc(c); return true;
    case 0x9908f8: fn_009908f8(c); return true;
    case 0x99091b: fn_0099091b(c); return true;
    case 0x990938: fn_00990938(c); return true;
    case 0x990966: fn_00990966(c); return true;
    case 0x990980: fn_00990980(c); return true;
    case 0x9909c8: fn_009909c8(c); return true;
    case 0x9909f0: fn_009909f0(c); return true;
    case 0x990a5e: fn_00990a5e(c); return true;
    case 0x990a86: fn_00990a86(c); return true;
    case 0x990aa8: fn_00990aa8(c); return true;
    case 0x990ad0: fn_00990ad0(c); return true;
    case 0x990af6: fn_00990af6(c); return true;
    case 0x990b08: fn_00990b08(c); return true;
    case 0x990b50: fn_00990b50(c); return true;
    case 0x990bd8: fn_00990bd8(c); return true;
    case 0x990bf8: fn_00990bf8(c); return true;
    case 0x990c1b: fn_00990c1b(c); return true;
    case 0x990c68: fn_00990c68(c); return true;
    case 0x990c88: fn_00990c88(c); return true;
    case 0x990cb0: fn_00990cb0(c); return true;
    case 0x990cd6: fn_00990cd6(c); return true;
    case 0x990ceb: fn_00990ceb(c); return true;
    case 0x990d38: fn_00990d38(c); return true;
    case 0x990d58: fn_00990d58(c); return true;
    case 0x990d80: fn_00990d80(c); return true;
    case 0x990da6: fn_00990da6(c); return true;
    case 0x990dbb: fn_00990dbb(c); return true;
    case 0x990e6c: fn_00990e6c(c); return true;
    case 0x990eb8: fn_00990eb8(c); return true;
    case 0x990ee0: fn_00990ee0(c); return true;
    case 0x990f00: fn_00990f00(c); return true;
    case 0x990f26: fn_00990f26(c); return true;
    case 0x990f3b: fn_00990f3b(c); return true;
    case 0x990f60: fn_00990f60(c); return true;
    case 0x990f86: fn_00990f86(c); return true;
    case 0x990fd8: fn_00990fd8(c); return true;
    case 0x991006: fn_00991006(c); return true;
    case 0x991054: fn_00991054(c); return true;
    case 0x99106b: fn_0099106b(c); return true;
    case 0x991090: fn_00991090(c); return true;
    case 0x9910be: fn_009910be(c); return true;
    case 0x9910d8: fn_009910d8(c); return true;
    case 0x991106: fn_00991106(c); return true;
    case 0x991148: fn_00991148(c); return true;
    case 0x991168: fn_00991168(c); return true;
    case 0x991196: fn_00991196(c); return true;
    case 0x9911c0: fn_009911c0(c); return true;
    case 0x9911d8: fn_009911d8(c); return true;
    case 0x99123e: fn_0099123e(c); return true;
    case 0x991258: fn_00991258(c); return true;
    case 0x991286: fn_00991286(c); return true;
    case 0x991298: fn_00991298(c); return true;
    case 0x9912b8: fn_009912b8(c); return true;
    case 0x9912de: fn_009912de(c); return true;
    case 0x99130e: fn_0099130e(c); return true;
    case 0x99132b: fn_0099132b(c); return true;
    case 0x99138a: fn_0099138a(c); return true;
    case 0x9913be: fn_009913be(c); return true;
    case 0x9913f8: fn_009913f8(c); return true;
    case 0x991452: fn_00991452(c); return true;
    case 0x9914ad: fn_009914ad(c); return true;
    case 0x991518: fn_00991518(c); return true;
    case 0x99157d: fn_0099157d(c); return true;
    case 0x9915c0: fn_009915c0(c); return true;
    case 0x991608: fn_00991608(c); return true;
    case 0x991633: fn_00991633(c); return true;
    case 0x99168a: fn_0099168a(c); return true;
    case 0x9916be: fn_009916be(c); return true;
    case 0x99170c: fn_0099170c(c); return true;
    case 0x991741: fn_00991741(c); return true;
    case 0x991771: fn_00991771(c); return true;
    case 0x9917c7: fn_009917c7(c); return true;
    case 0x991868: fn_00991868(c); return true;
    case 0x991b88: fn_00991b88(c); return true;
    case 0x991bf0: fn_00991bf0(c); return true;
    case 0x991c58: fn_00991c58(c); return true;
    case 0x991cf0: fn_00991cf0(c); return true;
    case 0x991d60: fn_00991d60(c); return true;
    case 0x991e00: fn_00991e00(c); return true;
    case 0x991e80: fn_00991e80(c); return true;
    case 0x991ec0: fn_00991ec0(c); return true;
    case 0x991ee0: fn_00991ee0(c); return true;
    case 0x992823: fn_00992823(c); return true;
    case 0x992d80: fn_00992d80(c); return true;
    case 0x993120: fn_00993120(c); return true;
    case 0x9931c0: fn_009931c0(c); return true;
    case 0x993420: fn_00993420(c); return true;
    case 0x993480: fn_00993480(c); return true;
    case 0x993630: fn_00993630(c); return true;
    case 0x993670: fn_00993670(c); return true;
    case 0x9936a8: fn_009936a8(c); return true;
    case 0x9936d0: fn_009936d0(c); return true;
    case 0x9936e8: fn_009936e8(c); return true;
    case 0x993708: fn_00993708(c); return true;
    case 0x993728: fn_00993728(c); return true;
    case 0x99374b: fn_0099374b(c); return true;
    case 0x993768: fn_00993768(c); return true;
    case 0x993788: fn_00993788(c); return true;
    case 0x9937a8: fn_009937a8(c); return true;
    case 0x9937c8: fn_009937c8(c); return true;
    case 0x9937e8: fn_009937e8(c); return true;
    case 0x993808: fn_00993808(c); return true;
    case 0x9938e6: fn_009938e6(c); return true;
    case 0x9939e2: fn_009939e2(c); return true;
    case 0x993b2f: fn_00993b2f(c); return true;
    case 0x993c5e: fn_00993c5e(c); return true;
    case 0x993d62: fn_00993d62(c); return true;
    case 0x993e62: fn_00993e62(c); return true;
    case 0x993ebd: fn_00993ebd(c); return true;
    case 0x993f1d: fn_00993f1d(c); return true;
    case 0x993f46: fn_00993f46(c); return true;
    case 0x994037: fn_00994037(c); return true;
    case 0x994087: fn_00994087(c); return true;
    case 0x9940b6: fn_009940b6(c); return true;
    case 0x9940d6: fn_009940d6(c); return true;
    case 0x99410c: fn_0099410c(c); return true;
    case 0x994141: fn_00994141(c); return true;
    case 0x994166: fn_00994166(c); return true;
    case 0x99418e: fn_0099418e(c); return true;
    case 0x994203: fn_00994203(c); return true;
    case 0x9943f4: fn_009943f4(c); return true;
    case 0x994421: fn_00994421(c); return true;
    case 0x994472: fn_00994472(c); return true;
    case 0x9944fe: fn_009944fe(c); return true;
    case 0x99453c: fn_0099453c(c); return true;
    case 0x99457c: fn_0099457c(c); return true;
    case 0x9945c7: fn_009945c7(c); return true;
    case 0x99464e: fn_0099464e(c); return true;
    case 0x994681: fn_00994681(c); return true;
    case 0x9946a6: fn_009946a6(c); return true;
    case 0x9946bb: fn_009946bb(c); return true;
    case 0x9946e0: fn_009946e0(c); return true;
    case 0x9947b8: fn_009947b8(c); return true;
    case 0x9947e6: fn_009947e6(c); return true;
    case 0x9947fb: fn_009947fb(c); return true;
    case 0x99481b: fn_0099481b(c); return true;
    case 0x9948d5: fn_009948d5(c); return true;
    case 0x9948eb: fn_009948eb(c); return true;
    case 0x99490b: fn_0099490b(c); return true;
    case 0x994928: fn_00994928(c); return true;
    case 0x994cd0: fn_00994cd0(c); return true;
    case 0x9950f0: fn_009950f0(c); return true;
    case 0x995490: fn_00995490(c); return true;
    case 0x995530: fn_00995530(c); return true;
    case 0x995560: fn_00995560(c); return true;
    case 0x9956a0: fn_009956a0(c); return true;
    case 0x9956b8: fn_009956b8(c); return true;
    case 0x9956d8: fn_009956d8(c); return true;
    case 0x9956f8: fn_009956f8(c); return true;
    case 0x995718: fn_00995718(c); return true;
    case 0x995b80: fn_00995b80(c); return true;
    case 0x995b98: fn_00995b98(c); return true;
    case 0x995bb8: fn_00995bb8(c); return true;
    case 0x995c10: fn_00995c10(c); return true;
    case 0x995c36: fn_00995c36(c); return true;
    case 0x995c4b: fn_00995c4b(c); return true;
    case 0x995c76: fn_00995c76(c); return true;
    case 0x995c88: fn_00995c88(c); return true;
    case 0x995d58: fn_00995d58(c); return true;
    case 0x996170: fn_00996170(c); return true;
    case 0x996188: fn_00996188(c); return true;
    case 0x9961ae: fn_009961ae(c); return true;
    case 0x9961ce: fn_009961ce(c); return true;
    case 0x996201: fn_00996201(c); return true;
    case 0x996218: fn_00996218(c); return true;
    case 0x996230: fn_00996230(c); return true;
    case 0x996251: fn_00996251(c); return true;
    case 0x996268: fn_00996268(c); return true;
    case 0x996288: fn_00996288(c); return true;
    case 0x9962cc: fn_009962cc(c); return true;
    case 0x996317: fn_00996317(c); return true;
    case 0x996338: fn_00996338(c); return true;
    case 0x996380: fn_00996380(c); return true;
    case 0x996398: fn_00996398(c); return true;
    case 0x9963b8: fn_009963b8(c); return true;
    case 0x996412: fn_00996412(c); return true;
    case 0x996428: fn_00996428(c); return true;
    case 0x99644b: fn_0099644b(c); return true;
    case 0x996468: fn_00996468(c); return true;
    case 0x996488: fn_00996488(c); return true;
    case 0x9964f9: fn_009964f9(c); return true;
    case 0x99651b: fn_0099651b(c); return true;
    case 0x996543: fn_00996543(c); return true;
    case 0x996558: fn_00996558(c); return true;
    case 0x996583: fn_00996583(c); return true;
    case 0x9965b6: fn_009965b6(c); return true;
    case 0x9965c8: fn_009965c8(c); return true;
    case 0x9965f0: fn_009965f0(c); return true;
    case 0x996610: fn_00996610(c); return true;
    case 0x996630: fn_00996630(c); return true;
    case 0x996669: fn_00996669(c); return true;
    case 0x996680: fn_00996680(c); return true;
    case 0x996690: fn_00996690(c); return true;
    case 0x9966b0: fn_009966b0(c); return true;
    case 0x9966d0: fn_009966d0(c); return true;
    case 0x9966f0: fn_009966f0(c); return true;
    case 0x996710: fn_00996710(c); return true;
    case 0x996730: fn_00996730(c); return true;
    case 0x996750: fn_00996750(c); return true;
    case 0x996770: fn_00996770(c); return true;
    case 0x996790: fn_00996790(c); return true;
    case 0x9967b0: fn_009967b0(c); return true;
    case 0x9967d0: fn_009967d0(c); return true;
    case 0x9967f0: fn_009967f0(c); return true;
    case 0x996810: fn_00996810(c); return true;
    case 0x996830: fn_00996830(c); return true;
    case 0x996850: fn_00996850(c); return true;
    case 0x996870: fn_00996870(c); return true;
    case 0x996890: fn_00996890(c); return true;
    case 0x9968b0: fn_009968b0(c); return true;
    case 0x9968d0: fn_009968d0(c); return true;
    case 0x996903: fn_00996903(c); return true;
    case 0x996920: fn_00996920(c); return true;
    case 0x996940: fn_00996940(c); return true;
    case 0x99695b: fn_0099695b(c); return true;
    case 0x9969e3: fn_009969e3(c); return true;
    case 0x996a00: fn_00996a00(c); return true;
    case 0x996a2b: fn_00996a2b(c); return true;
    case 0x996a6f: fn_00996a6f(c); return true;
    case 0x996a98: fn_00996a98(c); return true;
    case 0x996ad8: fn_00996ad8(c); return true;
    case 0x996af8: fn_00996af8(c); return true;
    case 0x996b34: fn_00996b34(c); return true;
    case 0x996b48: fn_00996b48(c); return true;
    case 0x996b76: fn_00996b76(c); return true;
    case 0x996b80: fn_00996b80(c); return true;
    case 0x996b90: fn_00996b90(c); return true;
    case 0x996bab: fn_00996bab(c); return true;
    case 0x996bcb: fn_00996bcb(c); return true;
    case 0x996c0a: fn_00996c0a(c); return true;
    case 0x996c2b: fn_00996c2b(c); return true;
    case 0x996c48: fn_00996c48(c); return true;
    case 0x996c68: fn_00996c68(c); return true;
    case 0x996c88: fn_00996c88(c); return true;
    case 0x996ca0: fn_00996ca0(c); return true;
    case 0x996cb0: fn_00996cb0(c); return true;
    case 0x996cc0: fn_00996cc0(c); return true;
    case 0x996cd0: fn_00996cd0(c); return true;
    case 0x996ce0: fn_00996ce0(c); return true;
    case 0x996d01: fn_00996d01(c); return true;
    case 0x996d21: fn_00996d21(c); return true;
    case 0x996d41: fn_00996d41(c); return true;
    case 0x996d61: fn_00996d61(c); return true;
    case 0x996e22: fn_00996e22(c); return true;
    case 0x996e30: fn_00996e30(c); return true;
    case 0x996e40: fn_00996e40(c); return true;
    case 0x996e58: fn_00996e58(c); return true;
    case 0x996e78: fn_00996e78(c); return true;
    case 0x996e98: fn_00996e98(c); return true;
    case 0x996eb8: fn_00996eb8(c); return true;
    case 0x996ee8: fn_00996ee8(c); return true;
    case 0x996f0b: fn_00996f0b(c); return true;
    case 0x996f28: fn_00996f28(c); return true;
    case 0x996fa8: fn_00996fa8(c); return true;
    case 0x996fc8: fn_00996fc8(c); return true;
    case 0x996fe8: fn_00996fe8(c); return true;
    case 0x997000: fn_00997000(c); return true;
    case 0x997010: fn_00997010(c); return true;
    case 0x997020: fn_00997020(c); return true;
    case 0x997030: fn_00997030(c); return true;
    case 0x997040: fn_00997040(c); return true;
    case 0x997050: fn_00997050(c); return true;
    case 0x997071: fn_00997071(c); return true;
    case 0x997091: fn_00997091(c); return true;
    case 0x9970b1: fn_009970b1(c); return true;
    case 0x9970c0: fn_009970c0(c); return true;
    case 0x9970d8: fn_009970d8(c); return true;
    case 0x997111: fn_00997111(c); return true;
    case 0x997128: fn_00997128(c); return true;
    case 0x997140: fn_00997140(c); return true;
    case 0x997158: fn_00997158(c); return true;
    case 0x997170: fn_00997170(c); return true;
    case 0x9971ae: fn_009971ae(c); return true;
    case 0x9971c8: fn_009971c8(c); return true;
    case 0x997211: fn_00997211(c); return true;
    case 0x997231: fn_00997231(c); return true;
    case 0x997248: fn_00997248(c); return true;
    case 0x997271: fn_00997271(c); return true;
    case 0x997288: fn_00997288(c); return true;
    case 0x9972e5: fn_009972e5(c); return true;
    case 0x997311: fn_00997311(c); return true;
    case 0x997338: fn_00997338(c); return true;
    case 0x997373: fn_00997373(c); return true;
    case 0x99739e: fn_0099739e(c); return true;
    case 0x997431: fn_00997431(c); return true;
    case 0x997448: fn_00997448(c); return true;
    case 0x997460: fn_00997460(c); return true;
    case 0x9974b2: fn_009974b2(c); return true;
    case 0x9974f4: fn_009974f4(c); return true;
    case 0x997510: fn_00997510(c); return true;
    case 0x997531: fn_00997531(c); return true;
    case 0x997558: fn_00997558(c); return true;
    case 0x997578: fn_00997578(c); return true;
    case 0x9975b3: fn_009975b3(c); return true;
    case 0x9975d6: fn_009975d6(c); return true;
    case 0x9975fb: fn_009975fb(c); return true;
    case 0x997641: fn_00997641(c); return true;
    case 0x997676: fn_00997676(c); return true;
    case 0x997688: fn_00997688(c); return true;
    case 0x9976b1: fn_009976b1(c); return true;
    case 0x9976c8: fn_009976c8(c); return true;
    case 0x9976e8: fn_009976e8(c); return true;
    case 0x997734: fn_00997734(c); return true;
    case 0x997748: fn_00997748(c); return true;
    case 0x997781: fn_00997781(c); return true;
    case 0x997798: fn_00997798(c); return true;
    case 0x9977cb: fn_009977cb(c); return true;
    case 0x9977e8: fn_009977e8(c); return true;
    case 0x997842: fn_00997842(c); return true;
    case 0x997871: fn_00997871(c); return true;
    case 0x99788b: fn_0099788b(c); return true;
    case 0x9978b3: fn_009978b3(c); return true;
    case 0x9978c8: fn_009978c8(c); return true;
    case 0x9978e8: fn_009978e8(c); return true;
    case 0x997900: fn_00997900(c); return true;
    case 0x997926: fn_00997926(c); return true;
    case 0x997948: fn_00997948(c); return true;
    case 0x997978: fn_00997978(c); return true;
    case 0x9979a6: fn_009979a6(c); return true;
    case 0x9979b8: fn_009979b8(c); return true;
    case 0x9979d8: fn_009979d8(c); return true;
    case 0x9979f8: fn_009979f8(c); return true;
    case 0x997a20: fn_00997a20(c); return true;
    case 0x997a49: fn_00997a49(c); return true;
    case 0x997a8e: fn_00997a8e(c); return true;
    case 0x997ab9: fn_00997ab9(c); return true;
    case 0x997ad8: fn_00997ad8(c); return true;
    case 0x997af8: fn_00997af8(c); return true;
    case 0x997b10: fn_00997b10(c); return true;
    case 0x997b31: fn_00997b31(c); return true;
    case 0x997b48: fn_00997b48(c); return true;
    case 0x997b68: fn_00997b68(c); return true;
    case 0x997bac: fn_00997bac(c); return true;
    case 0x997bc0: fn_00997bc0(c); return true;
    case 0x997bd0: fn_00997bd0(c); return true;
    case 0x997be8: fn_00997be8(c); return true;
    case 0x997c08: fn_00997c08(c); return true;
    case 0x997c48: fn_00997c48(c); return true;
    case 0x997c68: fn_00997c68(c); return true;
    case 0x997c91: fn_00997c91(c); return true;
    case 0x997cb1: fn_00997cb1(c); return true;
    case 0x997cc0: fn_00997cc0(c); return true;
    case 0x997cd0: fn_00997cd0(c); return true;
    case 0x997ce0: fn_00997ce0(c); return true;
    case 0x997cf0: fn_00997cf0(c); return true;
    case 0x997d00: fn_00997d00(c); return true;
    case 0x997d21: fn_00997d21(c); return true;
    case 0x997d41: fn_00997d41(c); return true;
    case 0x997d58: fn_00997d58(c); return true;
    case 0x997d81: fn_00997d81(c); return true;
    case 0x997da1: fn_00997da1(c); return true;
    case 0x997db8: fn_00997db8(c); return true;
    case 0x997dd8: fn_00997dd8(c); return true;
    case 0x997e01: fn_00997e01(c); return true;
    case 0x997e21: fn_00997e21(c); return true;
    case 0x997e38: fn_00997e38(c); return true;
    case 0x997e58: fn_00997e58(c); return true;
    case 0x997e78: fn_00997e78(c); return true;
    case 0x997e98: fn_00997e98(c); return true;
    case 0x997eb8: fn_00997eb8(c); return true;
    case 0x997ed8: fn_00997ed8(c); return true;
    case 0x997ef8: fn_00997ef8(c); return true;
    case 0x997fd6: fn_00997fd6(c); return true;
    case 0x997ffe: fn_00997ffe(c); return true;
    case 0x998010: fn_00998010(c); return true;
    case 0x998028: fn_00998028(c); return true;
    case 0x998058: fn_00998058(c); return true;
    case 0x998078: fn_00998078(c); return true;
    case 0x99809b: fn_0099809b(c); return true;
    case 0x9980bb: fn_009980bb(c); return true;
    case 0x9980db: fn_009980db(c); return true;
    case 0x9980fb: fn_009980fb(c); return true;
    case 0x998118: fn_00998118(c); return true;
    case 0x998138: fn_00998138(c); return true;
    case 0x99816c: fn_0099816c(c); return true;
    case 0x998188: fn_00998188(c); return true;
    case 0x9981a8: fn_009981a8(c); return true;
    case 0x9981ba: fn_009981ba(c); return true;
    case 0x9981df: fn_009981df(c); return true;
    case 0x9981f1: fn_009981f1(c); return true;
    case 0x99822f: fn_0099822f(c); return true;
    case 0x99824b: fn_0099824b(c); return true;
    case 0x998270: fn_00998270(c); return true;
    case 0x998280: fn_00998280(c); return true;
    case 0x998285: fn_00998285(c); return true;
    case 0x998290: fn_00998290(c); return true;
    case 0x998295: fn_00998295(c); return true;
    case 0x9982a0: fn_009982a0(c); return true;
    case 0x9982a5: fn_009982a5(c); return true;
    case 0x9982b0: fn_009982b0(c); return true;
    case 0x9982b5: fn_009982b5(c); return true;
    case 0x9982c0: fn_009982c0(c); return true;
    case 0x9982c5: fn_009982c5(c); return true;
    case 0x9982d0: fn_009982d0(c); return true;
    case 0x9982d5: fn_009982d5(c); return true;
    case 0x9982e0: fn_009982e0(c); return true;
    case 0x9982e5: fn_009982e5(c); return true;
    case 0x9982f0: fn_009982f0(c); return true;
    case 0x9982f5: fn_009982f5(c); return true;
    case 0x998300: fn_00998300(c); return true;
    case 0x998305: fn_00998305(c); return true;
    case 0x998310: fn_00998310(c); return true;
    case 0x998315: fn_00998315(c); return true;
    case 0x998320: fn_00998320(c); return true;
    case 0x998325: fn_00998325(c); return true;
    case 0x998330: fn_00998330(c); return true;
    case 0x998335: fn_00998335(c); return true;
    case 0x998340: fn_00998340(c); return true;
    case 0x998345: fn_00998345(c); return true;
    case 0x998350: fn_00998350(c); return true;
    case 0x998355: fn_00998355(c); return true;
    case 0x998360: fn_00998360(c); return true;
    case 0x998365: fn_00998365(c); return true;
    case 0x998370: fn_00998370(c); return true;
    case 0x998375: fn_00998375(c); return true;
    case 0x998380: fn_00998380(c); return true;
    case 0x998385: fn_00998385(c); return true;
    case 0x998390: fn_00998390(c); return true;
    case 0x998395: fn_00998395(c); return true;
    case 0x9983a0: fn_009983a0(c); return true;
    case 0x9983a5: fn_009983a5(c); return true;
    case 0x9983b0: fn_009983b0(c); return true;
    case 0x9983b5: fn_009983b5(c); return true;
    case 0x9983c0: fn_009983c0(c); return true;
    case 0x9983c5: fn_009983c5(c); return true;
    case 0x9983d0: fn_009983d0(c); return true;
    case 0x9983e0: fn_009983e0(c); return true;
    case 0x9983f5: fn_009983f5(c); return true;
    case 0x9983ff: fn_009983ff(c); return true;
    case 0x998410: fn_00998410(c); return true;
    case 0x99841a: fn_0099841a(c); return true;
    case 0x998424: fn_00998424(c); return true;
    case 0x998430: fn_00998430(c); return true;
    case 0x99843a: fn_0099843a(c); return true;
    case 0x998444: fn_00998444(c); return true;
    case 0x998450: fn_00998450(c); return true;
    case 0x998455: fn_00998455(c); return true;
    case 0x998460: fn_00998460(c); return true;
    case 0x998465: fn_00998465(c); return true;
    case 0x998470: fn_00998470(c); return true;
    case 0x998475: fn_00998475(c); return true;
    case 0x998480: fn_00998480(c); return true;
    case 0x998485: fn_00998485(c); return true;
    case 0x998490: fn_00998490(c); return true;
    case 0x998495: fn_00998495(c); return true;
    case 0x9984a0: fn_009984a0(c); return true;
    case 0x9984a5: fn_009984a5(c); return true;
    case 0x9984b0: fn_009984b0(c); return true;
    case 0x9984b5: fn_009984b5(c); return true;
    case 0x9984c0: fn_009984c0(c); return true;
    case 0x9984c5: fn_009984c5(c); return true;
    case 0x9984d0: fn_009984d0(c); return true;
    case 0x9984d5: fn_009984d5(c); return true;
    case 0x9984e0: fn_009984e0(c); return true;
    case 0x9984e5: fn_009984e5(c); return true;
    case 0x9984f0: fn_009984f0(c); return true;
    case 0x9984f5: fn_009984f5(c); return true;
    case 0x998500: fn_00998500(c); return true;
    case 0x998505: fn_00998505(c); return true;
    case 0x998510: fn_00998510(c); return true;
    case 0x998515: fn_00998515(c); return true;
    case 0x998520: fn_00998520(c); return true;
    case 0x998525: fn_00998525(c); return true;
    case 0x998530: fn_00998530(c); return true;
    case 0x998535: fn_00998535(c); return true;
    case 0x998540: fn_00998540(c); return true;
    case 0x998545: fn_00998545(c); return true;
    case 0x998550: fn_00998550(c); return true;
    case 0x998555: fn_00998555(c); return true;
    case 0x998560: fn_00998560(c); return true;
    case 0x998565: fn_00998565(c); return true;
    case 0x998570: fn_00998570(c); return true;
    case 0x998575: fn_00998575(c); return true;
    case 0x998580: fn_00998580(c); return true;
    case 0x998585: fn_00998585(c); return true;
    case 0x998590: fn_00998590(c); return true;
    case 0x998595: fn_00998595(c); return true;
    case 0x9985a0: fn_009985a0(c); return true;
    case 0x9985b0: fn_009985b0(c); return true;
    case 0x9985ba: fn_009985ba(c); return true;
    case 0x9985c0: fn_009985c0(c); return true;
    case 0x9985c5: fn_009985c5(c); return true;
    case 0x9985d0: fn_009985d0(c); return true;
    case 0x9985d5: fn_009985d5(c); return true;
    case 0x9985e0: fn_009985e0(c); return true;
    case 0x9985e5: fn_009985e5(c); return true;
    case 0x9985f0: fn_009985f0(c); return true;
    case 0x9985f5: fn_009985f5(c); return true;
    case 0x998600: fn_00998600(c); return true;
    case 0x998605: fn_00998605(c); return true;
    case 0x998610: fn_00998610(c); return true;
    case 0x998615: fn_00998615(c); return true;
    case 0x998620: fn_00998620(c); return true;
    case 0x998625: fn_00998625(c); return true;
    case 0x998630: fn_00998630(c); return true;
    case 0x998635: fn_00998635(c); return true;
    case 0x998640: fn_00998640(c); return true;
    case 0x998645: fn_00998645(c); return true;
    case 0x998650: fn_00998650(c); return true;
    case 0x998655: fn_00998655(c); return true;
    case 0x998660: fn_00998660(c); return true;
    case 0x998665: fn_00998665(c); return true;
    case 0x998670: fn_00998670(c); return true;
    case 0x998675: fn_00998675(c); return true;
    case 0x998680: fn_00998680(c); return true;
    case 0x998685: fn_00998685(c); return true;
    case 0x998690: fn_00998690(c); return true;
    case 0x998695: fn_00998695(c); return true;
    case 0x9986a0: fn_009986a0(c); return true;
    case 0x9986a5: fn_009986a5(c); return true;
    case 0x9986b0: fn_009986b0(c); return true;
    case 0x9986b5: fn_009986b5(c); return true;
    case 0x9986c0: fn_009986c0(c); return true;
    case 0x9986c5: fn_009986c5(c); return true;
    case 0x9986d0: fn_009986d0(c); return true;
    case 0x9986d5: fn_009986d5(c); return true;
    case 0x9986e0: fn_009986e0(c); return true;
    case 0x9986e5: fn_009986e5(c); return true;
    case 0x9986f0: fn_009986f0(c); return true;
    case 0x9986f5: fn_009986f5(c); return true;
    case 0x998700: fn_00998700(c); return true;
    case 0x998705: fn_00998705(c); return true;
    case 0x998710: fn_00998710(c); return true;
    case 0x998720: fn_00998720(c); return true;
    case 0x998731: fn_00998731(c); return true;
    case 0x99873b: fn_0099873b(c); return true;
    case 0x998740: fn_00998740(c); return true;
    case 0x998751: fn_00998751(c); return true;
    case 0x99875b: fn_0099875b(c); return true;
    case 0x998760: fn_00998760(c); return true;
    case 0x998771: fn_00998771(c); return true;
    case 0x99877b: fn_0099877b(c); return true;
    case 0x998780: fn_00998780(c); return true;
    case 0x998791: fn_00998791(c); return true;
    case 0x99879b: fn_0099879b(c); return true;
    case 0x9987a0: fn_009987a0(c); return true;
    case 0x9987b4: fn_009987b4(c); return true;
    case 0x9987be: fn_009987be(c); return true;
    case 0x9987c0: fn_009987c0(c); return true;
    case 0x9987c5: fn_009987c5(c); return true;
    case 0x9987d0: fn_009987d0(c); return true;
    case 0x9987d5: fn_009987d5(c); return true;
    case 0x9987e0: fn_009987e0(c); return true;
    case 0x9987e5: fn_009987e5(c); return true;
    case 0x9987f0: fn_009987f0(c); return true;
    case 0x9987f5: fn_009987f5(c); return true;
    case 0x998800: fn_00998800(c); return true;
    case 0x998805: fn_00998805(c); return true;
    case 0x998810: fn_00998810(c); return true;
    case 0x998815: fn_00998815(c); return true;
    case 0x998820: fn_00998820(c); return true;
    case 0x998825: fn_00998825(c); return true;
    case 0x998830: fn_00998830(c); return true;
    case 0x998835: fn_00998835(c); return true;
    case 0x998840: fn_00998840(c); return true;
    case 0x998845: fn_00998845(c); return true;
    case 0x998850: fn_00998850(c); return true;
    case 0x998855: fn_00998855(c); return true;
    case 0x998860: fn_00998860(c); return true;
    case 0x998865: fn_00998865(c); return true;
    case 0x998870: fn_00998870(c); return true;
    case 0x998875: fn_00998875(c); return true;
    case 0x998880: fn_00998880(c); return true;
    case 0x998885: fn_00998885(c); return true;
    case 0x998890: fn_00998890(c); return true;
    case 0x998895: fn_00998895(c); return true;
    case 0x9988a0: fn_009988a0(c); return true;
    case 0x9988a5: fn_009988a5(c); return true;
    case 0x9988b0: fn_009988b0(c); return true;
    case 0x9988b5: fn_009988b5(c); return true;
    case 0x9988c0: fn_009988c0(c); return true;
    case 0x9988c5: fn_009988c5(c); return true;
    case 0x9988d0: fn_009988d0(c); return true;
    case 0x9988d5: fn_009988d5(c); return true;
    case 0x9988e0: fn_009988e0(c); return true;
    case 0x9988e5: fn_009988e5(c); return true;
    case 0x9988f0: fn_009988f0(c); return true;
    case 0x9988f5: fn_009988f5(c); return true;
    case 0x998900: fn_00998900(c); return true;
    case 0x998905: fn_00998905(c); return true;
    case 0x998910: fn_00998910(c); return true;
    case 0x998920: fn_00998920(c); return true;
    case 0x99892a: fn_0099892a(c); return true;
    case 0x998930: fn_00998930(c); return true;
    case 0x99893a: fn_0099893a(c); return true;
    case 0x998940: fn_00998940(c); return true;
    case 0x99894a: fn_0099894a(c); return true;
    case 0x998950: fn_00998950(c); return true;
    case 0x99895a: fn_0099895a(c); return true;
    case 0x998960: fn_00998960(c); return true;
    case 0x99896a: fn_0099896a(c); return true;
    case 0x998970: fn_00998970(c); return true;
    case 0x99897a: fn_0099897a(c); return true;
    case 0x998980: fn_00998980(c); return true;
    case 0x99898a: fn_0099898a(c); return true;
    case 0x998990: fn_00998990(c); return true;
    case 0x99899a: fn_0099899a(c); return true;
    case 0x9989a0: fn_009989a0(c); return true;
    case 0x9989aa: fn_009989aa(c); return true;
    case 0x9989b0: fn_009989b0(c); return true;
    case 0x9989c4: fn_009989c4(c); return true;
    case 0x9989ce: fn_009989ce(c); return true;
    case 0x9989d0: fn_009989d0(c); return true;
    case 0x9989e4: fn_009989e4(c); return true;
    case 0x9989ee: fn_009989ee(c); return true;
    case 0x9989f0: fn_009989f0(c); return true;
    case 0x998a04: fn_00998a04(c); return true;
    case 0x998a0e: fn_00998a0e(c); return true;
    case 0x998a10: fn_00998a10(c); return true;
    case 0x998a24: fn_00998a24(c); return true;
    case 0x998a2e: fn_00998a2e(c); return true;
    case 0x998a30: fn_00998a30(c); return true;
    case 0x998a44: fn_00998a44(c); return true;
    case 0x998a4e: fn_00998a4e(c); return true;
    case 0x998a50: fn_00998a50(c); return true;
    case 0x998a64: fn_00998a64(c); return true;
    case 0x998a6e: fn_00998a6e(c); return true;
    case 0x998a70: fn_00998a70(c); return true;
    case 0x998a84: fn_00998a84(c); return true;
    case 0x998a8e: fn_00998a8e(c); return true;
    case 0x998a90: fn_00998a90(c); return true;
    case 0x998aa4: fn_00998aa4(c); return true;
    case 0x998aae: fn_00998aae(c); return true;
    case 0x998ab0: fn_00998ab0(c); return true;
    case 0x998ac4: fn_00998ac4(c); return true;
    case 0x998ace: fn_00998ace(c); return true;
    case 0x998ad0: fn_00998ad0(c); return true;
    case 0x998ae4: fn_00998ae4(c); return true;
    case 0x998aee: fn_00998aee(c); return true;
    case 0x998af0: fn_00998af0(c); return true;
    case 0x998b04: fn_00998b04(c); return true;
    case 0x998b0e: fn_00998b0e(c); return true;
    case 0x998b10: fn_00998b10(c); return true;
    case 0x998b21: fn_00998b21(c); return true;
    case 0x998b2b: fn_00998b2b(c); return true;
    case 0x998b30: fn_00998b30(c); return true;
    case 0x998b44: fn_00998b44(c); return true;
    case 0x998b4e: fn_00998b4e(c); return true;
    case 0x998b50: fn_00998b50(c); return true;
    case 0x998b64: fn_00998b64(c); return true;
    case 0x998b6e: fn_00998b6e(c); return true;
    case 0x998b70: fn_00998b70(c); return true;
    case 0x998b84: fn_00998b84(c); return true;
    case 0x998b8e: fn_00998b8e(c); return true;
    case 0x998b90: fn_00998b90(c); return true;
    case 0x998ba1: fn_00998ba1(c); return true;
    case 0x998bab: fn_00998bab(c); return true;
    case 0x998bb0: fn_00998bb0(c); return true;
    case 0x998bc1: fn_00998bc1(c); return true;
    case 0x998bcb: fn_00998bcb(c); return true;
    case 0x998bd0: fn_00998bd0(c); return true;
    case 0x998be1: fn_00998be1(c); return true;
    case 0x998beb: fn_00998beb(c); return true;
    case 0x998bf0: fn_00998bf0(c); return true;
    case 0x998c01: fn_00998c01(c); return true;
    case 0x998c0b: fn_00998c0b(c); return true;
    case 0x998c10: fn_00998c10(c); return true;
    case 0x998c21: fn_00998c21(c); return true;
    case 0x998c2b: fn_00998c2b(c); return true;
    case 0x998c30: fn_00998c30(c); return true;
    case 0x998c41: fn_00998c41(c); return true;
    case 0x998c4b: fn_00998c4b(c); return true;
    case 0x998c50: fn_00998c50(c); return true;
    case 0x998c61: fn_00998c61(c); return true;
    case 0x998c6b: fn_00998c6b(c); return true;
    case 0x998c70: fn_00998c70(c); return true;
    case 0x998c84: fn_00998c84(c); return true;
    case 0x998c8e: fn_00998c8e(c); return true;
    case 0x998c90: fn_00998c90(c); return true;
    case 0x998ca1: fn_00998ca1(c); return true;
    case 0x998cab: fn_00998cab(c); return true;
    case 0x998cb0: fn_00998cb0(c); return true;
    case 0x998cc4: fn_00998cc4(c); return true;
    case 0x998cce: fn_00998cce(c); return true;
    case 0x998cd0: fn_00998cd0(c); return true;
    case 0x998ce1: fn_00998ce1(c); return true;
    case 0x998ceb: fn_00998ceb(c); return true;
    case 0x998cf0: fn_00998cf0(c); return true;
    case 0x998d01: fn_00998d01(c); return true;
    case 0x998d0b: fn_00998d0b(c); return true;
    case 0x998d10: fn_00998d10(c); return true;
    case 0x998d21: fn_00998d21(c); return true;
    case 0x998d2b: fn_00998d2b(c); return true;
    case 0x998d30: fn_00998d30(c); return true;
    case 0x998d41: fn_00998d41(c); return true;
    case 0x998d4b: fn_00998d4b(c); return true;
    case 0x998d50: fn_00998d50(c); return true;
    case 0x998d64: fn_00998d64(c); return true;
    case 0x998d6e: fn_00998d6e(c); return true;
    case 0x998d70: fn_00998d70(c); return true;
    case 0x998d84: fn_00998d84(c); return true;
    case 0x998d8e: fn_00998d8e(c); return true;
    case 0x998d90: fn_00998d90(c); return true;
    case 0x998da4: fn_00998da4(c); return true;
    case 0x998dae: fn_00998dae(c); return true;
    case 0x998db0: fn_00998db0(c); return true;
    case 0x998dc4: fn_00998dc4(c); return true;
    case 0x998dce: fn_00998dce(c); return true;
    case 0x998dd0: fn_00998dd0(c); return true;
    case 0x998de4: fn_00998de4(c); return true;
    case 0x998dee: fn_00998dee(c); return true;
    case 0x998df0: fn_00998df0(c); return true;
    case 0x998e04: fn_00998e04(c); return true;
    case 0x998e0e: fn_00998e0e(c); return true;
    case 0x998e10: fn_00998e10(c); return true;
    case 0x998e24: fn_00998e24(c); return true;
    case 0x998e2e: fn_00998e2e(c); return true;
    case 0x998e30: fn_00998e30(c); return true;
    case 0x998e44: fn_00998e44(c); return true;
    case 0x998e4e: fn_00998e4e(c); return true;
    case 0x998e50: fn_00998e50(c); return true;
    case 0x998e64: fn_00998e64(c); return true;
    case 0x998e6e: fn_00998e6e(c); return true;
    case 0x998e70: fn_00998e70(c); return true;
    case 0x998e84: fn_00998e84(c); return true;
    case 0x998e8e: fn_00998e8e(c); return true;
    case 0x998e90: fn_00998e90(c); return true;
    case 0x998ea4: fn_00998ea4(c); return true;
    case 0x998eae: fn_00998eae(c); return true;
    case 0x998eb0: fn_00998eb0(c); return true;
    case 0x998ec4: fn_00998ec4(c); return true;
    case 0x998ece: fn_00998ece(c); return true;
    case 0x998ed0: fn_00998ed0(c); return true;
    case 0x998ee4: fn_00998ee4(c); return true;
    case 0x998eee: fn_00998eee(c); return true;
    case 0x998ef0: fn_00998ef0(c); return true;
    case 0x998f04: fn_00998f04(c); return true;
    case 0x998f0e: fn_00998f0e(c); return true;
    case 0x998f10: fn_00998f10(c); return true;
    case 0x998f24: fn_00998f24(c); return true;
    case 0x998f2e: fn_00998f2e(c); return true;
    case 0x998f30: fn_00998f30(c); return true;
    case 0x998f44: fn_00998f44(c); return true;
    case 0x998f4e: fn_00998f4e(c); return true;
    case 0x998f50: fn_00998f50(c); return true;
    case 0x998f61: fn_00998f61(c); return true;
    case 0x998f6b: fn_00998f6b(c); return true;
    case 0x998f70: fn_00998f70(c); return true;
    case 0x998f7a: fn_00998f7a(c); return true;
    case 0x998f80: fn_00998f80(c); return true;
    case 0x998f90: fn_00998f90(c); return true;
    case 0x998fa0: fn_00998fa0(c); return true;
    case 0x998fb0: fn_00998fb0(c); return true;
    case 0x998fc1: fn_00998fc1(c); return true;
    case 0x998fcb: fn_00998fcb(c); return true;
    case 0x998fd0: fn_00998fd0(c); return true;
    case 0x998fe1: fn_00998fe1(c); return true;
    case 0x998feb: fn_00998feb(c); return true;
    case 0x998ff0: fn_00998ff0(c); return true;
    case 0x999001: fn_00999001(c); return true;
    case 0x99900b: fn_0099900b(c); return true;
    case 0x999010: fn_00999010(c); return true;
    case 0x999021: fn_00999021(c); return true;
    case 0x99902b: fn_0099902b(c); return true;
    case 0x999030: fn_00999030(c); return true;
    case 0x999035: fn_00999035(c); return true;
    case 0x999040: fn_00999040(c); return true;
    case 0x999045: fn_00999045(c); return true;
    case 0x999050: fn_00999050(c); return true;
    case 0x999055: fn_00999055(c); return true;
    case 0x999060: fn_00999060(c); return true;
    case 0x999065: fn_00999065(c); return true;
    case 0x999070: fn_00999070(c); return true;
    case 0x999075: fn_00999075(c); return true;
    case 0x999080: fn_00999080(c); return true;
    case 0x999085: fn_00999085(c); return true;
    case 0x999090: fn_00999090(c); return true;
    case 0x999095: fn_00999095(c); return true;
    case 0x9990a0: fn_009990a0(c); return true;
    case 0x9990a5: fn_009990a5(c); return true;
    case 0x9990b0: fn_009990b0(c); return true;
    case 0x9990b5: fn_009990b5(c); return true;
    case 0x9990c0: fn_009990c0(c); return true;
    case 0x9990c5: fn_009990c5(c); return true;
    case 0x9990d0: fn_009990d0(c); return true;
    case 0x9990d5: fn_009990d5(c); return true;
    case 0x9990e0: fn_009990e0(c); return true;
    case 0x9990e5: fn_009990e5(c); return true;
    case 0x9990f0: fn_009990f0(c); return true;
    case 0x9990f5: fn_009990f5(c); return true;
    case 0x999100: fn_00999100(c); return true;
    case 0x999105: fn_00999105(c); return true;
    case 0x999110: fn_00999110(c); return true;
    case 0x999115: fn_00999115(c); return true;
    case 0x999120: fn_00999120(c); return true;
    case 0x999125: fn_00999125(c); return true;
    case 0x999130: fn_00999130(c); return true;
    case 0x999135: fn_00999135(c); return true;
    case 0x999140: fn_00999140(c); return true;
    case 0x999145: fn_00999145(c); return true;
    case 0x999150: fn_00999150(c); return true;
    case 0x999155: fn_00999155(c); return true;
    case 0x999160: fn_00999160(c); return true;
    case 0x999165: fn_00999165(c); return true;
    case 0x999170: fn_00999170(c); return true;
    case 0x999175: fn_00999175(c); return true;
    case 0x999180: fn_00999180(c); return true;
    case 0x999190: fn_00999190(c); return true;
    case 0x9991a4: fn_009991a4(c); return true;
    case 0x9991ae: fn_009991ae(c); return true;
    case 0x9991b0: fn_009991b0(c); return true;
    case 0x9991c4: fn_009991c4(c); return true;
    case 0x9991ce: fn_009991ce(c); return true;
    case 0x9991d0: fn_009991d0(c); return true;
    case 0x9991e4: fn_009991e4(c); return true;
    case 0x9991ee: fn_009991ee(c); return true;
    case 0x9991f0: fn_009991f0(c); return true;
    case 0x999204: fn_00999204(c); return true;
    case 0x99920e: fn_0099920e(c); return true;
    case 0x999210: fn_00999210(c); return true;
    case 0x999224: fn_00999224(c); return true;
    case 0x99922e: fn_0099922e(c); return true;
    case 0x999230: fn_00999230(c); return true;
    case 0x999244: fn_00999244(c); return true;
    case 0x99924e: fn_0099924e(c); return true;
    case 0x999250: fn_00999250(c); return true;
    case 0x999261: fn_00999261(c); return true;
    case 0x99926b: fn_0099926b(c); return true;
    case 0x999270: fn_00999270(c); return true;
    case 0x999284: fn_00999284(c); return true;
    case 0x99928e: fn_0099928e(c); return true;
    case 0x999290: fn_00999290(c); return true;
    case 0x9992a1: fn_009992a1(c); return true;
    case 0x9992ab: fn_009992ab(c); return true;
    case 0x9992b0: fn_009992b0(c); return true;
    case 0x9992b5: fn_009992b5(c); return true;
    case 0x9992c0: fn_009992c0(c); return true;
    case 0x9992c5: fn_009992c5(c); return true;
    case 0x9992d0: fn_009992d0(c); return true;
    case 0x9992d5: fn_009992d5(c); return true;
    case 0x9992e0: fn_009992e0(c); return true;
    case 0x9992e5: fn_009992e5(c); return true;
    case 0x9992f0: fn_009992f0(c); return true;
    case 0x9992f5: fn_009992f5(c); return true;
    case 0x999300: fn_00999300(c); return true;
    case 0x999305: fn_00999305(c); return true;
    case 0x999310: fn_00999310(c); return true;
    case 0x999315: fn_00999315(c); return true;
    case 0x999320: fn_00999320(c); return true;
    case 0x999325: fn_00999325(c); return true;
    case 0x999330: fn_00999330(c); return true;
    case 0x999335: fn_00999335(c); return true;
    case 0x999340: fn_00999340(c); return true;
    case 0x999345: fn_00999345(c); return true;
    case 0x999350: fn_00999350(c); return true;
    case 0x999355: fn_00999355(c); return true;
    case 0x999360: fn_00999360(c); return true;
    case 0x999365: fn_00999365(c); return true;
    case 0x999370: fn_00999370(c); return true;
    case 0x999375: fn_00999375(c); return true;
    case 0x999380: fn_00999380(c); return true;
    case 0x999385: fn_00999385(c); return true;
    case 0x999390: fn_00999390(c); return true;
    case 0x999395: fn_00999395(c); return true;
    case 0x9993a0: fn_009993a0(c); return true;
    case 0x9993a5: fn_009993a5(c); return true;
    case 0x9993b0: fn_009993b0(c); return true;
    case 0x9993b5: fn_009993b5(c); return true;
    case 0x9993c0: fn_009993c0(c); return true;
    case 0x9993c5: fn_009993c5(c); return true;
    case 0x9993d0: fn_009993d0(c); return true;
    case 0x9993d5: fn_009993d5(c); return true;
    case 0x9993e0: fn_009993e0(c); return true;
    case 0x9993e5: fn_009993e5(c); return true;
    case 0x9993f0: fn_009993f0(c); return true;
    case 0x9993f5: fn_009993f5(c); return true;
    case 0x999400: fn_00999400(c); return true;
    case 0x999410: fn_00999410(c); return true;
    case 0x999424: fn_00999424(c); return true;
    case 0x99942e: fn_0099942e(c); return true;
    case 0x999430: fn_00999430(c); return true;
    case 0x999444: fn_00999444(c); return true;
    case 0x99944e: fn_0099944e(c); return true;
    case 0x999450: fn_00999450(c); return true;
    case 0x999464: fn_00999464(c); return true;
    case 0x99946e: fn_0099946e(c); return true;
    case 0x999470: fn_00999470(c); return true;
    case 0x999484: fn_00999484(c); return true;
    case 0x99948e: fn_0099948e(c); return true;
    case 0x999490: fn_00999490(c); return true;
    case 0x9994a4: fn_009994a4(c); return true;
    case 0x9994ae: fn_009994ae(c); return true;
    case 0x9994b0: fn_009994b0(c); return true;
    case 0x9994c4: fn_009994c4(c); return true;
    case 0x9994d0: fn_009994d0(c); return true;
    case 0x9994e1: fn_009994e1(c); return true;
    case 0x9994eb: fn_009994eb(c); return true;
    case 0x9994f0: fn_009994f0(c); return true;
    case 0x999501: fn_00999501(c); return true;
    case 0x99950b: fn_0099950b(c); return true;
    case 0x999510: fn_00999510(c); return true;
    case 0x999521: fn_00999521(c); return true;
    case 0x99952b: fn_0099952b(c); return true;
    case 0x999530: fn_00999530(c); return true;
    case 0x999544: fn_00999544(c); return true;
    case 0x99954e: fn_0099954e(c); return true;
    case 0x999550: fn_00999550(c); return true;
    case 0x999555: fn_00999555(c); return true;
    case 0x999560: fn_00999560(c); return true;
    case 0x999565: fn_00999565(c); return true;
    case 0x999570: fn_00999570(c); return true;
    case 0x999575: fn_00999575(c); return true;
    case 0x999580: fn_00999580(c); return true;
    case 0x999585: fn_00999585(c); return true;
    case 0x999590: fn_00999590(c); return true;
    case 0x999595: fn_00999595(c); return true;
    case 0x9995a0: fn_009995a0(c); return true;
    case 0x9995a5: fn_009995a5(c); return true;
    case 0x9995b0: fn_009995b0(c); return true;
    case 0x9995b5: fn_009995b5(c); return true;
    case 0x9995c0: fn_009995c0(c); return true;
    case 0x9995c5: fn_009995c5(c); return true;
    case 0x9995d0: fn_009995d0(c); return true;
    case 0x9995d5: fn_009995d5(c); return true;
    case 0x9995e0: fn_009995e0(c); return true;
    case 0x9995e5: fn_009995e5(c); return true;
    case 0x9995f0: fn_009995f0(c); return true;
    case 0x9995f5: fn_009995f5(c); return true;
    case 0x999600: fn_00999600(c); return true;
    case 0x999605: fn_00999605(c); return true;
    case 0x999610: fn_00999610(c); return true;
    case 0x999615: fn_00999615(c); return true;
    case 0x999620: fn_00999620(c); return true;
    case 0x999625: fn_00999625(c); return true;
    case 0x999630: fn_00999630(c); return true;
    case 0x999635: fn_00999635(c); return true;
    case 0x999640: fn_00999640(c); return true;
    case 0x999645: fn_00999645(c); return true;
    case 0x999650: fn_00999650(c); return true;
    case 0x999655: fn_00999655(c); return true;
    case 0x999660: fn_00999660(c); return true;
    case 0x999665: fn_00999665(c); return true;
    case 0x999670: fn_00999670(c); return true;
    case 0x999675: fn_00999675(c); return true;
    case 0x999680: fn_00999680(c); return true;
    case 0x999685: fn_00999685(c); return true;
    case 0x999690: fn_00999690(c); return true;
    case 0x999695: fn_00999695(c); return true;
    case 0x9996a0: fn_009996a0(c); return true;
    case 0x9996b0: fn_009996b0(c); return true;
    case 0x9996c4: fn_009996c4(c); return true;
    case 0x9996ce: fn_009996ce(c); return true;
    case 0x9996d0: fn_009996d0(c); return true;
    case 0x9996e1: fn_009996e1(c); return true;
    case 0x9996eb: fn_009996eb(c); return true;
    case 0x9996f0: fn_009996f0(c); return true;
    case 0x999704: fn_00999704(c); return true;
    case 0x99970e: fn_0099970e(c); return true;
    case 0x999710: fn_00999710(c); return true;
    case 0x999715: fn_00999715(c); return true;
    case 0x999720: fn_00999720(c); return true;
    case 0x999725: fn_00999725(c); return true;
    case 0x999730: fn_00999730(c); return true;
    case 0x999735: fn_00999735(c); return true;
    case 0x999740: fn_00999740(c); return true;
    case 0x999745: fn_00999745(c); return true;
    case 0x999750: fn_00999750(c); return true;
    case 0x999755: fn_00999755(c); return true;
    case 0x999760: fn_00999760(c); return true;
    case 0x999765: fn_00999765(c); return true;
    case 0x999770: fn_00999770(c); return true;
    case 0x999775: fn_00999775(c); return true;
    case 0x999780: fn_00999780(c); return true;
    case 0x999785: fn_00999785(c); return true;
    case 0x999790: fn_00999790(c); return true;
    case 0x999795: fn_00999795(c); return true;
    case 0x9997a0: fn_009997a0(c); return true;
    case 0x9997a5: fn_009997a5(c); return true;
    case 0x9997b0: fn_009997b0(c); return true;
    case 0x9997b5: fn_009997b5(c); return true;
    case 0x9997c0: fn_009997c0(c); return true;
    case 0x9997c5: fn_009997c5(c); return true;
    case 0x9997d0: fn_009997d0(c); return true;
    case 0x9997d5: fn_009997d5(c); return true;
    case 0x9997e0: fn_009997e0(c); return true;
    case 0x9997e5: fn_009997e5(c); return true;
    case 0x9997f0: fn_009997f0(c); return true;
    case 0x9997f5: fn_009997f5(c); return true;
    case 0x999800: fn_00999800(c); return true;
    case 0x999805: fn_00999805(c); return true;
    case 0x999810: fn_00999810(c); return true;
    case 0x999815: fn_00999815(c); return true;
    case 0x999820: fn_00999820(c); return true;
    case 0x999825: fn_00999825(c); return true;
    case 0x999830: fn_00999830(c); return true;
    case 0x999835: fn_00999835(c); return true;
    case 0x999840: fn_00999840(c); return true;
    case 0x999845: fn_00999845(c); return true;
    case 0x999850: fn_00999850(c); return true;
    case 0x999855: fn_00999855(c); return true;
    case 0x999860: fn_00999860(c); return true;
    case 0x999870: fn_00999870(c); return true;
    case 0x999884: fn_00999884(c); return true;
    case 0x99988e: fn_0099988e(c); return true;
    case 0x999890: fn_00999890(c); return true;
    case 0x9998a4: fn_009998a4(c); return true;
    case 0x9998ae: fn_009998ae(c); return true;
    case 0x9998b0: fn_009998b0(c); return true;
    case 0x9998c4: fn_009998c4(c); return true;
    case 0x9998ce: fn_009998ce(c); return true;
    case 0x9998d0: fn_009998d0(c); return true;
    case 0x9998e4: fn_009998e4(c); return true;
    case 0x9998ee: fn_009998ee(c); return true;
    case 0x9998f0: fn_009998f0(c); return true;
    case 0x999904: fn_00999904(c); return true;
    case 0x99990e: fn_0099990e(c); return true;
    case 0x999910: fn_00999910(c); return true;
    case 0x999924: fn_00999924(c); return true;
    case 0x99992e: fn_0099992e(c); return true;
    case 0x999930: fn_00999930(c); return true;
    case 0x999944: fn_00999944(c); return true;
    case 0x99994e: fn_0099994e(c); return true;
    case 0x999950: fn_00999950(c); return true;
    case 0x999964: fn_00999964(c); return true;
    case 0x99996e: fn_0099996e(c); return true;
    case 0x999970: fn_00999970(c); return true;
    case 0x999984: fn_00999984(c); return true;
    case 0x99998e: fn_0099998e(c); return true;
    case 0x999990: fn_00999990(c); return true;
    case 0x9999a4: fn_009999a4(c); return true;
    case 0x9999ae: fn_009999ae(c); return true;
    case 0x9999b0: fn_009999b0(c); return true;
    case 0x9999c4: fn_009999c4(c); return true;
    case 0x9999ce: fn_009999ce(c); return true;
    case 0x9999d0: fn_009999d0(c); return true;
    case 0x9999e4: fn_009999e4(c); return true;
    case 0x9999ee: fn_009999ee(c); return true;
    case 0x9999f0: fn_009999f0(c); return true;
    case 0x999a04: fn_00999a04(c); return true;
    case 0x999a0e: fn_00999a0e(c); return true;
    case 0x999a10: fn_00999a10(c); return true;
    case 0x999a24: fn_00999a24(c); return true;
    case 0x999a2e: fn_00999a2e(c); return true;
    case 0x999a30: fn_00999a30(c); return true;
    case 0x999a44: fn_00999a44(c); return true;
    case 0x999a4e: fn_00999a4e(c); return true;
    case 0x999a50: fn_00999a50(c); return true;
    case 0x999a64: fn_00999a64(c); return true;
    case 0x999a6e: fn_00999a6e(c); return true;
    case 0x999a70: fn_00999a70(c); return true;
    case 0x999a84: fn_00999a84(c); return true;
    case 0x999a8e: fn_00999a8e(c); return true;
    case 0x999a90: fn_00999a90(c); return true;
    case 0x999aa4: fn_00999aa4(c); return true;
    case 0x999aae: fn_00999aae(c); return true;
    case 0x999ab0: fn_00999ab0(c); return true;
    case 0x999ac4: fn_00999ac4(c); return true;
    case 0x999ace: fn_00999ace(c); return true;
    case 0x999ad0: fn_00999ad0(c); return true;
    case 0x999ae4: fn_00999ae4(c); return true;
    case 0x999aee: fn_00999aee(c); return true;
    case 0x999af0: fn_00999af0(c); return true;
    case 0x999b04: fn_00999b04(c); return true;
    case 0x999b0e: fn_00999b0e(c); return true;
    case 0x999b10: fn_00999b10(c); return true;
    case 0x999b1a: fn_00999b1a(c); return true;
    case 0x999b24: fn_00999b24(c); return true;
    case 0x999b30: fn_00999b30(c); return true;
    case 0x999b35: fn_00999b35(c); return true;
    case 0x999b40: fn_00999b40(c); return true;
    case 0x999b45: fn_00999b45(c); return true;
    case 0x999b50: fn_00999b50(c); return true;
    case 0x999b55: fn_00999b55(c); return true;
    case 0x999b60: fn_00999b60(c); return true;
    case 0x999b65: fn_00999b65(c); return true;
    case 0x999b70: fn_00999b70(c); return true;
    case 0x999b75: fn_00999b75(c); return true;
    case 0x999b80: fn_00999b80(c); return true;
    case 0x999b85: fn_00999b85(c); return true;
    case 0x999b90: fn_00999b90(c); return true;
    case 0x999b95: fn_00999b95(c); return true;
    case 0x999ba0: fn_00999ba0(c); return true;
    case 0x999ba5: fn_00999ba5(c); return true;
    case 0x999bb0: fn_00999bb0(c); return true;
    case 0x999bb5: fn_00999bb5(c); return true;
    case 0x999bc0: fn_00999bc0(c); return true;
    case 0x999bc5: fn_00999bc5(c); return true;
    case 0x999bd0: fn_00999bd0(c); return true;
    case 0x999bd5: fn_00999bd5(c); return true;
    case 0x999be0: fn_00999be0(c); return true;
    case 0x999be5: fn_00999be5(c); return true;
    case 0x999bf0: fn_00999bf0(c); return true;
    case 0x999bf5: fn_00999bf5(c); return true;
    case 0x999c00: fn_00999c00(c); return true;
    case 0x999c05: fn_00999c05(c); return true;
    case 0x999c10: fn_00999c10(c); return true;
    case 0x999c15: fn_00999c15(c); return true;
    case 0x999c20: fn_00999c20(c); return true;
    case 0x999c25: fn_00999c25(c); return true;
    case 0x999c30: fn_00999c30(c); return true;
    case 0x999c35: fn_00999c35(c); return true;
    case 0x999c40: fn_00999c40(c); return true;
    case 0x999c45: fn_00999c45(c); return true;
    case 0x999c50: fn_00999c50(c); return true;
    case 0x999c55: fn_00999c55(c); return true;
    case 0x999c60: fn_00999c60(c); return true;
    case 0x999c65: fn_00999c65(c); return true;
    case 0x999c70: fn_00999c70(c); return true;
    case 0x999c75: fn_00999c75(c); return true;
    case 0x999c80: fn_00999c80(c); return true;
    case 0x999c90: fn_00999c90(c); return true;
    case 0x999ca4: fn_00999ca4(c); return true;
    case 0x999cae: fn_00999cae(c); return true;
    case 0x999cb0: fn_00999cb0(c); return true;
    case 0x999cc4: fn_00999cc4(c); return true;
    case 0x999cce: fn_00999cce(c); return true;
    case 0x999cd0: fn_00999cd0(c); return true;
    case 0x999ce4: fn_00999ce4(c); return true;
    case 0x999cee: fn_00999cee(c); return true;
    case 0x999cf0: fn_00999cf0(c); return true;
    case 0x999d04: fn_00999d04(c); return true;
    case 0x999d0e: fn_00999d0e(c); return true;
    case 0x999d10: fn_00999d10(c); return true;
    case 0x999d24: fn_00999d24(c); return true;
    case 0x999d2e: fn_00999d2e(c); return true;
    case 0x999d30: fn_00999d30(c); return true;
    case 0x999d44: fn_00999d44(c); return true;
    case 0x999d4e: fn_00999d4e(c); return true;
    case 0x999d50: fn_00999d50(c); return true;
    case 0x999d64: fn_00999d64(c); return true;
    case 0x999d6e: fn_00999d6e(c); return true;
    case 0x999d70: fn_00999d70(c); return true;
    case 0x999d81: fn_00999d81(c); return true;
    case 0x999d8b: fn_00999d8b(c); return true;
    case 0x999d90: fn_00999d90(c); return true;
    case 0x999d95: fn_00999d95(c); return true;
    case 0x999da0: fn_00999da0(c); return true;
    case 0x999da5: fn_00999da5(c); return true;
    case 0x999db0: fn_00999db0(c); return true;
    case 0x999db5: fn_00999db5(c); return true;
    case 0x999dc0: fn_00999dc0(c); return true;
    case 0x999dc5: fn_00999dc5(c); return true;
    case 0x999dd0: fn_00999dd0(c); return true;
    case 0x999dd5: fn_00999dd5(c); return true;
    case 0x999de0: fn_00999de0(c); return true;
    case 0x999de5: fn_00999de5(c); return true;
    case 0x999df0: fn_00999df0(c); return true;
    case 0x999df5: fn_00999df5(c); return true;
    case 0x999e00: fn_00999e00(c); return true;
    case 0x999e05: fn_00999e05(c); return true;
    case 0x999e10: fn_00999e10(c); return true;
    case 0x999e15: fn_00999e15(c); return true;
    case 0x999e20: fn_00999e20(c); return true;
    case 0x999e25: fn_00999e25(c); return true;
    case 0x999e30: fn_00999e30(c); return true;
    case 0x999e35: fn_00999e35(c); return true;
    case 0x999e40: fn_00999e40(c); return true;
    case 0x999e45: fn_00999e45(c); return true;
    case 0x999e50: fn_00999e50(c); return true;
    case 0x999e55: fn_00999e55(c); return true;
    case 0x999e60: fn_00999e60(c); return true;
    case 0x999e65: fn_00999e65(c); return true;
    case 0x999e70: fn_00999e70(c); return true;
    case 0x999e75: fn_00999e75(c); return true;
    case 0x999e80: fn_00999e80(c); return true;
    case 0x999e85: fn_00999e85(c); return true;
    case 0x999e90: fn_00999e90(c); return true;
    case 0x999e95: fn_00999e95(c); return true;
    case 0x999ea0: fn_00999ea0(c); return true;
    case 0x999ea5: fn_00999ea5(c); return true;
    case 0x999eb0: fn_00999eb0(c); return true;
    case 0x999eb5: fn_00999eb5(c); return true;
    case 0x999ec0: fn_00999ec0(c); return true;
    case 0x999ec5: fn_00999ec5(c); return true;
    case 0x999ed0: fn_00999ed0(c); return true;
    case 0x999ed5: fn_00999ed5(c); return true;
    case 0x999ee0: fn_00999ee0(c); return true;
    case 0x999ef0: fn_00999ef0(c); return true;
    case 0x999f04: fn_00999f04(c); return true;
    case 0x999f0e: fn_00999f0e(c); return true;
    case 0x999f10: fn_00999f10(c); return true;
    case 0x999f24: fn_00999f24(c); return true;
    case 0x999f2e: fn_00999f2e(c); return true;
    case 0x999f30: fn_00999f30(c); return true;
    case 0x999f44: fn_00999f44(c); return true;
    case 0x999f4e: fn_00999f4e(c); return true;
    case 0x999f50: fn_00999f50(c); return true;
    case 0x999f64: fn_00999f64(c); return true;
    case 0x999f6e: fn_00999f6e(c); return true;
    case 0x999f70: fn_00999f70(c); return true;
    case 0x999f84: fn_00999f84(c); return true;
    case 0x999f8e: fn_00999f8e(c); return true;
    case 0x999f90: fn_00999f90(c); return true;
    case 0x999fa4: fn_00999fa4(c); return true;
    case 0x999fae: fn_00999fae(c); return true;
    case 0x999fb0: fn_00999fb0(c); return true;
    case 0x999fc4: fn_00999fc4(c); return true;
    case 0x999fce: fn_00999fce(c); return true;
    case 0x999fd0: fn_00999fd0(c); return true;
    case 0x999fe4: fn_00999fe4(c); return true;
    case 0x999fee: fn_00999fee(c); return true;
    case 0x999ff0: fn_00999ff0(c); return true;
    case 0x99a004: fn_0099a004(c); return true;
    case 0x99a00e: fn_0099a00e(c); return true;
    case 0x99a010: fn_0099a010(c); return true;
    case 0x99a024: fn_0099a024(c); return true;
    case 0x99a02e: fn_0099a02e(c); return true;
    case 0x99a030: fn_0099a030(c); return true;
    case 0x99a044: fn_0099a044(c); return true;
    case 0x99a04e: fn_0099a04e(c); return true;
    case 0x99a050: fn_0099a050(c); return true;
    case 0x99a064: fn_0099a064(c); return true;
    case 0x99a06e: fn_0099a06e(c); return true;
    case 0x99a070: fn_0099a070(c); return true;
    case 0x99a084: fn_0099a084(c); return true;
    case 0x99a08e: fn_0099a08e(c); return true;
    case 0x99a090: fn_0099a090(c); return true;
    case 0x99a0a4: fn_0099a0a4(c); return true;
    case 0x99a0ae: fn_0099a0ae(c); return true;
    case 0x99a0b0: fn_0099a0b0(c); return true;
    case 0x99a0c4: fn_0099a0c4(c); return true;
    case 0x99a0ce: fn_0099a0ce(c); return true;
    case 0x99a0d0: fn_0099a0d0(c); return true;
    case 0x99a0e4: fn_0099a0e4(c); return true;
    case 0x99a0ee: fn_0099a0ee(c); return true;
    case 0x99a0f0: fn_0099a0f0(c); return true;
    case 0x99a104: fn_0099a104(c); return true;
    case 0x99a10e: fn_0099a10e(c); return true;
    case 0x99a110: fn_0099a110(c); return true;
    case 0x99a124: fn_0099a124(c); return true;
    case 0x99a12e: fn_0099a12e(c); return true;
    case 0x99a130: fn_0099a130(c); return true;
    case 0x99a144: fn_0099a144(c); return true;
    case 0x99a14e: fn_0099a14e(c); return true;
    case 0x99a150: fn_0099a150(c); return true;
    case 0x99a164: fn_0099a164(c); return true;
    case 0x99a16e: fn_0099a16e(c); return true;
    case 0x99a170: fn_0099a170(c); return true;
    case 0x99a184: fn_0099a184(c); return true;
    case 0x99a18e: fn_0099a18e(c); return true;
    case 0x99a190: fn_0099a190(c); return true;
    case 0x99a1a4: fn_0099a1a4(c); return true;
    case 0x99a1ae: fn_0099a1ae(c); return true;
    case 0x99a1b0: fn_0099a1b0(c); return true;
    case 0x99a1c4: fn_0099a1c4(c); return true;
    case 0x99a1ce: fn_0099a1ce(c); return true;
    case 0x99a1d0: fn_0099a1d0(c); return true;
    case 0x99a1e4: fn_0099a1e4(c); return true;
    case 0x99a1ee: fn_0099a1ee(c); return true;
    case 0x99a1f0: fn_0099a1f0(c); return true;
    case 0x99a204: fn_0099a204(c); return true;
    case 0x99a20e: fn_0099a20e(c); return true;
    case 0x99a210: fn_0099a210(c); return true;
    case 0x99a224: fn_0099a224(c); return true;
    case 0x99a22e: fn_0099a22e(c); return true;
    case 0x99a230: fn_0099a230(c); return true;
    case 0x99a244: fn_0099a244(c); return true;
    case 0x99a24e: fn_0099a24e(c); return true;
    case 0x99a250: fn_0099a250(c); return true;
    case 0x99a264: fn_0099a264(c); return true;
    case 0x99a26e: fn_0099a26e(c); return true;
    case 0x99a270: fn_0099a270(c); return true;
    case 0x99a284: fn_0099a284(c); return true;
    case 0x99a28e: fn_0099a28e(c); return true;
    case 0x99a290: fn_0099a290(c); return true;
    case 0x99a2a4: fn_0099a2a4(c); return true;
    case 0x99a2ae: fn_0099a2ae(c); return true;
    case 0x99a2b0: fn_0099a2b0(c); return true;
    case 0x99a2c4: fn_0099a2c4(c); return true;
    case 0x99a2ce: fn_0099a2ce(c); return true;
    case 0x99a2d0: fn_0099a2d0(c); return true;
    case 0x99a2e4: fn_0099a2e4(c); return true;
    case 0x99a2ee: fn_0099a2ee(c); return true;
    case 0x99a2f0: fn_0099a2f0(c); return true;
    case 0x99a304: fn_0099a304(c); return true;
    case 0x99a30e: fn_0099a30e(c); return true;
    case 0x99a310: fn_0099a310(c); return true;
    case 0x99a324: fn_0099a324(c); return true;
    case 0x99a32e: fn_0099a32e(c); return true;
    case 0x99a330: fn_0099a330(c); return true;
    case 0x99a341: fn_0099a341(c); return true;
    case 0x99a34b: fn_0099a34b(c); return true;
    case 0x99a350: fn_0099a350(c); return true;
    case 0x99a361: fn_0099a361(c); return true;
    case 0x99a36b: fn_0099a36b(c); return true;
    case 0x99a370: fn_0099a370(c); return true;
    case 0x99a381: fn_0099a381(c); return true;
    case 0x99a38b: fn_0099a38b(c); return true;
    case 0x99a390: fn_0099a390(c); return true;
    case 0x99a3a1: fn_0099a3a1(c); return true;
    case 0x99a3ab: fn_0099a3ab(c); return true;
    case 0x99a3b0: fn_0099a3b0(c); return true;
    case 0x99a3c1: fn_0099a3c1(c); return true;
    case 0x99a3cb: fn_0099a3cb(c); return true;
    case 0x99a3d0: fn_0099a3d0(c); return true;
    case 0x99a3e4: fn_0099a3e4(c); return true;
    case 0x99a3ee: fn_0099a3ee(c); return true;
    case 0x99a3f0: fn_0099a3f0(c); return true;
    case 0x99a404: fn_0099a404(c); return true;
    case 0x99a40e: fn_0099a40e(c); return true;
    case 0x99a410: fn_0099a410(c); return true;
    case 0x99a424: fn_0099a424(c); return true;
    case 0x99a42e: fn_0099a42e(c); return true;
    case 0x99a430: fn_0099a430(c); return true;
    case 0x99a444: fn_0099a444(c); return true;
    case 0x99a44e: fn_0099a44e(c); return true;
    case 0x99a450: fn_0099a450(c); return true;
    case 0x99a455: fn_0099a455(c); return true;
    case 0x99a460: fn_0099a460(c); return true;
    case 0x99a465: fn_0099a465(c); return true;
    case 0x99a470: fn_0099a470(c); return true;
    case 0x99a475: fn_0099a475(c); return true;
    case 0x99a480: fn_0099a480(c); return true;
    case 0x99a485: fn_0099a485(c); return true;
    case 0x99a490: fn_0099a490(c); return true;
    case 0x99a495: fn_0099a495(c); return true;
    case 0x99a4a0: fn_0099a4a0(c); return true;
    case 0x99a4a5: fn_0099a4a5(c); return true;
    case 0x99a4b0: fn_0099a4b0(c); return true;
    case 0x99a4b5: fn_0099a4b5(c); return true;
    case 0x99a4c0: fn_0099a4c0(c); return true;
    case 0x99a4c5: fn_0099a4c5(c); return true;
    case 0x99a4d0: fn_0099a4d0(c); return true;
    case 0x99a4d5: fn_0099a4d5(c); return true;
    case 0x99a4e0: fn_0099a4e0(c); return true;
    case 0x99a4e5: fn_0099a4e5(c); return true;
    case 0x99a4f0: fn_0099a4f0(c); return true;
    case 0x99a4f5: fn_0099a4f5(c); return true;
    case 0x99a500: fn_0099a500(c); return true;
    case 0x99a505: fn_0099a505(c); return true;
    case 0x99a510: fn_0099a510(c); return true;
    case 0x99a515: fn_0099a515(c); return true;
    case 0x99a520: fn_0099a520(c); return true;
    case 0x99a525: fn_0099a525(c); return true;
    case 0x99a530: fn_0099a530(c); return true;
    case 0x99a535: fn_0099a535(c); return true;
    case 0x99a540: fn_0099a540(c); return true;
    case 0x99a545: fn_0099a545(c); return true;
    case 0x99a550: fn_0099a550(c); return true;
    case 0x99a555: fn_0099a555(c); return true;
    case 0x99a560: fn_0099a560(c); return true;
    case 0x99a565: fn_0099a565(c); return true;
    case 0x99a570: fn_0099a570(c); return true;
    case 0x99a575: fn_0099a575(c); return true;
    case 0x99a580: fn_0099a580(c); return true;
    case 0x99a585: fn_0099a585(c); return true;
    case 0x99a590: fn_0099a590(c); return true;
    case 0x99a595: fn_0099a595(c); return true;
    case 0x99a5a0: fn_0099a5a0(c); return true;
    case 0x99a5b0: fn_0099a5b0(c); return true;
    case 0x99a5b5: fn_0099a5b5(c); return true;
    case 0x99a5c0: fn_0099a5c0(c); return true;
    case 0x99a5c5: fn_0099a5c5(c); return true;
    case 0x99a5d0: fn_0099a5d0(c); return true;
    case 0x99a5d5: fn_0099a5d5(c); return true;
    case 0x99a5e0: fn_0099a5e0(c); return true;
    case 0x99a5e5: fn_0099a5e5(c); return true;
    case 0x99a5f0: fn_0099a5f0(c); return true;
    case 0x99a5f5: fn_0099a5f5(c); return true;
    case 0x99a600: fn_0099a600(c); return true;
    case 0x99a605: fn_0099a605(c); return true;
    case 0x99a610: fn_0099a610(c); return true;
    case 0x99a615: fn_0099a615(c); return true;
    case 0x99a620: fn_0099a620(c); return true;
    case 0x99a625: fn_0099a625(c); return true;
    case 0x99a630: fn_0099a630(c); return true;
    case 0x99a635: fn_0099a635(c); return true;
    case 0x99a640: fn_0099a640(c); return true;
    case 0x99a645: fn_0099a645(c); return true;
    case 0x99a650: fn_0099a650(c); return true;
    case 0x99a655: fn_0099a655(c); return true;
    case 0x99a660: fn_0099a660(c); return true;
    case 0x99a665: fn_0099a665(c); return true;
    case 0x99a670: fn_0099a670(c); return true;
    case 0x99a675: fn_0099a675(c); return true;
    case 0x99a680: fn_0099a680(c); return true;
    case 0x99a685: fn_0099a685(c); return true;
    case 0x99a690: fn_0099a690(c); return true;
    case 0x99a695: fn_0099a695(c); return true;
    case 0x99a6a0: fn_0099a6a0(c); return true;
    case 0x99a6a5: fn_0099a6a5(c); return true;
    case 0x99a6b0: fn_0099a6b0(c); return true;
    case 0x99a6b5: fn_0099a6b5(c); return true;
    case 0x99a6c0: fn_0099a6c0(c); return true;
    case 0x99a6c5: fn_0099a6c5(c); return true;
    case 0x99a6d0: fn_0099a6d0(c); return true;
    case 0x99a6d5: fn_0099a6d5(c); return true;
    case 0x99a6e0: fn_0099a6e0(c); return true;
    case 0x99a6e5: fn_0099a6e5(c); return true;
    case 0x99a6f0: fn_0099a6f0(c); return true;
    case 0x99a6f5: fn_0099a6f5(c); return true;
    case 0x99a700: fn_0099a700(c); return true;
    case 0x99a710: fn_0099a710(c); return true;
    case 0x99a71a: fn_0099a71a(c); return true;
    case 0x99a724: fn_0099a724(c); return true;
    case 0x99a730: fn_0099a730(c); return true;
    case 0x99a735: fn_0099a735(c); return true;
    case 0x99a740: fn_0099a740(c); return true;
    case 0x99a745: fn_0099a745(c); return true;
    case 0x99a750: fn_0099a750(c); return true;
    case 0x99a755: fn_0099a755(c); return true;
    case 0x99a760: fn_0099a760(c); return true;
    case 0x99a765: fn_0099a765(c); return true;
    case 0x99a770: fn_0099a770(c); return true;
    case 0x99a775: fn_0099a775(c); return true;
    case 0x99a780: fn_0099a780(c); return true;
    case 0x99a785: fn_0099a785(c); return true;
    case 0x99a790: fn_0099a790(c); return true;
    case 0x99a795: fn_0099a795(c); return true;
    case 0x99a7a0: fn_0099a7a0(c); return true;
    case 0x99a7a5: fn_0099a7a5(c); return true;
    case 0x99a7b0: fn_0099a7b0(c); return true;
    case 0x99a7b5: fn_0099a7b5(c); return true;
    case 0x99a7c0: fn_0099a7c0(c); return true;
    case 0x99a7c5: fn_0099a7c5(c); return true;
    case 0x99a7d0: fn_0099a7d0(c); return true;
    case 0x99a7d5: fn_0099a7d5(c); return true;
    case 0x99a7e0: fn_0099a7e0(c); return true;
    case 0x99a7e5: fn_0099a7e5(c); return true;
    case 0x99a7f0: fn_0099a7f0(c); return true;
    case 0x99a7f5: fn_0099a7f5(c); return true;
    case 0x99a800: fn_0099a800(c); return true;
    case 0x99a805: fn_0099a805(c); return true;
    case 0x99a810: fn_0099a810(c); return true;
    case 0x99a815: fn_0099a815(c); return true;
    case 0x99a820: fn_0099a820(c); return true;
    case 0x99a825: fn_0099a825(c); return true;
    case 0x99a830: fn_0099a830(c); return true;
    case 0x99a835: fn_0099a835(c); return true;
    case 0x99a840: fn_0099a840(c); return true;
    case 0x99a845: fn_0099a845(c); return true;
    case 0x99a850: fn_0099a850(c); return true;
    case 0x99a855: fn_0099a855(c); return true;
    case 0x99a860: fn_0099a860(c); return true;
    case 0x99a865: fn_0099a865(c); return true;
    case 0x99a870: fn_0099a870(c); return true;
    case 0x99a875: fn_0099a875(c); return true;
    case 0x99a880: fn_0099a880(c); return true;
    case 0x99a890: fn_0099a890(c); return true;
    case 0x99a8a4: fn_0099a8a4(c); return true;
    case 0x99a8ae: fn_0099a8ae(c); return true;
    case 0x99a8b0: fn_0099a8b0(c); return true;
    case 0x99a8c4: fn_0099a8c4(c); return true;
    case 0x99a8ce: fn_0099a8ce(c); return true;
    case 0x99a8d0: fn_0099a8d0(c); return true;
    case 0x99a8e4: fn_0099a8e4(c); return true;
    case 0x99a8ee: fn_0099a8ee(c); return true;
    case 0x99a8f0: fn_0099a8f0(c); return true;
    case 0x99a904: fn_0099a904(c); return true;
    case 0x99a90e: fn_0099a90e(c); return true;
    case 0x99a910: fn_0099a910(c); return true;
    case 0x99a924: fn_0099a924(c); return true;
    case 0x99a92e: fn_0099a92e(c); return true;
    case 0x99a930: fn_0099a930(c); return true;
    case 0x99a944: fn_0099a944(c); return true;
    case 0x99a94e: fn_0099a94e(c); return true;
    case 0x99a950: fn_0099a950(c); return true;
    case 0x99a964: fn_0099a964(c); return true;
    case 0x99a96e: fn_0099a96e(c); return true;
    case 0x99a970: fn_0099a970(c); return true;
    case 0x99a981: fn_0099a981(c); return true;
    case 0x99a98b: fn_0099a98b(c); return true;
    case 0x99a990: fn_0099a990(c); return true;
    case 0x99a9a1: fn_0099a9a1(c); return true;
    case 0x99a9ab: fn_0099a9ab(c); return true;
    case 0x99a9b0: fn_0099a9b0(c); return true;
    case 0x99a9c1: fn_0099a9c1(c); return true;
    case 0x99a9cb: fn_0099a9cb(c); return true;
    case 0x99a9d0: fn_0099a9d0(c); return true;
    case 0x99a9e1: fn_0099a9e1(c); return true;
    case 0x99a9eb: fn_0099a9eb(c); return true;
    case 0x99a9f0: fn_0099a9f0(c); return true;
    case 0x99aa01: fn_0099aa01(c); return true;
    case 0x99aa0b: fn_0099aa0b(c); return true;
    case 0x99aa10: fn_0099aa10(c); return true;
    case 0x99aa15: fn_0099aa15(c); return true;
    case 0x99aa20: fn_0099aa20(c); return true;
    case 0x99aa25: fn_0099aa25(c); return true;
    case 0x99aa30: fn_0099aa30(c); return true;
    case 0x99aa35: fn_0099aa35(c); return true;
    case 0x99aa40: fn_0099aa40(c); return true;
    case 0x99aa45: fn_0099aa45(c); return true;
    case 0x99aa50: fn_0099aa50(c); return true;
    case 0x99aa55: fn_0099aa55(c); return true;
    case 0x99aa60: fn_0099aa60(c); return true;
    case 0x99aa65: fn_0099aa65(c); return true;
    case 0x99aa70: fn_0099aa70(c); return true;
    case 0x99aa75: fn_0099aa75(c); return true;
    case 0x99aa80: fn_0099aa80(c); return true;
    case 0x99aa85: fn_0099aa85(c); return true;
    case 0x99aa90: fn_0099aa90(c); return true;
    case 0x99aa95: fn_0099aa95(c); return true;
    case 0x99aaa0: fn_0099aaa0(c); return true;
    case 0x99aaa5: fn_0099aaa5(c); return true;
    case 0x99aab0: fn_0099aab0(c); return true;
    case 0x99aab5: fn_0099aab5(c); return true;
    case 0x99aac0: fn_0099aac0(c); return true;
    case 0x99aac5: fn_0099aac5(c); return true;
    case 0x99aad0: fn_0099aad0(c); return true;
    case 0x99aad5: fn_0099aad5(c); return true;
    case 0x99aae0: fn_0099aae0(c); return true;
    case 0x99aae5: fn_0099aae5(c); return true;
    case 0x99aaf0: fn_0099aaf0(c); return true;
    case 0x99aaf5: fn_0099aaf5(c); return true;
    case 0x99ab00: fn_0099ab00(c); return true;
    case 0x99ab05: fn_0099ab05(c); return true;
    case 0x99ab10: fn_0099ab10(c); return true;
    case 0x99ab15: fn_0099ab15(c); return true;
    case 0x99ab20: fn_0099ab20(c); return true;
    case 0x99ab25: fn_0099ab25(c); return true;
    case 0x99ab30: fn_0099ab30(c); return true;
    case 0x99ab35: fn_0099ab35(c); return true;
    case 0x99ab40: fn_0099ab40(c); return true;
    case 0x99ab45: fn_0099ab45(c); return true;
    case 0x99ab50: fn_0099ab50(c); return true;
    case 0x99ab55: fn_0099ab55(c); return true;
    case 0x99ab60: fn_0099ab60(c); return true;
    case 0x99ab70: fn_0099ab70(c); return true;
    case 0x99ab81: fn_0099ab81(c); return true;
    case 0x99ab8b: fn_0099ab8b(c); return true;
    case 0x99ab90: fn_0099ab90(c); return true;
    case 0x99aba1: fn_0099aba1(c); return true;
    case 0x99abab: fn_0099abab(c); return true;
    case 0x99abb0: fn_0099abb0(c); return true;
    case 0x99abc1: fn_0099abc1(c); return true;
    case 0x99abcb: fn_0099abcb(c); return true;
    case 0x99abd0: fn_0099abd0(c); return true;
    case 0x99abe1: fn_0099abe1(c); return true;
    case 0x99abeb: fn_0099abeb(c); return true;
    case 0x99abf0: fn_0099abf0(c); return true;
    case 0x99ac01: fn_0099ac01(c); return true;
    case 0x99ac0b: fn_0099ac0b(c); return true;
    case 0x99ac10: fn_0099ac10(c); return true;
    case 0x99ac24: fn_0099ac24(c); return true;
    case 0x99ac2e: fn_0099ac2e(c); return true;
    case 0x99ac30: fn_0099ac30(c); return true;
    case 0x99ac44: fn_0099ac44(c); return true;
    case 0x99ac4e: fn_0099ac4e(c); return true;
    case 0x99ac50: fn_0099ac50(c); return true;
    case 0x99ac61: fn_0099ac61(c); return true;
    case 0x99ac6b: fn_0099ac6b(c); return true;
    case 0x99ac70: fn_0099ac70(c); return true;
    case 0x99ac84: fn_0099ac84(c); return true;
    case 0x99ac8e: fn_0099ac8e(c); return true;
    case 0x99ac90: fn_0099ac90(c); return true;
    case 0x99ac95: fn_0099ac95(c); return true;
    case 0x99aca0: fn_0099aca0(c); return true;
    case 0x99aca5: fn_0099aca5(c); return true;
    case 0x99acb0: fn_0099acb0(c); return true;
    case 0x99acb5: fn_0099acb5(c); return true;
    case 0x99acc0: fn_0099acc0(c); return true;
    case 0x99acc5: fn_0099acc5(c); return true;
    case 0x99acd0: fn_0099acd0(c); return true;
    case 0x99acd5: fn_0099acd5(c); return true;
    case 0x99ace0: fn_0099ace0(c); return true;
    case 0x99ace5: fn_0099ace5(c); return true;
    case 0x99acf0: fn_0099acf0(c); return true;
    case 0x99acf5: fn_0099acf5(c); return true;
    case 0x99ad00: fn_0099ad00(c); return true;
    case 0x99ad05: fn_0099ad05(c); return true;
    case 0x99ad10: fn_0099ad10(c); return true;
    case 0x99ad15: fn_0099ad15(c); return true;
    case 0x99ad20: fn_0099ad20(c); return true;
    case 0x99ad25: fn_0099ad25(c); return true;
    case 0x99ad30: fn_0099ad30(c); return true;
    case 0x99ad35: fn_0099ad35(c); return true;
    case 0x99ad40: fn_0099ad40(c); return true;
    case 0x99ad45: fn_0099ad45(c); return true;
    case 0x99ad50: fn_0099ad50(c); return true;
    case 0x99ad55: fn_0099ad55(c); return true;
    case 0x99ad60: fn_0099ad60(c); return true;
    case 0x99ad65: fn_0099ad65(c); return true;
    case 0x99ad70: fn_0099ad70(c); return true;
    case 0x99ad75: fn_0099ad75(c); return true;
    case 0x99ad80: fn_0099ad80(c); return true;
    case 0x99ad85: fn_0099ad85(c); return true;
    case 0x99ad90: fn_0099ad90(c); return true;
    case 0x99ad95: fn_0099ad95(c); return true;
    case 0x99ada0: fn_0099ada0(c); return true;
    case 0x99ada5: fn_0099ada5(c); return true;
    case 0x99adb0: fn_0099adb0(c); return true;
    case 0x99adb5: fn_0099adb5(c); return true;
    case 0x99adc0: fn_0099adc0(c); return true;
    case 0x99adc5: fn_0099adc5(c); return true;
    case 0x99add0: fn_0099add0(c); return true;
    case 0x99add5: fn_0099add5(c); return true;
    case 0x99ade0: fn_0099ade0(c); return true;
    case 0x99adf0: fn_0099adf0(c); return true;
    case 0x99ae01: fn_0099ae01(c); return true;
    case 0x99ae0b: fn_0099ae0b(c); return true;
    case 0x99ae10: fn_0099ae10(c); return true;
    case 0x99ae21: fn_0099ae21(c); return true;
    case 0x99ae2b: fn_0099ae2b(c); return true;
    case 0x99ae30: fn_0099ae30(c); return true;
    case 0x99ae41: fn_0099ae41(c); return true;
    case 0x99ae4b: fn_0099ae4b(c); return true;
    case 0x99ae50: fn_0099ae50(c); return true;
    case 0x99ae61: fn_0099ae61(c); return true;
    case 0x99ae6b: fn_0099ae6b(c); return true;
    case 0x99ae70: fn_0099ae70(c); return true;
    case 0x99ae81: fn_0099ae81(c); return true;
    case 0x99ae8b: fn_0099ae8b(c); return true;
    case 0x99ae90: fn_0099ae90(c); return true;
    case 0x99aea4: fn_0099aea4(c); return true;
    case 0x99aeae: fn_0099aeae(c); return true;
    case 0x99aeb0: fn_0099aeb0(c); return true;
    case 0x99aec1: fn_0099aec1(c); return true;
    case 0x99aecb: fn_0099aecb(c); return true;
    case 0x99aed0: fn_0099aed0(c); return true;
    case 0x99aee1: fn_0099aee1(c); return true;
    case 0x99aeeb: fn_0099aeeb(c); return true;
    case 0x99aef0: fn_0099aef0(c); return true;
    case 0x99af04: fn_0099af04(c); return true;
    case 0x99af0e: fn_0099af0e(c); return true;
    case 0x99af10: fn_0099af10(c); return true;
    case 0x99af24: fn_0099af24(c); return true;
    case 0x99af2e: fn_0099af2e(c); return true;
    case 0x99af30: fn_0099af30(c); return true;
    case 0x99af44: fn_0099af44(c); return true;
    case 0x99af4e: fn_0099af4e(c); return true;
    case 0x99af50: fn_0099af50(c); return true;
    case 0x99af64: fn_0099af64(c); return true;
    case 0x99af6e: fn_0099af6e(c); return true;
    case 0x99af70: fn_0099af70(c); return true;
    case 0x99af84: fn_0099af84(c); return true;
    case 0x99af8e: fn_0099af8e(c); return true;
    case 0x99af90: fn_0099af90(c); return true;
    case 0x99afa1: fn_0099afa1(c); return true;
    case 0x99afab: fn_0099afab(c); return true;
    case 0x99afb0: fn_0099afb0(c); return true;
    case 0x99afb5: fn_0099afb5(c); return true;
    case 0x99afc0: fn_0099afc0(c); return true;
    case 0x99afc5: fn_0099afc5(c); return true;
    case 0x99afd0: fn_0099afd0(c); return true;
    case 0x99afd5: fn_0099afd5(c); return true;
    case 0x99afe0: fn_0099afe0(c); return true;
    case 0x99afe5: fn_0099afe5(c); return true;
    case 0x99aff0: fn_0099aff0(c); return true;
    case 0x99aff5: fn_0099aff5(c); return true;
    case 0x99b000: fn_0099b000(c); return true;
    case 0x99b005: fn_0099b005(c); return true;
    case 0x99b010: fn_0099b010(c); return true;
    case 0x99b015: fn_0099b015(c); return true;
    case 0x99b020: fn_0099b020(c); return true;
    case 0x99b025: fn_0099b025(c); return true;
    case 0x99b030: fn_0099b030(c); return true;
    case 0x99b035: fn_0099b035(c); return true;
    case 0x99b040: fn_0099b040(c); return true;
    case 0x99b045: fn_0099b045(c); return true;
    case 0x99b050: fn_0099b050(c); return true;
    case 0x99b055: fn_0099b055(c); return true;
    case 0x99b060: fn_0099b060(c); return true;
    case 0x99b065: fn_0099b065(c); return true;
    case 0x99b070: fn_0099b070(c); return true;
    case 0x99b075: fn_0099b075(c); return true;
    case 0x99b080: fn_0099b080(c); return true;
    case 0x99b085: fn_0099b085(c); return true;
    case 0x99b090: fn_0099b090(c); return true;
    case 0x99b095: fn_0099b095(c); return true;
    case 0x99b0a0: fn_0099b0a0(c); return true;
    case 0x99b0a5: fn_0099b0a5(c); return true;
    case 0x99b0b0: fn_0099b0b0(c); return true;
    case 0x99b0b5: fn_0099b0b5(c); return true;
    case 0x99b0c0: fn_0099b0c0(c); return true;
    case 0x99b0c5: fn_0099b0c5(c); return true;
    case 0x99b0d0: fn_0099b0d0(c); return true;
    case 0x99b0d5: fn_0099b0d5(c); return true;
    case 0x99b0e0: fn_0099b0e0(c); return true;
    case 0x99b0e5: fn_0099b0e5(c); return true;
    case 0x99b0f0: fn_0099b0f0(c); return true;
    case 0x99b0f5: fn_0099b0f5(c); return true;
    case 0x99b100: fn_0099b100(c); return true;
    case 0x99b110: fn_0099b110(c); return true;
    case 0x99b120: fn_0099b120(c); return true;
    case 0x99b131: fn_0099b131(c); return true;
    case 0x99b13b: fn_0099b13b(c); return true;
    case 0x99b140: fn_0099b140(c); return true;
    case 0x99b151: fn_0099b151(c); return true;
    case 0x99b15b: fn_0099b15b(c); return true;
    case 0x99b160: fn_0099b160(c); return true;
    case 0x99b171: fn_0099b171(c); return true;
    case 0x99b17b: fn_0099b17b(c); return true;
    case 0x99b180: fn_0099b180(c); return true;
    case 0x99b19c: fn_0099b19c(c); return true;
    case 0x99b1a6: fn_0099b1a6(c); return true;
    case 0x99b1b0: fn_0099b1b0(c); return true;
    case 0x99b1c4: fn_0099b1c4(c); return true;
    case 0x99b1ce: fn_0099b1ce(c); return true;
    case 0x99b1d0: fn_0099b1d0(c); return true;
    case 0x99b1e4: fn_0099b1e4(c); return true;
    case 0x99b1ee: fn_0099b1ee(c); return true;
    case 0x99b1f0: fn_0099b1f0(c); return true;
    case 0x99b204: fn_0099b204(c); return true;
    case 0x99b20e: fn_0099b20e(c); return true;
    case 0x99b210: fn_0099b210(c); return true;
    case 0x99b224: fn_0099b224(c); return true;
    case 0x99b22e: fn_0099b22e(c); return true;
    case 0x99b230: fn_0099b230(c); return true;
    case 0x99b241: fn_0099b241(c); return true;
    case 0x99b24b: fn_0099b24b(c); return true;
    case 0x99b250: fn_0099b250(c); return true;
    case 0x99b261: fn_0099b261(c); return true;
    case 0x99b26b: fn_0099b26b(c); return true;
    case 0x99b270: fn_0099b270(c); return true;
    case 0x99b284: fn_0099b284(c); return true;
    case 0x99b28e: fn_0099b28e(c); return true;
    case 0x99b290: fn_0099b290(c); return true;
    case 0x99b2a1: fn_0099b2a1(c); return true;
    case 0x99b2ab: fn_0099b2ab(c); return true;
    case 0x99b2b0: fn_0099b2b0(c); return true;
    case 0x99b2c1: fn_0099b2c1(c); return true;
    case 0x99b2cb: fn_0099b2cb(c); return true;
    case 0x99b2d0: fn_0099b2d0(c); return true;
    case 0x99b2e1: fn_0099b2e1(c); return true;
    case 0x99b2eb: fn_0099b2eb(c); return true;
    case 0x99b2f0: fn_0099b2f0(c); return true;
    case 0x99b304: fn_0099b304(c); return true;
    case 0x99b30e: fn_0099b30e(c); return true;
    case 0x99b310: fn_0099b310(c); return true;
    case 0x99b324: fn_0099b324(c); return true;
    case 0x99b32e: fn_0099b32e(c); return true;
    case 0x99b330: fn_0099b330(c); return true;
    case 0x99b344: fn_0099b344(c); return true;
    case 0x99b34e: fn_0099b34e(c); return true;
    case 0x99b350: fn_0099b350(c); return true;
    case 0x99b361: fn_0099b361(c); return true;
    case 0x99b36b: fn_0099b36b(c); return true;
    case 0x99b370: fn_0099b370(c); return true;
    case 0x99b381: fn_0099b381(c); return true;
    case 0x99b38b: fn_0099b38b(c); return true;
    case 0x99b390: fn_0099b390(c); return true;
    case 0x99b3a1: fn_0099b3a1(c); return true;
    case 0x99b3ab: fn_0099b3ab(c); return true;
    case 0x99b3b0: fn_0099b3b0(c); return true;
    case 0x99b3c1: fn_0099b3c1(c); return true;
    case 0x99b3cb: fn_0099b3cb(c); return true;
    case 0x99b3d0: fn_0099b3d0(c); return true;
    case 0x99b3e1: fn_0099b3e1(c); return true;
    case 0x99b3eb: fn_0099b3eb(c); return true;
    case 0x99b3f0: fn_0099b3f0(c); return true;
    case 0x99b404: fn_0099b404(c); return true;
    case 0x99b40e: fn_0099b40e(c); return true;
    case 0x99b410: fn_0099b410(c); return true;
    case 0x99b424: fn_0099b424(c); return true;
    case 0x99b42e: fn_0099b42e(c); return true;
    case 0x99b430: fn_0099b430(c); return true;
    case 0x99b435: fn_0099b435(c); return true;
    case 0x99b440: fn_0099b440(c); return true;
    case 0x99b445: fn_0099b445(c); return true;
    case 0x99b450: fn_0099b450(c); return true;
    case 0x99b455: fn_0099b455(c); return true;
    case 0x99b460: fn_0099b460(c); return true;
    case 0x99b465: fn_0099b465(c); return true;
    case 0x99b470: fn_0099b470(c); return true;
    case 0x99b475: fn_0099b475(c); return true;
    case 0x99b480: fn_0099b480(c); return true;
    case 0x99b485: fn_0099b485(c); return true;
    case 0x99b490: fn_0099b490(c); return true;
    case 0x99b495: fn_0099b495(c); return true;
    case 0x99b4a0: fn_0099b4a0(c); return true;
    case 0x99b4a5: fn_0099b4a5(c); return true;
    case 0x99b4b0: fn_0099b4b0(c); return true;
    case 0x99b4b5: fn_0099b4b5(c); return true;
    case 0x99b4c0: fn_0099b4c0(c); return true;
    case 0x99b4c5: fn_0099b4c5(c); return true;
    case 0x99b4d0: fn_0099b4d0(c); return true;
    case 0x99b4d5: fn_0099b4d5(c); return true;
    case 0x99b4e0: fn_0099b4e0(c); return true;
    case 0x99b4e5: fn_0099b4e5(c); return true;
    case 0x99b4f0: fn_0099b4f0(c); return true;
    case 0x99b4f5: fn_0099b4f5(c); return true;
    case 0x99b500: fn_0099b500(c); return true;
    case 0x99b505: fn_0099b505(c); return true;
    case 0x99b510: fn_0099b510(c); return true;
    case 0x99b515: fn_0099b515(c); return true;
    case 0x99b520: fn_0099b520(c); return true;
    case 0x99b525: fn_0099b525(c); return true;
    case 0x99b530: fn_0099b530(c); return true;
    case 0x99b535: fn_0099b535(c); return true;
    case 0x99b540: fn_0099b540(c); return true;
    case 0x99b545: fn_0099b545(c); return true;
    case 0x99b550: fn_0099b550(c); return true;
    case 0x99b555: fn_0099b555(c); return true;
    case 0x99b560: fn_0099b560(c); return true;
    case 0x99b565: fn_0099b565(c); return true;
    case 0x99b570: fn_0099b570(c); return true;
    case 0x99b575: fn_0099b575(c); return true;
    case 0x99b580: fn_0099b580(c); return true;
    case 0x99b590: fn_0099b590(c); return true;
    case 0x99b5a1: fn_0099b5a1(c); return true;
    case 0x99b5ab: fn_0099b5ab(c); return true;
    case 0x99b5b0: fn_0099b5b0(c); return true;
    case 0x99b5c4: fn_0099b5c4(c); return true;
    case 0x99b5ce: fn_0099b5ce(c); return true;
    case 0x99b5d0: fn_0099b5d0(c); return true;
    case 0x99b5e4: fn_0099b5e4(c); return true;
    case 0x99b5ee: fn_0099b5ee(c); return true;
    case 0x99b5f0: fn_0099b5f0(c); return true;
    case 0x99b601: fn_0099b601(c); return true;
    case 0x99b60b: fn_0099b60b(c); return true;
    case 0x99b610: fn_0099b610(c); return true;
    case 0x99b624: fn_0099b624(c); return true;
    case 0x99b62e: fn_0099b62e(c); return true;
    case 0x99b630: fn_0099b630(c); return true;
    case 0x99b644: fn_0099b644(c); return true;
    case 0x99b64e: fn_0099b64e(c); return true;
    case 0x99b650: fn_0099b650(c); return true;
    case 0x99b661: fn_0099b661(c); return true;
    case 0x99b66b: fn_0099b66b(c); return true;
    case 0x99b670: fn_0099b670(c); return true;
    case 0x99b681: fn_0099b681(c); return true;
    case 0x99b68b: fn_0099b68b(c); return true;
    case 0x99b690: fn_0099b690(c); return true;
    case 0x99b6a1: fn_0099b6a1(c); return true;
    case 0x99b6ab: fn_0099b6ab(c); return true;
    case 0x99b6b0: fn_0099b6b0(c); return true;
    case 0x99b6c1: fn_0099b6c1(c); return true;
    case 0x99b6cb: fn_0099b6cb(c); return true;
    case 0x99b6d0: fn_0099b6d0(c); return true;
    case 0x99b6e1: fn_0099b6e1(c); return true;
    case 0x99b6eb: fn_0099b6eb(c); return true;
    case 0x99b6f0: fn_0099b6f0(c); return true;
    case 0x99b701: fn_0099b701(c); return true;
    case 0x99b70b: fn_0099b70b(c); return true;
    case 0x99b710: fn_0099b710(c); return true;
    case 0x99b721: fn_0099b721(c); return true;
    case 0x99b72b: fn_0099b72b(c); return true;
    case 0x99b730: fn_0099b730(c); return true;
    case 0x99b741: fn_0099b741(c); return true;
    case 0x99b74b: fn_0099b74b(c); return true;
    case 0x99b750: fn_0099b750(c); return true;
    case 0x99b761: fn_0099b761(c); return true;
    case 0x99b76b: fn_0099b76b(c); return true;
    case 0x99b770: fn_0099b770(c); return true;
    case 0x99b775: fn_0099b775(c); return true;
    case 0x99b780: fn_0099b780(c); return true;
    case 0x99b785: fn_0099b785(c); return true;
    case 0x99b790: fn_0099b790(c); return true;
    case 0x99b795: fn_0099b795(c); return true;
    case 0x99b7a0: fn_0099b7a0(c); return true;
    case 0x99b7a5: fn_0099b7a5(c); return true;
    case 0x99b7b0: fn_0099b7b0(c); return true;
    case 0x99b7b5: fn_0099b7b5(c); return true;
    case 0x99b7c0: fn_0099b7c0(c); return true;
    case 0x99b7c5: fn_0099b7c5(c); return true;
    case 0x99b7d0: fn_0099b7d0(c); return true;
    case 0x99b7d5: fn_0099b7d5(c); return true;
    case 0x99b7e0: fn_0099b7e0(c); return true;
    case 0x99b7e5: fn_0099b7e5(c); return true;
    case 0x99b7f0: fn_0099b7f0(c); return true;
    case 0x99b7f5: fn_0099b7f5(c); return true;
    case 0x99b800: fn_0099b800(c); return true;
    case 0x99b805: fn_0099b805(c); return true;
    case 0x99b810: fn_0099b810(c); return true;
    case 0x99b815: fn_0099b815(c); return true;
    case 0x99b820: fn_0099b820(c); return true;
    case 0x99b825: fn_0099b825(c); return true;
    case 0x99b830: fn_0099b830(c); return true;
    case 0x99b835: fn_0099b835(c); return true;
    case 0x99b840: fn_0099b840(c); return true;
    case 0x99b845: fn_0099b845(c); return true;
    case 0x99b850: fn_0099b850(c); return true;
    case 0x99b855: fn_0099b855(c); return true;
    case 0x99b860: fn_0099b860(c); return true;
    case 0x99b865: fn_0099b865(c); return true;
    case 0x99b870: fn_0099b870(c); return true;
    case 0x99b875: fn_0099b875(c); return true;
    case 0x99b880: fn_0099b880(c); return true;
    case 0x99b885: fn_0099b885(c); return true;
    case 0x99b890: fn_0099b890(c); return true;
    case 0x99b895: fn_0099b895(c); return true;
    case 0x99b8a0: fn_0099b8a0(c); return true;
    case 0x99b8a5: fn_0099b8a5(c); return true;
    case 0x99b8b0: fn_0099b8b0(c); return true;
    case 0x99b8b5: fn_0099b8b5(c); return true;
    case 0x99b8c0: fn_0099b8c0(c); return true;
    case 0x99b8d0: fn_0099b8d0(c); return true;
    case 0x99b8da: fn_0099b8da(c); return true;
    case 0x99b8e4: fn_0099b8e4(c); return true;
    case 0x99b8f0: fn_0099b8f0(c); return true;
    case 0x99b901: fn_0099b901(c); return true;
    case 0x99b90b: fn_0099b90b(c); return true;
    case 0x99b910: fn_0099b910(c); return true;
    case 0x99b921: fn_0099b921(c); return true;
    case 0x99b92b: fn_0099b92b(c); return true;
    case 0x99b930: fn_0099b930(c); return true;
    case 0x99b941: fn_0099b941(c); return true;
    case 0x99b94b: fn_0099b94b(c); return true;
    case 0x99b950: fn_0099b950(c); return true;
    case 0x99b964: fn_0099b964(c); return true;
    case 0x99b96e: fn_0099b96e(c); return true;
    case 0x99b970: fn_0099b970(c); return true;
    case 0x99b981: fn_0099b981(c); return true;
    case 0x99b98b: fn_0099b98b(c); return true;
    case 0x99b990: fn_0099b990(c); return true;
    case 0x99b9a1: fn_0099b9a1(c); return true;
    case 0x99b9ab: fn_0099b9ab(c); return true;
    case 0x99b9b0: fn_0099b9b0(c); return true;
    case 0x99b9b5: fn_0099b9b5(c); return true;
    case 0x99b9c0: fn_0099b9c0(c); return true;
    case 0x99b9c5: fn_0099b9c5(c); return true;
    case 0x99b9d0: fn_0099b9d0(c); return true;
    case 0x99b9d5: fn_0099b9d5(c); return true;
    case 0x99b9e0: fn_0099b9e0(c); return true;
    case 0x99b9e5: fn_0099b9e5(c); return true;
    case 0x99b9f0: fn_0099b9f0(c); return true;
    case 0x99b9f5: fn_0099b9f5(c); return true;
    case 0x99ba00: fn_0099ba00(c); return true;
    case 0x99ba05: fn_0099ba05(c); return true;
    case 0x99ba10: fn_0099ba10(c); return true;
    case 0x99ba15: fn_0099ba15(c); return true;
    case 0x99ba20: fn_0099ba20(c); return true;
    case 0x99ba25: fn_0099ba25(c); return true;
    case 0x99ba30: fn_0099ba30(c); return true;
    case 0x99ba35: fn_0099ba35(c); return true;
    case 0x99ba40: fn_0099ba40(c); return true;
    case 0x99ba45: fn_0099ba45(c); return true;
    case 0x99ba50: fn_0099ba50(c); return true;
    case 0x99ba55: fn_0099ba55(c); return true;
    case 0x99ba60: fn_0099ba60(c); return true;
    case 0x99ba65: fn_0099ba65(c); return true;
    case 0x99ba70: fn_0099ba70(c); return true;
    case 0x99ba75: fn_0099ba75(c); return true;
    case 0x99ba80: fn_0099ba80(c); return true;
    case 0x99ba85: fn_0099ba85(c); return true;
    case 0x99ba90: fn_0099ba90(c); return true;
    case 0x99ba95: fn_0099ba95(c); return true;
    case 0x99baa0: fn_0099baa0(c); return true;
    case 0x99baa5: fn_0099baa5(c); return true;
    case 0x99bab0: fn_0099bab0(c); return true;
    case 0x99bab5: fn_0099bab5(c); return true;
    case 0x99bac0: fn_0099bac0(c); return true;
    case 0x99bac5: fn_0099bac5(c); return true;
    case 0x99bad0: fn_0099bad0(c); return true;
    case 0x99bad5: fn_0099bad5(c); return true;
    case 0x99bae0: fn_0099bae0(c); return true;
    case 0x99bae5: fn_0099bae5(c); return true;
    case 0x99baf0: fn_0099baf0(c); return true;
    case 0x99baf5: fn_0099baf5(c); return true;
    case 0x99bb00: fn_0099bb00(c); return true;
    case 0x99bb10: fn_0099bb10(c); return true;
    case 0x99bb15: fn_0099bb15(c); return true;
    case 0x99bb20: fn_0099bb20(c); return true;
    case 0x99bb25: fn_0099bb25(c); return true;
    case 0x99bb30: fn_0099bb30(c); return true;
    case 0x99bb35: fn_0099bb35(c); return true;
    case 0x99bb40: fn_0099bb40(c); return true;
    case 0x99bb45: fn_0099bb45(c); return true;
    case 0x99bb50: fn_0099bb50(c); return true;
    case 0x99bb55: fn_0099bb55(c); return true;
    case 0x99bb60: fn_0099bb60(c); return true;
    case 0x99bb65: fn_0099bb65(c); return true;
    case 0x99bb70: fn_0099bb70(c); return true;
    case 0x99bb75: fn_0099bb75(c); return true;
    case 0x99bb80: fn_0099bb80(c); return true;
    case 0x99bb85: fn_0099bb85(c); return true;
    case 0x99bb90: fn_0099bb90(c); return true;
    default: return false;
    }
}
