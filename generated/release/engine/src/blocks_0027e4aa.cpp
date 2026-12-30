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
__attribute__((noinline)) void fn_0067e4aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 0067e4aa MOV EAX,dword ptr [ECX + 0x44] */
    {   /* 0067e4ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e4afu; recomp_jump(c, 0x67e4e6u); return; }  /* 0067e4af JNE 0x67e4e6 */
    c->eip = 0x67e4afu; recomp_jump(c, 0x67e4b1u); return;
}
__attribute__((noinline)) void fn_0067e4b1(X86 *RECOMP_CTX c) {
    {   /* 0067e4b1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067e4b3 MOV ECX,EDI */
    {   /* 0067e4b5 CALL 0x46a4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e4bau);
        recomp_call(c, 0x46a4e0u);
    }
    c->eip = 0x67e4b5u; recomp_jump(c, 0x67e4bau); return;
}
__attribute__((noinline)) void fn_0067e4ba(X86 *RECOMP_CTX c) {
    {   /* 0067e4ba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e4bc MOV ECX,ESI */
    {   /* 0067e4be CALL 0x464b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e4c3u);
        recomp_call(c, 0x464b30u);
    }
    c->eip = 0x67e4beu; recomp_jump(c, 0x67e4c3u); return;
}
__attribute__((noinline)) void fn_0067e4c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067e4c3 MOV EDX,dword ptr [ESI] */
    {   /* 0067e4c5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e4c7 MOV ECX,ESI */
    {   /* 0067e4c9 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x67e4cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e4c9u; recomp_jump(c, 0x67e4cfu); return;
}
__attribute__((noinline)) void fn_0067e4cf(X86 *RECOMP_CTX c) {
    c->eip = 0x67e4cfu; recomp_jump(c, 0x67e4e6u); return;  /* 0067e4cf JMP 0x67e4e6 */
}
__attribute__((noinline)) void fn_0067e4d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067e4d1 MOV EAX,dword ptr [ESI] */
    {   /* 0067e4d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e4d5 MOV ECX,ESI */
    {   /* 0067e4d7 CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x67e4ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e4d7u; recomp_jump(c, 0x67e4ddu); return;
}
__attribute__((noinline)) void fn_0067e4dd(X86 *RECOMP_CTX c) {
    {   /* 0067e4dd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e4df MOV ECX,ESI */
    {   /* 0067e4e1 CALL 0x464b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e4e6u);
        recomp_call(c, 0x464b30u);
    }
    c->eip = 0x67e4e1u; recomp_jump(c, 0x67e4e6u); return;
}
__attribute__((noinline)) void fn_0067e4e6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8cu));  /* 0067e4e6 MOV ESI,dword ptr [ESI + 0x8c] */
    {   /* 0067e4ec TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e4eeu; recomp_jump(c, 0x67e686u); return; }  /* 0067e4ee JE 0x67e686 */
    c->eip = 0x67e4eeu; recomp_jump(c, 0x67e4f4u); return;
}
__attribute__((noinline)) void fn_0067e4f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0067e4f4 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0067e4f8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e4f9 MOV ECX,ESI */
    {   /* 0067e4fb CALL 0x686a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e500u);
        recomp_call(c, 0x686a30u);
    }
    c->eip = 0x67e4fbu; recomp_jump(c, 0x67e500u); return;
}
__attribute__((noinline)) void fn_0067e500(X86 *RECOMP_CTX c) {
    {   /* 0067e500 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067e501 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067e502 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0067e503 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0067e504 ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0067e507 RET 0x4 */
}
__attribute__((noinline)) void fn_0067e50a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x80u), (uint32_t)(0x1u));  /* 0067e50a MOV dword ptr [ESI + 0x80],0x1 */
    c->eip = 0x67e50au; recomp_jump(c, 0x67e514u); return;
}
__attribute__((noinline)) void fn_0067e514(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0067e514 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 0067e517 SHR EDX,0x5 */
    {   /* 0067e51a TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e51du; recomp_jump(c, 0x67e686u); return; }  /* 0067e51d JNE 0x67e686 */
    c->eip = 0x67e51du; recomp_jump(c, 0x67e523u); return;
}
__attribute__((noinline)) void fn_0067e523(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067e523 MOV ECX,ESI */
    {   /* 0067e525 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e52au);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67e525u; recomp_jump(c, 0x67e52au); return;
}
__attribute__((noinline)) void fn_0067e52a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[0] + 0x318u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2e90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32(c->r[6]);  /* 0067e536 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e538 MOV ECX,ESI */
    {   /* 0067e53a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067e53e CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e544u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e53eu; recomp_jump(c, 0x67e544u); return;
}
__attribute__((noinline)) void fn_0067e544(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0067e544 FLD float ptr [ESP + 0x10] */
    {   /* 0067e548 FCOMP float ptr [EAX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[0] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067e54b FNSTSW AX */
    {   /* 0067e54d TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e550u; recomp_jump(c, 0x67e57fu); return; }  /* 0067e550 JNE 0x67e57f */
    c->eip = 0x67e550u; recomp_jump(c, 0x67e552u); return;
}
__attribute__((noinline)) void fn_0067e552(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0067e552 MOV EDI,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e554 MOV ECX,ESI */
    {   /* 0067e556 CALL dword ptr [EDI + 0x174] */
        uint32_t t_ = rd32((c->r[7] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e55cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e556u; recomp_jump(c, 0x67e55cu); return;
}
__attribute__((noinline)) void fn_0067e55c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0067e55c MOV EDX,dword ptr [EAX] */
    {   /* 0067e55e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e560 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e562 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e564 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[1] = c->r[4];  /* 0067e567 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067e569 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067e56b MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067e56e MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0067e571 MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0067e574 MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = c->r[6];  /* 0067e577 MOV ECX,ESI */
    {   /* 0067e579 CALL dword ptr [EDI + 0x208] */
        uint32_t t_ = rd32((c->r[7] + 0x208u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e57fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e579u; recomp_jump(c, 0x67e57fu); return;
}
__attribute__((noinline)) void fn_0067e57f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0067e57f FLD float ptr [ESP + 0x3c] */
    c->r[2] = rd32(c->r[6]);  /* 0067e583 MOV EDX,dword ptr [ESI] */
    {   /* 0067e585 FMUL float ptr [ESI + 0x5c] */
        double v_ = (double)rdf32((c->r[6] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = c->r[6];  /* 0067e588 MOV ECX,ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0067e58a MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0067e592 MOV dword ptr [ESP + 0x34],0x0 */
    {   /* 0067e59a FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067e59e CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e5a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e59eu; recomp_jump(c, 0x67e5a4u); return;
}
__attribute__((noinline)) void fn_0067e5a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0067e5a4 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067e5a6 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067e5a9 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0067e5ac MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0067e5b0 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 0067e5b2 MOV dword ptr [ESP + 0x24],ECX */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0067e5b6 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0067e5ba LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0067e5be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0067e5bf MOV dword ptr [ESP + 0x2c],EDX */
    c->r[2] = rd32(c->r[6]);  /* 0067e5c3 MOV EDX,dword ptr [ESI] */
    {   /* 0067e5c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e5c6 MOV ECX,ESI */
    {   /* 0067e5c8 CALL dword ptr [EDX + 0x1b4] */
        uint32_t t_ = rd32((c->r[2] + 0x1b4u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e5ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e5c8u; recomp_jump(c, 0x67e5ceu); return;
}
__attribute__((noinline)) void fn_0067e5ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067e5ce MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e5d0 MOV ECX,ESI */
    {   /* 0067e5d2 CALL dword ptr [EDX + 0x210] */
        uint32_t t_ = rd32((c->r[2] + 0x210u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e5d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e5d2u; recomp_jump(c, 0x67e5d8u); return;
}
__attribute__((noinline)) void fn_0067e5d8(X86 *RECOMP_CTX c) {
    {   /* 0067e5d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e5dau; recomp_jump(c, 0x67e686u); return; }  /* 0067e5da JE 0x67e686 */
    c->eip = 0x67e5dau; recomp_jump(c, 0x67e5e0u); return;
}
__attribute__((noinline)) void fn_0067e5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067e5e0 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e5e2 MOV ECX,ESI */
    {   /* 0067e5e4 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e5eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e5e4u; recomp_jump(c, 0x67e5eau); return;
}
__attribute__((noinline)) void fn_0067e5ea(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0067e5ea MOV EDI,dword ptr [EAX] */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 0067e5ec MOV EBX,dword ptr [EAX + 0x4] */
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 0067e5ef MOV EBP,dword ptr [EAX + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 0067e5f2 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e5f4 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0067e5f6 MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0067e5fa MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0067e5fe MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 0067e602 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e608u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e602u; recomp_jump(c, 0x67e608u); return;
}
__attribute__((noinline)) void fn_0067e608(X86 *RECOMP_CTX c) {
    {   /* 0067e608 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e60au; recomp_jump(c, 0x67e623u); return; }  /* 0067e60a JE 0x67e623 */
    c->eip = 0x67e60au; recomp_jump(c, 0x67e60cu); return;
}
__attribute__((noinline)) void fn_0067e60c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067e60c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e60e MOV ECX,ESI */
    {   /* 0067e610 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e616u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e610u; recomp_jump(c, 0x67e616u); return;
}
__attribute__((noinline)) void fn_0067e616(X86 *RECOMP_CTX c) {
    {   /* 0067e616 ADD EAX,0x13c */
        uint32_t a_ = c->r[0], b_ = 0x13cu;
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0067e61b MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0067e61d MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 0067e620 MOV dword ptr [EAX + 0x8],EBP */
    c->eip = 0x67e620u; recomp_jump(c, 0x67e623u); return;
}
__attribute__((noinline)) void fn_0067e623(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0067e623 FLD float ptr [ESP + 0x14] */
    {   /* 0067e627 FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0067e62b FLD float ptr [ESP + 0x18] */
    {   /* 0067e62f FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0067e633 FLD float ptr [ESP + 0x1c] */
    {   /* 0067e637 FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0067e63b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0067e63d FMUL ST1 */
    fpush_st(c, 2);  /* 0067e63f FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0067e641 FMUL ST3 */
    {   /* 0067e643 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0067e645 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0067e647 FMUL ST4 */
    {   /* 0067e649 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0067e64b FSQRT */
    {   /* 0067e64d FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0067e64f FSTP ST0 */
    fdrop(c);  /* 0067e651 FSTP ST0 */
    {   /* 0067e653 FADD float ptr [ESI + 0x60] */
        double v_ = (double)rdf32((c->r[6] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32((c->r[6] + 0x60u), fto_float(c, ST(c, 0)));  /* 0067e656 FST float ptr [ESI + 0x60] */
    {   /* 0067e659 FCOMP float ptr [0xade478] */
        fcom(c, ST(c, 0), (double)rdf32(0xade478u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067e65f FNSTSW AX */
    {   /* 0067e661 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e664u; recomp_jump(c, 0x67e672u); return; }  /* 0067e664 JNE 0x67e672 */
    c->eip = 0x67e664u; recomp_jump(c, 0x67e666u); return;
}
__attribute__((noinline)) void fn_0067e666(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067e666 MOV EDX,dword ptr [ESI] */
    {   /* 0067e668 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e66a MOV ECX,ESI */
    {   /* 0067e66c CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x67e672u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e66cu; recomp_jump(c, 0x67e672u); return;
}
__attribute__((noinline)) void fn_0067e672(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8cu));  /* 0067e672 MOV ECX,dword ptr [ESI + 0x8c] */
    {   /* 0067e678 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e67au; recomp_jump(c, 0x67e686u); return; }  /* 0067e67a JE 0x67e686 */
    c->eip = 0x67e67au; recomp_jump(c, 0x67e67cu); return;
}
__attribute__((noinline)) void fn_0067e67c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0067e67c MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0067e680 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e681 CALL 0x686a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e686u);
        recomp_call(c, 0x686a30u);
    }
    c->eip = 0x67e681u; recomp_jump(c, 0x67e686u); return;
}
__attribute__((noinline)) void fn_0067e686(X86 *RECOMP_CTX c) {
    {   /* 0067e686 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067e687 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067e688 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0067e689 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0067e68a ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0067e68d RET 0x4 */
}
__attribute__((noinline)) void fn_0067e690(X86 *RECOMP_CTX c) {
    {   /* 0067e690 SUB ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    {   /* 0067e693 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e694 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e695 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e696 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0067e697 MOV EDI,dword ptr [ESP + 0x34] */
    {   /* 0067e69b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0067e69d MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x67e69fu; recomp_jump(c, 0x67e6beu); return; }  /* 0067e69f JE 0x67e6be */
    c->eip = 0x67e69fu; recomp_jump(c, 0x67e6a1u); return;
}
__attribute__((noinline)) void fn_0067e6a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0067e6a1 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067e6a3 MOV ECX,EDI */
    {   /* 0067e6a5 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e6abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e6a5u; recomp_jump(c, 0x67e6abu); return;
}
__attribute__((noinline)) void fn_0067e6ab(X86 *RECOMP_CTX c) {
    {   /* 0067e6ab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e6adu; recomp_jump(c, 0x67e6beu); return; }  /* 0067e6ad JE 0x67e6be */
    c->eip = 0x67e6adu; recomp_jump(c, 0x67e6afu); return;
}
__attribute__((noinline)) void fn_0067e6af(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067e6af MOV ECX,EDI */
    {   /* 0067e6b1 CALL 0x5d5820 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e6b6u);
        recomp_call(c, 0x5d5820u);
    }
    c->eip = 0x67e6b1u; recomp_jump(c, 0x67e6b6u); return;
}
__attribute__((noinline)) void fn_0067e6b6(X86 *RECOMP_CTX c) {
    {   /* 0067e6b6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e6b8u; recomp_jump(c, 0x67e9d2u); return; }  /* 0067e6b8 JNE 0x67e9d2 */
    c->eip = 0x67e6b8u; recomp_jump(c, 0x67e6beu); return;
}
__attribute__((noinline)) void fn_0067e6be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0067e6be MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 0067e6c1 CALL 0x412970 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e6c6u);
        recomp_call(c, 0x412970u);
    }
    c->eip = 0x67e6c1u; recomp_jump(c, 0x67e6c6u); return;
}
__attribute__((noinline)) void fn_0067e6c6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0067e6c6 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0067e6ca FILD dword ptr [ESP + 0x10] */
    {   /* 0067e6ce FMUL float ptr [0xade678] */
        double v_ = (double)rdf32(0xade678u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wrf32((c->r[6] + 0x84u), fto_float(c, ST(c, 0)));  /* 0067e6d4 FST float ptr [ESI + 0x84] */
    fcom(c, ST(c, 0), (double)rdf32(0xade5f0u));  /* 0067e6da FCOM float ptr [0xade5f0] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067e6e0 FNSTSW AX */
    {   /* 0067e6e2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e6e5u; recomp_jump(c, 0x67e6f7u); return; }  /* 0067e6e5 JNE 0x67e6f7 */
    c->eip = 0x67e6e5u; recomp_jump(c, 0x67e6e7u); return;
}
__attribute__((noinline)) void fn_0067e6e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade5f0u);  /* 0067e6e7 MOV ECX,dword ptr [0xade5f0] */
    fdrop(c);  /* 0067e6ed FSTP ST0 */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[1]));  /* 0067e6ef MOV dword ptr [ESI + 0x84],ECX */
    c->eip = 0x67e6f5u; recomp_jump(c, 0x67e710u); return;  /* 0067e6f5 JMP 0x67e710 */
}
__attribute__((noinline)) void fn_0067e6f7(X86 *RECOMP_CTX c) {
    {   /* 0067e6f7 FCOMP float ptr [0xade2b0] */
        fcom(c, ST(c, 0), (double)rdf32(0xade2b0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067e6fd FNSTSW AX */
    {   /* 0067e6ff TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x67e702u; recomp_jump(c, 0x67e710u); return; }  /* 0067e702 JP 0x67e710 */
    c->eip = 0x67e702u; recomp_jump(c, 0x67e704u); return;
}
__attribute__((noinline)) void fn_0067e704(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade2b0u);  /* 0067e704 MOV EDX,dword ptr [0xade2b0] */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[2]));  /* 0067e70a MOV dword ptr [ESI + 0x84],EDX */
    c->eip = 0x67e70au; recomp_jump(c, 0x67e710u); return;
}
__attribute__((noinline)) void fn_0067e710(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0067e710 MOV EBP,dword ptr [ESP + 0x24] */
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 0067e714 MOV EBX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0067e718 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0067e71c SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = c->r[4];  /* 0067e71f MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0067e721 MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0067e723 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0067e726 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = c->r[6];  /* 0067e729 MOV ECX,ESI */
    {   /* 0067e72b CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e730u);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x67e72bu; recomp_jump(c, 0x67e730u); return;
}
__attribute__((noinline)) void fn_0067e730(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067e730 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e732 MOV ECX,ESI */
    {   /* 0067e734 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e73au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e734u; recomp_jump(c, 0x67e73au); return;
}
__attribute__((noinline)) void fn_0067e73a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0067e73a MOV EDI,EAX */
    {   /* 0067e73c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e73eu; recomp_jump(c, 0x67e7bfu); return; }  /* 0067e73e JE 0x67e7bf */
    c->eip = 0x67e73eu; recomp_jump(c, 0x67e740u); return;
}
__attribute__((noinline)) void fn_0067e740(X86 *RECOMP_CTX c) {
    {   /* 0067e740 PUSH 0xacf7ec */
        uint32_t v_ = 0xacf7ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0067e745 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0067e749 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x14cu);  /* 0067e74a LEA ECX,dword ptr [EDI + 0x14c] */
    {   /* 0067e750 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e755u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x67e750u; recomp_jump(c, 0x67e755u); return;
}
__attribute__((noinline)) void fn_0067e755(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0067e755 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0067e759 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[0]);  /* 0067e75a MOV ECX,dword ptr [EAX] */
    {   /* 0067e75c SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[2] = c->r[4];  /* 0067e75f MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0067e761 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0067e763 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067e766 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0067e769 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0067e76c MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0067e76f MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0067e773 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[1] = c->r[4];  /* 0067e776 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[5]));  /* 0067e778 MOV dword ptr [ECX],EBP */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 0067e77a MOV dword ptr [ECX + 0x4],EBX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0067e77d MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = c->r[6];  /* 0067e780 MOV ECX,ESI */
    {   /* 0067e782 CALL 0x687ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e787u);
        recomp_call(c, 0x687ec0u);
    }
    c->eip = 0x67e782u; recomp_jump(c, 0x67e787u); return;
}
__attribute__((noinline)) void fn_0067e787(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 0067e787 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 0067e78b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e78du; recomp_jump(c, 0x67e7bfu); return; }  /* 0067e78d JNE 0x67e7bf */
    c->eip = 0x67e78du; recomp_jump(c, 0x67e78fu); return;
}
__attribute__((noinline)) void fn_0067e78f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0067e78f MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[7]);  /* 0067e793 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[7] + 0x13cu);  /* 0067e795 LEA EAX,dword ptr [EDI + 0x13c] */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0067e79b MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0067e79d MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0067e7a0 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0067e7a3 PUSH 0xa32728 */
        uint32_t v_ = 0xa32728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067e7a8 MOV ECX,EDI */
    {   /* 0067e7aa CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e7adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e7aau; recomp_jump(c, 0x67e7adu); return;
}
__attribute__((noinline)) void fn_0067e7ad(X86 *RECOMP_CTX c) {
    {   /* 0067e7ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e7afu; recomp_jump(c, 0x67e7bfu); return; }  /* 0067e7af JE 0x67e7bf */
    c->eip = 0x67e7afu; recomp_jump(c, 0x67e7b1u); return;
}
__attribute__((noinline)) void fn_0067e7b1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x84u)));  /* 0067e7b1 FLD float ptr [ESI + 0x84] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0067e7b7 FABS */
    {   /* 0067e7b9 FSTP float ptr [EAX + 0x148] */
        wrf32((c->r[0] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x67e7b9u; recomp_jump(c, 0x67e7bfu); return;
}
__attribute__((noinline)) void fn_0067e7bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x88u));  /* 0067e7bf MOV ECX,dword ptr [ESI + 0x88] */
    {   /* 0067e7c5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e7c7u; recomp_jump(c, 0x67e7ceu); return; }  /* 0067e7c7 JE 0x67e7ce */
    c->eip = 0x67e7c7u; recomp_jump(c, 0x67e7c9u); return;
}
__attribute__((noinline)) void fn_0067e7c9(X86 *RECOMP_CTX c) {
    {   /* 0067e7c9 CALL 0x69df40 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e7ceu);
        recomp_call(c, 0x69df40u);
    }
    c->eip = 0x67e7c9u; recomp_jump(c, 0x67e7ceu); return;
}
__attribute__((noinline)) void fn_0067e7ce(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067e7ce MOV ECX,ESI */
    {   /* 0067e7d0 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e7d5u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67e7d0u; recomp_jump(c, 0x67e7d5u); return;
}
__attribute__((noinline)) void fn_0067e7d5(X86 *RECOMP_CTX c) {
    {   /* 0067e7d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 0067e7d7 MOV BL,byte ptr [ESP + 0x38] */
    if (c->eflags_zf) { c->eip = 0x67e7dbu; recomp_jump(c, 0x67e846u); return; }  /* 0067e7db JE 0x67e846 */
    c->eip = 0x67e7dbu; recomp_jump(c, 0x67e7ddu); return;
}
__attribute__((noinline)) void fn_0067e7dd(X86 *RECOMP_CTX c) {
    {   /* 0067e7dd TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e7dfu; recomp_jump(c, 0x67e846u); return; }  /* 0067e7df JNE 0x67e846 */
    c->eip = 0x67e7dfu; recomp_jump(c, 0x67e7e1u); return;
}
__attribute__((noinline)) void fn_0067e7e1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067e7e1 MOV ECX,ESI */
    {   /* 0067e7e3 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e7e8u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67e7e3u; recomp_jump(c, 0x67e7e8u); return;
}
__attribute__((noinline)) void fn_0067e7e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1f4u));  /* 0067e7e8 MOV ECX,dword ptr [EAX + 0x1f4] */
    {   /* 0067e7ee ADD EAX,0x1f0 */
        uint32_t a_ = c->r[0], b_ = 0x1f0u;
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
    {   /* 0067e7f3 TEST CH,CH */
        uint32_t r_ = ((uint8_t)(c->r[1] >> 8) & (uint8_t)(c->r[1] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x67e7f5u; recomp_jump(c, 0x67e801u); return; }  /* 0067e7f5 JNS 0x67e801 */
    c->eip = 0x67e7f5u; recomp_jump(c, 0x67e7f7u); return;
}
__attribute__((noinline)) void fn_0067e7f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067e7f7 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e7f9 MOV ECX,ESI */
    {   /* 0067e7fb CALL dword ptr [EAX + 0x214] */
        uint32_t t_ = rd32((c->r[0] + 0x214u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e801u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e7fbu; recomp_jump(c, 0x67e801u); return;
}
__attribute__((noinline)) void fn_0067e801(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x38u);  /* 0067e801 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0067e805 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067e806 MOV ECX,ESI */
    {   /* 0067e808 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e80du);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67e808u; recomp_jump(c, 0x67e80du); return;
}
__attribute__((noinline)) void fn_0067e80d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067e80d MOV ECX,EAX */
    {   /* 0067e80f CALL 0x571200 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e814u);
        recomp_call(c, 0x571200u);
    }
    c->eip = 0x67e80fu; recomp_jump(c, 0x67e814u); return;
}
__attribute__((noinline)) void fn_0067e814(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 0067e814 MOV EDI,dword ptr [ESP + 0x38] */
    c->r[1] = c->r[6];  /* 0067e818 MOV ECX,ESI */
    {   /* 0067e81a OR EDI,0x4000 */
        uint32_t r_ = (c->r[7] | 0x4000u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067e820 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e825u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67e820u; recomp_jump(c, 0x67e825u); return;
}
__attribute__((noinline)) void fn_0067e825(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x364u));  /* 0067e825 MOV ECX,dword ptr [EAX + 0x364] */
    {   /* 0067e82b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e82du; recomp_jump(c, 0x67e846u); return; }  /* 0067e82d JE 0x67e846 */
    c->eip = 0x67e82du; recomp_jump(c, 0x67e82fu); return;
}
__attribute__((noinline)) void fn_0067e82f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0067e82f MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0067e832 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e834u; recomp_jump(c, 0x67e83eu); return; }  /* 0067e834 JE 0x67e83e */
    c->eip = 0x67e834u; recomp_jump(c, 0x67e836u); return;
}
__attribute__((noinline)) void fn_0067e836(X86 *RECOMP_CTX c) {
    {   /* 0067e836 ADD EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x67e839u; recomp_jump(c, 0x67e83eu); return; }  /* 0067e839 JE 0x67e83e */
    c->eip = 0x67e839u; recomp_jump(c, 0x67e83bu); return;
}
__attribute__((noinline)) void fn_0067e83b(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[7]));  /* 0067e83b MOV dword ptr [EAX + 0x1c],EDI */
    c->eip = 0x67e83bu; recomp_jump(c, 0x67e83eu); return;
}
__attribute__((noinline)) void fn_0067e83e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0067e83e MOV EDX,dword ptr [ECX] */
    {   /* 0067e840 CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e846u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e840u; recomp_jump(c, 0x67e846u); return;
}
__attribute__((noinline)) void fn_0067e846(X86 *RECOMP_CTX c) {
    {   /* 0067e846 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x80u), (uint32_t)(0x2u));  /* 0067e848 MOV dword ptr [ESI + 0x80],0x2 */
    if (!c->eflags_zf) { c->eip = 0x67e852u; recomp_jump(c, 0x67e89bu); return; }  /* 0067e852 JNE 0x67e89b */
    c->eip = 0x67e852u; recomp_jump(c, 0x67e854u); return;
}
__attribute__((noinline)) void fn_0067e854(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067e854 MOV EAX,dword ptr [ESI] */
    c->r[7] = rd32((c->r[6] + 0x6cu));  /* 0067e856 MOV EDI,dword ptr [ESI + 0x6c] */
    c->r[5] = rd32((c->r[6] + 0x68u));  /* 0067e859 MOV EBP,dword ptr [ESI + 0x68] */
    c->r[1] = c->r[6];  /* 0067e85c MOV ECX,ESI */
    {   /* 0067e85e CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e864u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e85eu; recomp_jump(c, 0x67e864u); return;
}
__attribute__((noinline)) void fn_0067e864(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0067e864 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0067e868 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e86d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e872 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e874 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[0]);  /* 0067e875 MOV ECX,dword ptr [EAX] */
    {   /* 0067e877 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e878 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[2] = c->r[4];  /* 0067e87b MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0067e87d MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0067e87f MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067e882 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0067e885 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = c->r[6];  /* 0067e888 MOV ECX,ESI */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0067e88a MOV dword ptr [EDX + 0x8],EAX */
    {   /* 0067e88d CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e892u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x67e88du; recomp_jump(c, 0x67e892u); return;
}
__attribute__((noinline)) void fn_0067e892(X86 *RECOMP_CTX c) {
    {   /* 0067e892 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e893 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0067e894 MOV ECX,EBP */
    {   /* 0067e896 CALL 0x6843c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e89bu);
        recomp_call(c, 0x6843c0u);
    }
    c->eip = 0x67e896u; recomp_jump(c, 0x67e89bu); return;
}
__attribute__((noinline)) void fn_0067e89b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067e89b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e89d MOV ECX,ESI */
    {   /* 0067e89f CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e8a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e89fu; recomp_jump(c, 0x67e8a5u); return;
}
__attribute__((noinline)) void fn_0067e8a5(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0067e8a5 MOV EDI,EAX */
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0067e8a7 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 0067e8aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e8acu; recomp_jump(c, 0x67e8c3u); return; }  /* 0067e8ac JE 0x67e8c3 */
    c->eip = 0x67e8acu; recomp_jump(c, 0x67e8aeu); return;
}
__attribute__((noinline)) void fn_0067e8ae(X86 *RECOMP_CTX c) {
    {   /* 0067e8ae CMP dword ptr [EAX + 0x98],0x47444946 */
        uint32_t ad_ = (c->r[0] + 0x98u);
        uint32_t a_ = rd32(ad_), b_ = 0x47444946u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e8b8u; recomp_jump(c, 0x67e8c3u); return; }  /* 0067e8b8 JNE 0x67e8c3 */
    c->eip = 0x67e8b8u; recomp_jump(c, 0x67e8bau); return;
}
__attribute__((noinline)) void fn_0067e8ba(X86 *RECOMP_CTX c) {
    {   /* 0067e8ba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e8bb CALL 0x47a2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e8c0u);
        recomp_call(c, 0x47a2e0u);
    }
    c->eip = 0x67e8bbu; recomp_jump(c, 0x67e8c0u); return;
}
__attribute__((noinline)) void fn_0067e8c0(X86 *RECOMP_CTX c) {
    {   /* 0067e8c0 ADD ESP,0x4 */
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
    c->eip = 0x67e8c0u; recomp_jump(c, 0x67e8c3u); return;
}
__attribute__((noinline)) void fn_0067e8c3(X86 *RECOMP_CTX c) {
    {   /* 0067e8c3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e8c5u; recomp_jump(c, 0x67e969u); return; }  /* 0067e8c5 JE 0x67e969 */
    c->eip = 0x67e8c5u; recomp_jump(c, 0x67e8cbu); return;
}
__attribute__((noinline)) void fn_0067e8cb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 0067e8cb MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 0067e8ce TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e8d0u; recomp_jump(c, 0x67e969u); return; }  /* 0067e8d0 JE 0x67e969 */
    c->eip = 0x67e8d0u; recomp_jump(c, 0x67e8d6u); return;
}
__attribute__((noinline)) void fn_0067e8d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0067e8d6 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067e8d8 MOV ECX,EDI */
    {   /* 0067e8da CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e8ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e8dau; recomp_jump(c, 0x67e8ddu); return;
}
__attribute__((noinline)) void fn_0067e8dd(X86 *RECOMP_CTX c) {
    {   /* 0067e8dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e8dfu; recomp_jump(c, 0x67e8f3u); return; }  /* 0067e8df JE 0x67e8f3 */
    c->eip = 0x67e8dfu; recomp_jump(c, 0x67e8e1u); return;
}
__attribute__((noinline)) void fn_0067e8e1(X86 *RECOMP_CTX c) {
    {   /* 0067e8e1 CMP EAX,0xb48460 */
        uint32_t a_ = c->r[0], b_ = 0xb48460u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e8e6u; recomp_jump(c, 0x67e9dcu); return; }  /* 0067e8e6 JE 0x67e9dc */
    c->eip = 0x67e8e6u; recomp_jump(c, 0x67e8ecu); return;
}
__attribute__((noinline)) void fn_0067e8ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0067e8ec MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0067e8ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e8f1u; recomp_jump(c, 0x67e8e1u); return; }  /* 0067e8f1 JNE 0x67e8e1 */
    c->eip = 0x67e8f1u; recomp_jump(c, 0x67e8f3u); return;
}
__attribute__((noinline)) void fn_0067e8f3(X86 *RECOMP_CTX c) {
    {   /* 0067e8f3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67e8f3u; recomp_jump(c, 0x67e8f5u); return;
}
__attribute__((noinline)) void fn_0067e8f5(X86 *RECOMP_CTX c) {
    {   /* 0067e8f5 NEG AL */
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
    {   /* 0067e8f7 SBB EAX,EAX */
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
    {   /* 0067e8f9 AND EAX,EDI */
        uint32_t r_ = (c->r[0] & c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0067e8fb MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x67e8fdu; recomp_jump(c, 0x67e969u); return; }  /* 0067e8fd JE 0x67e969 */
    c->eip = 0x67e8fdu; recomp_jump(c, 0x67e8ffu); return;
}
__attribute__((noinline)) void fn_0067e8ff(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x38u);  /* 0067e8ff LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0067e903 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e904 PUSH 0xa32710 */
        uint32_t v_ = 0xa32710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x58u);  /* 0067e909 LEA ECX,dword ptr [EDI + 0x58] */
    {   /* 0067e90c CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e911u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x67e90cu; recomp_jump(c, 0x67e911u); return;
}
__attribute__((noinline)) void fn_0067e911(X86 *RECOMP_CTX c) {
    {   /* 0067e911 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e913u; recomp_jump(c, 0x67e969u); return; }  /* 0067e913 JE 0x67e969 */
    c->eip = 0x67e913u; recomp_jump(c, 0x67e915u); return;
}
__attribute__((noinline)) void fn_0067e915(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 0067e915 MOV EBP,dword ptr [ESP + 0x38] */
    {   /* 0067e919 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e91bu; recomp_jump(c, 0x67e969u); return; }  /* 0067e91b JE 0x67e969 */
    c->eip = 0x67e91bu; recomp_jump(c, 0x67e91du); return;
}
__attribute__((noinline)) void fn_0067e91d(X86 *RECOMP_CTX c) {
    {   /* 0067e91d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067e91f MOV ECX,EDI */
    {   /* 0067e921 CALL 0x46a4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e926u);
        recomp_call(c, 0x46a4e0u);
    }
    c->eip = 0x67e921u; recomp_jump(c, 0x67e926u); return;
}
__attribute__((noinline)) void fn_0067e926(X86 *RECOMP_CTX c) {
    {   /* 0067e926 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e928 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e92a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e92c PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e931 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e933 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0067e935 MOV ECX,EBP */
    {   /* 0067e937 CALL 0x715390 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e93cu);
        recomp_call(c, 0x715390u);
    }
    c->eip = 0x67e937u; recomp_jump(c, 0x67e93cu); return;
}
__attribute__((noinline)) void fn_0067e93c(X86 *RECOMP_CTX c) {
    {   /* 0067e93c OR byte ptr [EDI + 0x8],0x8 */
        uint32_t ad_ = (c->r[7] + 0x8u);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 0067e940 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 0067e946 FCHS */
    {   /* 0067e948 FSTP float ptr [EBP + 0x48] */
        wrf32((c->r[5] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x8cu));  /* 0067e94b MOV ECX,dword ptr [ESI + 0x8c] */
    {   /* 0067e951 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e953u; recomp_jump(c, 0x67e969u); return; }  /* 0067e953 JE 0x67e969 */
    c->eip = 0x67e953u; recomp_jump(c, 0x67e955u); return;
}
__attribute__((noinline)) void fn_0067e955(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x30u)));  /* 0067e955 FLD float ptr [EBP + 0x30] */
    {   /* 0067e958 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e959 FMUL float ptr [0x9edbf8] */
        double v_ = (double)rdf32(0x9edbf8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0067e95f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067e962 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e964 CALL 0x6866b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e969u);
        recomp_call(c, 0x6866b0u);
    }
    c->eip = 0x67e964u; recomp_jump(c, 0x67e969u); return;
}
__attribute__((noinline)) void fn_0067e969(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 0067e969 MOV EDX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[2] + 0x20u));  /* 0067e96f MOV ECX,dword ptr [EDX + 0x20] */
    {   /* 0067e972 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e974u; recomp_jump(c, 0x67e9d2u); return; }  /* 0067e974 JE 0x67e9d2 */
    c->eip = 0x67e974u; recomp_jump(c, 0x67e976u); return;
}
__attribute__((noinline)) void fn_0067e976(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0067e976 MOV EAX,dword ptr [ESI + 0x74] */
    c->r[0] = rd32((c->r[0] + 0x8cu));  /* 0067e979 MOV EAX,dword ptr [EAX + 0x8c] */
    {   /* 0067e97f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e981u; recomp_jump(c, 0x67e9d2u); return; }  /* 0067e981 JE 0x67e9d2 */
    c->eip = 0x67e981u; recomp_jump(c, 0x67e983u); return;
}
__attribute__((noinline)) void fn_0067e983(X86 *RECOMP_CTX c) {
    {   /* 0067e983 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67e985u; recomp_jump(c, 0x67e9d2u); return; }  /* 0067e985 JNE 0x67e9d2 */
    c->eip = 0x67e985u; recomp_jump(c, 0x67e987u); return;
}
__attribute__((noinline)) void fn_0067e987(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0067e987 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0067e98a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e98c PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e991 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e992 CALL 0x6953c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e997u);
        recomp_call(c, 0x6953c0u);
    }
    c->eip = 0x67e992u; recomp_jump(c, 0x67e997u); return;
}
__attribute__((noinline)) void fn_0067e997(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0067e997 MOV EDI,EAX */
    {   /* 0067e999 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67e99bu; recomp_jump(c, 0x67e9d2u); return; }  /* 0067e99b JE 0x67e9d2 */
    c->eip = 0x67e99bu; recomp_jump(c, 0x67e99du); return;
}
__attribute__((noinline)) void fn_0067e99d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067e99d MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067e99f MOV ECX,ESI */
    {   /* 0067e9a1 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67e9a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67e9a1u; recomp_jump(c, 0x67e9a7u); return;
}
__attribute__((noinline)) void fn_0067e9a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0067e9a7 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067e9a9 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067e9ac MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0067e9af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e9b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e9b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067e9b2 MOV ECX,EDI */
    {   /* 0067e9b4 CALL 0x69e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e9b9u);
        recomp_call(c, 0x69e050u);
    }
    c->eip = 0x67e9b4u; recomp_jump(c, 0x67e9b9u); return;
}
__attribute__((noinline)) void fn_0067e9b9(X86 *RECOMP_CTX c) {
    {   /* 0067e9b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067e9bb MOV ECX,EDI */
    {   /* 0067e9bd CALL 0x69dec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e9c2u);
        recomp_call(c, 0x69dec0u);
    }
    c->eip = 0x67e9bdu; recomp_jump(c, 0x67e9c2u); return;
}
__attribute__((noinline)) void fn_0067e9c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067e9c2 MOV ECX,EDI */
    {   /* 0067e9c4 CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e9c9u);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x67e9c4u; recomp_jump(c, 0x67e9c9u); return;
}
__attribute__((noinline)) void fn_0067e9c9(X86 *RECOMP_CTX c) {
    {   /* 0067e9c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e9ca CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67e9cfu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x67e9cau; recomp_jump(c, 0x67e9cfu); return;
}
__attribute__((noinline)) void fn_0067e9cf(X86 *RECOMP_CTX c) {
    {   /* 0067e9cf ADD ESP,0x4 */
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
    c->eip = 0x67e9cfu; recomp_jump(c, 0x67e9d2u); return;
}
__attribute__((noinline)) void fn_0067e9d2(X86 *RECOMP_CTX c) {
    {   /* 0067e9d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067e9d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067e9d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0067e9d5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0067e9d6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0067e9d9 RET 0x18 */
}
__attribute__((noinline)) void fn_0067e9dc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0067e9dc MOV AL,0x1 */
    c->eip = 0x67e9deu; recomp_jump(c, 0x67e8f5u); return;  /* 0067e9de JMP 0x67e8f5 */
}
__attribute__((noinline)) void fn_0067e9f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0067e9f0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067e9f6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e9f8 PUSH 0x985dbb */
        uint32_t v_ = 0x985dbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067e9fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0067e9fe MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067ea02 MOV dword ptr FS:[0x0],ESP */
    {   /* 0067ea09 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea0a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea0b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067ea0c MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0067ea0e MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0067ea12 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea13 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067ea14 MOV ECX,ESI */
    {   /* 0067ea16 CALL 0x687df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea1bu);
        recomp_call(c, 0x687df0u);
    }
    c->eip = 0x67ea16u; recomp_jump(c, 0x67ea1bu); return;
}
__attribute__((noinline)) void fn_0067ea1b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067ea1b MOV ECX,ESI */
    {   /* 0067ea1d CALL 0x67e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea22u);
        recomp_call(c, 0x67e300u);
    }
    c->eip = 0x67ea1du; recomp_jump(c, 0x67ea22u); return;
}
__attribute__((noinline)) void fn_0067ea22(X86 *RECOMP_CTX c) {
    {   /* 0067ea22 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067ea23 MOV ECX,ESI */
    {   /* 0067ea25 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea2au);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x67ea25u; recomp_jump(c, 0x67ea2au); return;
}
__attribute__((noinline)) void fn_0067ea2a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067ea2a MOV ECX,EAX */
    {   /* 0067ea2c CALL 0x4ca9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea31u);
        recomp_call(c, 0x4ca9b0u);
    }
    c->eip = 0x67ea2cu; recomp_jump(c, 0x67ea31u); return;
}
__attribute__((noinline)) void fn_0067ea31(X86 *RECOMP_CTX c) {
    {   /* 0067ea31 CMP dword ptr [ESI + 0x80],0x2 */
        uint32_t ad_ = (c->r[6] + 0x80u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ea38u; recomp_jump(c, 0x67ea87u); return; }  /* 0067ea38 JE 0x67ea87 */
    c->eip = 0x67ea38u; recomp_jump(c, 0x67ea3au); return;
}
__attribute__((noinline)) void fn_0067ea3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0067ea3a MOV EAX,dword ptr [ESI + 0x74] */
    c->r[1] = rd32((c->r[0] + 0x84u));  /* 0067ea3d MOV ECX,dword ptr [EAX + 0x84] */
    {   /* 0067ea43 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ea45u; recomp_jump(c, 0x67ea87u); return; }  /* 0067ea45 JE 0x67ea87 */
    c->eip = 0x67ea45u; recomp_jump(c, 0x67ea47u); return;
}
__attribute__((noinline)) void fn_0067ea47(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x88u));  /* 0067ea47 MOV EDI,dword ptr [ESI + 0x88] */
    {   /* 0067ea4d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[1];  /* 0067ea4f MOV EAX,ECX */
    c->r[3] = rd32((c->r[0] + 0xcu));  /* 0067ea51 MOV EBX,dword ptr [EAX + 0xc] */
    if (c->eflags_zf) { c->eip = 0x67ea54u; recomp_jump(c, 0x67ea70u); return; }  /* 0067ea54 JE 0x67ea70 */
    c->eip = 0x67ea54u; recomp_jump(c, 0x67ea56u); return;
}
__attribute__((noinline)) void fn_0067ea56(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067ea56 MOV ECX,EDI */
    {   /* 0067ea58 CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea5du);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x67ea58u; recomp_jump(c, 0x67ea5du); return;
}
__attribute__((noinline)) void fn_0067ea5d(X86 *RECOMP_CTX c) {
    {   /* 0067ea5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea5e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea63u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x67ea5eu; recomp_jump(c, 0x67ea63u); return;
}
__attribute__((noinline)) void fn_0067ea63(X86 *RECOMP_CTX c) {
    {   /* 0067ea63 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x88u), (uint32_t)(0x0u));  /* 0067ea66 MOV dword ptr [ESI + 0x88],0x0 */
    c->eip = 0x67ea66u; recomp_jump(c, 0x67ea70u); return;
}
__attribute__((noinline)) void fn_0067ea70(X86 *RECOMP_CTX c) {
    {   /* 0067ea70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea72 PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea77 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ea79 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067ea7a MOV ECX,ESI */
    {   /* 0067ea7c CALL 0x646440 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ea81u);
        recomp_call(c, 0x646440u);
    }
    c->eip = 0x67ea7cu; recomp_jump(c, 0x67ea81u); return;
}
__attribute__((noinline)) void fn_0067ea81(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[0]));  /* 0067ea81 MOV dword ptr [ESI + 0x88],EAX */
    c->eip = 0x67ea81u; recomp_jump(c, 0x67ea87u); return;
}
__attribute__((noinline)) void fn_0067ea87(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067ea87 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067ea89 MOV ECX,ESI */
    {   /* 0067ea8b CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ea91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ea8bu; recomp_jump(c, 0x67ea91u); return;
}
__attribute__((noinline)) void fn_0067ea91(X86 *RECOMP_CTX c) {
    {   /* 0067ea91 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ea93u; recomp_jump(c, 0x67eab5u); return; }  /* 0067ea93 JE 0x67eab5 */
    c->eip = 0x67ea93u; recomp_jump(c, 0x67ea95u); return;
}
__attribute__((noinline)) void fn_0067ea95(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 0067ea95 MOV EAX,dword ptr [ESI + 0x84] */
    c->r[2] = rd32(c->r[6]);  /* 0067ea9b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067ea9d MOV ECX,ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0067ea9f MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0067eaa3 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67eaa9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eaa3u; recomp_jump(c, 0x67eaa9u); return;
}
__attribute__((noinline)) void fn_0067eaa9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0067eaa9 FLD float ptr [ESP + 0x20] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0067eaad FABS */
    {   /* 0067eaaf FSTP float ptr [EAX + 0x148] */
        wrf32((c->r[0] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x67eaafu; recomp_jump(c, 0x67eab5u); return;
}
__attribute__((noinline)) void fn_0067eab5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8cu));  /* 0067eab5 MOV EAX,dword ptr [ESI + 0x8c] */
    c->r[2] = rd32(c->r[6]);  /* 0067eabb MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067eabd MOV ECX,ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0067eabf MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[6] + 0x8cu), (uint32_t)(0x0u));  /* 0067eac3 MOV dword ptr [ESI + 0x8c],0x0 */
    {   /* 0067eacd CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ead3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eacdu; recomp_jump(c, 0x67ead3u); return;
}
__attribute__((noinline)) void fn_0067ead3(X86 *RECOMP_CTX c) {
    {   /* 0067ead3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ead5u; recomp_jump(c, 0x67eb9eu); return; }  /* 0067ead5 JE 0x67eb9e */
    c->eip = 0x67ead5u; recomp_jump(c, 0x67eadbu); return;
}
__attribute__((noinline)) void fn_0067eadb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0067eadb MOV EAX,dword ptr [ESI + 0x74] */
    c->r[1] = rd32((c->r[0] + 0x70u));  /* 0067eade MOV ECX,dword ptr [EAX + 0x70] */
    {   /* 0067eae1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eae3u; recomp_jump(c, 0x67eb9eu); return; }  /* 0067eae3 JE 0x67eb9e */
    c->eip = 0x67eae3u; recomp_jump(c, 0x67eae9u); return;
}
__attribute__((noinline)) void fn_0067eae9(X86 *RECOMP_CTX c) {
    {   /* 0067eae9 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067eaeb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eaf0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67eaebu; recomp_jump(c, 0x67eaf0u); return;
}
__attribute__((noinline)) void fn_0067eaf0(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0067eaf0 MOV EBX,EAX */
    {   /* 0067eaf2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0067eaf5 MOV dword ptr [ESP + 0x1c],EBX */
    {   /* 0067eaf9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0067eafb MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x67eb03u; recomp_jump(c, 0x67eb23u); return; }  /* 0067eb03 JE 0x67eb23 */
    c->eip = 0x67eb03u; recomp_jump(c, 0x67eb05u); return;
}
__attribute__((noinline)) void fn_0067eb05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0067eb05 MOV EAX,dword ptr [ESI + 0x74] */
    c->r[0] = rd32((c->r[0] + 0x70u));  /* 0067eb08 MOV EAX,dword ptr [EAX + 0x70] */
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0067eb0b MOV EDI,dword ptr [EAX + 0xc] */
    c->r[0] = rd32(c->r[6]);  /* 0067eb0e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067eb10 MOV ECX,ESI */
    {   /* 0067eb12 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67eb18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eb12u; recomp_jump(c, 0x67eb18u); return;
}
__attribute__((noinline)) void fn_0067eb18(X86 *RECOMP_CTX c) {
    {   /* 0067eb18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067eb19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067eb1a MOV ECX,EBX */
    {   /* 0067eb1c CALL 0x686ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eb21u);
        recomp_call(c, 0x686ba0u);
    }
    c->eip = 0x67eb1cu; recomp_jump(c, 0x67eb21u); return;
}
__attribute__((noinline)) void fn_0067eb21(X86 *RECOMP_CTX c) {
    c->eip = 0x67eb21u; recomp_jump(c, 0x67eb25u); return;  /* 0067eb21 JMP 0x67eb25 */
}
__attribute__((noinline)) void fn_0067eb23(X86 *RECOMP_CTX c) {
    {   /* 0067eb23 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67eb23u; recomp_jump(c, 0x67eb25u); return;
}
__attribute__((noinline)) void fn_0067eb25(X86 *RECOMP_CTX c) {
    {   /* 0067eb25 CMP dword ptr [ESI + 0x80],0x2 */
        uint32_t ad_ = (c->r[6] + 0x80u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0067eb2c MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[0]));  /* 0067eb34 MOV dword ptr [ESI + 0x8c],EAX */
    if (!c->eflags_zf) { c->eip = 0x67eb3au; recomp_jump(c, 0x67eb9eu); return; }  /* 0067eb3a JNE 0x67eb9e */
    c->eip = 0x67eb3au; recomp_jump(c, 0x67eb3cu); return;
}
__attribute__((noinline)) void fn_0067eb3c(X86 *RECOMP_CTX c) {
    {   /* 0067eb3c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eb3eu; recomp_jump(c, 0x67eb9eu); return; }  /* 0067eb3e JE 0x67eb9e */
    c->eip = 0x67eb3eu; recomp_jump(c, 0x67eb40u); return;
}
__attribute__((noinline)) void fn_0067eb40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067eb40 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067eb42 MOV ECX,ESI */
    {   /* 0067eb44 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67eb4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eb44u; recomp_jump(c, 0x67eb4au); return;
}
__attribute__((noinline)) void fn_0067eb4a(X86 *RECOMP_CTX c) {
    {   /* 0067eb4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eb4cu; recomp_jump(c, 0x67eb53u); return; }  /* 0067eb4c JE 0x67eb53 */
    c->eip = 0x67eb4cu; recomp_jump(c, 0x67eb4eu); return;
}
__attribute__((noinline)) void fn_0067eb4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0067eb4e MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x67eb51u; recomp_jump(c, 0x67eb55u); return;  /* 0067eb51 JMP 0x67eb55 */
}
__attribute__((noinline)) void fn_0067eb53(X86 *RECOMP_CTX c) {
    {   /* 0067eb53 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67eb53u; recomp_jump(c, 0x67eb55u); return;
}
__attribute__((noinline)) void fn_0067eb55(X86 *RECOMP_CTX c) {
    {   /* 0067eb55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067eb56 PUSH 0xb48460 */
        uint32_t v_ = 0xb48460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067eb5b CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eb60u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x67eb5bu; recomp_jump(c, 0x67eb60u); return;
}
__attribute__((noinline)) void fn_0067eb60(X86 *RECOMP_CTX c) {
    {   /* 0067eb60 ADD ESP,0x8 */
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
    {   /* 0067eb63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eb65u; recomp_jump(c, 0x67eb9eu); return; }  /* 0067eb65 JE 0x67eb9e */
    c->eip = 0x67eb65u; recomp_jump(c, 0x67eb67u); return;
}
__attribute__((noinline)) void fn_0067eb67(X86 *RECOMP_CTX c) {
    {   /* 0067eb67 PUSH 0xa32710 */
        uint32_t v_ = 0xa32710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0067eb6c MOV ECX,EAX */
    {   /* 0067eb6e CALL 0x46a4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eb73u);
        recomp_call(c, 0x46a4c0u);
    }
    c->eip = 0x67eb6eu; recomp_jump(c, 0x67eb73u); return;
}
__attribute__((noinline)) void fn_0067eb73(X86 *RECOMP_CTX c) {
    {   /* 0067eb73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eb75u; recomp_jump(c, 0x67eb9eu); return; }  /* 0067eb75 JE 0x67eb9e */
    c->eip = 0x67eb75u; recomp_jump(c, 0x67eb77u); return;
}
__attribute__((noinline)) void fn_0067eb77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x30u)));  /* 0067eb77 FLD float ptr [EAX + 0x30] */
    {   /* 0067eb7a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067eb7b FMUL float ptr [0x9edbf8] */
        double v_ = (double)rdf32(0x9edbf8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0x8cu));  /* 0067eb81 MOV ECX,dword ptr [ESI + 0x8c] */
    {   /* 0067eb87 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067eb8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067eb8c CALL 0x6866b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eb91u);
        recomp_call(c, 0x6866b0u);
    }
    c->eip = 0x67eb8cu; recomp_jump(c, 0x67eb91u); return;
}
__attribute__((noinline)) void fn_0067eb91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8cu));  /* 0067eb91 MOV EAX,dword ptr [ESI + 0x8c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0067eb97 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0067eb9b MOV dword ptr [EAX + 0x10],ECX */
    c->eip = 0x67eb9bu; recomp_jump(c, 0x67eb9eu); return;
}
__attribute__((noinline)) void fn_0067eb9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0067eb9e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0067eba2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067eba3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067eba4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0067ebab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0067ebac ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0067ebaf RET 0x8 */
}
__attribute__((noinline)) void fn_0067ebc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0067ebc0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0067ebc4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ebc5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0067ebc6 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0067ebc8 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0067ebcc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ebcd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067ebce MOV ECX,EDI */
    {   /* 0067ebd0 CALL 0x647340 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ebd5u);
        recomp_call(c, 0x647340u);
    }
    c->eip = 0x67ebd0u; recomp_jump(c, 0x67ebd5u); return;
}
__attribute__((noinline)) void fn_0067ebd5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067ebd5 MOV ECX,EDI */
    {   /* 0067ebd7 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ebdcu);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67ebd7u; recomp_jump(c, 0x67ebdcu); return;
}
__attribute__((noinline)) void fn_0067ebdc(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0067ebdc MOV EBX,EAX */
    {   /* 0067ebde TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ebe0u; recomp_jump(c, 0x67ecf7u); return; }  /* 0067ebe0 JE 0x67ecf7 */
    c->eip = 0x67ebe0u; recomp_jump(c, 0x67ebe6u); return;
}
__attribute__((noinline)) void fn_0067ebe6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 0067ebe6 MOV ECX,dword ptr [EDI + 0x68] */
    {   /* 0067ebe9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067ebeb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x67ebecu; recomp_jump(c, 0x67ec5fu); return; }  /* 0067ebec JE 0x67ec5f */
    c->eip = 0x67ebecu; recomp_jump(c, 0x67ebeeu); return;
}
__attribute__((noinline)) void fn_0067ebee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0067ebee MOV EDX,dword ptr [ECX] */
    {   /* 0067ebf0 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ebf3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ebf0u; recomp_jump(c, 0x67ebf3u); return;
}
__attribute__((noinline)) void fn_0067ebf3(X86 *RECOMP_CTX c) {
    {   /* 0067ebf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ebf5u; recomp_jump(c, 0x67ec5fu); return; }  /* 0067ebf5 JE 0x67ec5f */
    c->eip = 0x67ebf5u; recomp_jump(c, 0x67ebf7u); return;
}
__attribute__((noinline)) void fn_0067ebf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 0067ebf7 MOV ECX,dword ptr [EDI + 0x68] */
    c->r[0] = rd32(c->r[1]);  /* 0067ebfa MOV EAX,dword ptr [ECX] */
    {   /* 0067ebfc CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ebffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ebfcu; recomp_jump(c, 0x67ebffu); return;
}
__attribute__((noinline)) void fn_0067ebff(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067ebff MOV ESI,EAX */
    c->r[2] = rd32(c->r[6]);  /* 0067ec01 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067ec03 MOV ECX,ESI */
    {   /* 0067ec05 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ec0bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ec05u; recomp_jump(c, 0x67ec0bu); return;
}
__attribute__((noinline)) void fn_0067ec0b(X86 *RECOMP_CTX c) {
    {   /* 0067ec0b NEG AL */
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
    {   /* 0067ec0d SBB EAX,EAX */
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
    {   /* 0067ec0f AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 0067ec11 MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x67ec13u; recomp_jump(c, 0x67ec28u); return; }  /* 0067ec13 JE 0x67ec28 */
    c->eip = 0x67ec13u; recomp_jump(c, 0x67ec15u); return;
}
__attribute__((noinline)) void fn_0067ec15(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0067ec15 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0067ec19 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ec1a CALL 0x646350 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ec1fu);
        recomp_call(c, 0x646350u);
    }
    c->eip = 0x67ec1au; recomp_jump(c, 0x67ec1fu); return;
}
__attribute__((noinline)) void fn_0067ec1f(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[0] + 0x2u)));  /* 0067ec1f MOVZX ESI,word ptr [EAX + 0x2] */
    c->eip = 0x67ec23u; recomp_jump(c, 0x67ecb8u); return;  /* 0067ec23 JMP 0x67ecb8 */
}
__attribute__((noinline)) void fn_0067ec28(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067ec28 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067ec2a MOV ECX,ESI */
    {   /* 0067ec2c CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ec32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ec2cu; recomp_jump(c, 0x67ec32u); return;
}
__attribute__((noinline)) void fn_0067ec32(X86 *RECOMP_CTX c) {
    {   /* 0067ec32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ec33 CALL 0x479090 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ec38u);
        recomp_call(c, 0x479090u);
    }
    c->eip = 0x67ec33u; recomp_jump(c, 0x67ec38u); return;
}
__attribute__((noinline)) void fn_0067ec38(X86 *RECOMP_CTX c) {
    {   /* 0067ec38 ADD ESP,0x4 */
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
    {   /* 0067ec3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ec3du; recomp_jump(c, 0x67ec56u); return; }  /* 0067ec3d JE 0x67ec56 */
    c->eip = 0x67ec3du; recomp_jump(c, 0x67ec3fu); return;
}
__attribute__((noinline)) void fn_0067ec3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0067ec3f MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0067ec42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ec44u; recomp_jump(c, 0x67ec56u); return; }  /* 0067ec44 JE 0x67ec56 */
    c->eip = 0x67ec44u; recomp_jump(c, 0x67ec46u); return;
}
__attribute__((noinline)) void fn_0067ec46(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0067ec46 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0067ec4a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ec4b CALL 0x48fd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ec50u);
        recomp_call(c, 0x48fd40u);
    }
    c->eip = 0x67ec4bu; recomp_jump(c, 0x67ec50u); return;
}
__attribute__((noinline)) void fn_0067ec50(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[0] + 0x2u)));  /* 0067ec50 MOVZX ESI,word ptr [EAX + 0x2] */
    c->eip = 0x67ec54u; recomp_jump(c, 0x67ecb8u); return;  /* 0067ec54 JMP 0x67ecb8 */
}
__attribute__((noinline)) void fn_0067ec56(X86 *RECOMP_CTX c) {
    {   /* 0067ec56 CALL 0x526c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ec5bu);
        recomp_call(c, 0x526c50u);
    }
    c->eip = 0x67ec56u; recomp_jump(c, 0x67ec5bu); return;
}
__attribute__((noinline)) void fn_0067ec5b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067ec5b MOV ESI,EAX */
    c->eip = 0x67ec5du; recomp_jump(c, 0x67ecb8u); return;  /* 0067ec5d JMP 0x67ecb8 */
}
__attribute__((noinline)) void fn_0067ec5f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0067ec5f MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067ec61 MOV ECX,EDI */
    {   /* 0067ec63 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ec69u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ec63u; recomp_jump(c, 0x67ec69u); return;
}
__attribute__((noinline)) void fn_0067ec69(X86 *RECOMP_CTX c) {
    {   /* 0067ec69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ec6a CALL 0x479090 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ec6fu);
        recomp_call(c, 0x479090u);
    }
    c->eip = 0x67ec6au; recomp_jump(c, 0x67ec6fu); return;
}
__attribute__((noinline)) void fn_0067ec6f(X86 *RECOMP_CTX c) {
    {   /* 0067ec6f ADD ESP,0x4 */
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
    {   /* 0067ec72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ec74u; recomp_jump(c, 0x67ec98u); return; }  /* 0067ec74 JE 0x67ec98 */
    c->eip = 0x67ec74u; recomp_jump(c, 0x67ec76u); return;
}
__attribute__((noinline)) void fn_0067ec76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0067ec76 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 0067ec79 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ec7bu; recomp_jump(c, 0x67ec98u); return; }  /* 0067ec7b JE 0x67ec98 */
    c->eip = 0x67ec7bu; recomp_jump(c, 0x67ec7du); return;
}
__attribute__((noinline)) void fn_0067ec7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067ec7d MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0067ec80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ec82u; recomp_jump(c, 0x67ec91u); return; }  /* 0067ec82 JE 0x67ec91 */
    c->eip = 0x67ec82u; recomp_jump(c, 0x67ec84u); return;
}
__attribute__((noinline)) void fn_0067ec84(X86 *RECOMP_CTX c) {
    {   /* 0067ec84 ADD EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x67ec87u; recomp_jump(c, 0x67ec91u); return; }  /* 0067ec87 JE 0x67ec91 */
    c->eip = 0x67ec87u; recomp_jump(c, 0x67ec89u); return;
}
__attribute__((noinline)) void fn_0067ec89(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x1cu));  /* 0067ec89 MOV ESI,dword ptr [EAX + 0x1c] */
    c->r[6] = shr32_f(c, c->r[6], 0x10u);  /* 0067ec8c SHR ESI,0x10 */
    c->eip = 0x67ec8fu; recomp_jump(c, 0x67ecb8u); return;  /* 0067ec8f JMP 0x67ecb8 */
}
__attribute__((noinline)) void fn_0067ec91(X86 *RECOMP_CTX c) {
    {   /* 0067ec91 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = shr32_f(c, c->r[6], 0x10u);  /* 0067ec93 SHR ESI,0x10 */
    c->eip = 0x67ec96u; recomp_jump(c, 0x67ecb8u); return;  /* 0067ec96 JMP 0x67ecb8 */
}
__attribute__((noinline)) void fn_0067ec98(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad0e78u);  /* 0067ec98 MOV ESI,dword ptr [0xad0e78] */
    {   /* 0067ec9e INC ESI */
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
    {   /* 0067ec9f AND ESI,0xffff */
        uint32_t r_ = (c->r[6] & 0xffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xad0e78u, (uint32_t)(c->r[6]));  /* 0067eca5 MOV dword ptr [0xad0e78],ESI */
    if (!c->eflags_zf) { c->eip = 0x67ecabu; recomp_jump(c, 0x67ecb8u); return; }  /* 0067ecab JNE 0x67ecb8 */
    c->eip = 0x67ecabu; recomp_jump(c, 0x67ecadu); return;
}
__attribute__((noinline)) void fn_0067ecad(X86 *RECOMP_CTX c) {
    c->r[6] = 0xau;  /* 0067ecad MOV ESI,0xa */
    wr32(0xad0e78u, (uint32_t)(c->r[6]));  /* 0067ecb2 MOV dword ptr [0xad0e78],ESI */
    c->eip = 0x67ecb2u; recomp_jump(c, 0x67ecb8u); return;
}
__attribute__((noinline)) void fn_0067ecb8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0067ecb8 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0067ecbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067ecbd MOV ECX,EBX */
    {   /* 0067ecbf CALL 0x571200 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ecc4u);
        recomp_call(c, 0x571200u);
    }
    c->eip = 0x67ecbfu; recomp_jump(c, 0x67ecc4u); return;
}
__attribute__((noinline)) void fn_0067ecc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0067ecc4 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[3] + 0x364u));  /* 0067ecc8 MOV ECX,dword ptr [EBX + 0x364] */
    {   /* 0067ecce AND EAX,0xffc0 */
        uint32_t r_ = (c->r[0] & 0xffc0u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067ecd3 OR EAX,0x7 */
        uint32_t r_ = (c->r[0] | 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = shl32_f(c, c->r[6], 0x10u);  /* 0067ecd6 SHL ESI,0x10 */
    {   /* 0067ecd9 OR ESI,EAX */
        uint32_t r_ = (c->r[6] | c->r[0]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067ecdb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ecddu; recomp_jump(c, 0x67ecf6u); return; }  /* 0067ecdd JE 0x67ecf6 */
    c->eip = 0x67ecddu; recomp_jump(c, 0x67ecdfu); return;
}
__attribute__((noinline)) void fn_0067ecdf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0067ecdf MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0067ece2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ece4u; recomp_jump(c, 0x67eceeu); return; }  /* 0067ece4 JE 0x67ecee */
    c->eip = 0x67ece4u; recomp_jump(c, 0x67ece6u); return;
}
__attribute__((noinline)) void fn_0067ece6(X86 *RECOMP_CTX c) {
    {   /* 0067ece6 ADD EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x67ece9u; recomp_jump(c, 0x67eceeu); return; }  /* 0067ece9 JE 0x67ecee */
    c->eip = 0x67ece9u; recomp_jump(c, 0x67ecebu); return;
}
__attribute__((noinline)) void fn_0067eceb(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[6]));  /* 0067eceb MOV dword ptr [EAX + 0x1c],ESI */
    c->eip = 0x67ecebu; recomp_jump(c, 0x67eceeu); return;
}
__attribute__((noinline)) void fn_0067ecee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0067ecee MOV EDX,dword ptr [ECX] */
    {   /* 0067ecf0 CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ecf6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ecf0u; recomp_jump(c, 0x67ecf6u); return;
}
__attribute__((noinline)) void fn_0067ecf6(X86 *RECOMP_CTX c) {
    {   /* 0067ecf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x67ecf6u; recomp_jump(c, 0x67ecf7u); return;
}
__attribute__((noinline)) void fn_0067ecf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 0067ecf7 MOV ECX,dword ptr [EDI + 0x68] */
    {   /* 0067ecfa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067ecfc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067ecfd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x67ecfeu; recomp_jump(c, 0x67ed07u); return; }  /* 0067ecfe JE 0x67ed07 */
    c->eip = 0x67ecfeu; recomp_jump(c, 0x67ed00u); return;
}
__attribute__((noinline)) void fn_0067ed00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0067ed00 MOV EAX,dword ptr [ECX] */
    {   /* 0067ed02 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ed05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ed02u; recomp_jump(c, 0x67ed05u); return;
}
__attribute__((noinline)) void fn_0067ed05(X86 *RECOMP_CTX c) {
    c->eip = 0x67ed05u; recomp_jump(c, 0x67ed09u); return;  /* 0067ed05 JMP 0x67ed09 */
}
__attribute__((noinline)) void fn_0067ed07(X86 *RECOMP_CTX c) {
    {   /* 0067ed07 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67ed07u; recomp_jump(c, 0x67ed09u); return;
}
__attribute__((noinline)) void fn_0067ed09(X86 *RECOMP_CTX c) {
    {   /* 0067ed09 CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ed0fu; recomp_jump(c, 0x67ed23u); return; }  /* 0067ed0f JE 0x67ed23 */
    c->eip = 0x67ed0fu; recomp_jump(c, 0x67ed11u); return;
}
__attribute__((noinline)) void fn_0067ed11(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xade2d8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xae5ddcu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0067ed1d FSTP float ptr [0xae5ddc] */
        wrf32(0xae5ddcu, reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x67ed1du; recomp_jump(c, 0x67ed23u); return;
}
__attribute__((noinline)) void fn_0067ed23(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0067ed23 RET 0x8 */
}
__attribute__((noinline)) void fn_0067ed30(X86 *RECOMP_CTX c) {
    {   /* 0067ed30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067ed31 MOV ESI,ECX */
    {   /* 0067ed33 CALL 0x67e200 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ed38u);
        recomp_call(c, 0x67e200u);
    }
    c->eip = 0x67ed33u; recomp_jump(c, 0x67ed38u); return;
}
__attribute__((noinline)) void fn_0067ed38(X86 *RECOMP_CTX c) {
    {   /* 0067ed38 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ed3du; recomp_jump(c, 0x67ed48u); return; }  /* 0067ed3d JE 0x67ed48 */
    c->eip = 0x67ed3du; recomp_jump(c, 0x67ed3fu); return;
}
__attribute__((noinline)) void fn_0067ed3f(X86 *RECOMP_CTX c) {
    {   /* 0067ed3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ed40 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ed45u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x67ed40u; recomp_jump(c, 0x67ed45u); return;
}
__attribute__((noinline)) void fn_0067ed45(X86 *RECOMP_CTX c) {
    {   /* 0067ed45 ADD ESP,0x4 */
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
    c->eip = 0x67ed45u; recomp_jump(c, 0x67ed48u); return;
}
__attribute__((noinline)) void fn_0067ed48(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0067ed48 MOV EAX,ESI */
    {   /* 0067ed4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0067ed4b RET 0x4 */
}
__attribute__((noinline)) void fn_0067ed50(X86 *RECOMP_CTX c) {
    {   /* 0067ed50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0067ed51 MOV EBP,ESP */
    {   /* 0067ed53 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067ed56 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ed58 PUSH 0x985df7 */
        uint32_t v_ = 0x985df7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0067ed5d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067ed63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067ed64 MOV dword ptr FS:[0x0],ESP */
    {   /* 0067ed6b SUB ESP,0xd8 */
        uint32_t a_ = c->r[4], b_ = 0xd8u;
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
    {   /* 0067ed71 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ed72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ed73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0067ed74 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 0067ed76 MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 0067ed79 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ed7bu; recomp_jump(c, 0x67f148u); return; }  /* 0067ed7b JE 0x67f148 */
    c->eip = 0x67ed7bu; recomp_jump(c, 0x67ed81u); return;
}
__attribute__((noinline)) void fn_0067ed81(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067ed81 MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0067ed83 MOV EAX,dword ptr [ECX] */
    {   /* 0067ed85 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ed88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ed85u; recomp_jump(c, 0x67ed88u); return;
}
__attribute__((noinline)) void fn_0067ed88(X86 *RECOMP_CTX c) {
    {   /* 0067ed88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67ed8au; recomp_jump(c, 0x67f148u); return; }  /* 0067ed8a JNE 0x67f148 */
    c->eip = 0x67ed8au; recomp_jump(c, 0x67ed90u); return;
}
__attribute__((noinline)) void fn_0067ed90(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067ed90 MOV ECX,EDI */
    {   /* 0067ed92 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ed97u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67ed92u; recomp_jump(c, 0x67ed97u); return;
}
__attribute__((noinline)) void fn_0067ed97(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067ed97 MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 0067ed99 MOV ESI,EAX */
    {   /* 0067ed9b CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eda0u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x67ed9bu; recomp_jump(c, 0x67eda0u); return;
}
__attribute__((noinline)) void fn_0067eda0(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0067eda0 MOV EBX,EAX */
    {   /* 0067eda2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0067eda4 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x67eda8u; recomp_jump(c, 0x67edc9u); return; }  /* 0067eda8 JE 0x67edc9 */
    c->eip = 0x67eda8u; recomp_jump(c, 0x67edaau); return;
}
__attribute__((noinline)) void fn_0067edaa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0067edaa MOV ECX,EBX */
    {   /* 0067edac CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x67edb1u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x67edacu; recomp_jump(c, 0x67edb1u); return;
}
__attribute__((noinline)) void fn_0067edb1(X86 *RECOMP_CTX c) {
    {   /* 0067edb1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67edb3u; recomp_jump(c, 0x67edc1u); return; }  /* 0067edb3 JE 0x67edc1 */
    c->eip = 0x67edb3u; recomp_jump(c, 0x67edb5u); return;
}
__attribute__((noinline)) void fn_0067edb5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x28u);  /* 0067edb5 LEA ECX,dword ptr [EBX + 0x28] */
    {   /* 0067edb8 CALL 0x420ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67edbdu);
        recomp_call(c, 0x420ff0u);
    }
    c->eip = 0x67edb8u; recomp_jump(c, 0x67edbdu); return;
}
__attribute__((noinline)) void fn_0067edbd(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0067edbd MOV EBX,EAX */
    c->eip = 0x67edbfu; recomp_jump(c, 0x67edcbu); return;  /* 0067edbf JMP 0x67edcb */
}
__attribute__((noinline)) void fn_0067edc1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xadb194u);  /* 0067edc1 MOV EBX,dword ptr [0xadb194] */
    c->eip = 0x67edc7u; recomp_jump(c, 0x67edcbu); return;  /* 0067edc7 JMP 0x67edcb */
}
__attribute__((noinline)) void fn_0067edc9(X86 *RECOMP_CTX c) {
    {   /* 0067edc9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67edc9u; recomp_jump(c, 0x67edcbu); return;
}
__attribute__((noinline)) void fn_0067edcb(X86 *RECOMP_CTX c) {
    {   /* 0067edcb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0067edcd MOV dword ptr [ESP + 0x18],EBX */
    if (!c->eflags_zf) { c->eip = 0x67edd1u; recomp_jump(c, 0x67eff9u); return; }  /* 0067edd1 JNE 0x67eff9 */
    c->eip = 0x67edd1u; recomp_jump(c, 0x67edd7u); return;
}
__attribute__((noinline)) void fn_0067edd7(X86 *RECOMP_CTX c) {
    {   /* 0067edd7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0067edd9 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0067eddd CALL 0x71ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ede2u);
        recomp_call(c, 0x71ab60u);
    }
    c->eip = 0x67edddu; recomp_jump(c, 0x67ede2u); return;
}
__attribute__((noinline)) void fn_0067ede2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0067ede2 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067ede4 MOV ECX,EDI */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[6]));  /* 0067ede6 MOV dword ptr [ESP + 0xec],ESI */
    wr32((c->r[4] + 0xacu), (uint32_t)(0x3f800000u));  /* 0067eded MOV dword ptr [ESP + 0xac],0x3f800000 */
    {   /* 0067edf8 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67edfeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67edf8u; recomp_jump(c, 0x67edfeu); return;
}
__attribute__((noinline)) void fn_0067edfe(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[0]));  /* 0067edfe MOV dword ptr [ESP + 0xa0],EAX */
    c->r[0] = rd32(c->r[7]);  /* 0067ee05 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067ee07 MOV ECX,EDI */
    {   /* 0067ee09 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ee0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ee09u; recomp_jump(c, 0x67ee0fu); return;
}
__attribute__((noinline)) void fn_0067ee0f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0067ee17 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ee19 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0067ee26 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0067ee2a FLD float ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[3]));  /* 0067ee2d MOV dword ptr [ESP + 0xac],EBX */
    {   /* 0067ee34 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[6]));  /* 0067ee3a MOV dword ptr [ESP + 0xb4],ESI */
    {   /* 0067ee41 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067ee45 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ee4au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67ee45u; recomp_jump(c, 0x67ee4au); return;
}
__attribute__((noinline)) void fn_0067ee4a(X86 *RECOMP_CTX c) {
    {   /* 0067ee4a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0067ee4d MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0067ee51 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xecu), (uint8_t)(0x1u));  /* 0067ee53 MOV byte ptr [ESP + 0xec],0x1 */
    if (c->eflags_zf) { c->eip = 0x67ee5bu; recomp_jump(c, 0x67ee6du); return; }  /* 0067ee5b JE 0x67ee6d */
    c->eip = 0x67ee5bu; recomp_jump(c, 0x67ee5du); return;
}
__attribute__((noinline)) void fn_0067ee5d(X86 *RECOMP_CTX c) {
    {   /* 0067ee5d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ee5f PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0067ee64 MOV ECX,EAX */
    {   /* 0067ee66 CALL 0x526eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ee6bu);
        recomp_call(c, 0x526eb0u);
    }
    c->eip = 0x67ee66u; recomp_jump(c, 0x67ee6bu); return;
}
__attribute__((noinline)) void fn_0067ee6b(X86 *RECOMP_CTX c) {
    c->eip = 0x67ee6bu; recomp_jump(c, 0x67ee6fu); return;  /* 0067ee6b JMP 0x67ee6f */
}
__attribute__((noinline)) void fn_0067ee6d(X86 *RECOMP_CTX c) {
    {   /* 0067ee6d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67ee6du; recomp_jump(c, 0x67ee6fu); return;
}
__attribute__((noinline)) void fn_0067ee6f(X86 *RECOMP_CTX c) {
    {   /* 0067ee6f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0067ee70 LEA ECX,dword ptr [ESP + 0x34] */
    wr8((c->r[4] + 0xf0u), (uint8_t)(0x0u));  /* 0067ee74 MOV byte ptr [ESP + 0xf0],0x0 */
    {   /* 0067ee7c CALL 0x5f8690 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ee81u);
        recomp_call(c, 0x5f8690u);
    }
    c->eip = 0x67ee7cu; recomp_jump(c, 0x67ee81u); return;
}
__attribute__((noinline)) void fn_0067ee81(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0067ee81 MOV ECX,dword ptr [0xad7800] */
    wr8((c->r[4] + 0xb4u), (uint8_t)(0x0u));  /* 0067ee87 MOV byte ptr [ESP + 0xb4],0x0 */
    {   /* 0067ee8f CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ee94u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x67ee8fu; recomp_jump(c, 0x67ee94u); return;
}
__attribute__((noinline)) void fn_0067ee94(X86 *RECOMP_CTX c) {
    {   /* 0067ee94 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67ee96u; recomp_jump(c, 0x67ef30u); return; }  /* 0067ee96 JNE 0x67ef30 */
    c->eip = 0x67ee96u; recomp_jump(c, 0x67ee9cu); return;
}
__attribute__((noinline)) void fn_0067ee9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 0067ee9c MOV ECX,dword ptr [EDI + 0x68] */
    {   /* 0067ee9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eea1u; recomp_jump(c, 0x67eef5u); return; }  /* 0067eea1 JE 0x67eef5 */
    c->eip = 0x67eea1u; recomp_jump(c, 0x67eea3u); return;
}
__attribute__((noinline)) void fn_0067eea3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0067eea3 MOV EDX,dword ptr [ECX] */
    {   /* 0067eea5 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x67eea8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eea5u; recomp_jump(c, 0x67eea8u); return;
}
__attribute__((noinline)) void fn_0067eea8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067eea8 MOV ESI,EAX */
    {   /* 0067eeaa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eeacu; recomp_jump(c, 0x67eef5u); return; }  /* 0067eeac JE 0x67eef5 */
    c->eip = 0x67eeacu; recomp_jump(c, 0x67eeaeu); return;
}
__attribute__((noinline)) void fn_0067eeae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067eeae MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067eeb0 MOV ECX,ESI */
    {   /* 0067eeb2 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x67eeb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eeb2u; recomp_jump(c, 0x67eeb8u); return;
}
__attribute__((noinline)) void fn_0067eeb8(X86 *RECOMP_CTX c) {
    {   /* 0067eeb8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67eebau; recomp_jump(c, 0x67eedbu); return; }  /* 0067eeba JE 0x67eedb */
    c->eip = 0x67eebau; recomp_jump(c, 0x67eebcu); return;
}
__attribute__((noinline)) void fn_0067eebc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0067eebc LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0067eec0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067eec1 MOV ECX,ESI */
    {   /* 0067eec3 CALL 0x646350 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eec8u);
        recomp_call(c, 0x646350u);
    }
    c->eip = 0x67eec3u; recomp_jump(c, 0x67eec8u); return;
}
__attribute__((noinline)) void fn_0067eec8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x2u)));  /* 0067eec8 MOVZX EAX,word ptr [EAX + 0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0067eecc SHL EAX,0x10 */
    {   /* 0067eecf OR EAX,0x7 */
        uint32_t r_ = (c->r[0] | 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 0067eed2 MOV dword ptr [ESP + 0xa4],EAX */
    c->eip = 0x67eed9u; recomp_jump(c, 0x67ef3bu); return;  /* 0067eed9 JMP 0x67ef3b */
}
__attribute__((noinline)) void fn_0067eedb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067eedb MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067eedd MOV ECX,ESI */
    c->eip = 0x67eedfu; recomp_jump(c, 0x67eef9u); return;  /* 0067eedf JMP 0x67eef9 */
}
__attribute__((noinline)) void fn_0067eee1(X86 *RECOMP_CTX c) {
    {   /* 0067eee1 CALL 0x526c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eee6u);
        recomp_call(c, 0x526c50u);
    }
    c->eip = 0x67eee1u; recomp_jump(c, 0x67eee6u); return;
}
__attribute__((noinline)) void fn_0067eee6(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0067eee6 SHL EAX,0x10 */
    {   /* 0067eee9 OR EAX,0x7 */
        uint32_t r_ = (c->r[0] | 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 0067eeec MOV dword ptr [ESP + 0xa4],EAX */
    c->eip = 0x67eef3u; recomp_jump(c, 0x67ef3bu); return;  /* 0067eef3 JMP 0x67ef3b */
}
__attribute__((noinline)) void fn_0067eef5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0067eef5 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067eef7 MOV ECX,EDI */
    c->eip = 0x67eef7u; recomp_jump(c, 0x67eef9u); return;
}
__attribute__((noinline)) void fn_0067eef9(X86 *RECOMP_CTX c) {
    {   /* 0067eef9 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67eeffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67eef9u; recomp_jump(c, 0x67eeffu); return;
}
__attribute__((noinline)) void fn_0067eeff(X86 *RECOMP_CTX c) {
    {   /* 0067eeff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ef00 CALL 0x479090 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ef05u);
        recomp_call(c, 0x479090u);
    }
    c->eip = 0x67ef00u; recomp_jump(c, 0x67ef05u); return;
}
__attribute__((noinline)) void fn_0067ef05(X86 *RECOMP_CTX c) {
    {   /* 0067ef05 ADD ESP,0x4 */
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
    {   /* 0067ef08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ef0au; recomp_jump(c, 0x67eee1u); return; }  /* 0067ef0a JE 0x67eee1 */
    c->eip = 0x67ef0au; recomp_jump(c, 0x67ef0cu); return;
}
__attribute__((noinline)) void fn_0067ef0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0067ef0c MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0067ef0f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67ef11u; recomp_jump(c, 0x67eee1u); return; }  /* 0067ef11 JE 0x67eee1 */
    c->eip = 0x67ef11u; recomp_jump(c, 0x67ef13u); return;
}
__attribute__((noinline)) void fn_0067ef13(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0067ef13 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0067ef17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ef18 CALL 0x48fd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ef1du);
        recomp_call(c, 0x48fd40u);
    }
    c->eip = 0x67ef18u; recomp_jump(c, 0x67ef1du); return;
}
__attribute__((noinline)) void fn_0067ef1d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x2u)));  /* 0067ef1d MOVZX EAX,word ptr [EAX + 0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0067ef21 SHL EAX,0x10 */
    {   /* 0067ef24 OR EAX,0x7 */
        uint32_t r_ = (c->r[0] | 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 0067ef27 MOV dword ptr [ESP + 0xa4],EAX */
    c->eip = 0x67ef2eu; recomp_jump(c, 0x67ef3bu); return;  /* 0067ef2e JMP 0x67ef3b */
}
__attribute__((noinline)) void fn_0067ef30(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xa4u), (uint32_t)(0x7u));  /* 0067ef30 MOV dword ptr [ESP + 0xa4],0x7 */
    c->eip = 0x67ef30u; recomp_jump(c, 0x67ef3bu); return;
}
__attribute__((noinline)) void fn_0067ef3b(X86 *RECOMP_CTX c) {
    {   /* 0067ef3b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ef3d PUSH 0x3f0 */
        uint32_t v_ = 0x3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0067ef42 MOV ECX,0xaae940 */
    wr32((c->r[4] + 0xc0u), (uint32_t)(0x6u));  /* 0067ef47 MOV dword ptr [ESP + 0xc0],0x6 */
    {   /* 0067ef52 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ef57u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x67ef52u; recomp_jump(c, 0x67ef57u); return;
}
__attribute__((noinline)) void fn_0067ef57(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0067ef57 MOV DL,AL */
    {   /* 0067ef59 AND DL,0xf */
        uint32_t r_ = ((uint8_t)c->r[2] & 0xfu) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x10u) & 0xffu);  /* 0067ef5c MOV CL,0x10 */
    {   /* 0067ef5e SUB CL,DL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0067ef60 MOVZX EDX,CL */
    {   /* 0067ef63 ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    wr8((c->r[0] + 0xffffffffu), (uint8_t)((uint8_t)c->r[1]));  /* 0067ef65 MOV byte ptr [EAX + -0x1],CL */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0067ef68 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0067ef6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0067ef6d LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0067ef71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0067ef72 MOV ECX,EAX */
    wr8((c->r[4] + 0xf4u), (uint8_t)(0x2u));  /* 0067ef74 MOV byte ptr [ESP + 0xf4],0x2 */
    {   /* 0067ef7c CALL 0x678ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ef81u);
        recomp_call(c, 0x678ad0u);
    }
    c->eip = 0x67ef7cu; recomp_jump(c, 0x67ef81u); return;
}
__attribute__((noinline)) void fn_0067ef81(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067ef81 MOV ESI,EAX */
    {   /* 0067ef83 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x324u), (uint32_t)(0x3f800000u));  /* 0067ef85 MOV dword ptr [ESI + 0x324],0x3f800000 */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 0067ef8f MOV DL,byte ptr [0xad51ca] */
    c->r[1] = c->r[6];  /* 0067ef95 MOV ECX,ESI */
    wr8((c->r[4] + 0xecu), (uint8_t)(0x0u));  /* 0067ef97 MOV byte ptr [ESP + 0xec],0x0 */
    {   /* 0067ef9f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067efa0 CALL 0x5d6100 */
        c->r[4] -= 4; wr32(c->r[4], 0x67efa5u);
        recomp_call(c, 0x5d6100u);
    }
    c->eip = 0x67efa0u; recomp_jump(c, 0x67efa5u); return;
}
__attribute__((noinline)) void fn_0067efa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0067efa5 MOV EAX,dword ptr [ESI + 0x1f4] */
    {   /* 0067efab OR EAX,0x80000 */
        uint32_t r_ = (c->r[0] | 0x80000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067efb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x1f4u), (uint32_t)(c->r[0]));  /* 0067efb1 MOV dword ptr [ESI + 0x1f4],EAX */
    c->r[0] = c->r[4];  /* 0067efb7 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0067efb9 MOV dword ptr [EAX],ESI */
    c->r[0] = (c->r[6] + 0x4u);  /* 0067efbb LEA EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 0067efbe MOV dword ptr [ESP + 0x24],ESP */
    {   /* 0067efc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067efc3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x67efc9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67efc3u; recomp_jump(c, 0x67efc9u); return;
}
__attribute__((noinline)) void fn_0067efc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0067efc9 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0067efcc MOV EDX,dword ptr [ECX] */
    {   /* 0067efce CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x67efd4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67efceu; recomp_jump(c, 0x67efd4u); return;
}
__attribute__((noinline)) void fn_0067efd4(X86 *RECOMP_CTX c) {
    {   /* 0067efd4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067efd5 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067efda MOV ECX,ESI */
    {   /* 0067efdc CALL 0x71b010 */
        c->r[4] -= 4; wr32(c->r[4], 0x67efe1u);
        recomp_call(c, 0x71b010u);
    }
    c->eip = 0x67efdcu; recomp_jump(c, 0x67efe1u); return;
}
__attribute__((noinline)) void fn_0067efe1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 0067efe1 LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0xecu), (uint32_t)(0xffffffffu));  /* 0067efe5 MOV dword ptr [ESP + 0xec],0xffffffff */
    {   /* 0067eff0 CALL 0x71ae90 */
        c->r[4] -= 4; wr32(c->r[4], 0x67eff5u);
        recomp_call(c, 0x71ae90u);
    }
    c->eip = 0x67eff0u; recomp_jump(c, 0x67eff5u); return;
}
__attribute__((noinline)) void fn_0067eff5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0067eff5 MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x67eff5u; recomp_jump(c, 0x67eff9u); return;
}
__attribute__((noinline)) void fn_0067eff9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0067eff9 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0067effd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67efffu; recomp_jump(c, 0x67f018u); return; }  /* 0067efff JE 0x67f018 */
    c->eip = 0x67efffu; recomp_jump(c, 0x67f001u); return;
}
__attribute__((noinline)) void fn_0067f001(X86 *RECOMP_CTX c) {
    {   /* 0067f001 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f003u; recomp_jump(c, 0x67f018u); return; }  /* 0067f003 JE 0x67f018 */
    c->eip = 0x67f003u; recomp_jump(c, 0x67f005u); return;
}
__attribute__((noinline)) void fn_0067f005(X86 *RECOMP_CTX c) {
    {   /* 0067f005 CALL 0x4c1020 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f00au);
        recomp_call(c, 0x4c1020u);
    }
    c->eip = 0x67f005u; recomp_jump(c, 0x67f00au); return;
}
__attribute__((noinline)) void fn_0067f00a(X86 *RECOMP_CTX c) {
    {   /* 0067f00a FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0067f010 FSTP float ptr [ESI + 0x318] */
        wrf32((c->r[6] + 0x318u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x67f016u; recomp_jump(c, 0x67f022u); return;  /* 0067f016 JMP 0x67f022 */
}
__attribute__((noinline)) void fn_0067f018(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x318u), (uint32_t)(0xfe124e46u));  /* 0067f018 MOV dword ptr [ESI + 0x318],0xfe124e46 */
    c->eip = 0x67f018u; recomp_jump(c, 0x67f022u); return;
}
__attribute__((noinline)) void fn_0067f022(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0067f022 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0067f025 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f027u; recomp_jump(c, 0x67f030u); return; }  /* 0067f027 JE 0x67f030 */
    c->eip = 0x67f027u; recomp_jump(c, 0x67f029u); return;
}
__attribute__((noinline)) void fn_0067f029(X86 *RECOMP_CTX c) {
    {   /* 0067f029 CALL 0x61bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f02eu);
        recomp_call(c, 0x61bbc0u);
    }
    c->eip = 0x67f029u; recomp_jump(c, 0x67f02eu); return;
}
__attribute__((noinline)) void fn_0067f02e(X86 *RECOMP_CTX c) {
    c->eip = 0x67f02eu; recomp_jump(c, 0x67f032u); return;  /* 0067f02e JMP 0x67f032 */
}
__attribute__((noinline)) void fn_0067f030(X86 *RECOMP_CTX c) {
    {   /* 0067f030 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f030u; recomp_jump(c, 0x67f032u); return;
}
__attribute__((noinline)) void fn_0067f032(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067f032 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0067f035 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f037u; recomp_jump(c, 0x67f045u); return; }  /* 0067f037 JE 0x67f045 */
    c->eip = 0x67f037u; recomp_jump(c, 0x67f039u); return;
}
__attribute__((noinline)) void fn_0067f039(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 0067f039 MOV EAX,dword ptr [EAX + 0x2b0] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0067f03f MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x67f043u; recomp_jump(c, 0x67f04du); return;  /* 0067f043 JMP 0x67f04d */
}
__attribute__((noinline)) void fn_0067f045(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0067f045 MOV dword ptr [ESP + 0x1c],0x0 */
    c->eip = 0x67f045u; recomp_jump(c, 0x67f04du); return;
}
__attribute__((noinline)) void fn_0067f04d(X86 *RECOMP_CTX c) {
    {   /* 0067f04d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f04e MOV ECX,ESI */
    {   /* 0067f050 CALL 0x71ef80 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f055u);
        recomp_call(c, 0x71ef80u);
    }
    c->eip = 0x67f050u; recomp_jump(c, 0x67f055u); return;
}
__attribute__((noinline)) void fn_0067f055(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0067f055 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067f057 MOV ECX,EDI */
    {   /* 0067f059 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f05fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f059u; recomp_jump(c, 0x67f05fu); return;
}
__attribute__((noinline)) void fn_0067f05f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x364u));  /* 0067f05f MOV ECX,dword ptr [ESI + 0x364] */
    {   /* 0067f065 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0067f067 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x67f06bu; recomp_jump(c, 0x67f076u); return; }  /* 0067f06b JE 0x67f076 */
    c->eip = 0x67f06bu; recomp_jump(c, 0x67f06du); return;
}
__attribute__((noinline)) void fn_0067f06d(X86 *RECOMP_CTX c) {
    {   /* 0067f06d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f06f CALL 0x72e0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f074u);
        recomp_call(c, 0x72e0e0u);
    }
    c->eip = 0x67f06fu; recomp_jump(c, 0x67f074u); return;
}
__attribute__((noinline)) void fn_0067f074(X86 *RECOMP_CTX c) {
    c->eip = 0x67f074u; recomp_jump(c, 0x67f078u); return;  /* 0067f074 JMP 0x67f078 */
}
__attribute__((noinline)) void fn_0067f076(X86 *RECOMP_CTX c) {
    {   /* 0067f076 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f076u; recomp_jump(c, 0x67f078u); return;
}
__attribute__((noinline)) void fn_0067f078(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0067f078 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0067f07c CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f07eu; recomp_jump(c, 0x67f0c6u); return; }  /* 0067f07e JE 0x67f0c6 */
    c->eip = 0x67f07eu; recomp_jump(c, 0x67f080u); return;
}
__attribute__((noinline)) void fn_0067f080(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x364u));  /* 0067f080 MOV ECX,dword ptr [ESI + 0x364] */
    {   /* 0067f086 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f088u; recomp_jump(c, 0x67f092u); return; }  /* 0067f088 JE 0x67f092 */
    c->eip = 0x67f088u; recomp_jump(c, 0x67f08au); return;
}
__attribute__((noinline)) void fn_0067f08a(X86 *RECOMP_CTX c) {
    {   /* 0067f08a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f08c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f08d CALL 0x72e080 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f092u);
        recomp_call(c, 0x72e080u);
    }
    c->eip = 0x67f08du; recomp_jump(c, 0x67f092u); return;
}
__attribute__((noinline)) void fn_0067f092(X86 *RECOMP_CTX c) {
    {   /* 0067f092 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f094u; recomp_jump(c, 0x67f0a9u); return; }  /* 0067f094 JE 0x67f0a9 */
    c->eip = 0x67f094u; recomp_jump(c, 0x67f096u); return;
}
__attribute__((noinline)) void fn_0067f096(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x1au))) & 0xffu);  /* 0067f096 MOV AL,byte ptr [EBX + 0x1a] */
    {   /* 0067f099 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f09bu; recomp_jump(c, 0x67f0a9u); return; }  /* 0067f09b JE 0x67f0a9 */
    c->eip = 0x67f09bu; recomp_jump(c, 0x67f09du); return;
}
__attribute__((noinline)) void fn_0067f09d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067f09d MOV EAX,dword ptr [ESI] */
    {   /* 0067f09f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f0a1 MOV ECX,ESI */
    {   /* 0067f0a3 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f0a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f0a3u; recomp_jump(c, 0x67f0a9u); return;
}
__attribute__((noinline)) void fn_0067f0a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0067f0a9 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0067f0ad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0ae CALL 0x7109a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f0b3u);
        recomp_call(c, 0x7109a0u);
    }
    c->eip = 0x67f0aeu; recomp_jump(c, 0x67f0b3u); return;
}
__attribute__((noinline)) void fn_0067f0b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0067f0b3 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0067f0b7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0b9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0bb PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0bd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0be CALL 0x6f7db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f0c3u);
        recomp_call(c, 0x6f7db0u);
    }
    c->eip = 0x67f0beu; recomp_jump(c, 0x67f0c3u); return;
}
__attribute__((noinline)) void fn_0067f0c3(X86 *RECOMP_CTX c) {
    {   /* 0067f0c3 ADD ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    c->eip = 0x67f0c3u; recomp_jump(c, 0x67f0c6u); return;
}
__attribute__((noinline)) void fn_0067f0c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0067f0c6 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0067f0c8 MOV ECX,EDI */
    {   /* 0067f0ca CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f0d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f0cau; recomp_jump(c, 0x67f0d0u); return;
}
__attribute__((noinline)) void fn_0067f0d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0067f0d0 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067f0d2 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067f0d5 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0067f0d8 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0067f0dc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0067f0e0 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 0067f0e2 MOV dword ptr [ESP + 0x24],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0067f0e6 MOV dword ptr [ESP + 0x28],EDX */
    if (c->eflags_zf) { c->eip = 0x67f0eau; recomp_jump(c, 0x67f10fu); return; }  /* 0067f0ea JE 0x67f10f */
    c->eip = 0x67f0eau; recomp_jump(c, 0x67f0ecu); return;
}
__attribute__((noinline)) void fn_0067f0ec(X86 *RECOMP_CTX c) {
    {   /* 0067f0ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f0eeu; recomp_jump(c, 0x67f101u); return; }  /* 0067f0ee JE 0x67f101 */
    c->eip = 0x67f0eeu; recomp_jump(c, 0x67f0f0u); return;
}
__attribute__((noinline)) void fn_0067f0f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0067f0f0 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0067f0f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0f6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0f8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f0f9 CALL 0x6f7a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f0feu);
        recomp_call(c, 0x6f7a90u);
    }
    c->eip = 0x67f0f9u; recomp_jump(c, 0x67f0feu); return;
}
__attribute__((noinline)) void fn_0067f0fe(X86 *RECOMP_CTX c) {
    {   /* 0067f0fe ADD ESP,0xc */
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
    c->eip = 0x67f0feu; recomp_jump(c, 0x67f101u); return;
}
__attribute__((noinline)) void fn_0067f101(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa2a018u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0067f10b FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x67f10bu; recomp_jump(c, 0x67f10fu); return;
}
__attribute__((noinline)) void fn_0067f10f(X86 *RECOMP_CTX c) {
    {   /* 0067f10f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f111u; recomp_jump(c, 0x67f148u); return; }  /* 0067f111 JE 0x67f148 */
    c->eip = 0x67f111u; recomp_jump(c, 0x67f113u); return;
}
__attribute__((noinline)) void fn_0067f113(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x24u);  /* 0067f113 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0067f117 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f118 MOV ECX,ESI */
    {   /* 0067f11a CALL 0x44cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f11fu);
        recomp_call(c, 0x44cd30u);
    }
    c->eip = 0x67f11au; recomp_jump(c, 0x67f11fu); return;
}
__attribute__((noinline)) void fn_0067f11f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0067f11f LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0067f123 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f124 MOV ECX,ESI */
    {   /* 0067f126 CALL 0x571200 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f12bu);
        recomp_call(c, 0x571200u);
    }
    c->eip = 0x67f126u; recomp_jump(c, 0x67f12bu); return;
}
__attribute__((noinline)) void fn_0067f12b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0067f12b MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0067f12f MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 0067f133 MOV EDX,dword ptr [EBX] */
    {   /* 0067f135 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 0067f137 SHR EAX,0x10 */
    {   /* 0067f13a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f13b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f13d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f13f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067f140 MOV ECX,EBX */
    {   /* 0067f142 CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f148u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f142u; recomp_jump(c, 0x67f148u); return;
}
__attribute__((noinline)) void fn_0067f148(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xe4u));  /* 0067f148 MOV ECX,dword ptr [ESP + 0xe4] */
    {   /* 0067f14f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067f150 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067f151 MOV dword ptr FS:[0x0],ECX */
    {   /* 0067f158 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0067f159 MOV ESP,EBP */
    {   /* 0067f15b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067f15c RET */
}
__attribute__((noinline)) void fn_0067f160(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0067f160 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067f166 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f168 PUSH 0x985e3c */
        uint32_t v_ = 0x985e3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f16d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067f16e MOV dword ptr FS:[0x0],ESP */
    {   /* 0067f175 SUB ESP,0x1c */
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
    {   /* 0067f178 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f179 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0067f17a MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0067f17c MOV EAX,dword ptr [EDI] */
    {   /* 0067f17e CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f184u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f17eu; recomp_jump(c, 0x67f184u); return;
}
__attribute__((noinline)) void fn_0067f184(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067f184 MOV ESI,EAX */
    {   /* 0067f186 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f188u; recomp_jump(c, 0x67f3c9u); return; }  /* 0067f188 JE 0x67f3c9 */
    c->eip = 0x67f188u; recomp_jump(c, 0x67f18eu); return;
}
__attribute__((noinline)) void fn_0067f18e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067f18e MOV EDX,dword ptr [ESI] */
    {   /* 0067f190 PUSH 0xa32734 */
        uint32_t v_ = 0xa32734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f195 MOV ECX,ESI */
    {   /* 0067f197 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f19au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f197u; recomp_jump(c, 0x67f19au); return;
}
__attribute__((noinline)) void fn_0067f19a(X86 *RECOMP_CTX c) {
    {   /* 0067f19a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f19cu; recomp_jump(c, 0x67f3c9u); return; }  /* 0067f19c JNE 0x67f3c9 */
    c->eip = 0x67f19cu; recomp_jump(c, 0x67f1a2u); return;
}
__attribute__((noinline)) void fn_0067f1a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0067f1a2 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067f1a4 MOV ECX,ESI */
    {   /* 0067f1a6 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f1a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f1a6u; recomp_jump(c, 0x67f1a9u); return;
}
__attribute__((noinline)) void fn_0067f1a9(X86 *RECOMP_CTX c) {
    {   /* 0067f1a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0067f1ab MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x67f1afu; recomp_jump(c, 0x67f3c9u); return; }  /* 0067f1af JE 0x67f3c9 */
    c->eip = 0x67f1afu; recomp_jump(c, 0x67f1b5u); return;
}
__attribute__((noinline)) void fn_0067f1b5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x148u));  /* 0067f1b5 MOV EDX,dword ptr [ESI + 0x148] */
    c->r[1] = rd32((c->r[7] + 0x70u));  /* 0067f1bb MOV ECX,dword ptr [EDI + 0x70] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 0067f1be MOV dword ptr [ESP + 0xc],EDX */
    {   /* 0067f1c2 CALL 0x412970 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f1c7u);
        recomp_call(c, 0x412970u);
    }
    c->eip = 0x67f1c2u; recomp_jump(c, 0x67f1c7u); return;
}
__attribute__((noinline)) void fn_0067f1c7(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0067f1c7 MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 0067f1cb FILD dword ptr [ESP + 0x8] */
    {   /* 0067f1cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xade338u));  /* 0067f1d1 FLD float ptr [0xade338] */
    {   /* 0067f1d7 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f1d9 FDIV float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0067f1dd PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f1df FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067f1e1 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0067f1e5 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0067f1e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f1ea CALL 0x76cda0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f1efu);
        recomp_call(c, 0x76cda0u);
    }
    c->eip = 0x67f1eau; recomp_jump(c, 0x67f1efu); return;
}
__attribute__((noinline)) void fn_0067f1ef(X86 *RECOMP_CTX c) {
    {   /* 0067f1ef ADD ESP,0x10 */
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
    c->r[6] = c->r[0];  /* 0067f1f2 MOV ESI,EAX */
    {   /* 0067f1f4 PUSH 0xa32734 */
        uint32_t v_ = 0xa32734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f1f9 MOV ECX,ESI */
    {   /* 0067f1fb CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f200u);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x67f1fbu; recomp_jump(c, 0x67f200u); return;
}
__attribute__((noinline)) void fn_0067f200(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d0u);  /* 0067f200 MOV EDX,dword ptr [0xb482d0] */
    c->r[1] = (c->r[6] + 0x13cu);  /* 0067f206 LEA ECX,dword ptr [ESI + 0x13c] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067f20c MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(0xb482d4u);  /* 0067f20e MOV EAX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0067f213 MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32(0xb482d8u);  /* 0067f216 MOV EDX,dword ptr [0xb482d8] */
    {   /* 0067f21c PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0067f221 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0067f224 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f229u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f224u; recomp_jump(c, 0x67f229u); return;
}
__attribute__((noinline)) void fn_0067f229(X86 *RECOMP_CTX c) {
    {   /* 0067f229 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0067f22c MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0067f230 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0067f232 MOV dword ptr [ESP + 0x2c],0x0 */
    if (c->eflags_zf) { c->eip = 0x67f23au; recomp_jump(c, 0x67f245u); return; }  /* 0067f23a JE 0x67f245 */
    c->eip = 0x67f23au; recomp_jump(c, 0x67f23cu); return;
}
__attribute__((noinline)) void fn_0067f23c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067f23c MOV ECX,EAX */
    {   /* 0067f23e CALL 0x405310 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f243u);
        recomp_call(c, 0x405310u);
    }
    c->eip = 0x67f23eu; recomp_jump(c, 0x67f243u); return;
}
__attribute__((noinline)) void fn_0067f243(X86 *RECOMP_CTX c) {
    c->eip = 0x67f243u; recomp_jump(c, 0x67f247u); return;  /* 0067f243 JMP 0x67f247 */
}
__attribute__((noinline)) void fn_0067f245(X86 *RECOMP_CTX c) {
    {   /* 0067f245 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f245u; recomp_jump(c, 0x67f247u); return;
}
__attribute__((noinline)) void fn_0067f247(X86 *RECOMP_CTX c) {
    {   /* 0067f247 AND byte ptr [EAX + 0x100],0xc7 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xc7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f24e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f24f OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f252 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f253 MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0067f255 MOV dword ptr [ESP + 0x34],EBX */
    {   /* 0067f259 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f25eu);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x67f259u; recomp_jump(c, 0x67f25eu); return;
}
__attribute__((noinline)) void fn_0067f25e(X86 *RECOMP_CTX c) {
    {   /* 0067f25e PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f263 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f268u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f263u; recomp_jump(c, 0x67f268u); return;
}
__attribute__((noinline)) void fn_0067f268(X86 *RECOMP_CTX c) {
    {   /* 0067f268 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0067f26b MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0067f26f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x1u));  /* 0067f271 MOV dword ptr [ESP + 0x30],0x1 */
    if (c->eflags_zf) { c->eip = 0x67f279u; recomp_jump(c, 0x67f284u); return; }  /* 0067f279 JE 0x67f284 */
    c->eip = 0x67f279u; recomp_jump(c, 0x67f27bu); return;
}
__attribute__((noinline)) void fn_0067f27b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067f27b MOV ECX,EAX */
    {   /* 0067f27d CALL 0x405370 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f282u);
        recomp_call(c, 0x405370u);
    }
    c->eip = 0x67f27du; recomp_jump(c, 0x67f282u); return;
}
__attribute__((noinline)) void fn_0067f282(X86 *RECOMP_CTX c) {
    c->eip = 0x67f282u; recomp_jump(c, 0x67f286u); return;  /* 0067f282 JMP 0x67f286 */
}
__attribute__((noinline)) void fn_0067f284(X86 *RECOMP_CTX c) {
    {   /* 0067f284 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f284u; recomp_jump(c, 0x67f286u); return;
}
__attribute__((noinline)) void fn_0067f286(X86 *RECOMP_CTX c) {
    {   /* 0067f286 OR byte ptr [EAX + 0x100],0x3 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x3u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f28d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f28e MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0067f290 MOV dword ptr [ESP + 0x34],EBX */
    {   /* 0067f294 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f299u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x67f294u; recomp_jump(c, 0x67f299u); return;
}
__attribute__((noinline)) void fn_0067f299(X86 *RECOMP_CTX c) {
    {   /* 0067f299 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f29e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f2a3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f29eu; recomp_jump(c, 0x67f2a3u); return;
}
__attribute__((noinline)) void fn_0067f2a3(X86 *RECOMP_CTX c) {
    {   /* 0067f2a3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0067f2a6 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0067f2aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x2u));  /* 0067f2ac MOV dword ptr [ESP + 0x30],0x2 */
    if (c->eflags_zf) { c->eip = 0x67f2b4u; recomp_jump(c, 0x67f2bfu); return; }  /* 0067f2b4 JE 0x67f2bf */
    c->eip = 0x67f2b4u; recomp_jump(c, 0x67f2b6u); return;
}
__attribute__((noinline)) void fn_0067f2b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067f2b6 MOV ECX,EAX */
    {   /* 0067f2b8 CALL 0x405340 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f2bdu);
        recomp_call(c, 0x405340u);
    }
    c->eip = 0x67f2b8u; recomp_jump(c, 0x67f2bdu); return;
}
__attribute__((noinline)) void fn_0067f2bd(X86 *RECOMP_CTX c) {
    c->eip = 0x67f2bdu; recomp_jump(c, 0x67f2c1u); return;  /* 0067f2bd JMP 0x67f2c1 */
}
__attribute__((noinline)) void fn_0067f2bf(X86 *RECOMP_CTX c) {
    {   /* 0067f2bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f2bfu; recomp_jump(c, 0x67f2c1u); return;
}
__attribute__((noinline)) void fn_0067f2c1(X86 *RECOMP_CTX c) {
    {   /* 0067f2c1 OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f2c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f2c9 MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0067f2cb MOV dword ptr [ESP + 0x34],EBX */
    {   /* 0067f2cf CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f2d4u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x67f2cfu; recomp_jump(c, 0x67f2d4u); return;
}
__attribute__((noinline)) void fn_0067f2d4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0067f2d4 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0067f2d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067f2d9 MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0067f2db MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0067f2e3 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0067f2eb MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 0067f2f3 CALL 0x646350 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f2f8u);
        recomp_call(c, 0x646350u);
    }
    c->eip = 0x67f2f3u; recomp_jump(c, 0x67f2f8u); return;
}
__attribute__((noinline)) void fn_0067f2f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0067f2f8 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0067f2fa LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0067f2fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f2ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f300 CALL 0x74a4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f305u);
        recomp_call(c, 0x74a4a0u);
    }
    c->eip = 0x67f300u; recomp_jump(c, 0x67f305u); return;
}
__attribute__((noinline)) void fn_0067f305(X86 *RECOMP_CTX c) {
    {   /* 0067f305 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f30a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f30fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f30au; recomp_jump(c, 0x67f30fu); return;
}
__attribute__((noinline)) void fn_0067f30f(X86 *RECOMP_CTX c) {
    {   /* 0067f30f ADD ESP,0xc */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0067f312 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0067f316 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3u));  /* 0067f318 MOV dword ptr [ESP + 0x30],0x3 */
    if (c->eflags_zf) { c->eip = 0x67f320u; recomp_jump(c, 0x67f32bu); return; }  /* 0067f320 JE 0x67f32b */
    c->eip = 0x67f320u; recomp_jump(c, 0x67f322u); return;
}
__attribute__((noinline)) void fn_0067f322(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067f322 MOV ECX,EAX */
    {   /* 0067f324 CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f329u);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x67f324u; recomp_jump(c, 0x67f329u); return;
}
__attribute__((noinline)) void fn_0067f329(X86 *RECOMP_CTX c) {
    c->eip = 0x67f329u; recomp_jump(c, 0x67f32du); return;  /* 0067f329 JMP 0x67f32d */
}
__attribute__((noinline)) void fn_0067f32b(X86 *RECOMP_CTX c) {
    {   /* 0067f32b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f32bu; recomp_jump(c, 0x67f32du); return;
}
__attribute__((noinline)) void fn_0067f32d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xacf814u);  /* 0067f32d MOV EDX,dword ptr [0xacf814] */
    c->r[1] = (c->r[0] + 0x104u);  /* 0067f333 LEA ECX,dword ptr [EAX + 0x104] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067f339 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xacf818u);  /* 0067f33b MOV EDX,dword ptr [0xacf818] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0067f341 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xacf81cu);  /* 0067f344 MOV EDX,dword ptr [0xacf81c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0067f34a MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0067f34d MOV dword ptr [ESP + 0x30],EBX */
    c->r[3] = rd32((c->r[0] + 0x13cu));  /* 0067f351 MOV EBX,dword ptr [EAX + 0x13c] */
    {   /* 0067f357 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[3]));  /* 0067f358 MOV dword ptr [EAX + 0x13c],EBX */
    c->r[7] = rd32(0xacf814u);  /* 0067f35e MOV EDI,dword ptr [0xacf814] */
    c->r[2] = (c->r[0] + 0x110u);  /* 0067f364 LEA EDX,dword ptr [EAX + 0x110] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0067f36a MOV dword ptr [EDX],EDI */
    c->r[7] = rd32(0xacf818u);  /* 0067f36c MOV EDI,dword ptr [0xacf818] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 0067f372 MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32(0xacf81cu);  /* 0067f375 MOV EDI,dword ptr [0xacf81c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 0067f37b MOV dword ptr [EDX + 0x8],EDI */
    c->r[1] = c->r[3];  /* 0067f37e MOV ECX,EBX */
    {   /* 0067f380 INC ECX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[1]));  /* 0067f381 MOV dword ptr [EAX + 0x13c],ECX */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0067f387 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[2] = (c->r[0] + 0x128u);  /* 0067f38b LEA EDX,dword ptr [EAX + 0x128] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0067f391 MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0067f393 MOV EDI,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 0067f397 MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0067f39a MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0067f39e INC ECX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[1]));  /* 0067f39f MOV dword ptr [EAX + 0x13c],ECX */
    {   /* 0067f3a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f3a6 MOV ECX,ESI */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 0067f3a8 MOV dword ptr [EDX + 0x8],EDI */
    {   /* 0067f3ab CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f3b0u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x67f3abu; recomp_jump(c, 0x67f3b0u); return;
}
__attribute__((noinline)) void fn_0067f3b0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0067f3b0 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[7]);  /* 0067f3b4 MOV EAX,dword ptr [EDI] */
    {   /* 0067f3b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f3b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067f3b9 MOV ECX,EDI */
    {   /* 0067f3bb CALL dword ptr [EAX + 0x84] */
        uint32_t t_ = rd32((c->r[0] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f3c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f3bbu; recomp_jump(c, 0x67f3c1u); return;
}
__attribute__((noinline)) void fn_0067f3c1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067f3c1 MOV ECX,EDI */
    {   /* 0067f3c3 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f3c8u);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x67f3c3u; recomp_jump(c, 0x67f3c8u); return;
}
__attribute__((noinline)) void fn_0067f3c8(X86 *RECOMP_CTX c) {
    {   /* 0067f3c8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x67f3c8u; recomp_jump(c, 0x67f3c9u); return;
}
__attribute__((noinline)) void fn_0067f3c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0067f3c9 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0067f3cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067f3ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067f3cf MOV dword ptr FS:[0x0],ECX */
    {   /* 0067f3d6 ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067f3d9 RET */
}
__attribute__((noinline)) void fn_0067f3e0(X86 *RECOMP_CTX c) {
    {   /* 0067f3e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0067f3e1 MOV EBP,ESP */
    {   /* 0067f3e3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f3e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f3e8 PUSH 0x985e58 */
        uint32_t v_ = 0x985e58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0067f3ed MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067f3f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067f3f4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0067f3fb SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    {   /* 0067f3fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f3ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f400 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067f401 MOV ESI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0067f403 MOV dword ptr [ESP + 0xc],ESI */
    c->r[2] = rd32((c->r[5] + 0x28u));  /* 0067f407 MOV EDX,dword ptr [EBP + 0x28] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0067f40a MOV ECX,dword ptr [EBP + 0x24] */
    {   /* 0067f40d SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = c->r[4];  /* 0067f410 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0067f412 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[5] + 0x2cu));  /* 0067f414 MOV ECX,dword ptr [EBP + 0x2c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0067f417 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0067f41a MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0067f41d MOV EAX,dword ptr [EBP + 0x18] */
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 0067f420 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 0067f423 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[2] = c->r[4];  /* 0067f426 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0067f428 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 0067f42a MOV EAX,dword ptr [EBP + 0x20] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0067f42d MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 0067f430 MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 0067f433 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0067f434 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0067f437 MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0067f43a MOV EDX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0067f43d MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0067f440 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f441 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f442 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f443 MOV ECX,ESI */
    {   /* 0067f445 CALL 0x688150 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f44au);
        recomp_call(c, 0x688150u);
    }
    c->eip = 0x67f445u; recomp_jump(c, 0x67f44au); return;
}
__attribute__((noinline)) void fn_0067f44a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x74u));  /* 0067f44a MOV EDX,dword ptr [ESI + 0x74] */
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0067f44d MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0067f450 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f452 CMP EAX,EBX */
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
    wr32(c->r[6], (uint32_t)(0xa324d4u));  /* 0067f454 MOV dword ptr [ESI],0xa324d4 */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa324ccu));  /* 0067f45a MOV dword ptr [ESI + 0x18],0xa324cc */
    { const uint32_t left_ = rd32(0xade6c0u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x74u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0067f46a MOV dword ptr [ESP + 0x2c],EBX */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[3]));  /* 0067f46e MOV dword ptr [ESI + 0x80],EBX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[3]));  /* 0067f474 MOV dword ptr [ESI + 0x7c],EBX */
    {   /* 0067f477 FSTP float ptr [ESI + 0x5c] */
        wrf32((c->r[6] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0x84u), (uint32_t)(0x3f800000u));  /* 0067f47a MOV dword ptr [ESI + 0x84],0x3f800000 */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[3]));  /* 0067f484 MOV dword ptr [ESI + 0x88],EBX */
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[3]));  /* 0067f48a MOV dword ptr [ESI + 0x8c],EBX */
    c->r[1] = c->r[6];  /* 0067f490 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x67f492u; recomp_jump(c, 0x67f49cu); return; }  /* 0067f492 JE 0x67f49c */
    c->eip = 0x67f492u; recomp_jump(c, 0x67f494u); return;
}
__attribute__((noinline)) void fn_0067f494(X86 *RECOMP_CTX c) {
    {   /* 0067f494 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f495 CALL 0x4d1e50 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f49au);
        recomp_call(c, 0x4d1e50u);
    }
    c->eip = 0x67f495u; recomp_jump(c, 0x67f49au); return;
}
__attribute__((noinline)) void fn_0067f49a(X86 *RECOMP_CTX c) {
    c->eip = 0x67f49au; recomp_jump(c, 0x67f4a1u); return;  /* 0067f49a JMP 0x67f4a1 */
}
__attribute__((noinline)) void fn_0067f49c(X86 *RECOMP_CTX c) {
    {   /* 0067f49c CALL 0x6885c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f4a1u);
        recomp_call(c, 0x6885c0u);
    }
    c->eip = 0x67f49cu; recomp_jump(c, 0x67f4a1u); return;
}
__attribute__((noinline)) void fn_0067f4a1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067f4a1 MOV ECX,ESI */
    {   /* 0067f4a3 CALL 0x67e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f4a8u);
        recomp_call(c, 0x67e300u);
    }
    c->eip = 0x67f4a3u; recomp_jump(c, 0x67f4a8u); return;
}
__attribute__((noinline)) void fn_0067f4a8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067f4a8 MOV ECX,ESI */
    {   /* 0067f4aa CALL 0x67ed50 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f4afu);
        recomp_call(c, 0x67ed50u);
    }
    c->eip = 0x67f4aau; recomp_jump(c, 0x67f4afu); return;
}
__attribute__((noinline)) void fn_0067f4af(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 0067f4af FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 0067f4b5 FCHS */
    c->r[1] = c->r[6];  /* 0067f4b7 MOV ECX,ESI */
    {   /* 0067f4b9 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0067f4bd MOV dword ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0067f4c5 MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0067f4cd MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 0067f4d5 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f4dau);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67f4d5u; recomp_jump(c, 0x67f4dau); return;
}
__attribute__((noinline)) void fn_0067f4da(X86 *RECOMP_CTX c) {
    {   /* 0067f4da CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x67f4dcu; recomp_jump(c, 0x67f4f1u); return; }  /* 0067f4dc JE 0x67f4f1 */
    c->eip = 0x67f4dcu; recomp_jump(c, 0x67f4deu); return;
}
__attribute__((noinline)) void fn_0067f4de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067f4de MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0067f4e1 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x67f4e3u; recomp_jump(c, 0x67f4f1u); return; }  /* 0067f4e3 JE 0x67f4f1 */
    c->eip = 0x67f4e3u; recomp_jump(c, 0x67f4e5u); return;
}
__attribute__((noinline)) void fn_0067f4e5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0067f4e5 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0067f4e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0067f4ea MOV ECX,EAX */
    {   /* 0067f4ec CALL 0x753ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f4f1u);
        recomp_call(c, 0x753ac0u);
    }
    c->eip = 0x67f4ecu; recomp_jump(c, 0x67f4f1u); return;
}
__attribute__((noinline)) void fn_0067f4f1(X86 *RECOMP_CTX c) {
    {   /* 0067f4f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f4f2 MOV ECX,ESI */
    {   /* 0067f4f4 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f4f9u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x67f4f4u; recomp_jump(c, 0x67f4f9u); return;
}
__attribute__((noinline)) void fn_0067f4f9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067f4f9 MOV ECX,EAX */
    {   /* 0067f4fb CALL 0x4ca9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f500u);
        recomp_call(c, 0x4ca9b0u);
    }
    c->eip = 0x67f4fbu; recomp_jump(c, 0x67f500u); return;
}
__attribute__((noinline)) void fn_0067f500(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x74u));  /* 0067f500 MOV EDX,dword ptr [ESI + 0x74] */
    c->r[0] = rd32((c->r[2] + 0x84u));  /* 0067f503 MOV EAX,dword ptr [EDX + 0x84] */
    {   /* 0067f509 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x67f50bu; recomp_jump(c, 0x67f54du); return; }  /* 0067f50b JE 0x67f54d */
    c->eip = 0x67f50bu; recomp_jump(c, 0x67f50du); return;
}
__attribute__((noinline)) void fn_0067f50d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x88u));  /* 0067f50d MOV EDI,dword ptr [ESI + 0x88] */
    {   /* 0067f513 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[0] + 0xcu));  /* 0067f515 MOV EBX,dword ptr [EAX + 0xc] */
    if (c->eflags_zf) { c->eip = 0x67f518u; recomp_jump(c, 0x67f534u); return; }  /* 0067f518 JE 0x67f534 */
    c->eip = 0x67f518u; recomp_jump(c, 0x67f51au); return;
}
__attribute__((noinline)) void fn_0067f51a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0067f51a MOV ECX,EDI */
    {   /* 0067f51c CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f521u);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x67f51cu; recomp_jump(c, 0x67f521u); return;
}
__attribute__((noinline)) void fn_0067f521(X86 *RECOMP_CTX c) {
    {   /* 0067f521 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f522 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f527u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x67f522u; recomp_jump(c, 0x67f527u); return;
}
__attribute__((noinline)) void fn_0067f527(X86 *RECOMP_CTX c) {
    {   /* 0067f527 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x88u), (uint32_t)(0x0u));  /* 0067f52a MOV dword ptr [ESI + 0x88],0x0 */
    c->eip = 0x67f52au; recomp_jump(c, 0x67f534u); return;
}
__attribute__((noinline)) void fn_0067f534(X86 *RECOMP_CTX c) {
    {   /* 0067f534 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f536 PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f53b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f53d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f53e MOV ECX,ESI */
    {   /* 0067f540 CALL 0x646440 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f545u);
        recomp_call(c, 0x646440u);
    }
    c->eip = 0x67f540u; recomp_jump(c, 0x67f545u); return;
}
__attribute__((noinline)) void fn_0067f545(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[0]));  /* 0067f545 MOV dword ptr [ESI + 0x88],EAX */
    {   /* 0067f54b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f54bu; recomp_jump(c, 0x67f54du); return;
}
__attribute__((noinline)) void fn_0067f54d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x34u));  /* 0067f54d MOV EDI,dword ptr [EBP + 0x34] */
    {   /* 0067f550 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x67f552u; recomp_jump(c, 0x67f562u); return; }  /* 0067f552 JE 0x67f562 */
    c->eip = 0x67f552u; recomp_jump(c, 0x67f554u); return;
}
__attribute__((noinline)) void fn_0067f554(X86 *RECOMP_CTX c) {
    {   /* 0067f554 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0067f555 MOV ECX,EDI */
    {   /* 0067f557 CALL 0x686c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f55cu);
        recomp_call(c, 0x686c30u);
    }
    c->eip = 0x67f557u; recomp_jump(c, 0x67f55cu); return;
}
__attribute__((noinline)) void fn_0067f55c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[7]));  /* 0067f55c MOV dword ptr [ESI + 0x8c],EDI */
    c->eip = 0x67f55cu; recomp_jump(c, 0x67f562u); return;
}
__attribute__((noinline)) void fn_0067f562(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0067f562 MOV ECX,ESI */
    {   /* 0067f564 CALL 0x688770 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f569u);
        recomp_call(c, 0x688770u);
    }
    c->eip = 0x67f564u; recomp_jump(c, 0x67f569u); return;
}
__attribute__((noinline)) void fn_0067f569(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0067f569 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 0067f56c CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x67f56eu; recomp_jump(c, 0x67f577u); return; }  /* 0067f56e JE 0x67f577 */
    c->eip = 0x67f56eu; recomp_jump(c, 0x67f570u); return;
}
__attribute__((noinline)) void fn_0067f570(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0067f570 MOV EAX,dword ptr [ECX] */
    {   /* 0067f572 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f575u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f572u; recomp_jump(c, 0x67f575u); return;
}
__attribute__((noinline)) void fn_0067f575(X86 *RECOMP_CTX c) {
    c->eip = 0x67f575u; recomp_jump(c, 0x67f579u); return;  /* 0067f575 JMP 0x67f579 */
}
__attribute__((noinline)) void fn_0067f577(X86 *RECOMP_CTX c) {
    {   /* 0067f577 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f577u; recomp_jump(c, 0x67f579u); return;
}
__attribute__((noinline)) void fn_0067f579(X86 *RECOMP_CTX c) {
    {   /* 0067f579 CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f57fu; recomp_jump(c, 0x67f593u); return; }  /* 0067f57f JE 0x67f593 */
    c->eip = 0x67f57fu; recomp_jump(c, 0x67f581u); return;
}
__attribute__((noinline)) void fn_0067f581(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xade2d8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xae5ddcu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0067f58d FSTP float ptr [0xae5ddc] */
        wrf32(0xae5ddcu, reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x67f58du; recomp_jump(c, 0x67f593u); return;
}
__attribute__((noinline)) void fn_0067f593(X86 *RECOMP_CTX c) {
    {   /* 0067f593 PUSH 0x2000000 */
        uint32_t v_ = 0x2000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f598 MOV ECX,ESI */
    {   /* 0067f59a CALL 0x464b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f59fu);
        recomp_call(c, 0x464b80u);
    }
    c->eip = 0x67f59au; recomp_jump(c, 0x67f59fu); return;
}
__attribute__((noinline)) void fn_0067f59f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0067f59f MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0067f5a3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0067f5a4 MOV EAX,ESI */
    {   /* 0067f5a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067f5a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0067f5ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0067f5af MOV ESP,EBP */
    {   /* 0067f5b1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 52u; recomp_return(c); return;  /* 0067f5b2 RET 0x30 */
}
__attribute__((noinline)) void fn_0067f5c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0067f5c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0067f5c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f5c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067f5c6 MOV ESI,ECX */
    {   /* 0067f5c8 CALL 0x687ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f5cdu);
        recomp_call(c, 0x687ca0u);
    }
    c->eip = 0x67f5c8u; recomp_jump(c, 0x67f5cdu); return;
}
__attribute__((noinline)) void fn_0067f5cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0067f5cd MOV ECX,dword ptr [0xad7800] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x80u))) & 0xffu);  /* 0067f5d3 MOV DL,byte ptr [ECX + 0x80] */
    {   /* 0067f5d9 ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    {   /* 0067f5dc CMP DL,0x30 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x67f5dfu; recomp_jump(c, 0x67f5e4u); return; }  /* 0067f5df JB 0x67f5e4 */
    c->eip = 0x67f5dfu; recomp_jump(c, 0x67f5e1u); return;
}
__attribute__((noinline)) void fn_0067f5e1(X86 *RECOMP_CTX c) {
    {   /* 0067f5e1 ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x67f5e1u; recomp_jump(c, 0x67f5e4u); return;
}
__attribute__((noinline)) void fn_0067f5e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x84u));  /* 0067f5e4 MOV ECX,dword ptr [ESI + 0x84] */
    {   /* 0067f5ea ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0067f5ed TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f5ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x67f5f0u; recomp_jump(c, 0x67f5fcu); return; }  /* 0067f5f0 JE 0x67f5fc */
    c->eip = 0x67f5f0u; recomp_jump(c, 0x67f5f2u); return;
}
__attribute__((noinline)) void fn_0067f5f2(X86 *RECOMP_CTX c) {
L_0067f5f2: ;
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 0067f5f2 MOV ECX,dword ptr [ECX + 0x1c] */
    {   /* 0067f5f5 ADD EAX,0x4 */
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
    {   /* 0067f5f8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0067f5f2u); }  /* 0067f5fa JNE 0x67f5f2 */
    c->eip = 0x67f5fau; recomp_jump(c, 0x67f5fcu); return;
}
__attribute__((noinline)) void fn_0067f5fc(X86 *RECOMP_CTX c) {
    {   /* 0067f5fc CMP DL,0x71 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x71u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x67f5ffu; recomp_jump(c, 0x67f604u); return; }  /* 0067f5ff JB 0x67f604 */
    c->eip = 0x67f5ffu; recomp_jump(c, 0x67f601u); return;
}
__attribute__((noinline)) void fn_0067f601(X86 *RECOMP_CTX c) {
    {   /* 0067f601 ADD EAX,0x4 */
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
    c->eip = 0x67f601u; recomp_jump(c, 0x67f604u); return;
}
__attribute__((noinline)) void fn_0067f604(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0067f604 RET 0x4 */
}
__attribute__((noinline)) void fn_0067f610(X86 *RECOMP_CTX c) {
    {   /* 0067f610 SUB ESP,0x8 */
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
    {   /* 0067f613 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067f614 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0067f616 MOV EAX,dword ptr [ESI] */
    {   /* 0067f618 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f619 CALL dword ptr [EAX + 0x148] */
        uint32_t t_ = rd32((c->r[0] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f61fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f619u; recomp_jump(c, 0x67f61fu); return;
}
__attribute__((noinline)) void fn_0067f61f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0067f61f MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0067f623 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0067f627 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f628 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f629 MOV ECX,ESI */
    {   /* 0067f62b CALL 0x687d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f630u);
        recomp_call(c, 0x687d60u);
    }
    c->eip = 0x67f62bu; recomp_jump(c, 0x67f630u); return;
}
__attribute__((noinline)) void fn_0067f630(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0067f630 MOV ECX,dword ptr [0xad7800] */
    {   /* 0067f636 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x80u);  /* 0067f638 LEA EAX,dword ptr [ESI + 0x80] */
    {   /* 0067f63e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f63f CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f644u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x67f63fu; recomp_jump(c, 0x67f644u); return;
}
__attribute__((noinline)) void fn_0067f644(X86 *RECOMP_CTX c) {
    {   /* 0067f644 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x5cu);  /* 0067f646 LEA ECX,dword ptr [ESI + 0x5c] */
    {   /* 0067f649 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f64a MOV ECX,ESI */
    {   /* 0067f64c CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f651u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x67f64cu; recomp_jump(c, 0x67f651u); return;
}
__attribute__((noinline)) void fn_0067f651(X86 *RECOMP_CTX c) {
    {   /* 0067f651 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f653 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f658u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f653u; recomp_jump(c, 0x67f658u); return;
}
__attribute__((noinline)) void fn_0067f658(X86 *RECOMP_CTX c) {
    {   /* 0067f658 ADD ESP,0x4 */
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
    {   /* 0067f65b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f65du; recomp_jump(c, 0x67f66au); return; }  /* 0067f65d JE 0x67f66a */
    c->eip = 0x67f65du; recomp_jump(c, 0x67f65fu); return;
}
__attribute__((noinline)) void fn_0067f65f(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x20u), (uint32_t)(0x0u));  /* 0067f65f MOV dword ptr [EAX + 0x20],0x0 */
    c->r[7] = c->r[0];  /* 0067f666 MOV EDI,EAX */
    c->eip = 0x67f668u; recomp_jump(c, 0x67f66cu); return;  /* 0067f668 JMP 0x67f66c */
}
__attribute__((noinline)) void fn_0067f66a(X86 *RECOMP_CTX c) {
    {   /* 0067f66a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67f66au; recomp_jump(c, 0x67f66cu); return;
}
__attribute__((noinline)) void fn_0067f66c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7800u);  /* 0067f66c MOV EDX,dword ptr [0xad7800] */
    {   /* 0067f672 CMP byte ptr [EDX + 0x80],0x30 */
        uint32_t ad_ = (c->r[2] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x67f679u; recomp_jump(c, 0x67f6a3u); return; }  /* 0067f679 JB 0x67f6a3 */
    c->eip = 0x67f679u; recomp_jump(c, 0x67f67bu); return;
}
__attribute__((noinline)) void fn_0067f67b(X86 *RECOMP_CTX c) {
    {   /* 0067f67b PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f67d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f67e MOV ECX,ESI */
    {   /* 0067f680 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f685u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x67f680u; recomp_jump(c, 0x67f685u); return;
}
__attribute__((noinline)) void fn_0067f685(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0067f685 MOV ECX,dword ptr [0xad7800] */
    {   /* 0067f68b PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + 0xcu);  /* 0067f68d LEA EAX,dword ptr [EDI + 0xc] */
    {   /* 0067f690 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f691 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f696u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x67f691u; recomp_jump(c, 0x67f696u); return;
}
__attribute__((noinline)) void fn_0067f696(X86 *RECOMP_CTX c) {
    {   /* 0067f696 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x1cu);  /* 0067f698 LEA ECX,dword ptr [EDI + 0x1c] */
    {   /* 0067f69b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f69c MOV ECX,ESI */
    {   /* 0067f69e CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f6a3u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x67f69eu; recomp_jump(c, 0x67f6a3u); return;
}
__attribute__((noinline)) void fn_0067f6a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7800u);  /* 0067f6a3 MOV EDX,dword ptr [0xad7800] */
    {   /* 0067f6a9 CMP byte ptr [EDX + 0x80],0x30 */
        uint32_t ad_ = (c->r[2] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x67f6b0u; recomp_jump(c, 0x67f6f6u); return; }  /* 0067f6b0 JAE 0x67f6f6 */
    c->eip = 0x67f6b0u; recomp_jump(c, 0x67f6b2u); return;
}
__attribute__((noinline)) void fn_0067f6b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0067f6b2 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0067f6b8 MOV EAX,dword ptr [ECX] */
    {   /* 0067f6ba CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67f6c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f6bau; recomp_jump(c, 0x67f6c0u); return;
}
__attribute__((noinline)) void fn_0067f6c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0067f6c0 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[7];  /* 0067f6c2 MOV ECX,EDI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067f6c4 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067f6c6 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0067f6c9 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067f6cc MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0067f6cf MOV dword ptr [ECX + 0x8],EAX */
    c->r[2] = rd32(0xad0bbcu);  /* 0067f6d2 MOV EDX,dword ptr [0xad0bbc] */
    c->r[1] = (c->r[7] + 0xcu);  /* 0067f6d8 LEA ECX,dword ptr [EDI + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067f6db MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(0xad0bc0u);  /* 0067f6dd MOV EAX,dword ptr [0xad0bc0] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0067f6e2 MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32(0xad0bc4u);  /* 0067f6e5 MOV EDX,dword ptr [0xad0bc4] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0067f6eb MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32(0xad0bc8u);  /* 0067f6ee MOV EAX,dword ptr [0xad0bc8] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0067f6f3 MOV dword ptr [ECX + 0xc],EAX */
    c->eip = 0x67f6f3u; recomp_jump(c, 0x67f6f6u); return;
}
__attribute__((noinline)) void fn_0067f6f6(X86 *RECOMP_CTX c) {
    {   /* 0067f6f6 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0067f6f8 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0067f6fc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f6fd MOV ECX,ESI */
    {   /* 0067f6ff CALL 0x464c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f704u);
        recomp_call(c, 0x464c50u);
    }
    c->eip = 0x67f6ffu; recomp_jump(c, 0x67f704u); return;
}
__attribute__((noinline)) void fn_0067f704(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0067f704 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0067f708 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 0067f70a LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0067f70e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f70f MOV ECX,ESI */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[2]));  /* 0067f711 MOV dword ptr [ESI + 0x98],EDX */
    {   /* 0067f717 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f71cu);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x67f717u; recomp_jump(c, 0x67f71cu); return;
}
__attribute__((noinline)) void fn_0067f71c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x8u))) & 0xffffu);  /* 0067f71c MOV AX,word ptr [ESP + 0x8] */
    {   /* 0067f721 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f724u; recomp_jump(c, 0x67f75au); return; }  /* 0067f724 JE 0x67f75a */
    c->eip = 0x67f724u; recomp_jump(c, 0x67f726u); return;
}
__attribute__((noinline)) void fn_0067f726(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0067f726 MOVZX ECX,AX */
    c->r[2] = (c->r[1] * 4u + 0x4u);  /* 0067f729 LEA EDX,dword ptr [ECX*0x4 + 0x4] */
    {   /* 0067f730 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f731 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f736u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f731u; recomp_jump(c, 0x67f736u); return;
}
__attribute__((noinline)) void fn_0067f736(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x20u), (uint32_t)(c->r[0]));  /* 0067f736 MOV dword ptr [EDI + 0x20],EAX */
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0xcu)));  /* 0067f739 MOVZX ECX,word ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0067f73e MOV dword ptr [EAX],ECX */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0xcu)));  /* 0067f740 MOVZX EDX,word ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 0067f745 MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 0067f748 ADD ESP,0x4 */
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
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0067f74b SHL EDX,0x2 */
    {   /* 0067f74e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f74f ADD EAX,0x4 */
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
    {   /* 0067f752 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f753 MOV ECX,ESI */
    {   /* 0067f755 CALL 0x464c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f75au);
        recomp_call(c, 0x464c50u);
    }
    c->eip = 0x67f755u; recomp_jump(c, 0x67f75au); return;
}
__attribute__((noinline)) void fn_0067f75a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[7]));  /* 0067f75a MOV dword ptr [ESI + 0x84],EDI */
    c->r[1] = rd32(0xad7800u);  /* 0067f760 MOV ECX,dword ptr [0xad7800] */
    {   /* 0067f766 CMP byte ptr [ECX + 0x80],0x71 */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x71u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x67f76du; recomp_jump(c, 0x67f77fu); return; }  /* 0067f76d JB 0x67f77f */
    c->eip = 0x67f76du; recomp_jump(c, 0x67f76fu); return;
}
__attribute__((noinline)) void fn_0067f76f(X86 *RECOMP_CTX c) {
    {   /* 0067f76f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0xa0u);  /* 0067f771 LEA EDX,dword ptr [ESI + 0xa0] */
    {   /* 0067f777 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f778 MOV ECX,ESI */
    {   /* 0067f77a CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f77fu);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x67f77au; recomp_jump(c, 0x67f77fu); return;
}
__attribute__((noinline)) void fn_0067f77f(X86 *RECOMP_CTX c) {
    {   /* 0067f77f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067f780 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067f781 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0067f784 RET 0x8 */
}
__attribute__((noinline)) void fn_0067f790(X86 *RECOMP_CTX c) {
    {   /* 0067f790 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f792 PUSH 0x985ebb */
        uint32_t v_ = 0x985ebbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0067f797 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067f79d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067f79e MOV dword ptr FS:[0x0],ESP */
    {   /* 0067f7a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f7a6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f7a7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f7a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067f7a9 MOV ESI,ECX */
    {   /* 0067f7ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0067f7ac MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0067f7b0 CALL 0x6880a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f7b5u);
        recomp_call(c, 0x6880a0u);
    }
    c->eip = 0x67f7b0u; recomp_jump(c, 0x67f7b5u); return;
}
__attribute__((noinline)) void fn_0067f7b5(X86 *RECOMP_CTX c) {
    {   /* 0067f7b5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa32764u));  /* 0067f7b7 MOV dword ptr [ESI],0xa32764 */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa32758u));  /* 0067f7bd MOV dword ptr [ESI + 0x18],0xa32758 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0067f7c4 MOV dword ptr [ESP + 0x1c],EDI */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[7]));  /* 0067f7c8 MOV dword ptr [ESI + 0x7c],EDI */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[7]));  /* 0067f7cb MOV dword ptr [ESI + 0x88],EDI */
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[7]));  /* 0067f7d1 MOV dword ptr [ESI + 0x8c],EDI */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[7]));  /* 0067f7d7 MOV dword ptr [ESI + 0x90],EDI */
    wr32((c->r[6] + 0x94u), (uint32_t)(c->r[7]));  /* 0067f7dd MOV dword ptr [ESI + 0x94],EDI */
    c->r[5] = rd32(0x9eb07cu);  /* 0067f7e3 MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[7]));  /* 0067f7e9 MOV dword ptr [ESI + 0x80],EDI */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0x45800000u));  /* 0067f7ef MOV dword ptr [ESI + 0x5c],0x45800000 */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[7]));  /* 0067f7f6 MOV dword ptr [ESI + 0x84],EDI */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[7]));  /* 0067f7fc MOV dword ptr [ESI + 0x98],EDI */
    wr32((c->r[6] + 0x9cu), (uint32_t)(c->r[7]));  /* 0067f802 MOV dword ptr [ESI + 0x9c],EDI */
    c->r[3] = rd32((c->r[6] + 0x7cu));  /* 0067f808 MOV EBX,dword ptr [ESI + 0x7c] */
    {   /* 0067f80b CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x5u));  /* 0067f80d MOV byte ptr [ESP + 0x1c],0x5 */
    if (c->eflags_zf) { c->eip = 0x67f812u; recomp_jump(c, 0x67f82du); return; }  /* 0067f812 JE 0x67f82d */
    c->eip = 0x67f812u; recomp_jump(c, 0x67f814u); return;
}
__attribute__((noinline)) void fn_0067f814(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0067f814 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0067f817 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f818 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x67f81au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f818u; recomp_jump(c, 0x67f81au); return;
}
__attribute__((noinline)) void fn_0067f81a(X86 *RECOMP_CTX c) {
    {   /* 0067f81a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f81cu; recomp_jump(c, 0x67f82au); return; }  /* 0067f81c JNE 0x67f82a */
    c->eip = 0x67f81cu; recomp_jump(c, 0x67f81eu); return;
}
__attribute__((noinline)) void fn_0067f81e(X86 *RECOMP_CTX c) {
    {   /* 0067f81e CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f820u; recomp_jump(c, 0x67f82au); return; }  /* 0067f820 JE 0x67f82a */
    c->eip = 0x67f820u; recomp_jump(c, 0x67f822u); return;
}
__attribute__((noinline)) void fn_0067f822(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0067f822 MOV EDX,dword ptr [EBX] */
    {   /* 0067f824 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067f826 MOV ECX,EBX */
    {   /* 0067f828 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f82au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f828u; recomp_jump(c, 0x67f82au); return;
}
__attribute__((noinline)) void fn_0067f82a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[7]));  /* 0067f82a MOV dword ptr [ESI + 0x7c],EDI */
    c->eip = 0x67f82au; recomp_jump(c, 0x67f82du); return;
}
__attribute__((noinline)) void fn_0067f82d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x88u));  /* 0067f82d MOV EBX,dword ptr [ESI + 0x88] */
    {   /* 0067f833 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f835u; recomp_jump(c, 0x67f853u); return; }  /* 0067f835 JE 0x67f853 */
    c->eip = 0x67f835u; recomp_jump(c, 0x67f837u); return;
}
__attribute__((noinline)) void fn_0067f837(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0067f837 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0067f83a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f83b CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x67f83du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f83bu; recomp_jump(c, 0x67f83du); return;
}
__attribute__((noinline)) void fn_0067f83d(X86 *RECOMP_CTX c) {
    {   /* 0067f83d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f83fu; recomp_jump(c, 0x67f84du); return; }  /* 0067f83f JNE 0x67f84d */
    c->eip = 0x67f83fu; recomp_jump(c, 0x67f841u); return;
}
__attribute__((noinline)) void fn_0067f841(X86 *RECOMP_CTX c) {
    {   /* 0067f841 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f843u; recomp_jump(c, 0x67f84du); return; }  /* 0067f843 JE 0x67f84d */
    c->eip = 0x67f843u; recomp_jump(c, 0x67f845u); return;
}
__attribute__((noinline)) void fn_0067f845(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0067f845 MOV EDX,dword ptr [EBX] */
    {   /* 0067f847 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067f849 MOV ECX,EBX */
    {   /* 0067f84b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f84du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f84bu; recomp_jump(c, 0x67f84du); return;
}
__attribute__((noinline)) void fn_0067f84d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[7]));  /* 0067f84d MOV dword ptr [ESI + 0x88],EDI */
    c->eip = 0x67f84du; recomp_jump(c, 0x67f853u); return;
}
__attribute__((noinline)) void fn_0067f853(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x8cu));  /* 0067f853 MOV EBX,dword ptr [ESI + 0x8c] */
    {   /* 0067f859 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f85bu; recomp_jump(c, 0x67f879u); return; }  /* 0067f85b JE 0x67f879 */
    c->eip = 0x67f85bu; recomp_jump(c, 0x67f85du); return;
}
__attribute__((noinline)) void fn_0067f85d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0067f85d LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0067f860 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f861 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x67f863u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f861u; recomp_jump(c, 0x67f863u); return;
}
__attribute__((noinline)) void fn_0067f863(X86 *RECOMP_CTX c) {
    {   /* 0067f863 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f865u; recomp_jump(c, 0x67f873u); return; }  /* 0067f865 JNE 0x67f873 */
    c->eip = 0x67f865u; recomp_jump(c, 0x67f867u); return;
}
__attribute__((noinline)) void fn_0067f867(X86 *RECOMP_CTX c) {
    {   /* 0067f867 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f869u; recomp_jump(c, 0x67f873u); return; }  /* 0067f869 JE 0x67f873 */
    c->eip = 0x67f869u; recomp_jump(c, 0x67f86bu); return;
}
__attribute__((noinline)) void fn_0067f86b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0067f86b MOV EDX,dword ptr [EBX] */
    {   /* 0067f86d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067f86f MOV ECX,EBX */
    {   /* 0067f871 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f873u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f871u; recomp_jump(c, 0x67f873u); return;
}
__attribute__((noinline)) void fn_0067f873(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[7]));  /* 0067f873 MOV dword ptr [ESI + 0x8c],EDI */
    c->eip = 0x67f873u; recomp_jump(c, 0x67f879u); return;
}
__attribute__((noinline)) void fn_0067f879(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x90u));  /* 0067f879 MOV EBX,dword ptr [ESI + 0x90] */
    {   /* 0067f87f CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f881u; recomp_jump(c, 0x67f89fu); return; }  /* 0067f881 JE 0x67f89f */
    c->eip = 0x67f881u; recomp_jump(c, 0x67f883u); return;
}
__attribute__((noinline)) void fn_0067f883(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0067f883 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0067f886 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f887 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x67f889u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f887u; recomp_jump(c, 0x67f889u); return;
}
__attribute__((noinline)) void fn_0067f889(X86 *RECOMP_CTX c) {
    {   /* 0067f889 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f88bu; recomp_jump(c, 0x67f899u); return; }  /* 0067f88b JNE 0x67f899 */
    c->eip = 0x67f88bu; recomp_jump(c, 0x67f88du); return;
}
__attribute__((noinline)) void fn_0067f88d(X86 *RECOMP_CTX c) {
    {   /* 0067f88d CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f88fu; recomp_jump(c, 0x67f899u); return; }  /* 0067f88f JE 0x67f899 */
    c->eip = 0x67f88fu; recomp_jump(c, 0x67f891u); return;
}
__attribute__((noinline)) void fn_0067f891(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0067f891 MOV EDX,dword ptr [EBX] */
    {   /* 0067f893 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0067f895 MOV ECX,EBX */
    {   /* 0067f897 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f899u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f897u; recomp_jump(c, 0x67f899u); return;
}
__attribute__((noinline)) void fn_0067f899(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[7]));  /* 0067f899 MOV dword ptr [ESI + 0x90],EDI */
    c->eip = 0x67f899u; recomp_jump(c, 0x67f89fu); return;
}
__attribute__((noinline)) void fn_0067f89f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0067f89f MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0xa0u), (uint32_t)(c->r[7]));  /* 0067f8a3 MOV dword ptr [ESI + 0xa0],EDI */
    {   /* 0067f8a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0067f8aa MOV EAX,ESI */
    {   /* 0067f8ac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067f8ad POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0067f8ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067f8af MOV dword ptr FS:[0x0],ECX */
    {   /* 0067f8b6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067f8b9 RET */
}
__attribute__((noinline)) void fn_0067f8c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0067f8c0 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0067f8c3 SHR EAX,0x5 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((~(uint8_t)c->r[0]) & 0xffu);  /* 0067f8c6 NOT AL */
    {   /* 0067f8c8 AND EAX,0x1 */
        uint32_t r_ = (c->r[0] & 0x1u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067f8cb RET */
}
__attribute__((noinline)) void fn_0067f8d0(X86 *RECOMP_CTX c) {
    {   /* 0067f8d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f8d2 PUSH 0x985eee */
        uint32_t v_ = 0x985eeeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0067f8d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067f8dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067f8de MOV dword ptr FS:[0x0],ESP */
    {   /* 0067f8e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f8e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f8e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f8e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0067f8e9 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0067f8eb MOV dword ptr [ESP + 0xc],EDI */
    c->r[6] = rd32((c->r[7] + 0x18u));  /* 0067f8ef MOV ESI,dword ptr [EDI + 0x18] */
    {   /* 0067f8f2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(0x9eb07cu);  /* 0067f8f4 MOV EBX,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 0067f8fa MOV dword ptr [ESP + 0x18],0x2 */
    if (c->eflags_zf) { c->eip = 0x67f902u; recomp_jump(c, 0x67f91au); return; }  /* 0067f902 JE 0x67f91a */
    c->eip = 0x67f902u; recomp_jump(c, 0x67f904u); return;
}
__attribute__((noinline)) void fn_0067f904(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0067f904 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0067f907 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f908 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x67f90au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f908u; recomp_jump(c, 0x67f90au); return;
}
__attribute__((noinline)) void fn_0067f90a(X86 *RECOMP_CTX c) {
    {   /* 0067f90a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f90cu; recomp_jump(c, 0x67f91au); return; }  /* 0067f90c JNE 0x67f91a */
    c->eip = 0x67f90cu; recomp_jump(c, 0x67f90eu); return;
}
__attribute__((noinline)) void fn_0067f90e(X86 *RECOMP_CTX c) {
    {   /* 0067f90e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f910u; recomp_jump(c, 0x67f91au); return; }  /* 0067f910 JE 0x67f91a */
    c->eip = 0x67f910u; recomp_jump(c, 0x67f912u); return;
}
__attribute__((noinline)) void fn_0067f912(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067f912 MOV EDX,dword ptr [ESI] */
    {   /* 0067f914 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f916 MOV ECX,ESI */
    {   /* 0067f918 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f91au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f918u; recomp_jump(c, 0x67f91au); return;
}
__attribute__((noinline)) void fn_0067f91a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x14u));  /* 0067f91a MOV ESI,dword ptr [EDI + 0x14] */
    {   /* 0067f91d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0067f91f MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x67f924u; recomp_jump(c, 0x67f93cu); return; }  /* 0067f924 JE 0x67f93c */
    c->eip = 0x67f924u; recomp_jump(c, 0x67f926u); return;
}
__attribute__((noinline)) void fn_0067f926(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0067f926 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0067f929 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f92a CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x67f92cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f92au; recomp_jump(c, 0x67f92cu); return;
}
__attribute__((noinline)) void fn_0067f92c(X86 *RECOMP_CTX c) {
    {   /* 0067f92c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f92eu; recomp_jump(c, 0x67f93cu); return; }  /* 0067f92e JNE 0x67f93c */
    c->eip = 0x67f92eu; recomp_jump(c, 0x67f930u); return;
}
__attribute__((noinline)) void fn_0067f930(X86 *RECOMP_CTX c) {
    {   /* 0067f930 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f932u; recomp_jump(c, 0x67f93cu); return; }  /* 0067f932 JE 0x67f93c */
    c->eip = 0x67f932u; recomp_jump(c, 0x67f934u); return;
}
__attribute__((noinline)) void fn_0067f934(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067f934 MOV EDX,dword ptr [ESI] */
    {   /* 0067f936 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f938 MOV ECX,ESI */
    {   /* 0067f93a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f93cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f93au; recomp_jump(c, 0x67f93cu); return;
}
__attribute__((noinline)) void fn_0067f93c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0067f93c MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0067f93f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0067f941 MOV byte ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x67f946u; recomp_jump(c, 0x67f95eu); return; }  /* 0067f946 JE 0x67f95e */
    c->eip = 0x67f946u; recomp_jump(c, 0x67f948u); return;
}
__attribute__((noinline)) void fn_0067f948(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0067f948 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0067f94b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f94c CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x67f94eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f94cu; recomp_jump(c, 0x67f94eu); return;
}
__attribute__((noinline)) void fn_0067f94e(X86 *RECOMP_CTX c) {
    {   /* 0067f94e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f950u; recomp_jump(c, 0x67f95eu); return; }  /* 0067f950 JNE 0x67f95e */
    c->eip = 0x67f950u; recomp_jump(c, 0x67f952u); return;
}
__attribute__((noinline)) void fn_0067f952(X86 *RECOMP_CTX c) {
    {   /* 0067f952 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f954u; recomp_jump(c, 0x67f95eu); return; }  /* 0067f954 JE 0x67f95e */
    c->eip = 0x67f954u; recomp_jump(c, 0x67f956u); return;
}
__attribute__((noinline)) void fn_0067f956(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067f956 MOV EDX,dword ptr [ESI] */
    {   /* 0067f958 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f95a MOV ECX,ESI */
    {   /* 0067f95c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f95eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f95cu; recomp_jump(c, 0x67f95eu); return;
}
__attribute__((noinline)) void fn_0067f95e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0067f95e MOV ESI,dword ptr [EDI] */
    {   /* 0067f960 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0067f962 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x67f96au; recomp_jump(c, 0x67f982u); return; }  /* 0067f96a JE 0x67f982 */
    c->eip = 0x67f96au; recomp_jump(c, 0x67f96cu); return;
}
__attribute__((noinline)) void fn_0067f96c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0067f96c LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0067f96f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f970 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x67f972u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f970u; recomp_jump(c, 0x67f972u); return;
}
__attribute__((noinline)) void fn_0067f972(X86 *RECOMP_CTX c) {
    {   /* 0067f972 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67f974u; recomp_jump(c, 0x67f982u); return; }  /* 0067f974 JNE 0x67f982 */
    c->eip = 0x67f974u; recomp_jump(c, 0x67f976u); return;
}
__attribute__((noinline)) void fn_0067f976(X86 *RECOMP_CTX c) {
    {   /* 0067f976 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f978u; recomp_jump(c, 0x67f982u); return; }  /* 0067f978 JE 0x67f982 */
    c->eip = 0x67f978u; recomp_jump(c, 0x67f97au); return;
}
__attribute__((noinline)) void fn_0067f97a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067f97a MOV EDX,dword ptr [ESI] */
    {   /* 0067f97c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067f97e MOV ECX,ESI */
    {   /* 0067f980 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67f982u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f980u; recomp_jump(c, 0x67f982u); return;
}
__attribute__((noinline)) void fn_0067f982(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0067f982 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0067f986 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067f987 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067f988 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067f989 MOV dword ptr FS:[0x0],ECX */
    {   /* 0067f990 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067f993 RET */
}
__attribute__((noinline)) void fn_0067f9a0(X86 *RECOMP_CTX c) {
    {   /* 0067f9a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f9a2 PUSH 0x985f21 */
        uint32_t v_ = 0x985f21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0067f9a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067f9ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067f9ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0067f9b5 SUB ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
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
    {   /* 0067f9b8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f9b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f9ba PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0067f9bf MOV EBP,ECX */
    {   /* 0067f9c1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f9c6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67f9c1u; recomp_jump(c, 0x67f9c6u); return;
}
__attribute__((noinline)) void fn_0067f9c6(X86 *RECOMP_CTX c) {
    {   /* 0067f9c6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0067f9c9 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0067f9cd XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067f9cf CMP EAX,EDI */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 0067f9d1 MOV dword ptr [ESP + 0x48],EDI */
    if (c->eflags_zf) { c->eip = 0x67f9d5u; recomp_jump(c, 0x67f9e1u); return; }  /* 0067f9d5 JE 0x67f9e1 */
    c->eip = 0x67f9d5u; recomp_jump(c, 0x67f9d7u); return;
}
__attribute__((noinline)) void fn_0067f9d7(X86 *RECOMP_CTX c) {
    {   /* 0067f9d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0067f9d8 MOV ECX,EAX */
    {   /* 0067f9da CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x67f9dfu);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x67f9dau; recomp_jump(c, 0x67f9dfu); return;
}
__attribute__((noinline)) void fn_0067f9df(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0067f9df MOV EDI,EAX */
    c->eip = 0x67f9dfu; recomp_jump(c, 0x67f9e1u); return;
}
__attribute__((noinline)) void fn_0067f9e1(X86 *RECOMP_CTX c) {
    {   /* 0067f9e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x94u));  /* 0067f9e2 MOV ESI,dword ptr [EBP + 0x94] */
    {   /* 0067f9e8 CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0067f9ea MOV dword ptr [ESP + 0x4c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x67f9f2u; recomp_jump(c, 0x67fa26u); return; }  /* 0067f9f2 JE 0x67fa26 */
    c->eip = 0x67f9f2u; recomp_jump(c, 0x67f9f4u); return;
}
__attribute__((noinline)) void fn_0067f9f4(X86 *RECOMP_CTX c) {
    {   /* 0067f9f4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67f9f6u; recomp_jump(c, 0x67fa12u); return; }  /* 0067f9f6 JE 0x67fa12 */
    c->eip = 0x67f9f6u; recomp_jump(c, 0x67f9f8u); return;
}
__attribute__((noinline)) void fn_0067f9f8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0067f9f8 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0067f9fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067f9fc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x67fa02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67f9fcu; recomp_jump(c, 0x67fa02u); return;
}
__attribute__((noinline)) void fn_0067fa02(X86 *RECOMP_CTX c) {
    {   /* 0067fa02 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fa04u; recomp_jump(c, 0x67fa12u); return; }  /* 0067fa04 JNE 0x67fa12 */
    c->eip = 0x67fa04u; recomp_jump(c, 0x67fa06u); return;
}
__attribute__((noinline)) void fn_0067fa06(X86 *RECOMP_CTX c) {
    {   /* 0067fa06 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fa08u; recomp_jump(c, 0x67fa12u); return; }  /* 0067fa08 JE 0x67fa12 */
    c->eip = 0x67fa08u; recomp_jump(c, 0x67fa0au); return;
}
__attribute__((noinline)) void fn_0067fa0a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067fa0a MOV EDX,dword ptr [ESI] */
    {   /* 0067fa0c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067fa0e MOV ECX,ESI */
    {   /* 0067fa10 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67fa12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fa10u; recomp_jump(c, 0x67fa12u); return;
}
__attribute__((noinline)) void fn_0067fa12(X86 *RECOMP_CTX c) {
    {   /* 0067fa12 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x94u), (uint32_t)(c->r[7]));  /* 0067fa14 MOV dword ptr [EBP + 0x94],EDI */
    if (c->eflags_zf) { c->eip = 0x67fa1au; recomp_jump(c, 0x67fa26u); return; }  /* 0067fa1a JE 0x67fa26 */
    c->eip = 0x67fa1au; recomp_jump(c, 0x67fa1cu); return;
}
__attribute__((noinline)) void fn_0067fa1c(X86 *RECOMP_CTX c) {
    {   /* 0067fa1c ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 0067fa1f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fa20 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x67fa26u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fa20u; recomp_jump(c, 0x67fa26u); return;
}
__attribute__((noinline)) void fn_0067fa26(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0067fa26 MOV EAX,dword ptr [EBP] */
    c->r[6] = rd32((c->r[5] + 0x94u));  /* 0067fa29 MOV ESI,dword ptr [EBP + 0x94] */
    c->r[1] = c->r[5];  /* 0067fa2f MOV ECX,EBP */
    {   /* 0067fa31 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67fa37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fa31u; recomp_jump(c, 0x67fa37u); return;
}
__attribute__((noinline)) void fn_0067fa37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0067fa37 MOV ECX,dword ptr [EAX] */
    {   /* 0067fa39 ADD ESI,0x170 */
        uint32_t a_ = c->r[6], b_ = 0x170u;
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0067fa3f MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067fa41 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0067fa44 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067fa47 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0067fa4a PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0067fa4f MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0067fa52 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fa57u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67fa52u; recomp_jump(c, 0x67fa57u); return;
}
__attribute__((noinline)) void fn_0067fa57(X86 *RECOMP_CTX c) {
    {   /* 0067fa57 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0067fa5a MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0067fa5e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x1u));  /* 0067fa60 MOV dword ptr [ESP + 0x4c],0x1 */
    if (c->eflags_zf) { c->eip = 0x67fa68u; recomp_jump(c, 0x67fa77u); return; }  /* 0067fa68 JE 0x67fa77 */
    c->eip = 0x67fa68u; recomp_jump(c, 0x67fa6au); return;
}
__attribute__((noinline)) void fn_0067fa6a(X86 *RECOMP_CTX c) {
    {   /* 0067fa6a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0067fa6c MOV ECX,EAX */
    {   /* 0067fa6e CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fa73u);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x67fa6eu; recomp_jump(c, 0x67fa73u); return;
}
__attribute__((noinline)) void fn_0067fa73(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0067fa73 MOV EDI,EAX */
    c->eip = 0x67fa75u; recomp_jump(c, 0x67fa79u); return;  /* 0067fa75 JMP 0x67fa79 */
}
__attribute__((noinline)) void fn_0067fa77(X86 *RECOMP_CTX c) {
    {   /* 0067fa77 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67fa77u; recomp_jump(c, 0x67fa79u); return;
}
__attribute__((noinline)) void fn_0067fa79(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x88u));  /* 0067fa79 MOV ESI,dword ptr [EBP + 0x88] */
    {   /* 0067fa7f CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0067fa81 MOV dword ptr [ESP + 0x4c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x67fa89u; recomp_jump(c, 0x67fabdu); return; }  /* 0067fa89 JE 0x67fabd */
    c->eip = 0x67fa89u; recomp_jump(c, 0x67fa8bu); return;
}
__attribute__((noinline)) void fn_0067fa8b(X86 *RECOMP_CTX c) {
    {   /* 0067fa8b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fa8du; recomp_jump(c, 0x67faa9u); return; }  /* 0067fa8d JE 0x67faa9 */
    c->eip = 0x67fa8du; recomp_jump(c, 0x67fa8fu); return;
}
__attribute__((noinline)) void fn_0067fa8f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0067fa8f LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0067fa92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fa93 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x67fa99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fa93u; recomp_jump(c, 0x67fa99u); return;
}
__attribute__((noinline)) void fn_0067fa99(X86 *RECOMP_CTX c) {
    {   /* 0067fa99 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fa9bu; recomp_jump(c, 0x67faa9u); return; }  /* 0067fa9b JNE 0x67faa9 */
    c->eip = 0x67fa9bu; recomp_jump(c, 0x67fa9du); return;
}
__attribute__((noinline)) void fn_0067fa9d(X86 *RECOMP_CTX c) {
    {   /* 0067fa9d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fa9fu; recomp_jump(c, 0x67faa9u); return; }  /* 0067fa9f JE 0x67faa9 */
    c->eip = 0x67fa9fu; recomp_jump(c, 0x67faa1u); return;
}
__attribute__((noinline)) void fn_0067faa1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067faa1 MOV EDX,dword ptr [ESI] */
    {   /* 0067faa3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067faa5 MOV ECX,ESI */
    {   /* 0067faa7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67faa9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67faa7u; recomp_jump(c, 0x67faa9u); return;
}
__attribute__((noinline)) void fn_0067faa9(X86 *RECOMP_CTX c) {
    {   /* 0067faa9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x88u), (uint32_t)(c->r[7]));  /* 0067faab MOV dword ptr [EBP + 0x88],EDI */
    if (c->eflags_zf) { c->eip = 0x67fab1u; recomp_jump(c, 0x67fabdu); return; }  /* 0067fab1 JE 0x67fabd */
    c->eip = 0x67fab1u; recomp_jump(c, 0x67fab3u); return;
}
__attribute__((noinline)) void fn_0067fab3(X86 *RECOMP_CTX c) {
    {   /* 0067fab3 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 0067fab6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fab7 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x67fabdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fab7u; recomp_jump(c, 0x67fabdu); return;
}
__attribute__((noinline)) void fn_0067fabd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0067fabd MOV EAX,dword ptr [EBP] */
    c->r[6] = rd32((c->r[5] + 0x88u));  /* 0067fac0 MOV ESI,dword ptr [EBP + 0x88] */
    c->r[1] = c->r[5];  /* 0067fac6 MOV ECX,EBP */
    {   /* 0067fac8 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x67faceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fac8u; recomp_jump(c, 0x67faceu); return;
}
__attribute__((noinline)) void fn_0067face(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0067face MOV ECX,dword ptr [EAX] */
    {   /* 0067fad0 ADD ESI,0x13c */
        uint32_t a_ = c->r[6], b_ = 0x13cu;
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0067fad6 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0067fad8 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0067fadb MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067fade MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0067fae1 MOV dword ptr [ESI + 0x8],EAX */
    c->r[1] = rd32((c->r[5] + 0x88u));  /* 0067fae4 MOV ECX,dword ptr [EBP + 0x88] */
    {   /* 0067faea PUSH 0xa3ccc0 */
        uint32_t v_ = 0xa3ccc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067faef CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x67faf4u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x67faefu; recomp_jump(c, 0x67faf4u); return;
}
__attribute__((noinline)) void fn_0067faf4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067faf4 MOV ESI,EAX */
    {   /* 0067faf6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67faf8u; recomp_jump(c, 0x67fb3au); return; }  /* 0067faf8 JNE 0x67fb3a */
    c->eip = 0x67faf8u; recomp_jump(c, 0x67fafau); return;
}
__attribute__((noinline)) void fn_0067fafa(X86 *RECOMP_CTX c) {
    {   /* 0067fafa PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fafc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fb01u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x67fafcu; recomp_jump(c, 0x67fb01u); return;
}
__attribute__((noinline)) void fn_0067fb01(X86 *RECOMP_CTX c) {
    {   /* 0067fb01 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0067fb04 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0067fb08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x2u));  /* 0067fb0a MOV dword ptr [ESP + 0x4c],0x2 */
    if (c->eflags_zf) { c->eip = 0x67fb12u; recomp_jump(c, 0x67fb1du); return; }  /* 0067fb12 JE 0x67fb1d */
    c->eip = 0x67fb12u; recomp_jump(c, 0x67fb14u); return;
}
__attribute__((noinline)) void fn_0067fb14(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0067fb14 MOV ECX,EAX */
    {   /* 0067fb16 CALL 0x718980 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fb1bu);
        recomp_call(c, 0x718980u);
    }
    c->eip = 0x67fb16u; recomp_jump(c, 0x67fb1bu); return;
}
__attribute__((noinline)) void fn_0067fb1b(X86 *RECOMP_CTX c) {
    c->eip = 0x67fb1bu; recomp_jump(c, 0x67fb1fu); return;  /* 0067fb1b JMP 0x67fb1f */
}
__attribute__((noinline)) void fn_0067fb1d(X86 *RECOMP_CTX c) {
    {   /* 0067fb1d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67fb1du; recomp_jump(c, 0x67fb1fu); return;
}
__attribute__((noinline)) void fn_0067fb1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x88u));  /* 0067fb1f MOV ECX,dword ptr [EBP + 0x88] */
    {   /* 0067fb25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fb26 PUSH 0xa3ccc0 */
        uint32_t v_ = 0xa3ccc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0xffffffffu));  /* 0067fb2b MOV dword ptr [ESP + 0x54],0xffffffff */
    c->r[6] = c->r[0];  /* 0067fb33 MOV ESI,EAX */
    {   /* 0067fb35 CALL 0x6f1890 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fb3au);
        recomp_call(c, 0x6f1890u);
    }
    c->eip = 0x67fb35u; recomp_jump(c, 0x67fb3au); return;
}
__attribute__((noinline)) void fn_0067fb3a(X86 *RECOMP_CTX c) {
    {   /* 0067fb3a OR dword ptr [ESI + 0xc],0x1 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[5] + 0x7cu));  /* 0067fb3e MOV ESI,dword ptr [EBP + 0x7c] */
    {   /* 0067fb41 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fb43u; recomp_jump(c, 0x67fb66u); return; }  /* 0067fb43 JE 0x67fb66 */
    c->eip = 0x67fb43u; recomp_jump(c, 0x67fb45u); return;
}
__attribute__((noinline)) void fn_0067fb45(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0067fb45 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0067fb48 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fb49 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x67fb4fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fb49u; recomp_jump(c, 0x67fb4fu); return;
}
__attribute__((noinline)) void fn_0067fb4f(X86 *RECOMP_CTX c) {
    {   /* 0067fb4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fb51u; recomp_jump(c, 0x67fb5fu); return; }  /* 0067fb51 JNE 0x67fb5f */
    c->eip = 0x67fb51u; recomp_jump(c, 0x67fb53u); return;
}
__attribute__((noinline)) void fn_0067fb53(X86 *RECOMP_CTX c) {
    {   /* 0067fb53 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fb55u; recomp_jump(c, 0x67fb5fu); return; }  /* 0067fb55 JE 0x67fb5f */
    c->eip = 0x67fb55u; recomp_jump(c, 0x67fb57u); return;
}
__attribute__((noinline)) void fn_0067fb57(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067fb57 MOV EDX,dword ptr [ESI] */
    {   /* 0067fb59 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067fb5b MOV ECX,ESI */
    {   /* 0067fb5d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67fb5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fb5du; recomp_jump(c, 0x67fb5fu); return;
}
__attribute__((noinline)) void fn_0067fb5f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x7cu), (uint32_t)(0x0u));  /* 0067fb5f MOV dword ptr [EBP + 0x7c],0x0 */
    c->eip = 0x67fb5fu; recomp_jump(c, 0x67fb66u); return;
}
__attribute__((noinline)) void fn_0067fb66(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x20u);  /* 0067fb66 LEA EAX,dword ptr [EBP + 0x20] */
    c->r[2] = c->r[0];  /* 0067fb69 MOV EDX,EAX */
    c->r[0] = rd32(c->r[2]);  /* 0067fb6b MOV EAX,dword ptr [EDX] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0067fb6d MOV ECX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0067fb70 MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 0067fb73 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fb74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fb75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0067fb76 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0067fb7a CALL 0x7183c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fb7fu);
        recomp_call(c, 0x7183c0u);
    }
    c->eip = 0x67fb7au; recomp_jump(c, 0x67fb7fu); return;
}
__attribute__((noinline)) void fn_0067fb7f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x88u));  /* 0067fb7f MOV EDI,dword ptr [EBP + 0x88] */
    {   /* 0067fb85 ADD EDI,0x118 */
        uint32_t a_ = c->r[7], b_ = 0x118u;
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
    c->r[1] = 0x9u;  /* 0067fb8b MOV ECX,0x9 */
    c->r[6] = (c->r[4] + 0x20u);  /* 0067fb90 LEA ESI,dword ptr [ESP + 0x20] */
    rep_movsd(c);  /* 0067fb94 MOVSD.REP */
    c->r[0] = rd32((c->r[5] + 0x88u));  /* 0067fb96 MOV EAX,dword ptr [EBP + 0x88] */
    {   /* 0067fb9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fb9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fb9f CALL 0x897f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fba4u);
        recomp_call(c, 0x897f80u);
    }
    c->eip = 0x67fb9fu; recomp_jump(c, 0x67fba4u); return;
}
__attribute__((noinline)) void fn_0067fba4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x7cu));  /* 0067fba4 MOV ESI,dword ptr [EBP + 0x7c] */
    c->r[7] = c->r[0];  /* 0067fba7 MOV EDI,EAX */
    {   /* 0067fba9 ADD ESP,0x8 */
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
    {   /* 0067fbac CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fbaeu; recomp_jump(c, 0x67fbdfu); return; }  /* 0067fbae JE 0x67fbdf */
    c->eip = 0x67fbaeu; recomp_jump(c, 0x67fbb0u); return;
}
__attribute__((noinline)) void fn_0067fbb0(X86 *RECOMP_CTX c) {
    {   /* 0067fbb0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fbb2u; recomp_jump(c, 0x67fbceu); return; }  /* 0067fbb2 JE 0x67fbce */
    c->eip = 0x67fbb2u; recomp_jump(c, 0x67fbb4u); return;
}
__attribute__((noinline)) void fn_0067fbb4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0067fbb4 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0067fbb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fbb8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x67fbbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fbb8u; recomp_jump(c, 0x67fbbeu); return;
}
__attribute__((noinline)) void fn_0067fbbe(X86 *RECOMP_CTX c) {
    {   /* 0067fbbe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fbc0u; recomp_jump(c, 0x67fbceu); return; }  /* 0067fbc0 JNE 0x67fbce */
    c->eip = 0x67fbc0u; recomp_jump(c, 0x67fbc2u); return;
}
__attribute__((noinline)) void fn_0067fbc2(X86 *RECOMP_CTX c) {
    {   /* 0067fbc2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fbc4u; recomp_jump(c, 0x67fbceu); return; }  /* 0067fbc4 JE 0x67fbce */
    c->eip = 0x67fbc4u; recomp_jump(c, 0x67fbc6u); return;
}
__attribute__((noinline)) void fn_0067fbc6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067fbc6 MOV EDX,dword ptr [ESI] */
    {   /* 0067fbc8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0067fbca MOV ECX,ESI */
    {   /* 0067fbcc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x67fbceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fbccu; recomp_jump(c, 0x67fbceu); return;
}
__attribute__((noinline)) void fn_0067fbce(X86 *RECOMP_CTX c) {
    {   /* 0067fbce TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x7cu), (uint32_t)(c->r[7]));  /* 0067fbd0 MOV dword ptr [EBP + 0x7c],EDI */
    if (c->eflags_zf) { c->eip = 0x67fbd3u; recomp_jump(c, 0x67fbdfu); return; }  /* 0067fbd3 JE 0x67fbdf */
    c->eip = 0x67fbd3u; recomp_jump(c, 0x67fbd5u); return;
}
__attribute__((noinline)) void fn_0067fbd5(X86 *RECOMP_CTX c) {
    {   /* 0067fbd5 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 0067fbd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fbd9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x67fbdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fbd9u; recomp_jump(c, 0x67fbdfu); return;
}
__attribute__((noinline)) void fn_0067fbdf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 0067fbdf MOV EAX,dword ptr [EBP + 0x7c] */
    {   /* 0067fbe2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067fbe4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x67fbe5u; recomp_jump(c, 0x67fd10u); return; }  /* 0067fbe5 JE 0x67fd10 */
    c->eip = 0x67fbe5u; recomp_jump(c, 0x67fbebu); return;
}
__attribute__((noinline)) void fn_0067fbeb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade468u);  /* 0067fbeb MOV ECX,dword ptr [0xade468] */
    wr32((c->r[0] + 0x2c8u), (uint32_t)(c->r[1]));  /* 0067fbf1 MOV dword ptr [EAX + 0x2c8],ECX */
    c->r[2] = rd32((c->r[5] + 0x7cu));  /* 0067fbf7 MOV EDX,dword ptr [EBP + 0x7c] */
    c->r[0] = rd32(0xade390u);  /* 0067fbfa MOV EAX,dword ptr [0xade390] */
    wr32((c->r[2] + 0x2d0u), (uint32_t)(c->r[0]));  /* 0067fbff MOV dword ptr [EDX + 0x2d0],EAX */
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0067fc05 MOV ECX,dword ptr [EBP + 0x7c] */
    c->r[2] = rd32(0xade568u);  /* 0067fc08 MOV EDX,dword ptr [0xade568] */
    wr32((c->r[1] + 0x2d4u), (uint32_t)(c->r[2]));  /* 0067fc0e MOV dword ptr [ECX + 0x2d4],EDX */
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 0067fc14 MOV EAX,dword ptr [EBP + 0x7c] */
    c->r[1] = rd32(0xade408u);  /* 0067fc17 MOV ECX,dword ptr [0xade408] */
    wr32((c->r[0] + 0x2d8u), (uint32_t)(c->r[1]));  /* 0067fc1d MOV dword ptr [EAX + 0x2d8],ECX */
    c->r[2] = rd32((c->r[5] + 0x7cu));  /* 0067fc23 MOV EDX,dword ptr [EBP + 0x7c] */
    c->r[0] = rd32(0xade630u);  /* 0067fc26 MOV EAX,dword ptr [0xade630] */
    wr32((c->r[2] + 0x2dcu), (uint32_t)(c->r[0]));  /* 0067fc2b MOV dword ptr [EDX + 0x2dc],EAX */
    c->r[1] = rd32(0xade510u);  /* 0067fc31 MOV ECX,dword ptr [0xade510] */
    c->r[2] = rd32(0xade4d0u);  /* 0067fc37 MOV EDX,dword ptr [0xade4d0] */
    c->r[0] = rd32(0xade508u);  /* 0067fc3d MOV EAX,dword ptr [0xade508] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0067fc42 MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0067fc46 MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 0067fc49 ADD ECX,0x2f4 */
        uint32_t a_ = c->r[1], b_ = 0x2f4u;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0067fc4f MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0067fc53 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067fc57 MOV dword ptr [ECX],EDX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0067fc59 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0067fc5d MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0067fc61 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0067fc65 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0067fc68 MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 0067fc6b MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0067fc73 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0067fc77 MOV dword ptr [ECX + 0xc],EAX */
    c->r[1] = rd32(0xade4b8u);  /* 0067fc7a MOV ECX,dword ptr [0xade4b8] */
    c->r[2] = rd32(0xade688u);  /* 0067fc80 MOV EDX,dword ptr [0xade688] */
    c->r[0] = rd32(0xade718u);  /* 0067fc86 MOV EAX,dword ptr [0xade718] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0067fc8b MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0067fc8f MOV ECX,dword ptr [EBP + 0x7c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0067fc92 MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0067fc96 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0067fc9a ADD ECX,0x304 */
        uint32_t a_ = c->r[1], b_ = 0x304u;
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0067fca0 MOV dword ptr [ECX],EDX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0067fca2 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0067fca6 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0067fcaa MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0067fcae MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0067fcb1 MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 0067fcb4 MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0067fcbc MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0067fcc0 MOV dword ptr [ECX + 0xc],EAX */
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0067fcc3 MOV ECX,dword ptr [EBP + 0x7c] */
    c->r[2] = rd32(0xade4c0u);  /* 0067fcc6 MOV EDX,dword ptr [0xade4c0] */
    wr32((c->r[1] + 0x2e4u), (uint32_t)(c->r[2]));  /* 0067fccc MOV dword ptr [ECX + 0x2e4],EDX */
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 0067fcd2 MOV EAX,dword ptr [EBP + 0x7c] */
    c->r[1] = rd32(0xade648u);  /* 0067fcd5 MOV ECX,dword ptr [0xade648] */
    wr32((c->r[0] + 0x2e0u), (uint32_t)(c->r[1]));  /* 0067fcdb MOV dword ptr [EAX + 0x2e0],ECX */
    c->r[2] = rd32((c->r[5] + 0x7cu));  /* 0067fce1 MOV EDX,dword ptr [EBP + 0x7c] */
    c->r[0] = rd32(0xade368u);  /* 0067fce4 MOV EAX,dword ptr [0xade368] */
    wr32((c->r[2] + 0x2e8u), (uint32_t)(c->r[0]));  /* 0067fce9 MOV dword ptr [EDX + 0x2e8],EAX */
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0067fcef MOV ECX,dword ptr [EBP + 0x7c] */
    c->r[2] = rd32(0xade520u);  /* 0067fcf2 MOV EDX,dword ptr [0xade520] */
    wr32((c->r[1] + 0x2f0u), (uint32_t)(c->r[2]));  /* 0067fcf8 MOV dword ptr [ECX + 0x2f0],EDX */
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 0067fcfe MOV EAX,dword ptr [EBP + 0x7c] */
    wr8((c->r[0] + 0x317u), (uint8_t)(0x1u));  /* 0067fd01 MOV byte ptr [EAX + 0x317],0x1 */
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0067fd08 MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 0067fd0b CALL 0x8986a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fd10u);
        recomp_call(c, 0x8986a0u);
    }
    c->eip = 0x67fd0bu; recomp_jump(c, 0x67fd10u); return;
}
__attribute__((noinline)) void fn_0067fd10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0067fd10 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0067fd14 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067fd15 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0067fd16 MOV dword ptr FS:[0x0],ECX */
    {   /* 0067fd1d ADD ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067fd20 RET */
}
__attribute__((noinline)) void fn_0067fd30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0067fd30 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[2] + 0x14u));  /* 0067fd34 MOV EAX,dword ptr [EDX + 0x14] */
    {   /* 0067fd37 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    {   /* 0067fd3a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067fd3c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fd3d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fd3e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fd3f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0067fd40 MOV EDI,dword ptr [EDX + 0x4] */
    if (c->eflags_zf) { c->eip = 0x67fd43u; recomp_jump(c, 0x67fd5du); return; }  /* 0067fd43 JE 0x67fd5d */
    c->eip = 0x67fd43u; recomp_jump(c, 0x67fd45u); return;
}
__attribute__((noinline)) void fn_0067fd45(X86 *RECOMP_CTX c) {
    {   /* 0067fd45 ADD EAX,0x170 */
        uint32_t a_ = c->r[0], b_ = 0x170u;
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
    c->r[3] = rd32(c->r[0]);  /* 0067fd4a MOV EBX,dword ptr [EAX] */
    c->r[6] = (c->r[2] + 0x8u);  /* 0067fd4c LEA ESI,dword ptr [EDX + 0x8] */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0067fd4f MOV dword ptr [ESI],EBX */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 0067fd51 MOV EBX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0067fd54 MOV dword ptr [ESI + 0x4],EBX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067fd57 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0067fd5a MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x67fd5au; recomp_jump(c, 0x67fd5du); return;
}
__attribute__((noinline)) void fn_0067fd5d(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[2] + 0x8u);  /* 0067fd5d LEA ESI,dword ptr [EDX + 0x8] */
    c->r[3] = c->r[6];  /* 0067fd60 MOV EBX,ESI */
    c->r[5] = rd32(c->r[3]);  /* 0067fd62 MOV EBP,dword ptr [EBX] */
    c->r[0] = (c->r[7] + 0x13cu);  /* 0067fd64 LEA EAX,dword ptr [EDI + 0x13c] */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0067fd6a MOV dword ptr [EAX],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0067fd6c MOV EBP,dword ptr [EBX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0067fd6f MOV dword ptr [EAX + 0x4],EBP */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0067fd72 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 0067fd75 MOV dword ptr [EAX + 0x8],EBX */
    c->r[0] = rd32((c->r[2] + 0x18u));  /* 0067fd78 MOV EAX,dword ptr [EDX + 0x18] */
    fpush(c, (double)rdf32((c->r[0] + 0x170u)));  /* 0067fd7b FLD float ptr [EAX + 0x170] */
    {   /* 0067fd81 ADD EAX,0x170 */
        uint32_t a_ = c->r[0], b_ = 0x170u;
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
    {   /* 0067fd86 FSUB float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr8((c->r[4] + 0x4cu), (uint8_t)(0x1u));  /* 0067fd88 MOV byte ptr [ESP + 0x4c],0x1 */
    {   /* 0067fd8d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0067fd91 FLD float ptr [EAX + 0x4] */
    {   /* 0067fd94 FSUB float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0067fd97 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0067fd9b FLD float ptr [EAX + 0x8] */
    {   /* 0067fd9e FSUB float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0067fda1 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x78u)));  /* 0067fda5 FLD float ptr [ECX + 0x78] */
    {   /* 0067fda8 FSUB float ptr [ECX + 0xa0] */
        double v_ = (double)rdf32((c->r[1] + 0xa0u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0067fdae FCOMP float ptr [0xade460] */
        fcom(c, ST(c, 0), (double)rdf32(0xade460u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067fdb4 FNSTSW AX */
    {   /* 0067fdb6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fdb9u; recomp_jump(c, 0x67fdc0u); return; }  /* 0067fdb9 JE 0x67fdc0 */
    c->eip = 0x67fdb9u; recomp_jump(c, 0x67fdbbu); return;
}
__attribute__((noinline)) void fn_0067fdbb(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x4cu), (uint8_t)(0x0u));  /* 0067fdbb MOV byte ptr [ESP + 0x4c],0x0 */
    c->eip = 0x67fdbbu; recomp_jump(c, 0x67fdc0u); return;
}
__attribute__((noinline)) void fn_0067fdc0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0067fdc0 FLD float ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0067fdc4 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 0067fdc8 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[1] + 0x5cu));  /* 0067fdcc MOV ECX,dword ptr [ECX + 0x5c] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0067fdcf FLD float ptr [ESP + 0x18] */
    {   /* 0067fdd3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fdd4 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0067fdd8 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 0067fddc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fddd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fdde FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[2]);  /* 0067fde0 MOV ECX,dword ptr [EDX] */
    {   /* 0067fde2 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0067fdee FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0067fdf2 FSQRT */
    {   /* 0067fdf4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067fdf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fdf8 CALL 0x898a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fdfdu);
        recomp_call(c, 0x898a80u);
    }
    c->eip = 0x67fdf8u; recomp_jump(c, 0x67fdfdu); return;
}
__attribute__((noinline)) void fn_0067fdfd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0067fdfd FLD float ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0067fe01 FLD float ptr [ESP + 0x10] */
    {   /* 0067fe05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0067fe06 FSQRT */
    fxch(c, 1);  /* 0067fe08 FXCH ST0,ST1 */
    fxch(c, 1);  /* 0067fe0a FXCH ST0,ST1 */
    {   /* 0067fe0c FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fset(c, 0, -(ST(c, 0)));  /* 0067fe0e FCHS */
    {   /* 0067fe10 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067fe13 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0067fe15 FLD float ptr [ESP + 0x1c] */
    {   /* 0067fe19 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0067fe1a FLD float ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0067fe1e LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0067fe22 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0067fe24 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067fe27 CALL 0x718520 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fe2cu);
        recomp_call(c, 0x718520u);
    }
    c->eip = 0x67fe27u; recomp_jump(c, 0x67fe2cu); return;
}
__attribute__((noinline)) void fn_0067fe2c(X86 *RECOMP_CTX c) {
    {   /* 0067fe2c ADD EDI,0x118 */
        uint32_t a_ = c->r[7], b_ = 0x118u;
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
    c->r[1] = 0x9u;  /* 0067fe32 MOV ECX,0x9 */
    c->r[6] = (c->r[4] + 0x20u);  /* 0067fe37 LEA ESI,dword ptr [ESP + 0x20] */
    rep_movsd(c);  /* 0067fe3b MOVSD.REP */
    {   /* 0067fe3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067fe3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067fe3f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0067fe40 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0067fe41 ADD ESP,0x34 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0067fe44 RET 0x8 */
}
__attribute__((noinline)) void fn_0067fe50(X86 *RECOMP_CTX c) {
    {   /* 0067fe50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0067fe51 MOV EBP,ESP */
    {   /* 0067fe53 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067fe56 SUB ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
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
    {   /* 0067fe59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0067fe5a MOV EBX,ECX */
    c->r[1] = rd32((c->r[3] + 0x68u));  /* 0067fe5c MOV ECX,dword ptr [EBX + 0x68] */
    {   /* 0067fe5f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067fe61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fe62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x67fe63u; recomp_jump(c, 0x67fe82u); return; }  /* 0067fe63 JE 0x67fe82 */
    c->eip = 0x67fe63u; recomp_jump(c, 0x67fe65u); return;
}
__attribute__((noinline)) void fn_0067fe65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0067fe65 MOV EAX,dword ptr [ECX] */
    {   /* 0067fe67 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x67fe6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fe67u; recomp_jump(c, 0x67fe6au); return;
}
__attribute__((noinline)) void fn_0067fe6a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0067fe6a MOV ESI,EAX */
    {   /* 0067fe6c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fe6eu; recomp_jump(c, 0x67fe82u); return; }  /* 0067fe6e JE 0x67fe82 */
    c->eip = 0x67fe6eu; recomp_jump(c, 0x67fe70u); return;
}
__attribute__((noinline)) void fn_0067fe70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0067fe70 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0067fe72 MOV ECX,ESI */
    {   /* 0067fe74 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x67fe7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fe74u; recomp_jump(c, 0x67fe7au); return;
}
__attribute__((noinline)) void fn_0067fe7a(X86 *RECOMP_CTX c) {
    {   /* 0067fe7a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fe7cu; recomp_jump(c, 0x67ffb3u); return; }  /* 0067fe7c JNE 0x67ffb3 */
    c->eip = 0x67fe7cu; recomp_jump(c, 0x67fe82u); return;
}
__attribute__((noinline)) void fn_0067fe82(X86 *RECOMP_CTX c) {
    {   /* 0067fe82 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067fe84 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x67fe84u; recomp_jump(c, 0x67fe86u); return;
}
__attribute__((noinline)) void fn_0067fe86(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0067fe86 MOV ECX,EBX */
    {   /* 0067fe88 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x67fe8du);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x67fe88u; recomp_jump(c, 0x67fe8du); return;
}
__attribute__((noinline)) void fn_0067fe8d(X86 *RECOMP_CTX c) {
    {   /* 0067fe8d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[0];  /* 0067fe8f MOV EDX,EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0067fe91 MOV dword ptr [ESP + 0x14],EDX */
    if (c->eflags_zf) { c->eip = 0x67fe95u; recomp_jump(c, 0x67ffc3u); return; }  /* 0067fe95 JE 0x67ffc3 */
    c->eip = 0x67fe95u; recomp_jump(c, 0x67fe9bu); return;
}
__attribute__((noinline)) void fn_0067fe9b(X86 *RECOMP_CTX c) {
    {   /* 0067fe9b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67fe9du; recomp_jump(c, 0x67ffc3u); return; }  /* 0067fe9d JE 0x67ffc3 */
    c->eip = 0x67fe9du; recomp_jump(c, 0x67fea3u); return;
}
__attribute__((noinline)) void fn_0067fea3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x88u));  /* 0067fea3 MOV ECX,dword ptr [EBX + 0x88] */
    {   /* 0067fea9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x67feabu; recomp_jump(c, 0x67ffc3u); return; }  /* 0067feab JE 0x67ffc3 */
    c->eip = 0x67feabu; recomp_jump(c, 0x67feb1u); return;
}
__attribute__((noinline)) void fn_0067feb1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x64u)));  /* 0067feb1 FLD float ptr [EBX + 0x64] */
    {   /* 0067feb4 FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067feba FNSTSW AX */
    {   /* 0067febc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x67febfu; recomp_jump(c, 0x67fef3u); return; }  /* 0067febf JP 0x67fef3 */
    c->eip = 0x67febfu; recomp_jump(c, 0x67fec1u); return;
}
__attribute__((noinline)) void fn_0067fec1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0067fec1 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0067fec6 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fec8u; recomp_jump(c, 0x67fef3u); return; }  /* 0067fec8 JNE 0x67fef3 */
    c->eip = 0x67fec8u; recomp_jump(c, 0x67fecau); return;
}
__attribute__((noinline)) void fn_0067feca(X86 *RECOMP_CTX c) {
    {   /* 0067feca CMP byte ptr [EAX + 0x588],0x0 */
        uint32_t ad_ = (c->r[0] + 0x588u);
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67fed1u; recomp_jump(c, 0x67fef3u); return; }  /* 0067fed1 JNE 0x67fef3 */
    c->eip = 0x67fed1u; recomp_jump(c, 0x67fed3u); return;
}
__attribute__((noinline)) void fn_0067fed3(X86 *RECOMP_CTX c) {
    {   /* 0067fed3 ADD EDI,0x170 */
        uint32_t a_ = c->r[7], b_ = 0x170u;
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
    c->r[0] = rd32(c->r[7]);  /* 0067fed9 MOV EAX,dword ptr [EDI] */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0067fedb MOV EDX,dword ptr [EDI + 0x4] */
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0067fede MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 0067fee1 ADD ECX,0x13c */
        uint32_t a_ = c->r[1], b_ = 0x13cu;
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
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0067fee7 MOV dword ptr [ECX],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0067fee9 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0067feec MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[6]));  /* 0067fef0 MOV dword ptr [ECX + 0x8],ESI */
    c->eip = 0x67fef0u; recomp_jump(c, 0x67fef3u); return;
}
__attribute__((noinline)) void fn_0067fef3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x64u)));  /* 0067fef3 FLD float ptr [EBX + 0x64] */
    {   /* 0067fef6 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0067fefc FNSTSW AX */
    {   /* 0067fefe TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x67ff01u; recomp_jump(c, 0x67ff9bu); return; }  /* 0067ff01 JNE 0x67ff9b */
    c->eip = 0x67ff01u; recomp_jump(c, 0x67ff07u); return;
}
__attribute__((noinline)) void fn_0067ff07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x88u));  /* 0067ff07 MOV EAX,dword ptr [EBX + 0x88] */
    {   /* 0067ff0d ADD EAX,0x170 */
        uint32_t a_ = c->r[0], b_ = 0x170u;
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
    c->r[1] = rd32(c->r[0]);  /* 0067ff12 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0067ff14 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0067ff18 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0067ff1b MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0067ff1e MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = (c->r[4] + 0x30u);  /* 0067ff22 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0067ff26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[2];  /* 0067ff27 MOV ECX,EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0067ff29 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0067ff2d CALL 0x71b2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ff32u);
        recomp_call(c, 0x71b2f0u);
    }
    c->eip = 0x67ff2du; recomp_jump(c, 0x67ff32u); return;
}
__attribute__((noinline)) void fn_0067ff32(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x30u);  /* 0067ff32 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0067ff36 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0067ff37 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0067ff3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ff3c CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ff41u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x67ff3cu; recomp_jump(c, 0x67ff41u); return;
}
__attribute__((noinline)) void fn_0067ff41(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0067ff41 FLD float ptr [ESP + 0x2c] */
    {   /* 0067ff45 FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0067ff49 ADD ESP,0x4 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0067ff4c FLD float ptr [ESP + 0x2c] */
    {   /* 0067ff50 FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0067ff54 FLD float ptr [ESP + 0x30] */
    {   /* 0067ff58 FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 2);  /* 0067ff5c FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0067ff5e FMUL ST3 */
    fpush_st(c, 2);  /* 0067ff60 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0067ff62 FMUL ST3 */
    {   /* 0067ff64 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0067ff66 FSQRT */
    fxch(c, 1);  /* 0067ff68 FXCH ST0,ST1 */
    fxch(c, 1);  /* 0067ff6a FXCH ST0,ST1 */
    {   /* 0067ff6c FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fset(c, 0, -(ST(c, 0)));  /* 0067ff6e FCHS */
    {   /* 0067ff70 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067ff73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ff75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ff76 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 0067ff78 LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 0067ff7c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0067ff7f CALL 0x718520 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ff84u);
        recomp_call(c, 0x718520u);
    }
    c->eip = 0x67ff7fu; recomp_jump(c, 0x67ff84u); return;
}
__attribute__((noinline)) void fn_0067ff84(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x88u));  /* 0067ff84 MOV EDI,dword ptr [EBX + 0x88] */
    {   /* 0067ff8a ADD EDI,0x118 */
        uint32_t a_ = c->r[7], b_ = 0x118u;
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
    c->r[1] = 0x9u;  /* 0067ff90 MOV ECX,0x9 */
    c->r[6] = (c->r[4] + 0x4cu);  /* 0067ff95 LEA ESI,dword ptr [ESP + 0x4c] */
    rep_movsd(c);  /* 0067ff99 MOVSD.REP */
    c->eip = 0x67ff99u; recomp_jump(c, 0x67ff9bu); return;
}
__attribute__((noinline)) void fn_0067ff9b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x88u));  /* 0067ff9b MOV ECX,dword ptr [EBX + 0x88] */
    {   /* 0067ffa1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ffa3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ffa5 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x67ffaau);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x67ffa5u; recomp_jump(c, 0x67ffaau); return;
}
__attribute__((noinline)) void fn_0067ffaa(X86 *RECOMP_CTX c) {
    {   /* 0067ffaa XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067ffac POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067ffad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0067ffae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0067ffaf MOV ESP,EBP */
    {   /* 0067ffb1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067ffb2 RET */
}
__attribute__((noinline)) void fn_0067ffb3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 0067ffb3 MOV EAX,dword ptr [ESI + 0x5c] */
    c->r[1] = (c->r[6] + 0x5cu);  /* 0067ffb6 LEA ECX,dword ptr [ESI + 0x5c] */
    {   /* 0067ffb9 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x67ffbcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67ffb9u; recomp_jump(c, 0x67ffbcu); return;
}
__attribute__((noinline)) void fn_0067ffbc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0067ffbc MOV EDI,EAX */
    c->eip = 0x67ffbeu; recomp_jump(c, 0x67fe86u); return;  /* 0067ffbe JMP 0x67fe86 */
}
__attribute__((noinline)) void fn_0067ffc3(X86 *RECOMP_CTX c) {
    {   /* 0067ffc3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0067ffc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0067ffc5 MOV AL,0x1 */
    {   /* 0067ffc7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0067ffc8 MOV ESP,EBP */
    {   /* 0067ffca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0067ffcb RET */
}
__attribute__((noinline)) void fn_0067ffd0(X86 *RECOMP_CTX c) {
    {   /* 0067ffd0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0067ffd2 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0067ffd8 PUSH 0x985f3b */
        uint32_t v_ = 0x985f3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ffdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0067ffde MOV dword ptr FS:[0x0],ESP */
    {   /* 0067ffe5 SUB ESP,0x1c */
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
    {   /* 0067ffe8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067ffe9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x44u));  /* 0067ffea MOV EBP,dword ptr [ESP + 0x44] */
    {   /* 0067ffee TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0067fff0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0067fff1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0067fff2 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x67fff4u; recomp_jump(c, 0x680014u); return; }  /* 0067fff4 JE 0x680014 */
    c->eip = 0x67fff4u; recomp_jump(c, 0x67fff6u); return;
}
__attribute__((noinline)) void fn_0067fff6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0067fff6 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0067fff9 MOV ECX,EBP */
    {   /* 0067fffb CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x680001u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x67fffbu; recomp_jump(c, 0x680001u); return;
}
bool unit_0067e4aa(X86* c, uint32_t va) {
    switch (va) {
    case 0x67e4aa: fn_0067e4aa(c); return true;
    case 0x67e4b1: fn_0067e4b1(c); return true;
    case 0x67e4ba: fn_0067e4ba(c); return true;
    case 0x67e4c3: fn_0067e4c3(c); return true;
    case 0x67e4cf: fn_0067e4cf(c); return true;
    case 0x67e4d1: fn_0067e4d1(c); return true;
    case 0x67e4dd: fn_0067e4dd(c); return true;
    case 0x67e4e6: fn_0067e4e6(c); return true;
    case 0x67e4f4: fn_0067e4f4(c); return true;
    case 0x67e500: fn_0067e500(c); return true;
    case 0x67e50a: fn_0067e50a(c); return true;
    case 0x67e514: fn_0067e514(c); return true;
    case 0x67e523: fn_0067e523(c); return true;
    case 0x67e52a: fn_0067e52a(c); return true;
    case 0x67e544: fn_0067e544(c); return true;
    case 0x67e552: fn_0067e552(c); return true;
    case 0x67e55c: fn_0067e55c(c); return true;
    case 0x67e57f: fn_0067e57f(c); return true;
    case 0x67e5a4: fn_0067e5a4(c); return true;
    case 0x67e5ce: fn_0067e5ce(c); return true;
    case 0x67e5d8: fn_0067e5d8(c); return true;
    case 0x67e5e0: fn_0067e5e0(c); return true;
    case 0x67e5ea: fn_0067e5ea(c); return true;
    case 0x67e608: fn_0067e608(c); return true;
    case 0x67e60c: fn_0067e60c(c); return true;
    case 0x67e616: fn_0067e616(c); return true;
    case 0x67e623: fn_0067e623(c); return true;
    case 0x67e666: fn_0067e666(c); return true;
    case 0x67e672: fn_0067e672(c); return true;
    case 0x67e67c: fn_0067e67c(c); return true;
    case 0x67e686: fn_0067e686(c); return true;
    case 0x67e690: fn_0067e690(c); return true;
    case 0x67e6a1: fn_0067e6a1(c); return true;
    case 0x67e6ab: fn_0067e6ab(c); return true;
    case 0x67e6af: fn_0067e6af(c); return true;
    case 0x67e6b6: fn_0067e6b6(c); return true;
    case 0x67e6be: fn_0067e6be(c); return true;
    case 0x67e6c6: fn_0067e6c6(c); return true;
    case 0x67e6e7: fn_0067e6e7(c); return true;
    case 0x67e6f7: fn_0067e6f7(c); return true;
    case 0x67e704: fn_0067e704(c); return true;
    case 0x67e710: fn_0067e710(c); return true;
    case 0x67e730: fn_0067e730(c); return true;
    case 0x67e73a: fn_0067e73a(c); return true;
    case 0x67e740: fn_0067e740(c); return true;
    case 0x67e755: fn_0067e755(c); return true;
    case 0x67e787: fn_0067e787(c); return true;
    case 0x67e78f: fn_0067e78f(c); return true;
    case 0x67e7ad: fn_0067e7ad(c); return true;
    case 0x67e7b1: fn_0067e7b1(c); return true;
    case 0x67e7bf: fn_0067e7bf(c); return true;
    case 0x67e7c9: fn_0067e7c9(c); return true;
    case 0x67e7ce: fn_0067e7ce(c); return true;
    case 0x67e7d5: fn_0067e7d5(c); return true;
    case 0x67e7dd: fn_0067e7dd(c); return true;
    case 0x67e7e1: fn_0067e7e1(c); return true;
    case 0x67e7e8: fn_0067e7e8(c); return true;
    case 0x67e7f7: fn_0067e7f7(c); return true;
    case 0x67e801: fn_0067e801(c); return true;
    case 0x67e80d: fn_0067e80d(c); return true;
    case 0x67e814: fn_0067e814(c); return true;
    case 0x67e825: fn_0067e825(c); return true;
    case 0x67e82f: fn_0067e82f(c); return true;
    case 0x67e836: fn_0067e836(c); return true;
    case 0x67e83b: fn_0067e83b(c); return true;
    case 0x67e83e: fn_0067e83e(c); return true;
    case 0x67e846: fn_0067e846(c); return true;
    case 0x67e854: fn_0067e854(c); return true;
    case 0x67e864: fn_0067e864(c); return true;
    case 0x67e892: fn_0067e892(c); return true;
    case 0x67e89b: fn_0067e89b(c); return true;
    case 0x67e8a5: fn_0067e8a5(c); return true;
    case 0x67e8ae: fn_0067e8ae(c); return true;
    case 0x67e8ba: fn_0067e8ba(c); return true;
    case 0x67e8c0: fn_0067e8c0(c); return true;
    case 0x67e8c3: fn_0067e8c3(c); return true;
    case 0x67e8cb: fn_0067e8cb(c); return true;
    case 0x67e8d6: fn_0067e8d6(c); return true;
    case 0x67e8dd: fn_0067e8dd(c); return true;
    case 0x67e8e1: fn_0067e8e1(c); return true;
    case 0x67e8ec: fn_0067e8ec(c); return true;
    case 0x67e8f3: fn_0067e8f3(c); return true;
    case 0x67e8f5: fn_0067e8f5(c); return true;
    case 0x67e8ff: fn_0067e8ff(c); return true;
    case 0x67e911: fn_0067e911(c); return true;
    case 0x67e915: fn_0067e915(c); return true;
    case 0x67e91d: fn_0067e91d(c); return true;
    case 0x67e926: fn_0067e926(c); return true;
    case 0x67e93c: fn_0067e93c(c); return true;
    case 0x67e955: fn_0067e955(c); return true;
    case 0x67e969: fn_0067e969(c); return true;
    case 0x67e976: fn_0067e976(c); return true;
    case 0x67e983: fn_0067e983(c); return true;
    case 0x67e987: fn_0067e987(c); return true;
    case 0x67e997: fn_0067e997(c); return true;
    case 0x67e99d: fn_0067e99d(c); return true;
    case 0x67e9a7: fn_0067e9a7(c); return true;
    case 0x67e9b9: fn_0067e9b9(c); return true;
    case 0x67e9c2: fn_0067e9c2(c); return true;
    case 0x67e9c9: fn_0067e9c9(c); return true;
    case 0x67e9cf: fn_0067e9cf(c); return true;
    case 0x67e9d2: fn_0067e9d2(c); return true;
    case 0x67e9dc: fn_0067e9dc(c); return true;
    case 0x67e9f0: fn_0067e9f0(c); return true;
    case 0x67ea1b: fn_0067ea1b(c); return true;
    case 0x67ea22: fn_0067ea22(c); return true;
    case 0x67ea2a: fn_0067ea2a(c); return true;
    case 0x67ea31: fn_0067ea31(c); return true;
    case 0x67ea3a: fn_0067ea3a(c); return true;
    case 0x67ea47: fn_0067ea47(c); return true;
    case 0x67ea56: fn_0067ea56(c); return true;
    case 0x67ea5d: fn_0067ea5d(c); return true;
    case 0x67ea63: fn_0067ea63(c); return true;
    case 0x67ea70: fn_0067ea70(c); return true;
    case 0x67ea81: fn_0067ea81(c); return true;
    case 0x67ea87: fn_0067ea87(c); return true;
    case 0x67ea91: fn_0067ea91(c); return true;
    case 0x67ea95: fn_0067ea95(c); return true;
    case 0x67eaa9: fn_0067eaa9(c); return true;
    case 0x67eab5: fn_0067eab5(c); return true;
    case 0x67ead3: fn_0067ead3(c); return true;
    case 0x67eadb: fn_0067eadb(c); return true;
    case 0x67eae9: fn_0067eae9(c); return true;
    case 0x67eaf0: fn_0067eaf0(c); return true;
    case 0x67eb05: fn_0067eb05(c); return true;
    case 0x67eb18: fn_0067eb18(c); return true;
    case 0x67eb21: fn_0067eb21(c); return true;
    case 0x67eb23: fn_0067eb23(c); return true;
    case 0x67eb25: fn_0067eb25(c); return true;
    case 0x67eb3c: fn_0067eb3c(c); return true;
    case 0x67eb40: fn_0067eb40(c); return true;
    case 0x67eb4a: fn_0067eb4a(c); return true;
    case 0x67eb4e: fn_0067eb4e(c); return true;
    case 0x67eb53: fn_0067eb53(c); return true;
    case 0x67eb55: fn_0067eb55(c); return true;
    case 0x67eb60: fn_0067eb60(c); return true;
    case 0x67eb67: fn_0067eb67(c); return true;
    case 0x67eb73: fn_0067eb73(c); return true;
    case 0x67eb77: fn_0067eb77(c); return true;
    case 0x67eb91: fn_0067eb91(c); return true;
    case 0x67eb9e: fn_0067eb9e(c); return true;
    case 0x67ebc0: fn_0067ebc0(c); return true;
    case 0x67ebd5: fn_0067ebd5(c); return true;
    case 0x67ebdc: fn_0067ebdc(c); return true;
    case 0x67ebe6: fn_0067ebe6(c); return true;
    case 0x67ebee: fn_0067ebee(c); return true;
    case 0x67ebf3: fn_0067ebf3(c); return true;
    case 0x67ebf7: fn_0067ebf7(c); return true;
    case 0x67ebff: fn_0067ebff(c); return true;
    case 0x67ec0b: fn_0067ec0b(c); return true;
    case 0x67ec15: fn_0067ec15(c); return true;
    case 0x67ec1f: fn_0067ec1f(c); return true;
    case 0x67ec28: fn_0067ec28(c); return true;
    case 0x67ec32: fn_0067ec32(c); return true;
    case 0x67ec38: fn_0067ec38(c); return true;
    case 0x67ec3f: fn_0067ec3f(c); return true;
    case 0x67ec46: fn_0067ec46(c); return true;
    case 0x67ec50: fn_0067ec50(c); return true;
    case 0x67ec56: fn_0067ec56(c); return true;
    case 0x67ec5b: fn_0067ec5b(c); return true;
    case 0x67ec5f: fn_0067ec5f(c); return true;
    case 0x67ec69: fn_0067ec69(c); return true;
    case 0x67ec6f: fn_0067ec6f(c); return true;
    case 0x67ec76: fn_0067ec76(c); return true;
    case 0x67ec7d: fn_0067ec7d(c); return true;
    case 0x67ec84: fn_0067ec84(c); return true;
    case 0x67ec89: fn_0067ec89(c); return true;
    case 0x67ec91: fn_0067ec91(c); return true;
    case 0x67ec98: fn_0067ec98(c); return true;
    case 0x67ecad: fn_0067ecad(c); return true;
    case 0x67ecb8: fn_0067ecb8(c); return true;
    case 0x67ecc4: fn_0067ecc4(c); return true;
    case 0x67ecdf: fn_0067ecdf(c); return true;
    case 0x67ece6: fn_0067ece6(c); return true;
    case 0x67eceb: fn_0067eceb(c); return true;
    case 0x67ecee: fn_0067ecee(c); return true;
    case 0x67ecf6: fn_0067ecf6(c); return true;
    case 0x67ecf7: fn_0067ecf7(c); return true;
    case 0x67ed00: fn_0067ed00(c); return true;
    case 0x67ed05: fn_0067ed05(c); return true;
    case 0x67ed07: fn_0067ed07(c); return true;
    case 0x67ed09: fn_0067ed09(c); return true;
    case 0x67ed11: fn_0067ed11(c); return true;
    case 0x67ed23: fn_0067ed23(c); return true;
    case 0x67ed30: fn_0067ed30(c); return true;
    case 0x67ed38: fn_0067ed38(c); return true;
    case 0x67ed3f: fn_0067ed3f(c); return true;
    case 0x67ed45: fn_0067ed45(c); return true;
    case 0x67ed48: fn_0067ed48(c); return true;
    case 0x67ed50: fn_0067ed50(c); return true;
    case 0x67ed81: fn_0067ed81(c); return true;
    case 0x67ed88: fn_0067ed88(c); return true;
    case 0x67ed90: fn_0067ed90(c); return true;
    case 0x67ed97: fn_0067ed97(c); return true;
    case 0x67eda0: fn_0067eda0(c); return true;
    case 0x67edaa: fn_0067edaa(c); return true;
    case 0x67edb1: fn_0067edb1(c); return true;
    case 0x67edb5: fn_0067edb5(c); return true;
    case 0x67edbd: fn_0067edbd(c); return true;
    case 0x67edc1: fn_0067edc1(c); return true;
    case 0x67edc9: fn_0067edc9(c); return true;
    case 0x67edcb: fn_0067edcb(c); return true;
    case 0x67edd7: fn_0067edd7(c); return true;
    case 0x67ede2: fn_0067ede2(c); return true;
    case 0x67edfe: fn_0067edfe(c); return true;
    case 0x67ee0f: fn_0067ee0f(c); return true;
    case 0x67ee4a: fn_0067ee4a(c); return true;
    case 0x67ee5d: fn_0067ee5d(c); return true;
    case 0x67ee6b: fn_0067ee6b(c); return true;
    case 0x67ee6d: fn_0067ee6d(c); return true;
    case 0x67ee6f: fn_0067ee6f(c); return true;
    case 0x67ee81: fn_0067ee81(c); return true;
    case 0x67ee94: fn_0067ee94(c); return true;
    case 0x67ee9c: fn_0067ee9c(c); return true;
    case 0x67eea3: fn_0067eea3(c); return true;
    case 0x67eea8: fn_0067eea8(c); return true;
    case 0x67eeae: fn_0067eeae(c); return true;
    case 0x67eeb8: fn_0067eeb8(c); return true;
    case 0x67eebc: fn_0067eebc(c); return true;
    case 0x67eec8: fn_0067eec8(c); return true;
    case 0x67eedb: fn_0067eedb(c); return true;
    case 0x67eee1: fn_0067eee1(c); return true;
    case 0x67eee6: fn_0067eee6(c); return true;
    case 0x67eef5: fn_0067eef5(c); return true;
    case 0x67eef9: fn_0067eef9(c); return true;
    case 0x67eeff: fn_0067eeff(c); return true;
    case 0x67ef05: fn_0067ef05(c); return true;
    case 0x67ef0c: fn_0067ef0c(c); return true;
    case 0x67ef13: fn_0067ef13(c); return true;
    case 0x67ef1d: fn_0067ef1d(c); return true;
    case 0x67ef30: fn_0067ef30(c); return true;
    case 0x67ef3b: fn_0067ef3b(c); return true;
    case 0x67ef57: fn_0067ef57(c); return true;
    case 0x67ef81: fn_0067ef81(c); return true;
    case 0x67efa5: fn_0067efa5(c); return true;
    case 0x67efc9: fn_0067efc9(c); return true;
    case 0x67efd4: fn_0067efd4(c); return true;
    case 0x67efe1: fn_0067efe1(c); return true;
    case 0x67eff5: fn_0067eff5(c); return true;
    case 0x67eff9: fn_0067eff9(c); return true;
    case 0x67f001: fn_0067f001(c); return true;
    case 0x67f005: fn_0067f005(c); return true;
    case 0x67f00a: fn_0067f00a(c); return true;
    case 0x67f018: fn_0067f018(c); return true;
    case 0x67f022: fn_0067f022(c); return true;
    case 0x67f029: fn_0067f029(c); return true;
    case 0x67f02e: fn_0067f02e(c); return true;
    case 0x67f030: fn_0067f030(c); return true;
    case 0x67f032: fn_0067f032(c); return true;
    case 0x67f039: fn_0067f039(c); return true;
    case 0x67f045: fn_0067f045(c); return true;
    case 0x67f04d: fn_0067f04d(c); return true;
    case 0x67f055: fn_0067f055(c); return true;
    case 0x67f05f: fn_0067f05f(c); return true;
    case 0x67f06d: fn_0067f06d(c); return true;
    case 0x67f074: fn_0067f074(c); return true;
    case 0x67f076: fn_0067f076(c); return true;
    case 0x67f078: fn_0067f078(c); return true;
    case 0x67f080: fn_0067f080(c); return true;
    case 0x67f08a: fn_0067f08a(c); return true;
    case 0x67f092: fn_0067f092(c); return true;
    case 0x67f096: fn_0067f096(c); return true;
    case 0x67f09d: fn_0067f09d(c); return true;
    case 0x67f0a9: fn_0067f0a9(c); return true;
    case 0x67f0b3: fn_0067f0b3(c); return true;
    case 0x67f0c3: fn_0067f0c3(c); return true;
    case 0x67f0c6: fn_0067f0c6(c); return true;
    case 0x67f0d0: fn_0067f0d0(c); return true;
    case 0x67f0ec: fn_0067f0ec(c); return true;
    case 0x67f0f0: fn_0067f0f0(c); return true;
    case 0x67f0fe: fn_0067f0fe(c); return true;
    case 0x67f101: fn_0067f101(c); return true;
    case 0x67f10f: fn_0067f10f(c); return true;
    case 0x67f113: fn_0067f113(c); return true;
    case 0x67f11f: fn_0067f11f(c); return true;
    case 0x67f12b: fn_0067f12b(c); return true;
    case 0x67f148: fn_0067f148(c); return true;
    case 0x67f160: fn_0067f160(c); return true;
    case 0x67f184: fn_0067f184(c); return true;
    case 0x67f18e: fn_0067f18e(c); return true;
    case 0x67f19a: fn_0067f19a(c); return true;
    case 0x67f1a2: fn_0067f1a2(c); return true;
    case 0x67f1a9: fn_0067f1a9(c); return true;
    case 0x67f1b5: fn_0067f1b5(c); return true;
    case 0x67f1c7: fn_0067f1c7(c); return true;
    case 0x67f1ef: fn_0067f1ef(c); return true;
    case 0x67f200: fn_0067f200(c); return true;
    case 0x67f229: fn_0067f229(c); return true;
    case 0x67f23c: fn_0067f23c(c); return true;
    case 0x67f243: fn_0067f243(c); return true;
    case 0x67f245: fn_0067f245(c); return true;
    case 0x67f247: fn_0067f247(c); return true;
    case 0x67f25e: fn_0067f25e(c); return true;
    case 0x67f268: fn_0067f268(c); return true;
    case 0x67f27b: fn_0067f27b(c); return true;
    case 0x67f282: fn_0067f282(c); return true;
    case 0x67f284: fn_0067f284(c); return true;
    case 0x67f286: fn_0067f286(c); return true;
    case 0x67f299: fn_0067f299(c); return true;
    case 0x67f2a3: fn_0067f2a3(c); return true;
    case 0x67f2b6: fn_0067f2b6(c); return true;
    case 0x67f2bd: fn_0067f2bd(c); return true;
    case 0x67f2bf: fn_0067f2bf(c); return true;
    case 0x67f2c1: fn_0067f2c1(c); return true;
    case 0x67f2d4: fn_0067f2d4(c); return true;
    case 0x67f2f8: fn_0067f2f8(c); return true;
    case 0x67f305: fn_0067f305(c); return true;
    case 0x67f30f: fn_0067f30f(c); return true;
    case 0x67f322: fn_0067f322(c); return true;
    case 0x67f329: fn_0067f329(c); return true;
    case 0x67f32b: fn_0067f32b(c); return true;
    case 0x67f32d: fn_0067f32d(c); return true;
    case 0x67f3b0: fn_0067f3b0(c); return true;
    case 0x67f3c1: fn_0067f3c1(c); return true;
    case 0x67f3c8: fn_0067f3c8(c); return true;
    case 0x67f3c9: fn_0067f3c9(c); return true;
    case 0x67f3e0: fn_0067f3e0(c); return true;
    case 0x67f44a: fn_0067f44a(c); return true;
    case 0x67f494: fn_0067f494(c); return true;
    case 0x67f49a: fn_0067f49a(c); return true;
    case 0x67f49c: fn_0067f49c(c); return true;
    case 0x67f4a1: fn_0067f4a1(c); return true;
    case 0x67f4a8: fn_0067f4a8(c); return true;
    case 0x67f4af: fn_0067f4af(c); return true;
    case 0x67f4da: fn_0067f4da(c); return true;
    case 0x67f4de: fn_0067f4de(c); return true;
    case 0x67f4e5: fn_0067f4e5(c); return true;
    case 0x67f4f1: fn_0067f4f1(c); return true;
    case 0x67f4f9: fn_0067f4f9(c); return true;
    case 0x67f500: fn_0067f500(c); return true;
    case 0x67f50d: fn_0067f50d(c); return true;
    case 0x67f51a: fn_0067f51a(c); return true;
    case 0x67f521: fn_0067f521(c); return true;
    case 0x67f527: fn_0067f527(c); return true;
    case 0x67f534: fn_0067f534(c); return true;
    case 0x67f545: fn_0067f545(c); return true;
    case 0x67f54d: fn_0067f54d(c); return true;
    case 0x67f554: fn_0067f554(c); return true;
    case 0x67f55c: fn_0067f55c(c); return true;
    case 0x67f562: fn_0067f562(c); return true;
    case 0x67f569: fn_0067f569(c); return true;
    case 0x67f570: fn_0067f570(c); return true;
    case 0x67f575: fn_0067f575(c); return true;
    case 0x67f577: fn_0067f577(c); return true;
    case 0x67f579: fn_0067f579(c); return true;
    case 0x67f581: fn_0067f581(c); return true;
    case 0x67f593: fn_0067f593(c); return true;
    case 0x67f59f: fn_0067f59f(c); return true;
    case 0x67f5c0: fn_0067f5c0(c); return true;
    case 0x67f5cd: fn_0067f5cd(c); return true;
    case 0x67f5e1: fn_0067f5e1(c); return true;
    case 0x67f5e4: fn_0067f5e4(c); return true;
    case 0x67f5f2: fn_0067f5f2(c); return true;
    case 0x67f5fc: fn_0067f5fc(c); return true;
    case 0x67f601: fn_0067f601(c); return true;
    case 0x67f604: fn_0067f604(c); return true;
    case 0x67f610: fn_0067f610(c); return true;
    case 0x67f61f: fn_0067f61f(c); return true;
    case 0x67f630: fn_0067f630(c); return true;
    case 0x67f644: fn_0067f644(c); return true;
    case 0x67f651: fn_0067f651(c); return true;
    case 0x67f658: fn_0067f658(c); return true;
    case 0x67f65f: fn_0067f65f(c); return true;
    case 0x67f66a: fn_0067f66a(c); return true;
    case 0x67f66c: fn_0067f66c(c); return true;
    case 0x67f67b: fn_0067f67b(c); return true;
    case 0x67f685: fn_0067f685(c); return true;
    case 0x67f696: fn_0067f696(c); return true;
    case 0x67f6a3: fn_0067f6a3(c); return true;
    case 0x67f6b2: fn_0067f6b2(c); return true;
    case 0x67f6c0: fn_0067f6c0(c); return true;
    case 0x67f6f6: fn_0067f6f6(c); return true;
    case 0x67f704: fn_0067f704(c); return true;
    case 0x67f71c: fn_0067f71c(c); return true;
    case 0x67f726: fn_0067f726(c); return true;
    case 0x67f736: fn_0067f736(c); return true;
    case 0x67f75a: fn_0067f75a(c); return true;
    case 0x67f76f: fn_0067f76f(c); return true;
    case 0x67f77f: fn_0067f77f(c); return true;
    case 0x67f790: fn_0067f790(c); return true;
    case 0x67f7b5: fn_0067f7b5(c); return true;
    case 0x67f814: fn_0067f814(c); return true;
    case 0x67f81a: fn_0067f81a(c); return true;
    case 0x67f81e: fn_0067f81e(c); return true;
    case 0x67f822: fn_0067f822(c); return true;
    case 0x67f82a: fn_0067f82a(c); return true;
    case 0x67f82d: fn_0067f82d(c); return true;
    case 0x67f837: fn_0067f837(c); return true;
    case 0x67f83d: fn_0067f83d(c); return true;
    case 0x67f841: fn_0067f841(c); return true;
    case 0x67f845: fn_0067f845(c); return true;
    case 0x67f84d: fn_0067f84d(c); return true;
    case 0x67f853: fn_0067f853(c); return true;
    case 0x67f85d: fn_0067f85d(c); return true;
    case 0x67f863: fn_0067f863(c); return true;
    case 0x67f867: fn_0067f867(c); return true;
    case 0x67f86b: fn_0067f86b(c); return true;
    case 0x67f873: fn_0067f873(c); return true;
    case 0x67f879: fn_0067f879(c); return true;
    case 0x67f883: fn_0067f883(c); return true;
    case 0x67f889: fn_0067f889(c); return true;
    case 0x67f88d: fn_0067f88d(c); return true;
    case 0x67f891: fn_0067f891(c); return true;
    case 0x67f899: fn_0067f899(c); return true;
    case 0x67f89f: fn_0067f89f(c); return true;
    case 0x67f8c0: fn_0067f8c0(c); return true;
    case 0x67f8d0: fn_0067f8d0(c); return true;
    case 0x67f904: fn_0067f904(c); return true;
    case 0x67f90a: fn_0067f90a(c); return true;
    case 0x67f90e: fn_0067f90e(c); return true;
    case 0x67f912: fn_0067f912(c); return true;
    case 0x67f91a: fn_0067f91a(c); return true;
    case 0x67f926: fn_0067f926(c); return true;
    case 0x67f92c: fn_0067f92c(c); return true;
    case 0x67f930: fn_0067f930(c); return true;
    case 0x67f934: fn_0067f934(c); return true;
    case 0x67f93c: fn_0067f93c(c); return true;
    case 0x67f948: fn_0067f948(c); return true;
    case 0x67f94e: fn_0067f94e(c); return true;
    case 0x67f952: fn_0067f952(c); return true;
    case 0x67f956: fn_0067f956(c); return true;
    case 0x67f95e: fn_0067f95e(c); return true;
    case 0x67f96c: fn_0067f96c(c); return true;
    case 0x67f972: fn_0067f972(c); return true;
    case 0x67f976: fn_0067f976(c); return true;
    case 0x67f97a: fn_0067f97a(c); return true;
    case 0x67f982: fn_0067f982(c); return true;
    case 0x67f9a0: fn_0067f9a0(c); return true;
    case 0x67f9c6: fn_0067f9c6(c); return true;
    case 0x67f9d7: fn_0067f9d7(c); return true;
    case 0x67f9df: fn_0067f9df(c); return true;
    case 0x67f9e1: fn_0067f9e1(c); return true;
    case 0x67f9f4: fn_0067f9f4(c); return true;
    case 0x67f9f8: fn_0067f9f8(c); return true;
    case 0x67fa02: fn_0067fa02(c); return true;
    case 0x67fa06: fn_0067fa06(c); return true;
    case 0x67fa0a: fn_0067fa0a(c); return true;
    case 0x67fa12: fn_0067fa12(c); return true;
    case 0x67fa1c: fn_0067fa1c(c); return true;
    case 0x67fa26: fn_0067fa26(c); return true;
    case 0x67fa37: fn_0067fa37(c); return true;
    case 0x67fa57: fn_0067fa57(c); return true;
    case 0x67fa6a: fn_0067fa6a(c); return true;
    case 0x67fa73: fn_0067fa73(c); return true;
    case 0x67fa77: fn_0067fa77(c); return true;
    case 0x67fa79: fn_0067fa79(c); return true;
    case 0x67fa8b: fn_0067fa8b(c); return true;
    case 0x67fa8f: fn_0067fa8f(c); return true;
    case 0x67fa99: fn_0067fa99(c); return true;
    case 0x67fa9d: fn_0067fa9d(c); return true;
    case 0x67faa1: fn_0067faa1(c); return true;
    case 0x67faa9: fn_0067faa9(c); return true;
    case 0x67fab3: fn_0067fab3(c); return true;
    case 0x67fabd: fn_0067fabd(c); return true;
    case 0x67face: fn_0067face(c); return true;
    case 0x67faf4: fn_0067faf4(c); return true;
    case 0x67fafa: fn_0067fafa(c); return true;
    case 0x67fb01: fn_0067fb01(c); return true;
    case 0x67fb14: fn_0067fb14(c); return true;
    case 0x67fb1b: fn_0067fb1b(c); return true;
    case 0x67fb1d: fn_0067fb1d(c); return true;
    case 0x67fb1f: fn_0067fb1f(c); return true;
    case 0x67fb3a: fn_0067fb3a(c); return true;
    case 0x67fb45: fn_0067fb45(c); return true;
    case 0x67fb4f: fn_0067fb4f(c); return true;
    case 0x67fb53: fn_0067fb53(c); return true;
    case 0x67fb57: fn_0067fb57(c); return true;
    case 0x67fb5f: fn_0067fb5f(c); return true;
    case 0x67fb66: fn_0067fb66(c); return true;
    case 0x67fb7f: fn_0067fb7f(c); return true;
    case 0x67fba4: fn_0067fba4(c); return true;
    case 0x67fbb0: fn_0067fbb0(c); return true;
    case 0x67fbb4: fn_0067fbb4(c); return true;
    case 0x67fbbe: fn_0067fbbe(c); return true;
    case 0x67fbc2: fn_0067fbc2(c); return true;
    case 0x67fbc6: fn_0067fbc6(c); return true;
    case 0x67fbce: fn_0067fbce(c); return true;
    case 0x67fbd5: fn_0067fbd5(c); return true;
    case 0x67fbdf: fn_0067fbdf(c); return true;
    case 0x67fbeb: fn_0067fbeb(c); return true;
    case 0x67fd10: fn_0067fd10(c); return true;
    case 0x67fd30: fn_0067fd30(c); return true;
    case 0x67fd45: fn_0067fd45(c); return true;
    case 0x67fd5d: fn_0067fd5d(c); return true;
    case 0x67fdbb: fn_0067fdbb(c); return true;
    case 0x67fdc0: fn_0067fdc0(c); return true;
    case 0x67fdfd: fn_0067fdfd(c); return true;
    case 0x67fe2c: fn_0067fe2c(c); return true;
    case 0x67fe50: fn_0067fe50(c); return true;
    case 0x67fe65: fn_0067fe65(c); return true;
    case 0x67fe6a: fn_0067fe6a(c); return true;
    case 0x67fe70: fn_0067fe70(c); return true;
    case 0x67fe7a: fn_0067fe7a(c); return true;
    case 0x67fe82: fn_0067fe82(c); return true;
    case 0x67fe86: fn_0067fe86(c); return true;
    case 0x67fe8d: fn_0067fe8d(c); return true;
    case 0x67fe9b: fn_0067fe9b(c); return true;
    case 0x67fea3: fn_0067fea3(c); return true;
    case 0x67feb1: fn_0067feb1(c); return true;
    case 0x67fec1: fn_0067fec1(c); return true;
    case 0x67feca: fn_0067feca(c); return true;
    case 0x67fed3: fn_0067fed3(c); return true;
    case 0x67fef3: fn_0067fef3(c); return true;
    case 0x67ff07: fn_0067ff07(c); return true;
    case 0x67ff32: fn_0067ff32(c); return true;
    case 0x67ff41: fn_0067ff41(c); return true;
    case 0x67ff84: fn_0067ff84(c); return true;
    case 0x67ff9b: fn_0067ff9b(c); return true;
    case 0x67ffaa: fn_0067ffaa(c); return true;
    case 0x67ffb3: fn_0067ffb3(c); return true;
    case 0x67ffbc: fn_0067ffbc(c); return true;
    case 0x67ffc3: fn_0067ffc3(c); return true;
    case 0x67ffd0: fn_0067ffd0(c); return true;
    case 0x67fff6: fn_0067fff6(c); return true;
    default: return false;
    }
}
