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
__attribute__((noinline)) void fn_0053e318(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0053e318 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0053e31c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e31d CALL 0x543170 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e322u);
        recomp_call(c, 0x543170u);
    }
    c->eip = 0x53e31du; recomp_jump(c, 0x53e322u); return;
}
__attribute__((noinline)) void fn_0053e322(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0053e322 LEA ECX,dword ptr [ESP + 0x18] */
    c->eip = 0x53e322u; recomp_jump(c, 0x53e326u); return;
}
__attribute__((noinline)) void fn_0053e326(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 0053e326 MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 0053e32e CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e333u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53e32eu; recomp_jump(c, 0x53e333u); return;
}
__attribute__((noinline)) void fn_0053e333(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0053e333 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0053e337 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053e338 MOV dword ptr FS:[0x0],ECX */
    {   /* 0053e33f ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0053e342 RET 0xc */
}
__attribute__((noinline)) void fn_0053e350(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0053e350 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0053e356 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e358 PUSH 0x97eff0 */
        uint32_t v_ = 0x97eff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e35d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0053e35e MOV dword ptr FS:[0x0],ESP */
    {   /* 0053e365 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 0053e368 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053e369 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1dau))) & 0xffu);  /* 0053e36b MOV AL,byte ptr [ESI + 0x1da] */
    {   /* 0053e371 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e373u; recomp_jump(c, 0x53e47cu); return; }  /* 0053e373 JNE 0x53e47c */
    c->eip = 0x53e373u; recomp_jump(c, 0x53e379u); return;
}
__attribute__((noinline)) void fn_0053e379(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0053e379 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0053e37d CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x53e380u; recomp_jump(c, 0x53e47cu); return; }  /* 0053e380 JA 0x53e47c */
    c->eip = 0x53e380u; recomp_jump(c, 0x53e386u); return;
}
__attribute__((noinline)) void fn_0053e386(X86 *RECOMP_CTX c) {
    {   /* 0053e386 JMP dword ptr [EAX*0x4 + 0x53e490] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x53e490u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0053e38d(X86 *RECOMP_CTX c) {
    {   /* 0053e38d PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e38f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0053e391 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0053e395 CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e39au);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e395u; recomp_jump(c, 0x53e39au); return;
}
__attribute__((noinline)) void fn_0053e39a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0053e39a MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0053e39e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0053e39f LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0053e3a3 MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 0053e3ab CALL 0x542550 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e3b0u);
        recomp_call(c, 0x542550u);
    }
    c->eip = 0x53e3abu; recomp_jump(c, 0x53e3b0u); return;
}
__attribute__((noinline)) void fn_0053e3b0(X86 *RECOMP_CTX c) {
    {   /* 0053e3b0 ADD ESI,0x24 */
        uint32_t a_ = c->r[6], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053e3b3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0053e3b4 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0053e3b8 CALL 0x543170 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e3bdu);
        recomp_call(c, 0x543170u);
    }
    c->eip = 0x53e3b8u; recomp_jump(c, 0x53e3bdu); return;
}
__attribute__((noinline)) void fn_0053e3bd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0053e3bd LEA ECX,dword ptr [ESP + 0x4] */
    c->eip = 0x53e3c1u; recomp_jump(c, 0x53e46fu); return;  /* 0053e3c1 JMP 0x53e46f */
}
__attribute__((noinline)) void fn_0053e3c6(X86 *RECOMP_CTX c) {
    {   /* 0053e3c6 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e3c8 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0053e3ca LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0053e3ce CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e3d3u);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e3ceu; recomp_jump(c, 0x53e3d3u); return;
}
__attribute__((noinline)) void fn_0053e3d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0053e3d3 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0053e3d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0053e3d8 LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x1u));  /* 0053e3dc MOV dword ptr [ESP + 0x38],0x1 */
    {   /* 0053e3e4 CALL 0x542550 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e3e9u);
        recomp_call(c, 0x542550u);
    }
    c->eip = 0x53e3e4u; recomp_jump(c, 0x53e3e9u); return;
}
__attribute__((noinline)) void fn_0053e3e9(X86 *RECOMP_CTX c) {
    {   /* 0053e3e9 ADD ESI,0x80 */
        uint32_t a_ = c->r[6], b_ = 0x80u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053e3ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0053e3f0 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0053e3f4 CALL 0x543170 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e3f9u);
        recomp_call(c, 0x543170u);
    }
    c->eip = 0x53e3f4u; recomp_jump(c, 0x53e3f9u); return;
}
__attribute__((noinline)) void fn_0053e3f9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0053e3f9 LEA ECX,dword ptr [ESP + 0x4] */
    c->eip = 0x53e3fdu; recomp_jump(c, 0x53e46fu); return;  /* 0053e3fd JMP 0x53e46f */
}
__attribute__((noinline)) void fn_0053e3ff(X86 *RECOMP_CTX c) {
    {   /* 0053e3ff PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e401 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0053e403 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0053e407 CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e40cu);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e407u; recomp_jump(c, 0x53e40cu); return;
}
__attribute__((noinline)) void fn_0053e40c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0053e40c MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0053e410 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0053e411 LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x2u));  /* 0053e415 MOV dword ptr [ESP + 0x38],0x2 */
    {   /* 0053e41d CALL 0x542550 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e422u);
        recomp_call(c, 0x542550u);
    }
    c->eip = 0x53e41du; recomp_jump(c, 0x53e422u); return;
}
__attribute__((noinline)) void fn_0053e422(X86 *RECOMP_CTX c) {
    {   /* 0053e422 ADD ESI,0xdc */
        uint32_t a_ = c->r[6], b_ = 0xdcu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053e428 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0053e429 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0053e42d CALL 0x543170 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e432u);
        recomp_call(c, 0x543170u);
    }
    c->eip = 0x53e42du; recomp_jump(c, 0x53e432u); return;
}
__attribute__((noinline)) void fn_0053e432(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0053e432 LEA ECX,dword ptr [ESP + 0x4] */
    c->eip = 0x53e436u; recomp_jump(c, 0x53e46fu); return;  /* 0053e436 JMP 0x53e46f */
}
__attribute__((noinline)) void fn_0053e438(X86 *RECOMP_CTX c) {
    {   /* 0053e438 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e43a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0053e43c LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0053e440 CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e445u);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e440u; recomp_jump(c, 0x53e445u); return;
}
__attribute__((noinline)) void fn_0053e445(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0053e445 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0053e449 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0053e44a LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3u));  /* 0053e44e MOV dword ptr [ESP + 0x38],0x3 */
    {   /* 0053e456 CALL 0x542550 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e45bu);
        recomp_call(c, 0x542550u);
    }
    c->eip = 0x53e456u; recomp_jump(c, 0x53e45bu); return;
}
__attribute__((noinline)) void fn_0053e45b(X86 *RECOMP_CTX c) {
    {   /* 0053e45b ADD ESI,0x138 */
        uint32_t a_ = c->r[6], b_ = 0x138u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053e461 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0053e462 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0053e466 CALL 0x543170 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e46bu);
        recomp_call(c, 0x543170u);
    }
    c->eip = 0x53e466u; recomp_jump(c, 0x53e46bu); return;
}
__attribute__((noinline)) void fn_0053e46b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0053e46b LEA ECX,dword ptr [ESP + 0x18] */
    c->eip = 0x53e46bu; recomp_jump(c, 0x53e46fu); return;
}
__attribute__((noinline)) void fn_0053e46f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 0053e46f MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 0053e477 CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e47cu);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53e477u; recomp_jump(c, 0x53e47cu); return;
}
__attribute__((noinline)) void fn_0053e47c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0053e47c MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0053e480 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053e481 MOV dword ptr FS:[0x0],ECX */
    {   /* 0053e488 ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0053e48b RET 0xc */
}
__attribute__((noinline)) void fn_0053e4a0(X86 *RECOMP_CTX c) {
    {   /* 0053e4a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0053e4a1 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0053e4a5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0053e4a6 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0053e4aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0053e4ac MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0053e4b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053e4b1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0053e4b3 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[6]);  /* 0053e4b7 MOV EAX,dword ptr [ESI] */
    {   /* 0053e4b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4ba PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053e4bc MOV ECX,ESI */
    {   /* 0053e4be CALL dword ptr [EAX + 0xb4] */
        uint32_t t_ = rd32((c->r[0] + 0xb4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e4c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e4beu; recomp_jump(c, 0x53e4c4u); return;
}
__attribute__((noinline)) void fn_0053e4c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0053e4c4 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32(c->r[6]);  /* 0053e4c8 MOV EDX,dword ptr [ESI] */
    {   /* 0053e4ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4cc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053e4ce MOV ECX,ESI */
    {   /* 0053e4d0 CALL dword ptr [EDX + 0xb8] */
        uint32_t t_ = rd32((c->r[2] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e4d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e4d0u; recomp_jump(c, 0x53e4d6u); return;
}
__attribute__((noinline)) void fn_0053e4d6(X86 *RECOMP_CTX c) {
    {   /* 0053e4d6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053e4d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053e4d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053e4d9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053e4da RET 0x10 */
}
__attribute__((noinline)) void fn_0053e4e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0053e4e0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0053e4e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4e8 PUSH 0x97f00b */
        uint32_t v_ = 0x97f00bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0053e4ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0053e4f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e4f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0053e4f8 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x1dau))) & 0xffu);  /* 0053e4fa MOV AL,byte ptr [EDI + 0x1da] */
    {   /* 0053e500 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e502u; recomp_jump(c, 0x53e595u); return; }  /* 0053e502 JNE 0x53e595 */
    c->eip = 0x53e502u; recomp_jump(c, 0x53e508u); return;
}
__attribute__((noinline)) void fn_0053e508(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0053e508 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0053e50c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053e50e CMP EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e510u; recomp_jump(c, 0x53e595u); return; }  /* 0053e510 JE 0x53e595 */
    c->eip = 0x53e510u; recomp_jump(c, 0x53e516u); return;
}
__attribute__((noinline)) void fn_0053e516(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0053e516 MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0053e519 CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e51bu; recomp_jump(c, 0x53e523u); return; }  /* 0053e51b JE 0x53e523 */
    c->eip = 0x53e51bu; recomp_jump(c, 0x53e51du); return;
}
__attribute__((noinline)) void fn_0053e51d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053e51d MOV EAX,dword ptr [ECX] */
    {   /* 0053e51f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e521 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x53e523u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e521u; recomp_jump(c, 0x53e523u); return;
}
__attribute__((noinline)) void fn_0053e523(X86 *RECOMP_CTX c) {
    {   /* 0053e523 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e525 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e52au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x53e525u; recomp_jump(c, 0x53e52au); return;
}
__attribute__((noinline)) void fn_0053e52a(X86 *RECOMP_CTX c) {
    {   /* 0053e52a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0053e52d MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0053e531 CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0053e533 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x53e537u; recomp_jump(c, 0x53e546u); return; }  /* 0053e537 JE 0x53e546 */
    c->eip = 0x53e537u; recomp_jump(c, 0x53e539u); return;
}
__attribute__((noinline)) void fn_0053e539(X86 *RECOMP_CTX c) {
    {   /* 0053e539 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e53b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0053e53d MOV ECX,EAX */
    {   /* 0053e53f CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e544u);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e53fu; recomp_jump(c, 0x53e544u); return;
}
__attribute__((noinline)) void fn_0053e544(X86 *RECOMP_CTX c) {
    c->eip = 0x53e544u; recomp_jump(c, 0x53e548u); return;  /* 0053e544 JMP 0x53e548 */
}
__attribute__((noinline)) void fn_0053e546(X86 *RECOMP_CTX c) {
    {   /* 0053e546 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x53e546u; recomp_jump(c, 0x53e548u); return;
}
__attribute__((noinline)) void fn_0053e548(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0053e548 MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[0]));  /* 0053e550 MOV dword ptr [EDI + 0xc],EAX */
    c->eip = 0x53e550u; recomp_jump(c, 0x53e553u); return;
}
__attribute__((noinline)) void fn_0053e553(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[6] * 4u));  /* 0053e553 MOV EAX,dword ptr [EBX + ESI*0x4] */
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0053e556 MOV ECX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053e559 MOV EDX,dword ptr [ECX] */
    {   /* 0053e55b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e55c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e55d CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e560u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e55du; recomp_jump(c, 0x53e560u); return;
}
__attribute__((noinline)) void fn_0053e560(X86 *RECOMP_CTX c) {
    {   /* 0053e560 INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053e561 CMP ESI,0xd */
        uint32_t a_ = c->r[6], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x53e564u; recomp_jump(c, 0x53e553u); return; }  /* 0053e564 JB 0x53e553 */
    c->eip = 0x53e564u; recomp_jump(c, 0x53e566u); return;
}
__attribute__((noinline)) void fn_0053e566(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0053e566 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32((c->r[7] + 0x10u));  /* 0053e569 MOV EDX,dword ptr [EDI + 0x10] */
    c->r[1] = (c->r[7] + 0x10u);  /* 0053e56c LEA ECX,dword ptr [EDI + 0x10] */
    {   /* 0053e56f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e570 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e573u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e570u; recomp_jump(c, 0x53e573u); return;
}
__attribute__((noinline)) void fn_0053e573(X86 *RECOMP_CTX c) {
    {   /* 0053e573 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e575u; recomp_jump(c, 0x53e59fu); return; }  /* 0053e575 JNE 0x53e59f */
    c->eip = 0x53e575u; recomp_jump(c, 0x53e577u); return;
}
__attribute__((noinline)) void fn_0053e577(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0053e577 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0053e579 MOV ECX,EDI */
    {   /* 0053e57b CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e581u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e57bu; recomp_jump(c, 0x53e581u); return;
}
__attribute__((noinline)) void fn_0053e581(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0053e581 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053e585 MOV dword ptr FS:[0x0],ECX */
    {   /* 0053e58c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053e58d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053e58e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053e58f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053e592 RET 0x4 */
}
__attribute__((noinline)) void fn_0053e595(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0053e595 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0053e597 MOV ECX,EDI */
    {   /* 0053e599 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e59fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e599u; recomp_jump(c, 0x53e59fu); return;
}
__attribute__((noinline)) void fn_0053e59f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0053e59f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0053e5a3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053e5a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053e5a5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0053e5ac POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053e5ad ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053e5b0 RET 0x4 */
}
__attribute__((noinline)) void fn_0053e5c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0053e5c0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0053e5c6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e5c8 PUSH 0x97f00b */
        uint32_t v_ = 0x97f00bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e5cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0053e5ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0053e5d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e5d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0053e5d7 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0053e5db CMP EDI,-0x1 */
        uint32_t a_ = c->r[7], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0053e5de MOV ESI,ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x53e5e0u; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e5e0 JL 0x53e6a5 */
    c->eip = 0x53e5e0u; recomp_jump(c, 0x53e5e6u); return;
}
__attribute__((noinline)) void fn_0053e5e6(X86 *RECOMP_CTX c) {
    {   /* 0053e5e6 CMP EDI,0xd */
        uint32_t a_ = c->r[7], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x53e5e9u; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e5e9 JG 0x53e6a5 */
    c->eip = 0x53e5e9u; recomp_jump(c, 0x53e5efu); return;
}
__attribute__((noinline)) void fn_0053e5ef(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053e5ef FLD float ptr [ESP + 0x1c] */
    {   /* 0053e5f3 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e5f9 FNSTSW AX */
    {   /* 0053e5fb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x53e5feu; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e5fe JNP 0x53e6a5 */
    c->eip = 0x53e5feu; recomp_jump(c, 0x53e604u); return;
}
__attribute__((noinline)) void fn_0053e604(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053e604 FLD float ptr [ESP + 0x1c] */
    {   /* 0053e608 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e60e FNSTSW AX */
    {   /* 0053e610 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e613u; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e613 JE 0x53e6a5 */
    c->eip = 0x53e613u; recomp_jump(c, 0x53e619u); return;
}
__attribute__((noinline)) void fn_0053e619(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e619 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e61c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e61eu; recomp_jump(c, 0x53e629u); return; }  /* 0053e61e JE 0x53e629 */
    c->eip = 0x53e61eu; recomp_jump(c, 0x53e620u); return;
}
__attribute__((noinline)) void fn_0053e620(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053e620 MOV EAX,dword ptr [ECX] */
    {   /* 0053e622 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e624 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e627u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e624u; recomp_jump(c, 0x53e627u); return;
}
__attribute__((noinline)) void fn_0053e627(X86 *RECOMP_CTX c) {
    c->eip = 0x53e627u; recomp_jump(c, 0x53e664u); return;  /* 0053e627 JMP 0x53e664 */
}
__attribute__((noinline)) void fn_0053e629(X86 *RECOMP_CTX c) {
    {   /* 0053e629 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e62b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e630u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x53e62bu; recomp_jump(c, 0x53e630u); return;
}
__attribute__((noinline)) void fn_0053e630(X86 *RECOMP_CTX c) {
    {   /* 0053e630 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0053e633 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0053e637 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0053e639 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x53e641u; recomp_jump(c, 0x53e650u); return; }  /* 0053e641 JE 0x53e650 */
    c->eip = 0x53e641u; recomp_jump(c, 0x53e643u); return;
}
__attribute__((noinline)) void fn_0053e643(X86 *RECOMP_CTX c) {
    {   /* 0053e643 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e645 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0053e647 MOV ECX,EAX */
    {   /* 0053e649 CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e64eu);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e649u; recomp_jump(c, 0x53e64eu); return;
}
__attribute__((noinline)) void fn_0053e64e(X86 *RECOMP_CTX c) {
    c->eip = 0x53e64eu; recomp_jump(c, 0x53e652u); return;  /* 0053e64e JMP 0x53e652 */
}
__attribute__((noinline)) void fn_0053e650(X86 *RECOMP_CTX c) {
    {   /* 0053e650 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x53e650u; recomp_jump(c, 0x53e652u); return;
}
__attribute__((noinline)) void fn_0053e652(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0053e652 MOV dword ptr [ESI + 0xc],EAX */
    c->r[2] = rd32(c->r[0]);  /* 0053e655 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0053e657 MOV ECX,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0053e659 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0053e661 CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e664u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e661u; recomp_jump(c, 0x53e664u); return;
}
__attribute__((noinline)) void fn_0053e664(X86 *RECOMP_CTX c) {
    {   /* 0053e664 CMP EDI,-0x1 */
        uint32_t a_ = c->r[7], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e667u; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e667 JE 0x53e6a5 */
    c->eip = 0x53e667u; recomp_jump(c, 0x53e669u); return;
}
__attribute__((noinline)) void fn_0053e669(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0053e669 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053e66f FLD float ptr [ESP + 0x1c] */
    {   /* 0053e673 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e675 FNSTSW AX */
    {   /* 0053e677 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x53e67au; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e67a JNP 0x53e6a5 */
    c->eip = 0x53e67au; recomp_jump(c, 0x53e67cu); return;
}
__attribute__((noinline)) void fn_0053e67c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0053e67c MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e680 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32(c->r[1]);  /* 0053e683 MOV EAX,dword ptr [ECX] */
    {   /* 0053e685 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e686 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e687 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e68au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e687u; recomp_jump(c, 0x53e68au); return;
}
__attribute__((noinline)) void fn_0053e68a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0053e68a MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0053e68d MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = (c->r[6] + 0x10u);  /* 0053e690 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0053e693 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e694 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e697u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e694u; recomp_jump(c, 0x53e697u); return;
}
__attribute__((noinline)) void fn_0053e697(X86 *RECOMP_CTX c) {
    {   /* 0053e697 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e699u; recomp_jump(c, 0x53e6a5u); return; }  /* 0053e699 JNE 0x53e6a5 */
    c->eip = 0x53e699u; recomp_jump(c, 0x53e69bu); return;
}
__attribute__((noinline)) void fn_0053e69b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053e69b MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0053e69d MOV ECX,ESI */
    {   /* 0053e69f CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e6a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e69fu; recomp_jump(c, 0x53e6a5u); return;
}
__attribute__((noinline)) void fn_0053e6a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0053e6a5 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0053e6a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053e6aa MOV dword ptr FS:[0x0],ECX */
    {   /* 0053e6b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053e6b2 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0053e6b5 RET 0x8 */
}
__attribute__((noinline)) void fn_0053e6c0(X86 *RECOMP_CTX c) {
    {   /* 0053e6c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e6c2 PUSH 0x97f00b */
        uint32_t v_ = 0x97f00bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0053e6c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0053e6cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0053e6ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0053e6d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e6d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053e6d7 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1dbu))) & 0xffu);  /* 0053e6d9 MOV AL,byte ptr [ESI + 0x1db] */
    {   /* 0053e6df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e6e1u; recomp_jump(c, 0x53eb9cu); return; }  /* 0053e6e1 JNE 0x53eb9c */
    c->eip = 0x53e6e1u; recomp_jump(c, 0x53e6e7u); return;
}
__attribute__((noinline)) void fn_0053e6e7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0053e6e7 FLD float ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0053e6eb MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0053e6ef FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0053e6f5 MOV dword ptr [ESP + 0x4],EAX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e6f9 FNSTSW AX */
    {   /* 0053e6fb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e6feu; recomp_jump(c, 0x53e70au); return; }  /* 0053e6fe JP 0x53e70a */
    c->eip = 0x53e6feu; recomp_jump(c, 0x53e700u); return;
}
__attribute__((noinline)) void fn_0053e700(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0053e700 MOV dword ptr [ESP + 0x4],0x0 */
    c->eip = 0x53e708u; recomp_jump(c, 0x53e723u); return;  /* 0053e708 JMP 0x53e723 */
}
__attribute__((noinline)) void fn_0053e70a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0053e70a FLD float ptr [ESP + 0x18] */
    {   /* 0053e70e FCOMP float ptr [0x9ec940] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ec940u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e714 FNSTSW AX */
    {   /* 0053e716 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e719u; recomp_jump(c, 0x53e723u); return; }  /* 0053e719 JNE 0x53e723 */
    c->eip = 0x53e719u; recomp_jump(c, 0x53e71bu); return;
}
__attribute__((noinline)) void fn_0053e71b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x42c80000u));  /* 0053e71b MOV dword ptr [ESP + 0x4],0x42c80000 */
    c->eip = 0x53e71bu; recomp_jump(c, 0x53e723u); return;
}
__attribute__((noinline)) void fn_0053e723(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e723 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e726 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e728u; recomp_jump(c, 0x53e733u); return; }  /* 0053e728 JE 0x53e733 */
    c->eip = 0x53e728u; recomp_jump(c, 0x53e72au); return;
}
__attribute__((noinline)) void fn_0053e72a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0053e72a MOV EDX,dword ptr [ECX] */
    {   /* 0053e72c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e72e CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e731u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e72eu; recomp_jump(c, 0x53e731u); return;
}
__attribute__((noinline)) void fn_0053e731(X86 *RECOMP_CTX c) {
    c->eip = 0x53e731u; recomp_jump(c, 0x53e76eu); return;  /* 0053e731 JMP 0x53e76e */
}
__attribute__((noinline)) void fn_0053e733(X86 *RECOMP_CTX c) {
    {   /* 0053e733 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e735 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e73au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x53e735u; recomp_jump(c, 0x53e73au); return;
}
__attribute__((noinline)) void fn_0053e73a(X86 *RECOMP_CTX c) {
    {   /* 0053e73a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0053e73d MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0053e741 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0053e743 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x53e74bu; recomp_jump(c, 0x53e75au); return; }  /* 0053e74b JE 0x53e75a */
    c->eip = 0x53e74bu; recomp_jump(c, 0x53e74du); return;
}
bool unit_0053e318(X86* c, uint32_t va) {
    switch (va) {
    case 0x53e318: fn_0053e318(c); return true;
    case 0x53e322: fn_0053e322(c); return true;
    case 0x53e326: fn_0053e326(c); return true;
    case 0x53e333: fn_0053e333(c); return true;
    case 0x53e350: fn_0053e350(c); return true;
    case 0x53e379: fn_0053e379(c); return true;
    case 0x53e386: fn_0053e386(c); return true;
    case 0x53e38d: fn_0053e38d(c); return true;
    case 0x53e39a: fn_0053e39a(c); return true;
    case 0x53e3b0: fn_0053e3b0(c); return true;
    case 0x53e3bd: fn_0053e3bd(c); return true;
    case 0x53e3c6: fn_0053e3c6(c); return true;
    case 0x53e3d3: fn_0053e3d3(c); return true;
    case 0x53e3e9: fn_0053e3e9(c); return true;
    case 0x53e3f9: fn_0053e3f9(c); return true;
    case 0x53e3ff: fn_0053e3ff(c); return true;
    case 0x53e40c: fn_0053e40c(c); return true;
    case 0x53e422: fn_0053e422(c); return true;
    case 0x53e432: fn_0053e432(c); return true;
    case 0x53e438: fn_0053e438(c); return true;
    case 0x53e445: fn_0053e445(c); return true;
    case 0x53e45b: fn_0053e45b(c); return true;
    case 0x53e46b: fn_0053e46b(c); return true;
    case 0x53e46f: fn_0053e46f(c); return true;
    case 0x53e47c: fn_0053e47c(c); return true;
    case 0x53e4a0: fn_0053e4a0(c); return true;
    case 0x53e4c4: fn_0053e4c4(c); return true;
    case 0x53e4d6: fn_0053e4d6(c); return true;
    case 0x53e4e0: fn_0053e4e0(c); return true;
    case 0x53e508: fn_0053e508(c); return true;
    case 0x53e516: fn_0053e516(c); return true;
    case 0x53e51d: fn_0053e51d(c); return true;
    case 0x53e523: fn_0053e523(c); return true;
    case 0x53e52a: fn_0053e52a(c); return true;
    case 0x53e539: fn_0053e539(c); return true;
    case 0x53e544: fn_0053e544(c); return true;
    case 0x53e546: fn_0053e546(c); return true;
    case 0x53e548: fn_0053e548(c); return true;
    case 0x53e553: fn_0053e553(c); return true;
    case 0x53e560: fn_0053e560(c); return true;
    case 0x53e566: fn_0053e566(c); return true;
    case 0x53e573: fn_0053e573(c); return true;
    case 0x53e577: fn_0053e577(c); return true;
    case 0x53e581: fn_0053e581(c); return true;
    case 0x53e595: fn_0053e595(c); return true;
    case 0x53e59f: fn_0053e59f(c); return true;
    case 0x53e5c0: fn_0053e5c0(c); return true;
    case 0x53e5e6: fn_0053e5e6(c); return true;
    case 0x53e5ef: fn_0053e5ef(c); return true;
    case 0x53e604: fn_0053e604(c); return true;
    case 0x53e619: fn_0053e619(c); return true;
    case 0x53e620: fn_0053e620(c); return true;
    case 0x53e627: fn_0053e627(c); return true;
    case 0x53e629: fn_0053e629(c); return true;
    case 0x53e630: fn_0053e630(c); return true;
    case 0x53e643: fn_0053e643(c); return true;
    case 0x53e64e: fn_0053e64e(c); return true;
    case 0x53e650: fn_0053e650(c); return true;
    case 0x53e652: fn_0053e652(c); return true;
    case 0x53e664: fn_0053e664(c); return true;
    case 0x53e669: fn_0053e669(c); return true;
    case 0x53e67c: fn_0053e67c(c); return true;
    case 0x53e68a: fn_0053e68a(c); return true;
    case 0x53e697: fn_0053e697(c); return true;
    case 0x53e69b: fn_0053e69b(c); return true;
    case 0x53e6a5: fn_0053e6a5(c); return true;
    case 0x53e6c0: fn_0053e6c0(c); return true;
    case 0x53e6e7: fn_0053e6e7(c); return true;
    case 0x53e700: fn_0053e700(c); return true;
    case 0x53e70a: fn_0053e70a(c); return true;
    case 0x53e71b: fn_0053e71b(c); return true;
    case 0x53e723: fn_0053e723(c); return true;
    case 0x53e72a: fn_0053e72a(c); return true;
    case 0x53e731: fn_0053e731(c); return true;
    case 0x53e733: fn_0053e733(c); return true;
    case 0x53e73a: fn_0053e73a(c); return true;
    default: return false;
    }
}
