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
__attribute__((noinline)) void fn_005af581(X86 *RECOMP_CTX c) {
    {   /* 005af581 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af583u; recomp_jump(c, 0x5af597u); return; }  /* 005af583 JNE 0x5af597 */
    c->eip = 0x5af583u; recomp_jump(c, 0x5af585u); return;
}
__attribute__((noinline)) void fn_005af585(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x2cu));  /* 005af585 MOV ECX,dword ptr [EBX + 0x2c] */
    {   /* 005af588 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af58d PUSH 0xfc9 */
        uint32_t v_ = 0xfc9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af592 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af597u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5af592u; recomp_jump(c, 0x5af597u); return;
}
__attribute__((noinline)) void fn_005af597(X86 *RECOMP_CTX c) {
    {   /* 005af597 CALL 0x56c3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af59cu);
        recomp_call(c, 0x56c3e0u);
    }
    c->eip = 0x5af597u; recomp_jump(c, 0x5af59cu); return;
}
__attribute__((noinline)) void fn_005af59c(X86 *RECOMP_CTX c) {
    {   /* 005af59c CMP EAX,0x40e */
        uint32_t a_ = c->r[0], b_ = 0x40eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af5a1u; recomp_jump(c, 0x5af5b5u); return; }  /* 005af5a1 JNE 0x5af5b5 */
    c->eip = 0x5af5a1u; recomp_jump(c, 0x5af5a3u); return;
}
__attribute__((noinline)) void fn_005af5a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 005af5a3 MOV ECX,dword ptr [EBX + 0x30] */
    {   /* 005af5a6 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af5ab PUSH 0xfc9 */
        uint32_t v_ = 0xfc9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af5b0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af5b5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5af5b0u; recomp_jump(c, 0x5af5b5u); return;
}
__attribute__((noinline)) void fn_005af5b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005af5b5 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005af5bb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af5bdu; recomp_jump(c, 0x5af5cdu); return; }  /* 005af5bd JE 0x5af5cd */
    c->eip = 0x5af5bdu; recomp_jump(c, 0x5af5bfu); return;
}
__attribute__((noinline)) void fn_005af5bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005af5bf MOV EDX,dword ptr [ECX] */
    {   /* 005af5c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af5c3 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af5c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af5c3u; recomp_jump(c, 0x5af5c9u); return;
}
__attribute__((noinline)) void fn_005af5c9(X86 *RECOMP_CTX c) {
    {   /* 005af5c9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af5cbu; recomp_jump(c, 0x5af5dfu); return; }  /* 005af5cb JE 0x5af5df */
    c->eip = 0x5af5cbu; recomp_jump(c, 0x5af5cdu); return;
}
__attribute__((noinline)) void fn_005af5cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 005af5cd MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 005af5d0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af5d5 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af5da CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af5dfu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5af5dau; recomp_jump(c, 0x5af5dfu); return;
}
__attribute__((noinline)) void fn_005af5df(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae32a5u)) & 0xffu);  /* 005af5df MOV AL,byte ptr [0xae32a5] */
    {   /* 005af5e4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af5e6u; recomp_jump(c, 0x5af5edu); return; }  /* 005af5e6 JE 0x5af5ed */
    c->eip = 0x5af5e6u; recomp_jump(c, 0x5af5e8u); return;
}
__attribute__((noinline)) void fn_005af5e8(X86 *RECOMP_CTX c) {
    {   /* 005af5e8 CALL 0x5b21b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af5edu);
        recomp_call(c, 0x5b21b0u);
    }
    c->eip = 0x5af5e8u; recomp_jump(c, 0x5af5edu); return;
}
__attribute__((noinline)) void fn_005af5ed(X86 *RECOMP_CTX c) {
    {   /* 005af5ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af5ef MOV ECX,ESI */
    {   /* 005af5f1 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af5f6u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5af5f1u; recomp_jump(c, 0x5af5f6u); return;
}
__attribute__((noinline)) void fn_005af5f6(X86 *RECOMP_CTX c) {
    {   /* 005af5f6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005af5f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005af5f8 MOV AL,0x1 */
    {   /* 005af5fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005af5fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af5fc RET */
}
__attribute__((noinline)) void fn_005af5fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005af5fd MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005af600 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af602u; recomp_jump(c, 0x5af60cu); return; }  /* 005af602 JE 0x5af60c */
    c->eip = 0x5af602u; recomp_jump(c, 0x5af604u); return;
}
__attribute__((noinline)) void fn_005af604(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005af604 MOV EAX,dword ptr [ESI] */
    {   /* 005af606 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af608 MOV ECX,ESI */
    {   /* 005af60a CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5af60cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af60au; recomp_jump(c, 0x5af60cu); return;
}
__attribute__((noinline)) void fn_005af60c(X86 *RECOMP_CTX c) {
    {   /* 005af60c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005af60d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005af60f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005af610 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af611 RET */
}
__attribute__((noinline)) void fn_005af620(X86 *RECOMP_CTX c) {
    {   /* 005af620 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af621 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005af626 MOV ESI,ECX */
    {   /* 005af628 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af62du);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af628u; recomp_jump(c, 0x5af62du); return;
}
__attribute__((noinline)) void fn_005af62d(X86 *RECOMP_CTX c) {
    {   /* 005af62d ADD ESP,0x4 */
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
    {   /* 005af630 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af632u; recomp_jump(c, 0x5af73fu); return; }  /* 005af632 JE 0x5af73f */
    c->eip = 0x5af632u; recomp_jump(c, 0x5af638u); return;
}
__attribute__((noinline)) void fn_005af638(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af638 MOV ECX,EAX */
    {   /* 005af63a CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af63fu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af63au; recomp_jump(c, 0x5af63fu); return;
}
__attribute__((noinline)) void fn_005af63f(X86 *RECOMP_CTX c) {
    {   /* 005af63f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af641u; recomp_jump(c, 0x5af73fu); return; }  /* 005af641 JE 0x5af73f */
    c->eip = 0x5af641u; recomp_jump(c, 0x5af647u); return;
}
__attribute__((noinline)) void fn_005af647(X86 *RECOMP_CTX c) {
    {   /* 005af647 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af649 PUSH 0xabe8ac */
        uint32_t v_ = 0xabe8acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af64e PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af653 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af655 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af656 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5af65bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5af656u; recomp_jump(c, 0x5af65bu); return;
}
__attribute__((noinline)) void fn_005af65b(X86 *RECOMP_CTX c) {
    {   /* 005af65b ADD ESP,0x14 */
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
    {   /* 005af65e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af660u; recomp_jump(c, 0x5af73fu); return; }  /* 005af660 JE 0x5af73f */
    c->eip = 0x5af660u; recomp_jump(c, 0x5af666u); return;
}
__attribute__((noinline)) void fn_005af666(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af666 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 005af66a CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5af66du; recomp_jump(c, 0x5af698u); return; }  /* 005af66d JNE 0x5af698 */
    c->eip = 0x5af66du; recomp_jump(c, 0x5af66fu); return;
}
__attribute__((noinline)) void fn_005af66f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005af66f MOV ECX,dword ptr [0xad51d4] */
    {   /* 005af675 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af677u; recomp_jump(c, 0x5af73fu); return; }  /* 005af677 JE 0x5af73f */
    c->eip = 0x5af677u; recomp_jump(c, 0x5af67du); return;
}
__attribute__((noinline)) void fn_005af67d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005af67d MOV EAX,dword ptr [ECX] */
    {   /* 005af67f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af681 CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af687u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af681u; recomp_jump(c, 0x5af687u); return;
}
__attribute__((noinline)) void fn_005af687(X86 *RECOMP_CTX c) {
    {   /* 005af687 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af689u; recomp_jump(c, 0x5af73fu); return; }  /* 005af689 JNE 0x5af73f */
    c->eip = 0x5af689u; recomp_jump(c, 0x5af68fu); return;
}
__attribute__((noinline)) void fn_005af68f(X86 *RECOMP_CTX c) {
    {   /* 005af68f CALL 0x5af110 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af694u);
        recomp_call(c, 0x5af110u);
    }
    c->eip = 0x5af68fu; recomp_jump(c, 0x5af694u); return;
}
__attribute__((noinline)) void fn_005af694(X86 *RECOMP_CTX c) {
    {   /* 005af694 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af695 RET 0x8 */
}
__attribute__((noinline)) void fn_005af698(X86 *RECOMP_CTX c) {
    {   /* 005af698 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af69bu; recomp_jump(c, 0x5af6beu); return; }  /* 005af69b JNE 0x5af6be */
    c->eip = 0x5af69bu; recomp_jump(c, 0x5af69du); return;
}
__attribute__((noinline)) void fn_005af69d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005af69d MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 005af6a1 MOV EDX,dword ptr [ESI] */
    {   /* 005af6a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af6a4 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af6a6 MOV ECX,ESI */
    {   /* 005af6a8 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af6abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af6a8u; recomp_jump(c, 0x5af6abu); return;
}
__attribute__((noinline)) void fn_005af6ab(X86 *RECOMP_CTX c) {
    {   /* 005af6ab CALL 0x5af380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af6b0u);
        recomp_call(c, 0x5af380u);
    }
    c->eip = 0x5af6abu; recomp_jump(c, 0x5af6b0u); return;
}
__attribute__((noinline)) void fn_005af6b0(X86 *RECOMP_CTX c) {
    {   /* 005af6b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af6b2 CALL 0x5a0bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af6b7u);
        recomp_call(c, 0x5a0bb0u);
    }
    c->eip = 0x5af6b2u; recomp_jump(c, 0x5af6b7u); return;
}
__attribute__((noinline)) void fn_005af6b7(X86 *RECOMP_CTX c) {
    {   /* 005af6b7 ADD ESP,0x4 */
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
    {   /* 005af6ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af6bb RET 0x8 */
}
__attribute__((noinline)) void fn_005af6be(X86 *RECOMP_CTX c) {
    {   /* 005af6be CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af6c1u; recomp_jump(c, 0x5af6dfu); return; }  /* 005af6c1 JNE 0x5af6df */
    c->eip = 0x5af6c1u; recomp_jump(c, 0x5af6c3u); return;
}
__attribute__((noinline)) void fn_005af6c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005af6c3 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 005af6c7 MOV EDX,dword ptr [ESI] */
    {   /* 005af6c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af6ca PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af6cc MOV ECX,ESI */
    {   /* 005af6ce CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af6d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af6ceu; recomp_jump(c, 0x5af6d1u); return;
}
__attribute__((noinline)) void fn_005af6d1(X86 *RECOMP_CTX c) {
    {   /* 005af6d1 CALL 0x5af380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af6d6u);
        recomp_call(c, 0x5af380u);
    }
    c->eip = 0x5af6d1u; recomp_jump(c, 0x5af6d6u); return;
}
__attribute__((noinline)) void fn_005af6d6(X86 *RECOMP_CTX c) {
    {   /* 005af6d6 CALL 0x5c4500 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af6dbu);
        recomp_call(c, 0x5c4500u);
    }
    c->eip = 0x5af6d6u; recomp_jump(c, 0x5af6dbu); return;
}
__attribute__((noinline)) void fn_005af6db(X86 *RECOMP_CTX c) {
    {   /* 005af6db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af6dc RET 0x8 */
}
__attribute__((noinline)) void fn_005af6df(X86 *RECOMP_CTX c) {
    {   /* 005af6df CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5af6e2u; recomp_jump(c, 0x5af700u); return; }  /* 005af6e2 JNE 0x5af700 */
    c->eip = 0x5af6e2u; recomp_jump(c, 0x5af6e4u); return;
}
__attribute__((noinline)) void fn_005af6e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005af6e4 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 005af6e8 MOV EDX,dword ptr [ESI] */
    {   /* 005af6ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af6eb PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af6ed MOV ECX,ESI */
    {   /* 005af6ef CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af6f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af6efu; recomp_jump(c, 0x5af6f2u); return;
}
__attribute__((noinline)) void fn_005af6f2(X86 *RECOMP_CTX c) {
    {   /* 005af6f2 CALL 0x5af380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af6f7u);
        recomp_call(c, 0x5af380u);
    }
    c->eip = 0x5af6f2u; recomp_jump(c, 0x5af6f7u); return;
}
__attribute__((noinline)) void fn_005af6f7(X86 *RECOMP_CTX c) {
    {   /* 005af6f7 CALL 0x5aee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af6fcu);
        recomp_call(c, 0x5aee00u);
    }
    c->eip = 0x5af6f7u; recomp_jump(c, 0x5af6fcu); return;
}
__attribute__((noinline)) void fn_005af6fc(X86 *RECOMP_CTX c) {
    {   /* 005af6fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af6fd RET 0x8 */
}
__attribute__((noinline)) void fn_005af700(X86 *RECOMP_CTX c) {
    {   /* 005af700 CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af703u; recomp_jump(c, 0x5af73fu); return; }  /* 005af703 JNE 0x5af73f */
    c->eip = 0x5af703u; recomp_jump(c, 0x5af705u); return;
}
__attribute__((noinline)) void fn_005af705(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf518u);  /* 005af705 MOV ECX,dword ptr [0xadf518] */
    c->r[2] = rd32(0xadec20u);  /* 005af70b MOV EDX,dword ptr [0xadec20] */
    c->r[0] = rd32(0xadea70u);  /* 005af711 MOV EAX,dword ptr [0xadea70] */
    {   /* 005af716 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af718 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadf230u);  /* 005af719 MOV ECX,dword ptr [0xadf230] */
    {   /* 005af71f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af720 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af721 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af723 PUSH 0x5af290 */
        uint32_t v_ = 0x5af290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af728 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af729 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af72eu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5af729u; recomp_jump(c, 0x5af72eu); return;
}
__attribute__((noinline)) void fn_005af72e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005af72e MOV EAX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32(c->r[6]);  /* 005af732 MOV EDX,dword ptr [ESI] */
    {   /* 005af734 ADD ESP,0x1c */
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
    {   /* 005af737 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af738 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af73a MOV ECX,ESI */
    {   /* 005af73c CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af73fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af73cu; recomp_jump(c, 0x5af73fu); return;
}
__attribute__((noinline)) void fn_005af73f(X86 *RECOMP_CTX c) {
    {   /* 005af73f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af740 RET 0x8 */
}
__attribute__((noinline)) void fn_005af750(X86 *RECOMP_CTX c) {
    {   /* 005af750 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005af751 MOV ESI,ECX */
    {   /* 005af753 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af758u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5af753u; recomp_jump(c, 0x5af758u); return;
}
__attribute__((noinline)) void fn_005af758(X86 *RECOMP_CTX c) {
    {   /* 005af758 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[0]));  /* 005af75a MOV dword ptr [ESI + 0x90],EAX */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[0]));  /* 005af760 MOV dword ptr [ESI + 0x98],EAX */
    wr32((c->r[6] + 0x9cu), (uint32_t)(c->r[0]));  /* 005af766 MOV dword ptr [ESI + 0x9c],EAX */
    wr32((c->r[6] + 0xa0u), (uint32_t)(c->r[0]));  /* 005af76c MOV dword ptr [ESI + 0xa0],EAX */
    wr32((c->r[6] + 0xa4u), (uint32_t)(c->r[0]));  /* 005af772 MOV dword ptr [ESI + 0xa4],EAX */
    wr32((c->r[6] + 0xa8u), (uint32_t)(c->r[0]));  /* 005af778 MOV dword ptr [ESI + 0xa8],EAX */
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[0]));  /* 005af77e MOV dword ptr [ESI + 0xac],EAX */
    wr32((c->r[6] + 0xb0u), (uint32_t)(c->r[0]));  /* 005af784 MOV dword ptr [ESI + 0xb0],EAX */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 005af78a MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xb4u), (uint32_t)(c->r[0]));  /* 005af790 MOV dword ptr [ESI + 0xb4],EAX */
    wr32((c->r[6] + 0xb8u), (uint32_t)(c->r[0]));  /* 005af796 MOV dword ptr [ESI + 0xb8],EAX */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[0]));  /* 005af79c MOV dword ptr [ESI + 0xbc],EAX */
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[0]));  /* 005af7a2 MOV dword ptr [ESI + 0xc0],EAX */
    wr32((c->r[6] + 0xc4u), (uint32_t)(c->r[0]));  /* 005af7a8 MOV dword ptr [ESI + 0xc4],EAX */
    wr32((c->r[6] + 0xc8u), (uint32_t)(c->r[0]));  /* 005af7ae MOV dword ptr [ESI + 0xc8],EAX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[0]));  /* 005af7b4 MOV dword ptr [ESI + 0xd8],EAX */
    wr32((c->r[6] + 0xe8u), (uint32_t)(c->r[0]));  /* 005af7ba MOV dword ptr [ESI + 0xe8],EAX */
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[0]));  /* 005af7c0 MOV dword ptr [ESI + 0xcc],EAX */
    wr32(c->r[6], (uint32_t)(0xa297c4u));  /* 005af7c6 MOV dword ptr [ESI],0xa297c4 */
    c->r[0] = c->r[6];  /* 005af7cc MOV EAX,ESI */
    {   /* 005af7ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af7cf RET */
}
__attribute__((noinline)) void fn_005af7d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x40au;  /* 005af7d0 MOV EAX,0x40a */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af7d5 RET */
}
__attribute__((noinline)) void fn_005af7e0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa297c4u));  /* 005af7e0 MOV dword ptr [ECX],0xa297c4 */
    c->eip = 0x5af7e6u; recomp_jump(c, 0x578930u); return;  /* 005af7e6 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005af7f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005af7f0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005af7f4 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af7f7u; recomp_jump(c, 0x5af806u); return; }  /* 005af7f7 JNE 0x5af806 */
    c->eip = 0x5af7f7u; recomp_jump(c, 0x5af7f9u); return;
}
__attribute__((noinline)) void fn_005af7f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af7f9 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xa8u), (uint32_t)(c->r[0]));  /* 005af7fd MOV dword ptr [ECX + 0xa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af803 RET 0x8 */
}
__attribute__((noinline)) void fn_005af806(X86 *RECOMP_CTX c) {
    {   /* 005af806 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af809u; recomp_jump(c, 0x5af818u); return; }  /* 005af809 JNE 0x5af818 */
    c->eip = 0x5af809u; recomp_jump(c, 0x5af80bu); return;
}
__attribute__((noinline)) void fn_005af80b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af80b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xb0u), (uint32_t)(c->r[2]));  /* 005af80f MOV dword ptr [ECX + 0xb0],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af815 RET 0x8 */
}
__attribute__((noinline)) void fn_005af818(X86 *RECOMP_CTX c) {
    {   /* 005af818 CMP EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af81bu; recomp_jump(c, 0x5af82au); return; }  /* 005af81b JNE 0x5af82a */
    c->eip = 0x5af81bu; recomp_jump(c, 0x5af81du); return;
}
__attribute__((noinline)) void fn_005af81d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af81d MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xd4u), (uint32_t)(c->r[0]));  /* 005af821 MOV dword ptr [ECX + 0xd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af827 RET 0x8 */
}
__attribute__((noinline)) void fn_005af82a(X86 *RECOMP_CTX c) {
    {   /* 005af82a CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af82du; recomp_jump(c, 0x5af83cu); return; }  /* 005af82d JNE 0x5af83c */
    c->eip = 0x5af82du; recomp_jump(c, 0x5af82fu); return;
}
__attribute__((noinline)) void fn_005af82f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af82f MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xacu), (uint32_t)(c->r[2]));  /* 005af833 MOV dword ptr [ECX + 0xac],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af839 RET 0x8 */
}
__attribute__((noinline)) void fn_005af83c(X86 *RECOMP_CTX c) {
    {   /* 005af83c CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5af83fu; recomp_jump(c, 0x5af84eu); return; }  /* 005af83f JNE 0x5af84e */
    c->eip = 0x5af83fu; recomp_jump(c, 0x5af841u); return;
}
__attribute__((noinline)) void fn_005af841(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af841 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xb4u), (uint32_t)(c->r[0]));  /* 005af845 MOV dword ptr [ECX + 0xb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af84b RET 0x8 */
}
__attribute__((noinline)) void fn_005af84e(X86 *RECOMP_CTX c) {
    {   /* 005af84e CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af851u; recomp_jump(c, 0x5af860u); return; }  /* 005af851 JNE 0x5af860 */
    c->eip = 0x5af851u; recomp_jump(c, 0x5af853u); return;
}
__attribute__((noinline)) void fn_005af853(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af853 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xbcu), (uint32_t)(c->r[2]));  /* 005af857 MOV dword ptr [ECX + 0xbc],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af85d RET 0x8 */
}
__attribute__((noinline)) void fn_005af860(X86 *RECOMP_CTX c) {
    {   /* 005af860 CMP EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af863u; recomp_jump(c, 0x5af872u); return; }  /* 005af863 JNE 0x5af872 */
    c->eip = 0x5af863u; recomp_jump(c, 0x5af865u); return;
}
__attribute__((noinline)) void fn_005af865(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af865 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xc0u), (uint32_t)(c->r[0]));  /* 005af869 MOV dword ptr [ECX + 0xc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af86f RET 0x8 */
}
__attribute__((noinline)) void fn_005af872(X86 *RECOMP_CTX c) {
    {   /* 005af872 CMP EAX,0x1a */
        uint32_t a_ = c->r[0], b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af875u; recomp_jump(c, 0x5af884u); return; }  /* 005af875 JNE 0x5af884 */
    c->eip = 0x5af875u; recomp_jump(c, 0x5af877u); return;
}
__attribute__((noinline)) void fn_005af877(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af877 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xc4u), (uint32_t)(c->r[2]));  /* 005af87b MOV dword ptr [ECX + 0xc4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af881 RET 0x8 */
}
__attribute__((noinline)) void fn_005af884(X86 *RECOMP_CTX c) {
    {   /* 005af884 CMP EAX,0x19 */
        uint32_t a_ = c->r[0], b_ = 0x19u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af887u; recomp_jump(c, 0x5af896u); return; }  /* 005af887 JNE 0x5af896 */
    c->eip = 0x5af887u; recomp_jump(c, 0x5af889u); return;
}
__attribute__((noinline)) void fn_005af889(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af889 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xc8u), (uint32_t)(c->r[0]));  /* 005af88d MOV dword ptr [ECX + 0xc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af893 RET 0x8 */
}
__attribute__((noinline)) void fn_005af896(X86 *RECOMP_CTX c) {
    {   /* 005af896 CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af899u; recomp_jump(c, 0x5af8a8u); return; }  /* 005af899 JNE 0x5af8a8 */
    c->eip = 0x5af899u; recomp_jump(c, 0x5af89bu); return;
}
__attribute__((noinline)) void fn_005af89b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af89b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xb8u), (uint32_t)(c->r[2]));  /* 005af89f MOV dword ptr [ECX + 0xb8],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af8a5 RET 0x8 */
}
__attribute__((noinline)) void fn_005af8a8(X86 *RECOMP_CTX c) {
    {   /* 005af8a8 CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af8abu; recomp_jump(c, 0x5af8bau); return; }  /* 005af8ab JNE 0x5af8ba */
    c->eip = 0x5af8abu; recomp_jump(c, 0x5af8adu); return;
}
__attribute__((noinline)) void fn_005af8ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af8ad MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xccu), (uint32_t)(c->r[0]));  /* 005af8b1 MOV dword ptr [ECX + 0xcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af8b7 RET 0x8 */
}
__attribute__((noinline)) void fn_005af8ba(X86 *RECOMP_CTX c) {
    {   /* 005af8ba CMP EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af8bdu; recomp_jump(c, 0x5af8ccu); return; }  /* 005af8bd JNE 0x5af8cc */
    c->eip = 0x5af8bdu; recomp_jump(c, 0x5af8bfu); return;
}
__attribute__((noinline)) void fn_005af8bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af8bf MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xd0u), (uint32_t)(c->r[2]));  /* 005af8c3 MOV dword ptr [ECX + 0xd0],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af8c9 RET 0x8 */
}
__attribute__((noinline)) void fn_005af8cc(X86 *RECOMP_CTX c) {
    {   /* 005af8cc CMP EAX,0xf */
        uint32_t a_ = c->r[0], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af8cfu; recomp_jump(c, 0x5af8deu); return; }  /* 005af8cf JNE 0x5af8de */
    c->eip = 0x5af8cfu; recomp_jump(c, 0x5af8d1u); return;
}
__attribute__((noinline)) void fn_005af8d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af8d1 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x90u), (uint32_t)(c->r[0]));  /* 005af8d5 MOV dword ptr [ECX + 0x90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af8db RET 0x8 */
}
__attribute__((noinline)) void fn_005af8de(X86 *RECOMP_CTX c) {
    {   /* 005af8de CMP EAX,0x1b */
        uint32_t a_ = c->r[0], b_ = 0x1bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af8e1u; recomp_jump(c, 0x5af8f0u); return; }  /* 005af8e1 JNE 0x5af8f0 */
    c->eip = 0x5af8e1u; recomp_jump(c, 0x5af8e3u); return;
}
__attribute__((noinline)) void fn_005af8e3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af8e3 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x94u), (uint32_t)(c->r[2]));  /* 005af8e7 MOV dword ptr [ECX + 0x94],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af8ed RET 0x8 */
}
__attribute__((noinline)) void fn_005af8f0(X86 *RECOMP_CTX c) {
    {   /* 005af8f0 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af8f3u; recomp_jump(c, 0x5af902u); return; }  /* 005af8f3 JNE 0x5af902 */
    c->eip = 0x5af8f3u; recomp_jump(c, 0x5af8f5u); return;
}
__attribute__((noinline)) void fn_005af8f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af8f5 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x98u), (uint32_t)(c->r[0]));  /* 005af8f9 MOV dword ptr [ECX + 0x98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af8ff RET 0x8 */
}
__attribute__((noinline)) void fn_005af902(X86 *RECOMP_CTX c) {
    {   /* 005af902 CMP EAX,0x11 */
        uint32_t a_ = c->r[0], b_ = 0x11u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af905u; recomp_jump(c, 0x5af914u); return; }  /* 005af905 JNE 0x5af914 */
    c->eip = 0x5af905u; recomp_jump(c, 0x5af907u); return;
}
__attribute__((noinline)) void fn_005af907(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af907 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x9cu), (uint32_t)(c->r[2]));  /* 005af90b MOV dword ptr [ECX + 0x9c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af911 RET 0x8 */
}
__attribute__((noinline)) void fn_005af914(X86 *RECOMP_CTX c) {
    {   /* 005af914 CMP EAX,0x12 */
        uint32_t a_ = c->r[0], b_ = 0x12u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af917u; recomp_jump(c, 0x5af926u); return; }  /* 005af917 JNE 0x5af926 */
    c->eip = 0x5af917u; recomp_jump(c, 0x5af919u); return;
}
__attribute__((noinline)) void fn_005af919(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af919 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xa0u), (uint32_t)(c->r[0]));  /* 005af91d MOV dword ptr [ECX + 0xa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af923 RET 0x8 */
}
__attribute__((noinline)) void fn_005af926(X86 *RECOMP_CTX c) {
    {   /* 005af926 CMP EAX,0x13 */
        uint32_t a_ = c->r[0], b_ = 0x13u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af929u; recomp_jump(c, 0x5af938u); return; }  /* 005af929 JNE 0x5af938 */
    c->eip = 0x5af929u; recomp_jump(c, 0x5af92bu); return;
}
__attribute__((noinline)) void fn_005af92b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af92b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0xa4u), (uint32_t)(c->r[2]));  /* 005af92f MOV dword ptr [ECX + 0xa4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af935 RET 0x8 */
}
__attribute__((noinline)) void fn_005af938(X86 *RECOMP_CTX c) {
    {   /* 005af938 CMP EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af93bu; recomp_jump(c, 0x5af947u); return; }  /* 005af93b JNE 0x5af947 */
    c->eip = 0x5af93bu; recomp_jump(c, 0x5af93du); return;
}
__attribute__((noinline)) void fn_005af93d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af93d MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[0]));  /* 005af941 MOV dword ptr [ECX + 0x3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af944 RET 0x8 */
}
__attribute__((noinline)) void fn_005af947(X86 *RECOMP_CTX c) {
    {   /* 005af947 CMP EAX,0x15 */
        uint32_t a_ = c->r[0], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af94au; recomp_jump(c, 0x5af956u); return; }  /* 005af94a JNE 0x5af956 */
    c->eip = 0x5af94au; recomp_jump(c, 0x5af94cu); return;
}
__attribute__((noinline)) void fn_005af94c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af94c MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[2]));  /* 005af950 MOV dword ptr [ECX + 0x50],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af953 RET 0x8 */
}
__attribute__((noinline)) void fn_005af956(X86 *RECOMP_CTX c) {
    {   /* 005af956 CMP EAX,0x16 */
        uint32_t a_ = c->r[0], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af959u; recomp_jump(c, 0x5af965u); return; }  /* 005af959 JNE 0x5af965 */
    c->eip = 0x5af959u; recomp_jump(c, 0x5af95bu); return;
}
__attribute__((noinline)) void fn_005af95b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af95b MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x64u), (uint32_t)(c->r[0]));  /* 005af95f MOV dword ptr [ECX + 0x64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af962 RET 0x8 */
}
__attribute__((noinline)) void fn_005af965(X86 *RECOMP_CTX c) {
    {   /* 005af965 CMP EAX,0x17 */
        uint32_t a_ = c->r[0], b_ = 0x17u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af968u; recomp_jump(c, 0x5af971u); return; }  /* 005af968 JNE 0x5af971 */
    c->eip = 0x5af968u; recomp_jump(c, 0x5af96au); return;
}
__attribute__((noinline)) void fn_005af96a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af96a MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x78u), (uint32_t)(c->r[2]));  /* 005af96e MOV dword ptr [ECX + 0x78],EDX */
    c->eip = 0x5af96eu; recomp_jump(c, 0x5af971u); return;
}
__attribute__((noinline)) void fn_005af971(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af971 RET 0x8 */
}
__attribute__((noinline)) void fn_005af980(X86 *RECOMP_CTX c) {
    {   /* 005af980 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af982 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af984 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af989u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5af984u; recomp_jump(c, 0x5af989u); return;
}
__attribute__((noinline)) void fn_005af989(X86 *RECOMP_CTX c) {
    {   /* 005af989 ADD ESP,0x8 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(0x1u));  /* 005af98c MOV dword ptr [ESP + 0x8],0x1 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xa25670u));  /* 005af994 MOV dword ptr [ESP + 0x4],0xa25670 */
    c->r[1] = c->r[0];  /* 005af99c MOV ECX,EAX */
    c->eip = 0x5af99eu; recomp_jump(c, 0x570cc0u); return;  /* 005af99e JMP 0x570cc0 */
}
__attribute__((noinline)) void fn_005af9b0(X86 *RECOMP_CTX c) {
    {   /* 005af9b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af9b1 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af9b6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af9bbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af9b6u; recomp_jump(c, 0x5af9bbu); return;
}
__attribute__((noinline)) void fn_005af9bb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005af9bb MOV ESI,EAX */
    {   /* 005af9bd ADD ESP,0x4 */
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
    {   /* 005af9c0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af9c2u; recomp_jump(c, 0x5afaa6u); return; }  /* 005af9c2 JE 0x5afaa6 */
    c->eip = 0x5af9c2u; recomp_jump(c, 0x5af9c8u); return;
}
__attribute__((noinline)) void fn_005af9c8(X86 *RECOMP_CTX c) {
    {   /* 005af9c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af9c9 MOV ECX,ESI */
    {   /* 005af9cb CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af9d0u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af9cbu; recomp_jump(c, 0x5af9d0u); return;
}
__attribute__((noinline)) void fn_005af9d0(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005af9d0 MOV EDI,EAX */
    {   /* 005af9d2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af9d4u; recomp_jump(c, 0x5afa8bu); return; }  /* 005af9d4 JE 0x5afa8b */
    c->eip = 0x5af9d4u; recomp_jump(c, 0x5af9dau); return;
}
__attribute__((noinline)) void fn_005af9da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 005af9da MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 005af9e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af9e1 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af9e6 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af9eb MOV ECX,ESI */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x7u));  /* 005af9ed MOV dword ptr [EAX + 0x70],0x7 */
    {   /* 005af9f4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af9f9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5af9f4u; recomp_jump(c, 0x5af9f9u); return;
}
__attribute__((noinline)) void fn_005af9f9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005af9f9 MOV ECX,EDI */
    {   /* 005af9fb CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa00u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5af9fbu; recomp_jump(c, 0x5afa00u); return;
}
__attribute__((noinline)) void fn_005afa00(X86 *RECOMP_CTX c) {
    {   /* 005afa00 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa05 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa0au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5afa05u; recomp_jump(c, 0x5afa0au); return;
}
__attribute__((noinline)) void fn_005afa0a(X86 *RECOMP_CTX c) {
    {   /* 005afa0a ADD ESP,0x4 */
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
    {   /* 005afa0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa0f PUSH 0xab5a40 */
        uint32_t v_ = 0xab5a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 005afa14 MOV ESI,EAX */
    {   /* 005afa16 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005afa1d MOV ECX,ESI */
    {   /* 005afa1f CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa24u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5afa1fu; recomp_jump(c, 0x5afa24u); return;
}
__attribute__((noinline)) void fn_005afa24(X86 *RECOMP_CTX c) {
    {   /* 005afa24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa25 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa2au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5afa25u; recomp_jump(c, 0x5afa2au); return;
}
__attribute__((noinline)) void fn_005afa2a(X86 *RECOMP_CTX c) {
    {   /* 005afa2a ADD ESP,0x14 */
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
    {   /* 005afa2d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 005afa2f MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x5afa31u; recomp_jump(c, 0x5afa74u); return; }  /* 005afa31 JE 0x5afa74 */
    c->eip = 0x5afa31u; recomp_jump(c, 0x5afa33u); return;
}
__attribute__((noinline)) void fn_005afa33(X86 *RECOMP_CTX c) {
    {   /* 005afa33 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5afa35u; recomp_jump(c, 0x5afa74u); return; }  /* 005afa35 JE 0x5afa74 */
    c->eip = 0x5afa35u; recomp_jump(c, 0x5afa37u); return;
}
__attribute__((noinline)) void fn_005afa37(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x8cu))) & 0xffu);  /* 005afa37 MOV AL,byte ptr [EDI + 0x8c] */
    {   /* 005afa3d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5afa3fu; recomp_jump(c, 0x5afa48u); return; }  /* 005afa3f JE 0x5afa48 */
    c->eip = 0x5afa3fu; recomp_jump(c, 0x5afa41u); return;
}
__attribute__((noinline)) void fn_005afa41(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005afa41 MOV ECX,EBX */
    {   /* 005afa43 CALL 0x590d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa48u);
        recomp_call(c, 0x590d80u);
    }
    c->eip = 0x5afa43u; recomp_jump(c, 0x5afa48u); return;
}
__attribute__((noinline)) void fn_005afa48(X86 *RECOMP_CTX c) {
    {   /* 005afa48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa4a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005afa4c MOV ECX,EBX */
    wr8((c->r[3] + 0x96u), (uint8_t)(0x1u));  /* 005afa4e MOV byte ptr [EBX + 0x96],0x1 */
    {   /* 005afa55 CALL 0x5915d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa5au);
        recomp_call(c, 0x5915d0u);
    }
    c->eip = 0x5afa55u; recomp_jump(c, 0x5afa5au); return;
}
__attribute__((noinline)) void fn_005afa5a(X86 *RECOMP_CTX c) {
    {   /* 005afa5a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005afa5c MOV ECX,ESI */
    {   /* 005afa5e CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa63u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5afa5eu; recomp_jump(c, 0x5afa63u); return;
}
__attribute__((noinline)) void fn_005afa63(X86 *RECOMP_CTX c) {
    {   /* 005afa63 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa68 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005afa6d MOV ECX,ESI */
    {   /* 005afa6f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa74u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5afa6fu; recomp_jump(c, 0x5afa74u); return;
}
__attribute__((noinline)) void fn_005afa74(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xd8u));  /* 005afa74 MOV ECX,dword ptr [EDI + 0xd8] */
    {   /* 005afa7a CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa7fu);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5afa7au; recomp_jump(c, 0x5afa7fu); return;
}
__attribute__((noinline)) void fn_005afa7f(X86 *RECOMP_CTX c) {
    {   /* 005afa7f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afa81 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5afa82u; recomp_jump(c, 0x5afa8bu); return; }  /* 005afa82 JE 0x5afa8b */
    c->eip = 0x5afa82u; recomp_jump(c, 0x5afa84u); return;
}
__attribute__((noinline)) void fn_005afa84(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)(0x0u));  /* 005afa84 MOV byte ptr [EAX + 0x1db],0x0 */
    c->eip = 0x5afa84u; recomp_jump(c, 0x5afa8bu); return;
}
__attribute__((noinline)) void fn_005afa8b(X86 *RECOMP_CTX c) {
    {   /* 005afa8b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa8f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afa94u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5afa8fu; recomp_jump(c, 0x5afa94u); return;
}
__attribute__((noinline)) void fn_005afa94(X86 *RECOMP_CTX c) {
    {   /* 005afa94 ADD ESP,0x8 */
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
    {   /* 005afa97 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afa99 PUSH 0xa25670 */
        uint32_t v_ = 0xa25670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005afa9e MOV ECX,EAX */
    {   /* 005afaa0 CALL 0x570cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afaa5u);
        recomp_call(c, 0x570cc0u);
    }
    c->eip = 0x5afaa0u; recomp_jump(c, 0x5afaa5u); return;
}
__attribute__((noinline)) void fn_005afaa5(X86 *RECOMP_CTX c) {
    {   /* 005afaa5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5afaa5u; recomp_jump(c, 0x5afaa6u); return;
}
__attribute__((noinline)) void fn_005afaa6(X86 *RECOMP_CTX c) {
    {   /* 005afaa6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005afaa7 RET */
}
__attribute__((noinline)) void fn_005afab0(X86 *RECOMP_CTX c) {
    {   /* 005afab0 SUB ESP,0x10 */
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
    {   /* 005afab3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005afab4 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005afab6 MOV EAX,dword ptr [ESI + 0xd8] */
    {   /* 005afabc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5afabeu; recomp_jump(c, 0x5afb1cu); return; }  /* 005afabe JE 0x5afb1c */
    c->eip = 0x5afabeu; recomp_jump(c, 0x5afac0u); return;
}
__attribute__((noinline)) void fn_005afac0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005afac0 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[1] = (c->r[4] + 0x10u);  /* 005afac3 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 005afac7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 005afac8 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 005afacc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 005afacd LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 005afad1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 005afad2 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 005afad6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afad7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afad8 CALL 0x53c7d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afaddu);
        recomp_call(c, 0x53c7d0u);
    }
    c->eip = 0x5afad8u; recomp_jump(c, 0x5afaddu); return;
}
__attribute__((noinline)) void fn_005afadd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005afadd MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = (c->r[0] + c->r[0] * 4u);  /* 005afae1 LEA ECX,dword ptr [EAX + EAX*0x4] */
    wr32((c->r[6] + c->r[1] * 4u + 0x18u), (uint32_t)(0x1u));  /* 005afae4 MOV dword ptr [ESI + ECX*0x4 + 0x18],0x1 */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005afaec MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = (c->r[0] + c->r[0] * 4u);  /* 005afaf0 LEA EDX,dword ptr [EAX + EAX*0x4] */
    wr32((c->r[6] + c->r[2] * 4u + 0x18u), (uint32_t)(0x2u));  /* 005afaf3 MOV dword ptr [ESI + EDX*0x4 + 0x18],0x2 */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005afafb MOV EAX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005afaff LEA EAX,dword ptr [EAX + EAX*0x4] */
    wr32((c->r[6] + c->r[0] * 4u + 0x18u), (uint32_t)(0x3u));  /* 005afb02 MOV dword ptr [ESI + EAX*0x4 + 0x18],0x3 */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005afb0a MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[0] + c->r[0] * 4u);  /* 005afb0e LEA ECX,dword ptr [EAX + EAX*0x4] */
    {   /* 005afb11 ADD ESP,0x14 */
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
    wr32((c->r[6] + c->r[1] * 4u + 0x18u), (uint32_t)(0x4u));  /* 005afb14 MOV dword ptr [ESI + ECX*0x4 + 0x18],0x4 */
    c->eip = 0x5afb14u; recomp_jump(c, 0x5afb1cu); return;
}
__attribute__((noinline)) void fn_005afb1c(X86 *RECOMP_CTX c) {
    {   /* 005afb1c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005afb1d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005afb20 RET */
}
__attribute__((noinline)) void fn_005afb30(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 005afb30 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 005afb34 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afb36 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afb37 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005afb38 MOV ESI,ECX */
    c->r[2] = rd32((c->r[6] + 0x5cu));  /* 005afb3a MOV EDX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005afb3d MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005afb40 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x5afb41u; recomp_jump(c, 0x5afb57u); return; }  /* 005afb41 JNE 0x5afb57 */
    c->eip = 0x5afb41u; recomp_jump(c, 0x5afb43u); return;
}
__attribute__((noinline)) void fn_005afb43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 005afb43 MOV EAX,dword ptr [ESI + 0x34] */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[1]));  /* 005afb46 MOV dword ptr [ESI + 0x34],ECX */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 005afb49 MOV ECX,dword ptr [ESI + 0x70] */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[2]));  /* 005afb4c MOV dword ptr [ESI + 0x48],EDX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[1]));  /* 005afb4f MOV dword ptr [ESI + 0x5c],ECX */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 005afb52 MOV dword ptr [ESI + 0x70],EAX */
    c->eip = 0x5afb55u; recomp_jump(c, 0x5afb69u); return;  /* 005afb55 JMP 0x5afb69 */
}
__attribute__((noinline)) void fn_005afb57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 005afb57 MOV EAX,dword ptr [ESI + 0x70] */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[2]));  /* 005afb5a MOV dword ptr [ESI + 0x70],EDX */
    c->r[2] = rd32((c->r[6] + 0x34u));  /* 005afb5d MOV EDX,dword ptr [ESI + 0x34] */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[1]));  /* 005afb60 MOV dword ptr [ESI + 0x5c],ECX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[2]));  /* 005afb63 MOV dword ptr [ESI + 0x48],EDX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005afb66 MOV dword ptr [ESI + 0x34],EAX */
    c->eip = 0x5afb66u; recomp_jump(c, 0x5afb69u); return;
}
__attribute__((noinline)) void fn_005afb69(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x30u);  /* 005afb69 LEA EDI,dword ptr [ESI + 0x30] */
    c->r[3] = 0x4u;  /* 005afb6c MOV EBX,0x4 */
    c->eip = 0x5afb6cu; recomp_jump(c, 0x5afb71u); return;
}
__attribute__((noinline)) void fn_005afb71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 005afb71 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 005afb74 ADD EAX,-0x19 */
        uint32_t a_ = c->r[0], b_ = 0xffffffe7u;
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
    {   /* 005afb77 CMP EAX,0x4b */
        uint32_t a_ = c->r[0], b_ = 0x4bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5afb7au; recomp_jump(c, 0x5afbe5u); return; }  /* 005afb7a JA 0x5afbe5 */
    c->eip = 0x5afb7au; recomp_jump(c, 0x5afb7cu); return;
}
__attribute__((noinline)) void fn_005afb7c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x5afc08u)));  /* 005afb7c MOVZX EAX,byte ptr [EAX + 0x5afc08] */
    {   /* 005afb83 JMP dword ptr [EAX*0x4 + 0x5afbf4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5afbf4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005afb8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 005afb8a MOV ECX,dword ptr [EDI] */
    {   /* 005afb8c INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005afb8d MOV dword ptr [ESP + 0x10],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005afb91 FILD dword ptr [ESP + 0x10] */
    {   /* 005afb95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 005afb96 MOV ECX,dword ptr [ESI + 0x98] */
    c->eip = 0x5afb9cu; recomp_jump(c, 0x5afbd8u); return;  /* 005afb9c JMP 0x5afbd8 */
}
__attribute__((noinline)) void fn_005afb9e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005afb9e MOV EDX,dword ptr [EDI] */
    {   /* 005afba0 INC EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 005afba1 MOV dword ptr [ESP + 0x10],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005afba5 FILD dword ptr [ESP + 0x10] */
    {   /* 005afba9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 005afbaa MOV ECX,dword ptr [ESI + 0x9c] */
    c->eip = 0x5afbb0u; recomp_jump(c, 0x5afbd8u); return;  /* 005afbb0 JMP 0x5afbd8 */
}
__attribute__((noinline)) void fn_005afbb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005afbb2 MOV EAX,dword ptr [EDI] */
    {   /* 005afbb4 INC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005afbb5 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005afbb9 FILD dword ptr [ESP + 0x10] */
    {   /* 005afbbd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005afbbe MOV ECX,dword ptr [ESI + 0xa0] */
    c->eip = 0x5afbc4u; recomp_jump(c, 0x5afbd8u); return;  /* 005afbc4 JMP 0x5afbd8 */
}
__attribute__((noinline)) void fn_005afbc6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 005afbc6 MOV ECX,dword ptr [EDI] */
    {   /* 005afbc8 INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005afbc9 MOV dword ptr [ESP + 0x10],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005afbcd FILD dword ptr [ESP + 0x10] */
    {   /* 005afbd1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005afbd2 MOV ECX,dword ptr [ESI + 0xa4] */
    c->eip = 0x5afbd2u; recomp_jump(c, 0x5afbd8u); return;
}
__attribute__((noinline)) void fn_005afbd8(X86 *RECOMP_CTX c) {
    {   /* 005afbd8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005afbdb PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afbe0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afbe5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5afbe0u; recomp_jump(c, 0x5afbe5u); return;
}
__attribute__((noinline)) void fn_005afbe5(X86 *RECOMP_CTX c) {
    {   /* 005afbe5 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 005afbe8 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5afbe9u; recomp_jump(c, 0x5afb71u); return; }  /* 005afbe9 JNE 0x5afb71 */
    c->eip = 0x5afbe9u; recomp_jump(c, 0x5afbebu); return;
}
__attribute__((noinline)) void fn_005afbeb(X86 *RECOMP_CTX c) {
    {   /* 005afbeb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005afbec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005afbed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afbee RET 0x4 */
}
__attribute__((noinline)) void fn_005afc60(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[1] + 0xe0u)));  /* 005afc60 FILD dword ptr [ECX + 0xe0] */
    {   /* 005afc66 FSUBR float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush_int(c, (int32_t)rd32((c->r[1] + 0xe4u)));  /* 005afc6a FILD dword ptr [ECX + 0xe4] */
    {   /* 005afc70 FSUBR float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fxch(c, 1);  /* 005afc74 FXCH ST0,ST1 */
    {   /* 005afc76 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005afc78 FMUL float ptr [0x9ecd28] */
        double v_ = (double)rdf32(0x9ecd28u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005afc7e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afc83u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5afc7eu; recomp_jump(c, 0x5afc83u); return;
}
__attribute__((noinline)) void fn_005afc83(X86 *RECOMP_CTX c) {
    {   /* 005afc83 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 005afc86 MOV dword ptr [ESP + 0x4],EAX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5afc8au; recomp_jump(c, 0x5afc9bu); return; }  /* 005afc8a JGE 0x5afc9b */
    c->eip = 0x5afc8au; recomp_jump(c, 0x5afc8cu); return;
}
__attribute__((noinline)) void fn_005afc8c(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 005afc8c FILD dword ptr [ESP + 0x4] */
    {   /* 005afc90 FADD float ptr [0xa08c1c] */
        double v_ = (double)rdf32(0xa08c1cu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005afc96 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afc9bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5afc96u; recomp_jump(c, 0x5afc9bu); return;
}
__attribute__((noinline)) void fn_005afc9b(X86 *RECOMP_CTX c) {
    {   /* 005afc9b CMP EAX,0x13b */
        uint32_t a_ = c->r[0], b_ = 0x13bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5afca0u; recomp_jump(c, 0x5afcc9u); return; }  /* 005afca0 JGE 0x5afcc9 */
    c->eip = 0x5afca0u; recomp_jump(c, 0x5afca2u); return;
}
__attribute__((noinline)) void fn_005afca2(X86 *RECOMP_CTX c) {
    {   /* 005afca2 CMP EAX,0x2d */
        uint32_t a_ = c->r[0], b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5afca5u; recomp_jump(c, 0x5afcc9u); return; }  /* 005afca5 JL 0x5afcc9 */
    c->eip = 0x5afca5u; recomp_jump(c, 0x5afca7u); return;
}
__attribute__((noinline)) void fn_005afca7(X86 *RECOMP_CTX c) {
    {   /* 005afca7 CMP EAX,0x87 */
        uint32_t a_ = c->r[0], b_ = 0x87u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5afcacu; recomp_jump(c, 0x5afcb6u); return; }  /* 005afcac JGE 0x5afcb6 */
    c->eip = 0x5afcacu; recomp_jump(c, 0x5afcaeu); return;
}
__attribute__((noinline)) void fn_005afcae(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 005afcae MOV EAX,0x2 */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005afcb3 RET 0xc */
}
__attribute__((noinline)) void fn_005afcb6(X86 *RECOMP_CTX c) {
    {   /* 005afcb6 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afcb8 CMP EAX,0xe1 */
        uint32_t a_ = c->r[0], b_ = 0xe1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf == c->eflags_of) ? 1u : 0u) & 0xffu);  /* 005afcbd SETGE CL */
    {   /* 005afcc0 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afcc1 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[1];  /* 005afcc4 MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005afcc6 RET 0xc */
}
__attribute__((noinline)) void fn_005afcc9(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 005afcc9 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005afcce RET 0xc */
}
__attribute__((noinline)) void fn_005afce0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005afce0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005afce4 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afce5 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5afce8u; recomp_jump(c, 0x5afd42u); return; }  /* 005afce8 JA 0x5afd42 */
    c->eip = 0x5afce8u; recomp_jump(c, 0x5afceau); return;
}
__attribute__((noinline)) void fn_005afcea(X86 *RECOMP_CTX c) {
    {   /* 005afcea JMP dword ptr [EAX*0x4 + 0x5afd4c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5afd4cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005afcf1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadf6e8u));  /* 005afcf1 FLD float ptr [0xadf6e8] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afcf7 RET 0x4 */
}
__attribute__((noinline)) void fn_005afcfa(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadf728u));  /* 005afcfa FLD float ptr [0xadf728] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afd00 RET 0x4 */
}
__attribute__((noinline)) void fn_005afd03(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadf3b0u));  /* 005afd03 FLD float ptr [0xadf3b0] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afd09 RET 0x4 */
}
__attribute__((noinline)) void fn_005afd0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afd0c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005afd12 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afd14 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afd19u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5afd14u; recomp_jump(c, 0x5afd19u); return;
}
__attribute__((noinline)) void fn_005afd19(X86 *RECOMP_CTX c) {
    {   /* 005afd19 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x5afd1cu; recomp_jump(c, 0x5afd39u); return; }  /* 005afd1c JE 0x5afd39 */
    c->eip = 0x5afd1cu; recomp_jump(c, 0x5afd1eu); return;
}
__attribute__((noinline)) void fn_005afd1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afd1e MOV ECX,dword ptr [0xad51d4] */
    {   /* 005afd24 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afd26 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afd2bu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5afd26u; recomp_jump(c, 0x5afd2bu); return;
}
__attribute__((noinline)) void fn_005afd2b(X86 *RECOMP_CTX c) {
    {   /* 005afd2b CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5afd2eu; recomp_jump(c, 0x5afd39u); return; }  /* 005afd2e JE 0x5afd39 */
    c->eip = 0x5afd2eu; recomp_jump(c, 0x5afd30u); return;
}
__attribute__((noinline)) void fn_005afd30(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadef30u));  /* 005afd30 FLD float ptr [0xadef30] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afd36 RET 0x4 */
}
__attribute__((noinline)) void fn_005afd39(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadea40u));  /* 005afd39 FLD float ptr [0xadea40] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afd3f RET 0x4 */
}
__attribute__((noinline)) void fn_005afd42(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005afd42 FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005afd48 RET 0x4 */
}
__attribute__((noinline)) void fn_005afd60(X86 *RECOMP_CTX c) {
    {   /* 005afd60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0xa8u));  /* 005afd61 MOV ESI,dword ptr [ECX + 0xa8] */
    {   /* 005afd67 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5afd69u; recomp_jump(c, 0x5afdacu); return; }  /* 005afd69 JE 0x5afdac */
    c->eip = 0x5afd69u; recomp_jump(c, 0x5afd6bu); return;
}
__attribute__((noinline)) void fn_005afd6b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x84u));  /* 005afd6b MOV ECX,dword ptr [ECX + 0x84] */
    {   /* 005afd71 CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5afd74u; recomp_jump(c, 0x5afda3u); return; }  /* 005afd74 JA 0x5afda3 */
    c->eip = 0x5afd74u; recomp_jump(c, 0x5afd76u); return;
}
__attribute__((noinline)) void fn_005afd76(X86 *RECOMP_CTX c) {
    {   /* 005afd76 JMP dword ptr [ECX*0x4 + 0x5afdb0] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x5afdb0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005afd7d(X86 *RECOMP_CTX c) {
    {   /* 005afd7d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5afd82u; recomp_jump(c, 0x5afd97u); return;  /* 005afd82 JMP 0x5afd97 */
}
__attribute__((noinline)) void fn_005afd84(X86 *RECOMP_CTX c) {
    {   /* 005afd84 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5afd89u; recomp_jump(c, 0x5afd97u); return;  /* 005afd89 JMP 0x5afd97 */
}
__attribute__((noinline)) void fn_005afd8b(X86 *RECOMP_CTX c) {
    {   /* 005afd8b PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5afd90u; recomp_jump(c, 0x5afd97u); return;  /* 005afd90 JMP 0x5afd97 */
}
__attribute__((noinline)) void fn_005afd92(X86 *RECOMP_CTX c) {
    {   /* 005afd92 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5afd92u; recomp_jump(c, 0x5afd97u); return;
}
__attribute__((noinline)) void fn_005afd97(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005afd97 MOV ECX,ESI */
    {   /* 005afd99 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afd9e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afda3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5afd9eu; recomp_jump(c, 0x5afda3u); return;
}
__attribute__((noinline)) void fn_005afda3(X86 *RECOMP_CTX c) {
    {   /* 005afda3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005afda5 MOV ECX,ESI */
    {   /* 005afda7 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afdacu);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5afda7u; recomp_jump(c, 0x5afdacu); return;
}
__attribute__((noinline)) void fn_005afdac(X86 *RECOMP_CTX c) {
    {   /* 005afdac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005afdad RET */
}
__attribute__((noinline)) void fn_005afdc0(X86 *RECOMP_CTX c) {
    {   /* 005afdc0 SUB ESP,0xc */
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
    {   /* 005afdc3 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afdc8 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afdcdu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5afdc8u; recomp_jump(c, 0x5afdcdu); return;
}
__attribute__((noinline)) void fn_005afdcd(X86 *RECOMP_CTX c) {
    {   /* 005afdcd ADD ESP,0x4 */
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
    {   /* 005afdd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5afdd2u; recomp_jump(c, 0x5afddau); return; }  /* 005afdd2 JNE 0x5afdda */
    c->eip = 0x5afdd2u; recomp_jump(c, 0x5afdd4u); return;
}
__attribute__((noinline)) void fn_005afdd4(X86 *RECOMP_CTX c) {
    {   /* 005afdd4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afdd6 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005afdd9 RET */
}
__attribute__((noinline)) void fn_005afdda(X86 *RECOMP_CTX c) {
    {   /* 005afdda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005afddb MOV ECX,EAX */
    {   /* 005afddd CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afde2u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5afdddu; recomp_jump(c, 0x5afde2u); return;
}
__attribute__((noinline)) void fn_005afde2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005afde2 MOV ESI,EAX */
    {   /* 005afde4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5afde6u; recomp_jump(c, 0x5afdefu); return; }  /* 005afde6 JNE 0x5afdef */
    c->eip = 0x5afde6u; recomp_jump(c, 0x5afde8u); return;
}
__attribute__((noinline)) void fn_005afde8(X86 *RECOMP_CTX c) {
    {   /* 005afde8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afdea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005afdeb ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005afdee RET */
}
__attribute__((noinline)) void fn_005afdef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005afdef MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xad51d4u);  /* 005afdf5 MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005afdfb MOV EAX,dword ptr [ECX] */
    {   /* 005afdfd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afdfe CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5afe04u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5afdfeu; recomp_jump(c, 0x5afe04u); return;
}
__attribute__((noinline)) void fn_005afe04(X86 *RECOMP_CTX c) {
    {   /* 005afe04 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5afe07u; recomp_jump(c, 0x5afde8u); return; }  /* 005afe07 JGE 0x5afde8 */
    c->eip = 0x5afe07u; recomp_jump(c, 0x5afe09u); return;
}
__attribute__((noinline)) void fn_005afe09(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf580u);  /* 005afe09 MOV EAX,dword ptr [0xadf580] */
    c->r[1] = rd32(0xadf658u);  /* 005afe0e MOV ECX,dword ptr [0xadf658] */
    c->r[2] = rd32(0xadf770u);  /* 005afe14 MOV EDX,dword ptr [0xadf770] */
    {   /* 005afe1a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xadea10u);  /* 005afe1b MOV EDI,dword ptr [0xadea10] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 005afe21 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32(0xadf250u);  /* 005afe25 MOV EAX,dword ptr [0xadf250] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 005afe2a MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005afe2e MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005afe34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 005afe35 MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32(c->r[1]);  /* 005afe39 MOV EDX,dword ptr [ECX] */
    {   /* 005afe3b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe3d CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5afe43u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5afe3du; recomp_jump(c, 0x5afe43u); return;
}
__attribute__((noinline)) void fn_005afe43(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afe43 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005afe49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 005afe4a MOV EAX,dword ptr [ECX] */
    {   /* 005afe4c PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe4e CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5afe54u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5afe4eu; recomp_jump(c, 0x5afe54u); return;
}
__attribute__((noinline)) void fn_005afe54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005afe54 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005afe58 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 005afe5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe5d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005afe5e MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005afe64 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe66 CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afe6bu);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x5afe66u; recomp_jump(c, 0x5afe6bu); return;
}
__attribute__((noinline)) void fn_005afe6b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afe6b MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005afe71 MOVZX EAX,AX */
    {   /* 005afe74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe75 CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afe7au);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x5afe75u; recomp_jump(c, 0x5afe7au); return;
}
__attribute__((noinline)) void fn_005afe7a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 005afe7a MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 005afe7e MOVZX ECX,AX */
    {   /* 005afe81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe82 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afe83 CALL 0x53c8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afe88u);
        recomp_call(c, 0x53c8d0u);
    }
    c->eip = 0x5afe83u; recomp_jump(c, 0x5afe88u); return;
}
__attribute__((noinline)) void fn_005afe88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afe88 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005afe8e ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[7] = c->r[0];  /* 005afe91 MOV EDI,EAX */
    {   /* 005afe93 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005afe95 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005afe99 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afe9eu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5afe99u; recomp_jump(c, 0x5afe9eu); return;
}
__attribute__((noinline)) void fn_005afe9e(X86 *RECOMP_CTX c) {
    {   /* 005afe9e CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5afea1u; recomp_jump(c, 0x5afeb4u); return; }  /* 005afea1 JNE 0x5afeb4 */
    c->eip = 0x5afea1u; recomp_jump(c, 0x5afea3u); return;
}
__attribute__((noinline)) void fn_005afea3(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005afea3 FILD dword ptr [ESP + 0x10] */
    {   /* 005afea7 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005afead CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afeb2u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5afeadu; recomp_jump(c, 0x5afeb2u); return;
}
__attribute__((noinline)) void fn_005afeb2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005afeb2 MOV EDI,EAX */
    c->eip = 0x5afeb2u; recomp_jump(c, 0x5afeb4u); return;
}
__attribute__((noinline)) void fn_005afeb4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afeb4 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005afeba CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5afebfu);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x5afebau; recomp_jump(c, 0x5afebfu); return;
}
__attribute__((noinline)) void fn_005afebf(X86 *RECOMP_CTX c) {
    {   /* 005afebf CMP EAX,EDI */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5afec1u; recomp_jump(c, 0x5afecbu); return; }  /* 005afec1 JGE 0x5afecb */
    c->eip = 0x5afec1u; recomp_jump(c, 0x5afec3u); return;
}
__attribute__((noinline)) void fn_005afec3(X86 *RECOMP_CTX c) {
    {   /* 005afec3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005afec4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005afec6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005afec7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005afeca RET */
}
__attribute__((noinline)) void fn_005afecb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005afecb MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xadefc8u);  /* 005afed1 MOV EAX,dword ptr [0xadefc8] */
    c->r[2] = rd32(c->r[1]);  /* 005afed6 MOV EDX,dword ptr [ECX] */
    {   /* 005afed8 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005afeda MOV dword ptr [ESP + 0x14],EAX */
    c->r[7] = c->r[1];  /* 005afede MOV EDI,ECX */
    c->r[6] = c->r[1];  /* 005afee0 MOV ESI,ECX */
    {   /* 005afee2 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5afee8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5afee2u; recomp_jump(c, 0x5afee8u); return;
}
__attribute__((noinline)) void fn_005afee8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005afee8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005afeee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 005afeef MOV EAX,dword ptr [ECX] */
    {   /* 005afef1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afef3 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5afef9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5afef3u; recomp_jump(c, 0x5afef9u); return;
}
__attribute__((noinline)) void fn_005afef9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005afef9 MOV EDX,dword ptr [EDI] */
    {   /* 005afefb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005afefc PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005afefe MOV ECX,EDI */
    {   /* 005aff00 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5aff06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aff00u; recomp_jump(c, 0x5aff06u); return;
}
__attribute__((noinline)) void fn_005aff06(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005aff06 MOV EDX,dword ptr [ESI] */
    {   /* 005aff08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005aff09 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005aff0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad51d4u);  /* 005aff0e MOV EAX,dword ptr [0xad51d4] */
    {   /* 005aff13 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005aff14 MOV ECX,ESI */
    {   /* 005aff16 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5aff1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aff16u; recomp_jump(c, 0x5aff1cu); return;
}
__attribute__((noinline)) void fn_005aff1c(X86 *RECOMP_CTX c) {
    {   /* 005aff1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aff1d CALL 0x53c910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aff22u);
        recomp_call(c, 0x53c910u);
    }
    c->eip = 0x5aff1du; recomp_jump(c, 0x5aff22u); return;
}
__attribute__((noinline)) void fn_005aff22(X86 *RECOMP_CTX c) {
    {   /* 005aff22 ADD ESP,0x14 */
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
    {   /* 005aff25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aff27 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005aff28 SETNE AL */
    {   /* 005aff2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005aff2c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aff2f RET */
}
__attribute__((noinline)) void fn_005aff30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xbcu));  /* 005aff30 MOV ECX,dword ptr [ECX + 0xbc] */
    {   /* 005aff36 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aff3b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aff40u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aff3bu; recomp_jump(c, 0x5aff40u); return;
}
__attribute__((noinline)) void fn_005aff40(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005aff40 FLD float ptr [0x9f5b50] */
    {   /* 005aff46 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005aff48 FNSTSW AX */
    {   /* 005aff4a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5aff4du; recomp_jump(c, 0x5aff54u); return; }  /* 005aff4d JP 0x5aff54 */
    c->eip = 0x5aff4du; recomp_jump(c, 0x5aff4fu); return;
}
__attribute__((noinline)) void fn_005aff4f(X86 *RECOMP_CTX c) {
    c->eip = 0x5aff4fu; recomp_jump(c, 0x5af9b0u); return;  /* 005aff4f JMP 0x5af9b0 */
}
__attribute__((noinline)) void fn_005aff54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aff54 RET */
}
__attribute__((noinline)) void fn_005aff60(X86 *RECOMP_CTX c) {
    {   /* 005aff60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005aff61 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005aff63 MOV ECX,dword ptr [ESI + 0xc0] */
    {   /* 005aff69 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aff6e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aff73u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aff6eu; recomp_jump(c, 0x5aff73u); return;
}
__attribute__((noinline)) void fn_005aff73(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005aff73 FLD float ptr [0x9f5b50] */
    {   /* 005aff79 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005aff7b FNSTSW AX */
    {   /* 005aff7d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5aff80u; recomp_jump(c, 0x5affaau); return; }  /* 005aff80 JP 0x5affaa */
    c->eip = 0x5aff80u; recomp_jump(c, 0x5aff82u); return;
}
__attribute__((noinline)) void fn_005aff82(X86 *RECOMP_CTX c) {
    {   /* 005aff82 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aff84 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aff89u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5aff84u; recomp_jump(c, 0x5aff89u); return;
}
__attribute__((noinline)) void fn_005aff89(X86 *RECOMP_CTX c) {
    {   /* 005aff89 ADD ESP,0x4 */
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
    {   /* 005aff8c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005aff8e MOV ECX,ESI */
    {   /* 005aff90 CALL 0x5afb30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aff95u);
        recomp_call(c, 0x5afb30u);
    }
    c->eip = 0x5aff90u; recomp_jump(c, 0x5aff95u); return;
}
__attribute__((noinline)) void fn_005aff95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005aff95 MOV ECX,dword ptr [ESI + 0xc0] */
    {   /* 005aff9b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005affa0 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005affa5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5affaau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5affa5u; recomp_jump(c, 0x5affaau); return;
}
__attribute__((noinline)) void fn_005affaa(X86 *RECOMP_CTX c) {
    {   /* 005affaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005affab RET */
}
__attribute__((noinline)) void fn_005affb0(X86 *RECOMP_CTX c) {
    {   /* 005affb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005affb1 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005affb6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5affbbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5affb6u; recomp_jump(c, 0x5affbbu); return;
}
__attribute__((noinline)) void fn_005affbb(X86 *RECOMP_CTX c) {
    {   /* 005affbb ADD ESP,0x4 */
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
    {   /* 005affbe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5affc0u; recomp_jump(c, 0x5b006au); return; }  /* 005affc0 JE 0x5b006a */
    c->eip = 0x5affc0u; recomp_jump(c, 0x5affc6u); return;
}
__attribute__((noinline)) void fn_005affc6(X86 *RECOMP_CTX c) {
    {   /* 005affc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005affc7 MOV ECX,EAX */
    {   /* 005affc9 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5affceu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5affc9u; recomp_jump(c, 0x5affceu); return;
}
__attribute__((noinline)) void fn_005affce(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005affce MOV ESI,EAX */
    {   /* 005affd0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5affd2u; recomp_jump(c, 0x5b0069u); return; }  /* 005affd2 JE 0x5b0069 */
    c->eip = 0x5affd2u; recomp_jump(c, 0x5affd8u); return;
}
__attribute__((noinline)) void fn_005affd8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 005affd8 MOV ECX,dword ptr [ESI + 0x98] */
    {   /* 005affde PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005affe3 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5affe8u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5affe3u; recomp_jump(c, 0x5affe8u); return;
}
__attribute__((noinline)) void fn_005affe8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005affe8 FLD float ptr [0x9f5b50] */
    {   /* 005affee FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005afff0 FNSTSW AX */
    {   /* 005afff2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5afff5u; recomp_jump(c, 0x5afffeu); return; }  /* 005afff5 JP 0x5afffe */
    c->eip = 0x5afff5u; recomp_jump(c, 0x5afff7u); return;
}
__attribute__((noinline)) void fn_005afff7(X86 *RECOMP_CTX c) {
    c->r[1] = 0x1u;  /* 005afff7 MOV ECX,0x1 */
    c->eip = 0x5afffcu; recomp_jump(c, 0x5b0000u); return;  /* 005afffc JMP 0x5b0000 */
}
__attribute__((noinline)) void fn_005afffe(X86 *RECOMP_CTX c) {
    {   /* 005afffe XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5afffeu; recomp_jump(c, 0x5b0000u); return;
}
bool unit_005af581(X86* c, uint32_t va) {
    switch (va) {
    case 0x5af581: fn_005af581(c); return true;
    case 0x5af585: fn_005af585(c); return true;
    case 0x5af597: fn_005af597(c); return true;
    case 0x5af59c: fn_005af59c(c); return true;
    case 0x5af5a3: fn_005af5a3(c); return true;
    case 0x5af5b5: fn_005af5b5(c); return true;
    case 0x5af5bf: fn_005af5bf(c); return true;
    case 0x5af5c9: fn_005af5c9(c); return true;
    case 0x5af5cd: fn_005af5cd(c); return true;
    case 0x5af5df: fn_005af5df(c); return true;
    case 0x5af5e8: fn_005af5e8(c); return true;
    case 0x5af5ed: fn_005af5ed(c); return true;
    case 0x5af5f6: fn_005af5f6(c); return true;
    case 0x5af5fd: fn_005af5fd(c); return true;
    case 0x5af604: fn_005af604(c); return true;
    case 0x5af60c: fn_005af60c(c); return true;
    case 0x5af620: fn_005af620(c); return true;
    case 0x5af62d: fn_005af62d(c); return true;
    case 0x5af638: fn_005af638(c); return true;
    case 0x5af63f: fn_005af63f(c); return true;
    case 0x5af647: fn_005af647(c); return true;
    case 0x5af65b: fn_005af65b(c); return true;
    case 0x5af666: fn_005af666(c); return true;
    case 0x5af66f: fn_005af66f(c); return true;
    case 0x5af67d: fn_005af67d(c); return true;
    case 0x5af687: fn_005af687(c); return true;
    case 0x5af68f: fn_005af68f(c); return true;
    case 0x5af694: fn_005af694(c); return true;
    case 0x5af698: fn_005af698(c); return true;
    case 0x5af69d: fn_005af69d(c); return true;
    case 0x5af6ab: fn_005af6ab(c); return true;
    case 0x5af6b0: fn_005af6b0(c); return true;
    case 0x5af6b7: fn_005af6b7(c); return true;
    case 0x5af6be: fn_005af6be(c); return true;
    case 0x5af6c3: fn_005af6c3(c); return true;
    case 0x5af6d1: fn_005af6d1(c); return true;
    case 0x5af6d6: fn_005af6d6(c); return true;
    case 0x5af6db: fn_005af6db(c); return true;
    case 0x5af6df: fn_005af6df(c); return true;
    case 0x5af6e4: fn_005af6e4(c); return true;
    case 0x5af6f2: fn_005af6f2(c); return true;
    case 0x5af6f7: fn_005af6f7(c); return true;
    case 0x5af6fc: fn_005af6fc(c); return true;
    case 0x5af700: fn_005af700(c); return true;
    case 0x5af705: fn_005af705(c); return true;
    case 0x5af72e: fn_005af72e(c); return true;
    case 0x5af73f: fn_005af73f(c); return true;
    case 0x5af750: fn_005af750(c); return true;
    case 0x5af758: fn_005af758(c); return true;
    case 0x5af7d0: fn_005af7d0(c); return true;
    case 0x5af7e0: fn_005af7e0(c); return true;
    case 0x5af7f0: fn_005af7f0(c); return true;
    case 0x5af7f9: fn_005af7f9(c); return true;
    case 0x5af806: fn_005af806(c); return true;
    case 0x5af80b: fn_005af80b(c); return true;
    case 0x5af818: fn_005af818(c); return true;
    case 0x5af81d: fn_005af81d(c); return true;
    case 0x5af82a: fn_005af82a(c); return true;
    case 0x5af82f: fn_005af82f(c); return true;
    case 0x5af83c: fn_005af83c(c); return true;
    case 0x5af841: fn_005af841(c); return true;
    case 0x5af84e: fn_005af84e(c); return true;
    case 0x5af853: fn_005af853(c); return true;
    case 0x5af860: fn_005af860(c); return true;
    case 0x5af865: fn_005af865(c); return true;
    case 0x5af872: fn_005af872(c); return true;
    case 0x5af877: fn_005af877(c); return true;
    case 0x5af884: fn_005af884(c); return true;
    case 0x5af889: fn_005af889(c); return true;
    case 0x5af896: fn_005af896(c); return true;
    case 0x5af89b: fn_005af89b(c); return true;
    case 0x5af8a8: fn_005af8a8(c); return true;
    case 0x5af8ad: fn_005af8ad(c); return true;
    case 0x5af8ba: fn_005af8ba(c); return true;
    case 0x5af8bf: fn_005af8bf(c); return true;
    case 0x5af8cc: fn_005af8cc(c); return true;
    case 0x5af8d1: fn_005af8d1(c); return true;
    case 0x5af8de: fn_005af8de(c); return true;
    case 0x5af8e3: fn_005af8e3(c); return true;
    case 0x5af8f0: fn_005af8f0(c); return true;
    case 0x5af8f5: fn_005af8f5(c); return true;
    case 0x5af902: fn_005af902(c); return true;
    case 0x5af907: fn_005af907(c); return true;
    case 0x5af914: fn_005af914(c); return true;
    case 0x5af919: fn_005af919(c); return true;
    case 0x5af926: fn_005af926(c); return true;
    case 0x5af92b: fn_005af92b(c); return true;
    case 0x5af938: fn_005af938(c); return true;
    case 0x5af93d: fn_005af93d(c); return true;
    case 0x5af947: fn_005af947(c); return true;
    case 0x5af94c: fn_005af94c(c); return true;
    case 0x5af956: fn_005af956(c); return true;
    case 0x5af95b: fn_005af95b(c); return true;
    case 0x5af965: fn_005af965(c); return true;
    case 0x5af96a: fn_005af96a(c); return true;
    case 0x5af971: fn_005af971(c); return true;
    case 0x5af980: fn_005af980(c); return true;
    case 0x5af989: fn_005af989(c); return true;
    case 0x5af9b0: fn_005af9b0(c); return true;
    case 0x5af9bb: fn_005af9bb(c); return true;
    case 0x5af9c8: fn_005af9c8(c); return true;
    case 0x5af9d0: fn_005af9d0(c); return true;
    case 0x5af9da: fn_005af9da(c); return true;
    case 0x5af9f9: fn_005af9f9(c); return true;
    case 0x5afa00: fn_005afa00(c); return true;
    case 0x5afa0a: fn_005afa0a(c); return true;
    case 0x5afa24: fn_005afa24(c); return true;
    case 0x5afa2a: fn_005afa2a(c); return true;
    case 0x5afa33: fn_005afa33(c); return true;
    case 0x5afa37: fn_005afa37(c); return true;
    case 0x5afa41: fn_005afa41(c); return true;
    case 0x5afa48: fn_005afa48(c); return true;
    case 0x5afa5a: fn_005afa5a(c); return true;
    case 0x5afa63: fn_005afa63(c); return true;
    case 0x5afa74: fn_005afa74(c); return true;
    case 0x5afa7f: fn_005afa7f(c); return true;
    case 0x5afa84: fn_005afa84(c); return true;
    case 0x5afa8b: fn_005afa8b(c); return true;
    case 0x5afa94: fn_005afa94(c); return true;
    case 0x5afaa5: fn_005afaa5(c); return true;
    case 0x5afaa6: fn_005afaa6(c); return true;
    case 0x5afab0: fn_005afab0(c); return true;
    case 0x5afac0: fn_005afac0(c); return true;
    case 0x5afadd: fn_005afadd(c); return true;
    case 0x5afb1c: fn_005afb1c(c); return true;
    case 0x5afb30: fn_005afb30(c); return true;
    case 0x5afb43: fn_005afb43(c); return true;
    case 0x5afb57: fn_005afb57(c); return true;
    case 0x5afb69: fn_005afb69(c); return true;
    case 0x5afb71: fn_005afb71(c); return true;
    case 0x5afb7c: fn_005afb7c(c); return true;
    case 0x5afb8a: fn_005afb8a(c); return true;
    case 0x5afb9e: fn_005afb9e(c); return true;
    case 0x5afbb2: fn_005afbb2(c); return true;
    case 0x5afbc6: fn_005afbc6(c); return true;
    case 0x5afbd8: fn_005afbd8(c); return true;
    case 0x5afbe5: fn_005afbe5(c); return true;
    case 0x5afbeb: fn_005afbeb(c); return true;
    case 0x5afc60: fn_005afc60(c); return true;
    case 0x5afc83: fn_005afc83(c); return true;
    case 0x5afc8c: fn_005afc8c(c); return true;
    case 0x5afc9b: fn_005afc9b(c); return true;
    case 0x5afca2: fn_005afca2(c); return true;
    case 0x5afca7: fn_005afca7(c); return true;
    case 0x5afcae: fn_005afcae(c); return true;
    case 0x5afcb6: fn_005afcb6(c); return true;
    case 0x5afcc9: fn_005afcc9(c); return true;
    case 0x5afce0: fn_005afce0(c); return true;
    case 0x5afcea: fn_005afcea(c); return true;
    case 0x5afcf1: fn_005afcf1(c); return true;
    case 0x5afcfa: fn_005afcfa(c); return true;
    case 0x5afd03: fn_005afd03(c); return true;
    case 0x5afd0c: fn_005afd0c(c); return true;
    case 0x5afd19: fn_005afd19(c); return true;
    case 0x5afd1e: fn_005afd1e(c); return true;
    case 0x5afd2b: fn_005afd2b(c); return true;
    case 0x5afd30: fn_005afd30(c); return true;
    case 0x5afd39: fn_005afd39(c); return true;
    case 0x5afd42: fn_005afd42(c); return true;
    case 0x5afd60: fn_005afd60(c); return true;
    case 0x5afd6b: fn_005afd6b(c); return true;
    case 0x5afd76: fn_005afd76(c); return true;
    case 0x5afd7d: fn_005afd7d(c); return true;
    case 0x5afd84: fn_005afd84(c); return true;
    case 0x5afd8b: fn_005afd8b(c); return true;
    case 0x5afd92: fn_005afd92(c); return true;
    case 0x5afd97: fn_005afd97(c); return true;
    case 0x5afda3: fn_005afda3(c); return true;
    case 0x5afdac: fn_005afdac(c); return true;
    case 0x5afdc0: fn_005afdc0(c); return true;
    case 0x5afdcd: fn_005afdcd(c); return true;
    case 0x5afdd4: fn_005afdd4(c); return true;
    case 0x5afdda: fn_005afdda(c); return true;
    case 0x5afde2: fn_005afde2(c); return true;
    case 0x5afde8: fn_005afde8(c); return true;
    case 0x5afdef: fn_005afdef(c); return true;
    case 0x5afe04: fn_005afe04(c); return true;
    case 0x5afe09: fn_005afe09(c); return true;
    case 0x5afe43: fn_005afe43(c); return true;
    case 0x5afe54: fn_005afe54(c); return true;
    case 0x5afe6b: fn_005afe6b(c); return true;
    case 0x5afe7a: fn_005afe7a(c); return true;
    case 0x5afe88: fn_005afe88(c); return true;
    case 0x5afe9e: fn_005afe9e(c); return true;
    case 0x5afea3: fn_005afea3(c); return true;
    case 0x5afeb2: fn_005afeb2(c); return true;
    case 0x5afeb4: fn_005afeb4(c); return true;
    case 0x5afebf: fn_005afebf(c); return true;
    case 0x5afec3: fn_005afec3(c); return true;
    case 0x5afecb: fn_005afecb(c); return true;
    case 0x5afee8: fn_005afee8(c); return true;
    case 0x5afef9: fn_005afef9(c); return true;
    case 0x5aff06: fn_005aff06(c); return true;
    case 0x5aff1c: fn_005aff1c(c); return true;
    case 0x5aff22: fn_005aff22(c); return true;
    case 0x5aff30: fn_005aff30(c); return true;
    case 0x5aff40: fn_005aff40(c); return true;
    case 0x5aff4f: fn_005aff4f(c); return true;
    case 0x5aff54: fn_005aff54(c); return true;
    case 0x5aff60: fn_005aff60(c); return true;
    case 0x5aff73: fn_005aff73(c); return true;
    case 0x5aff82: fn_005aff82(c); return true;
    case 0x5aff89: fn_005aff89(c); return true;
    case 0x5aff95: fn_005aff95(c); return true;
    case 0x5affaa: fn_005affaa(c); return true;
    case 0x5affb0: fn_005affb0(c); return true;
    case 0x5affbb: fn_005affbb(c); return true;
    case 0x5affc6: fn_005affc6(c); return true;
    case 0x5affce: fn_005affce(c); return true;
    case 0x5affd8: fn_005affd8(c); return true;
    case 0x5affe8: fn_005affe8(c); return true;
    case 0x5afff7: fn_005afff7(c); return true;
    case 0x5afffe: fn_005afffe(c); return true;
    default: return false;
    }
}
