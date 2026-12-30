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
__attribute__((noinline)) void fn_0075f582(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0075f582 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0075f586 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0075f58a ADD ESP,0x8 */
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
    {   /* 0075f58d CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0075f58f MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x75f593u; recomp_jump(c, 0x75f5a3u); return; }  /* 0075f593 JB 0x75f5a3 */
    c->eip = 0x75f593u; recomp_jump(c, 0x75f595u); return;
}
__attribute__((noinline)) void fn_0075f595(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0075f595 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0075f599 ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 0075f59b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075f59c MOV ECX,ESI */
    {   /* 0075f59e CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f5a3u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x75f59eu; recomp_jump(c, 0x75f5a3u); return;
}
__attribute__((noinline)) void fn_0075f5a3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0075f5a3 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0075f5a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f5a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075f5a9 MOV ECX,ESI */
    {   /* 0075f5ab CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f5b0u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x75f5abu; recomp_jump(c, 0x75f5b0u); return;
}
__attribute__((noinline)) void fn_0075f5b0(X86 *RECOMP_CTX c) {
    {   /* 0075f5b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f5b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f5b2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f5b3 RET 0x4 */
}
__attribute__((noinline)) void fn_0075f5c0(X86 *RECOMP_CTX c) {
    c->eip = 0x75f5c0u; recomp_jump(c, 0x7af4b0u); return;  /* 0075f5c0 JMP 0x7af4b0 */
}
__attribute__((noinline)) void fn_0075f5d0(X86 *RECOMP_CTX c) {
    {   /* 0075f5d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f5d1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0075f5d2 MOV BL,byte ptr [ESP + 0xc] */
    {   /* 0075f5d6 TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f5d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f5da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0075f5db MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x75f5ddu; recomp_jump(c, 0x75f639u); return; }  /* 0075f5dd JE 0x75f639 */
    c->eip = 0x75f5ddu; recomp_jump(c, 0x75f5dfu); return;
}
__attribute__((noinline)) void fn_0075f5df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xfffffffcu));  /* 0075f5df MOV EAX,dword ptr [EDI + -0x4] */
    {   /* 0075f5e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0xfffffffcu);  /* 0075f5e3 LEA EBP,dword ptr [EDI + -0x4] */
    c->r[7] = (c->r[7] + c->r[0] * 4u);  /* 0075f5e6 LEA EDI,dword ptr [EDI + EAX*0x4] */
    {   /* 0075f5e9 DEC EAX */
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
    if (c->eflags_sf) { c->eip = 0x75f5eau; recomp_jump(c, 0x75f621u); return; }  /* 0075f5ea JS 0x75f621 */
    c->eip = 0x75f5eau; recomp_jump(c, 0x75f5ecu); return;
}
__attribute__((noinline)) void fn_0075f5ec(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x9eb07cu);  /* 0075f5ec MOV EBX,dword ptr [0x9eb07c] */
    {   /* 0075f5f2 INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0075f5f3 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x75f5f3u; recomp_jump(c, 0x75f5f7u); return;
}
__attribute__((noinline)) void fn_0075f5f7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xfffffffcu));  /* 0075f5f7 MOV ESI,dword ptr [EDI + -0x4] */
    {   /* 0075f5fa SUB EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f5fd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f5ffu; recomp_jump(c, 0x75f617u); return; }  /* 0075f5ff JE 0x75f617 */
    c->eip = 0x75f5ffu; recomp_jump(c, 0x75f601u); return;
}
__attribute__((noinline)) void fn_0075f601(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0075f601 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0075f604 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f605 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x75f607u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75f605u; recomp_jump(c, 0x75f607u); return;
}
__attribute__((noinline)) void fn_0075f607(X86 *RECOMP_CTX c) {
    {   /* 0075f607 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75f609u; recomp_jump(c, 0x75f617u); return; }  /* 0075f609 JNE 0x75f617 */
    c->eip = 0x75f609u; recomp_jump(c, 0x75f60bu); return;
}
__attribute__((noinline)) void fn_0075f60b(X86 *RECOMP_CTX c) {
    {   /* 0075f60b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f60du; recomp_jump(c, 0x75f617u); return; }  /* 0075f60d JE 0x75f617 */
    c->eip = 0x75f60du; recomp_jump(c, 0x75f60fu); return;
}
__attribute__((noinline)) void fn_0075f60f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0075f60f MOV EDX,dword ptr [ESI] */
    {   /* 0075f611 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075f613 MOV ECX,ESI */
    {   /* 0075f615 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x75f617u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75f615u; recomp_jump(c, 0x75f617u); return;
}
__attribute__((noinline)) void fn_0075f617(X86 *RECOMP_CTX c) {
    {   /* 0075f617 DEC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75f61bu; recomp_jump(c, 0x75f5f7u); return; }  /* 0075f61b JNE 0x75f5f7 */
    c->eip = 0x75f61bu; recomp_jump(c, 0x75f61du); return;
}
__attribute__((noinline)) void fn_0075f61d(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0075f61d MOV BL,byte ptr [ESP + 0x18] */
    c->eip = 0x75f61du; recomp_jump(c, 0x75f621u); return;
}
__attribute__((noinline)) void fn_0075f621(X86 *RECOMP_CTX c) {
    {   /* 0075f621 TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f624u; recomp_jump(c, 0x75f62fu); return; }  /* 0075f624 JE 0x75f62f */
    c->eip = 0x75f624u; recomp_jump(c, 0x75f626u); return;
}
__attribute__((noinline)) void fn_0075f626(X86 *RECOMP_CTX c) {
    {   /* 0075f626 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f627 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f62cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x75f627u; recomp_jump(c, 0x75f62cu); return;
}
__attribute__((noinline)) void fn_0075f62c(X86 *RECOMP_CTX c) {
    {   /* 0075f62c ADD ESP,0x4 */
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
    c->eip = 0x75f62cu; recomp_jump(c, 0x75f62fu); return;
}
__attribute__((noinline)) void fn_0075f62f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0075f62f MOV EAX,EBP */
    {   /* 0075f631 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075f632 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f633 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f634 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075f635 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f636 RET 0x4 */
}
__attribute__((noinline)) void fn_0075f639(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0075f639 MOV ESI,dword ptr [EDI] */
    {   /* 0075f63b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f63du; recomp_jump(c, 0x75f659u); return; }  /* 0075f63d JE 0x75f659 */
    c->eip = 0x75f63du; recomp_jump(c, 0x75f63fu); return;
}
__attribute__((noinline)) void fn_0075f63f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0075f63f LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0075f642 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f643 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x75f649u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75f643u; recomp_jump(c, 0x75f649u); return;
}
__attribute__((noinline)) void fn_0075f649(X86 *RECOMP_CTX c) {
    {   /* 0075f649 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75f64bu; recomp_jump(c, 0x75f659u); return; }  /* 0075f64b JNE 0x75f659 */
    c->eip = 0x75f64bu; recomp_jump(c, 0x75f64du); return;
}
__attribute__((noinline)) void fn_0075f64d(X86 *RECOMP_CTX c) {
    {   /* 0075f64d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f64fu; recomp_jump(c, 0x75f659u); return; }  /* 0075f64f JE 0x75f659 */
    c->eip = 0x75f64fu; recomp_jump(c, 0x75f651u); return;
}
__attribute__((noinline)) void fn_0075f651(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0075f651 MOV EDX,dword ptr [ESI] */
    {   /* 0075f653 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075f655 MOV ECX,ESI */
    {   /* 0075f657 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x75f659u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75f657u; recomp_jump(c, 0x75f659u); return;
}
__attribute__((noinline)) void fn_0075f659(X86 *RECOMP_CTX c) {
    {   /* 0075f659 TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f65cu; recomp_jump(c, 0x75f667u); return; }  /* 0075f65c JE 0x75f667 */
    c->eip = 0x75f65cu; recomp_jump(c, 0x75f65eu); return;
}
__attribute__((noinline)) void fn_0075f65e(X86 *RECOMP_CTX c) {
    {   /* 0075f65e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f65f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f664u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x75f65fu; recomp_jump(c, 0x75f664u); return;
}
__attribute__((noinline)) void fn_0075f664(X86 *RECOMP_CTX c) {
    {   /* 0075f664 ADD ESP,0x4 */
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
    c->eip = 0x75f664u; recomp_jump(c, 0x75f667u); return;
}
__attribute__((noinline)) void fn_0075f667(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0075f667 MOV EAX,EDI */
    {   /* 0075f669 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f66a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f66b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075f66c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f66d RET 0x4 */
}
__attribute__((noinline)) void fn_0075f670(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0075f670 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0075f674 SUB ESP,0xec */
        uint32_t a_ = c->r[4], b_ = 0xecu;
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
    {   /* 0075f67a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f67c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0075f67d MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x75f67fu; recomp_jump(c, 0x75f86cu); return; }  /* 0075f67f JE 0x75f86c */
    c->eip = 0x75f67fu; recomp_jump(c, 0x75f685u); return;
}
__attribute__((noinline)) void fn_0075f685(X86 *RECOMP_CTX c) {
    {   /* 0075f685 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f686 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x14cu);  /* 0075f687 LEA ESI,dword ptr [EAX + 0x14c] */
    c->r[1] = 0xdu;  /* 0075f68d MOV ECX,0xd */
    c->r[7] = (c->r[4] + 0x5cu);  /* 0075f692 LEA EDI,dword ptr [ESP + 0x5c] */
    rep_movsd(c);  /* 0075f696 MOVSD.REP */
    c->r[6] = rd32((c->r[3] + 0x10u));  /* 0075f698 MOV ESI,dword ptr [EBX + 0x10] */
    {   /* 0075f69b ADD ESI,0x14c */
        uint32_t a_ = c->r[6], b_ = 0x14cu;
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
    c->r[1] = 0xdu;  /* 0075f6a1 MOV ECX,0xd */
    c->r[7] = (c->r[4] + 0x90u);  /* 0075f6a6 LEA EDI,dword ptr [ESP + 0x90] */
    c->r[0] = (c->r[4] + 0xc4u);  /* 0075f6ad LEA EAX,dword ptr [ESP + 0xc4] */
    rep_movsd(c);  /* 0075f6b4 MOVSD.REP */
    {   /* 0075f6b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x94u);  /* 0075f6b7 LEA ECX,dword ptr [ESP + 0x94] */
    {   /* 0075f6be CALL 0x7305c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f6c3u);
        recomp_call(c, 0x7305c0u);
    }
    c->eip = 0x75f6beu; recomp_jump(c, 0x75f6c3u); return;
}
__attribute__((noinline)) void fn_0075f6c3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x5cu);  /* 0075f6c3 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 0075f6c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0075f6c8 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0075f6cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xccu);  /* 0075f6cd LEA ECX,dword ptr [ESP + 0xcc] */
    {   /* 0075f6d4 CALL 0x532410 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f6d9u);
        recomp_call(c, 0x532410u);
    }
    c->eip = 0x75f6d4u; recomp_jump(c, 0x75f6d9u); return;
}
__attribute__((noinline)) void fn_0075f6d9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x100u));  /* 0075f6d9 MOV ESI,dword ptr [ESP + 0x100] */
    {   /* 0075f6e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0075f6e1 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0075f6e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0075f6e6 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0075f6ea CALL 0x5323b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f6efu);
        recomp_call(c, 0x5323b0u);
    }
    c->eip = 0x75f6eau; recomp_jump(c, 0x75f6efu); return;
}
__attribute__((noinline)) void fn_0075f6ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0075f6ef MOV ECX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0075f6f1 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0075f6f3 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0075f6f6 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0075f6f9 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0075f6fc MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32((c->r[3] + 0x70u));  /* 0075f6ff MOV EAX,dword ptr [EBX + 0x70] */
    {   /* 0075f702 SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f705u; recomp_jump(c, 0x75f844u); return; }  /* 0075f705 JE 0x75f844 */
    c->eip = 0x75f705u; recomp_jump(c, 0x75f70bu); return;
}
__attribute__((noinline)) void fn_0075f70b(X86 *RECOMP_CTX c) {
    {   /* 0075f70b DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x75f70cu; recomp_jump(c, 0x75f7a2u); return; }  /* 0075f70c JE 0x75f7a2 */
    c->eip = 0x75f70cu; recomp_jump(c, 0x75f712u); return;
}
__attribute__((noinline)) void fn_0075f712(X86 *RECOMP_CTX c) {
    {   /* 0075f712 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x75f713u; recomp_jump(c, 0x75f86au); return; }  /* 0075f713 JNE 0x75f86a */
    c->eip = 0x75f713u; recomp_jump(c, 0x75f719u); return;
}
__attribute__((noinline)) void fn_0075f719(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x78u);  /* 0075f719 LEA ECX,dword ptr [EBX + 0x78] */
    {   /* 0075f71c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0075f71d LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0075f721 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0075f722 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0075f726 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f72bu);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x75f726u; recomp_jump(c, 0x75f72bu); return;
}
__attribute__((noinline)) void fn_0075f72b(X86 *RECOMP_CTX c) {
    {   /* 0075f72b CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f730u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x75f72bu; recomp_jump(c, 0x75f730u); return;
}
__attribute__((noinline)) void fn_0075f730(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0075f730 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0075f734 FILD dword ptr [ESP + 0xc] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0075f738 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0075f73c FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f742 FSUB float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0075f748 FMUL float ptr [EBX + 0x1c] */
        double v_ = (double)rdf32((c->r[3] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f74b FADD float ptr [EBX + 0x18] */
        double v_ = (double)rdf32((c->r[3] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0075f74e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075f752 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f757u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x75f752u; recomp_jump(c, 0x75f757u); return;
}
__attribute__((noinline)) void fn_0075f757(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x104u));  /* 0075f757 MOV EAX,dword ptr [ESP + 0x104] */
    fdrop(c);  /* 0075f75e FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0075f760 FLD float ptr [ESP + 0x1c] */
    {   /* 0075f764 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f765 FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f769 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f76a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075f76b FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0075f76f MOV ECX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0075f773 FLD float ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0075f777 MOV dword ptr [EAX],ECX */
    {   /* 0075f779 FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f77c FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0075f780 MOV EDX,dword ptr [ESP + 0x8] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0075f784 FLD float ptr [ESP + 0x18] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0075f788 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0075f78b FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f78e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0075f792 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0075f796 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0075f799 ADD ESP,0xec */
        uint32_t a_ = c->r[4], b_ = 0xecu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0075f79f RET 0xc */
}
__attribute__((noinline)) void fn_0075f7a2(X86 *RECOMP_CTX c) {
    {   /* 0075f7a2 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f7a7u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x75f7a2u; recomp_jump(c, 0x75f7a7u); return;
}
__attribute__((noinline)) void fn_0075f7a7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x104u));  /* 0075f7a7 MOV ESI,dword ptr [ESP + 0x104] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0075f7ae MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0075f7b2 FILD dword ptr [ESP + 0xc] */
    {   /* 0075f7b6 FMUL float ptr [0x9f91f8] */
        double v_ = (double)rdf32(0x9f91f8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f7bc FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0075f7c2 FSTP float ptr [ESI] */
        wrf32(c->r[6], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075f7c4 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f7c9u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x75f7c4u; recomp_jump(c, 0x75f7c9u); return;
}
__attribute__((noinline)) void fn_0075f7c9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0075f7c9 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0075f7cd FILD dword ptr [ESP + 0xc] */
    {   /* 0075f7d1 FMUL float ptr [0x9f91f8] */
        double v_ = (double)rdf32(0x9f91f8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f7d7 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0075f7dd FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075f7e0 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f7e5u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x75f7e0u; recomp_jump(c, 0x75f7e5u); return;
}
__attribute__((noinline)) void fn_0075f7e5(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0075f7e5 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0075f7e9 FILD dword ptr [ESP + 0xc] */
    c->r[1] = c->r[6];  /* 0075f7ed MOV ECX,ESI */
    {   /* 0075f7ef FMUL float ptr [0x9f91f8] */
        double v_ = (double)rdf32(0x9f91f8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f7f5 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0075f7fb FSTP float ptr [ESI + 0x8] */
        wrf32((c->r[6] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075f7fe CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f803u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x75f7feu; recomp_jump(c, 0x75f803u); return;
}
__attribute__((noinline)) void fn_0075f803(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0075f803 FSTP ST0 */
    {   /* 0075f805 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f80au);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x75f805u; recomp_jump(c, 0x75f80au); return;
}
__attribute__((noinline)) void fn_0075f80a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0075f80a MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0075f80e FILD dword ptr [ESP + 0xc] */
    {   /* 0075f812 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f813 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f819 FSUB float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0075f81f FMUL float ptr [EBX + 0x1c] */
        double v_ = (double)rdf32((c->r[3] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f822 FADD float ptr [EBX + 0x18] */
        double v_ = (double)rdf32((c->r[3] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 0075f825 FLD ST0 */
    {   /* 0075f827 FMUL float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f829 FSTP float ptr [ESI] */
        wrf32(c->r[6], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0075f82b FLD ST0 */
    {   /* 0075f82d FMUL float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f830 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075f833 FMUL float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075f836 FSTP float ptr [ESI + 0x8] */
        wrf32((c->r[6] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075f839 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f83a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075f83b ADD ESP,0xec */
        uint32_t a_ = c->r[4], b_ = 0xecu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0075f841 RET 0xc */
}
__attribute__((noinline)) void fn_0075f844(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x104u));  /* 0075f844 MOV ESI,dword ptr [ESP + 0x104] */
    {   /* 0075f84b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0075f84c LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0075f850 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0075f851 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0075f855 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f85au);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x75f855u; recomp_jump(c, 0x75f85au); return;
}
__attribute__((noinline)) void fn_0075f85a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0075f85a MOV ECX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0075f85c MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0075f85e MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0075f861 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0075f864 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0075f867 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x75f867u; recomp_jump(c, 0x75f86au); return;
}
__attribute__((noinline)) void fn_0075f86a(X86 *RECOMP_CTX c) {
    {   /* 0075f86a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f86b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x75f86bu; recomp_jump(c, 0x75f86cu); return;
}
__attribute__((noinline)) void fn_0075f86c(X86 *RECOMP_CTX c) {
    {   /* 0075f86c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075f86d ADD ESP,0xec */
        uint32_t a_ = c->r[4], b_ = 0xecu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0075f873 RET 0xc */
}
__attribute__((noinline)) void fn_0075f880(X86 *RECOMP_CTX c) {
    {   /* 0075f880 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f881 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0075f882 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0075f886 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0075f888 MOV dword ptr [ESP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x75f88cu; recomp_jump(c, 0x75f928u); return; }  /* 0075f88c JE 0x75f928 */
    c->eip = 0x75f88cu; recomp_jump(c, 0x75f892u); return;
}
__attribute__((noinline)) void fn_0075f892(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0075f892 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0075f895 MOV ECX,EBP */
    {   /* 0075f897 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x75f89au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75f897u; recomp_jump(c, 0x75f89au); return;
}
__attribute__((noinline)) void fn_0075f89a(X86 *RECOMP_CTX c) {
    {   /* 0075f89a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f89cu; recomp_jump(c, 0x75f928u); return; }  /* 0075f89c JE 0x75f928 */
    c->eip = 0x75f89cu; recomp_jump(c, 0x75f8a2u); return;
}
__attribute__((noinline)) void fn_0075f8a2(X86 *RECOMP_CTX c) {
    {   /* 0075f8a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x20cu));  /* 0075f8a3 MOV EDI,dword ptr [EBP + 0x20c] */
    {   /* 0075f8a9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f8abu; recomp_jump(c, 0x75f920u); return; }  /* 0075f8ab JE 0x75f920 */
    c->eip = 0x75f8abu; recomp_jump(c, 0x75f8adu); return;
}
__attribute__((noinline)) void fn_0075f8ad(X86 *RECOMP_CTX c) {
    {   /* 0075f8ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0075f8ae MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0075f8b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75f8b3u; recomp_jump(c, 0x75f90au); return; }  /* 0075f8b3 JNE 0x75f90a */
    c->eip = 0x75f8b3u; recomp_jump(c, 0x75f8b5u); return;
}
__attribute__((noinline)) void fn_0075f8b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0075f8b5 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0075f8b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75f8bau; recomp_jump(c, 0x75f8c5u); return; }  /* 0075f8ba JNE 0x75f8c5 */
    c->eip = 0x75f8bau; recomp_jump(c, 0x75f8bcu); return;
}
__attribute__((noinline)) void fn_0075f8bc(X86 *RECOMP_CTX c) {
    {   /* 0075f8bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f8bd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f8be XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f8c0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075f8c1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f8c2 RET 0x4 */
}
__attribute__((noinline)) void fn_0075f8c5(X86 *RECOMP_CTX c) {
    {   /* 0075f8c5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[0] + 0x40u));  /* 0075f8c6 MOV EBX,dword ptr [EAX + 0x40] */
    {   /* 0075f8c9 CMP EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x75f8ccu; recomp_jump(c, 0x75f8d3u); return; }  /* 0075f8cc JAE 0x75f8d3 */
    c->eip = 0x75f8ccu; recomp_jump(c, 0x75f8ceu); return;
}
__attribute__((noinline)) void fn_0075f8ce(X86 *RECOMP_CTX c) {
    c->r[3] = 0x4u;  /* 0075f8ce MOV EBX,0x4 */
    c->eip = 0x75f8ceu; recomp_jump(c, 0x75f8d3u); return;
}
__attribute__((noinline)) void fn_0075f8d3(X86 *RECOMP_CTX c) {
    {   /* 0075f8d3 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f8d5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f8dau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x75f8d5u; recomp_jump(c, 0x75f8dau); return;
}
__attribute__((noinline)) void fn_0075f8da(X86 *RECOMP_CTX c) {
    {   /* 0075f8da ADD ESP,0x4 */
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
    {   /* 0075f8dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75f8dfu; recomp_jump(c, 0x75f8ecu); return; }  /* 0075f8df JE 0x75f8ec */
    c->eip = 0x75f8dfu; recomp_jump(c, 0x75f8e1u); return;
}
__attribute__((noinline)) void fn_0075f8e1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0075f8e1 MOV ECX,EAX */
    {   /* 0075f8e3 CALL 0x768750 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f8e8u);
        recomp_call(c, 0x768750u);
    }
    c->eip = 0x75f8e3u; recomp_jump(c, 0x75f8e8u); return;
}
__attribute__((noinline)) void fn_0075f8e8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0075f8e8 MOV ESI,EAX */
    c->eip = 0x75f8eau; recomp_jump(c, 0x75f8eeu); return;  /* 0075f8ea JMP 0x75f8ee */
}
__attribute__((noinline)) void fn_0075f8ec(X86 *RECOMP_CTX c) {
    {   /* 0075f8ec XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75f8ecu; recomp_jump(c, 0x75f8eeu); return;
}
__attribute__((noinline)) void fn_0075f8ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0075f8ee MOV EAX,dword ptr [EDI + 0x8] */
    c->r[1] = rd32((c->r[5] + 0x208u));  /* 0075f8f1 MOV ECX,dword ptr [EBP + 0x208] */
    {   /* 0075f8f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f8f9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f8fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f8fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f8fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075f8fe MOV ECX,ESI */
    {   /* 0075f900 CALL 0x76a890 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f905u);
        recomp_call(c, 0x76a890u);
    }
    c->eip = 0x75f900u; recomp_jump(c, 0x75f905u); return;
}
__attribute__((noinline)) void fn_0075f905(X86 *RECOMP_CTX c) {
    {   /* 0075f905 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f907 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x75f908u; recomp_jump(c, 0x75f8bcu); return; }  /* 0075f908 JE 0x75f8bc */
    c->eip = 0x75f908u; recomp_jump(c, 0x75f90au); return;
}
__attribute__((noinline)) void fn_0075f90a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0075f90a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0075f90e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f90f ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 0075f912 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f917u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x75f912u; recomp_jump(c, 0x75f917u); return;
}
__attribute__((noinline)) void fn_0075f917(X86 *RECOMP_CTX c) {
    {   /* 0075f917 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075f918 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0075f919 MOV AL,0x1 */
    {   /* 0075f91b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075f91c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f91d RET 0x4 */
}
__attribute__((noinline)) void fn_0075f920(X86 *RECOMP_CTX c) {
    {   /* 0075f920 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075f921 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f923 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075f924 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f925 RET 0x4 */
}
__attribute__((noinline)) void fn_0075f928(X86 *RECOMP_CTX c) {
    {   /* 0075f928 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f92a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075f92b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075f92c RET 0x4 */
}
__attribute__((noinline)) void fn_0075f930(X86 *RECOMP_CTX c) {
    {   /* 0075f930 SUB ESP,0x190 */
        uint32_t a_ = c->r[4], b_ = 0x190u;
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
    c->r[0] = rd32((c->r[4] + 0x1a0u));  /* 0075f936 MOV EAX,dword ptr [ESP + 0x1a0] */
    {   /* 0075f93d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 0075f93e MOV EBX,dword ptr [EAX + 0x8] */
    {   /* 0075f941 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f942 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075f943 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd0u);  /* 0075f944 LEA ECX,dword ptr [ESP + 0xd0] */
    {   /* 0075f94b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0075f94c MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0075f94f ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    {   /* 0075f955 CALL 0x7305c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f95au);
        recomp_call(c, 0x7305c0u);
    }
    c->eip = 0x75f955u; recomp_jump(c, 0x75f95au); return;
}
__attribute__((noinline)) void fn_0075f95a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xd0u);  /* 0075f95a LEA EDX,dword ptr [ESP + 0xd0] */
    {   /* 0075f961 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x64u);  /* 0075f962 LEA EAX,dword ptr [ESP + 0x64] */
    {   /* 0075f966 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0xcu);  /* 0075f967 LEA ECX,dword ptr [EBX + 0xc] */
    {   /* 0075f96a CALL 0x532410 */
        c->r[4] -= 4; wr32(c->r[4], 0x75f96fu);
        recomp_call(c, 0x532410u);
    }
    c->eip = 0x75f96au; recomp_jump(c, 0x75f96fu); return;
}
__attribute__((noinline)) void fn_0075f96f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d8u);  /* 0075f96f MOV EDX,dword ptr [0xb482d8] */
    c->r[6] = c->r[0];  /* 0075f975 MOV ESI,EAX */
    c->r[0] = rd32(0xb482d0u);  /* 0075f977 MOV EAX,dword ptr [0xb482d0] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0075f97c MOV dword ptr [ESP + 0x3c],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0075f980 MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32((c->r[4] + 0x1acu));  /* 0075f984 MOV EDX,dword ptr [ESP + 0x1ac] */
    c->r[1] = 0xdu;  /* 0075f98b MOV ECX,0xd */
    c->r[7] = (c->r[4] + 0x104u);  /* 0075f990 LEA EDI,dword ptr [ESP + 0x104] */
    rep_movsd(c);  /* 0075f997 MOVSD.REP */
    c->r[1] = rd32((c->r[3] + 0x44u));  /* 0075f999 MOV ECX,dword ptr [EBX + 0x44] */
    c->r[3] = rd32((c->r[4] + 0x1b4u));  /* 0075f99c MOV EBX,dword ptr [ESP + 0x1b4] */
    c->r[6] = rd32((c->r[4] + 0x1b8u));  /* 0075f9a3 MOV ESI,dword ptr [ESP + 0x1b8] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0075f9aa MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0075f9ae MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[2] + 0x208u));  /* 0075f9b2 MOV EAX,dword ptr [EDX + 0x208] */
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 0075f9b8 MOV EDX,dword ptr [EAX + 0x1c] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 0075f9bb MOV dword ptr [ESP + 0x50],ECX */
    c->r[1] = rd32(0xb482d4u);  /* 0075f9bf MOV ECX,dword ptr [0xb482d4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0075f9c5 MOV dword ptr [ESP + 0x38],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0075f9c9 MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0075f9cd MOV ECX,dword ptr [EAX + 0x20] */
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0075f9d0 MOV EAX,dword ptr [EBX + 0xc] */
    c->r[0] = (uint32_t)(rd16((c->r[0] + c->r[6] * 2u)));  /* 0075f9d3 MOVZX EAX,word ptr [EAX + ESI*0x2] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0075f9d7 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0075f9da SHL EAX,0x2 */
    {   /* 0075f9dd ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075f9df TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[2]);  /* 0075f9e1 MOV EDI,dword ptr [EDX] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0075f9e3 MOV dword ptr [ESP + 0x28],EDI */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0075f9e7 MOV EDI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0075f9ea MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0075f9ed MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0075f9f1 MOV dword ptr [ESP + 0x30],EDX */
    if (c->eflags_zf) { c->eip = 0x75f9f5u; recomp_jump(c, 0x75fa03u); return; }  /* 0075f9f5 JE 0x75fa03 */
    c->eip = 0x75f9f5u; recomp_jump(c, 0x75f9f7u); return;
}
__attribute__((noinline)) void fn_0075f9f7(X86 *RECOMP_CTX c) {
    {   /* 0075f9f7 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32(c->r[0]);  /* 0075f9f9 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0075f9fb MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0075f9fe MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x75fa01u; recomp_jump(c, 0x75fa27u); return;  /* 0075fa01 JMP 0x75fa27 */
}
__attribute__((noinline)) void fn_0075fa03(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0075fa03 MOV dword ptr [ESP + 0x40],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0075fa0b MOV ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0075fa0f MOV dword ptr [ESP + 0x44],0x0 */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0075fa17 MOV EDX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 0075fa1b MOV dword ptr [ESP + 0x48],0x0 */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0075fa23 MOV EAX,dword ptr [ESP + 0x48] */
    c->eip = 0x75fa23u; recomp_jump(c, 0x75fa27u); return;
}
__attribute__((noinline)) void fn_0075fa27(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0075fa27 MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x24u)));  /* 0075fa2b MOVZX EAX,word ptr [EBX + 0x24] */
    {   /* 0075fa2f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fa31 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0075fa33 MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0075fa37 MOV dword ptr [ESP + 0x20],EDX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x75fa3bu; recomp_jump(c, 0x75fc62u); return; }  /* 0075fa3b JBE 0x75fc62 */
    c->eip = 0x75fa3bu; recomp_jump(c, 0x75fa41u); return;
}
__attribute__((noinline)) void fn_0075fa41(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0075fa41 MOV ECX,ESI */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0075fa43 SHL ECX,0x4 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[1]));  /* 0075fa46 MOV dword ptr [ESP + 0x4c],ECX */
    c->eip = 0x75fa4au; recomp_jump(c, 0x75fa53u); return;  /* 0075fa4a JMP 0x75fa53 */
}
__attribute__((noinline)) void fn_0075fa4c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1b8u));  /* 0075fa4c MOV ESI,dword ptr [ESP + 0x1b8] */
    c->eip = 0x75fa4cu; recomp_jump(c, 0x75fa53u); return;
}
__attribute__((noinline)) void fn_0075fa53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 0075fa53 MOV ECX,dword ptr [EBX + 0x10] */
    {   /* 0075fa56 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fa58u; recomp_jump(c, 0x75fa6cu); return; }  /* 0075fa58 JE 0x75fa6c */
    c->eip = 0x75fa58u; recomp_jump(c, 0x75fa5au); return;
}
__attribute__((noinline)) void fn_0075fa5a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0075fa5a MOV EDX,dword ptr [EBX + 0x4] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[6]);  /* 0075fa5d IMUL EAX,ESI */
    {   /* 0075fa60 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = (uint32_t)(rd8((c->r[0] + c->r[5])));  /* 0075fa62 MOVZX ECX,byte ptr [EAX + EBP*0x1] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + c->r[1] * 2u))) & 0xffffu);  /* 0075fa66 MOV AX,word ptr [EDX + ECX*0x2] */
    c->eip = 0x75fa6au; recomp_jump(c, 0x75fa73u); return;  /* 0075fa6a JMP 0x75fa73 */
}
__attribute__((noinline)) void fn_0075fa6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0075fa6c MOV EAX,dword ptr [EBX + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] + c->r[5] * 2u))) & 0xffffu);  /* 0075fa6f MOV AX,word ptr [EAX + EBP*0x2] */
    c->eip = 0x75fa6fu; recomp_jump(c, 0x75fa73u); return;
}
__attribute__((noinline)) void fn_0075fa73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1b0u));  /* 0075fa73 MOV ECX,dword ptr [ESP + 0x1b0] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0075fa7a MOV EDX,dword ptr [ECX + 0x14] */
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 0075fa7d MOV ESI,dword ptr [ESP + 0x50] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0075fa81 MOVZX EAX,AX */
    c->r[1] = rd32((c->r[2] + c->r[0] * 4u));  /* 0075fa84 MOV ECX,dword ptr [EDX + EAX*0x4] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x4cu);  /* 0075fa87 IMUL EAX,EAX,0x4c */
    {   /* 0075fa8a ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    {   /* 0075fa8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x13cu);  /* 0075fa8d LEA EAX,dword ptr [ESP + 0x13c] */
    {   /* 0075fa94 ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    {   /* 0075fa9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fa9b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x178u);  /* 0075fa9c LEA ECX,dword ptr [ESP + 0x178] */
    {   /* 0075faa3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x114u);  /* 0075faa4 LEA ECX,dword ptr [ESP + 0x114] */
    {   /* 0075faab CALL 0x532410 */
        c->r[4] -= 4; wr32(c->r[4], 0x75fab0u);
        recomp_call(c, 0x532410u);
    }
    c->eip = 0x75faabu; recomp_jump(c, 0x75fab0u); return;
}
__attribute__((noinline)) void fn_0075fab0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0075fab0 MOV ECX,EAX */
    {   /* 0075fab2 CALL 0x532410 */
        c->r[4] -= 4; wr32(c->r[4], 0x75fab7u);
        recomp_call(c, 0x532410u);
    }
    c->eip = 0x75fab2u; recomp_jump(c, 0x75fab7u); return;
}
__attribute__((noinline)) void fn_0075fab7(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0075fab7 MOV ESI,EAX */
    c->r[1] = 0xdu;  /* 0075fab9 MOV ECX,0xd */
    c->r[7] = (c->r[4] + 0x60u);  /* 0075fabe LEA EDI,dword ptr [ESP + 0x60] */
    rep_movsd(c);  /* 0075fac2 MOVSD.REP */
    c->r[2] = rd32((c->r[4] + 0x90u));  /* 0075fac4 MOV EDX,dword ptr [ESP + 0x90] */
    {   /* 0075facb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x98u);  /* 0075facc LEA EAX,dword ptr [ESP + 0x98] */
    {   /* 0075fad3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x68u);  /* 0075fad4 LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 0075fad8 CALL 0x717040 */
        c->r[4] -= 4; wr32(c->r[4], 0x75faddu);
        recomp_call(c, 0x717040u);
    }
    c->eip = 0x75fad8u; recomp_jump(c, 0x75faddu); return;
}
__attribute__((noinline)) void fn_0075fadd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0075fadd MOV ECX,dword ptr [EBX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0075fae0 MOV EAX,dword ptr [ESP + 0x4c] */
    fpush(c, (double)rdf32((c->r[0] + c->r[1])));  /* 0075fae4 FLD float ptr [EAX + ECX*0x1] */
    { const uint32_t left_ = rd32((c->r[4] + 0x9cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x98u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fafd FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x94u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb0a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fb0c FADD float ptr [ESP + 0x84] */
        double v_ = (double)rdf32((c->r[4] + 0x84u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb29 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb36 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fb38 FADD float ptr [ESP + 0x88] */
        double v_ = (double)rdf32((c->r[4] + 0x88u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb55 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xacu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb62 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fb64 FADD float ptr [ESP + 0x8c] */
        double v_ = (double)rdf32((c->r[4] + 0x8cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0075fb6b FSTP float ptr [ESP + 0xcc] */
        wrf32((c->r[4] + 0xccu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x64u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb82 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x60u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fb8c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fb8e FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x74u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fba2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fbac FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fbae FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x80u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x7cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fbc5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fbc7 ADD EAX,0x4 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 0075fbca FLD float ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0075fbce MOV dword ptr [ESP + 0x4c],EAX */
    {   /* 0075fbd2 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x24u)));  /* 0075fbd6 MOVZX EAX,word ptr [EBX + 0x24] */
    {   /* 0075fbda INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fbdb CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fbdd FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fbdf FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0075fbe3 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0075fbe5 FMUL ST2 */
    {   /* 0075fbe7 FSTP float ptr [ESP + 0xb8] */
        wrf32((c->r[4] + 0xb8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0075fbee FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0xccu)));  /* 0075fbf0 FLD float ptr [ESP + 0xcc] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0075fbf7 FMUL ST2 */
    { const uint32_t left_ = rd32((c->r[4] + 0xb8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0075fc04 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0075fc08 FLD float ptr [ESP + 0x38] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 0075fc0c FADD ST2 */
    {   /* 0075fc0e FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0075fc12 FLD float ptr [ESP + 0x3c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0075fc16 FADD ST1 */
    {   /* 0075fc18 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0075fc1c FSTP ST0 */
    fdrop(c);  /* 0075fc1e FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0075fc20 FLD float ptr [ESP + 0x40] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0075fc24 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0075fc26 FLD float ptr [ESP + 0x44] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0075fc2a FMUL ST2 */
    {   /* 0075fc2c FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 0075fc30 FLD float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0075fc34 FMUL ST2 */
    {   /* 0075fc36 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075fc3a FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0075fc3e FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0075fc42 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x58u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0075fc4c FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x5cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0075fc58 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_cf) { c->eip = 0x75fc5cu; recomp_jump(c, 0x75fa4cu); return; }  /* 0075fc5c JB 0x75fa4c */
    c->eip = 0x75fc5cu; recomp_jump(c, 0x75fc62u); return;
}
__attribute__((noinline)) void fn_0075fc62(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0075fc62 FLD float ptr [ESP + 0x18] */
    {   /* 0075fc66 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075fc67 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075fc6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0075fc6c FLD float ptr [ESP + 0xc] */
    {   /* 0075fc70 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075fc71 FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075fc75 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075fc76 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[4]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0075fc7e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0075fc80 FSQRT */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 0075fc82 FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0075fc88 FNSTSW AX */
    {   /* 0075fc8a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75fc8du; recomp_jump(c, 0x75fcb3u); return; }  /* 0075fc8d JNE 0x75fcb3 */
    c->eip = 0x75fc8du; recomp_jump(c, 0x75fc8fu); return;
}
__attribute__((noinline)) void fn_0075fc8f(X86 *RECOMP_CTX c) {
    {   /* 0075fc8f FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush(c, (double)rdf32(c->r[4]));  /* 0075fc95 FLD float ptr [ESP] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0075fc98 FMUL ST1 */
    {   /* 0075fc9a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0075fc9d FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0075fca1 FMUL ST1 */
    {   /* 0075fca3 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0075fca7 FLD float ptr [ESP + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0075fcab FMUL ST1 */
    {   /* 0075fcad FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x75fcb1u; recomp_jump(c, 0x75fccau); return;  /* 0075fcb1 JMP 0x75fcca */
}
__attribute__((noinline)) void fn_0075fcb3(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x0u));  /* 0075fcb3 MOV dword ptr [ESP],0x0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0075fcba MOV dword ptr [ESP + 0x4],0x0 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0075fcc2 MOV dword ptr [ESP + 0x8],0x0 */
    c->eip = 0x75fcc2u; recomp_jump(c, 0x75fccau); return;
}
__attribute__((noinline)) void fn_0075fcca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0075fcca MOV EAX,dword ptr [ESP + 0x24] */
    fdrop(c);  /* 0075fcce FSTP ST0 */
    c->r[2] = rd32((c->r[4] + 0x194u));  /* 0075fcd0 MOV EDX,dword ptr [ESP + 0x194] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0075fcd7 MOV ECX,dword ptr [ESP + 0x28] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0075fcdb MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0075fcdd MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0075fce1 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x198u));  /* 0075fce4 MOV ECX,dword ptr [ESP + 0x198] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0075fceb MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32(c->r[4]);  /* 0075fcee MOV EDX,dword ptr [ESP] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0075fcf1 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0075fcf5 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0075fcf7 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0075fcfb MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0075fcfe MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0075fd01 ADD ESP,0x190 */
        uint32_t a_ = c->r[4], b_ = 0x190u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0075fd07 RET 0x18 */
}
__attribute__((noinline)) void fn_0075fd10(X86 *RECOMP_CTX c) {
    {   /* 0075fd10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0075fd11 MOV ESI,ECX */
    {   /* 0075fd13 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 0075fd18 MOV dword ptr [ESI],0x9fba10 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0075fd1e MOV dword ptr [ESI + 0x4],0x0 */
    {   /* 0075fd25 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x75fd2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fd25u; recomp_jump(c, 0x75fd2bu); return;
}
__attribute__((noinline)) void fn_0075fd2b(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa40e2cu));  /* 0075fd2b MOV dword ptr [ESI],0xa40e2c */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0075fd31 MOV dword ptr [ESI + 0x8],0x0 */
    c->r[0] = c->r[6];  /* 0075fd38 MOV EAX,ESI */
    {   /* 0075fd3a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075fd3b RET */
}
__attribute__((noinline)) void fn_0075fd40(X86 *RECOMP_CTX c) {
    {   /* 0075fd40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0075fd41 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0075fd45 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fd46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0075fd47 MOV EDI,ECX */
    {   /* 0075fd49 CALL 0x764530 */
        c->r[4] -= 4; wr32(c->r[4], 0x75fd4eu);
        recomp_call(c, 0x764530u);
    }
    c->eip = 0x75fd49u; recomp_jump(c, 0x75fd4eu); return;
}
__attribute__((noinline)) void fn_0075fd4e(X86 *RECOMP_CTX c) {
    {   /* 0075fd4e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75fd50u; recomp_jump(c, 0x75fd57u); return; }  /* 0075fd50 JNE 0x75fd57 */
    c->eip = 0x75fd50u; recomp_jump(c, 0x75fd52u); return;
}
__attribute__((noinline)) void fn_0075fd52(X86 *RECOMP_CTX c) {
    {   /* 0075fd52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075fd53 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075fd54 RET 0x4 */
}
__attribute__((noinline)) void fn_0075fd57(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x5au)));  /* 0075fd57 MOVZX EAX,word ptr [EBX + 0x5a] */
    {   /* 0075fd5b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (uint32_t)(rd16((c->r[7] + 0x5au)));  /* 0075fd5c MOVZX EBP,word ptr [EDI + 0x5a] */
    {   /* 0075fd60 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fd62u; recomp_jump(c, 0x75fd6cu); return; }  /* 0075fd62 JE 0x75fd6c */
    c->eip = 0x75fd62u; recomp_jump(c, 0x75fd64u); return;
}
__attribute__((noinline)) void fn_0075fd64(X86 *RECOMP_CTX c) {
    {   /* 0075fd64 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075fd65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075fd66 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fd68 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075fd69 RET 0x4 */
}
__attribute__((noinline)) void fn_0075fd6c(X86 *RECOMP_CTX c) {
    {   /* 0075fd6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fd6d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fd6f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x75fd71u; recomp_jump(c, 0x75fd96u); return; }  /* 0075fd71 JBE 0x75fd96 */
    c->eip = 0x75fd71u; recomp_jump(c, 0x75fd73u); return;
}
__attribute__((noinline)) void fn_0075fd73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 0075fd73 MOV ECX,dword ptr [EDI + 0x54] */
    c->r[1] = rd32((c->r[1] + c->r[6] * 4u));  /* 0075fd76 MOV ECX,dword ptr [ECX + ESI*0x4] */
    {   /* 0075fd79 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[3] + 0x54u));  /* 0075fd7b MOV EDX,dword ptr [EBX + 0x54] */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u));  /* 0075fd7e MOV EAX,dword ptr [EDX + ESI*0x4] */
    if (c->eflags_zf) { c->eip = 0x75fd81u; recomp_jump(c, 0x75fdbfu); return; }  /* 0075fd81 JE 0x75fdbf */
    c->eip = 0x75fd81u; recomp_jump(c, 0x75fd83u); return;
}
__attribute__((noinline)) void fn_0075fd83(X86 *RECOMP_CTX c) {
    {   /* 0075fd83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fd85u; recomp_jump(c, 0x75fdc3u); return; }  /* 0075fd85 JE 0x75fdc3 */
    c->eip = 0x75fd85u; recomp_jump(c, 0x75fd87u); return;
}
__attribute__((noinline)) void fn_0075fd87(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0075fd87 MOV EDX,dword ptr [ECX] */
    {   /* 0075fd89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fd8a CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x75fd8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fd8au; recomp_jump(c, 0x75fd8du); return;
}
__attribute__((noinline)) void fn_0075fd8d(X86 *RECOMP_CTX c) {
    {   /* 0075fd8d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fd8fu; recomp_jump(c, 0x75fdc3u); return; }  /* 0075fd8f JE 0x75fdc3 */
    c->eip = 0x75fd8fu; recomp_jump(c, 0x75fd91u); return;
}
__attribute__((noinline)) void fn_0075fd91(X86 *RECOMP_CTX c) {
    {   /* 0075fd91 INC ESI */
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
    {   /* 0075fd92 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x75fd94u; recomp_jump(c, 0x75fd73u); return; }  /* 0075fd94 JB 0x75fd73 */
    c->eip = 0x75fd94u; recomp_jump(c, 0x75fd96u); return;
}
__attribute__((noinline)) void fn_0075fd96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x70u));  /* 0075fd96 MOV EAX,dword ptr [EDI + 0x70] */
    {   /* 0075fd99 CMP EAX,dword ptr [EBX + 0x70] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[3] + 0x70u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75fd9cu; recomp_jump(c, 0x75fdc3u); return; }  /* 0075fd9c JNE 0x75fdc3 */
    c->eip = 0x75fd9cu; recomp_jump(c, 0x75fd9eu); return;
}
__attribute__((noinline)) void fn_0075fd9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x74u));  /* 0075fd9e MOV ECX,dword ptr [EDI + 0x74] */
    {   /* 0075fda1 CMP ECX,dword ptr [EBX + 0x74] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[3] + 0x74u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75fda4u; recomp_jump(c, 0x75fdc3u); return; }  /* 0075fda4 JNE 0x75fdc3 */
    c->eip = 0x75fda4u; recomp_jump(c, 0x75fda6u); return;
}
__attribute__((noinline)) void fn_0075fda6(X86 *RECOMP_CTX c) {
    {   /* 0075fda6 ADD EBX,0x78 */
        uint32_t a_ = c->r[3], b_ = 0x78u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fda9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x78u);  /* 0075fdaa LEA ECX,dword ptr [EDI + 0x78] */
    {   /* 0075fdad CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75fdb2u);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x75fdadu; recomp_jump(c, 0x75fdb2u); return;
}
__attribute__((noinline)) void fn_0075fdb2(X86 *RECOMP_CTX c) {
    {   /* 0075fdb2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075fdb3 NEG AL */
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
    {   /* 0075fdb5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075fdb6 SBB AL,AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fdb8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075fdb9 INC AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fdbb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075fdbc RET 0x4 */
}
__attribute__((noinline)) void fn_0075fdbf(X86 *RECOMP_CTX c) {
    {   /* 0075fdbf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fdc1u; recomp_jump(c, 0x75fd91u); return; }  /* 0075fdc1 JE 0x75fd91 */
    c->eip = 0x75fdc1u; recomp_jump(c, 0x75fdc3u); return;
}
__attribute__((noinline)) void fn_0075fdc3(X86 *RECOMP_CTX c) {
    {   /* 0075fdc3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075fdc4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075fdc5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075fdc6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fdc8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075fdc9 RET 0x4 */
}
__attribute__((noinline)) void fn_0075fdd0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa40e30u));  /* 0075fdd0 MOV dword ptr [ECX],0xa40e30 */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0075fdd6 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0075fdd9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fddbu; recomp_jump(c, 0x75fde4u); return; }  /* 0075fddb JE 0x75fde4 */
    c->eip = 0x75fddbu; recomp_jump(c, 0x75fdddu); return;
}
__attribute__((noinline)) void fn_0075fddd(X86 *RECOMP_CTX c) {
    {   /* 0075fddd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fddf CALL 0x75f5d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75fde4u);
        recomp_call(c, 0x75f5d0u);
    }
    c->eip = 0x75fddfu; recomp_jump(c, 0x75fde4u); return;
}
__attribute__((noinline)) void fn_0075fde4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075fde4 RET */
}
__attribute__((noinline)) void fn_0075fdf0(X86 *RECOMP_CTX c) {
    {   /* 0075fdf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fdf1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0075fdf2 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0075fdf6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0075fdf7 MOV EBP,ECX */
    c->r[0] = (uint32_t)(rd16((c->r[5] + 0x8u)));  /* 0075fdf9 MOVZX EAX,word ptr [EBP + 0x8] */
    {   /* 0075fdfd CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fdffu; recomp_jump(c, 0x75ffa2u); return; }  /* 0075fdff JE 0x75ffa2 */
    c->eip = 0x75fdffu; recomp_jump(c, 0x75fe05u); return;
}
__attribute__((noinline)) void fn_0075fe05(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[5] + 0xau))) & 0xffffu);  /* 0075fe05 MOV AX,word ptr [EBP + 0xa] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0075fe09 MOVZX ECX,AX */
    {   /* 0075fe0c CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fe0e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fe0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x75fe10u; recomp_jump(c, 0x75fe64u); return; }  /* 0075fe10 JAE 0x75fe64 */
    c->eip = 0x75fe10u; recomp_jump(c, 0x75fe12u); return;
}
__attribute__((noinline)) void fn_0075fe12(X86 *RECOMP_CTX c) {
    {   /* 0075fe12 CMP BX,AX */
        uint32_t a_ = (uint16_t)c->r[3], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x75fe15u; recomp_jump(c, 0x75fe60u); return; }  /* 0075fe15 JAE 0x75fe60 */
    c->eip = 0x75fe15u; recomp_jump(c, 0x75fe17u); return;
}
__attribute__((noinline)) void fn_0075fe17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0075fe17 MOV EAX,dword ptr [EBP + 0x4] */
    c->r[2] = (uint32_t)((uint16_t)c->r[3]);  /* 0075fe1a MOVZX EDX,BX */
    c->r[7] = (c->r[0] + c->r[2] * 4u);  /* 0075fe1d LEA EDI,dword ptr [EAX + EDX*0x4] */
    c->r[2] = rd32(c->r[7]);  /* 0075fe20 MOV EDX,dword ptr [EDI] */
    {   /* 0075fe22 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0075fe24 SETNE AL */
    {   /* 0075fe27 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fe29u; recomp_jump(c, 0x75fe55u); return; }  /* 0075fe29 JE 0x75fe55 */
    c->eip = 0x75fe29u; recomp_jump(c, 0x75fe2bu); return;
}
__attribute__((noinline)) void fn_0075fe2b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[2];  /* 0075fe2b MOV ESI,EDX */
    {   /* 0075fe2d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fe2fu; recomp_jump(c, 0x75fe51u); return; }  /* 0075fe2f JE 0x75fe51 */
    c->eip = 0x75fe2fu; recomp_jump(c, 0x75fe31u); return;
}
__attribute__((noinline)) void fn_0075fe31(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0075fe31 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0075fe34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fe35 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x75fe3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fe35u; recomp_jump(c, 0x75fe3bu); return;
}
__attribute__((noinline)) void fn_0075fe3b(X86 *RECOMP_CTX c) {
    {   /* 0075fe3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75fe3du; recomp_jump(c, 0x75fe4bu); return; }  /* 0075fe3d JNE 0x75fe4b */
    c->eip = 0x75fe3du; recomp_jump(c, 0x75fe3fu); return;
}
__attribute__((noinline)) void fn_0075fe3f(X86 *RECOMP_CTX c) {
    {   /* 0075fe3f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fe41u; recomp_jump(c, 0x75fe4bu); return; }  /* 0075fe41 JE 0x75fe4b */
    c->eip = 0x75fe41u; recomp_jump(c, 0x75fe43u); return;
}
__attribute__((noinline)) void fn_0075fe43(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0075fe43 MOV EDX,dword ptr [ESI] */
    {   /* 0075fe45 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075fe47 MOV ECX,ESI */
    {   /* 0075fe49 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x75fe4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fe49u; recomp_jump(c, 0x75fe4bu); return;
}
__attribute__((noinline)) void fn_0075fe4b(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0075fe4b MOV dword ptr [EDI],0x0 */
    c->eip = 0x75fe4bu; recomp_jump(c, 0x75fe51u); return;
}
__attribute__((noinline)) void fn_0075fe51(X86 *RECOMP_CTX c) {
    {   /* 0075fe51 DEC word ptr [EBP + 0xc] */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75fe51u; recomp_jump(c, 0x75fe55u); return;
}
__attribute__((noinline)) void fn_0075fe55(X86 *RECOMP_CTX c) {
    {   /* 0075fe55 INC EBX */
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
    {   /* 0075fe56 CMP BX,word ptr [EBP + 0xa] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16((c->r[5] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x75fe5au; recomp_jump(c, 0x75fe17u); return; }  /* 0075fe5a JB 0x75fe17 */
    c->eip = 0x75fe5au; recomp_jump(c, 0x75fe5cu); return;
}
__attribute__((noinline)) void fn_0075fe5c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0075fe5c MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x75fe5cu; recomp_jump(c, 0x75fe60u); return;
}
__attribute__((noinline)) void fn_0075fe60(X86 *RECOMP_CTX c) {
    wr16((c->r[5] + 0xau), (uint16_t)((uint16_t)c->r[3]));  /* 0075fe60 MOV word ptr [EBP + 0xa],BX */
    c->eip = 0x75fe60u; recomp_jump(c, 0x75fe64u); return;
}
__attribute__((noinline)) void fn_0075fe64(X86 *RECOMP_CTX c) {
    {   /* 0075fe64 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0075fe66 MOV ECX,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0075fe69 MOV dword ptr [ESP + 0x18],ECX */
    wr16((c->r[5] + 0x8u), (uint16_t)((uint16_t)c->r[3]));  /* 0075fe6d MOV word ptr [EBP + 0x8],BX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x75fe71u; recomp_jump(c, 0x75ffa8u); return; }  /* 0075fe71 JBE 0x75ffa8 */
    c->eip = 0x75fe71u; recomp_jump(c, 0x75fe77u); return;
}
__attribute__((noinline)) void fn_0075fe77(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)((uint16_t)c->r[3]);  /* 0075fe77 MOVZX ESI,BX */
    c->r[0] = (c->r[6] * 4u + 0x4u);  /* 0075fe7a LEA EAX,dword ptr [ESI*0x4 + 0x4] */
    {   /* 0075fe81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fe82 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75fe87u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x75fe82u; recomp_jump(c, 0x75fe87u); return;
}
__attribute__((noinline)) void fn_0075fe87(X86 *RECOMP_CTX c) {
    {   /* 0075fe87 ADD ESP,0x4 */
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
    {   /* 0075fe8a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fe8cu; recomp_jump(c, 0x75fea1u); return; }  /* 0075fe8c JE 0x75fea1 */
    c->eip = 0x75fe8cu; recomp_jump(c, 0x75fe8eu); return;
}
__attribute__((noinline)) void fn_0075fe8e(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0075fe8e MOV dword ptr [EAX],ESI */
    {   /* 0075fe90 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + 0x4u);  /* 0075fe91 LEA EDX,dword ptr [EAX + 0x4] */
    if (c->eflags_sf) { c->eip = 0x75fe94u; recomp_jump(c, 0x75fea3u); return; }  /* 0075fe94 JS 0x75fea3 */
    c->eip = 0x75fe94u; recomp_jump(c, 0x75fe96u); return;
}
__attribute__((noinline)) void fn_0075fe96(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x1u);  /* 0075fe96 LEA ECX,dword ptr [ESI + 0x1] */
    {   /* 0075fe99 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 0075fe9b MOV EDI,EDX */
    rep_stosd(c);  /* 0075fe9d STOSD.REP */
    c->eip = 0x75fe9fu; recomp_jump(c, 0x75fea3u); return;  /* 0075fe9f JMP 0x75fea3 */
}
__attribute__((noinline)) void fn_0075fea1(X86 *RECOMP_CTX c) {
    {   /* 0075fea1 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75fea1u; recomp_jump(c, 0x75fea3u); return;
}
__attribute__((noinline)) void fn_0075fea3(X86 *RECOMP_CTX c) {
    {   /* 0075fea3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075fea5 CMP word ptr [EBP + 0xa],AX */
        uint32_t ad_ = (c->r[5] + 0xau);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[2]));  /* 0075fea9 MOV dword ptr [EBP + 0x4],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0075feac MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x75feb0u; recomp_jump(c, 0x75ff0fu); return; }  /* 0075feb0 JBE 0x75ff0f */
    c->eip = 0x75feb0u; recomp_jump(c, 0x75feb2u); return;
}
__attribute__((noinline)) void fn_0075feb2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 0075feb2 MOV EDI,dword ptr [EBP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0075feb5 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[6] = (uint32_t)((uint16_t)c->r[0]);  /* 0075feb9 MOVZX ESI,AX */
    c->r[6] = shl32_f(c, c->r[6], 0x2u);  /* 0075febc SHL ESI,0x2 */
    c->r[3] = rd32((c->r[7] + c->r[6]));  /* 0075febf MOV EBX,dword ptr [EDI + ESI*0x1] */
    c->r[0] = rd32((c->r[6] + c->r[1]));  /* 0075fec2 MOV EAX,dword ptr [ESI + ECX*0x1] */
    {   /* 0075fec5 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 0075fec7 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fec9u; recomp_jump(c, 0x75ff00u); return; }  /* 0075fec9 JE 0x75ff00 */
    c->eip = 0x75fec9u; recomp_jump(c, 0x75fecbu); return;
}
__attribute__((noinline)) void fn_0075fecb(X86 *RECOMP_CTX c) {
    {   /* 0075fecb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fecdu; recomp_jump(c, 0x75fee9u); return; }  /* 0075fecd JE 0x75fee9 */
    c->eip = 0x75fecdu; recomp_jump(c, 0x75fecfu); return;
}
__attribute__((noinline)) void fn_0075fecf(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0075fecf LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0075fed2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fed3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x75fed9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fed3u; recomp_jump(c, 0x75fed9u); return;
}
__attribute__((noinline)) void fn_0075fed9(X86 *RECOMP_CTX c) {
    {   /* 0075fed9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75fedbu; recomp_jump(c, 0x75fee9u); return; }  /* 0075fedb JNE 0x75fee9 */
    c->eip = 0x75fedbu; recomp_jump(c, 0x75feddu); return;
}
__attribute__((noinline)) void fn_0075fedd(X86 *RECOMP_CTX c) {
    {   /* 0075fedd TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75fedfu; recomp_jump(c, 0x75fee9u); return; }  /* 0075fedf JE 0x75fee9 */
    c->eip = 0x75fedfu; recomp_jump(c, 0x75fee1u); return;
}
__attribute__((noinline)) void fn_0075fee1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0075fee1 MOV EAX,dword ptr [EBX] */
    {   /* 0075fee3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0075fee5 MOV ECX,EBX */
    {   /* 0075fee7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x75fee9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fee7u; recomp_jump(c, 0x75fee9u); return;
}
__attribute__((noinline)) void fn_0075fee9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0075fee9 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[6] + c->r[1]));  /* 0075feed MOV ESI,dword ptr [ESI + ECX*0x1] */
    {   /* 0075fef0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0075fef2 MOV dword ptr [EDI],ESI */
    if (c->eflags_zf) { c->eip = 0x75fef4u; recomp_jump(c, 0x75ff00u); return; }  /* 0075fef4 JE 0x75ff00 */
    c->eip = 0x75fef4u; recomp_jump(c, 0x75fef6u); return;
}
__attribute__((noinline)) void fn_0075fef6(X86 *RECOMP_CTX c) {
    {   /* 0075fef6 ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 0075fef9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075fefa CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x75ff00u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75fefau; recomp_jump(c, 0x75ff00u); return;
}
__attribute__((noinline)) void fn_0075ff00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0075ff00 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0075ff04 INC EAX */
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
    {   /* 0075ff05 CMP AX,word ptr [EBP + 0xa] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[5] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0075ff09 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x75ff0du; recomp_jump(c, 0x75feb2u); return; }  /* 0075ff0d JB 0x75feb2 */
    c->eip = 0x75ff0du; recomp_jump(c, 0x75ff0fu); return;
}
__attribute__((noinline)) void fn_0075ff0f(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[5] + 0xau))) & 0xffffu);  /* 0075ff0f MOV BX,word ptr [EBP + 0xa] */
    {   /* 0075ff13 CMP BX,word ptr [EBP + 0x8] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16((c->r[5] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x75ff17u; recomp_jump(c, 0x75ff57u); return; }  /* 0075ff17 JAE 0x75ff57 */
    c->eip = 0x75ff17u; recomp_jump(c, 0x75ff19u); return;
}
__attribute__((noinline)) void fn_0075ff19(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0075ff19 LEA ESP,dword ptr [ESP] */
    c->eip = 0x75ff19u; recomp_jump(c, 0x75ff20u); return;
}
__attribute__((noinline)) void fn_0075ff20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0075ff20 MOV EAX,dword ptr [EBP + 0x4] */
    c->r[2] = (uint32_t)((uint16_t)c->r[3]);  /* 0075ff23 MOVZX EDX,BX */
    c->r[6] = rd32((c->r[0] + c->r[2] * 4u));  /* 0075ff26 MOV ESI,dword ptr [EAX + EDX*0x4] */
    {   /* 0075ff29 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[0] + c->r[2] * 4u);  /* 0075ff2b LEA EDI,dword ptr [EAX + EDX*0x4] */
    if (c->eflags_zf) { c->eip = 0x75ff2eu; recomp_jump(c, 0x75ff50u); return; }  /* 0075ff2e JE 0x75ff50 */
    c->eip = 0x75ff2eu; recomp_jump(c, 0x75ff30u); return;
}
__attribute__((noinline)) void fn_0075ff30(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0075ff30 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0075ff33 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075ff34 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x75ff3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75ff34u; recomp_jump(c, 0x75ff3au); return;
}
__attribute__((noinline)) void fn_0075ff3a(X86 *RECOMP_CTX c) {
    {   /* 0075ff3a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75ff3cu; recomp_jump(c, 0x75ff4au); return; }  /* 0075ff3c JNE 0x75ff4a */
    c->eip = 0x75ff3cu; recomp_jump(c, 0x75ff3eu); return;
}
__attribute__((noinline)) void fn_0075ff3e(X86 *RECOMP_CTX c) {
    {   /* 0075ff3e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75ff40u; recomp_jump(c, 0x75ff4au); return; }  /* 0075ff40 JE 0x75ff4a */
    c->eip = 0x75ff40u; recomp_jump(c, 0x75ff42u); return;
}
__attribute__((noinline)) void fn_0075ff42(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0075ff42 MOV EDX,dword ptr [ESI] */
    {   /* 0075ff44 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075ff46 MOV ECX,ESI */
    {   /* 0075ff48 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x75ff4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75ff48u; recomp_jump(c, 0x75ff4au); return;
}
__attribute__((noinline)) void fn_0075ff4a(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0075ff4a MOV dword ptr [EDI],0x0 */
    c->eip = 0x75ff4au; recomp_jump(c, 0x75ff50u); return;
}
__attribute__((noinline)) void fn_0075ff50(X86 *RECOMP_CTX c) {
    {   /* 0075ff50 INC EBX */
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
    {   /* 0075ff51 CMP BX,word ptr [EBP + 0x8] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16((c->r[5] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x75ff55u; recomp_jump(c, 0x75ff20u); return; }  /* 0075ff55 JB 0x75ff20 */
    c->eip = 0x75ff55u; recomp_jump(c, 0x75ff57u); return;
}
__attribute__((noinline)) void fn_0075ff57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0075ff57 MOV ECX,dword ptr [ESP + 0x18] */
    c->eip = 0x75ff57u; recomp_jump(c, 0x75ff5bu); return;
}
__attribute__((noinline)) void fn_0075ff5b(X86 *RECOMP_CTX c) {
    {   /* 0075ff5b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75ff5du; recomp_jump(c, 0x75ffa0u); return; }  /* 0075ff5d JE 0x75ffa0 */
    c->eip = 0x75ff5du; recomp_jump(c, 0x75ff5fu); return;
}
__attribute__((noinline)) void fn_0075ff5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 0075ff5f MOV EAX,dword ptr [ECX + -0x4] */
    c->r[3] = (c->r[1] + 0xfffffffcu);  /* 0075ff62 LEA EBX,dword ptr [ECX + -0x4] */
    c->r[7] = (c->r[1] + c->r[0] * 4u);  /* 0075ff65 LEA EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 0075ff68 DEC EAX */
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
    if (c->eflags_sf) { c->eip = 0x75ff69u; recomp_jump(c, 0x75ff97u); return; }  /* 0075ff69 JS 0x75ff97 */
    c->eip = 0x75ff69u; recomp_jump(c, 0x75ff6bu); return;
}
__attribute__((noinline)) void fn_0075ff6b(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[0] + 0x1u);  /* 0075ff6b LEA EBP,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0075ff6e MOV EDI,EDI */
    c->eip = 0x75ff6eu; recomp_jump(c, 0x75ff70u); return;
}
__attribute__((noinline)) void fn_0075ff70(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xfffffffcu));  /* 0075ff70 MOV ESI,dword ptr [EDI + -0x4] */
    {   /* 0075ff73 SUB EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075ff76 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75ff78u; recomp_jump(c, 0x75ff94u); return; }  /* 0075ff78 JE 0x75ff94 */
    c->eip = 0x75ff78u; recomp_jump(c, 0x75ff7au); return;
}
__attribute__((noinline)) void fn_0075ff7a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0075ff7a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0075ff7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075ff7e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x75ff84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75ff7eu; recomp_jump(c, 0x75ff84u); return;
}
__attribute__((noinline)) void fn_0075ff84(X86 *RECOMP_CTX c) {
    {   /* 0075ff84 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75ff86u; recomp_jump(c, 0x75ff94u); return; }  /* 0075ff86 JNE 0x75ff94 */
    c->eip = 0x75ff86u; recomp_jump(c, 0x75ff88u); return;
}
__attribute__((noinline)) void fn_0075ff88(X86 *RECOMP_CTX c) {
    {   /* 0075ff88 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75ff8au; recomp_jump(c, 0x75ff94u); return; }  /* 0075ff8a JE 0x75ff94 */
    c->eip = 0x75ff8au; recomp_jump(c, 0x75ff8cu); return;
}
__attribute__((noinline)) void fn_0075ff8c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0075ff8c MOV EDX,dword ptr [ESI] */
    {   /* 0075ff8e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075ff90 MOV ECX,ESI */
    {   /* 0075ff92 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x75ff94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75ff92u; recomp_jump(c, 0x75ff94u); return;
}
__attribute__((noinline)) void fn_0075ff94(X86 *RECOMP_CTX c) {
    {   /* 0075ff94 DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75ff95u; recomp_jump(c, 0x75ff70u); return; }  /* 0075ff95 JNE 0x75ff70 */
    c->eip = 0x75ff95u; recomp_jump(c, 0x75ff97u); return;
}
__attribute__((noinline)) void fn_0075ff97(X86 *RECOMP_CTX c) {
    {   /* 0075ff97 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075ff98 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75ff9du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x75ff98u; recomp_jump(c, 0x75ff9du); return;
}
__attribute__((noinline)) void fn_0075ff9d(X86 *RECOMP_CTX c) {
    {   /* 0075ff9d ADD ESP,0x4 */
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
    c->eip = 0x75ff9du; recomp_jump(c, 0x75ffa0u); return;
}
__attribute__((noinline)) void fn_0075ffa0(X86 *RECOMP_CTX c) {
    {   /* 0075ffa0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075ffa1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x75ffa1u; recomp_jump(c, 0x75ffa2u); return;
}
__attribute__((noinline)) void fn_0075ffa2(X86 *RECOMP_CTX c) {
    {   /* 0075ffa2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0075ffa3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075ffa4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075ffa5 RET 0x4 */
}
__attribute__((noinline)) void fn_0075ffa8(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x4u), (uint32_t)(0x0u));  /* 0075ffa8 MOV dword ptr [EBP + 0x4],0x0 */
    c->eip = 0x75ffafu; recomp_jump(c, 0x75ff5bu); return;  /* 0075ffaf JMP 0x75ff5b */
}
__attribute__((noinline)) void fn_0075ffc0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa40e34u));  /* 0075ffc0 MOV dword ptr [ECX],0xa40e34 */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0075ffc6 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0075ffc9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75ffcbu; recomp_jump(c, 0x75ffd4u); return; }  /* 0075ffcb JE 0x75ffd4 */
    c->eip = 0x75ffcbu; recomp_jump(c, 0x75ffcdu); return;
}
__attribute__((noinline)) void fn_0075ffcd(X86 *RECOMP_CTX c) {
    {   /* 0075ffcd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075ffcf CALL 0x75f5d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75ffd4u);
        recomp_call(c, 0x75f5d0u);
    }
    c->eip = 0x75ffcfu; recomp_jump(c, 0x75ffd4u); return;
}
__attribute__((noinline)) void fn_0075ffd4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075ffd4 RET */
}
bool unit_0075f582(X86* c, uint32_t va) {
    switch (va) {
    case 0x75f582: fn_0075f582(c); return true;
    case 0x75f595: fn_0075f595(c); return true;
    case 0x75f5a3: fn_0075f5a3(c); return true;
    case 0x75f5b0: fn_0075f5b0(c); return true;
    case 0x75f5c0: fn_0075f5c0(c); return true;
    case 0x75f5d0: fn_0075f5d0(c); return true;
    case 0x75f5df: fn_0075f5df(c); return true;
    case 0x75f5ec: fn_0075f5ec(c); return true;
    case 0x75f5f7: fn_0075f5f7(c); return true;
    case 0x75f601: fn_0075f601(c); return true;
    case 0x75f607: fn_0075f607(c); return true;
    case 0x75f60b: fn_0075f60b(c); return true;
    case 0x75f60f: fn_0075f60f(c); return true;
    case 0x75f617: fn_0075f617(c); return true;
    case 0x75f61d: fn_0075f61d(c); return true;
    case 0x75f621: fn_0075f621(c); return true;
    case 0x75f626: fn_0075f626(c); return true;
    case 0x75f62c: fn_0075f62c(c); return true;
    case 0x75f62f: fn_0075f62f(c); return true;
    case 0x75f639: fn_0075f639(c); return true;
    case 0x75f63f: fn_0075f63f(c); return true;
    case 0x75f649: fn_0075f649(c); return true;
    case 0x75f64d: fn_0075f64d(c); return true;
    case 0x75f651: fn_0075f651(c); return true;
    case 0x75f659: fn_0075f659(c); return true;
    case 0x75f65e: fn_0075f65e(c); return true;
    case 0x75f664: fn_0075f664(c); return true;
    case 0x75f667: fn_0075f667(c); return true;
    case 0x75f670: fn_0075f670(c); return true;
    case 0x75f685: fn_0075f685(c); return true;
    case 0x75f6c3: fn_0075f6c3(c); return true;
    case 0x75f6d9: fn_0075f6d9(c); return true;
    case 0x75f6ef: fn_0075f6ef(c); return true;
    case 0x75f70b: fn_0075f70b(c); return true;
    case 0x75f712: fn_0075f712(c); return true;
    case 0x75f719: fn_0075f719(c); return true;
    case 0x75f72b: fn_0075f72b(c); return true;
    case 0x75f730: fn_0075f730(c); return true;
    case 0x75f757: fn_0075f757(c); return true;
    case 0x75f7a2: fn_0075f7a2(c); return true;
    case 0x75f7a7: fn_0075f7a7(c); return true;
    case 0x75f7c9: fn_0075f7c9(c); return true;
    case 0x75f7e5: fn_0075f7e5(c); return true;
    case 0x75f803: fn_0075f803(c); return true;
    case 0x75f80a: fn_0075f80a(c); return true;
    case 0x75f844: fn_0075f844(c); return true;
    case 0x75f85a: fn_0075f85a(c); return true;
    case 0x75f86a: fn_0075f86a(c); return true;
    case 0x75f86c: fn_0075f86c(c); return true;
    case 0x75f880: fn_0075f880(c); return true;
    case 0x75f892: fn_0075f892(c); return true;
    case 0x75f89a: fn_0075f89a(c); return true;
    case 0x75f8a2: fn_0075f8a2(c); return true;
    case 0x75f8ad: fn_0075f8ad(c); return true;
    case 0x75f8b5: fn_0075f8b5(c); return true;
    case 0x75f8bc: fn_0075f8bc(c); return true;
    case 0x75f8c5: fn_0075f8c5(c); return true;
    case 0x75f8ce: fn_0075f8ce(c); return true;
    case 0x75f8d3: fn_0075f8d3(c); return true;
    case 0x75f8da: fn_0075f8da(c); return true;
    case 0x75f8e1: fn_0075f8e1(c); return true;
    case 0x75f8e8: fn_0075f8e8(c); return true;
    case 0x75f8ec: fn_0075f8ec(c); return true;
    case 0x75f8ee: fn_0075f8ee(c); return true;
    case 0x75f905: fn_0075f905(c); return true;
    case 0x75f90a: fn_0075f90a(c); return true;
    case 0x75f917: fn_0075f917(c); return true;
    case 0x75f920: fn_0075f920(c); return true;
    case 0x75f928: fn_0075f928(c); return true;
    case 0x75f930: fn_0075f930(c); return true;
    case 0x75f95a: fn_0075f95a(c); return true;
    case 0x75f96f: fn_0075f96f(c); return true;
    case 0x75f9f7: fn_0075f9f7(c); return true;
    case 0x75fa03: fn_0075fa03(c); return true;
    case 0x75fa27: fn_0075fa27(c); return true;
    case 0x75fa41: fn_0075fa41(c); return true;
    case 0x75fa4c: fn_0075fa4c(c); return true;
    case 0x75fa53: fn_0075fa53(c); return true;
    case 0x75fa5a: fn_0075fa5a(c); return true;
    case 0x75fa6c: fn_0075fa6c(c); return true;
    case 0x75fa73: fn_0075fa73(c); return true;
    case 0x75fab0: fn_0075fab0(c); return true;
    case 0x75fab7: fn_0075fab7(c); return true;
    case 0x75fadd: fn_0075fadd(c); return true;
    case 0x75fc62: fn_0075fc62(c); return true;
    case 0x75fc8f: fn_0075fc8f(c); return true;
    case 0x75fcb3: fn_0075fcb3(c); return true;
    case 0x75fcca: fn_0075fcca(c); return true;
    case 0x75fd10: fn_0075fd10(c); return true;
    case 0x75fd2b: fn_0075fd2b(c); return true;
    case 0x75fd40: fn_0075fd40(c); return true;
    case 0x75fd4e: fn_0075fd4e(c); return true;
    case 0x75fd52: fn_0075fd52(c); return true;
    case 0x75fd57: fn_0075fd57(c); return true;
    case 0x75fd64: fn_0075fd64(c); return true;
    case 0x75fd6c: fn_0075fd6c(c); return true;
    case 0x75fd73: fn_0075fd73(c); return true;
    case 0x75fd83: fn_0075fd83(c); return true;
    case 0x75fd87: fn_0075fd87(c); return true;
    case 0x75fd8d: fn_0075fd8d(c); return true;
    case 0x75fd91: fn_0075fd91(c); return true;
    case 0x75fd96: fn_0075fd96(c); return true;
    case 0x75fd9e: fn_0075fd9e(c); return true;
    case 0x75fda6: fn_0075fda6(c); return true;
    case 0x75fdb2: fn_0075fdb2(c); return true;
    case 0x75fdbf: fn_0075fdbf(c); return true;
    case 0x75fdc3: fn_0075fdc3(c); return true;
    case 0x75fdd0: fn_0075fdd0(c); return true;
    case 0x75fddd: fn_0075fddd(c); return true;
    case 0x75fde4: fn_0075fde4(c); return true;
    case 0x75fdf0: fn_0075fdf0(c); return true;
    case 0x75fe05: fn_0075fe05(c); return true;
    case 0x75fe12: fn_0075fe12(c); return true;
    case 0x75fe17: fn_0075fe17(c); return true;
    case 0x75fe2b: fn_0075fe2b(c); return true;
    case 0x75fe31: fn_0075fe31(c); return true;
    case 0x75fe3b: fn_0075fe3b(c); return true;
    case 0x75fe3f: fn_0075fe3f(c); return true;
    case 0x75fe43: fn_0075fe43(c); return true;
    case 0x75fe4b: fn_0075fe4b(c); return true;
    case 0x75fe51: fn_0075fe51(c); return true;
    case 0x75fe55: fn_0075fe55(c); return true;
    case 0x75fe5c: fn_0075fe5c(c); return true;
    case 0x75fe60: fn_0075fe60(c); return true;
    case 0x75fe64: fn_0075fe64(c); return true;
    case 0x75fe77: fn_0075fe77(c); return true;
    case 0x75fe87: fn_0075fe87(c); return true;
    case 0x75fe8e: fn_0075fe8e(c); return true;
    case 0x75fe96: fn_0075fe96(c); return true;
    case 0x75fea1: fn_0075fea1(c); return true;
    case 0x75fea3: fn_0075fea3(c); return true;
    case 0x75feb2: fn_0075feb2(c); return true;
    case 0x75fecb: fn_0075fecb(c); return true;
    case 0x75fecf: fn_0075fecf(c); return true;
    case 0x75fed9: fn_0075fed9(c); return true;
    case 0x75fedd: fn_0075fedd(c); return true;
    case 0x75fee1: fn_0075fee1(c); return true;
    case 0x75fee9: fn_0075fee9(c); return true;
    case 0x75fef6: fn_0075fef6(c); return true;
    case 0x75ff00: fn_0075ff00(c); return true;
    case 0x75ff0f: fn_0075ff0f(c); return true;
    case 0x75ff19: fn_0075ff19(c); return true;
    case 0x75ff20: fn_0075ff20(c); return true;
    case 0x75ff30: fn_0075ff30(c); return true;
    case 0x75ff3a: fn_0075ff3a(c); return true;
    case 0x75ff3e: fn_0075ff3e(c); return true;
    case 0x75ff42: fn_0075ff42(c); return true;
    case 0x75ff4a: fn_0075ff4a(c); return true;
    case 0x75ff50: fn_0075ff50(c); return true;
    case 0x75ff57: fn_0075ff57(c); return true;
    case 0x75ff5b: fn_0075ff5b(c); return true;
    case 0x75ff5f: fn_0075ff5f(c); return true;
    case 0x75ff6b: fn_0075ff6b(c); return true;
    case 0x75ff70: fn_0075ff70(c); return true;
    case 0x75ff7a: fn_0075ff7a(c); return true;
    case 0x75ff84: fn_0075ff84(c); return true;
    case 0x75ff88: fn_0075ff88(c); return true;
    case 0x75ff8c: fn_0075ff8c(c); return true;
    case 0x75ff94: fn_0075ff94(c); return true;
    case 0x75ff97: fn_0075ff97(c); return true;
    case 0x75ff9d: fn_0075ff9d(c); return true;
    case 0x75ffa0: fn_0075ffa0(c); return true;
    case 0x75ffa2: fn_0075ffa2(c); return true;
    case 0x75ffa8: fn_0075ffa8(c); return true;
    case 0x75ffc0: fn_0075ffc0(c); return true;
    case 0x75ffcd: fn_0075ffcd(c); return true;
    case 0x75ffd4: fn_0075ffd4(c); return true;
    default: return false;
    }
}
