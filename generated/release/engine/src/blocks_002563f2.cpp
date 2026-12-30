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
__attribute__((noinline)) void fn_006563f2(X86 *RECOMP_CTX c) {
    {   /* 006563f2 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6563f4u; recomp_jump(c, 0x6563fbu); return; }  /* 006563f4 JNE 0x6563fb */
    c->eip = 0x6563f4u; recomp_jump(c, 0x6563f6u); return;
}
__attribute__((noinline)) void fn_006563f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 006563f6 MOV EAX,0x9eb416 */
    c->eip = 0x6563f6u; recomp_jump(c, 0x6563fbu); return;
}
__attribute__((noinline)) void fn_006563fb(X86 *RECOMP_CTX c) {
    {   /* 006563fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xade828u);  /* 006563fc MOV EAX,dword ptr [0xade828] */
    {   /* 00656401 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00656402 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00656406 PUSH 0x9ee9d0 */
        uint32_t v_ = 0x9ee9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065640b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065640c CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656411u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x65640cu; recomp_jump(c, 0x656411u); return;
}
__attribute__((noinline)) void fn_00656411(X86 *RECOMP_CTX c) {
    {   /* 00656411 ADD ESP,0x10 */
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
    {   /* 00656414 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656415 PUSH 0xa25450 */
        uint32_t v_ = 0xa25450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0065641a LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0065641e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x656423u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x65641eu; recomp_jump(c, 0x656423u); return;
}
__attribute__((noinline)) void fn_00656423(X86 *RECOMP_CTX c) {
    {   /* 00656423 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00656424 MOV ECX,EBP */
    {   /* 00656426 CALL 0x64d2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65642bu);
        recomp_call(c, 0x64d2e0u);
    }
    c->eip = 0x656426u; recomp_jump(c, 0x65642bu); return;
}
__attribute__((noinline)) void fn_0065642b(X86 *RECOMP_CTX c) {
    c->eip = 0x65642bu; recomp_jump(c, 0x6564bau); return;  /* 0065642b JMP 0x6564ba */
}
__attribute__((noinline)) void fn_00656430(X86 *RECOMP_CTX c) {
    {   /* 00656430 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x656432u; recomp_jump(c, 0x65684au); return;  /* 00656432 JMP 0x65684a */
}
__attribute__((noinline)) void fn_00656437(X86 *RECOMP_CTX c) {
    {   /* 00656437 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656439u; recomp_jump(c, 0x656488u); return; }  /* 00656439 JNE 0x656488 */
    c->eip = 0x656439u; recomp_jump(c, 0x65643bu); return;
}
__attribute__((noinline)) void fn_0065643b(X86 *RECOMP_CTX c) {
    {   /* 0065643b CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65643du; recomp_jump(c, 0x656444u); return; }  /* 0065643d JNE 0x656444 */
    c->eip = 0x65643du; recomp_jump(c, 0x65643fu); return;
}
__attribute__((noinline)) void fn_0065643f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0065643f MOV EAX,0x9eb416 */
    c->eip = 0x65643fu; recomp_jump(c, 0x656444u); return;
}
__attribute__((noinline)) void fn_00656444(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf468u);  /* 00656444 MOV EDX,dword ptr [0xadf468] */
    {   /* 0065644a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065644b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0065644c LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00656450 PUSH 0x9ee9d0 */
        uint32_t v_ = 0x9ee9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656455 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656456 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65645bu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x656456u; recomp_jump(c, 0x65645bu); return;
}
__attribute__((noinline)) void fn_0065645b(X86 *RECOMP_CTX c) {
    {   /* 0065645b ADD ESP,0x10 */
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
    {   /* 0065645e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065645f PUSH 0xa25460 */
        uint32_t v_ = 0xa25460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00656464 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00656468 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x65646du);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x656468u; recomp_jump(c, 0x65646du); return;
}
__attribute__((noinline)) void fn_0065646d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0065646d MOV ECX,dword ptr [0xad51d4] */
    {   /* 00656473 CMP dword ptr [ECX + 0x5f4],EDI */
        uint32_t ad_ = (c->r[1] + 0x5f4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656479u; recomp_jump(c, 0x6564bau); return; }  /* 00656479 JNE 0x6564ba */
    c->eip = 0x656479u; recomp_jump(c, 0x65647bu); return;
}
__attribute__((noinline)) void fn_0065647b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 0065647b MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 0065647e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065647f MOV ECX,EBP */
    {   /* 00656481 CALL 0x64d2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656486u);
        recomp_call(c, 0x64d2e0u);
    }
    c->eip = 0x656481u; recomp_jump(c, 0x656486u); return;
}
__attribute__((noinline)) void fn_00656486(X86 *RECOMP_CTX c) {
    c->eip = 0x656486u; recomp_jump(c, 0x6564bau); return;  /* 00656486 JMP 0x6564ba */
}
__attribute__((noinline)) void fn_00656488(X86 *RECOMP_CTX c) {
    {   /* 00656488 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65648au; recomp_jump(c, 0x656491u); return; }  /* 0065648a JNE 0x656491 */
    c->eip = 0x65648au; recomp_jump(c, 0x65648cu); return;
}
__attribute__((noinline)) void fn_0065648c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0065648c MOV EAX,0x9eb416 */
    c->eip = 0x65648cu; recomp_jump(c, 0x656491u); return;
}
__attribute__((noinline)) void fn_00656491(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf420u);  /* 00656491 MOV EDX,dword ptr [0xadf420] */
    {   /* 00656497 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656498 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00656499 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0065649d PUSH 0x9ee9d0 */
        uint32_t v_ = 0x9ee9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006564a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006564a3 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6564a8u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x6564a3u; recomp_jump(c, 0x6564a8u); return;
}
__attribute__((noinline)) void fn_006564a8(X86 *RECOMP_CTX c) {
    {   /* 006564a8 ADD ESP,0x10 */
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
    {   /* 006564ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006564ac PUSH 0xa25450 */
        uint32_t v_ = 0xa25450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 006564b1 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 006564b5 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6564bau);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x6564b5u; recomp_jump(c, 0x6564bau); return;
}
__attribute__((noinline)) void fn_006564ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 006564ba MOV EAX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 006564bd MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 006564c0 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6564c2u; recomp_jump(c, 0x6564c9u); return; }  /* 006564c2 JNE 0x6564c9 */
    c->eip = 0x6564c2u; recomp_jump(c, 0x6564c4u); return;
}
__attribute__((noinline)) void fn_006564c4(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 006564c4 MOV EAX,0x9eb416 */
    c->eip = 0x6564c4u; recomp_jump(c, 0x6564c9u); return;
}
__attribute__((noinline)) void fn_006564c9(X86 *RECOMP_CTX c) {
    {   /* 006564c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 006564ca LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 006564ce PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006564d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006564d4 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x6564d9u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x6564d4u; recomp_jump(c, 0x6564d9u); return;
}
__attribute__((noinline)) void fn_006564d9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 006564d9 MOV AL,byte ptr [ESP + 0x40] */
    {   /* 006564dd ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 006564e0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x138u), (uint8_t)(0x0u));  /* 006564e2 MOV byte ptr [ESP + 0x138],0x0 */
    if (c->eflags_zf) { c->eip = 0x6564eau; recomp_jump(c, 0x65650bu); return; }  /* 006564ea JE 0x65650b */
    c->eip = 0x6564eau; recomp_jump(c, 0x6564ecu); return;
}
__attribute__((noinline)) void fn_006564ec(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x34u);  /* 006564ec LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 006564f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006564f1 PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x140u);  /* 006564f6 LEA EAX,dword ptr [ESP + 0x140] */
    {   /* 006564fd PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656502 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656503 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x656508u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x656503u; recomp_jump(c, 0x656508u); return;
}
__attribute__((noinline)) void fn_00656508(X86 *RECOMP_CTX c) {
    {   /* 00656508 ADD ESP,0x10 */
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
    c->eip = 0x656508u; recomp_jump(c, 0x65650bu); return;
}
__attribute__((noinline)) void fn_0065650b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0065650b MOV EDI,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0065650f MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 00656513 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x13cu);  /* 00656514 LEA ECX,dword ptr [ESP + 0x13c] */
    {   /* 0065651b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065651c PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656521 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656522 CALL 0x56e2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656527u);
        recomp_call(c, 0x56e2a0u);
    }
    c->eip = 0x656522u; recomp_jump(c, 0x656527u); return;
}
__attribute__((noinline)) void fn_00656527(X86 *RECOMP_CTX c) {
    {   /* 00656527 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656528 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65652du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x656528u; recomp_jump(c, 0x65652du); return;
}
__attribute__((noinline)) void fn_0065652d(X86 *RECOMP_CTX c) {
    {   /* 0065652d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x260u), (uint32_t)(0xffffffffu));  /* 0065652e MOV dword ptr [ESP + 0x260],0xffffffff */
    {   /* 00656539 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65653eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x656539u; recomp_jump(c, 0x65653eu); return;
}
__attribute__((noinline)) void fn_0065653e(X86 *RECOMP_CTX c) {
    {   /* 0065653e ADD ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    {   /* 00656541 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x656541u; recomp_jump(c, 0x656543u); return;
}
__attribute__((noinline)) void fn_00656543(X86 *RECOMP_CTX c) {
    {   /* 00656543 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656544 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656549 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x65654eu);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x656549u; recomp_jump(c, 0x65654eu); return;
}
__attribute__((noinline)) void fn_0065654e(X86 *RECOMP_CTX c) {
    {   /* 0065654e ADD ESP,0x8 */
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
    {   /* 00656551 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656553u; recomp_jump(c, 0x65657bu); return; }  /* 00656553 JE 0x65657b */
    c->eip = 0x656553u; recomp_jump(c, 0x656555u); return;
}
__attribute__((noinline)) void fn_00656555(X86 *RECOMP_CTX c) {
    {   /* 00656555 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656556 CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x65655bu);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x656556u; recomp_jump(c, 0x65655bu); return;
}
__attribute__((noinline)) void fn_0065655b(X86 *RECOMP_CTX c) {
    {   /* 0065655b ADD ESP,0x4 */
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
    {   /* 0065655e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656560u; recomp_jump(c, 0x656848u); return; }  /* 00656560 JNE 0x656848 */
    c->eip = 0x656560u; recomp_jump(c, 0x656566u); return;
}
__attribute__((noinline)) void fn_00656566(X86 *RECOMP_CTX c) {
    {   /* 00656566 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065656b CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x656570u);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x65656bu; recomp_jump(c, 0x656570u); return;
}
__attribute__((noinline)) void fn_00656570(X86 *RECOMP_CTX c) {
    {   /* 00656570 ADD ESP,0x4 */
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
    {   /* 00656573 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656575u; recomp_jump(c, 0x656848u); return; }  /* 00656575 JNE 0x656848 */
    c->eip = 0x656575u; recomp_jump(c, 0x65657bu); return;
}
__attribute__((noinline)) void fn_0065657b(X86 *RECOMP_CTX c) {
    {   /* 0065657b TEST byte ptr [ESI],0x1 */
        uint32_t r_ = (rd8(c->r[6]) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65657eu; recomp_jump(c, 0x656588u); return; }  /* 0065657e JNE 0x656588 */
    c->eip = 0x65657eu; recomp_jump(c, 0x656580u); return;
}
__attribute__((noinline)) void fn_00656580(X86 *RECOMP_CTX c) {
    {   /* 00656580 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656582u; recomp_jump(c, 0x656588u); return; }  /* 00656582 JNE 0x656588 */
    c->eip = 0x656582u; recomp_jump(c, 0x656584u); return;
}
__attribute__((noinline)) void fn_00656584(X86 *RECOMP_CTX c) {
    {   /* 00656584 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x656586u; recomp_jump(c, 0x65658au); return;  /* 00656586 JMP 0x65658a */
}
__attribute__((noinline)) void fn_00656588(X86 *RECOMP_CTX c) {
    {   /* 00656588 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x656588u; recomp_jump(c, 0x65658au); return;
}
__attribute__((noinline)) void fn_0065658a(X86 *RECOMP_CTX c) {
    {   /* 0065658a CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x65658fu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x65658au; recomp_jump(c, 0x65658fu); return;
}
__attribute__((noinline)) void fn_0065658f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 0065658f MOV EAX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 00656592 MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 00656595 ADD ESP,0x4 */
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
    {   /* 00656598 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65659au; recomp_jump(c, 0x6565a1u); return; }  /* 0065659a JNE 0x6565a1 */
    c->eip = 0x65659au; recomp_jump(c, 0x65659cu); return;
}
__attribute__((noinline)) void fn_0065659c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0065659c MOV EAX,0x9eb416 */
    c->eip = 0x65659cu; recomp_jump(c, 0x6565a1u); return;
}
__attribute__((noinline)) void fn_006565a1(X86 *RECOMP_CTX c) {
    {   /* 006565a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x13cu);  /* 006565a2 LEA EDX,dword ptr [ESP + 0x13c] */
    {   /* 006565a9 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006565ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006565af CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x6565b4u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x6565afu; recomp_jump(c, 0x6565b4u); return;
}
__attribute__((noinline)) void fn_006565b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x144u))) & 0xffu);  /* 006565b4 MOV AL,byte ptr [ESP + 0x144] */
    {   /* 006565bb ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 006565be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x0u));  /* 006565c0 MOV byte ptr [ESP + 0x34],0x0 */
    if (c->eflags_zf) { c->eip = 0x6565c5u; recomp_jump(c, 0x6565e6u); return; }  /* 006565c5 JE 0x6565e6 */
    c->eip = 0x6565c5u; recomp_jump(c, 0x6565c7u); return;
}
__attribute__((noinline)) void fn_006565c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x138u);  /* 006565c7 LEA EAX,dword ptr [ESP + 0x138] */
    {   /* 006565ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006565cf PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 006565d4 LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 006565d8 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006565dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006565de CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x6565e3u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x6565deu; recomp_jump(c, 0x6565e3u); return;
}
__attribute__((noinline)) void fn_006565e3(X86 *RECOMP_CTX c) {
    {   /* 006565e3 ADD ESP,0x10 */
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
    c->eip = 0x6565e3u; recomp_jump(c, 0x6565e6u); return;
}
__attribute__((noinline)) void fn_006565e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 006565e6 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x3cu))) & 0xffu);  /* 006565e9 MOV AL,byte ptr [ECX + 0x3c] */
    c->r[2] = rd32(0xad51d4u);  /* 006565ec MOV EDX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[2] + 0x5f4u));  /* 006565f2 MOV EDX,dword ptr [EDX + 0x5f4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x1u)) & 0xffu);  /* 006565f8 SHR AL,0x1 */
    {   /* 006565fa AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006565fc CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6565feu; recomp_jump(c, 0x65670fu); return; }  /* 006565fe JE 0x65670f */
    c->eip = 0x6565feu; recomp_jump(c, 0x656604u); return;
}
__attribute__((noinline)) void fn_00656604(X86 *RECOMP_CTX c) {
    {   /* 00656604 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656606u; recomp_jump(c, 0x656707u); return; }  /* 00656606 JE 0x656707 */
    c->eip = 0x656606u; recomp_jump(c, 0x65660cu); return;
}
__attribute__((noinline)) void fn_0065660c(X86 *RECOMP_CTX c) {
    {   /* 0065660c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65660eu; recomp_jump(c, 0x656707u); return; }  /* 0065660e JNE 0x656707 */
    c->eip = 0x65660eu; recomp_jump(c, 0x656614u); return;
}
__attribute__((noinline)) void fn_00656614(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 00656614 MOV dword ptr [ESP + 0x24],EDI */
    wr16((c->r[4] + 0x28u), (uint16_t)((uint16_t)c->r[7]));  /* 00656618 MOV word ptr [ESP + 0x28],DI */
    wr16((c->r[4] + 0x2au), (uint16_t)((uint16_t)c->r[7]));  /* 0065661d MOV word ptr [ESP + 0x2a],DI */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 00656622 MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 00656625 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 00656626 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0065662a PUSH 0x9fc3b4 */
        uint32_t v_ = 0x9fc3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065662f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x254u), (uint32_t)(0x2u));  /* 00656630 MOV dword ptr [ESP + 0x254],0x2 */
    {   /* 0065663b CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656640u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x65663bu; recomp_jump(c, 0x656640u); return;
}
__attribute__((noinline)) void fn_00656640(X86 *RECOMP_CTX c) {
    {   /* 00656640 ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 00656643 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656645u; recomp_jump(c, 0x656653u); return; }  /* 00656645 JE 0x656653 */
    c->eip = 0x656645u; recomp_jump(c, 0x656647u); return;
}
__attribute__((noinline)) void fn_00656647(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf420u);  /* 00656647 MOV ECX,dword ptr [0xadf420] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0065664d MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x656651u; recomp_jump(c, 0x65665du); return;  /* 00656651 JMP 0x65665d */
}
__attribute__((noinline)) void fn_00656653(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf468u);  /* 00656653 MOV EDX,dword ptr [0xadf468] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00656659 MOV dword ptr [ESP + 0x14],EDX */
    c->eip = 0x656659u; recomp_jump(c, 0x65665du); return;
}
__attribute__((noinline)) void fn_0065665d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 0065665d MOV ECX,dword ptr [ESI + 0x64] */
    c->r[0] = (c->r[4] + 0x2cu);  /* 00656660 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 00656664 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656665 CALL 0x476190 */
        c->r[4] -= 4; wr32(c->r[4], 0x65666au);
        recomp_call(c, 0x476190u);
    }
    c->eip = 0x656665u; recomp_jump(c, 0x65666au); return;
}
__attribute__((noinline)) void fn_0065666a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0065666a MOV ECX,dword ptr [ESI + 0x68] */
    c->r[3] = rd32(c->r[0]);  /* 0065666d MOV EBX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 0065666f MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 00656672 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xade9e8u);  /* 00656674 MOV EDX,dword ptr [0xade9e8] */
    c->r[5] = rd32(0xadf610u);  /* 0065667a MOV EBP,dword ptr [0xadf610] */
    wr8((c->r[4] + 0x248u), (uint8_t)(0x3u));  /* 00656680 MOV byte ptr [ESP + 0x248],0x3 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00656688 MOV dword ptr [ESP + 0x1c],EAX */
    if (!c->eflags_zf) { c->eip = 0x65668cu; recomp_jump(c, 0x656696u); return; }  /* 0065668c JNE 0x656696 */
    c->eip = 0x65668cu; recomp_jump(c, 0x65668eu); return;
}
__attribute__((noinline)) void fn_0065668e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x9eb416u));  /* 0065668e MOV dword ptr [ESP + 0x1c],0x9eb416 */
    c->eip = 0x65668eu; recomp_jump(c, 0x656696u); return;
}
__attribute__((noinline)) void fn_00656696(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x68u));  /* 00656696 MOV EDI,dword ptr [ESI + 0x68] */
    {   /* 00656699 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065669b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065669c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065669e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566a2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566a3 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x50u);  /* 006566a5 LEA EDX,dword ptr [ESP + 0x50] */
    {   /* 006566a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566aa PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566ac PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006566ad MOV ECX,ESI */
    {   /* 006566af CALL 0x51ff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6566b4u);
        recomp_call(c, 0x51ff70u);
    }
    c->eip = 0x6566afu; recomp_jump(c, 0x6566b4u); return;
}
__attribute__((noinline)) void fn_006566b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 006566b4 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 006566b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 006566b9 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 006566bd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c3 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566cb PUSH 0x651d90 */
        uint32_t v_ = 0x651d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566d0 PUSH 0xa3071c */
        uint32_t v_ = 0xa3071cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006566d5 CALL 0x56e860 */
        c->r[4] -= 4; wr32(c->r[4], 0x6566dau);
        recomp_call(c, 0x56e860u);
    }
    c->eip = 0x6566d5u; recomp_jump(c, 0x6566dau); return;
}
__attribute__((noinline)) void fn_006566da(X86 *RECOMP_CTX c) {
    {   /* 006566da ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->r[1] = (c->r[4] + 0x2cu);  /* 006566dd LEA ECX,dword ptr [ESP + 0x2c] */
    wr8((c->r[4] + 0x248u), (uint8_t)(0x2u));  /* 006566e1 MOV byte ptr [ESP + 0x248],0x2 */
    {   /* 006566e9 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6566eeu);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x6566e9u; recomp_jump(c, 0x6566eeu); return;
}
__attribute__((noinline)) void fn_006566ee(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 006566ee LEA ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x248u), (uint32_t)(0xffffffffu));  /* 006566f2 MOV dword ptr [ESP + 0x248],0xffffffff */
    {   /* 006566fd CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656702u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x6566fdu; recomp_jump(c, 0x656702u); return;
}
__attribute__((noinline)) void fn_00656702(X86 *RECOMP_CTX c) {
    c->eip = 0x656702u; recomp_jump(c, 0x656848u); return;  /* 00656702 JMP 0x656848 */
}
__attribute__((noinline)) void fn_00656707(X86 *RECOMP_CTX c) {
    {   /* 00656707 CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656709u; recomp_jump(c, 0x6567bau); return; }  /* 00656709 JNE 0x6567ba */
    c->eip = 0x656709u; recomp_jump(c, 0x65670fu); return;
}
__attribute__((noinline)) void fn_0065670f(X86 *RECOMP_CTX c) {
    {   /* 0065670f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656711u; recomp_jump(c, 0x6567beu); return; }  /* 00656711 JNE 0x6567be */
    c->eip = 0x656711u; recomp_jump(c, 0x656717u); return;
}
__attribute__((noinline)) void fn_00656717(X86 *RECOMP_CTX c) {
    {   /* 00656717 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656719u; recomp_jump(c, 0x656727u); return; }  /* 00656719 JE 0x656727 */
    c->eip = 0x656719u; recomp_jump(c, 0x65671bu); return;
}
__attribute__((noinline)) void fn_0065671b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf420u);  /* 0065671b MOV EDX,dword ptr [0xadf420] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00656721 MOV dword ptr [ESP + 0x14],EDX */
    c->eip = 0x656725u; recomp_jump(c, 0x656730u); return;  /* 00656725 JMP 0x656730 */
}
__attribute__((noinline)) void fn_00656727(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf468u);  /* 00656727 MOV EAX,dword ptr [0xadf468] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0065672c MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x65672cu; recomp_jump(c, 0x656730u); return;
}
__attribute__((noinline)) void fn_00656730(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 00656730 MOV ECX,dword ptr [ESI + 0x64] */
    c->r[2] = (c->r[4] + 0x2cu);  /* 00656733 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 00656737 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656738 CALL 0x476190 */
        c->r[4] -= 4; wr32(c->r[4], 0x65673du);
        recomp_call(c, 0x476190u);
    }
    c->eip = 0x656738u; recomp_jump(c, 0x65673du); return;
}
__attribute__((noinline)) void fn_0065673d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0065673d MOV ECX,dword ptr [ESI + 0x68] */
    c->r[3] = rd32(c->r[0]);  /* 00656740 MOV EBX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 00656742 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 00656745 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xadf610u);  /* 00656747 MOV EDX,dword ptr [0xadf610] */
    wr32((c->r[4] + 0x248u), (uint32_t)(0x4u));  /* 0065674d MOV dword ptr [ESP + 0x248],0x4 */
    c->r[5] = c->r[0];  /* 00656758 MOV EBP,EAX */
    if (!c->eflags_zf) { c->eip = 0x65675au; recomp_jump(c, 0x656761u); return; }  /* 0065675a JNE 0x656761 */
    c->eip = 0x65675au; recomp_jump(c, 0x65675cu); return;
}
__attribute__((noinline)) void fn_0065675c(X86 *RECOMP_CTX c) {
    c->r[5] = 0x9eb416u;  /* 0065675c MOV EBP,0x9eb416 */
    c->eip = 0x65675cu; recomp_jump(c, 0x656761u); return;
}
__attribute__((noinline)) void fn_00656761(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x68u));  /* 00656761 MOV EDI,dword ptr [ESI + 0x68] */
    {   /* 00656764 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656766 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656768 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065676a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065676b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 0065676d LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 00656771 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656772 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656774 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656775 MOV ECX,ESI */
    {   /* 00656777 CALL 0x51ff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x65677cu);
        recomp_call(c, 0x51ff70u);
    }
    c->eip = 0x656777u; recomp_jump(c, 0x65677cu); return;
}
__attribute__((noinline)) void fn_0065677c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0065677c MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00656780 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656781 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656783 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656784 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656786 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656787 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656789 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065678a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065678c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065678d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065678f PUSH 0x651db0 */
        uint32_t v_ = 0x651db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656794 PUSH 0xa3071c */
        uint32_t v_ = 0xa3071cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656799 CALL 0x56e860 */
        c->r[4] -= 4; wr32(c->r[4], 0x65679eu);
        recomp_call(c, 0x56e860u);
    }
    c->eip = 0x656799u; recomp_jump(c, 0x65679eu); return;
}
__attribute__((noinline)) void fn_0065679e(X86 *RECOMP_CTX c) {
    {   /* 0065679e ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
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
    c->r[1] = (c->r[4] + 0x2cu);  /* 006567a1 LEA ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x248u), (uint32_t)(0xffffffffu));  /* 006567a5 MOV dword ptr [ESP + 0x248],0xffffffff */
    {   /* 006567b0 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6567b5u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x6567b0u; recomp_jump(c, 0x6567b5u); return;
}
__attribute__((noinline)) void fn_006567b5(X86 *RECOMP_CTX c) {
    c->eip = 0x6567b5u; recomp_jump(c, 0x656848u); return;  /* 006567b5 JMP 0x656848 */
}
__attribute__((noinline)) void fn_006567ba(X86 *RECOMP_CTX c) {
    {   /* 006567ba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6567bcu; recomp_jump(c, 0x6567c6u); return; }  /* 006567bc JE 0x6567c6 */
    c->eip = 0x6567bcu; recomp_jump(c, 0x6567beu); return;
}
__attribute__((noinline)) void fn_006567be(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xade828u);  /* 006567be MOV EDI,dword ptr [0xade828] */
    c->eip = 0x6567c4u; recomp_jump(c, 0x6567d6u); return;  /* 006567c4 JMP 0x6567d6 */
}
__attribute__((noinline)) void fn_006567c6(X86 *RECOMP_CTX c) {
    {   /* 006567c6 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0xadf420u);  /* 006567c8 MOV EDI,dword ptr [0xadf420] */
    if (!c->eflags_zf) { c->eip = 0x6567ceu; recomp_jump(c, 0x6567d6u); return; }  /* 006567ce JNE 0x6567d6 */
    c->eip = 0x6567ceu; recomp_jump(c, 0x6567d0u); return;
}
__attribute__((noinline)) void fn_006567d0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xadf468u);  /* 006567d0 MOV EDI,dword ptr [0xadf468] */
    c->eip = 0x6567d0u; recomp_jump(c, 0x6567d6u); return;
}
__attribute__((noinline)) void fn_006567d6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 006567d6 MOV ECX,dword ptr [ESI + 0x64] */
    c->r[2] = (c->r[4] + 0x14u);  /* 006567d9 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006567dd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006567de CALL 0x476190 */
        c->r[4] -= 4; wr32(c->r[4], 0x6567e3u);
        recomp_call(c, 0x476190u);
    }
    c->eip = 0x6567deu; recomp_jump(c, 0x6567e3u); return;
}
__attribute__((noinline)) void fn_006567e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 006567e3 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[3] = rd32(c->r[0]);  /* 006567e6 MOV EBX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 006567e8 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 006567eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xadf610u);  /* 006567ed MOV EDX,dword ptr [0xadf610] */
    wr32((c->r[4] + 0x248u), (uint32_t)(0x5u));  /* 006567f3 MOV dword ptr [ESP + 0x248],0x5 */
    c->r[5] = c->r[0];  /* 006567fe MOV EBP,EAX */
    if (!c->eflags_zf) { c->eip = 0x656800u; recomp_jump(c, 0x656807u); return; }  /* 00656800 JNE 0x656807 */
    c->eip = 0x656800u; recomp_jump(c, 0x656802u); return;
}
__attribute__((noinline)) void fn_00656802(X86 *RECOMP_CTX c) {
    c->r[5] = 0x9eb416u;  /* 00656802 MOV EBP,0x9eb416 */
    c->eip = 0x656802u; recomp_jump(c, 0x656807u); return;
}
__attribute__((noinline)) void fn_00656807(X86 *RECOMP_CTX c) {
    {   /* 00656807 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656809 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065680b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065680d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065680e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 00656810 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 00656814 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656815 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656817 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656818 MOV ECX,ESI */
    {   /* 0065681a CALL 0x51ff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x65681fu);
        recomp_call(c, 0x51ff70u);
    }
    c->eip = 0x65681au; recomp_jump(c, 0x65681fu); return;
}
__attribute__((noinline)) void fn_0065681f(X86 *RECOMP_CTX c) {
    {   /* 0065681f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656820 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656822 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656823 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656825 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656826 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656828 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656829 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065682b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065682d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065682f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656831 PUSH 0xa3071c */
        uint32_t v_ = 0xa3071cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656836 CALL 0x56e860 */
        c->r[4] -= 4; wr32(c->r[4], 0x65683bu);
        recomp_call(c, 0x56e860u);
    }
    c->eip = 0x656836u; recomp_jump(c, 0x65683bu); return;
}
__attribute__((noinline)) void fn_0065683b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0065683b MOV ECX,dword ptr [ESP + 0x60] */
    {   /* 0065683f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656840 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656845u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x656840u; recomp_jump(c, 0x656845u); return;
}
__attribute__((noinline)) void fn_00656845(X86 *RECOMP_CTX c) {
    {   /* 00656845 ADD ESP,0x50 */
        uint32_t a_ = c->r[4], b_ = 0x50u;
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
    c->eip = 0x656845u; recomp_jump(c, 0x656848u); return;
}
__attribute__((noinline)) void fn_00656848(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00656848 MOV AL,0x1 */
    c->eip = 0x656848u; recomp_jump(c, 0x65684au); return;
}
__attribute__((noinline)) void fn_0065684a(X86 *RECOMP_CTX c) {
    {   /* 0065684a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x65684au; recomp_jump(c, 0x65684bu); return;
}
__attribute__((noinline)) void fn_0065684b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x23cu));  /* 0065684b MOV ECX,dword ptr [ESP + 0x23c] */
    {   /* 00656852 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00656853 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00656854 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x230u));  /* 0065685b MOV ECX,dword ptr [ESP + 0x230] */
    {   /* 00656862 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00656863 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x656868u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x656863u; recomp_jump(c, 0x656868u); return;
}
__attribute__((noinline)) void fn_00656868(X86 *RECOMP_CTX c) {
    {   /* 00656868 ADD ESP,0x23c */
        uint32_t a_ = c->r[4], b_ = 0x23cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065686e RET 0x4 */
}
__attribute__((noinline)) void fn_00656880(X86 *RECOMP_CTX c) {
    {   /* 00656880 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    {   /* 00656883 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 00656884 MOV EBP,dword ptr [ESP + 0x24] */
    {   /* 00656888 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065688a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0065688b MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x65688du; recomp_jump(c, 0x656d3bu); return; }  /* 0065688d JE 0x656d3b */
    c->eip = 0x65688du; recomp_jump(c, 0x656893u); return;
}
__attribute__((noinline)) void fn_00656893(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00656893 FLD float ptr [0x9eb4e0] */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 00656899 FLD float ptr [ESP + 0x2c] */
    {   /* 0065689d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065689f FNSTSW AX */
    {   /* 006568a1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6568a4u; recomp_jump(c, 0x6568b0u); return; }  /* 006568a4 JP 0x6568b0 */
    c->eip = 0x6568a4u; recomp_jump(c, 0x6568a6u); return;
}
__attribute__((noinline)) void fn_006568a6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x598u), (uint32_t)(0x42960000u));  /* 006568a6 MOV dword ptr [ESI + 0x598],0x42960000 */
    c->eip = 0x6568a6u; recomp_jump(c, 0x6568b0u); return;
}
__attribute__((noinline)) void fn_006568b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae475du)) & 0xffu);  /* 006568b0 MOV AL,byte ptr [0xae475d] */
    {   /* 006568b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6568b7u; recomp_jump(c, 0x6568e4u); return; }  /* 006568b7 JE 0x6568e4 */
    c->eip = 0x6568b7u; recomp_jump(c, 0x6568b9u); return;
}
__attribute__((noinline)) void fn_006568b9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x588u))) & 0xffu);  /* 006568b9 MOV DL,byte ptr [ESI + 0x588] */
    {   /* 006568bf TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006568c1 SETE AL */
    c->r[1] = c->r[6];  /* 006568c4 MOV ECX,ESI */
    wr32(0xae4764u, (uint32_t)(0x0u));  /* 006568c6 MOV dword ptr [0xae4764],0x0 */
    wr8(0xae475eu, (uint8_t)(0x0u));  /* 006568d0 MOV byte ptr [0xae475e],0x0 */
    wr8(0xae475du, (uint8_t)(0x0u));  /* 006568d7 MOV byte ptr [0xae475d],0x0 */
    {   /* 006568de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006568df CALL 0x651af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6568e4u);
        recomp_call(c, 0x651af0u);
    }
    c->eip = 0x6568dfu; recomp_jump(c, 0x6568e4u); return;
}
__attribute__((noinline)) void fn_006568e4(X86 *RECOMP_CTX c) {
    {   /* 006568e4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006568e5 MOV ECX,ESI */
    {   /* 006568e7 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6568ecu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x6568e7u; recomp_jump(c, 0x6568ecu); return;
}
__attribute__((noinline)) void fn_006568ec(X86 *RECOMP_CTX c) {
    {   /* 006568ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6568eeu; recomp_jump(c, 0x656914u); return; }  /* 006568ee JE 0x656914 */
    c->eip = 0x6568eeu; recomp_jump(c, 0x6568f0u); return;
}
__attribute__((noinline)) void fn_006568f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006568f0 MOV ECX,ESI */
    {   /* 006568f2 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6568f7u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x6568f2u; recomp_jump(c, 0x6568f7u); return;
}
__attribute__((noinline)) void fn_006568f7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006568f7 MOV ECX,EAX */
    {   /* 006568f9 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x6568feu);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x6568f9u; recomp_jump(c, 0x6568feu); return;
}
__attribute__((noinline)) void fn_006568fe(X86 *RECOMP_CTX c) {
    {   /* 006568fe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656900u; recomp_jump(c, 0x656914u); return; }  /* 00656900 JE 0x656914 */
    c->eip = 0x656900u; recomp_jump(c, 0x656902u); return;
}
__attribute__((noinline)) void fn_00656902(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00656902 MOV ECX,EBP */
    {   /* 00656904 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656909u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x656904u; recomp_jump(c, 0x656909u); return;
}
__attribute__((noinline)) void fn_00656909(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00656909 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0065690b MOV EDI,EAX */
    {   /* 0065690d CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656912u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65690du; recomp_jump(c, 0x656912u); return;
}
__attribute__((noinline)) void fn_00656912(X86 *RECOMP_CTX c) {
    c->eip = 0x656912u; recomp_jump(c, 0x656924u); return;  /* 00656912 JMP 0x656924 */
}
__attribute__((noinline)) void fn_00656914(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00656914 MOV ECX,EBP */
    {   /* 00656916 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65691bu);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x656916u; recomp_jump(c, 0x65691bu); return;
}
__attribute__((noinline)) void fn_0065691b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065691b MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0065691d MOV EDI,EAX */
    {   /* 0065691f CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656924u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x65691fu; recomp_jump(c, 0x656924u); return;
}
__attribute__((noinline)) void fn_00656924(X86 *RECOMP_CTX c) {
    {   /* 00656924 CMP EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656926u; recomp_jump(c, 0x656d3au); return; }  /* 00656926 JNE 0x656d3a */
    c->eip = 0x656926u; recomp_jump(c, 0x65692cu); return;
}
__attribute__((noinline)) void fn_0065692c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4768u);  /* 0065692c MOV ECX,dword ptr [0xae4768] */
    {   /* 00656932 ADD ECX,0x170 */
        uint32_t a_ = c->r[1], b_ = 0x170u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[1]);  /* 00656938 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0065693a MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0065693d MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00656940 MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32(c->r[5]);  /* 00656944 MOV EDX,dword ptr [EBP] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 00656947 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = c->r[5];  /* 0065694b MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0065694d MOV dword ptr [ESP + 0x14],EAX */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x0u));  /* 00656951 MOV byte ptr [ESP + 0x2c],0x0 */
    {   /* 00656956 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x65695cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656956u; recomp_jump(c, 0x65695cu); return;
}
__attribute__((noinline)) void fn_0065695c(X86 *RECOMP_CTX c) {
    {   /* 0065695c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65695eu; recomp_jump(c, 0x656ceau); return; }  /* 0065695e JE 0x656cea */
    c->eip = 0x65695eu; recomp_jump(c, 0x656964u); return;
}
__attribute__((noinline)) void fn_00656964(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00656964 MOV EAX,dword ptr [EBP] */
    {   /* 00656967 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656968 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065696a MOV ECX,EBP */
    {   /* 0065696c CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x656972u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65696cu; recomp_jump(c, 0x656972u); return;
}
__attribute__((noinline)) void fn_00656972(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00656972 MOV EDI,EAX */
    {   /* 00656974 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656976u; recomp_jump(c, 0x656ae5u); return; }  /* 00656976 JE 0x656ae5 */
    c->eip = 0x656976u; recomp_jump(c, 0x65697cu); return;
}
__attribute__((noinline)) void fn_0065697c(X86 *RECOMP_CTX c) {
    {   /* 0065697c TEST byte ptr [EDI + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[7] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656983u; recomp_jump(c, 0x6569a5u); return; }  /* 00656983 JE 0x6569a5 */
    c->eip = 0x656983u; recomp_jump(c, 0x656985u); return;
}
__attribute__((noinline)) void fn_00656985(X86 *RECOMP_CTX c) {
    {   /* 00656985 AND byte ptr [EDI + 0x100],0xfe */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065698c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065698e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00656990 MOV ECX,EDI */
    {   /* 00656992 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x656997u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x656992u; recomp_jump(c, 0x656997u); return;
}
__attribute__((noinline)) void fn_00656997(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00656997 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00656999 MOV ECX,EDI */
    {   /* 0065699b CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x65699eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65699bu; recomp_jump(c, 0x65699eu); return;
}
__attribute__((noinline)) void fn_0065699e(X86 *RECOMP_CTX c) {
    {   /* 0065699e OR byte ptr [EDI + 0x100],0x1 */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65699eu; recomp_jump(c, 0x6569a5u); return;
}
__attribute__((noinline)) void fn_006569a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c08u);  /* 006569a5 MOV ECX,dword ptr [0xae4c08] */
    {   /* 006569ab TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[7] + 0x108u);  /* 006569ad LEA EDX,dword ptr [EDI + 0x108] */
    if (c->eflags_zf) { c->eip = 0x6569b3u; recomp_jump(c, 0x6569ceu); return; }  /* 006569b3 JE 0x6569ce */
    c->eip = 0x6569b3u; recomp_jump(c, 0x6569b5u); return;
}
__attribute__((noinline)) void fn_006569b5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006569b5 FLD float ptr [ESP + 0x34] */
    {   /* 006569b9 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006569bf FNSTSW AX */
    {   /* 006569c1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6569c4u; recomp_jump(c, 0x6569ceu); return; }  /* 006569c4 JP 0x6569ce */
    c->eip = 0x6569c4u; recomp_jump(c, 0x6569c6u); return;
}
__attribute__((noinline)) void fn_006569c6(X86 *RECOMP_CTX c) {
    {   /* 006569c6 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae4c08u, (uint32_t)(c->r[1]));  /* 006569c8 MOV dword ptr [0xae4c08],ECX */
    c->eip = 0x6569c8u; recomp_jump(c, 0x6569ceu); return;
}
__attribute__((noinline)) void fn_006569ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae478cu));  /* 006569ce FLD float ptr [0xae478c] */
    c->r[3] = rd32(0xad52dcu);  /* 006569d4 MOV EBX,dword ptr [0xad52dc] */
    c->r[0] = c->r[2];  /* 006569da MOV EAX,EDX */
    c->r[7] = rd32(c->r[0]);  /* 006569dc MOV EDI,dword ptr [EAX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 006569de MOV dword ptr [ESP + 0x20],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 006569e2 MOV EDI,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006569e5 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 006569e8 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 006569ec FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006569f0 FLD float ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x280u));  /* 006569f4 MOV EAX,dword ptr [EBX + 0x280] */
    {   /* 006569fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006569fc FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 00656a00 MOV dword ptr [ESP + 0x24],EDI */
    {   /* 00656a04 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00656a08 FLD float ptr [ESP + 0x18] */
    {   /* 00656a0c FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00656a10 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00656a14 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00656a18 FSUB ST1 */
    {   /* 00656a1a FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00656a1e FSTP ST0 */
    if (c->eflags_zf) { c->eip = 0x656a20u; recomp_jump(c, 0x656b3du); return; }  /* 00656a20 JE 0x656b3d */
    c->eip = 0x656a20u; recomp_jump(c, 0x656a26u); return;
}
__attribute__((noinline)) void fn_00656a26(X86 *RECOMP_CTX c) {
    {   /* 00656a26 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x1u));  /* 00656a28 MOV byte ptr [ESP + 0x30],0x1 */
    if (!c->eflags_zf) { c->eip = 0x656a2du; recomp_jump(c, 0x656b3du); return; }  /* 00656a2d JNE 0x656b3d */
    c->eip = 0x656a2du; recomp_jump(c, 0x656a33u); return;
}
__attribute__((noinline)) void fn_00656a33(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 00656a33 MOV ECX,dword ptr [EDX + 0xc] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00656a36 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = 0xae48fcu;  /* 00656a3a MOV ECX,0xae48fc */
    {   /* 00656a3f CALL 0x4045d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656a44u);
        recomp_call(c, 0x4045d0u);
    }
    c->eip = 0x656a3fu; recomp_jump(c, 0x656a44u); return;
}
__attribute__((noinline)) void fn_00656a44(X86 *RECOMP_CTX c) {
    {   /* 00656a44 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00656a48 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00656a4c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00656a50 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656a55u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x656a50u; recomp_jump(c, 0x656a55u); return;
}
__attribute__((noinline)) void fn_00656a55(X86 *RECOMP_CTX c) {
    {   /* 00656a55 FDIVR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush(c, 1.0);  /* 00656a59 FLD1 */
    {   /* 00656a5b FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 00656a5d FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xad557cu));  /* 00656a63 FCOM float ptr [0xad557c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656a69 FNSTSW AX */
    {   /* 00656a6b TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656a6eu; recomp_jump(c, 0x656a78u); return; }  /* 00656a6e JNE 0x656a78 */
    c->eip = 0x656a6eu; recomp_jump(c, 0x656a70u); return;
}
__attribute__((noinline)) void fn_00656a70(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00656a70 FSTP ST0 */
    fpush(c, (double)rdf32(0xad557cu));  /* 00656a72 FLD float ptr [0xad557c] */
    c->eip = 0x656a72u; recomp_jump(c, 0x656a78u); return;
}
__attribute__((noinline)) void fn_00656a78(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00656a78 FLD float ptr [ESP + 0x34] */
    {   /* 00656a7c FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656a82 FNSTSW AX */
    {   /* 00656a84 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x656a87u; recomp_jump(c, 0x656a8fu); return; }  /* 00656a87 JP 0x656a8f */
    c->eip = 0x656a87u; recomp_jump(c, 0x656a89u); return;
}
__attribute__((noinline)) void fn_00656a89(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00656a89 FLD float ptr [ESP + 0x34] */
    c->eip = 0x656a8du; recomp_jump(c, 0x656a95u); return;  /* 00656a8d JMP 0x656a95 */
}
__attribute__((noinline)) void fn_00656a8f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00656a8f FLD float ptr [0x9eb4e0] */
    c->eip = 0x656a8fu; recomp_jump(c, 0x656a95u); return;
}
__attribute__((noinline)) void fn_00656a95(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x598u)));  /* 00656a95 FLD float ptr [ESI + 0x598] */
    {   /* 00656a9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 00656a9d FSUB ST2 */
    c->r[1] = c->r[3];  /* 00656a9f MOV ECX,EBX */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00656aa1 FLD float ptr [0x9eb4e0] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 00656aa7 FSUB ST2 */
    {   /* 00656aa9 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00656aab FADD ST2 */
    {   /* 00656aad FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00656ab1 MOV EDI,dword ptr [ESP + 0x14] */
    fdrop(c);  /* 00656ab5 FSTP ST0 */
    {   /* 00656ab7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 00656ab8 FSTP ST0 */
    {   /* 00656aba CALL 0x410ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656abfu);
        recomp_call(c, 0x410ba0u);
    }
    c->eip = 0x656abau; recomp_jump(c, 0x656abfu); return;
}
__attribute__((noinline)) void fn_00656abf(X86 *RECOMP_CTX c) {
    {   /* 00656abf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656ac0 CALL 0x84f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ac5u);
        recomp_call(c, 0x84f670u);
    }
    c->eip = 0x656ac0u; recomp_jump(c, 0x656ac5u); return;
}
__attribute__((noinline)) void fn_00656ac5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00656ac5 FLD float ptr [ESP + 0x38] */
    {   /* 00656ac9 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    {   /* 00656acf ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656ad2 FNSTSW AX */
    {   /* 00656ad4 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656ad7u; recomp_jump(c, 0x656b3du); return; }  /* 00656ad7 JNE 0x656b3d */
    c->eip = 0x656ad7u; recomp_jump(c, 0x656ad9u); return;
}
__attribute__((noinline)) void fn_00656ad9(X86 *RECOMP_CTX c) {
    wr32(0xae4c08u, (uint32_t)(0x1u));  /* 00656ad9 MOV dword ptr [0xae4c08],0x1 */
    c->eip = 0x656ae3u; recomp_jump(c, 0x656b3du); return;  /* 00656ae3 JMP 0x656b3d */
}
__attribute__((noinline)) void fn_00656ae5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00656ae5 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00656ae8 MOV ECX,EBP */
    {   /* 00656aea CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x656af0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656aeau; recomp_jump(c, 0x656af0u); return;
}
__attribute__((noinline)) void fn_00656af0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00656af0 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00656af2 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00656af5 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00656af8 MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 00656afc MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32(c->r[5]);  /* 00656b00 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00656b03 MOV ECX,EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00656b05 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 00656b09 CALL dword ptr [EDX + 0xec] */
        uint32_t t_ = rd32((c->r[2] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x656b0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656b09u; recomp_jump(c, 0x656b0fu); return;
}
__attribute__((noinline)) void fn_00656b0f(X86 *RECOMP_CTX c) {
    {   /* 00656b0f FMUL float ptr [ESI + 0x5d4] */
        double v_ = (double)rdf32((c->r[6] + 0x5d4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00656b15 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00656b19 FLD float ptr [ESP + 0x14] */
    {   /* 00656b1d FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00656b21 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00656b25 FLD float ptr [ESP + 0x18] */
    {   /* 00656b29 FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00656b2d FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00656b31 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00656b35 FSUB ST1 */
    {   /* 00656b37 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00656b3b FSTP ST0 */
    c->eip = 0x656b3bu; recomp_jump(c, 0x656b3du); return;
}
__attribute__((noinline)) void fn_00656b3d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 00656b3d MOV AL,byte ptr [ESP + 0x38] */
    {   /* 00656b41 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00656b43 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x656b44u; recomp_jump(c, 0x656ce2u); return; }  /* 00656b44 JNE 0x656ce2 */
    c->eip = 0x656b44u; recomp_jump(c, 0x656b4au); return;
}
__attribute__((noinline)) void fn_00656b4a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00656b5a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00656b64 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00656b66 FSQRT */
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 00656b68 FST float ptr [ESP + 0x34] */
    {   /* 00656b6c FDIVR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 00656b70 CALL 0x963250 */
        c->r[4] -= 4; wr32(c->r[4], 0x656b75u);
        recomp_call(c, 0x963250u);
    }
    c->eip = 0x656b70u; recomp_jump(c, 0x656b75u); return;
}
__attribute__((noinline)) void fn_00656b75(X86 *RECOMP_CTX c) {
    {   /* 00656b75 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 00656b79 MOV ECX,ESI */
    {   /* 00656b7b CALL 0x4a20d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656b80u);
        recomp_call(c, 0x4a20d0u);
    }
    c->eip = 0x656b7bu; recomp_jump(c, 0x656b80u); return;
}
__attribute__((noinline)) void fn_00656b80(X86 *RECOMP_CTX c) {
    {   /* 00656b80 FSUBR float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush_st(c, 0);  /* 00656b84 FLD ST0 */
    fset(c, 0, fabs(ST(c, 0)));  /* 00656b86 FABS */
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 00656b88 FST float ptr [ESP + 0x34] */
    { const uint32_t left_ = rd32(0xae48c0u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fxch(c, 1);  /* 00656b98 FXCH ST0,ST1 */
    {   /* 00656b9a FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656b9c FNSTSW AX */
    {   /* 00656b9e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656ba1u; recomp_jump(c, 0x656bacu); return; }  /* 00656ba1 JNE 0x656bac */
    c->eip = 0x656ba1u; recomp_jump(c, 0x656ba3u); return;
}
__attribute__((noinline)) void fn_00656ba3(X86 *RECOMP_CTX c) {
    wr8(0xae4c04u, (uint8_t)(0x1u));  /* 00656ba3 MOV byte ptr [0xae4c04],0x1 */
    c->eip = 0x656baau; recomp_jump(c, 0x656bb5u); return;  /* 00656baa JMP 0x656bb5 */
}
__attribute__((noinline)) void fn_00656bac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4c04u)) & 0xffu);  /* 00656bac MOV AL,byte ptr [0xae4c04] */
    {   /* 00656bb1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656bb3u; recomp_jump(c, 0x656beau); return; }  /* 00656bb3 JE 0x656bea */
    c->eip = 0x656bb3u; recomp_jump(c, 0x656bb5u); return;
}
__attribute__((noinline)) void fn_00656bb5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae480cu));  /* 00656bb5 FLD float ptr [0xae480c] */
    {   /* 00656bbb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00656bbc FMUL ST1 */
    c->r[1] = c->r[6];  /* 00656bbe MOV ECX,ESI */
    {   /* 00656bc0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00656bc3 FSTP ST0 */
    {   /* 00656bc5 CALL 0x646330 */
        c->r[4] -= 4; wr32(c->r[4], 0x656bcau);
        recomp_call(c, 0x646330u);
    }
    c->eip = 0x656bc5u; recomp_jump(c, 0x656bcau); return;
}
__attribute__((noinline)) void fn_00656bca(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xae4804u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00656bd6 FCOMP float ptr [ESP + 0x34] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x34u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656bda FNSTSW AX */
    {   /* 00656bdc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656bdfu; recomp_jump(c, 0x656becu); return; }  /* 00656bdf JNE 0x656bec */
    c->eip = 0x656bdfu; recomp_jump(c, 0x656be1u); return;
}
__attribute__((noinline)) void fn_00656be1(X86 *RECOMP_CTX c) {
    wr8(0xae4c04u, (uint8_t)(0x0u));  /* 00656be1 MOV byte ptr [0xae4c04],0x0 */
    c->eip = 0x656be8u; recomp_jump(c, 0x656becu); return;  /* 00656be8 JMP 0x656bec */
}
__attribute__((noinline)) void fn_00656bea(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00656bea FSTP ST0 */
    c->eip = 0x656beau; recomp_jump(c, 0x656becu); return;
}
__attribute__((noinline)) void fn_00656bec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00656bec MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00656bee MOV ECX,ESI */
    {   /* 00656bf0 CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x656bf6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656bf0u; recomp_jump(c, 0x656bf6u); return;
}
__attribute__((noinline)) void fn_00656bf6(X86 *RECOMP_CTX c) {
    {   /* 00656bf6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656bf8u; recomp_jump(c, 0x656c07u); return; }  /* 00656bf8 JNE 0x656c07 */
    c->eip = 0x656bf8u; recomp_jump(c, 0x656bfau); return;
}
__attribute__((noinline)) void fn_00656bfa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00656bfa MOV EDX,dword ptr [ESI] */
    {   /* 00656bfc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656bfd MOV ECX,ESI */
    {   /* 00656bff CALL dword ptr [EDX + 0x1e4] */
        uint32_t t_ = rd32((c->r[2] + 0x1e4u));
        c->r[4] -= 4; wr32(c->r[4], 0x656c05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656bffu; recomp_jump(c, 0x656c05u); return;
}
__attribute__((noinline)) void fn_00656c05(X86 *RECOMP_CTX c) {
    c->eip = 0x656c05u; recomp_jump(c, 0x656c47u); return;  /* 00656c05 JMP 0x656c47 */
}
__attribute__((noinline)) void fn_00656c07(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00656c07 FLD float ptr [ESP + 0x10] */
    c->r[0] = (c->r[4] + 0x1cu);  /* 00656c0b LEA EAX,dword ptr [ESP + 0x1c] */
    fset(c, 0, -(ST(c, 0)));  /* 00656c0f FCHS */
    {   /* 00656c11 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656c12 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00656c16 FLD float ptr [ESP + 0x18] */
    fset(c, 0, -(ST(c, 0)));  /* 00656c1a FCHS */
    {   /* 00656c1c FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00656c20 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, -(ST(c, 0)));  /* 00656c24 FCHS */
    {   /* 00656c26 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00656c2a CALL 0x66da20 */
        c->r[4] -= 4; wr32(c->r[4], 0x656c2fu);
        recomp_call(c, 0x66da20u);
    }
    c->eip = 0x656c2au; recomp_jump(c, 0x656c2fu); return;
}
__attribute__((noinline)) void fn_00656c2f(X86 *RECOMP_CTX c) {
    {   /* 00656c2f ADD ESP,0x4 */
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
    {   /* 00656c32 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 00656c36 MOV ECX,ESI */
    {   /* 00656c38 CALL 0x61bb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x656c3du);
        recomp_call(c, 0x61bb90u);
    }
    c->eip = 0x656c38u; recomp_jump(c, 0x656c3du); return;
}
__attribute__((noinline)) void fn_00656c3d(X86 *RECOMP_CTX c) {
    {   /* 00656c3d FSUBR float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00656c41 FSTP float ptr [ESI + 0x61c] */
        wrf32((c->r[6] + 0x61cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x656c41u; recomp_jump(c, 0x656c47u); return;
}
__attribute__((noinline)) void fn_00656c47(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00656c47 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00656c49 MOV ECX,ESI */
    {   /* 00656c4b CALL dword ptr [EDX + 0x1e0] */
        uint32_t t_ = rd32((c->r[2] + 0x1e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x656c51u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656c4bu; recomp_jump(c, 0x656c51u); return;
}
__attribute__((noinline)) void fn_00656c51(X86 *RECOMP_CTX c) {
    {   /* 00656c51 FSTP float ptr [0xae471c] */
        wrf32(0xae471cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 00656c57 MOV ECX,ESI */
    {   /* 00656c59 CALL 0x4a20d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656c5eu);
        recomp_call(c, 0x4a20d0u);
    }
    c->eip = 0x656c59u; recomp_jump(c, 0x656c5eu); return;
}
__attribute__((noinline)) void fn_00656c5e(X86 *RECOMP_CTX c) {
    {   /* 00656c5e FSTP float ptr [0xae4714] */
        wrf32(0xae4714u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00656c64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656c66 MOV ECX,ESI */
    {   /* 00656c68 CALL 0x6557c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656c6du);
        recomp_call(c, 0x6557c0u);
    }
    c->eip = 0x656c68u; recomp_jump(c, 0x656c6du); return;
}
__attribute__((noinline)) void fn_00656c6d(X86 *RECOMP_CTX c) {
    {   /* 00656c6d PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656c6f MOV ECX,ESI */
    {   /* 00656c71 CALL 0x5d2570 */
        c->r[4] -= 4; wr32(c->r[4], 0x656c76u);
        recomp_call(c, 0x5d2570u);
    }
    c->eip = 0x656c71u; recomp_jump(c, 0x656c76u); return;
}
__attribute__((noinline)) void fn_00656c76(X86 *RECOMP_CTX c) {
    {   /* 00656c76 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656c7b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656c80 MOV ECX,ESI */
    wr8((c->r[6] + 0x588u), (uint8_t)(0x1u));  /* 00656c82 MOV byte ptr [ESI + 0x588],0x1 */
    {   /* 00656c89 CALL 0x5ef420 */
        c->r[4] -= 4; wr32(c->r[4], 0x656c8eu);
        recomp_call(c, 0x5ef420u);
    }
    c->eip = 0x656c89u; recomp_jump(c, 0x656c8eu); return;
}
__attribute__((noinline)) void fn_00656c8e(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x588u), (uint8_t)(0x0u));  /* 00656c8e MOV byte ptr [ESI + 0x588],0x0 */
    c->r[0] = rd32(0xad7ee4u);  /* 00656c95 MOV EAX,dword ptr [0xad7ee4] */
    c->r[1] = c->r[6];  /* 00656c9a MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 00656c9c MOV dword ptr [ESP + 0x34],EAX */
    {   /* 00656ca0 CALL 0x4ce760 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ca5u);
        recomp_call(c, 0x4ce760u);
    }
    c->eip = 0x656ca0u; recomp_jump(c, 0x656ca5u); return;
}
__attribute__((noinline)) void fn_00656ca5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00656ca5 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00656ca9 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656cae PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656caf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00656cb0 MOV ECX,EAX */
    {   /* 00656cb2 CALL 0x470190 */
        c->r[4] -= 4; wr32(c->r[4], 0x656cb7u);
        recomp_call(c, 0x470190u);
    }
    c->eip = 0x656cb2u; recomp_jump(c, 0x656cb7u); return;
}
__attribute__((noinline)) void fn_00656cb7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7ee4u);  /* 00656cb7 MOV EDX,dword ptr [0xad7ee4] */
    c->r[1] = rd32((c->r[6] + 0x5ccu));  /* 00656cbd MOV ECX,dword ptr [ESI + 0x5cc] */
    {   /* 00656cc3 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656cc8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656cc9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656cca CALL 0x470190 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ccfu);
        recomp_call(c, 0x470190u);
    }
    c->eip = 0x656ccau; recomp_jump(c, 0x656ccfu); return;
}
__attribute__((noinline)) void fn_00656ccf(X86 *RECOMP_CTX c) {
    {   /* 00656ccf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656cd1 MOV ECX,ESI */
    {   /* 00656cd3 CALL 0x5f4550 */
        c->r[4] -= 4; wr32(c->r[4], 0x656cd8u);
        recomp_call(c, 0x5f4550u);
    }
    c->eip = 0x656cd3u; recomp_jump(c, 0x656cd8u); return;
}
__attribute__((noinline)) void fn_00656cd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00656cd8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00656cda MOV ECX,ESI */
    {   /* 00656cdc CALL dword ptr [EAX + 0xfc] */
        uint32_t t_ = rd32((c->r[0] + 0xfcu));
        c->r[4] -= 4; wr32(c->r[4], 0x656ce2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656cdcu; recomp_jump(c, 0x656ce2u); return;
}
__attribute__((noinline)) void fn_00656ce2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 00656ce2 MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 00656ce6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656ce8u; recomp_jump(c, 0x656d3au); return; }  /* 00656ce8 JNE 0x656d3a */
    c->eip = 0x656ce8u; recomp_jump(c, 0x656ceau); return;
}
__attribute__((noinline)) void fn_00656cea(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00656cfa FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00656d04 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00656d06 FSQRT */
    {   /* 00656d08 FSUB float ptr [0xa3072c] */
        double v_ = (double)rdf32(0xa3072cu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00656d0e FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00656d14 FMUL float ptr [0xa0f95c] */
        double v_ = (double)rdf32(0xa0f95cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00656d1a FADD float ptr [0xa0ff28] */
        double v_ = (double)rdf32(0xa0ff28u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00656d20 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x656d25u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x656d20u; recomp_jump(c, 0x656d25u); return;
}
__attribute__((noinline)) void fn_00656d25(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 00656d25 MOV dword ptr [ESP + 0x34],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 00656d29 FILD dword ptr [ESP + 0x34] */
    {   /* 00656d2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656d2e MOV ECX,ESI */
    {   /* 00656d30 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00656d33 CALL 0x64c790 */
        c->r[4] -= 4; wr32(c->r[4], 0x656d38u);
        recomp_call(c, 0x64c790u);
    }
    c->eip = 0x656d33u; recomp_jump(c, 0x656d38u); return;
}
__attribute__((noinline)) void fn_00656d38(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00656d38 FSTP ST0 */
    c->eip = 0x656d38u; recomp_jump(c, 0x656d3au); return;
}
__attribute__((noinline)) void fn_00656d3a(X86 *RECOMP_CTX c) {
    {   /* 00656d3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x656d3au; recomp_jump(c, 0x656d3bu); return;
}
__attribute__((noinline)) void fn_00656d3b(X86 *RECOMP_CTX c) {
    {   /* 00656d3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00656d3c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00656d3d ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00656d40 RET 0xc */
}
__attribute__((noinline)) void fn_00656d50(X86 *RECOMP_CTX c) {
    {   /* 00656d50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656d52 PUSH 0x984da1 */
        uint32_t v_ = 0x984da1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00656d57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00656d5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00656d5e MOV dword ptr FS:[0x0],ESP */
    {   /* 00656d65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656d66 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656d67 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656d68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00656d69 MOV ESI,ECX */
    c->r[2] = rd32((c->r[6] + 0x6b8u));  /* 00656d6b MOV EDX,dword ptr [ESI + 0x6b8] */
    c->r[0] = rd32(c->r[6]);  /* 00656d71 MOV EAX,dword ptr [ESI] */
    {   /* 00656d73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656d74 INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00656d75 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00656d77 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x6b8u), (uint32_t)(c->r[2]));  /* 00656d78 MOV dword ptr [ESI + 0x6b8],EDX */
    wr8((c->r[6] + 0x718u), (uint8_t)(0x1u));  /* 00656d7e MOV byte ptr [ESI + 0x718],0x1 */
    {   /* 00656d85 CALL dword ptr [EAX + 0x1bc] */
        uint32_t t_ = rd32((c->r[0] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x656d8bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656d85u; recomp_jump(c, 0x656d8bu); return;
}
__attribute__((noinline)) void fn_00656d8b(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x589u), (uint8_t)(0x1u));  /* 00656d8b MOV byte ptr [ESI + 0x589],0x1 */
    fpush(c, (double)rdf32(0xae4880u));  /* 00656d92 FLD float ptr [0xae4880] */
    {   /* 00656d98 FCOMP float ptr [0xadcd90] */
        fcom(c, ST(c, 0), (double)rdf32(0xadcd90u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656d9e FNSTSW AX */
    {   /* 00656da0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x656da3u; recomp_jump(c, 0x656db1u); return; }  /* 00656da3 JP 0x656db1 */
    c->eip = 0x656da3u; recomp_jump(c, 0x656da5u); return;
}
__attribute__((noinline)) void fn_00656da5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadcd90u);  /* 00656da5 MOV ECX,dword ptr [0xadcd90] */
    wr32(0xae4880u, (uint32_t)(c->r[1]));  /* 00656dab MOV dword ptr [0xae4880],ECX */
    c->eip = 0x656dabu; recomp_jump(c, 0x656db1u); return;
}
__attribute__((noinline)) void fn_00656db1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x588u))) & 0xffu);  /* 00656db1 MOV AL,byte ptr [ESI + 0x588] */
    {   /* 00656db7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656db9u; recomp_jump(c, 0x656dcau); return; }  /* 00656db9 JNE 0x656dca */
    c->eip = 0x656db9u; recomp_jump(c, 0x656dbbu); return;
}
__attribute__((noinline)) void fn_00656dbb(X86 *RECOMP_CTX c) {
    {   /* 00656dbb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656dbc MOV ECX,ESI */
    wr8((c->r[6] + 0x58au), (uint8_t)(0x1u));  /* 00656dbe MOV byte ptr [ESI + 0x58a],0x1 */
    {   /* 00656dc5 CALL 0x6557c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656dcau);
        recomp_call(c, 0x6557c0u);
    }
    c->eip = 0x656dc5u; recomp_jump(c, 0x656dcau); return;
}
__attribute__((noinline)) void fn_00656dca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00656dca MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00656dcd MOV EDX,dword ptr [ECX] */
    {   /* 00656dcf CALL dword ptr [EDX + 0x2cc] */
        uint32_t t_ = rd32((c->r[2] + 0x2ccu));
        c->r[4] -= 4; wr32(c->r[4], 0x656dd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656dcfu; recomp_jump(c, 0x656dd5u); return;
}
__attribute__((noinline)) void fn_00656dd5(X86 *RECOMP_CTX c) {
    {   /* 00656dd5 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656dd8u; recomp_jump(c, 0x656de2u); return; }  /* 00656dd8 JNE 0x656de2 */
    c->eip = 0x656dd8u; recomp_jump(c, 0x656ddau); return;
}
__attribute__((noinline)) void fn_00656dda(X86 *RECOMP_CTX c) {
    {   /* 00656dda PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656ddb MOV ECX,ESI */
    {   /* 00656ddd CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656de2u);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x656dddu; recomp_jump(c, 0x656de2u); return;
}
__attribute__((noinline)) void fn_00656de2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00656de2 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 00656de5 MOV EAX,dword ptr [ECX] */
    {   /* 00656de7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656de8 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x656deeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656de8u; recomp_jump(c, 0x656deeu); return;
}
__attribute__((noinline)) void fn_00656dee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00656dee MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00656df1 MOV EDX,dword ptr [ECX] */
    {   /* 00656df3 CALL dword ptr [EDX + 0x498] */
        uint32_t t_ = rd32((c->r[2] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x656df9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656df3u; recomp_jump(c, 0x656df9u); return;
}
__attribute__((noinline)) void fn_00656df9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00656df9 MOV ECX,ESI */
    {   /* 00656dfb CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e00u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x656dfbu; recomp_jump(c, 0x656e00u); return;
}
__attribute__((noinline)) void fn_00656e00(X86 *RECOMP_CTX c) {
    {   /* 00656e00 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656e02u; recomp_jump(c, 0x656e20u); return; }  /* 00656e02 JE 0x656e20 */
    c->eip = 0x656e02u; recomp_jump(c, 0x656e04u); return;
}
__attribute__((noinline)) void fn_00656e04(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00656e04 MOV ECX,ESI */
    {   /* 00656e06 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e0bu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x656e06u; recomp_jump(c, 0x656e0bu); return;
}
__attribute__((noinline)) void fn_00656e0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00656e0b MOV ECX,EAX */
    {   /* 00656e0d CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e12u);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x656e0du; recomp_jump(c, 0x656e12u); return;
}
__attribute__((noinline)) void fn_00656e12(X86 *RECOMP_CTX c) {
    {   /* 00656e12 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656e14u; recomp_jump(c, 0x656e20u); return; }  /* 00656e14 JE 0x656e20 */
    c->eip = 0x656e14u; recomp_jump(c, 0x656e16u); return;
}
__attribute__((noinline)) void fn_00656e16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00656e16 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00656e18 MOV ECX,ESI */
    {   /* 00656e1a CALL dword ptr [EAX + 0x30c] */
        uint32_t t_ = rd32((c->r[0] + 0x30cu));
        c->r[4] -= 4; wr32(c->r[4], 0x656e20u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656e1au; recomp_jump(c, 0x656e20u); return;
}
__attribute__((noinline)) void fn_00656e20(X86 *RECOMP_CTX c) {
    {   /* 00656e20 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656e22 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e27u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x656e22u; recomp_jump(c, 0x656e27u); return;
}
__attribute__((noinline)) void fn_00656e27(X86 *RECOMP_CTX c) {
    {   /* 00656e27 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00656e2a MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00656e2e CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 00656e30 MOV dword ptr [ESP + 0x1c],EBP */
    if (c->eflags_zf) { c->eip = 0x656e34u; recomp_jump(c, 0x656e41u); return; }  /* 00656e34 JE 0x656e41 */
    c->eip = 0x656e34u; recomp_jump(c, 0x656e36u); return;
}
__attribute__((noinline)) void fn_00656e36(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00656e36 MOV ECX,EAX */
    {   /* 00656e38 CALL 0x55cb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e3du);
        recomp_call(c, 0x55cb10u);
    }
    c->eip = 0x656e38u; recomp_jump(c, 0x656e3du); return;
}
__attribute__((noinline)) void fn_00656e3d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00656e3d MOV EDI,EAX */
    c->eip = 0x656e3fu; recomp_jump(c, 0x656e43u); return;  /* 00656e3f JMP 0x656e43 */
}
__attribute__((noinline)) void fn_00656e41(X86 *RECOMP_CTX c) {
    {   /* 00656e41 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x656e41u; recomp_jump(c, 0x656e43u); return;
}
__attribute__((noinline)) void fn_00656e43(X86 *RECOMP_CTX c) {
    {   /* 00656e43 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00656e46 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00656e48 MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00656e4a MOV dword ptr [ESP + 0x20],EBX */
    {   /* 00656e4e CALL 0x55c090 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e53u);
        recomp_call(c, 0x55c090u);
    }
    c->eip = 0x656e4eu; recomp_jump(c, 0x656e53u); return;
}
__attribute__((noinline)) void fn_00656e53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 00656e53 MOV ECX,dword ptr [EDI + 0x1c] */
    {   /* 00656e56 OR ECX,0x6 */
        uint32_t r_ = (c->r[1] | 0x6u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00656e59 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[1]));  /* 00656e5b MOV dword ptr [EDI + 0x1c],ECX */
    {   /* 00656e5e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e63u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x656e5eu; recomp_jump(c, 0x656e63u); return;
}
__attribute__((noinline)) void fn_00656e63(X86 *RECOMP_CTX c) {
    {   /* 00656e63 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00656e66 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00656e6a CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 00656e6c MOV dword ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x656e74u; recomp_jump(c, 0x656e7fu); return; }  /* 00656e74 JE 0x656e7f */
    c->eip = 0x656e74u; recomp_jump(c, 0x656e76u); return;
}
__attribute__((noinline)) void fn_00656e76(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00656e76 MOV ECX,EAX */
    {   /* 00656e78 CALL 0x55d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e7du);
        recomp_call(c, 0x55d440u);
    }
    c->eip = 0x656e78u; recomp_jump(c, 0x656e7du); return;
}
__attribute__((noinline)) void fn_00656e7d(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00656e7d MOV EBP,EAX */
    c->eip = 0x656e7du; recomp_jump(c, 0x656e7fu); return;
}
__attribute__((noinline)) void fn_00656e7f(X86 *RECOMP_CTX c) {
    {   /* 00656e7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00656e81 MOV ECX,EBP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00656e83 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 00656e87 CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e8cu);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x656e87u; recomp_jump(c, 0x656e8cu); return;
}
__attribute__((noinline)) void fn_00656e8c(X86 *RECOMP_CTX c) {
    {   /* 00656e8c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00656e8d MOV ECX,EBP */
    {   /* 00656e8f CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e94u);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x656e8fu; recomp_jump(c, 0x656e94u); return;
}
__attribute__((noinline)) void fn_00656e94(X86 *RECOMP_CTX c) {
    {   /* 00656e94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00656e95 MOV ECX,EDI */
    {   /* 00656e97 CALL 0x559de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656e9cu);
        recomp_call(c, 0x559de0u);
    }
    c->eip = 0x656e97u; recomp_jump(c, 0x656e9cu); return;
}
__attribute__((noinline)) void fn_00656e9c(X86 *RECOMP_CTX c) {
    {   /* 00656e9c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656e9eu; recomp_jump(c, 0x656eb0u); return; }  /* 00656e9e JE 0x656eb0 */
    c->eip = 0x656e9eu; recomp_jump(c, 0x656ea0u); return;
}
__attribute__((noinline)) void fn_00656ea0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00656ea0 MOV ECX,EBP */
    {   /* 00656ea2 CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ea7u);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x656ea2u; recomp_jump(c, 0x656ea7u); return;
}
__attribute__((noinline)) void fn_00656ea7(X86 *RECOMP_CTX c) {
    {   /* 00656ea7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656ea8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656eadu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x656ea8u; recomp_jump(c, 0x656eadu); return;
}
__attribute__((noinline)) void fn_00656ead(X86 *RECOMP_CTX c) {
    {   /* 00656ead ADD ESP,0x4 */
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
    c->eip = 0x656eadu; recomp_jump(c, 0x656eb0u); return;
}
__attribute__((noinline)) void fn_00656eb0(X86 *RECOMP_CTX c) {
    {   /* 00656eb0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656eb2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656eb7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x656eb2u; recomp_jump(c, 0x656eb7u); return;
}
__attribute__((noinline)) void fn_00656eb7(X86 *RECOMP_CTX c) {
    {   /* 00656eb7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00656eba MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00656ebe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x2u));  /* 00656ec0 MOV dword ptr [ESP + 0x1c],0x2 */
    if (c->eflags_zf) { c->eip = 0x656ec8u; recomp_jump(c, 0x656ed5u); return; }  /* 00656ec8 JE 0x656ed5 */
    c->eip = 0x656ec8u; recomp_jump(c, 0x656ecau); return;
}
__attribute__((noinline)) void fn_00656eca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00656eca MOV ECX,EAX */
    {   /* 00656ecc CALL 0x55dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ed1u);
        recomp_call(c, 0x55dbe0u);
    }
    c->eip = 0x656eccu; recomp_jump(c, 0x656ed1u); return;
}
__attribute__((noinline)) void fn_00656ed1(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00656ed1 MOV EBP,EAX */
    c->eip = 0x656ed3u; recomp_jump(c, 0x656ed7u); return;  /* 00656ed3 JMP 0x656ed7 */
}
__attribute__((noinline)) void fn_00656ed5(X86 *RECOMP_CTX c) {
    {   /* 00656ed5 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x656ed5u; recomp_jump(c, 0x656ed7u); return;
}
__attribute__((noinline)) void fn_00656ed7(X86 *RECOMP_CTX c) {
    {   /* 00656ed7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00656ed8 MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00656eda MOV dword ptr [ESP + 0x20],EBX */
    {   /* 00656ede CALL 0x559e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ee3u);
        recomp_call(c, 0x559e90u);
    }
    c->eip = 0x656edeu; recomp_jump(c, 0x656ee3u); return;
}
__attribute__((noinline)) void fn_00656ee3(X86 *RECOMP_CTX c) {
    {   /* 00656ee3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656ee5u; recomp_jump(c, 0x656ef7u); return; }  /* 00656ee5 JE 0x656ef7 */
    c->eip = 0x656ee5u; recomp_jump(c, 0x656ee7u); return;
}
__attribute__((noinline)) void fn_00656ee7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00656ee7 MOV ECX,EBP */
    {   /* 00656ee9 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x656eeeu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x656ee9u; recomp_jump(c, 0x656eeeu); return;
}
__attribute__((noinline)) void fn_00656eee(X86 *RECOMP_CTX c) {
    {   /* 00656eee PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656eef CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ef4u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x656eefu; recomp_jump(c, 0x656ef4u); return;
}
__attribute__((noinline)) void fn_00656ef4(X86 *RECOMP_CTX c) {
    {   /* 00656ef4 ADD ESP,0x4 */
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
    c->eip = 0x656ef4u; recomp_jump(c, 0x656ef7u); return;
}
__attribute__((noinline)) void fn_00656ef7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 00656ef7 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 00656efa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x18u), (uint32_t)(0x1fu));  /* 00656efc MOV dword ptr [EDI + 0x18],0x1f */
    {   /* 00656f03 CALL 0x55dc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x656f08u);
        recomp_call(c, 0x55dc30u);
    }
    c->eip = 0x656f03u; recomp_jump(c, 0x656f08u); return;
}
__attribute__((noinline)) void fn_00656f08(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 00656f08 MOV EBX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 00656f0c MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 00656f0f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f10 CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x656f15u);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x656f10u; recomp_jump(c, 0x656f15u); return;
}
__attribute__((noinline)) void fn_00656f15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 00656f15 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 00656f18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f1a CALL 0x668b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x656f1fu);
        recomp_call(c, 0x668b30u);
    }
    c->eip = 0x656f1au; recomp_jump(c, 0x656f1fu); return;
}
__attribute__((noinline)) void fn_00656f1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00656f1f MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00656f22 MOV EDX,dword ptr [ECX] */
    {   /* 00656f24 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x656f27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656f24u; recomp_jump(c, 0x656f27u); return;
}
__attribute__((noinline)) void fn_00656f27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 00656f27 MOV EAX,dword ptr [ESI + 0x58] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00656f2a MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 00656f2d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x656f2fu; recomp_jump(c, 0x656f6bu); return; }  /* 00656f2f JE 0x656f6b */
    c->eip = 0x656f2fu; recomp_jump(c, 0x656f31u); return;
}
__attribute__((noinline)) void fn_00656f31(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00656f31 MOV EBP,EAX */
    c->r[2] = rd32(c->r[5]);  /* 00656f33 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00656f36 MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00656f38 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 00656f3c CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x656f42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656f3cu; recomp_jump(c, 0x656f42u); return;
}
__attribute__((noinline)) void fn_00656f42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00656f42 MOV ECX,EBP */
    {   /* 00656f44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[5]);  /* 00656f45 MOV EAX,dword ptr [EBP] */
    {   /* 00656f48 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x656f4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656f48u; recomp_jump(c, 0x656f4eu); return;
}
__attribute__((noinline)) void fn_00656f4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00656f4e MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00656f51 MOV ECX,EBP */
    {   /* 00656f53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f54 CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x656f5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656f54u; recomp_jump(c, 0x656f5au); return;
}
__attribute__((noinline)) void fn_00656f5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 00656f5a MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 00656f5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00656f5e MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 00656f61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f62 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 00656f63 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 00656f66 CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x656f6bu);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x656f66u; recomp_jump(c, 0x656f6bu); return;
}
__attribute__((noinline)) void fn_00656f6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00656f6b MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00656f6f MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00656f72 MOV EDX,dword ptr [ECX] */
    {   /* 00656f74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00656f75 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00656f79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00656f7a MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 00656f7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f7f CALL dword ptr [EDX + 0x3e4] */
        uint32_t t_ = rd32((c->r[2] + 0x3e4u));
        c->r[4] -= 4; wr32(c->r[4], 0x656f85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x656f7fu; recomp_jump(c, 0x656f85u); return;
}
__attribute__((noinline)) void fn_00656f85(X86 *RECOMP_CTX c) {
    {   /* 00656f85 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f87 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00656f89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656f8a MOV ECX,ESI */
    {   /* 00656f8c CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656f91u);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x656f8cu; recomp_jump(c, 0x656f91u); return;
}
__attribute__((noinline)) void fn_00656f91(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00656f91 MOV ECX,EBX */
    {   /* 00656f93 CALL 0x5e4100 */
        c->r[4] -= 4; wr32(c->r[4], 0x656f98u);
        recomp_call(c, 0x5e4100u);
    }
    c->eip = 0x656f93u; recomp_jump(c, 0x656f98u); return;
}
__attribute__((noinline)) void fn_00656f98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00656f98 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00656f9c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00656f9d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00656f9e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00656f9f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00656fa0 MOV dword ptr FS:[0x0],ECX */
    {   /* 00656fa7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00656faa RET 0x10 */
}
__attribute__((noinline)) void fn_00656fb0(X86 *RECOMP_CTX c) {
    {   /* 00656fb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00656fb1 MOV ESI,ECX */
    wr8((c->r[6] + 0x589u), (uint8_t)(0x1u));  /* 00656fb3 MOV byte ptr [ESI + 0x589],0x1 */
    fpush(c, (double)rdf32(0xae4880u));  /* 00656fba FLD float ptr [0xae4880] */
    {   /* 00656fc0 FCOMP float ptr [0xadcd90] */
        fcom(c, ST(c, 0), (double)rdf32(0xadcd90u));
        fdrop(c);
    }
    {   /* 00656fc6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00656fc7 FNSTSW AX */
    {   /* 00656fc9 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x656fccu; recomp_jump(c, 0x656fd8u); return; }  /* 00656fcc JP 0x656fd8 */
    c->eip = 0x656fccu; recomp_jump(c, 0x656fceu); return;
}
__attribute__((noinline)) void fn_00656fce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadcd90u);  /* 00656fce MOV EAX,dword ptr [0xadcd90] */
    wr32(0xae4880u, (uint32_t)(c->r[0]));  /* 00656fd3 MOV dword ptr [0xae4880],EAX */
    c->eip = 0x656fd3u; recomp_jump(c, 0x656fd8u); return;
}
__attribute__((noinline)) void fn_00656fd8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x588u))) & 0xffu);  /* 00656fd8 MOV AL,byte ptr [ESI + 0x588] */
    {   /* 00656fde TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x656fe0u; recomp_jump(c, 0x656ff2u); return; }  /* 00656fe0 JNE 0x656ff2 */
    c->eip = 0x656fe0u; recomp_jump(c, 0x656fe2u); return;
}
__attribute__((noinline)) void fn_00656fe2(X86 *RECOMP_CTX c) {
    {   /* 00656fe2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656fe4 MOV ECX,ESI */
    wr8((c->r[6] + 0x58au), (uint8_t)(0x1u));  /* 00656fe6 MOV byte ptr [ESI + 0x58a],0x1 */
    {   /* 00656fed CALL 0x6557c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x656ff2u);
        recomp_call(c, 0x6557c0u);
    }
    c->eip = 0x656fedu; recomp_jump(c, 0x656ff2u); return;
}
__attribute__((noinline)) void fn_00656ff2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00656ff2 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 00656ff6 MOV EDX,dword ptr [ESI] */
    {   /* 00656ff8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00656ffa MOV ECX,ESI */
    wr32((c->r[6] + 0x1e0u), (uint32_t)(c->r[7]));  /* 00656ffc MOV dword ptr [ESI + 0x1e0],EDI */
    wr8((c->r[6] + 0x718u), (uint8_t)(0x1u));  /* 00657002 MOV byte ptr [ESI + 0x718],0x1 */
    {   /* 00657009 CALL dword ptr [EDX + 0x1bc] */
        uint32_t t_ = rd32((c->r[2] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65700fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657009u; recomp_jump(c, 0x65700fu); return;
}
__attribute__((noinline)) void fn_0065700f(X86 *RECOMP_CTX c) {
    {   /* 0065700f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657010 MOV ECX,ESI */
    {   /* 00657012 CALL 0x601910 */
        c->r[4] -= 4; wr32(c->r[4], 0x657017u);
        recomp_call(c, 0x601910u);
    }
    c->eip = 0x657012u; recomp_jump(c, 0x657017u); return;
}
__attribute__((noinline)) void fn_00657017(X86 *RECOMP_CTX c) {
    {   /* 00657017 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00657018 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00657019 RET 0x4 */
}
__attribute__((noinline)) void fn_00657020(X86 *RECOMP_CTX c) {
    {   /* 00657020 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00657021 MOV ESI,ECX */
    wr8((c->r[6] + 0x589u), (uint8_t)(0x1u));  /* 00657023 MOV byte ptr [ESI + 0x589],0x1 */
    fpush(c, (double)rdf32(0xae4880u));  /* 0065702a FLD float ptr [0xae4880] */
    {   /* 00657030 FCOMP float ptr [0xadcd90] */
        fcom(c, ST(c, 0), (double)rdf32(0xadcd90u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00657036 FNSTSW AX */
    {   /* 00657038 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65703bu; recomp_jump(c, 0x657047u); return; }  /* 0065703b JP 0x657047 */
    c->eip = 0x65703bu; recomp_jump(c, 0x65703du); return;
}
__attribute__((noinline)) void fn_0065703d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadcd90u);  /* 0065703d MOV EAX,dword ptr [0xadcd90] */
    wr32(0xae4880u, (uint32_t)(c->r[0]));  /* 00657042 MOV dword ptr [0xae4880],EAX */
    c->eip = 0x657042u; recomp_jump(c, 0x657047u); return;
}
__attribute__((noinline)) void fn_00657047(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x588u))) & 0xffu);  /* 00657047 MOV AL,byte ptr [ESI + 0x588] */
    {   /* 0065704d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65704fu; recomp_jump(c, 0x657061u); return; }  /* 0065704f JNE 0x657061 */
    c->eip = 0x65704fu; recomp_jump(c, 0x657051u); return;
}
__attribute__((noinline)) void fn_00657051(X86 *RECOMP_CTX c) {
    {   /* 00657051 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657053 MOV ECX,ESI */
    wr8((c->r[6] + 0x58au), (uint8_t)(0x1u));  /* 00657055 MOV byte ptr [ESI + 0x58a],0x1 */
    {   /* 0065705c CALL 0x6557c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657061u);
        recomp_call(c, 0x6557c0u);
    }
    c->eip = 0x65705cu; recomp_jump(c, 0x657061u); return;
}
__attribute__((noinline)) void fn_00657061(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00657061 MOV EDX,dword ptr [ESI] */
    {   /* 00657063 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657065 MOV ECX,ESI */
    wr8((c->r[6] + 0x719u), (uint8_t)(0x1u));  /* 00657067 MOV byte ptr [ESI + 0x719],0x1 */
    {   /* 0065706e CALL dword ptr [EDX + 0x1bc] */
        uint32_t t_ = rd32((c->r[2] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x657074u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65706eu; recomp_jump(c, 0x657074u); return;
}
__attribute__((noinline)) void fn_00657074(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00657074 MOV ECX,ESI */
    {   /* 00657076 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x657077u; recomp_jump(c, 0x5fecf0u); return;  /* 00657077 JMP 0x5fecf0 */
}
__attribute__((noinline)) void fn_00657080(X86 *RECOMP_CTX c) {
    {   /* 00657080 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 00657081 MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 00657085 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657086 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00657087 MOV ESI,ECX */
    {   /* 00657089 CALL 0x5fefc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65708eu);
        recomp_call(c, 0x5fefc0u);
    }
    c->eip = 0x657089u; recomp_jump(c, 0x65708eu); return;
}
__attribute__((noinline)) void fn_0065708e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0065708e MOV EAX,dword ptr [0xad7800] */
    c->r[0] = rd32((c->r[0] + 0x48u));  /* 00657093 MOV EAX,dword ptr [EAX + 0x48] */
    {   /* 00657096 CMP EAX,0x1ffff080 */
        uint32_t a_ = c->r[0], b_ = 0x1ffff080u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65709bu; recomp_jump(c, 0x6570a8u); return; }  /* 0065709b JE 0x6570a8 */
    c->eip = 0x65709bu; recomp_jump(c, 0x65709du); return;
}
__attribute__((noinline)) void fn_0065709d(X86 *RECOMP_CTX c) {
    {   /* 0065709d CMP EAX,0x7ffff080 */
        uint32_t a_ = c->r[0], b_ = 0x7ffff080u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6570a2u; recomp_jump(c, 0x657203u); return; }  /* 006570a2 JNE 0x657203 */
    c->eip = 0x6570a2u; recomp_jump(c, 0x6570a8u); return;
}
__attribute__((noinline)) void fn_006570a8(X86 *RECOMP_CTX c) {
    {   /* 006570a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006570a9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae4724u, (uint32_t)(c->r[3]));  /* 006570ab MOV dword ptr [0xae4724],EBX */
    c->r[0] = rd32((c->r[6] + 0x5b0u));  /* 006570b1 MOV EAX,dword ptr [ESI + 0x5b0] */
    {   /* 006570b7 CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae4720u, (uint32_t)(c->r[3]));  /* 006570b9 MOV dword ptr [0xae4720],EBX */
    wr32((c->r[6] + 0x79cu), (uint32_t)(0xffffffffu));  /* 006570bf MOV dword ptr [ESI + 0x79c],0xffffffff */
    wr8(0xae475eu, (uint8_t)((uint8_t)c->r[3]));  /* 006570c9 MOV byte ptr [0xae475e],BL */
    wr8(0xae475du, (uint8_t)((uint8_t)c->r[3]));  /* 006570cf MOV byte ptr [0xae475d],BL */
    wr32(0xae4764u, (uint32_t)(c->r[3]));  /* 006570d5 MOV dword ptr [0xae4764],EBX */
    if (c->eflags_zf) { c->eip = 0x6570dbu; recomp_jump(c, 0x657111u); return; }  /* 006570db JE 0x657111 */
    c->eip = 0x6570dbu; recomp_jump(c, 0x6570ddu); return;
}
__attribute__((noinline)) void fn_006570dd(X86 *RECOMP_CTX c) {
    {   /* 006570dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006570de CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6570e3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6570deu; recomp_jump(c, 0x6570e3u); return;
}
__attribute__((noinline)) void fn_006570e3(X86 *RECOMP_CTX c) {
    {   /* 006570e3 PUSH 0x54 */
        uint32_t v_ = 0x54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x5b0u), (uint32_t)(c->r[3]));  /* 006570e5 MOV dword ptr [ESI + 0x5b0],EBX */
    {   /* 006570eb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6570f0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6570ebu; recomp_jump(c, 0x6570f0u); return;
}
__attribute__((noinline)) void fn_006570f0(X86 *RECOMP_CTX c) {
    {   /* 006570f0 ADD ESP,0x8 */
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
    wr32((c->r[6] + 0x5b0u), (uint32_t)(c->r[0]));  /* 006570f3 MOV dword ptr [ESI + 0x5b0],EAX */
    {   /* 006570f9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6570fbu; recomp_jump(c, 0x657100u); return;  /* 006570fb JMP 0x657100 */
}
__attribute__((noinline)) void fn_00657100(X86 *RECOMP_CTX c) {
L_00657100: ;
    c->r[1] = rd32((c->r[6] + 0x5b0u));  /* 00657100 MOV ECX,dword ptr [ESI + 0x5b0] */
    wr32((c->r[0] + c->r[1]), (uint32_t)(c->r[3]));  /* 00657106 MOV dword ptr [EAX + ECX*0x1],EBX */
    {   /* 00657109 ADD EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    {   /* 0065710c CMP EAX,0x54 */
        uint32_t a_ = c->r[0], b_ = 0x54u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x00657100u); }  /* 0065710f JL 0x657100 */
    c->eip = 0x65710fu; recomp_jump(c, 0x657111u); return;
}
__attribute__((noinline)) void fn_00657111(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5acu));  /* 00657111 MOV ECX,dword ptr [ESI + 0x5ac] */
    {   /* 00657117 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657119u; recomp_jump(c, 0x657135u); return; }  /* 00657119 JE 0x657135 */
    c->eip = 0x657119u; recomp_jump(c, 0x65711bu); return;
}
__attribute__((noinline)) void fn_0065711b(X86 *RECOMP_CTX c) {
    {   /* 0065711b CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x657120u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x65711bu; recomp_jump(c, 0x657120u); return;
}
__attribute__((noinline)) void fn_00657120(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5acu));  /* 00657120 MOV EDX,dword ptr [ESI + 0x5ac] */
    {   /* 00657126 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657127 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65712cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x657127u; recomp_jump(c, 0x65712cu); return;
}
__attribute__((noinline)) void fn_0065712c(X86 *RECOMP_CTX c) {
    {   /* 0065712c ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x5acu), (uint32_t)(c->r[3]));  /* 0065712f MOV dword ptr [ESI + 0x5ac],EBX */
    c->eip = 0x65712fu; recomp_jump(c, 0x657135u); return;
}
__attribute__((noinline)) void fn_00657135(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4860u);  /* 00657135 MOV EAX,dword ptr [0xae4860] */
    {   /* 0065713a CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065713c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x65713du; recomp_jump(c, 0x657157u); return; }  /* 0065713d JE 0x657157 */
    c->eip = 0x65713du; recomp_jump(c, 0x65713fu); return;
}
__attribute__((noinline)) void fn_0065713f(X86 *RECOMP_CTX c) {
    ;  /* 0065713f NOP */
    c->eip = 0x65713fu; recomp_jump(c, 0x657140u); return;
}
__attribute__((noinline)) void fn_00657140(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 00657140 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 00657143 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657144 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657149u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x657144u; recomp_jump(c, 0x657149u); return;
}
__attribute__((noinline)) void fn_00657149(X86 *RECOMP_CTX c) {
    {   /* 00657149 ADD ESP,0x4 */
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
    {   /* 0065714c CMP EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0065714e MOV EAX,EDI */
    wr32(0xae4860u, (uint32_t)(c->r[0]));  /* 00657150 MOV dword ptr [0xae4860],EAX */
    if (!c->eflags_zf) { c->eip = 0x657155u; recomp_jump(c, 0x657140u); return; }  /* 00657155 JNE 0x657140 */
    c->eip = 0x657155u; recomp_jump(c, 0x657157u); return;
}
__attribute__((noinline)) void fn_00657157(X86 *RECOMP_CTX c) {
    wr32(0xae485cu, (uint32_t)(c->r[3]));  /* 00657157 MOV dword ptr [0xae485c],EBX */
    c->r[0] = rd32((c->r[6] + 0x1e4u));  /* 0065715d MOV EAX,dword ptr [ESI + 0x1e4] */
    {   /* 00657163 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657164 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657165 CALL 0x677c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x65716au);
        recomp_call(c, 0x677c50u);
    }
    c->eip = 0x657165u; recomp_jump(c, 0x65716au); return;
}
__attribute__((noinline)) void fn_0065716a(X86 *RECOMP_CTX c) {
    {   /* 0065716a ADD ESP,0x8 */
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
    {   /* 0065716d TEST EBP,0x2000000 */
        uint32_t r_ = (c->r[5] & 0x2000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657173u; recomp_jump(c, 0x657185u); return; }  /* 00657173 JE 0x657185 */
    c->eip = 0x657173u; recomp_jump(c, 0x657175u); return;
}
__attribute__((noinline)) void fn_00657175(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5ccu));  /* 00657175 MOV ECX,dword ptr [ESI + 0x5cc] */
    {   /* 0065717b CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65717du; recomp_jump(c, 0x657185u); return; }  /* 0065717d JE 0x657185 */
    c->eip = 0x65717du; recomp_jump(c, 0x65717fu); return;
}
__attribute__((noinline)) void fn_0065717f(X86 *RECOMP_CTX c) {
    {   /* 0065717f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657180 CALL 0x46c8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657185u);
        recomp_call(c, 0x46c8b0u);
    }
    c->eip = 0x657180u; recomp_jump(c, 0x657185u); return;
}
__attribute__((noinline)) void fn_00657185(X86 *RECOMP_CTX c) {
    {   /* 00657185 CALL dword ptr [0x9eb0bc] */
        uint32_t t_ = rd32(0x9eb0bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x65718bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657185u; recomp_jump(c, 0x65718bu); return;
}
__attribute__((noinline)) void fn_0065718b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065718b MOV ECX,ESI */
    wr32((c->r[6] + 0x70cu), (uint32_t)(c->r[0]));  /* 0065718d MOV dword ptr [ESI + 0x70c],EAX */
    {   /* 00657193 CALL 0x653aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657198u);
        recomp_call(c, 0x653aa0u);
    }
    c->eip = 0x657193u; recomp_jump(c, 0x657198u); return;
}
__attribute__((noinline)) void fn_00657198(X86 *RECOMP_CTX c) {
    {   /* 00657198 CMP dword ptr [ESI + 0x780],EBX */
        uint32_t ad_ = (c->r[6] + 0x780u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65719eu; recomp_jump(c, 0x6571beu); return; }  /* 0065719e JE 0x6571be */
    c->eip = 0x65719eu; recomp_jump(c, 0x6571a0u); return;
}
__attribute__((noinline)) void fn_006571a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x780u));  /* 006571a0 MOV EAX,dword ptr [ESI + 0x780] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 006571a6 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 006571a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006571aa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6571afu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6571aau; recomp_jump(c, 0x6571afu); return;
}
__attribute__((noinline)) void fn_006571af(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006571af MOV EAX,EDI */
    {   /* 006571b1 ADD ESP,0x4 */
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
    {   /* 006571b4 CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x780u), (uint32_t)(c->r[7]));  /* 006571b6 MOV dword ptr [ESI + 0x780],EDI */
    if (!c->eflags_zf) { c->eip = 0x6571bcu; recomp_jump(c, 0x6571a0u); return; }  /* 006571bc JNE 0x6571a0 */
    c->eip = 0x6571bcu; recomp_jump(c, 0x6571beu); return;
}
__attribute__((noinline)) void fn_006571be(X86 *RECOMP_CTX c) {
    {   /* 006571be PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006571c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x77cu), (uint32_t)(c->r[3]));  /* 006571c1 MOV dword ptr [ESI + 0x77c],EBX */
    {   /* 006571c7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6571ccu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x6571c7u; recomp_jump(c, 0x6571ccu); return;
}
__attribute__((noinline)) void fn_006571cc(X86 *RECOMP_CTX c) {
    {   /* 006571cc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006571ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x10cu), (uint32_t)(c->r[3]));  /* 006571cf MOV dword ptr [EAX + 0x10c],EBX */
    {   /* 006571d5 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6571dau);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x6571d5u; recomp_jump(c, 0x6571dau); return;
}
__attribute__((noinline)) void fn_006571da(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x110u), (uint32_t)(c->r[3]));  /* 006571da MOV dword ptr [EAX + 0x110],EBX */
    c->r[1] = rd32(0xaddd80u);  /* 006571e0 MOV ECX,dword ptr [0xaddd80] */
    {   /* 006571e6 ADD ESP,0x10 */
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
    {   /* 006571e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 006571ea MOV ECX,dword ptr [0xad76b4] */
    {   /* 006571f0 CALL 0x4438c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6571f5u);
        recomp_call(c, 0x4438c0u);
    }
    c->eip = 0x6571f0u; recomp_jump(c, 0x6571f5u); return;
}
__attribute__((noinline)) void fn_006571f5(X86 *RECOMP_CTX c) {
    {   /* 006571f5 CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006571f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6571f8u; recomp_jump(c, 0x657202u); return; }  /* 006571f8 JE 0x657202 */
    c->eip = 0x6571f8u; recomp_jump(c, 0x6571fau); return;
}
__attribute__((noinline)) void fn_006571fa(X86 *RECOMP_CTX c) {
    {   /* 006571fa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006571fb MOV ECX,EAX */
    {   /* 006571fd CALL 0x5116f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657202u);
        recomp_call(c, 0x5116f0u);
    }
    c->eip = 0x6571fdu; recomp_jump(c, 0x657202u); return;
}
__attribute__((noinline)) void fn_00657202(X86 *RECOMP_CTX c) {
    {   /* 00657202 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x657202u; recomp_jump(c, 0x657203u); return;
}
__attribute__((noinline)) void fn_00657203(X86 *RECOMP_CTX c) {
    {   /* 00657203 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00657204 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00657205 RET 0x4 */
}
__attribute__((noinline)) void fn_00657210(X86 *RECOMP_CTX c) {
    {   /* 00657210 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00657211 MOV EBP,ESP */
    {   /* 00657213 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657216 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657218 PUSH 0x984dbe */
        uint32_t v_ = 0x984dbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0065721d MOV EAX,dword ptr FS:[0x0] */
    {   /* 00657223 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00657224 MOV dword ptr FS:[0x0],ESP */
    {   /* 0065722b SUB ESP,0x158 */
        uint32_t a_ = c->r[4], b_ = 0x158u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4794u)) & 0xffu);  /* 00657231 MOV AL,byte ptr [0xae4794] */
    {   /* 00657236 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657238 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657239 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065723a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0065723b MOV EDI,dword ptr [EBP + 0x8] */
    c->r[6] = c->r[1];  /* 0065723e MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x657240u; recomp_jump(c, 0x657264u); return; }  /* 00657240 JNE 0x657264 */
    c->eip = 0x657240u; recomp_jump(c, 0x657242u); return;
}
__attribute__((noinline)) void fn_00657242(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00657242 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00657244 MOV ECX,EDI */
    {   /* 00657246 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65724cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657246u; recomp_jump(c, 0x65724cu); return;
}
__attribute__((noinline)) void fn_0065724c(X86 *RECOMP_CTX c) {
    {   /* 0065724c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65724eu; recomp_jump(c, 0x657264u); return; }  /* 0065724e JE 0x657264 */
    c->eip = 0x65724eu; recomp_jump(c, 0x657250u); return;
}
__attribute__((noinline)) void fn_00657250(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00657250 MOV EDX,dword ptr [EDI] */
    {   /* 00657252 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00657254 MOV ECX,EDI */
    {   /* 00657256 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x65725cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657256u; recomp_jump(c, 0x65725cu); return;
}
__attribute__((noinline)) void fn_0065725c(X86 *RECOMP_CTX c) {
    {   /* 0065725c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65725eu; recomp_jump(c, 0x657974u); return; }  /* 0065725e JE 0x657974 */
    c->eip = 0x65725eu; recomp_jump(c, 0x657264u); return;
}
__attribute__((noinline)) void fn_00657264(X86 *RECOMP_CTX c) {
    {   /* 00657264 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657266u; recomp_jump(c, 0x657974u); return; }  /* 00657266 JE 0x657974 */
    c->eip = 0x657266u; recomp_jump(c, 0x65726cu); return;
}
__attribute__((noinline)) void fn_0065726c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065726c MOV ECX,EDI */
    {   /* 0065726e CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657273u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65726eu; recomp_jump(c, 0x657273u); return;
}
__attribute__((noinline)) void fn_00657273(X86 *RECOMP_CTX c) {
    {   /* 00657273 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657275u; recomp_jump(c, 0x657974u); return; }  /* 00657275 JE 0x657974 */
    c->eip = 0x657275u; recomp_jump(c, 0x65727bu); return;
}
__attribute__((noinline)) void fn_0065727b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0065727b MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0065727d MOV ECX,EDI */
    {   /* 0065727f CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x657285u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65727fu; recomp_jump(c, 0x657285u); return;
}
__attribute__((noinline)) void fn_00657285(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00657285 MOV EBX,EAX */
    {   /* 00657287 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657288 CALL 0x479120 */
        c->r[4] -= 4; wr32(c->r[4], 0x65728du);
        recomp_call(c, 0x479120u);
    }
    c->eip = 0x657288u; recomp_jump(c, 0x65728du); return;
}
__attribute__((noinline)) void fn_0065728d(X86 *RECOMP_CTX c) {
    {   /* 0065728d ADD ESP,0x4 */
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
    {   /* 00657290 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00657292 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x657296u; recomp_jump(c, 0x657953u); return; }  /* 00657296 JE 0x657953 */
    c->eip = 0x657296u; recomp_jump(c, 0x65729cu); return;
}
__attribute__((noinline)) void fn_0065729c(X86 *RECOMP_CTX c) {
    {   /* 0065729c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065729d CALL 0x718ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6572a2u);
        recomp_call(c, 0x718ab0u);
    }
    c->eip = 0x65729du; recomp_jump(c, 0x6572a2u); return;
}
__attribute__((noinline)) void fn_006572a2(X86 *RECOMP_CTX c) {
    {   /* 006572a2 ADD ESP,0x4 */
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
    {   /* 006572a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6572a7u; recomp_jump(c, 0x6572b1u); return; }  /* 006572a7 JE 0x6572b1 */
    c->eip = 0x6572a7u; recomp_jump(c, 0x6572a9u); return;
}
__attribute__((noinline)) void fn_006572a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006572a9 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 006572ac AND EAX,0x8 */
        uint32_t r_ = (c->r[0] & 0x8u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6572afu; recomp_jump(c, 0x6572c4u); return; }  /* 006572af JNE 0x6572c4 */
    c->eip = 0x6572afu; recomp_jump(c, 0x6572b1u); return;
}
__attribute__((noinline)) void fn_006572b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006572b1 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006572b3 MOV ECX,EDI */
    {   /* 006572b5 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x6572bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6572b5u; recomp_jump(c, 0x6572bbu); return;
}
__attribute__((noinline)) void fn_006572bb(X86 *RECOMP_CTX c) {
    {   /* 006572bb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xfu), (uint8_t)(0x0u));  /* 006572bd MOV byte ptr [ESP + 0xf],0x0 */
    if (c->eflags_zf) { c->eip = 0x6572c2u; recomp_jump(c, 0x6572c9u); return; }  /* 006572c2 JE 0x6572c9 */
    c->eip = 0x6572c2u; recomp_jump(c, 0x6572c4u); return;
}
__attribute__((noinline)) void fn_006572c4(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xfu), (uint8_t)(0x1u));  /* 006572c4 MOV byte ptr [ESP + 0xf],0x1 */
    c->eip = 0x6572c4u; recomp_jump(c, 0x6572c9u); return;
}
__attribute__((noinline)) void fn_006572c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 006572c9 MOV ECX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 006572cc MOV EAX,dword ptr [EBP + 0xc] */
    wr32((c->r[6] + 0x584u), (uint32_t)(c->r[1]));  /* 006572cf MOV dword ptr [ESI + 0x584],ECX */
    c->r[1] = (c->r[4] + 0x50u);  /* 006572d5 LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[6] + 0x578u), (uint32_t)(c->r[7]));  /* 006572d9 MOV dword ptr [ESI + 0x578],EDI */
    wr32((c->r[6] + 0x57cu), (uint32_t)(c->r[0]));  /* 006572df MOV dword ptr [ESI + 0x57c],EAX */
    {   /* 006572e5 CALL 0x478770 */
        c->r[4] -= 4; wr32(c->r[4], 0x6572eau);
        recomp_call(c, 0x478770u);
    }
    c->eip = 0x6572e5u; recomp_jump(c, 0x6572eau); return;
}
__attribute__((noinline)) void fn_006572ea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 006572ea MOV AL,byte ptr [ESP + 0xf] */
    {   /* 006572ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 006572f0 MOV dword ptr [ESP + 0x2c],0x0 */
    c->r[0] = (c->r[4] + 0xd0u);  /* 006572f8 LEA EAX,dword ptr [ESP + 0xd0] */
    if (c->eflags_zf) { c->eip = 0x6572ffu; recomp_jump(c, 0x657312u); return; }  /* 006572ff JE 0x657312 */
    c->eip = 0x6572ffu; recomp_jump(c, 0x657301u); return;
}
__attribute__((noinline)) void fn_00657301(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2cu);  /* 00657301 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 00657305 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657306 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657307 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657308 CALL 0x7360c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65730du);
        recomp_call(c, 0x7360c0u);
    }
    c->eip = 0x657308u; recomp_jump(c, 0x65730du); return;
}
__attribute__((noinline)) void fn_0065730d(X86 *RECOMP_CTX c) {
    {   /* 0065730d ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->eip = 0x657310u; recomp_jump(c, 0x65732cu); return;  /* 00657310 JMP 0x65732c */
}
__attribute__((noinline)) void fn_00657312(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00657312 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32(c->r[1]);  /* 00657316 MOV EDX,dword ptr [ECX] */
    {   /* 00657318 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657319 CALL dword ptr [EDX + 0xa8] */
        uint32_t t_ = rd32((c->r[2] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65731fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657319u; recomp_jump(c, 0x65731fu); return;
}
__attribute__((noinline)) void fn_0065731f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0065731f MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00657323 CALL 0x4765c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657328u);
        recomp_call(c, 0x4765c0u);
    }
    c->eip = 0x657323u; recomp_jump(c, 0x657328u); return;
}
__attribute__((noinline)) void fn_00657328(X86 *RECOMP_CTX c) {
    {   /* 00657328 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x657328u; recomp_jump(c, 0x65732cu); return;
}
__attribute__((noinline)) void fn_0065732c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x94u);  /* 0065732c LEA ECX,dword ptr [ESP + 0x94] */
    {   /* 00657333 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x48u);  /* 00657334 LEA EDX,dword ptr [ESP + 0x48] */
    {   /* 00657338 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657339 MOV ECX,ESI */
    {   /* 0065733b CALL 0x5ddf40 */
        c->r[4] -= 4; wr32(c->r[4], 0x657340u);
        recomp_call(c, 0x5ddf40u);
    }
    c->eip = 0x65733bu; recomp_jump(c, 0x657340u); return;
}
__attribute__((noinline)) void fn_00657340(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00657340 MOV ECX,EDI */
    {   /* 00657342 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657347u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x657342u; recomp_jump(c, 0x657347u); return;
}
__attribute__((noinline)) void fn_00657347(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00657347 MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 00657349 MOV ECX,EDI */
    {   /* 0065734b CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x657350u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x65734bu; recomp_jump(c, 0x657350u); return;
}
__attribute__((noinline)) void fn_00657350(X86 *RECOMP_CTX c) {
    {   /* 00657350 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657352u; recomp_jump(c, 0x657360u); return; }  /* 00657352 JE 0x657360 */
    c->eip = 0x657352u; recomp_jump(c, 0x657354u); return;
}
__attribute__((noinline)) void fn_00657354(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x28u);  /* 00657354 LEA ECX,dword ptr [EDI + 0x28] */
    {   /* 00657357 CALL 0x420ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65735cu);
        recomp_call(c, 0x420ff0u);
    }
    c->eip = 0x657357u; recomp_jump(c, 0x65735cu); return;
}
__attribute__((noinline)) void fn_0065735c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065735c MOV EDI,EAX */
    c->eip = 0x65735eu; recomp_jump(c, 0x657366u); return;  /* 0065735e JMP 0x657366 */
}
__attribute__((noinline)) void fn_00657360(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xadb194u);  /* 00657360 MOV EDI,dword ptr [0xadb194] */
    c->eip = 0x657360u; recomp_jump(c, 0x657366u); return;
}
__attribute__((noinline)) void fn_00657366(X86 *RECOMP_CTX c) {
    {   /* 00657366 CMP dword ptr [ESI + 0x57c],0x1 */
        uint32_t ad_ = (c->r[6] + 0x57cu);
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
    if (!c->eflags_zf) { c->eip = 0x65736du; recomp_jump(c, 0x657529u); return; }  /* 0065736d JNE 0x657529 */
    c->eip = 0x65736du; recomp_jump(c, 0x657373u); return;
}
__attribute__((noinline)) void fn_00657373(X86 *RECOMP_CTX c) {
    {   /* 00657373 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657375u; recomp_jump(c, 0x657529u); return; }  /* 00657375 JE 0x657529 */
    c->eip = 0x657375u; recomp_jump(c, 0x65737bu); return;
}
__attribute__((noinline)) void fn_0065737b(X86 *RECOMP_CTX c) {
    {   /* 0065737b CALL 0x56ca90 */
        c->r[4] -= 4; wr32(c->r[4], 0x657380u);
        recomp_call(c, 0x56ca90u);
    }
    c->eip = 0x65737bu; recomp_jump(c, 0x657380u); return;
}
__attribute__((noinline)) void fn_00657380(X86 *RECOMP_CTX c) {
    {   /* 00657380 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657382u; recomp_jump(c, 0x657402u); return; }  /* 00657382 JE 0x657402 */
    c->eip = 0x657382u; recomp_jump(c, 0x657384u); return;
}
__attribute__((noinline)) void fn_00657384(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadc3c0u);  /* 00657384 MOV EAX,dword ptr [0xadc3c0] */
    {   /* 00657389 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65738bu; recomp_jump(c, 0x657402u); return; }  /* 0065738b JE 0x657402 */
    c->eip = 0x65738bu; recomp_jump(c, 0x65738du); return;
}
__attribute__((noinline)) void fn_0065738d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 0065738d LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00657391 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657392 CALL 0x56c9e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657397u);
        recomp_call(c, 0x56c9e0u);
    }
    c->eip = 0x657392u; recomp_jump(c, 0x657397u); return;
}
__attribute__((noinline)) void fn_00657397(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00657397 MOV ECX,dword ptr [0xad7800] */
    {   /* 0065739d ADD ESP,0x4 */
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
    {   /* 006573a0 CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6573a5u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x6573a0u; recomp_jump(c, 0x6573a5u); return;
}
__attribute__((noinline)) void fn_006573a5(X86 *RECOMP_CTX c) {
    {   /* 006573a5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6573a7u; recomp_jump(c, 0x6573dcu); return; }  /* 006573a7 JNE 0x6573dc */
    c->eip = 0x6573a7u; recomp_jump(c, 0x6573a9u); return;
}
__attribute__((noinline)) void fn_006573a9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 006573a9 FLD float ptr [ESP + 0x38] */
    c->r[1] = (c->r[4] + 0x14u);  /* 006573ad LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006573b1 FSUB float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006573b5 FLD float ptr [ESP + 0x34] */
    {   /* 006573b9 FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 006573bd FLD float ptr [ESP + 0x30] */
    {   /* 006573c1 FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006573c5 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006573c9 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006573cd FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006573d1 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6573d6u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x6573d1u; recomp_jump(c, 0x6573d6u); return;
}
__attribute__((noinline)) void fn_006573d6(X86 *RECOMP_CTX c) {
    {   /* 006573d6 FSTP float ptr [ESI + 0x584] */
        wrf32((c->r[6] + 0x584u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x6573d6u; recomp_jump(c, 0x6573dcu); return;
}
__attribute__((noinline)) void fn_006573dc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 006573dc LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006573e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 006573e1 LEA ECX,dword ptr [ESP + 0x74] */
    {   /* 006573e5 CALL 0x4764e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6573eau);
        recomp_call(c, 0x4764e0u);
    }
    c->eip = 0x6573e5u; recomp_jump(c, 0x6573eau); return;
}
__attribute__((noinline)) void fn_006573ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadc3c0u);  /* 006573ea MOV EAX,dword ptr [0xadc3c0] */
    {   /* 006573ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6573f1u; recomp_jump(c, 0x6573fbu); return; }  /* 006573f1 JE 0x6573fb */
    c->eip = 0x6573f1u; recomp_jump(c, 0x6573f3u); return;
}
__attribute__((noinline)) void fn_006573f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006573f3 MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x6573f6u; recomp_jump(c, 0x657632u); return;  /* 006573f6 JMP 0x657632 */
}
__attribute__((noinline)) void fn_006573fb(X86 *RECOMP_CTX c) {
    {   /* 006573fb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6573fdu; recomp_jump(c, 0x657632u); return;  /* 006573fd JMP 0x657632 */
}
__attribute__((noinline)) void fn_00657402(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xe0u);  /* 00657402 LEA ECX,dword ptr [ESP + 0xe0] */
    {   /* 00657409 CALL 0x4ea280 */
        c->r[4] -= 4; wr32(c->r[4], 0x65740eu);
        recomp_call(c, 0x4ea280u);
    }
    c->eip = 0x657409u; recomp_jump(c, 0x65740eu); return;
}
__attribute__((noinline)) void fn_0065740e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x20u);  /* 0065740e LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 00657412 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657413 MOV ECX,ESI */
    {   /* 00657415 CALL 0x646350 */
        c->r[4] -= 4; wr32(c->r[4], 0x65741au);
        recomp_call(c, 0x646350u);
    }
    c->eip = 0x657415u; recomp_jump(c, 0x65741au); return;
}
__attribute__((noinline)) void fn_0065741a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x2u)));  /* 0065741a MOVZX EAX,word ptr [EAX + 0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0065741e SHL EAX,0x10 */
    {   /* 00657421 OR EAX,0x19 */
        uint32_t r_ = (c->r[0] | 0x19u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[0]));  /* 00657424 MOV dword ptr [ESP + 0x104],EAX */
    c->r[0] = (c->r[4] + 0x44u);  /* 0065742b LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 0065742f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xe4u);  /* 00657430 LEA ECX,dword ptr [ESP + 0xe4] */
    {   /* 00657437 CALL 0x4ee410 */
        c->r[4] -= 4; wr32(c->r[4], 0x65743cu);
        recomp_call(c, 0x4ee410u);
    }
    c->eip = 0x657437u; recomp_jump(c, 0x65743cu); return;
}
__attribute__((noinline)) void fn_0065743c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x584u));  /* 0065743c MOV ECX,dword ptr [ESI + 0x584] */
    fpush(c, (double)rdf32((c->r[4] + 0x9cu)));  /* 00657442 FLD float ptr [ESP + 0x9c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00657449 MOV dword ptr [ESP + 0x10],ECX */
    c->r[2] = (c->r[4] + 0x14u);  /* 0065744d LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 00657451 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00657455 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x9cu)));  /* 00657456 FLD float ptr [ESP + 0x9c] */
    c->r[1] = (c->r[4] + 0xe4u);  /* 0065745d LEA ECX,dword ptr [ESP + 0xe4] */
    {   /* 00657464 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x98u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00657473 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00657477 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065747b FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065747f CALL 0x64b1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657484u);
        recomp_call(c, 0x64b1b0u);
    }
    c->eip = 0x65747fu; recomp_jump(c, 0x657484u); return;
}
__attribute__((noinline)) void fn_00657484(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00657484 MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0xe0u);  /* 00657486 LEA ECX,dword ptr [ESP + 0xe0] */
    {   /* 0065748d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0065748e MOV ECX,EDI */
    {   /* 00657490 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x657496u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657490u; recomp_jump(c, 0x657496u); return;
}
__attribute__((noinline)) void fn_00657496(X86 *RECOMP_CTX c) {
    {   /* 00657496 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657498u; recomp_jump(c, 0x657529u); return; }  /* 00657498 JE 0x657529 */
    c->eip = 0x657498u; recomp_jump(c, 0x65749eu); return;
}
__attribute__((noinline)) void fn_0065749e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xe0u);  /* 0065749e LEA ECX,dword ptr [ESP + 0xe0] */
    {   /* 006574a5 CALL 0x6f4be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6574aau);
        recomp_call(c, 0x6f4be0u);
    }
    c->eip = 0x6574a5u; recomp_jump(c, 0x6574aau); return;
}
__attribute__((noinline)) void fn_006574aa(X86 *RECOMP_CTX c) {
    {   /* 006574aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6574acu; recomp_jump(c, 0x657529u); return; }  /* 006574ac JE 0x657529 */
    c->eip = 0x6574acu; recomp_jump(c, 0x6574aeu); return;
}
__attribute__((noinline)) void fn_006574ae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x124u)));  /* 006574ae FLD float ptr [ESP + 0x124] */
    c->r[2] = (c->r[4] + 0x14u);  /* 006574b5 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006574b9 FMUL float ptr [ESI + 0x584] */
        double v_ = (double)rdf32((c->r[6] + 0x584u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006574bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 006574c0 LEA ECX,dword ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 006574c4 MOV dword ptr [ESP + 0x58],EAX */
    wrf32((c->r[6] + 0x584u), fto_float(c, ST(c, 0)));  /* 006574c8 FST float ptr [ESI + 0x584] */
    fpush(c, (double)rdf32((c->r[4] + 0xa0u)));  /* 006574ce FLD float ptr [ESP + 0xa0] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006574d5 FMUL ST1 */
    {   /* 006574d7 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x9cu)));  /* 006574db FLD float ptr [ESP + 0x9c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006574e2 FMUL ST1 */
    {   /* 006574e4 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x98u)));  /* 006574e8 FLD float ptr [ESP + 0x98] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006574ef FMUL ST1 */
    {   /* 006574f1 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006574f5 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0065750f FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00657513 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00657517 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065751b CALL 0x4764e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657520u);
        recomp_call(c, 0x4764e0u);
    }
    c->eip = 0x65751bu; recomp_jump(c, 0x657520u); return;
}
__attribute__((noinline)) void fn_00657520(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 00657520 MOV EAX,dword ptr [ESP + 0x54] */
    c->eip = 0x657524u; recomp_jump(c, 0x657636u); return;  /* 00657524 JMP 0x657636 */
}
__attribute__((noinline)) void fn_00657529(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xd0u);  /* 00657529 LEA EAX,dword ptr [ESP + 0xd0] */
    {   /* 00657530 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 00657531 LEA ECX,dword ptr [ESP + 0x74] */
    {   /* 00657535 CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x65753au);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x657535u; recomp_jump(c, 0x65753au); return;
}
__attribute__((noinline)) void fn_0065753a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0065753a MOV AL,byte ptr [ESP + 0xf] */
    {   /* 0065753e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657540u; recomp_jump(c, 0x6575b7u); return; }  /* 00657540 JE 0x6575b7 */
    c->eip = 0x657540u; recomp_jump(c, 0x657542u); return;
}
__attribute__((noinline)) void fn_00657542(X86 *RECOMP_CTX c) {
    {   /* 00657542 PUSH 0xacf7f8 */
        uint32_t v_ = 0xacf7f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00657547 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0065754b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x14cu);  /* 0065754c LEA ECX,dword ptr [EBX + 0x14c] */
    {   /* 00657552 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657557u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x657552u; recomp_jump(c, 0x657557u); return;
}
__attribute__((noinline)) void fn_00657557(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00657557 MOV EDX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00657559 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[2]));  /* 0065755c MOV dword ptr [ESP + 0xc0],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 00657563 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x70u));  /* 00657566 MOV EAX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[1]));  /* 0065756a MOV dword ptr [ESP + 0xc4],ECX */
    c->r[1] = rd32((c->r[4] + 0x74u));  /* 00657571 MOV ECX,dword ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00657575 MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = rd32((c->r[4] + 0x7cu));  /* 00657579 MOV EAX,dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 0065757d MOV dword ptr [ESP + 0x34],ECX */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[2]));  /* 00657581 MOV dword ptr [ESP + 0xc8],EDX */
    c->r[2] = rd32((c->r[4] + 0x78u));  /* 00657588 MOV EDX,dword ptr [ESP + 0x78] */
    {   /* 0065758c MOVAPS XMM0,xmmword ptr [ESP + 0xc0] */
        uint32_t s0_ = rd32((c->r[4] + 0xc0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xc0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xc0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xc0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 00657594 MOV dword ptr [ESP + 0x38],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00657598 MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 0065759c MOVAPS XMM1,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 006575a1 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006575a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006575a6 ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 006575a9 LEA ECX,dword ptr [ESP + 0x74] */
    {   /* 006575ad MOVAPS xmmword ptr [ESP + 0x34],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x34u) + 0u, s0_);
        wr32((c->r[4] + 0x34u) + 4u, s1_);
        wr32((c->r[4] + 0x34u) + 8u, s2_);
        wr32((c->r[4] + 0x34u) + 12u, s3_);
    }
    {   /* 006575b2 CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x6575b7u);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x6575b2u; recomp_jump(c, 0x6575b7u); return;
}
__attribute__((noinline)) void fn_006575b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 006575b7 MOV ECX,dword ptr [0xad7800] */
    {   /* 006575bd CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6575c2u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x6575bdu; recomp_jump(c, 0x6575c2u); return;
}
__attribute__((noinline)) void fn_006575c2(X86 *RECOMP_CTX c) {
    {   /* 006575c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6575c4u; recomp_jump(c, 0x65762bu); return; }  /* 006575c4 JNE 0x65762b */
    c->eip = 0x6575c4u; recomp_jump(c, 0x6575c6u); return;
}
__attribute__((noinline)) void fn_006575c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x74u));  /* 006575c6 MOV EAX,dword ptr [ESP + 0x74] */
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 006575ca MOV ECX,dword ptr [ESP + 0x78] */
    c->r[2] = rd32((c->r[4] + 0x70u));  /* 006575ce MOV EDX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006575d2 MOV dword ptr [ESP + 0x34],EAX */
    c->r[0] = (c->r[4] + 0x30u);  /* 006575d6 LEA EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 006575da MOV dword ptr [ESP + 0x38],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006575de MOV dword ptr [ESP + 0x30],EDX */
    c->r[2] = rd32((c->r[4] + 0x7cu));  /* 006575e2 MOV EDX,dword ptr [ESP + 0x7c] */
    {   /* 006575e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 006575e7 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 006575eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 006575ec MOV dword ptr [ESP + 0x44],EDX */
    {   /* 006575f0 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6575f5u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x6575f0u; recomp_jump(c, 0x6575f5u); return;
}
__attribute__((noinline)) void fn_006575f5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 006575f5 FLD float ptr [ESP + 0x24] */
    {   /* 006575f9 FSUB float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006575fd ADD ESP,0x8 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00657600 FLD float ptr [ESP + 0x18] */
    c->r[1] = (c->r[4] + 0x14u);  /* 00657604 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00657608 FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0065760c FLD float ptr [ESP + 0x14] */
    {   /* 00657610 FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00657614 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00657618 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065761c FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00657620 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657625u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x657620u; recomp_jump(c, 0x657625u); return;
}
__attribute__((noinline)) void fn_00657625(X86 *RECOMP_CTX c) {
    {   /* 00657625 FSTP float ptr [ESI + 0x584] */
        wrf32((c->r[6] + 0x584u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x657625u; recomp_jump(c, 0x65762bu); return;
}
__attribute__((noinline)) void fn_0065762b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0065762b MOV EDX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0065762f MOV EAX,dword ptr [EDX + 0x8] */
    c->eip = 0x65762fu; recomp_jump(c, 0x657632u); return;
}
__attribute__((noinline)) void fn_00657632(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00657632 MOV dword ptr [ESP + 0x54],EAX */
    c->eip = 0x657632u; recomp_jump(c, 0x657636u); return;
}
__attribute__((noinline)) void fn_00657636(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00657636 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 00657639 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0065763b MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x65763du; recomp_jump(c, 0x657935u); return; }  /* 0065763d JE 0x657935 */
    c->eip = 0x65763du; recomp_jump(c, 0x657643u); return;
}
__attribute__((noinline)) void fn_00657643(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x50u));  /* 00657643 MOV ECX,dword ptr [EAX + 0x50] */
    c->r[7] = (c->r[0] + 0x50u);  /* 00657646 LEA EDI,dword ptr [EAX + 0x50] */
    c->r[0] = rd32(c->r[1]);  /* 00657649 MOV EAX,dword ptr [ECX] */
    {   /* 0065764b CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65764eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65764bu; recomp_jump(c, 0x65764eu); return;
}
__attribute__((noinline)) void fn_0065764e(X86 *RECOMP_CTX c) {
    {   /* 0065764e CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657651u; recomp_jump(c, 0x657935u); return; }  /* 00657651 JE 0x657935 */
    c->eip = 0x657651u; recomp_jump(c, 0x657657u); return;
}
__attribute__((noinline)) void fn_00657657(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 00657657 MOV ECX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[1]);  /* 00657659 MOV EDX,dword ptr [ECX] */
    {   /* 0065765b CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65765eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65765bu; recomp_jump(c, 0x65765eu); return;
}
__attribute__((noinline)) void fn_0065765e(X86 *RECOMP_CTX c) {
    {   /* 0065765e CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657661u; recomp_jump(c, 0x657935u); return; }  /* 00657661 JE 0x657935 */
    c->eip = 0x657661u; recomp_jump(c, 0x657667u); return;
}
__attribute__((noinline)) void fn_00657667(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00657667 MOV ECX,ESI */
    {   /* 00657669 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65766eu);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x657669u; recomp_jump(c, 0x65766eu); return;
}
__attribute__((noinline)) void fn_0065766e(X86 *RECOMP_CTX c) {
    {   /* 0065766e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657670u; recomp_jump(c, 0x65769cu); return; }  /* 00657670 JE 0x65769c */
    c->eip = 0x657670u; recomp_jump(c, 0x657672u); return;
}
__attribute__((noinline)) void fn_00657672(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00657672 MOV ECX,EAX */
    {   /* 00657674 CALL 0x71b290 */
        c->r[4] -= 4; wr32(c->r[4], 0x657679u);
        recomp_call(c, 0x71b290u);
    }
    c->eip = 0x657674u; recomp_jump(c, 0x657679u); return;
}
__attribute__((noinline)) void fn_00657679(X86 *RECOMP_CTX c) {
    {   /* 00657679 FMUL float ptr [0x9f2e90] */
        double v_ = (double)rdf32(0x9f2e90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0065767f FADD float ptr [0xa01ef8] */
        double v_ = (double)rdf32(0xa01ef8u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x584u)));  /* 00657685 FCOM float ptr [ESI + 0x584] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065768b FNSTSW AX */
    {   /* 0065768d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x657690u; recomp_jump(c, 0x65769au); return; }  /* 00657690 JNE 0x65769a */
    c->eip = 0x657690u; recomp_jump(c, 0x657692u); return;
}
__attribute__((noinline)) void fn_00657692(X86 *RECOMP_CTX c) {
    {   /* 00657692 FSTP float ptr [ESI + 0x584] */
        wrf32((c->r[6] + 0x584u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x657698u; recomp_jump(c, 0x65769cu); return;  /* 00657698 JMP 0x65769c */
}
__attribute__((noinline)) void fn_0065769a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0065769a FSTP ST0 */
    c->eip = 0x65769au; recomp_jump(c, 0x65769cu); return;
}
__attribute__((noinline)) void fn_0065769c(X86 *RECOMP_CTX c) {
    {   /* 0065769c CMP dword ptr [ESI + 0x57c],0x3 */
        uint32_t ad_ = (c->r[6] + 0x57cu);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6576a3u; recomp_jump(c, 0x65771cu); return; }  /* 006576a3 JNE 0x65771c */
    c->eip = 0x6576a3u; recomp_jump(c, 0x6576a5u); return;
}
__attribute__((noinline)) void fn_006576a5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 006576a5 MOV AL,byte ptr [ESP + 0xf] */
    {   /* 006576a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6576abu; recomp_jump(c, 0x6576e4u); return; }  /* 006576ab JE 0x6576e4 */
    c->eip = 0x6576abu; recomp_jump(c, 0x6576adu); return;
}
__attribute__((noinline)) void fn_006576ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade498u);  /* 006576ad MOV EAX,dword ptr [0xade498] */
    c->r[1] = rd32(0xade410u);  /* 006576b2 MOV ECX,dword ptr [0xade410] */
    c->r[2] = rd32(0xade2c8u);  /* 006576b8 MOV EDX,dword ptr [0xade2c8] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[0]));  /* 006576be MOV dword ptr [ESP + 0x80],EAX */
    c->r[0] = rd32(0xade288u);  /* 006576c5 MOV EAX,dword ptr [0xade288] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 006576ca MOV dword ptr [ESP + 0x84],ECX */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[2]));  /* 006576d1 MOV dword ptr [ESP + 0x8c],EDX */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[0]));  /* 006576d8 MOV dword ptr [ESP + 0x88],EAX */
    c->eip = 0x6576dfu; recomp_jump(c, 0x6577e6u); return;  /* 006576df JMP 0x6577e6 */
}
__attribute__((noinline)) void fn_006576e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade740u);  /* 006576e4 MOV ECX,dword ptr [0xade740] */
    c->r[2] = rd32(0xade6e0u);  /* 006576ea MOV EDX,dword ptr [0xade6e0] */
    c->r[0] = rd32(0xade588u);  /* 006576f0 MOV EAX,dword ptr [0xade588] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[1]));  /* 006576f5 MOV dword ptr [ESP + 0x80],ECX */
    c->r[1] = rd32(0xade280u);  /* 006576fc MOV ECX,dword ptr [0xade280] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[2]));  /* 00657702 MOV dword ptr [ESP + 0x84],EDX */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[0]));  /* 00657709 MOV dword ptr [ESP + 0x8c],EAX */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[1]));  /* 00657710 MOV dword ptr [ESP + 0x88],ECX */
    c->eip = 0x657717u; recomp_jump(c, 0x6577e6u); return;  /* 00657717 JMP 0x6577e6 */
}
__attribute__((noinline)) void fn_0065771c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x578u));  /* 0065771c MOV ECX,dword ptr [ESI + 0x578] */
    c->r[2] = rd32(c->r[1]);  /* 00657722 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 00657724 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0065772c MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 00657734 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65773au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657734u; recomp_jump(c, 0x65773au); return;
}
__attribute__((noinline)) void fn_0065773a(X86 *RECOMP_CTX c) {
    {   /* 0065773a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65773cu; recomp_jump(c, 0x657786u); return; }  /* 0065773c JE 0x657786 */
    c->eip = 0x65773cu; recomp_jump(c, 0x65773eu); return;
}
__attribute__((noinline)) void fn_0065773e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065773e MOV ECX,dword ptr [EDI] */
    {   /* 00657740 CALL 0x72b0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657745u);
        recomp_call(c, 0x72b0f0u);
    }
    c->eip = 0x657740u; recomp_jump(c, 0x657745u); return;
}
__attribute__((noinline)) void fn_00657745(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 00657745 FST float ptr [ESP + 0x10] */
    {   /* 00657749 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065774f FNSTSW AX */
    {   /* 00657751 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x657754u; recomp_jump(c, 0x657777u); return; }  /* 00657754 JNE 0x657777 */
    c->eip = 0x657754u; recomp_jump(c, 0x657756u); return;
}
__attribute__((noinline)) void fn_00657756(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00657756 FLD float ptr [ESP + 0x10] */
    {   /* 0065775a FCOMP float ptr [ESP + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065775e FNSTSW AX */
    {   /* 00657760 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x657763u; recomp_jump(c, 0x657777u); return; }  /* 00657763 JP 0x657777 */
    c->eip = 0x657763u; recomp_jump(c, 0x657765u); return;
}
__attribute__((noinline)) void fn_00657765(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00657765 FLD float ptr [ESP + 0x10] */
    {   /* 00657769 FDIV float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0065776d FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00657773 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x657773u; recomp_jump(c, 0x657777u); return;
}
__attribute__((noinline)) void fn_00657777(X86 *RECOMP_CTX c) {
    {   /* 00657777 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657778 CALL 0x52b3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65777du);
        recomp_call(c, 0x52b3f0u);
    }
    c->eip = 0x657778u; recomp_jump(c, 0x65777du); return;
}
__attribute__((noinline)) void fn_0065777d(X86 *RECOMP_CTX c) {
    {   /* 0065777d FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00657781 ADD ESP,0x4 */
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
    c->eip = 0x657784u; recomp_jump(c, 0x6577b2u); return;  /* 00657784 JMP 0x6577b2 */
}
__attribute__((noinline)) void fn_00657786(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00657786 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[0] = (c->r[4] + 0x28u);  /* 0065778a LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0065778e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065778f CALL 0x48fd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x657794u);
        recomp_call(c, 0x48fd40u);
    }
    c->eip = 0x65778fu; recomp_jump(c, 0x657794u); return;
}
__attribute__((noinline)) void fn_00657794(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00657794 MOV ECX,dword ptr [EAX] */
    {   /* 00657796 AND ECX,0x3f */
        uint32_t r_ = (c->r[1] & 0x3fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657799 CMP CL,0xe */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65779cu; recomp_jump(c, 0x6577aeu); return; }  /* 0065779c JNE 0x6577ae */
    c->eip = 0x65779cu; recomp_jump(c, 0x65779eu); return;
}
__attribute__((noinline)) void fn_0065779e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb534u));  /* 0065779e FLD float ptr [0x9eb534] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3dcccccdu));  /* 006577a4 MOV dword ptr [ESP + 0x20],0x3dcccccd */
    c->eip = 0x6577acu; recomp_jump(c, 0x6577b2u); return;  /* 006577ac JMP 0x6577b2 */
}
__attribute__((noinline)) void fn_006577ae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 006577ae FLD float ptr [ESP + 0x24] */
    c->eip = 0x6577aeu; recomp_jump(c, 0x6577b2u); return;
}
__attribute__((noinline)) void fn_006577b2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006577b2 FLD float ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x80u), (uint32_t)(0x3f000000u));  /* 006577b6 MOV dword ptr [ESP + 0x80],0x3f000000 */
    {   /* 006577c1 FMUL float ptr [0x9f431c] */
        double v_ = (double)rdf32(0x9f431cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x8cu), (uint32_t)(0x3f400000u));  /* 006577c7 MOV dword ptr [ESP + 0x8c],0x3f400000 */
    {   /* 006577d2 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006577d9 FMUL float ptr [0x9eb6b8] */
        double v_ = (double)rdf32(0x9eb6b8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006577df FSTP float ptr [ESP + 0x88] */
        wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x6577dfu; recomp_jump(c, 0x6577e6u); return;
}
__attribute__((noinline)) void fn_006577e6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x70u));  /* 006577e6 MOV EDX,dword ptr [ESP + 0x70] */
    c->r[0] = rd32((c->r[4] + 0x74u));  /* 006577ea MOV EAX,dword ptr [ESP + 0x74] */
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 006577ee MOV ECX,dword ptr [ESP + 0x78] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 006577f2 MOV dword ptr [ESP + 0xa0],EDX */
    c->r[2] = rd32((c->r[4] + 0x7cu));  /* 006577f9 MOV EDX,dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[1]));  /* 006577fd MOV dword ptr [ESP + 0xa8],ECX */
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 00657804 MOV ECX,dword ptr [ESP + 0x64] */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 00657808 MOV dword ptr [ESP + 0xa4],EAX */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[2]));  /* 0065780f MOV dword ptr [ESP + 0xac],EDX */
    c->r[0] = rd32(c->r[7]);  /* 00657816 MOV EAX,dword ptr [EDI] */
    {   /* 00657818 MOVAPS XMM0,xmmword ptr [EAX + 0x40] */
        uint32_t s0_ = rd32((c->r[0] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0065781c MOVAPS XMM1,xmmword ptr [ESP + 0xa0] */
        uint32_t s0_ = rd32((c->r[4] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xa0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 00657824 MOV EAX,dword ptr [ESP + 0x60] */
    c->r[2] = rd32((c->r[4] + 0x68u));  /* 00657828 MOV EDX,dword ptr [ESP + 0x68] */
    {   /* 0065782c SUBPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0065782f MOVAPS xmmword ptr [ESP + 0xa0],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    c->r[7] = rd32(c->r[7]);  /* 00657837 MOV EDI,dword ptr [EDI] */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[1]));  /* 00657839 MOV dword ptr [ESP + 0xb4],ECX */
    c->r[1] = (c->r[4] + 0xa0u);  /* 00657840 LEA ECX,dword ptr [ESP + 0xa0] */
    {   /* 00657847 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[0]));  /* 00657848 MOV dword ptr [ESP + 0xb4],EAX */
    c->r[0] = rd32((c->r[4] + 0x70u));  /* 0065784f MOV EAX,dword ptr [ESP + 0x70] */
    {   /* 00657853 ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657856 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xb8u);  /* 00657857 LEA ECX,dword ptr [ESP + 0xb8] */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[2]));  /* 0065785e MOV dword ptr [ESP + 0xc0],EDX */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[0]));  /* 00657865 MOV dword ptr [ESP + 0xc4],EAX */
    {   /* 0065786c CALL 0x718e40 */
        c->r[4] -= 4; wr32(c->r[4], 0x657871u);
        recomp_call(c, 0x718e40u);
    }
    c->eip = 0x65786cu; recomp_jump(c, 0x657871u); return;
}
__attribute__((noinline)) void fn_00657871(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xb0u);  /* 00657871 LEA EDX,dword ptr [ESP + 0xb0] */
    {   /* 00657878 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 00657879 LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 0065787d CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x657882u);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x65787du; recomp_jump(c, 0x657882u); return;
}
__attribute__((noinline)) void fn_00657882(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x578u));  /* 00657882 MOV ECX,dword ptr [ESI + 0x578] */
    {   /* 00657888 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65788du);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x657888u; recomp_jump(c, 0x65788du); return;
}
__attribute__((noinline)) void fn_0065788d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0065788d MOV ECX,EAX */
    {   /* 0065788f CALL 0x43e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657894u);
        recomp_call(c, 0x43e4f0u);
    }
    c->eip = 0x65788fu; recomp_jump(c, 0x657894u); return;
}
__attribute__((noinline)) void fn_00657894(X86 *RECOMP_CTX c) {
    {   /* 00657894 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657896u; recomp_jump(c, 0x65789fu); return; }  /* 00657896 JE 0x65789f */
    c->eip = 0x657896u; recomp_jump(c, 0x657898u); return;
}
__attribute__((noinline)) void fn_00657898(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00657898 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0065789a MOV ECX,EAX */
    {   /* 0065789c CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x65789fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65789cu; recomp_jump(c, 0x65789fu); return;
}
__attribute__((noinline)) void fn_0065789f(X86 *RECOMP_CTX c) {
    {   /* 0065789f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006578a1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6578a6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6578a1u; recomp_jump(c, 0x6578a6u); return;
}
__attribute__((noinline)) void fn_006578a6(X86 *RECOMP_CTX c) {
    {   /* 006578a6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 006578a9 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 006578ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x16cu), (uint32_t)(0x0u));  /* 006578af MOV dword ptr [ESP + 0x16c],0x0 */
    if (c->eflags_zf) { c->eip = 0x6578bau; recomp_jump(c, 0x6578cau); return; }  /* 006578ba JE 0x6578ca */
    c->eip = 0x6578bau; recomp_jump(c, 0x6578bcu); return;
}
__attribute__((noinline)) void fn_006578bc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 006578bc LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 006578c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006578c1 MOV ECX,EAX */
    {   /* 006578c3 CALL 0x476650 */
        c->r[4] -= 4; wr32(c->r[4], 0x6578c8u);
        recomp_call(c, 0x476650u);
    }
    c->eip = 0x6578c3u; recomp_jump(c, 0x6578c8u); return;
}
__attribute__((noinline)) void fn_006578c8(X86 *RECOMP_CTX c) {
    c->eip = 0x6578c8u; recomp_jump(c, 0x6578ccu); return;  /* 006578c8 JMP 0x6578cc */
}
__attribute__((noinline)) void fn_006578ca(X86 *RECOMP_CTX c) {
    {   /* 006578ca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6578cau; recomp_jump(c, 0x6578ccu); return;
}
__attribute__((noinline)) void fn_006578cc(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x574u);  /* 006578cc LEA EDI,dword ptr [ESI + 0x574] */
    {   /* 006578d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006578d3 MOV ECX,EDI */
    wr32((c->r[4] + 0x170u), (uint32_t)(0xffffffffu));  /* 006578d5 MOV dword ptr [ESP + 0x170],0xffffffff */
    {   /* 006578e0 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x6578e5u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x6578e0u; recomp_jump(c, 0x6578e5u); return;
}
__attribute__((noinline)) void fn_006578e5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 006578e5 MOV EDI,dword ptr [EDI] */
    c->r[1] = rd32((c->r[6] + 0x578u));  /* 006578e7 MOV ECX,dword ptr [ESI + 0x578] */
    c->r[3] = rd32(c->r[7]);  /* 006578ed MOV EBX,dword ptr [EDI] */
    {   /* 006578ef CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6578f4u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x6578efu; recomp_jump(c, 0x6578f4u); return;
}
__attribute__((noinline)) void fn_006578f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006578f4 MOV ECX,EAX */
    {   /* 006578f6 CALL 0x43e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6578fbu);
        recomp_call(c, 0x43e4f0u);
    }
    c->eip = 0x6578f6u; recomp_jump(c, 0x6578fbu); return;
}
__attribute__((noinline)) void fn_006578fb(X86 *RECOMP_CTX c) {
    {   /* 006578fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006578fc MOV ECX,EDI */
    {   /* 006578fe CALL dword ptr [EBX + 0x5c] */
        uint32_t t_ = rd32((c->r[3] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x657901u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6578feu; recomp_jump(c, 0x657901u); return;
}
__attribute__((noinline)) void fn_00657901(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x578u));  /* 00657901 MOV ECX,dword ptr [ESI + 0x578] */
    {   /* 00657907 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65790cu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x657907u; recomp_jump(c, 0x65790cu); return;
}
__attribute__((noinline)) void fn_0065790c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0065790c MOV ECX,EAX */
    {   /* 0065790e CALL 0x43e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657913u);
        recomp_call(c, 0x43e4f0u);
    }
    c->eip = 0x65790eu; recomp_jump(c, 0x657913u); return;
}
__attribute__((noinline)) void fn_00657913(X86 *RECOMP_CTX c) {
    {   /* 00657913 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657915u; recomp_jump(c, 0x657974u); return; }  /* 00657915 JE 0x657974 */
    c->eip = 0x657915u; recomp_jump(c, 0x657917u); return;
}
__attribute__((noinline)) void fn_00657917(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00657917 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 00657919 MOV ECX,EAX */
    {   /* 0065791b CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x65791eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65791bu; recomp_jump(c, 0x65791eu); return;
}
__attribute__((noinline)) void fn_0065791e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 0065791e MOV ECX,dword ptr [ESP + 0x164] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00657925 MOV dword ptr FS:[0x0],ECX */
    {   /* 0065792c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065792d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065792e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065792f MOV ESP,EBP */
    {   /* 00657931 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00657932 RET 0xc */
}
__attribute__((noinline)) void fn_00657935(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00657935 MOV ECX,ESI */
    {   /* 00657937 CALL 0x653aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65793cu);
        recomp_call(c, 0x653aa0u);
    }
    c->eip = 0x657937u; recomp_jump(c, 0x65793cu); return;
}
__attribute__((noinline)) void fn_0065793c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 0065793c MOV ECX,dword ptr [ESP + 0x164] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00657943 MOV dword ptr FS:[0x0],ECX */
    {   /* 0065794a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065794b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065794c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065794d MOV ESP,EBP */
    {   /* 0065794f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00657950 RET 0xc */
}
__attribute__((noinline)) void fn_00657953(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 00657953 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = 0x2u;  /* 00657956 MOV EAX,0x2 */
    {   /* 0065795b CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65795du; recomp_jump(c, 0x657974u); return; }  /* 0065795d JNE 0x657974 */
    c->eip = 0x65795du; recomp_jump(c, 0x65795fu); return;
}
__attribute__((noinline)) void fn_0065795f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x57cu), (uint32_t)(c->r[0]));  /* 0065795f MOV dword ptr [ESI + 0x57c],EAX */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 00657965 MOV EAX,dword ptr [EBP + 0x10] */
    wr32((c->r[6] + 0x578u), (uint32_t)(c->r[7]));  /* 00657968 MOV dword ptr [ESI + 0x578],EDI */
    wr32((c->r[6] + 0x584u), (uint32_t)(c->r[0]));  /* 0065796e MOV dword ptr [ESI + 0x584],EAX */
    c->eip = 0x65796eu; recomp_jump(c, 0x657974u); return;
}
__attribute__((noinline)) void fn_00657974(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 00657974 MOV ECX,dword ptr [ESP + 0x164] */
    {   /* 0065797b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065797c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0065797d MOV dword ptr FS:[0x0],ECX */
    {   /* 00657984 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00657985 MOV ESP,EBP */
    {   /* 00657987 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00657988 RET 0xc */
}
__attribute__((noinline)) void fn_00657990(X86 *RECOMP_CTX c) {
    {   /* 00657990 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00657991 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x57cu));  /* 00657993 MOV EAX,dword ptr [ESI + 0x57c] */
    {   /* 00657999 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65799bu; recomp_jump(c, 0x6579bdu); return; }  /* 0065799b JNE 0x6579bd */
    c->eip = 0x65799bu; recomp_jump(c, 0x65799du); return;
}
__attribute__((noinline)) void fn_0065799d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065799d MOV EAX,dword ptr [ESI] */
    {   /* 0065799f CALL dword ptr [EAX + 0xec] */
        uint32_t t_ = rd32((c->r[0] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x6579a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65799fu; recomp_jump(c, 0x6579a5u); return;
}
__attribute__((noinline)) void fn_006579a5(X86 *RECOMP_CTX c) {
    {   /* 006579a5 FMUL float ptr [0xaddb80] */
        double v_ = (double)rdf32(0xaddb80u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006579ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006579ac MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006579b0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006579b3 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006579b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006579b6 MOV ECX,ESI */
    {   /* 006579b8 CALL 0x657210 */
        c->r[4] -= 4; wr32(c->r[4], 0x6579bdu);
        recomp_call(c, 0x657210u);
    }
    c->eip = 0x6579b8u; recomp_jump(c, 0x6579bdu); return;
}
__attribute__((noinline)) void fn_006579bd(X86 *RECOMP_CTX c) {
    {   /* 006579bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006579be RET 0x4 */
}
__attribute__((noinline)) void fn_006579d0(X86 *RECOMP_CTX c) {
    {   /* 006579d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006579d2 PUSH 0x984b66 */
        uint32_t v_ = 0x984b66u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006579d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006579dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006579de MOV dword ptr FS:[0x0],ESP */
    {   /* 006579e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006579e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006579e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006579e8 MOV EDI,ECX */
    {   /* 006579ea CALL 0x5ff130 */
        c->r[4] -= 4; wr32(c->r[4], 0x6579efu);
        recomp_call(c, 0x5ff130u);
    }
    c->eip = 0x6579eau; recomp_jump(c, 0x6579efu); return;
}
__attribute__((noinline)) void fn_006579ef(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006579ef MOV ESI,EAX */
    {   /* 006579f1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6579f3u; recomp_jump(c, 0x657a6eu); return; }  /* 006579f3 JE 0x657a6e */
    c->eip = 0x6579f3u; recomp_jump(c, 0x6579f5u); return;
}
__attribute__((noinline)) void fn_006579f5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 006579f5 FLD float ptr [ESP + 0x1c] */
    c->r[1] = c->r[6];  /* 006579f9 MOV ECX,ESI */
    {   /* 006579fb FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    {   /* 00657a01 PUSH 0x9fb750 */
        uint32_t v_ = 0x9fb750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00657a06 FNSTSW AX */
    {   /* 00657a08 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x657a0bu; recomp_jump(c, 0x657a14u); return; }  /* 00657a0b JNE 0x657a14 */
    c->eip = 0x657a0bu; recomp_jump(c, 0x657a0du); return;
}
__attribute__((noinline)) void fn_00657a0d(X86 *RECOMP_CTX c) {
    {   /* 00657a0d CALL 0x6f1b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x657a12u);
        recomp_call(c, 0x6f1b20u);
    }
    c->eip = 0x657a0du; recomp_jump(c, 0x657a12u); return;
}
__attribute__((noinline)) void fn_00657a12(X86 *RECOMP_CTX c) {
    c->eip = 0x657a12u; recomp_jump(c, 0x657a6eu); return;  /* 00657a12 JMP 0x657a6e */
}
__attribute__((noinline)) void fn_00657a14(X86 *RECOMP_CTX c) {
    {   /* 00657a14 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x657a19u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x657a14u; recomp_jump(c, 0x657a19u); return;
}
__attribute__((noinline)) void fn_00657a19(X86 *RECOMP_CTX c) {
    {   /* 00657a19 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657a1a PUSH 0xad99e8 */
        uint32_t v_ = 0xad99e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657a1f CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x657a24u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x657a1fu; recomp_jump(c, 0x657a24u); return;
}
__attribute__((noinline)) void fn_00657a24(X86 *RECOMP_CTX c) {
    {   /* 00657a24 ADD ESP,0x8 */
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
    {   /* 00657a27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657a29u; recomp_jump(c, 0x657a34u); return; }  /* 00657a29 JE 0x657a34 */
    c->eip = 0x657a29u; recomp_jump(c, 0x657a2bu); return;
}
__attribute__((noinline)) void fn_00657a2b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00657a2b MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 00657a2f MOV dword ptr [EAX + 0xc],ECX */
    c->eip = 0x657a32u; recomp_jump(c, 0x657a6eu); return;  /* 00657a32 JMP 0x657a6e */
}
__attribute__((noinline)) void fn_00657a34(X86 *RECOMP_CTX c) {
    {   /* 00657a34 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657a36 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657a3bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x657a36u; recomp_jump(c, 0x657a3bu); return;
}
__attribute__((noinline)) void fn_00657a3b(X86 *RECOMP_CTX c) {
    {   /* 00657a3b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00657a3e MOV dword ptr [ESP + 0x8],EAX */
    {   /* 00657a42 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00657a44 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x657a4cu; recomp_jump(c, 0x657a5cu); return; }  /* 00657a4c JE 0x657a5c */
    c->eip = 0x657a4cu; recomp_jump(c, 0x657a4eu); return;
}
__attribute__((noinline)) void fn_00657a4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00657a4e MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00657a52 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00657a53 MOV ECX,EAX */
    {   /* 00657a55 CALL 0x5d1ce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657a5au);
        recomp_call(c, 0x5d1ce0u);
    }
    c->eip = 0x657a55u; recomp_jump(c, 0x657a5au); return;
}
__attribute__((noinline)) void fn_00657a5a(X86 *RECOMP_CTX c) {
    c->eip = 0x657a5au; recomp_jump(c, 0x657a5eu); return;  /* 00657a5a JMP 0x657a5e */
}
__attribute__((noinline)) void fn_00657a5c(X86 *RECOMP_CTX c) {
    {   /* 00657a5c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x657a5cu; recomp_jump(c, 0x657a5eu); return;
}
__attribute__((noinline)) void fn_00657a5e(X86 *RECOMP_CTX c) {
    {   /* 00657a5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657a5f MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00657a61 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 00657a69 CALL 0x6f1920 */
        c->r[4] -= 4; wr32(c->r[4], 0x657a6eu);
        recomp_call(c, 0x6f1920u);
    }
    c->eip = 0x657a69u; recomp_jump(c, 0x657a6eu); return;
}
__attribute__((noinline)) void fn_00657a6e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x5d0u));  /* 00657a6e MOV ESI,dword ptr [EDI + 0x5d0] */
    {   /* 00657a74 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657a76u; recomp_jump(c, 0x657b2au); return; }  /* 00657a76 JE 0x657b2a */
    c->eip = 0x657a76u; recomp_jump(c, 0x657a7cu); return;
}
__attribute__((noinline)) void fn_00657a7c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00657a7c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00657a7e MOV ECX,ESI */
    {   /* 00657a80 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x657a83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657a80u; recomp_jump(c, 0x657a83u); return;
}
__attribute__((noinline)) void fn_00657a83(X86 *RECOMP_CTX c) {
    {   /* 00657a83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657a85u; recomp_jump(c, 0x657a95u); return; }  /* 00657a85 JE 0x657a95 */
    c->eip = 0x657a85u; recomp_jump(c, 0x657a87u); return;
}
__attribute__((noinline)) void fn_00657a87(X86 *RECOMP_CTX c) {
    {   /* 00657a87 CMP EAX,0xb48418 */
        uint32_t a_ = c->r[0], b_ = 0xb48418u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657a8cu; recomp_jump(c, 0x657ac9u); return; }  /* 00657a8c JE 0x657ac9 */
    c->eip = 0x657a8cu; recomp_jump(c, 0x657a8eu); return;
}
__attribute__((noinline)) void fn_00657a8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00657a8e MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00657a91 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x657a93u; recomp_jump(c, 0x657a87u); return; }  /* 00657a93 JNE 0x657a87 */
    c->eip = 0x657a93u; recomp_jump(c, 0x657a95u); return;
}
__attribute__((noinline)) void fn_00657a95(X86 *RECOMP_CTX c) {
    {   /* 00657a95 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x657a95u; recomp_jump(c, 0x657a97u); return;
}
__attribute__((noinline)) void fn_00657a97(X86 *RECOMP_CTX c) {
    {   /* 00657a97 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657a99 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657a9b AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 00657a9d MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x657a9fu; recomp_jump(c, 0x657b2au); return; }  /* 00657a9f JE 0x657b2a */
    c->eip = 0x657a9fu; recomp_jump(c, 0x657aa5u); return;
}
__attribute__((noinline)) void fn_00657aa5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00657aa5 FLD float ptr [ESP + 0x1c] */
    c->r[1] = c->r[6];  /* 00657aa9 MOV ECX,ESI */
    {   /* 00657aab FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    {   /* 00657ab1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00657ab3 FNSTSW AX */
    {   /* 00657ab5 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x657ab8u; recomp_jump(c, 0x657acdu); return; }  /* 00657ab8 JNE 0x657acd */
    c->eip = 0x657ab8u; recomp_jump(c, 0x657abau); return;
}
__attribute__((noinline)) void fn_00657aba(X86 *RECOMP_CTX c) {
    {   /* 00657aba CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x657abfu);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x657abau; recomp_jump(c, 0x657abfu); return;
}
__attribute__((noinline)) void fn_00657abf(X86 *RECOMP_CTX c) {
    {   /* 00657abf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657ac0 MOV ECX,ESI */
    {   /* 00657ac2 CALL 0x4994e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657ac7u);
        recomp_call(c, 0x4994e0u);
    }
    c->eip = 0x657ac2u; recomp_jump(c, 0x657ac7u); return;
}
__attribute__((noinline)) void fn_00657ac7(X86 *RECOMP_CTX c) {
    c->eip = 0x657ac7u; recomp_jump(c, 0x657b15u); return;  /* 00657ac7 JMP 0x657b15 */
}
__attribute__((noinline)) void fn_00657ac9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00657ac9 MOV AL,0x1 */
    c->eip = 0x657acbu; recomp_jump(c, 0x657a97u); return;  /* 00657acb JMP 0x657a97 */
}
__attribute__((noinline)) void fn_00657acd(X86 *RECOMP_CTX c) {
    {   /* 00657acd CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x657ad2u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x657acdu; recomp_jump(c, 0x657ad2u); return;
}
__attribute__((noinline)) void fn_00657ad2(X86 *RECOMP_CTX c) {
    {   /* 00657ad2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x657ad4u; recomp_jump(c, 0x657b1cu); return; }  /* 00657ad4 JNE 0x657b1c */
    c->eip = 0x657ad4u; recomp_jump(c, 0x657ad6u); return;
}
__attribute__((noinline)) void fn_00657ad6(X86 *RECOMP_CTX c) {
    {   /* 00657ad6 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657adb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657ae0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x657adbu; recomp_jump(c, 0x657ae0u); return;
}
__attribute__((noinline)) void fn_00657ae0(X86 *RECOMP_CTX c) {
    {   /* 00657ae0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00657ae3 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 00657ae7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x1u));  /* 00657ae9 MOV dword ptr [ESP + 0x14],0x1 */
    if (c->eflags_zf) { c->eip = 0x657af1u; recomp_jump(c, 0x657afcu); return; }  /* 00657af1 JE 0x657afc */
    c->eip = 0x657af1u; recomp_jump(c, 0x657af3u); return;
}
__attribute__((noinline)) void fn_00657af3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00657af3 MOV ECX,EAX */
    {   /* 00657af5 CALL 0x4785b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657afau);
        recomp_call(c, 0x4785b0u);
    }
    c->eip = 0x657af5u; recomp_jump(c, 0x657afau); return;
}
__attribute__((noinline)) void fn_00657afa(X86 *RECOMP_CTX c) {
    c->eip = 0x657afau; recomp_jump(c, 0x657afeu); return;  /* 00657afa JMP 0x657afe */
}
__attribute__((noinline)) void fn_00657afc(X86 *RECOMP_CTX c) {
    {   /* 00657afc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x657afcu; recomp_jump(c, 0x657afeu); return;
}
__attribute__((noinline)) void fn_00657afe(X86 *RECOMP_CTX c) {
    {   /* 00657afe OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657b05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657b06 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00657b08 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 00657b10 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x657b15u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x657b10u; recomp_jump(c, 0x657b15u); return;
}
__attribute__((noinline)) void fn_00657b15(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00657b15 MOV ECX,ESI */
    {   /* 00657b17 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x657b1cu);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x657b17u; recomp_jump(c, 0x657b1cu); return;
}
__attribute__((noinline)) void fn_00657b1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00657b1c MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00657b20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657b21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657b22 CALL 0x49b0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657b27u);
        recomp_call(c, 0x49b0c0u);
    }
    c->eip = 0x657b22u; recomp_jump(c, 0x657b27u); return;
}
__attribute__((noinline)) void fn_00657b27(X86 *RECOMP_CTX c) {
    {   /* 00657b27 ADD ESP,0x8 */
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
    c->eip = 0x657b27u; recomp_jump(c, 0x657b2au); return;
}
__attribute__((noinline)) void fn_00657b2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00657b2a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00657b2e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00657b2f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00657b30 MOV dword ptr FS:[0x0],ECX */
    {   /* 00657b37 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00657b3a RET 0x4 */
}
__attribute__((noinline)) void fn_00657b40(X86 *RECOMP_CTX c) {
    {   /* 00657b40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657b42 PUSH 0x984e34 */
        uint32_t v_ = 0x984e34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00657b47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00657b4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00657b4e MOV dword ptr FS:[0x0],ESP */
    {   /* 00657b55 SUB ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    {   /* 00657b58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657b59 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657b5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00657b5b MOV ESI,ECX */
    {   /* 00657b5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00657b5e MOV dword ptr [ESP + 0x10],ESI */
    wr32(c->r[6], (uint32_t)(0xa302acu));  /* 00657b62 MOV dword ptr [ESI],0xa302ac */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa302a4u));  /* 00657b68 MOV dword ptr [ESI + 0x18],0xa302a4 */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0xa3025cu));  /* 00657b6f MOV dword ptr [ESI + 0x5c],0xa3025c */
    wr32((c->r[6] + 0x68u), (uint32_t)(0xa30228u));  /* 00657b76 MOV dword ptr [ESI + 0x68],0xa30228 */
    c->r[3] = 0x6u;  /* 00657b7d MOV EBX,0x6 */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00657b82 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 00657b86 CALL 0x64b8c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657b8bu);
        recomp_call(c, 0x64b8c0u);
    }
    c->eip = 0x657b86u; recomp_jump(c, 0x657b8bu); return;
}
__attribute__((noinline)) void fn_00657b8b(X86 *RECOMP_CTX c) {
    {   /* 00657b8b XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00657b8d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00657b8e MOV ECX,ESI */
    {   /* 00657b90 CALL 0x6558d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657b95u);
        recomp_call(c, 0x6558d0u);
    }
    c->eip = 0x657b90u; recomp_jump(c, 0x657b95u); return;
}
__attribute__((noinline)) void fn_00657b95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5acu));  /* 00657b95 MOV ECX,dword ptr [ESI + 0x5ac] */
    {   /* 00657b9b CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657b9du; recomp_jump(c, 0x657ba4u); return; }  /* 00657b9d JE 0x657ba4 */
    c->eip = 0x657b9du; recomp_jump(c, 0x657b9fu); return;
}
__attribute__((noinline)) void fn_00657b9f(X86 *RECOMP_CTX c) {
    {   /* 00657b9f CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x657ba4u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x657b9fu; recomp_jump(c, 0x657ba4u); return;
}
__attribute__((noinline)) void fn_00657ba4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5acu));  /* 00657ba4 MOV EAX,dword ptr [ESI + 0x5ac] */
    {   /* 00657baa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657bab CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657bb0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x657babu; recomp_jump(c, 0x657bb0u); return;
}
__attribute__((noinline)) void fn_00657bb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00657bb0 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00657bb3 ADD ESP,0x4 */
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
    {   /* 00657bb6 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x657bb8u; recomp_jump(c, 0x657bc0u); return; }  /* 00657bb8 JE 0x657bc0 */
    c->eip = 0x657bb8u; recomp_jump(c, 0x657bbau); return;
}
__attribute__((noinline)) void fn_00657bba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00657bba MOV EAX,dword ptr [ECX] */
    {   /* 00657bbc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657bbe CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x657bc0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x657bbeu; recomp_jump(c, 0x657bc0u); return;
}
__attribute__((noinline)) void fn_00657bc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5b0u));  /* 00657bc0 MOV EAX,dword ptr [ESI + 0x5b0] */
    {   /* 00657bc6 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 00657bc8 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x657bcbu; recomp_jump(c, 0x657bd6u); return; }  /* 00657bcb JE 0x657bd6 */
    c->eip = 0x657bcbu; recomp_jump(c, 0x657bcdu); return;
}
__attribute__((noinline)) void fn_00657bcd(X86 *RECOMP_CTX c) {
    {   /* 00657bcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00657bce CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x657bd3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x657bceu; recomp_jump(c, 0x657bd3u); return;
}
bool unit_006563f2(X86* c, uint32_t va) {
    switch (va) {
    case 0x6563f2: fn_006563f2(c); return true;
    case 0x6563f6: fn_006563f6(c); return true;
    case 0x6563fb: fn_006563fb(c); return true;
    case 0x656411: fn_00656411(c); return true;
    case 0x656423: fn_00656423(c); return true;
    case 0x65642b: fn_0065642b(c); return true;
    case 0x656430: fn_00656430(c); return true;
    case 0x656437: fn_00656437(c); return true;
    case 0x65643b: fn_0065643b(c); return true;
    case 0x65643f: fn_0065643f(c); return true;
    case 0x656444: fn_00656444(c); return true;
    case 0x65645b: fn_0065645b(c); return true;
    case 0x65646d: fn_0065646d(c); return true;
    case 0x65647b: fn_0065647b(c); return true;
    case 0x656486: fn_00656486(c); return true;
    case 0x656488: fn_00656488(c); return true;
    case 0x65648c: fn_0065648c(c); return true;
    case 0x656491: fn_00656491(c); return true;
    case 0x6564a8: fn_006564a8(c); return true;
    case 0x6564ba: fn_006564ba(c); return true;
    case 0x6564c4: fn_006564c4(c); return true;
    case 0x6564c9: fn_006564c9(c); return true;
    case 0x6564d9: fn_006564d9(c); return true;
    case 0x6564ec: fn_006564ec(c); return true;
    case 0x656508: fn_00656508(c); return true;
    case 0x65650b: fn_0065650b(c); return true;
    case 0x656527: fn_00656527(c); return true;
    case 0x65652d: fn_0065652d(c); return true;
    case 0x65653e: fn_0065653e(c); return true;
    case 0x656543: fn_00656543(c); return true;
    case 0x65654e: fn_0065654e(c); return true;
    case 0x656555: fn_00656555(c); return true;
    case 0x65655b: fn_0065655b(c); return true;
    case 0x656566: fn_00656566(c); return true;
    case 0x656570: fn_00656570(c); return true;
    case 0x65657b: fn_0065657b(c); return true;
    case 0x656580: fn_00656580(c); return true;
    case 0x656584: fn_00656584(c); return true;
    case 0x656588: fn_00656588(c); return true;
    case 0x65658a: fn_0065658a(c); return true;
    case 0x65658f: fn_0065658f(c); return true;
    case 0x65659c: fn_0065659c(c); return true;
    case 0x6565a1: fn_006565a1(c); return true;
    case 0x6565b4: fn_006565b4(c); return true;
    case 0x6565c7: fn_006565c7(c); return true;
    case 0x6565e3: fn_006565e3(c); return true;
    case 0x6565e6: fn_006565e6(c); return true;
    case 0x656604: fn_00656604(c); return true;
    case 0x65660c: fn_0065660c(c); return true;
    case 0x656614: fn_00656614(c); return true;
    case 0x656640: fn_00656640(c); return true;
    case 0x656647: fn_00656647(c); return true;
    case 0x656653: fn_00656653(c); return true;
    case 0x65665d: fn_0065665d(c); return true;
    case 0x65666a: fn_0065666a(c); return true;
    case 0x65668e: fn_0065668e(c); return true;
    case 0x656696: fn_00656696(c); return true;
    case 0x6566b4: fn_006566b4(c); return true;
    case 0x6566da: fn_006566da(c); return true;
    case 0x6566ee: fn_006566ee(c); return true;
    case 0x656702: fn_00656702(c); return true;
    case 0x656707: fn_00656707(c); return true;
    case 0x65670f: fn_0065670f(c); return true;
    case 0x656717: fn_00656717(c); return true;
    case 0x65671b: fn_0065671b(c); return true;
    case 0x656727: fn_00656727(c); return true;
    case 0x656730: fn_00656730(c); return true;
    case 0x65673d: fn_0065673d(c); return true;
    case 0x65675c: fn_0065675c(c); return true;
    case 0x656761: fn_00656761(c); return true;
    case 0x65677c: fn_0065677c(c); return true;
    case 0x65679e: fn_0065679e(c); return true;
    case 0x6567b5: fn_006567b5(c); return true;
    case 0x6567ba: fn_006567ba(c); return true;
    case 0x6567be: fn_006567be(c); return true;
    case 0x6567c6: fn_006567c6(c); return true;
    case 0x6567d0: fn_006567d0(c); return true;
    case 0x6567d6: fn_006567d6(c); return true;
    case 0x6567e3: fn_006567e3(c); return true;
    case 0x656802: fn_00656802(c); return true;
    case 0x656807: fn_00656807(c); return true;
    case 0x65681f: fn_0065681f(c); return true;
    case 0x65683b: fn_0065683b(c); return true;
    case 0x656845: fn_00656845(c); return true;
    case 0x656848: fn_00656848(c); return true;
    case 0x65684a: fn_0065684a(c); return true;
    case 0x65684b: fn_0065684b(c); return true;
    case 0x656868: fn_00656868(c); return true;
    case 0x656880: fn_00656880(c); return true;
    case 0x656893: fn_00656893(c); return true;
    case 0x6568a6: fn_006568a6(c); return true;
    case 0x6568b0: fn_006568b0(c); return true;
    case 0x6568b9: fn_006568b9(c); return true;
    case 0x6568e4: fn_006568e4(c); return true;
    case 0x6568ec: fn_006568ec(c); return true;
    case 0x6568f0: fn_006568f0(c); return true;
    case 0x6568f7: fn_006568f7(c); return true;
    case 0x6568fe: fn_006568fe(c); return true;
    case 0x656902: fn_00656902(c); return true;
    case 0x656909: fn_00656909(c); return true;
    case 0x656912: fn_00656912(c); return true;
    case 0x656914: fn_00656914(c); return true;
    case 0x65691b: fn_0065691b(c); return true;
    case 0x656924: fn_00656924(c); return true;
    case 0x65692c: fn_0065692c(c); return true;
    case 0x65695c: fn_0065695c(c); return true;
    case 0x656964: fn_00656964(c); return true;
    case 0x656972: fn_00656972(c); return true;
    case 0x65697c: fn_0065697c(c); return true;
    case 0x656985: fn_00656985(c); return true;
    case 0x656997: fn_00656997(c); return true;
    case 0x65699e: fn_0065699e(c); return true;
    case 0x6569a5: fn_006569a5(c); return true;
    case 0x6569b5: fn_006569b5(c); return true;
    case 0x6569c6: fn_006569c6(c); return true;
    case 0x6569ce: fn_006569ce(c); return true;
    case 0x656a26: fn_00656a26(c); return true;
    case 0x656a33: fn_00656a33(c); return true;
    case 0x656a44: fn_00656a44(c); return true;
    case 0x656a55: fn_00656a55(c); return true;
    case 0x656a70: fn_00656a70(c); return true;
    case 0x656a78: fn_00656a78(c); return true;
    case 0x656a89: fn_00656a89(c); return true;
    case 0x656a8f: fn_00656a8f(c); return true;
    case 0x656a95: fn_00656a95(c); return true;
    case 0x656abf: fn_00656abf(c); return true;
    case 0x656ac5: fn_00656ac5(c); return true;
    case 0x656ad9: fn_00656ad9(c); return true;
    case 0x656ae5: fn_00656ae5(c); return true;
    case 0x656af0: fn_00656af0(c); return true;
    case 0x656b0f: fn_00656b0f(c); return true;
    case 0x656b3d: fn_00656b3d(c); return true;
    case 0x656b4a: fn_00656b4a(c); return true;
    case 0x656b75: fn_00656b75(c); return true;
    case 0x656b80: fn_00656b80(c); return true;
    case 0x656ba3: fn_00656ba3(c); return true;
    case 0x656bac: fn_00656bac(c); return true;
    case 0x656bb5: fn_00656bb5(c); return true;
    case 0x656bca: fn_00656bca(c); return true;
    case 0x656be1: fn_00656be1(c); return true;
    case 0x656bea: fn_00656bea(c); return true;
    case 0x656bec: fn_00656bec(c); return true;
    case 0x656bf6: fn_00656bf6(c); return true;
    case 0x656bfa: fn_00656bfa(c); return true;
    case 0x656c05: fn_00656c05(c); return true;
    case 0x656c07: fn_00656c07(c); return true;
    case 0x656c2f: fn_00656c2f(c); return true;
    case 0x656c3d: fn_00656c3d(c); return true;
    case 0x656c47: fn_00656c47(c); return true;
    case 0x656c51: fn_00656c51(c); return true;
    case 0x656c5e: fn_00656c5e(c); return true;
    case 0x656c6d: fn_00656c6d(c); return true;
    case 0x656c76: fn_00656c76(c); return true;
    case 0x656c8e: fn_00656c8e(c); return true;
    case 0x656ca5: fn_00656ca5(c); return true;
    case 0x656cb7: fn_00656cb7(c); return true;
    case 0x656ccf: fn_00656ccf(c); return true;
    case 0x656cd8: fn_00656cd8(c); return true;
    case 0x656ce2: fn_00656ce2(c); return true;
    case 0x656cea: fn_00656cea(c); return true;
    case 0x656d25: fn_00656d25(c); return true;
    case 0x656d38: fn_00656d38(c); return true;
    case 0x656d3a: fn_00656d3a(c); return true;
    case 0x656d3b: fn_00656d3b(c); return true;
    case 0x656d50: fn_00656d50(c); return true;
    case 0x656d8b: fn_00656d8b(c); return true;
    case 0x656da5: fn_00656da5(c); return true;
    case 0x656db1: fn_00656db1(c); return true;
    case 0x656dbb: fn_00656dbb(c); return true;
    case 0x656dca: fn_00656dca(c); return true;
    case 0x656dd5: fn_00656dd5(c); return true;
    case 0x656dda: fn_00656dda(c); return true;
    case 0x656de2: fn_00656de2(c); return true;
    case 0x656dee: fn_00656dee(c); return true;
    case 0x656df9: fn_00656df9(c); return true;
    case 0x656e00: fn_00656e00(c); return true;
    case 0x656e04: fn_00656e04(c); return true;
    case 0x656e0b: fn_00656e0b(c); return true;
    case 0x656e12: fn_00656e12(c); return true;
    case 0x656e16: fn_00656e16(c); return true;
    case 0x656e20: fn_00656e20(c); return true;
    case 0x656e27: fn_00656e27(c); return true;
    case 0x656e36: fn_00656e36(c); return true;
    case 0x656e3d: fn_00656e3d(c); return true;
    case 0x656e41: fn_00656e41(c); return true;
    case 0x656e43: fn_00656e43(c); return true;
    case 0x656e53: fn_00656e53(c); return true;
    case 0x656e63: fn_00656e63(c); return true;
    case 0x656e76: fn_00656e76(c); return true;
    case 0x656e7d: fn_00656e7d(c); return true;
    case 0x656e7f: fn_00656e7f(c); return true;
    case 0x656e8c: fn_00656e8c(c); return true;
    case 0x656e94: fn_00656e94(c); return true;
    case 0x656e9c: fn_00656e9c(c); return true;
    case 0x656ea0: fn_00656ea0(c); return true;
    case 0x656ea7: fn_00656ea7(c); return true;
    case 0x656ead: fn_00656ead(c); return true;
    case 0x656eb0: fn_00656eb0(c); return true;
    case 0x656eb7: fn_00656eb7(c); return true;
    case 0x656eca: fn_00656eca(c); return true;
    case 0x656ed1: fn_00656ed1(c); return true;
    case 0x656ed5: fn_00656ed5(c); return true;
    case 0x656ed7: fn_00656ed7(c); return true;
    case 0x656ee3: fn_00656ee3(c); return true;
    case 0x656ee7: fn_00656ee7(c); return true;
    case 0x656eee: fn_00656eee(c); return true;
    case 0x656ef4: fn_00656ef4(c); return true;
    case 0x656ef7: fn_00656ef7(c); return true;
    case 0x656f08: fn_00656f08(c); return true;
    case 0x656f15: fn_00656f15(c); return true;
    case 0x656f1f: fn_00656f1f(c); return true;
    case 0x656f27: fn_00656f27(c); return true;
    case 0x656f31: fn_00656f31(c); return true;
    case 0x656f42: fn_00656f42(c); return true;
    case 0x656f4e: fn_00656f4e(c); return true;
    case 0x656f5a: fn_00656f5a(c); return true;
    case 0x656f6b: fn_00656f6b(c); return true;
    case 0x656f85: fn_00656f85(c); return true;
    case 0x656f91: fn_00656f91(c); return true;
    case 0x656f98: fn_00656f98(c); return true;
    case 0x656fb0: fn_00656fb0(c); return true;
    case 0x656fce: fn_00656fce(c); return true;
    case 0x656fd8: fn_00656fd8(c); return true;
    case 0x656fe2: fn_00656fe2(c); return true;
    case 0x656ff2: fn_00656ff2(c); return true;
    case 0x65700f: fn_0065700f(c); return true;
    case 0x657017: fn_00657017(c); return true;
    case 0x657020: fn_00657020(c); return true;
    case 0x65703d: fn_0065703d(c); return true;
    case 0x657047: fn_00657047(c); return true;
    case 0x657051: fn_00657051(c); return true;
    case 0x657061: fn_00657061(c); return true;
    case 0x657074: fn_00657074(c); return true;
    case 0x657080: fn_00657080(c); return true;
    case 0x65708e: fn_0065708e(c); return true;
    case 0x65709d: fn_0065709d(c); return true;
    case 0x6570a8: fn_006570a8(c); return true;
    case 0x6570dd: fn_006570dd(c); return true;
    case 0x6570e3: fn_006570e3(c); return true;
    case 0x6570f0: fn_006570f0(c); return true;
    case 0x657100: fn_00657100(c); return true;
    case 0x657111: fn_00657111(c); return true;
    case 0x65711b: fn_0065711b(c); return true;
    case 0x657120: fn_00657120(c); return true;
    case 0x65712c: fn_0065712c(c); return true;
    case 0x657135: fn_00657135(c); return true;
    case 0x65713f: fn_0065713f(c); return true;
    case 0x657140: fn_00657140(c); return true;
    case 0x657149: fn_00657149(c); return true;
    case 0x657157: fn_00657157(c); return true;
    case 0x65716a: fn_0065716a(c); return true;
    case 0x657175: fn_00657175(c); return true;
    case 0x65717f: fn_0065717f(c); return true;
    case 0x657185: fn_00657185(c); return true;
    case 0x65718b: fn_0065718b(c); return true;
    case 0x657198: fn_00657198(c); return true;
    case 0x6571a0: fn_006571a0(c); return true;
    case 0x6571af: fn_006571af(c); return true;
    case 0x6571be: fn_006571be(c); return true;
    case 0x6571cc: fn_006571cc(c); return true;
    case 0x6571da: fn_006571da(c); return true;
    case 0x6571f5: fn_006571f5(c); return true;
    case 0x6571fa: fn_006571fa(c); return true;
    case 0x657202: fn_00657202(c); return true;
    case 0x657203: fn_00657203(c); return true;
    case 0x657210: fn_00657210(c); return true;
    case 0x657242: fn_00657242(c); return true;
    case 0x65724c: fn_0065724c(c); return true;
    case 0x657250: fn_00657250(c); return true;
    case 0x65725c: fn_0065725c(c); return true;
    case 0x657264: fn_00657264(c); return true;
    case 0x65726c: fn_0065726c(c); return true;
    case 0x657273: fn_00657273(c); return true;
    case 0x65727b: fn_0065727b(c); return true;
    case 0x657285: fn_00657285(c); return true;
    case 0x65728d: fn_0065728d(c); return true;
    case 0x65729c: fn_0065729c(c); return true;
    case 0x6572a2: fn_006572a2(c); return true;
    case 0x6572a9: fn_006572a9(c); return true;
    case 0x6572b1: fn_006572b1(c); return true;
    case 0x6572bb: fn_006572bb(c); return true;
    case 0x6572c4: fn_006572c4(c); return true;
    case 0x6572c9: fn_006572c9(c); return true;
    case 0x6572ea: fn_006572ea(c); return true;
    case 0x657301: fn_00657301(c); return true;
    case 0x65730d: fn_0065730d(c); return true;
    case 0x657312: fn_00657312(c); return true;
    case 0x65731f: fn_0065731f(c); return true;
    case 0x657328: fn_00657328(c); return true;
    case 0x65732c: fn_0065732c(c); return true;
    case 0x657340: fn_00657340(c); return true;
    case 0x657347: fn_00657347(c); return true;
    case 0x657350: fn_00657350(c); return true;
    case 0x657354: fn_00657354(c); return true;
    case 0x65735c: fn_0065735c(c); return true;
    case 0x657360: fn_00657360(c); return true;
    case 0x657366: fn_00657366(c); return true;
    case 0x657373: fn_00657373(c); return true;
    case 0x65737b: fn_0065737b(c); return true;
    case 0x657380: fn_00657380(c); return true;
    case 0x657384: fn_00657384(c); return true;
    case 0x65738d: fn_0065738d(c); return true;
    case 0x657397: fn_00657397(c); return true;
    case 0x6573a5: fn_006573a5(c); return true;
    case 0x6573a9: fn_006573a9(c); return true;
    case 0x6573d6: fn_006573d6(c); return true;
    case 0x6573dc: fn_006573dc(c); return true;
    case 0x6573ea: fn_006573ea(c); return true;
    case 0x6573f3: fn_006573f3(c); return true;
    case 0x6573fb: fn_006573fb(c); return true;
    case 0x657402: fn_00657402(c); return true;
    case 0x65740e: fn_0065740e(c); return true;
    case 0x65741a: fn_0065741a(c); return true;
    case 0x65743c: fn_0065743c(c); return true;
    case 0x657484: fn_00657484(c); return true;
    case 0x657496: fn_00657496(c); return true;
    case 0x65749e: fn_0065749e(c); return true;
    case 0x6574aa: fn_006574aa(c); return true;
    case 0x6574ae: fn_006574ae(c); return true;
    case 0x657520: fn_00657520(c); return true;
    case 0x657529: fn_00657529(c); return true;
    case 0x65753a: fn_0065753a(c); return true;
    case 0x657542: fn_00657542(c); return true;
    case 0x657557: fn_00657557(c); return true;
    case 0x6575b7: fn_006575b7(c); return true;
    case 0x6575c2: fn_006575c2(c); return true;
    case 0x6575c6: fn_006575c6(c); return true;
    case 0x6575f5: fn_006575f5(c); return true;
    case 0x657625: fn_00657625(c); return true;
    case 0x65762b: fn_0065762b(c); return true;
    case 0x657632: fn_00657632(c); return true;
    case 0x657636: fn_00657636(c); return true;
    case 0x657643: fn_00657643(c); return true;
    case 0x65764e: fn_0065764e(c); return true;
    case 0x657657: fn_00657657(c); return true;
    case 0x65765e: fn_0065765e(c); return true;
    case 0x657667: fn_00657667(c); return true;
    case 0x65766e: fn_0065766e(c); return true;
    case 0x657672: fn_00657672(c); return true;
    case 0x657679: fn_00657679(c); return true;
    case 0x657692: fn_00657692(c); return true;
    case 0x65769a: fn_0065769a(c); return true;
    case 0x65769c: fn_0065769c(c); return true;
    case 0x6576a5: fn_006576a5(c); return true;
    case 0x6576ad: fn_006576ad(c); return true;
    case 0x6576e4: fn_006576e4(c); return true;
    case 0x65771c: fn_0065771c(c); return true;
    case 0x65773a: fn_0065773a(c); return true;
    case 0x65773e: fn_0065773e(c); return true;
    case 0x657745: fn_00657745(c); return true;
    case 0x657756: fn_00657756(c); return true;
    case 0x657765: fn_00657765(c); return true;
    case 0x657777: fn_00657777(c); return true;
    case 0x65777d: fn_0065777d(c); return true;
    case 0x657786: fn_00657786(c); return true;
    case 0x657794: fn_00657794(c); return true;
    case 0x65779e: fn_0065779e(c); return true;
    case 0x6577ae: fn_006577ae(c); return true;
    case 0x6577b2: fn_006577b2(c); return true;
    case 0x6577e6: fn_006577e6(c); return true;
    case 0x657871: fn_00657871(c); return true;
    case 0x657882: fn_00657882(c); return true;
    case 0x65788d: fn_0065788d(c); return true;
    case 0x657894: fn_00657894(c); return true;
    case 0x657898: fn_00657898(c); return true;
    case 0x65789f: fn_0065789f(c); return true;
    case 0x6578a6: fn_006578a6(c); return true;
    case 0x6578bc: fn_006578bc(c); return true;
    case 0x6578c8: fn_006578c8(c); return true;
    case 0x6578ca: fn_006578ca(c); return true;
    case 0x6578cc: fn_006578cc(c); return true;
    case 0x6578e5: fn_006578e5(c); return true;
    case 0x6578f4: fn_006578f4(c); return true;
    case 0x6578fb: fn_006578fb(c); return true;
    case 0x657901: fn_00657901(c); return true;
    case 0x65790c: fn_0065790c(c); return true;
    case 0x657913: fn_00657913(c); return true;
    case 0x657917: fn_00657917(c); return true;
    case 0x65791e: fn_0065791e(c); return true;
    case 0x657935: fn_00657935(c); return true;
    case 0x65793c: fn_0065793c(c); return true;
    case 0x657953: fn_00657953(c); return true;
    case 0x65795f: fn_0065795f(c); return true;
    case 0x657974: fn_00657974(c); return true;
    case 0x657990: fn_00657990(c); return true;
    case 0x65799d: fn_0065799d(c); return true;
    case 0x6579a5: fn_006579a5(c); return true;
    case 0x6579bd: fn_006579bd(c); return true;
    case 0x6579d0: fn_006579d0(c); return true;
    case 0x6579ef: fn_006579ef(c); return true;
    case 0x6579f5: fn_006579f5(c); return true;
    case 0x657a0d: fn_00657a0d(c); return true;
    case 0x657a12: fn_00657a12(c); return true;
    case 0x657a14: fn_00657a14(c); return true;
    case 0x657a19: fn_00657a19(c); return true;
    case 0x657a24: fn_00657a24(c); return true;
    case 0x657a2b: fn_00657a2b(c); return true;
    case 0x657a34: fn_00657a34(c); return true;
    case 0x657a3b: fn_00657a3b(c); return true;
    case 0x657a4e: fn_00657a4e(c); return true;
    case 0x657a5a: fn_00657a5a(c); return true;
    case 0x657a5c: fn_00657a5c(c); return true;
    case 0x657a5e: fn_00657a5e(c); return true;
    case 0x657a6e: fn_00657a6e(c); return true;
    case 0x657a7c: fn_00657a7c(c); return true;
    case 0x657a83: fn_00657a83(c); return true;
    case 0x657a87: fn_00657a87(c); return true;
    case 0x657a8e: fn_00657a8e(c); return true;
    case 0x657a95: fn_00657a95(c); return true;
    case 0x657a97: fn_00657a97(c); return true;
    case 0x657aa5: fn_00657aa5(c); return true;
    case 0x657aba: fn_00657aba(c); return true;
    case 0x657abf: fn_00657abf(c); return true;
    case 0x657ac7: fn_00657ac7(c); return true;
    case 0x657ac9: fn_00657ac9(c); return true;
    case 0x657acd: fn_00657acd(c); return true;
    case 0x657ad2: fn_00657ad2(c); return true;
    case 0x657ad6: fn_00657ad6(c); return true;
    case 0x657ae0: fn_00657ae0(c); return true;
    case 0x657af3: fn_00657af3(c); return true;
    case 0x657afa: fn_00657afa(c); return true;
    case 0x657afc: fn_00657afc(c); return true;
    case 0x657afe: fn_00657afe(c); return true;
    case 0x657b15: fn_00657b15(c); return true;
    case 0x657b1c: fn_00657b1c(c); return true;
    case 0x657b27: fn_00657b27(c); return true;
    case 0x657b2a: fn_00657b2a(c); return true;
    case 0x657b40: fn_00657b40(c); return true;
    case 0x657b8b: fn_00657b8b(c); return true;
    case 0x657b95: fn_00657b95(c); return true;
    case 0x657b9f: fn_00657b9f(c); return true;
    case 0x657ba4: fn_00657ba4(c); return true;
    case 0x657bb0: fn_00657bb0(c); return true;
    case 0x657bba: fn_00657bba(c); return true;
    case 0x657bc0: fn_00657bc0(c); return true;
    case 0x657bcd: fn_00657bcd(c); return true;
    default: return false;
    }
}
