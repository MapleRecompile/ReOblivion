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
__attribute__((noinline)) void fn_008e4750(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4750 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4750u; recomp_jump(c, 0x8e4753u); return;
}
__attribute__((noinline)) void fn_008e4753(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4753 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4756 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4757 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4759 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e475b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4760u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e475bu; recomp_jump(c, 0x8e4760u); return;
}
__attribute__((noinline)) void fn_008e4760(X86 *RECOMP_CTX c) {
    {   /* 008e4760 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4763u; recomp_jump(c, 0x8e476du); return; }  /* 008e4763 JNE 0x8e476d */
    c->eip = 0x8e4763u; recomp_jump(c, 0x8e4765u); return;
}
__attribute__((noinline)) void fn_008e4765(X86 *RECOMP_CTX c) {
    {   /* 008e4765 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e476au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4765u; recomp_jump(c, 0x8e476au); return;
}
__attribute__((noinline)) void fn_008e476a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e476a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e476au; recomp_jump(c, 0x8e476du); return;
}
__attribute__((noinline)) void fn_008e476d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e476d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4770 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4771 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4772 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4774 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4779u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4774u; recomp_jump(c, 0x8e4779u); return;
}
__attribute__((noinline)) void fn_008e4779(X86 *RECOMP_CTX c) {
    {   /* 008e4779 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e477cu; recomp_jump(c, 0x8e4786u); return; }  /* 008e477c JNE 0x8e4786 */
    c->eip = 0x8e477cu; recomp_jump(c, 0x8e477eu); return;
}
__attribute__((noinline)) void fn_008e477e(X86 *RECOMP_CTX c) {
    {   /* 008e477e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4783u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e477eu; recomp_jump(c, 0x8e4783u); return;
}
__attribute__((noinline)) void fn_008e4783(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4783 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4783u; recomp_jump(c, 0x8e4786u); return;
}
__attribute__((noinline)) void fn_008e4786(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4786 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4789 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e478a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e478c PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e478e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4793u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e478eu; recomp_jump(c, 0x8e4793u); return;
}
__attribute__((noinline)) void fn_008e4793(X86 *RECOMP_CTX c) {
    {   /* 008e4793 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4796u; recomp_jump(c, 0x8e47a0u); return; }  /* 008e4796 JNE 0x8e47a0 */
    c->eip = 0x8e4796u; recomp_jump(c, 0x8e4798u); return;
}
__attribute__((noinline)) void fn_008e4798(X86 *RECOMP_CTX c) {
    {   /* 008e4798 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e479du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4798u; recomp_jump(c, 0x8e479du); return;
}
__attribute__((noinline)) void fn_008e479d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e479d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e479du; recomp_jump(c, 0x8e47a0u); return;
}
__attribute__((noinline)) void fn_008e47a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e47a0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e47a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47a4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47a6 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47a8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e47adu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e47a8u; recomp_jump(c, 0x8e47adu); return;
}
__attribute__((noinline)) void fn_008e47ad(X86 *RECOMP_CTX c) {
    {   /* 008e47ad CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e47b0u; recomp_jump(c, 0x8e47bau); return; }  /* 008e47b0 JNE 0x8e47ba */
    c->eip = 0x8e47b0u; recomp_jump(c, 0x8e47b2u); return;
}
__attribute__((noinline)) void fn_008e47b2(X86 *RECOMP_CTX c) {
    {   /* 008e47b2 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e47b7u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e47b2u; recomp_jump(c, 0x8e47b7u); return;
}
__attribute__((noinline)) void fn_008e47b7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e47b7 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e47b7u; recomp_jump(c, 0x8e47bau); return;
}
__attribute__((noinline)) void fn_008e47ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e47ba MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e47bd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47be PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47bf PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47c1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e47c6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e47c1u; recomp_jump(c, 0x8e47c6u); return;
}
__attribute__((noinline)) void fn_008e47c6(X86 *RECOMP_CTX c) {
    {   /* 008e47c6 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e47c9u; recomp_jump(c, 0x8e47d3u); return; }  /* 008e47c9 JNE 0x8e47d3 */
    c->eip = 0x8e47c9u; recomp_jump(c, 0x8e47cbu); return;
}
__attribute__((noinline)) void fn_008e47cb(X86 *RECOMP_CTX c) {
    {   /* 008e47cb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e47d0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e47cbu; recomp_jump(c, 0x8e47d0u); return;
}
__attribute__((noinline)) void fn_008e47d0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e47d0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e47d0u; recomp_jump(c, 0x8e47d3u); return;
}
__attribute__((noinline)) void fn_008e47d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e47d3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e47d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47d8 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e47da CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e47dfu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e47dau; recomp_jump(c, 0x8e47dfu); return;
}
__attribute__((noinline)) void fn_008e47df(X86 *RECOMP_CTX c) {
    {   /* 008e47df CMP ESI,dword ptr [0xb520b0] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb520b0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb5064cu, (uint32_t)(c->r[3]));  /* 008e47e5 MOV dword ptr [0xb5064c],EBX */
    wr32(0xb50cd4u, (uint32_t)(c->r[3]));  /* 008e47eb MOV dword ptr [0xb50cd4],EBX */
    if (c->eflags_zf) { c->eip = 0x8e47f1u; recomp_jump(c, 0x8e4810u); return; }  /* 008e47f1 JE 0x8e4810 */
    c->eip = 0x8e47f1u; recomp_jump(c, 0x8e47f3u); return;
}
__attribute__((noinline)) void fn_008e47f3(X86 *RECOMP_CTX c) {
    {   /* 008e47f3 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e47f6u; recomp_jump(c, 0x8e47ffu); return; }  /* 008e47f6 JNE 0x8e47ff */
    c->eip = 0x8e47f6u; recomp_jump(c, 0x8e47f8u); return;
}
__attribute__((noinline)) void fn_008e47f8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e47f8 MOV ECX,ESI */
    {   /* 008e47fa CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e47ffu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e47fau; recomp_jump(c, 0x8e47ffu); return;
}
__attribute__((noinline)) void fn_008e47ff(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb520b0u);  /* 008e47ff MOV ESI,dword ptr [0xb520b0] */
    {   /* 008e4805 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008e4807 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8e480bu; recomp_jump(c, 0x8e4810u); return; }  /* 008e480b JE 0x8e4810 */
    c->eip = 0x8e480bu; recomp_jump(c, 0x8e480du); return;
}
__attribute__((noinline)) void fn_008e480d(X86 *RECOMP_CTX c) {
    {   /* 008e480d INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e480du; recomp_jump(c, 0x8e4810u); return;
}
__attribute__((noinline)) void fn_008e4810(X86 *RECOMP_CTX c) {
    {   /* 008e4810 CMP dword ptr [ESI + 0x18],0x2 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8e4814u; recomp_jump(c, 0x8e48ffu); return; }  /* 008e4814 JAE 0x8e48ff */
    c->eip = 0x8e4814u; recomp_jump(c, 0x8e481au); return;
}
__attribute__((noinline)) void fn_008e481a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008e481a LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008e481e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e481f CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4824u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8e481fu; recomp_jump(c, 0x8e4824u); return;
}
__attribute__((noinline)) void fn_008e4824(X86 *RECOMP_CTX c) {
    {   /* 008e4824 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008e4827 MOV EDI,EAX */
    {   /* 008e4829 CMP EBP,dword ptr [EDI] */
        uint32_t a_ = c->r[5], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x4u));  /* 008e482b MOV byte ptr [ESP + 0x24],0x4 */
    if (c->eflags_zf) { c->eip = 0x8e4830u; recomp_jump(c, 0x8e484fu); return; }  /* 008e4830 JE 0x8e484f */
    c->eip = 0x8e4830u; recomp_jump(c, 0x8e4832u); return;
}
__attribute__((noinline)) void fn_008e4832(X86 *RECOMP_CTX c) {
    {   /* 008e4832 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e4834u; recomp_jump(c, 0x8e4842u); return; }  /* 008e4834 JE 0x8e4842 */
    c->eip = 0x8e4834u; recomp_jump(c, 0x8e4836u); return;
}
__attribute__((noinline)) void fn_008e4836(X86 *RECOMP_CTX c) {
    {   /* 008e4836 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8e4839u; recomp_jump(c, 0x8e4842u); return; }  /* 008e4839 JNE 0x8e4842 */
    c->eip = 0x8e4839u; recomp_jump(c, 0x8e483bu); return;
}
__attribute__((noinline)) void fn_008e483b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008e483b MOV ECX,EBP */
    {   /* 008e483d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4842u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e483du; recomp_jump(c, 0x8e4842u); return;
}
__attribute__((noinline)) void fn_008e4842(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 008e4842 MOV EBP,dword ptr [EDI] */
    {   /* 008e4844 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 008e4846 MOV dword ptr [ESP + 0x10],EBP */
    if (c->eflags_zf) { c->eip = 0x8e484au; recomp_jump(c, 0x8e484fu); return; }  /* 008e484a JE 0x8e484f */
    c->eip = 0x8e484au; recomp_jump(c, 0x8e484cu); return;
}
__attribute__((noinline)) void fn_008e484c(X86 *RECOMP_CTX c) {
    {   /* 008e484c INC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e484cu; recomp_jump(c, 0x8e484fu); return;
}
__attribute__((noinline)) void fn_008e484f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008e484f MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4853 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008e4855 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e485au; recomp_jump(c, 0x8e4872u); return; }  /* 008e485a JE 0x8e4872 */
    c->eip = 0x8e485au; recomp_jump(c, 0x8e485cu); return;
}
__attribute__((noinline)) void fn_008e485c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008e485c MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008e485f MOV ECX,EAX */
    {   /* 008e4861 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008e4864 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[7];  /* 008e4865 MOV EDX,EDI */
    {   /* 008e4867 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008e4869 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8e486bu; recomp_jump(c, 0x8e4872u); return; }  /* 008e486b JNE 0x8e4872 */
    c->eip = 0x8e486bu; recomp_jump(c, 0x8e486du); return;
}
__attribute__((noinline)) void fn_008e486d(X86 *RECOMP_CTX c) {
    {   /* 008e486d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4872u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e486du; recomp_jump(c, 0x8e4872u); return;
}
__attribute__((noinline)) void fn_008e4872(X86 *RECOMP_CTX c) {
    {   /* 008e4872 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4874 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4876 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4877 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4878 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e487du);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8e4878u; recomp_jump(c, 0x8e487du); return;
}
__attribute__((noinline)) void fn_008e487d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008e487d MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008e4880 ADD ESP,0x10 */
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
    {   /* 008e4883 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4884 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008e4885 MOV ECX,ESI */
    {   /* 008e4887 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e488cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8e4887u; recomp_jump(c, 0x8e488cu); return;
}
__attribute__((noinline)) void fn_008e488c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008e488c LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008e4890 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4891 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4896u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8e4891u; recomp_jump(c, 0x8e4896u); return;
}
__attribute__((noinline)) void fn_008e4896(X86 *RECOMP_CTX c) {
    {   /* 008e4896 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008e4899 MOV EDI,EAX */
    {   /* 008e489b CMP EBP,dword ptr [EDI] */
        uint32_t a_ = c->r[5], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x5u));  /* 008e489d MOV byte ptr [ESP + 0x24],0x5 */
    if (c->eflags_zf) { c->eip = 0x8e48a2u; recomp_jump(c, 0x8e48c1u); return; }  /* 008e48a2 JE 0x8e48c1 */
    c->eip = 0x8e48a2u; recomp_jump(c, 0x8e48a4u); return;
}
__attribute__((noinline)) void fn_008e48a4(X86 *RECOMP_CTX c) {
    {   /* 008e48a4 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e48a6u; recomp_jump(c, 0x8e48b4u); return; }  /* 008e48a6 JE 0x8e48b4 */
    c->eip = 0x8e48a6u; recomp_jump(c, 0x8e48a8u); return;
}
__attribute__((noinline)) void fn_008e48a8(X86 *RECOMP_CTX c) {
    {   /* 008e48a8 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8e48abu; recomp_jump(c, 0x8e48b4u); return; }  /* 008e48ab JNE 0x8e48b4 */
    c->eip = 0x8e48abu; recomp_jump(c, 0x8e48adu); return;
}
__attribute__((noinline)) void fn_008e48ad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008e48ad MOV ECX,EBP */
    {   /* 008e48af CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e48b4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e48afu; recomp_jump(c, 0x8e48b4u); return;
}
__attribute__((noinline)) void fn_008e48b4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 008e48b4 MOV EBP,dword ptr [EDI] */
    {   /* 008e48b6 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 008e48b8 MOV dword ptr [ESP + 0x10],EBP */
    if (c->eflags_zf) { c->eip = 0x8e48bcu; recomp_jump(c, 0x8e48c1u); return; }  /* 008e48bc JE 0x8e48c1 */
    c->eip = 0x8e48bcu; recomp_jump(c, 0x8e48beu); return;
}
__attribute__((noinline)) void fn_008e48be(X86 *RECOMP_CTX c) {
    {   /* 008e48be INC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e48beu; recomp_jump(c, 0x8e48c1u); return;
}
__attribute__((noinline)) void fn_008e48c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008e48c1 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008e48c5 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008e48c7 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e48ccu; recomp_jump(c, 0x8e48e4u); return; }  /* 008e48cc JE 0x8e48e4 */
    c->eip = 0x8e48ccu; recomp_jump(c, 0x8e48ceu); return;
}
__attribute__((noinline)) void fn_008e48ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008e48ce MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008e48d1 MOV ECX,EAX */
    {   /* 008e48d3 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008e48d6 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[7];  /* 008e48d7 MOV EDX,EDI */
    {   /* 008e48d9 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008e48db MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8e48ddu; recomp_jump(c, 0x8e48e4u); return; }  /* 008e48dd JNE 0x8e48e4 */
    c->eip = 0x8e48ddu; recomp_jump(c, 0x8e48dfu); return;
}
__attribute__((noinline)) void fn_008e48df(X86 *RECOMP_CTX c) {
    {   /* 008e48df CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e48e4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e48dfu; recomp_jump(c, 0x8e48e4u); return;
}
__attribute__((noinline)) void fn_008e48e4(X86 *RECOMP_CTX c) {
    {   /* 008e48e4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e48e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e48e8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e48ea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e48eb CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e48f0u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8e48ebu; recomp_jump(c, 0x8e48f0u); return;
}
__attribute__((noinline)) void fn_008e48f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 008e48f0 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 008e48f3 ADD ESP,0x10 */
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
    {   /* 008e48f6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e48f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008e48f8 MOV ECX,ESI */
    {   /* 008e48fa CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e48ffu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8e48fau; recomp_jump(c, 0x8e48ffu); return;
}
__attribute__((noinline)) void fn_008e48ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51720u);  /* 008e48ff MOV EAX,dword ptr [0xb51720] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e4904 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e4907 CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e4909 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e490bu; recomp_jump(c, 0x8e493cu); return; }  /* 008e490b JE 0x8e493c */
    c->eip = 0x8e490bu; recomp_jump(c, 0x8e490du); return;
}
__attribute__((noinline)) void fn_008e490d(X86 *RECOMP_CTX c) {
    {   /* 008e490d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e490fu; recomp_jump(c, 0x8e492bu); return; }  /* 008e490f JE 0x8e492b */
    c->eip = 0x8e490fu; recomp_jump(c, 0x8e4911u); return;
}
__attribute__((noinline)) void fn_008e4911(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008e4911 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008e4914 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4915 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e491bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4915u; recomp_jump(c, 0x8e491bu); return;
}
__attribute__((noinline)) void fn_008e491b(X86 *RECOMP_CTX c) {
    {   /* 008e491b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e491du; recomp_jump(c, 0x8e492bu); return; }  /* 008e491d JNE 0x8e492b */
    c->eip = 0x8e491du; recomp_jump(c, 0x8e491fu); return;
}
__attribute__((noinline)) void fn_008e491f(X86 *RECOMP_CTX c) {
    {   /* 008e491f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e4921u; recomp_jump(c, 0x8e492bu); return; }  /* 008e4921 JE 0x8e492b */
    c->eip = 0x8e4921u; recomp_jump(c, 0x8e4923u); return;
}
__attribute__((noinline)) void fn_008e4923(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e4923 MOV EDX,dword ptr [EDI] */
    {   /* 008e4925 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4927 MOV ECX,EDI */
    {   /* 008e4929 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e492bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4929u; recomp_jump(c, 0x8e492bu); return;
}
__attribute__((noinline)) void fn_008e492b(X86 *RECOMP_CTX c) {
    {   /* 008e492b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 008e492d MOV dword ptr [ESI + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x8e4930u; recomp_jump(c, 0x8e493cu); return; }  /* 008e4930 JE 0x8e493c */
    c->eip = 0x8e4930u; recomp_jump(c, 0x8e4932u); return;
}
__attribute__((noinline)) void fn_008e4932(X86 *RECOMP_CTX c) {
    {   /* 008e4932 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e4935 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4936 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e493cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4936u; recomp_jump(c, 0x8e493cu); return;
}
__attribute__((noinline)) void fn_008e493c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb5199cu);  /* 008e493c MOV EAX,dword ptr [0xb5199c] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e4941 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e4944 CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e4946 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4948u; recomp_jump(c, 0x8e4979u); return; }  /* 008e4948 JE 0x8e4979 */
    c->eip = 0x8e4948u; recomp_jump(c, 0x8e494au); return;
}
__attribute__((noinline)) void fn_008e494a(X86 *RECOMP_CTX c) {
    {   /* 008e494a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e494cu; recomp_jump(c, 0x8e4968u); return; }  /* 008e494c JE 0x8e4968 */
    c->eip = 0x8e494cu; recomp_jump(c, 0x8e494eu); return;
}
__attribute__((noinline)) void fn_008e494e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e494e LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e4951 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4952 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4958u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4952u; recomp_jump(c, 0x8e4958u); return;
}
__attribute__((noinline)) void fn_008e4958(X86 *RECOMP_CTX c) {
    {   /* 008e4958 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e495au; recomp_jump(c, 0x8e4968u); return; }  /* 008e495a JNE 0x8e4968 */
    c->eip = 0x8e495au; recomp_jump(c, 0x8e495cu); return;
}
__attribute__((noinline)) void fn_008e495c(X86 *RECOMP_CTX c) {
    {   /* 008e495c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e495eu; recomp_jump(c, 0x8e4968u); return; }  /* 008e495e JE 0x8e4968 */
    c->eip = 0x8e495eu; recomp_jump(c, 0x8e4960u); return;
}
__attribute__((noinline)) void fn_008e4960(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e4960 MOV EDX,dword ptr [EDI] */
    {   /* 008e4962 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4964 MOV ECX,EDI */
    {   /* 008e4966 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4968u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4966u; recomp_jump(c, 0x8e4968u); return;
}
__attribute__((noinline)) void fn_008e4968(X86 *RECOMP_CTX c) {
    {   /* 008e4968 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008e496a MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8e496du; recomp_jump(c, 0x8e4979u); return; }  /* 008e496d JE 0x8e4979 */
    c->eip = 0x8e496du; recomp_jump(c, 0x8e496fu); return;
}
__attribute__((noinline)) void fn_008e496f(X86 *RECOMP_CTX c) {
    {   /* 008e496f ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e4972 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4973 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4979u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4973u; recomp_jump(c, 0x8e4979u); return;
}
__attribute__((noinline)) void fn_008e4979(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008e4979 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008e497c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e497e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x8e497fu; recomp_jump(c, 0x8e4989u); return; }  /* 008e497f JNE 0x8e4989 */
    c->eip = 0x8e497fu; recomp_jump(c, 0x8e4981u); return;
}
__attribute__((noinline)) void fn_008e4981(X86 *RECOMP_CTX c) {
    {   /* 008e4981 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4986u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4981u; recomp_jump(c, 0x8e4986u); return;
}
__attribute__((noinline)) void fn_008e4986(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4986 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4986u; recomp_jump(c, 0x8e4989u); return;
}
__attribute__((noinline)) void fn_008e4989(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4989 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e498c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e498e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e498f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4991 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4993 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4998u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4993u; recomp_jump(c, 0x8e4998u); return;
}
__attribute__((noinline)) void fn_008e4998(X86 *RECOMP_CTX c) {
    {   /* 008e4998 CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e499bu; recomp_jump(c, 0x8e49a5u); return; }  /* 008e499b JNE 0x8e49a5 */
    c->eip = 0x8e499bu; recomp_jump(c, 0x8e499du); return;
}
__attribute__((noinline)) void fn_008e499d(X86 *RECOMP_CTX c) {
    {   /* 008e499d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49a2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e499du; recomp_jump(c, 0x8e49a2u); return;
}
__attribute__((noinline)) void fn_008e49a2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e49a2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e49a2u; recomp_jump(c, 0x8e49a5u); return;
}
__attribute__((noinline)) void fn_008e49a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e49a5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e49a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49a9 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49ab PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49ad CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49b2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e49adu; recomp_jump(c, 0x8e49b2u); return;
}
__attribute__((noinline)) void fn_008e49b2(X86 *RECOMP_CTX c) {
    {   /* 008e49b2 CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e49b5u; recomp_jump(c, 0x8e49bfu); return; }  /* 008e49b5 JNE 0x8e49bf */
    c->eip = 0x8e49b5u; recomp_jump(c, 0x8e49b7u); return;
}
__attribute__((noinline)) void fn_008e49b7(X86 *RECOMP_CTX c) {
    {   /* 008e49b7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49bcu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e49b7u; recomp_jump(c, 0x8e49bcu); return;
}
__attribute__((noinline)) void fn_008e49bc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e49bc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e49bcu; recomp_jump(c, 0x8e49bfu); return;
}
__attribute__((noinline)) void fn_008e49bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e49bf MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e49c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49c3 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49c5 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49c7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49ccu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e49c7u; recomp_jump(c, 0x8e49ccu); return;
}
__attribute__((noinline)) void fn_008e49cc(X86 *RECOMP_CTX c) {
    {   /* 008e49cc CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e49cfu; recomp_jump(c, 0x8e49d9u); return; }  /* 008e49cf JNE 0x8e49d9 */
    c->eip = 0x8e49cfu; recomp_jump(c, 0x8e49d1u); return;
}
__attribute__((noinline)) void fn_008e49d1(X86 *RECOMP_CTX c) {
    {   /* 008e49d1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49d6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e49d1u; recomp_jump(c, 0x8e49d6u); return;
}
__attribute__((noinline)) void fn_008e49d6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e49d6 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e49d6u; recomp_jump(c, 0x8e49d9u); return;
}
__attribute__((noinline)) void fn_008e49d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e49d9 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e49dc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49dd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49de PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49e0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49e5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e49e0u; recomp_jump(c, 0x8e49e5u); return;
}
__attribute__((noinline)) void fn_008e49e5(X86 *RECOMP_CTX c) {
    {   /* 008e49e5 CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e49e8u; recomp_jump(c, 0x8e49f2u); return; }  /* 008e49e8 JNE 0x8e49f2 */
    c->eip = 0x8e49e8u; recomp_jump(c, 0x8e49eau); return;
}
__attribute__((noinline)) void fn_008e49ea(X86 *RECOMP_CTX c) {
    {   /* 008e49ea CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49efu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e49eau; recomp_jump(c, 0x8e49efu); return;
}
__attribute__((noinline)) void fn_008e49ef(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e49ef MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e49efu; recomp_jump(c, 0x8e49f2u); return;
}
__attribute__((noinline)) void fn_008e49f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e49f2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e49f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49f6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49f8 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e49fa CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e49ffu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e49fau; recomp_jump(c, 0x8e49ffu); return;
}
__attribute__((noinline)) void fn_008e49ff(X86 *RECOMP_CTX c) {
    {   /* 008e49ff CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4a02u; recomp_jump(c, 0x8e4a0cu); return; }  /* 008e4a02 JNE 0x8e4a0c */
    c->eip = 0x8e4a02u; recomp_jump(c, 0x8e4a04u); return;
}
__attribute__((noinline)) void fn_008e4a04(X86 *RECOMP_CTX c) {
    {   /* 008e4a04 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a09u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4a04u; recomp_jump(c, 0x8e4a09u); return;
}
__attribute__((noinline)) void fn_008e4a09(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4a09 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4a09u; recomp_jump(c, 0x8e4a0cu); return;
}
__attribute__((noinline)) void fn_008e4a0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4a0c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4a0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a10 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a12 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a14 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a19u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4a14u; recomp_jump(c, 0x8e4a19u); return;
}
__attribute__((noinline)) void fn_008e4a19(X86 *RECOMP_CTX c) {
    {   /* 008e4a19 CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4a1cu; recomp_jump(c, 0x8e4a26u); return; }  /* 008e4a1c JNE 0x8e4a26 */
    c->eip = 0x8e4a1cu; recomp_jump(c, 0x8e4a1eu); return;
}
__attribute__((noinline)) void fn_008e4a1e(X86 *RECOMP_CTX c) {
    {   /* 008e4a1e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a23u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4a1eu; recomp_jump(c, 0x8e4a23u); return;
}
__attribute__((noinline)) void fn_008e4a23(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4a23 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4a23u; recomp_jump(c, 0x8e4a26u); return;
}
__attribute__((noinline)) void fn_008e4a26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4a26 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4a29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a2a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a2b PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a2d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a32u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4a2du; recomp_jump(c, 0x8e4a32u); return;
}
__attribute__((noinline)) void fn_008e4a32(X86 *RECOMP_CTX c) {
    {   /* 008e4a32 CMP dword ptr [ESI + 0x30],EDI */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4a35u; recomp_jump(c, 0x8e4a3fu); return; }  /* 008e4a35 JNE 0x8e4a3f */
    c->eip = 0x8e4a35u; recomp_jump(c, 0x8e4a37u); return;
}
__attribute__((noinline)) void fn_008e4a37(X86 *RECOMP_CTX c) {
    {   /* 008e4a37 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a3cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4a37u; recomp_jump(c, 0x8e4a3cu); return;
}
__attribute__((noinline)) void fn_008e4a3c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4a3c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4a3cu; recomp_jump(c, 0x8e4a3fu); return;
}
__attribute__((noinline)) void fn_008e4a3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4a3f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4a42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a43 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a44 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4a46 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a4bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4a46u; recomp_jump(c, 0x8e4a4bu); return;
}
__attribute__((noinline)) void fn_008e4a4b(X86 *RECOMP_CTX c) {
    wr32(0xb50650u, (uint32_t)(c->r[7]));  /* 008e4a4b MOV dword ptr [0xb50650],EDI */
    wr32(0xb50cd8u, (uint32_t)(c->r[7]));  /* 008e4a51 MOV dword ptr [0xb50cd8],EDI */
    {   /* 008e4a57 CMP EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 008e4a59 MOV byte ptr [ESP + 0x20],0x0 */
    {   /* 008e4a5e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x8e4a5fu; recomp_jump(c, 0x8e4a6du); return; }  /* 008e4a5f JE 0x8e4a6d */
    c->eip = 0x8e4a5fu; recomp_jump(c, 0x8e4a61u); return;
}
__attribute__((noinline)) void fn_008e4a61(X86 *RECOMP_CTX c) {
    {   /* 008e4a61 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8e4a64u; recomp_jump(c, 0x8e4a6du); return; }  /* 008e4a64 JNE 0x8e4a6d */
    c->eip = 0x8e4a64u; recomp_jump(c, 0x8e4a66u); return;
}
__attribute__((noinline)) void fn_008e4a66(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008e4a66 MOV ECX,EBP */
    {   /* 008e4a68 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a6du);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e4a68u; recomp_jump(c, 0x8e4a6du); return;
}
__attribute__((noinline)) void fn_008e4a6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008e4a6d MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008e4a70 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008e4a71 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008e4a79 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8e4a7cu; recomp_jump(c, 0x8e4a85u); return; }  /* 008e4a7c JNE 0x8e4a85 */
    c->eip = 0x8e4a7cu; recomp_jump(c, 0x8e4a7eu); return;
}
__attribute__((noinline)) void fn_008e4a7e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e4a7e MOV ECX,ESI */
    {   /* 008e4a80 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4a85u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e4a80u; recomp_jump(c, 0x8e4a85u); return;
}
__attribute__((noinline)) void fn_008e4a85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008e4a85 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008e4a89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008e4a8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008e4a8b MOV dword ptr FS:[0x0],ECX */
    {   /* 008e4a92 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008e4a95 RET */
}
__attribute__((noinline)) void fn_008e4aa0(X86 *RECOMP_CTX c) {
    {   /* 008e4aa0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4aa2 PUSH 0x9936a8 */
        uint32_t v_ = 0x9936a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008e4aa7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008e4aad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008e4aae MOV dword ptr FS:[0x0],ESP */
    {   /* 008e4ab5 SUB ESP,0xc */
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
    {   /* 008e4ab8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ab9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4aba XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4abc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4abd XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008e4abf MOV dword ptr [ESP + 0x10],ESI */
    {   /* 008e4ac3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 008e4ac5 MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 008e4ac9 MOV dword ptr [ESP + 0xc],EDI */
    c->r[0] = rd32(0xb51ff8u);  /* 008e4acd MOV EAX,dword ptr [0xb51ff8] */
    {   /* 008e4ad2 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 008e4ad4 MOV byte ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e4ad9u; recomp_jump(c, 0x8e4ae8u); return; }  /* 008e4ad9 JE 0x8e4ae8 */
    c->eip = 0x8e4ad9u; recomp_jump(c, 0x8e4adbu); return;
}
__attribute__((noinline)) void fn_008e4adb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008e4adb MOV ESI,EAX */
    {   /* 008e4add CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008e4adf MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x8e4ae3u; recomp_jump(c, 0x8e4ae8u); return; }  /* 008e4ae3 JE 0x8e4ae8 */
    c->eip = 0x8e4ae3u; recomp_jump(c, 0x8e4ae5u); return;
}
__attribute__((noinline)) void fn_008e4ae5(X86 *RECOMP_CTX c) {
    {   /* 008e4ae5 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e4ae5u; recomp_jump(c, 0x8e4ae8u); return;
}
__attribute__((noinline)) void fn_008e4ae8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 008e4ae8 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 008e4aeb CMP EAX,0x1 */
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
    {   /* 008e4aee PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x8e4aefu; recomp_jump(c, 0x8e4b4eu); return; }  /* 008e4aef JAE 0x8e4b4e */
    c->eip = 0x8e4aefu; recomp_jump(c, 0x8e4af1u); return;
}
__attribute__((noinline)) void fn_008e4af1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008e4af1 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4af5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4af6 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4afbu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8e4af6u; recomp_jump(c, 0x8e4afbu); return;
}
__attribute__((noinline)) void fn_008e4afb(X86 *RECOMP_CTX c) {
    {   /* 008e4afb ADD ESP,0x4 */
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
    c->r[0] = rd32(c->r[0]);  /* 008e4afe MOV EAX,dword ptr [EAX] */
    {   /* 008e4b00 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4b02u; recomp_jump(c, 0x8e4b11u); return; }  /* 008e4b02 JE 0x8e4b11 */
    c->eip = 0x8e4b02u; recomp_jump(c, 0x8e4b04u); return;
}
__attribute__((noinline)) void fn_008e4b04(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008e4b04 MOV EDI,EAX */
    c->r[0] = rd32((c->r[7] + 0x5cu));  /* 008e4b06 MOV EAX,dword ptr [EDI + 0x5c] */
    {   /* 008e4b09 INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 008e4b0a MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[7] + 0x5cu), (uint32_t)(c->r[0]));  /* 008e4b0e MOV dword ptr [EDI + 0x5c],EAX */
    c->eip = 0x8e4b0eu; recomp_jump(c, 0x8e4b11u); return;
}
__attribute__((noinline)) void fn_008e4b11(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008e4b11 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4b15 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008e4b17 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e4b1cu; recomp_jump(c, 0x8e4b34u); return; }  /* 008e4b1c JE 0x8e4b34 */
    c->eip = 0x8e4b1cu; recomp_jump(c, 0x8e4b1eu); return;
}
__attribute__((noinline)) void fn_008e4b1e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x5cu));  /* 008e4b1e MOV EBP,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008e4b21 MOV ECX,EAX */
    {   /* 008e4b23 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008e4b26 DEC EBP */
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
    c->r[2] = c->r[5];  /* 008e4b27 MOV EDX,EBP */
    {   /* 008e4b29 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 008e4b2b MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x8e4b2du; recomp_jump(c, 0x8e4b34u); return; }  /* 008e4b2d JNE 0x8e4b34 */
    c->eip = 0x8e4b2du; recomp_jump(c, 0x8e4b2fu); return;
}
__attribute__((noinline)) void fn_008e4b2f(X86 *RECOMP_CTX c) {
    {   /* 008e4b2f CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4b34u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e4b2fu; recomp_jump(c, 0x8e4b34u); return;
}
__attribute__((noinline)) void fn_008e4b34(X86 *RECOMP_CTX c) {
    {   /* 008e4b34 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b36 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b38 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b3a CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4b3fu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8e4b3au; recomp_jump(c, 0x8e4b3fu); return;
}
__attribute__((noinline)) void fn_008e4b3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008e4b3f MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008e4b42 ADD ESP,0x10 */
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
    {   /* 008e4b45 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008e4b47 MOV ECX,ESI */
    {   /* 008e4b49 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4b4eu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8e4b49u; recomp_jump(c, 0x8e4b4eu); return;
}
__attribute__((noinline)) void fn_008e4b4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516e8u);  /* 008e4b4e MOV EAX,dword ptr [0xb516e8] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e4b53 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e4b56 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e4b58 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4b5au; recomp_jump(c, 0x8e4b8bu); return; }  /* 008e4b5a JE 0x8e4b8b */
    c->eip = 0x8e4b5au; recomp_jump(c, 0x8e4b5cu); return;
}
__attribute__((noinline)) void fn_008e4b5c(X86 *RECOMP_CTX c) {
    {   /* 008e4b5c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4b5eu; recomp_jump(c, 0x8e4b7au); return; }  /* 008e4b5e JE 0x8e4b7a */
    c->eip = 0x8e4b5eu; recomp_jump(c, 0x8e4b60u); return;
}
__attribute__((noinline)) void fn_008e4b60(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008e4b60 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008e4b63 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b64 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4b6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4b64u; recomp_jump(c, 0x8e4b6au); return;
}
__attribute__((noinline)) void fn_008e4b6a(X86 *RECOMP_CTX c) {
    {   /* 008e4b6a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e4b6cu; recomp_jump(c, 0x8e4b7au); return; }  /* 008e4b6c JNE 0x8e4b7a */
    c->eip = 0x8e4b6cu; recomp_jump(c, 0x8e4b6eu); return;
}
__attribute__((noinline)) void fn_008e4b6e(X86 *RECOMP_CTX c) {
    {   /* 008e4b6e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4b70u; recomp_jump(c, 0x8e4b7au); return; }  /* 008e4b70 JE 0x8e4b7a */
    c->eip = 0x8e4b70u; recomp_jump(c, 0x8e4b72u); return;
}
__attribute__((noinline)) void fn_008e4b72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008e4b72 MOV EAX,dword ptr [EDI] */
    {   /* 008e4b74 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4b76 MOV ECX,EDI */
    {   /* 008e4b78 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4b7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4b78u; recomp_jump(c, 0x8e4b7au); return;
}
__attribute__((noinline)) void fn_008e4b7a(X86 *RECOMP_CTX c) {
    {   /* 008e4b7a CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008e4b7c MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4b7fu; recomp_jump(c, 0x8e4b8bu); return; }  /* 008e4b7f JE 0x8e4b8b */
    c->eip = 0x8e4b7fu; recomp_jump(c, 0x8e4b81u); return;
}
__attribute__((noinline)) void fn_008e4b81(X86 *RECOMP_CTX c) {
    {   /* 008e4b81 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4b84 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4b85 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4b8bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4b85u; recomp_jump(c, 0x8e4b8bu); return;
}
__attribute__((noinline)) void fn_008e4b8b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51970u);  /* 008e4b8b MOV EAX,dword ptr [0xb51970] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e4b90 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e4b93 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e4b95 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4b97u; recomp_jump(c, 0x8e4bc8u); return; }  /* 008e4b97 JE 0x8e4bc8 */
    c->eip = 0x8e4b97u; recomp_jump(c, 0x8e4b99u); return;
}
__attribute__((noinline)) void fn_008e4b99(X86 *RECOMP_CTX c) {
    {   /* 008e4b99 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4b9bu; recomp_jump(c, 0x8e4bb7u); return; }  /* 008e4b9b JE 0x8e4bb7 */
    c->eip = 0x8e4b9bu; recomp_jump(c, 0x8e4b9du); return;
}
__attribute__((noinline)) void fn_008e4b9d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008e4b9d LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008e4ba0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ba1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4ba7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4ba1u; recomp_jump(c, 0x8e4ba7u); return;
}
__attribute__((noinline)) void fn_008e4ba7(X86 *RECOMP_CTX c) {
    {   /* 008e4ba7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e4ba9u; recomp_jump(c, 0x8e4bb7u); return; }  /* 008e4ba9 JNE 0x8e4bb7 */
    c->eip = 0x8e4ba9u; recomp_jump(c, 0x8e4babu); return;
}
__attribute__((noinline)) void fn_008e4bab(X86 *RECOMP_CTX c) {
    {   /* 008e4bab CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4badu; recomp_jump(c, 0x8e4bb7u); return; }  /* 008e4bad JE 0x8e4bb7 */
    c->eip = 0x8e4badu; recomp_jump(c, 0x8e4bafu); return;
}
__attribute__((noinline)) void fn_008e4baf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e4baf MOV EDX,dword ptr [EDI] */
    {   /* 008e4bb1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4bb3 MOV ECX,EDI */
    {   /* 008e4bb5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4bb7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4bb5u; recomp_jump(c, 0x8e4bb7u); return;
}
__attribute__((noinline)) void fn_008e4bb7(X86 *RECOMP_CTX c) {
    {   /* 008e4bb7 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008e4bb9 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4bbcu; recomp_jump(c, 0x8e4bc8u); return; }  /* 008e4bbc JE 0x8e4bc8 */
    c->eip = 0x8e4bbcu; recomp_jump(c, 0x8e4bbeu); return;
}
__attribute__((noinline)) void fn_008e4bbe(X86 *RECOMP_CTX c) {
    {   /* 008e4bbe ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4bc1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bc2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4bc8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4bc2u; recomp_jump(c, 0x8e4bc8u); return;
}
__attribute__((noinline)) void fn_008e4bc8(X86 *RECOMP_CTX c) {
    {   /* 008e4bc8 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4bcbu; recomp_jump(c, 0x8e4bd5u); return; }  /* 008e4bcb JNE 0x8e4bd5 */
    c->eip = 0x8e4bcbu; recomp_jump(c, 0x8e4bcdu); return;
}
__attribute__((noinline)) void fn_008e4bcd(X86 *RECOMP_CTX c) {
    {   /* 008e4bcd CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4bd2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4bcdu; recomp_jump(c, 0x8e4bd2u); return;
}
__attribute__((noinline)) void fn_008e4bd2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4bd2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4bd2u; recomp_jump(c, 0x8e4bd5u); return;
}
__attribute__((noinline)) void fn_008e4bd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4bd5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4bd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bd9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bda PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bdc CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4be1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4bdcu; recomp_jump(c, 0x8e4be1u); return;
}
__attribute__((noinline)) void fn_008e4be1(X86 *RECOMP_CTX c) {
    {   /* 008e4be1 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4be4u; recomp_jump(c, 0x8e4beeu); return; }  /* 008e4be4 JNE 0x8e4bee */
    c->eip = 0x8e4be4u; recomp_jump(c, 0x8e4be6u); return;
}
__attribute__((noinline)) void fn_008e4be6(X86 *RECOMP_CTX c) {
    {   /* 008e4be6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4bebu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4be6u; recomp_jump(c, 0x8e4bebu); return;
}
__attribute__((noinline)) void fn_008e4beb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4beb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4bebu; recomp_jump(c, 0x8e4beeu); return;
}
__attribute__((noinline)) void fn_008e4bee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4bee MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4bf1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bf2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bf3 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4bf5 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4bfau);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4bf5u; recomp_jump(c, 0x8e4bfau); return;
}
__attribute__((noinline)) void fn_008e4bfa(X86 *RECOMP_CTX c) {
    {   /* 008e4bfa CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4bfdu; recomp_jump(c, 0x8e4c07u); return; }  /* 008e4bfd JNE 0x8e4c07 */
    c->eip = 0x8e4bfdu; recomp_jump(c, 0x8e4bffu); return;
}
__attribute__((noinline)) void fn_008e4bff(X86 *RECOMP_CTX c) {
    {   /* 008e4bff CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c04u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4bffu; recomp_jump(c, 0x8e4c04u); return;
}
__attribute__((noinline)) void fn_008e4c04(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4c04 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4c04u; recomp_jump(c, 0x8e4c07u); return;
}
__attribute__((noinline)) void fn_008e4c07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4c07 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4c0a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c0b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c0d PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c0f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c14u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4c0fu; recomp_jump(c, 0x8e4c14u); return;
}
__attribute__((noinline)) void fn_008e4c14(X86 *RECOMP_CTX c) {
    {   /* 008e4c14 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4c17u; recomp_jump(c, 0x8e4c21u); return; }  /* 008e4c17 JNE 0x8e4c21 */
    c->eip = 0x8e4c17u; recomp_jump(c, 0x8e4c19u); return;
}
__attribute__((noinline)) void fn_008e4c19(X86 *RECOMP_CTX c) {
    {   /* 008e4c19 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c1eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4c19u; recomp_jump(c, 0x8e4c1eu); return;
}
__attribute__((noinline)) void fn_008e4c1e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4c1e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4c1eu; recomp_jump(c, 0x8e4c21u); return;
}
__attribute__((noinline)) void fn_008e4c21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4c21 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4c24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c25 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c27 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c29 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c2eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4c29u; recomp_jump(c, 0x8e4c2eu); return;
}
__attribute__((noinline)) void fn_008e4c2e(X86 *RECOMP_CTX c) {
    {   /* 008e4c2e CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4c31u; recomp_jump(c, 0x8e4c3bu); return; }  /* 008e4c31 JNE 0x8e4c3b */
    c->eip = 0x8e4c31u; recomp_jump(c, 0x8e4c33u); return;
}
__attribute__((noinline)) void fn_008e4c33(X86 *RECOMP_CTX c) {
    {   /* 008e4c33 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c38u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4c33u; recomp_jump(c, 0x8e4c38u); return;
}
__attribute__((noinline)) void fn_008e4c38(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4c38 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4c38u; recomp_jump(c, 0x8e4c3bu); return;
}
__attribute__((noinline)) void fn_008e4c3b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4c3b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4c3e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c41 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c43 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c48u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4c43u; recomp_jump(c, 0x8e4c48u); return;
}
__attribute__((noinline)) void fn_008e4c48(X86 *RECOMP_CTX c) {
    {   /* 008e4c48 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4c4bu; recomp_jump(c, 0x8e4c55u); return; }  /* 008e4c4b JNE 0x8e4c55 */
    c->eip = 0x8e4c4bu; recomp_jump(c, 0x8e4c4du); return;
}
__attribute__((noinline)) void fn_008e4c4d(X86 *RECOMP_CTX c) {
    {   /* 008e4c4d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c52u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4c4du; recomp_jump(c, 0x8e4c52u); return;
}
__attribute__((noinline)) void fn_008e4c52(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4c52 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4c52u; recomp_jump(c, 0x8e4c55u); return;
}
__attribute__((noinline)) void fn_008e4c55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4c55 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4c58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c5a PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4c5c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c61u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4c5cu; recomp_jump(c, 0x8e4c61u); return;
}
__attribute__((noinline)) void fn_008e4c61(X86 *RECOMP_CTX c) {
    {   /* 008e4c61 CMP ESI,dword ptr [0xb51ffc] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51ffcu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50598u, (uint32_t)(0x400002u));  /* 008e4c67 MOV dword ptr [0xb50598],0x400002 */
    wr32(0xb50c20u, (uint32_t)(0x20000u));  /* 008e4c71 MOV dword ptr [0xb50c20],0x20000 */
    if (c->eflags_zf) { c->eip = 0x8e4c7bu; recomp_jump(c, 0x8e4c9au); return; }  /* 008e4c7b JE 0x8e4c9a */
    c->eip = 0x8e4c7bu; recomp_jump(c, 0x8e4c7du); return;
}
__attribute__((noinline)) void fn_008e4c7d(X86 *RECOMP_CTX c) {
    {   /* 008e4c7d DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4c80u; recomp_jump(c, 0x8e4c89u); return; }  /* 008e4c80 JNE 0x8e4c89 */
    c->eip = 0x8e4c80u; recomp_jump(c, 0x8e4c82u); return;
}
__attribute__((noinline)) void fn_008e4c82(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e4c82 MOV ECX,ESI */
    {   /* 008e4c84 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4c89u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e4c84u; recomp_jump(c, 0x8e4c89u); return;
}
__attribute__((noinline)) void fn_008e4c89(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51ffcu);  /* 008e4c89 MOV ESI,dword ptr [0xb51ffc] */
    {   /* 008e4c8f CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008e4c91 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8e4c95u; recomp_jump(c, 0x8e4c9au); return; }  /* 008e4c95 JE 0x8e4c9a */
    c->eip = 0x8e4c95u; recomp_jump(c, 0x8e4c97u); return;
}
__attribute__((noinline)) void fn_008e4c97(X86 *RECOMP_CTX c) {
    {   /* 008e4c97 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e4c97u; recomp_jump(c, 0x8e4c9au); return;
}
__attribute__((noinline)) void fn_008e4c9a(X86 *RECOMP_CTX c) {
    {   /* 008e4c9a CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8e4c9eu; recomp_jump(c, 0x8e4d16u); return; }  /* 008e4c9e JAE 0x8e4d16 */
    c->eip = 0x8e4c9eu; recomp_jump(c, 0x8e4ca0u); return;
}
__attribute__((noinline)) void fn_008e4ca0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008e4ca0 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4ca4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ca5 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4caau);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8e4ca5u; recomp_jump(c, 0x8e4caau); return;
}
__attribute__((noinline)) void fn_008e4caa(X86 *RECOMP_CTX c) {
    {   /* 008e4caa ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008e4cad MOV EDI,EAX */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 008e4caf MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 008e4cb3 CMP EBP,dword ptr [EDI] */
        uint32_t a_ = c->r[5], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x3u));  /* 008e4cb5 MOV byte ptr [ESP + 0x24],0x3 */
    if (c->eflags_zf) { c->eip = 0x8e4cbau; recomp_jump(c, 0x8e4cd9u); return; }  /* 008e4cba JE 0x8e4cd9 */
    c->eip = 0x8e4cbau; recomp_jump(c, 0x8e4cbcu); return;
}
__attribute__((noinline)) void fn_008e4cbc(X86 *RECOMP_CTX c) {
    {   /* 008e4cbc CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e4cbeu; recomp_jump(c, 0x8e4cccu); return; }  /* 008e4cbe JE 0x8e4ccc */
    c->eip = 0x8e4cbeu; recomp_jump(c, 0x8e4cc0u); return;
}
__attribute__((noinline)) void fn_008e4cc0(X86 *RECOMP_CTX c) {
    {   /* 008e4cc0 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8e4cc3u; recomp_jump(c, 0x8e4cccu); return; }  /* 008e4cc3 JNE 0x8e4ccc */
    c->eip = 0x8e4cc3u; recomp_jump(c, 0x8e4cc5u); return;
}
__attribute__((noinline)) void fn_008e4cc5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008e4cc5 MOV ECX,EBP */
    {   /* 008e4cc7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4cccu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e4cc7u; recomp_jump(c, 0x8e4cccu); return;
}
__attribute__((noinline)) void fn_008e4ccc(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 008e4ccc MOV EBP,dword ptr [EDI] */
    {   /* 008e4cce CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 008e4cd0 MOV dword ptr [ESP + 0x10],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4cd4u; recomp_jump(c, 0x8e4cd9u); return; }  /* 008e4cd4 JE 0x8e4cd9 */
    c->eip = 0x8e4cd4u; recomp_jump(c, 0x8e4cd6u); return;
}
__attribute__((noinline)) void fn_008e4cd6(X86 *RECOMP_CTX c) {
    {   /* 008e4cd6 INC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e4cd6u; recomp_jump(c, 0x8e4cd9u); return;
}
__attribute__((noinline)) void fn_008e4cd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008e4cd9 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4cdd CMP EAX,EBX */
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
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008e4cdf MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e4ce4u; recomp_jump(c, 0x8e4cfcu); return; }  /* 008e4ce4 JE 0x8e4cfc */
    c->eip = 0x8e4ce4u; recomp_jump(c, 0x8e4ce6u); return;
}
__attribute__((noinline)) void fn_008e4ce6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008e4ce6 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008e4ce9 MOV ECX,EAX */
    {   /* 008e4ceb ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008e4cee DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[7];  /* 008e4cef MOV EDX,EDI */
    {   /* 008e4cf1 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008e4cf3 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8e4cf5u; recomp_jump(c, 0x8e4cfcu); return; }  /* 008e4cf5 JNE 0x8e4cfc */
    c->eip = 0x8e4cf5u; recomp_jump(c, 0x8e4cf7u); return;
}
__attribute__((noinline)) void fn_008e4cf7(X86 *RECOMP_CTX c) {
    {   /* 008e4cf7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4cfcu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e4cf7u; recomp_jump(c, 0x8e4cfcu); return;
}
__attribute__((noinline)) void fn_008e4cfc(X86 *RECOMP_CTX c) {
    {   /* 008e4cfc PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4cfe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d01 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d02 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d07u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8e4d02u; recomp_jump(c, 0x8e4d07u); return;
}
__attribute__((noinline)) void fn_008e4d07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008e4d07 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008e4d0a ADD ESP,0x10 */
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
    {   /* 008e4d0d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d0e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008e4d0f MOV ECX,ESI */
    {   /* 008e4d11 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d16u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8e4d11u; recomp_jump(c, 0x8e4d16u); return;
}
__attribute__((noinline)) void fn_008e4d16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516ecu);  /* 008e4d16 MOV EAX,dword ptr [0xb516ec] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e4d1b MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e4d1e CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e4d20 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4d22u; recomp_jump(c, 0x8e4d53u); return; }  /* 008e4d22 JE 0x8e4d53 */
    c->eip = 0x8e4d22u; recomp_jump(c, 0x8e4d24u); return;
}
__attribute__((noinline)) void fn_008e4d24(X86 *RECOMP_CTX c) {
    {   /* 008e4d24 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4d26u; recomp_jump(c, 0x8e4d42u); return; }  /* 008e4d26 JE 0x8e4d42 */
    c->eip = 0x8e4d26u; recomp_jump(c, 0x8e4d28u); return;
}
__attribute__((noinline)) void fn_008e4d28(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008e4d28 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008e4d2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d2c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4d2cu; recomp_jump(c, 0x8e4d32u); return;
}
__attribute__((noinline)) void fn_008e4d32(X86 *RECOMP_CTX c) {
    {   /* 008e4d32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e4d34u; recomp_jump(c, 0x8e4d42u); return; }  /* 008e4d34 JNE 0x8e4d42 */
    c->eip = 0x8e4d34u; recomp_jump(c, 0x8e4d36u); return;
}
__attribute__((noinline)) void fn_008e4d36(X86 *RECOMP_CTX c) {
    {   /* 008e4d36 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4d38u; recomp_jump(c, 0x8e4d42u); return; }  /* 008e4d38 JE 0x8e4d42 */
    c->eip = 0x8e4d38u; recomp_jump(c, 0x8e4d3au); return;
}
__attribute__((noinline)) void fn_008e4d3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008e4d3a MOV EAX,dword ptr [EDI] */
    {   /* 008e4d3c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4d3e MOV ECX,EDI */
    {   /* 008e4d40 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4d40u; recomp_jump(c, 0x8e4d42u); return;
}
__attribute__((noinline)) void fn_008e4d42(X86 *RECOMP_CTX c) {
    {   /* 008e4d42 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008e4d44 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4d47u; recomp_jump(c, 0x8e4d53u); return; }  /* 008e4d47 JE 0x8e4d53 */
    c->eip = 0x8e4d47u; recomp_jump(c, 0x8e4d49u); return;
}
__attribute__((noinline)) void fn_008e4d49(X86 *RECOMP_CTX c) {
    {   /* 008e4d49 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4d4c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d4d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d53u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4d4du; recomp_jump(c, 0x8e4d53u); return;
}
__attribute__((noinline)) void fn_008e4d53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51970u);  /* 008e4d53 MOV EAX,dword ptr [0xb51970] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e4d58 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e4d5b CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e4d5d MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4d5fu; recomp_jump(c, 0x8e4d90u); return; }  /* 008e4d5f JE 0x8e4d90 */
    c->eip = 0x8e4d5fu; recomp_jump(c, 0x8e4d61u); return;
}
__attribute__((noinline)) void fn_008e4d61(X86 *RECOMP_CTX c) {
    {   /* 008e4d61 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4d63u; recomp_jump(c, 0x8e4d7fu); return; }  /* 008e4d63 JE 0x8e4d7f */
    c->eip = 0x8e4d63u; recomp_jump(c, 0x8e4d65u); return;
}
__attribute__((noinline)) void fn_008e4d65(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008e4d65 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008e4d68 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d69 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4d69u; recomp_jump(c, 0x8e4d6fu); return;
}
__attribute__((noinline)) void fn_008e4d6f(X86 *RECOMP_CTX c) {
    {   /* 008e4d6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e4d71u; recomp_jump(c, 0x8e4d7fu); return; }  /* 008e4d71 JNE 0x8e4d7f */
    c->eip = 0x8e4d71u; recomp_jump(c, 0x8e4d73u); return;
}
__attribute__((noinline)) void fn_008e4d73(X86 *RECOMP_CTX c) {
    {   /* 008e4d73 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4d75u; recomp_jump(c, 0x8e4d7fu); return; }  /* 008e4d75 JE 0x8e4d7f */
    c->eip = 0x8e4d75u; recomp_jump(c, 0x8e4d77u); return;
}
__attribute__((noinline)) void fn_008e4d77(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e4d77 MOV EDX,dword ptr [EDI] */
    {   /* 008e4d79 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4d7b MOV ECX,EDI */
    {   /* 008e4d7d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d7fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4d7du; recomp_jump(c, 0x8e4d7fu); return;
}
__attribute__((noinline)) void fn_008e4d7f(X86 *RECOMP_CTX c) {
    {   /* 008e4d7f CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008e4d81 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4d84u; recomp_jump(c, 0x8e4d90u); return; }  /* 008e4d84 JE 0x8e4d90 */
    c->eip = 0x8e4d84u; recomp_jump(c, 0x8e4d86u); return;
}
__attribute__((noinline)) void fn_008e4d86(X86 *RECOMP_CTX c) {
    {   /* 008e4d86 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4d89 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4d8a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4d8au; recomp_jump(c, 0x8e4d90u); return;
}
__attribute__((noinline)) void fn_008e4d90(X86 *RECOMP_CTX c) {
    {   /* 008e4d90 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4d93u; recomp_jump(c, 0x8e4d9du); return; }  /* 008e4d93 JNE 0x8e4d9d */
    c->eip = 0x8e4d93u; recomp_jump(c, 0x8e4d95u); return;
}
__attribute__((noinline)) void fn_008e4d95(X86 *RECOMP_CTX c) {
    {   /* 008e4d95 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4d9au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4d95u; recomp_jump(c, 0x8e4d9au); return;
}
__attribute__((noinline)) void fn_008e4d9a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4d9a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4d9au; recomp_jump(c, 0x8e4d9du); return;
}
__attribute__((noinline)) void fn_008e4d9d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4d9d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4da0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4da1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4da2 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4da4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4da9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4da4u; recomp_jump(c, 0x8e4da9u); return;
}
__attribute__((noinline)) void fn_008e4da9(X86 *RECOMP_CTX c) {
    {   /* 008e4da9 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4dacu; recomp_jump(c, 0x8e4db6u); return; }  /* 008e4dac JNE 0x8e4db6 */
    c->eip = 0x8e4dacu; recomp_jump(c, 0x8e4daeu); return;
}
__attribute__((noinline)) void fn_008e4dae(X86 *RECOMP_CTX c) {
    {   /* 008e4dae CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4db3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4daeu; recomp_jump(c, 0x8e4db3u); return;
}
__attribute__((noinline)) void fn_008e4db3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4db3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4db3u; recomp_jump(c, 0x8e4db6u); return;
}
__attribute__((noinline)) void fn_008e4db6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4db6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4db9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4dba PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4dbb PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4dbd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4dc2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4dbdu; recomp_jump(c, 0x8e4dc2u); return;
}
__attribute__((noinline)) void fn_008e4dc2(X86 *RECOMP_CTX c) {
    {   /* 008e4dc2 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4dc5u; recomp_jump(c, 0x8e4dcfu); return; }  /* 008e4dc5 JNE 0x8e4dcf */
    c->eip = 0x8e4dc5u; recomp_jump(c, 0x8e4dc7u); return;
}
__attribute__((noinline)) void fn_008e4dc7(X86 *RECOMP_CTX c) {
    {   /* 008e4dc7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4dccu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4dc7u; recomp_jump(c, 0x8e4dccu); return;
}
__attribute__((noinline)) void fn_008e4dcc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4dcc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4dccu; recomp_jump(c, 0x8e4dcfu); return;
}
__attribute__((noinline)) void fn_008e4dcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4dcf MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4dd2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4dd3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4dd5 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4dd7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4ddcu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4dd7u; recomp_jump(c, 0x8e4ddcu); return;
}
__attribute__((noinline)) void fn_008e4ddc(X86 *RECOMP_CTX c) {
    {   /* 008e4ddc CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4ddfu; recomp_jump(c, 0x8e4de9u); return; }  /* 008e4ddf JNE 0x8e4de9 */
    c->eip = 0x8e4ddfu; recomp_jump(c, 0x8e4de1u); return;
}
__attribute__((noinline)) void fn_008e4de1(X86 *RECOMP_CTX c) {
    {   /* 008e4de1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4de6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4de1u; recomp_jump(c, 0x8e4de6u); return;
}
__attribute__((noinline)) void fn_008e4de6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4de6 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4de6u; recomp_jump(c, 0x8e4de9u); return;
}
__attribute__((noinline)) void fn_008e4de9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4de9 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4dec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ded PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4def PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4df1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4df6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4df1u; recomp_jump(c, 0x8e4df6u); return;
}
__attribute__((noinline)) void fn_008e4df6(X86 *RECOMP_CTX c) {
    {   /* 008e4df6 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4df9u; recomp_jump(c, 0x8e4e03u); return; }  /* 008e4df9 JNE 0x8e4e03 */
    c->eip = 0x8e4df9u; recomp_jump(c, 0x8e4dfbu); return;
}
__attribute__((noinline)) void fn_008e4dfb(X86 *RECOMP_CTX c) {
    {   /* 008e4dfb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e00u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4dfbu; recomp_jump(c, 0x8e4e00u); return;
}
__attribute__((noinline)) void fn_008e4e00(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4e00 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4e00u; recomp_jump(c, 0x8e4e03u); return;
}
__attribute__((noinline)) void fn_008e4e03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4e03 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4e06 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e07 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e09 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e0b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e10u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4e0bu; recomp_jump(c, 0x8e4e10u); return;
}
__attribute__((noinline)) void fn_008e4e10(X86 *RECOMP_CTX c) {
    {   /* 008e4e10 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4e13u; recomp_jump(c, 0x8e4e1du); return; }  /* 008e4e13 JNE 0x8e4e1d */
    c->eip = 0x8e4e13u; recomp_jump(c, 0x8e4e15u); return;
}
__attribute__((noinline)) void fn_008e4e15(X86 *RECOMP_CTX c) {
    {   /* 008e4e15 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e1au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4e15u; recomp_jump(c, 0x8e4e1au); return;
}
__attribute__((noinline)) void fn_008e4e1a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4e1a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4e1au; recomp_jump(c, 0x8e4e1du); return;
}
__attribute__((noinline)) void fn_008e4e1d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4e1d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4e20 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e22 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e24 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e29u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4e24u; recomp_jump(c, 0x8e4e29u); return;
}
__attribute__((noinline)) void fn_008e4e29(X86 *RECOMP_CTX c) {
    {   /* 008e4e29 CMP ESI,dword ptr [0xb52000] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb52000u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb5059cu, (uint32_t)(0x840008u));  /* 008e4e2f MOV dword ptr [0xb5059c],0x840008 */
    wr32(0xb50c24u, (uint32_t)(0x20000u));  /* 008e4e39 MOV dword ptr [0xb50c24],0x20000 */
    if (c->eflags_zf) { c->eip = 0x8e4e43u; recomp_jump(c, 0x8e4e62u); return; }  /* 008e4e43 JE 0x8e4e62 */
    c->eip = 0x8e4e43u; recomp_jump(c, 0x8e4e45u); return;
}
__attribute__((noinline)) void fn_008e4e45(X86 *RECOMP_CTX c) {
    {   /* 008e4e45 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4e48u; recomp_jump(c, 0x8e4e51u); return; }  /* 008e4e48 JNE 0x8e4e51 */
    c->eip = 0x8e4e48u; recomp_jump(c, 0x8e4e4au); return;
}
__attribute__((noinline)) void fn_008e4e4a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e4e4a MOV ECX,ESI */
    {   /* 008e4e4c CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e51u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e4e4cu; recomp_jump(c, 0x8e4e51u); return;
}
__attribute__((noinline)) void fn_008e4e51(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb52000u);  /* 008e4e51 MOV ESI,dword ptr [0xb52000] */
    {   /* 008e4e57 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008e4e59 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8e4e5du; recomp_jump(c, 0x8e4e62u); return; }  /* 008e4e5d JE 0x8e4e62 */
    c->eip = 0x8e4e5du; recomp_jump(c, 0x8e4e5fu); return;
}
__attribute__((noinline)) void fn_008e4e5f(X86 *RECOMP_CTX c) {
    {   /* 008e4e5f INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e4e5fu; recomp_jump(c, 0x8e4e62u); return;
}
__attribute__((noinline)) void fn_008e4e62(X86 *RECOMP_CTX c) {
    {   /* 008e4e62 CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8e4e66u; recomp_jump(c, 0x8e4edeu); return; }  /* 008e4e66 JAE 0x8e4ede */
    c->eip = 0x8e4e66u; recomp_jump(c, 0x8e4e68u); return;
}
__attribute__((noinline)) void fn_008e4e68(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008e4e68 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4e6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4e6d CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e72u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8e4e6du; recomp_jump(c, 0x8e4e72u); return;
}
__attribute__((noinline)) void fn_008e4e72(X86 *RECOMP_CTX c) {
    {   /* 008e4e72 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008e4e75 MOV EDI,EAX */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 008e4e77 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 008e4e7b CMP EBP,dword ptr [EDI] */
        uint32_t a_ = c->r[5], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x4u));  /* 008e4e7d MOV byte ptr [ESP + 0x24],0x4 */
    if (c->eflags_zf) { c->eip = 0x8e4e82u; recomp_jump(c, 0x8e4ea1u); return; }  /* 008e4e82 JE 0x8e4ea1 */
    c->eip = 0x8e4e82u; recomp_jump(c, 0x8e4e84u); return;
}
__attribute__((noinline)) void fn_008e4e84(X86 *RECOMP_CTX c) {
    {   /* 008e4e84 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e4e86u; recomp_jump(c, 0x8e4e94u); return; }  /* 008e4e86 JE 0x8e4e94 */
    c->eip = 0x8e4e86u; recomp_jump(c, 0x8e4e88u); return;
}
__attribute__((noinline)) void fn_008e4e88(X86 *RECOMP_CTX c) {
    {   /* 008e4e88 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8e4e8bu; recomp_jump(c, 0x8e4e94u); return; }  /* 008e4e8b JNE 0x8e4e94 */
    c->eip = 0x8e4e8bu; recomp_jump(c, 0x8e4e8du); return;
}
__attribute__((noinline)) void fn_008e4e8d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008e4e8d MOV ECX,EBP */
    {   /* 008e4e8f CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4e94u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e4e8fu; recomp_jump(c, 0x8e4e94u); return;
}
__attribute__((noinline)) void fn_008e4e94(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 008e4e94 MOV EBP,dword ptr [EDI] */
    {   /* 008e4e96 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 008e4e98 MOV dword ptr [ESP + 0x10],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4e9cu; recomp_jump(c, 0x8e4ea1u); return; }  /* 008e4e9c JE 0x8e4ea1 */
    c->eip = 0x8e4e9cu; recomp_jump(c, 0x8e4e9eu); return;
}
__attribute__((noinline)) void fn_008e4e9e(X86 *RECOMP_CTX c) {
    {   /* 008e4e9e INC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e4e9eu; recomp_jump(c, 0x8e4ea1u); return;
}
__attribute__((noinline)) void fn_008e4ea1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008e4ea1 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008e4ea5 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008e4ea7 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e4eacu; recomp_jump(c, 0x8e4ec4u); return; }  /* 008e4eac JE 0x8e4ec4 */
    c->eip = 0x8e4eacu; recomp_jump(c, 0x8e4eaeu); return;
}
__attribute__((noinline)) void fn_008e4eae(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008e4eae MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008e4eb1 MOV ECX,EAX */
    {   /* 008e4eb3 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008e4eb6 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[7];  /* 008e4eb7 MOV EDX,EDI */
    {   /* 008e4eb9 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008e4ebb MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8e4ebdu; recomp_jump(c, 0x8e4ec4u); return; }  /* 008e4ebd JNE 0x8e4ec4 */
    c->eip = 0x8e4ebdu; recomp_jump(c, 0x8e4ebfu); return;
}
__attribute__((noinline)) void fn_008e4ebf(X86 *RECOMP_CTX c) {
    {   /* 008e4ebf CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4ec4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e4ebfu; recomp_jump(c, 0x8e4ec4u); return;
}
__attribute__((noinline)) void fn_008e4ec4(X86 *RECOMP_CTX c) {
    {   /* 008e4ec4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ec6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ec8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ec9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4eca CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4ecfu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8e4ecau; recomp_jump(c, 0x8e4ecfu); return;
}
__attribute__((noinline)) void fn_008e4ecf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008e4ecf MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008e4ed2 ADD ESP,0x10 */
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
    {   /* 008e4ed5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ed6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008e4ed7 MOV ECX,ESI */
    {   /* 008e4ed9 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4edeu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8e4ed9u; recomp_jump(c, 0x8e4edeu); return;
}
__attribute__((noinline)) void fn_008e4ede(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516f0u);  /* 008e4ede MOV EAX,dword ptr [0xb516f0] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e4ee3 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e4ee6 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e4ee8 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4eeau; recomp_jump(c, 0x8e4f1bu); return; }  /* 008e4eea JE 0x8e4f1b */
    c->eip = 0x8e4eeau; recomp_jump(c, 0x8e4eecu); return;
}
__attribute__((noinline)) void fn_008e4eec(X86 *RECOMP_CTX c) {
    {   /* 008e4eec CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4eeeu; recomp_jump(c, 0x8e4f0au); return; }  /* 008e4eee JE 0x8e4f0a */
    c->eip = 0x8e4eeeu; recomp_jump(c, 0x8e4ef0u); return;
}
__attribute__((noinline)) void fn_008e4ef0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008e4ef0 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008e4ef3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4ef4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4efau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4ef4u; recomp_jump(c, 0x8e4efau); return;
}
__attribute__((noinline)) void fn_008e4efa(X86 *RECOMP_CTX c) {
    {   /* 008e4efa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e4efcu; recomp_jump(c, 0x8e4f0au); return; }  /* 008e4efc JNE 0x8e4f0a */
    c->eip = 0x8e4efcu; recomp_jump(c, 0x8e4efeu); return;
}
__attribute__((noinline)) void fn_008e4efe(X86 *RECOMP_CTX c) {
    {   /* 008e4efe CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4f00u; recomp_jump(c, 0x8e4f0au); return; }  /* 008e4f00 JE 0x8e4f0a */
    c->eip = 0x8e4f00u; recomp_jump(c, 0x8e4f02u); return;
}
__attribute__((noinline)) void fn_008e4f02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008e4f02 MOV EAX,dword ptr [EDI] */
    {   /* 008e4f04 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4f06 MOV ECX,EDI */
    {   /* 008e4f08 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4f08u; recomp_jump(c, 0x8e4f0au); return;
}
__attribute__((noinline)) void fn_008e4f0a(X86 *RECOMP_CTX c) {
    {   /* 008e4f0a CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008e4f0c MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4f0fu; recomp_jump(c, 0x8e4f1bu); return; }  /* 008e4f0f JE 0x8e4f1b */
    c->eip = 0x8e4f0fu; recomp_jump(c, 0x8e4f11u); return;
}
__attribute__((noinline)) void fn_008e4f11(X86 *RECOMP_CTX c) {
    {   /* 008e4f11 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4f14 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f15 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f1bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4f15u; recomp_jump(c, 0x8e4f1bu); return;
}
__attribute__((noinline)) void fn_008e4f1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51974u);  /* 008e4f1b MOV EAX,dword ptr [0xb51974] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e4f20 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e4f23 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e4f25 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e4f27u; recomp_jump(c, 0x8e4f58u); return; }  /* 008e4f27 JE 0x8e4f58 */
    c->eip = 0x8e4f27u; recomp_jump(c, 0x8e4f29u); return;
}
__attribute__((noinline)) void fn_008e4f29(X86 *RECOMP_CTX c) {
    {   /* 008e4f29 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4f2bu; recomp_jump(c, 0x8e4f47u); return; }  /* 008e4f2b JE 0x8e4f47 */
    c->eip = 0x8e4f2bu; recomp_jump(c, 0x8e4f2du); return;
}
__attribute__((noinline)) void fn_008e4f2d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008e4f2d LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008e4f30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f31 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4f31u; recomp_jump(c, 0x8e4f37u); return;
}
__attribute__((noinline)) void fn_008e4f37(X86 *RECOMP_CTX c) {
    {   /* 008e4f37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e4f39u; recomp_jump(c, 0x8e4f47u); return; }  /* 008e4f39 JNE 0x8e4f47 */
    c->eip = 0x8e4f39u; recomp_jump(c, 0x8e4f3bu); return;
}
__attribute__((noinline)) void fn_008e4f3b(X86 *RECOMP_CTX c) {
    {   /* 008e4f3b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e4f3du; recomp_jump(c, 0x8e4f47u); return; }  /* 008e4f3d JE 0x8e4f47 */
    c->eip = 0x8e4f3du; recomp_jump(c, 0x8e4f3fu); return;
}
__attribute__((noinline)) void fn_008e4f3f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e4f3f MOV EDX,dword ptr [EDI] */
    {   /* 008e4f41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e4f43 MOV ECX,EDI */
    {   /* 008e4f45 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4f45u; recomp_jump(c, 0x8e4f47u); return;
}
__attribute__((noinline)) void fn_008e4f47(X86 *RECOMP_CTX c) {
    {   /* 008e4f47 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008e4f49 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8e4f4cu; recomp_jump(c, 0x8e4f58u); return; }  /* 008e4f4c JE 0x8e4f58 */
    c->eip = 0x8e4f4cu; recomp_jump(c, 0x8e4f4eu); return;
}
__attribute__((noinline)) void fn_008e4f4e(X86 *RECOMP_CTX c) {
    {   /* 008e4f4e ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e4f51 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f52 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e4f52u; recomp_jump(c, 0x8e4f58u); return;
}
__attribute__((noinline)) void fn_008e4f58(X86 *RECOMP_CTX c) {
    {   /* 008e4f58 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4f5bu; recomp_jump(c, 0x8e4f65u); return; }  /* 008e4f5b JNE 0x8e4f65 */
    c->eip = 0x8e4f5bu; recomp_jump(c, 0x8e4f5du); return;
}
__attribute__((noinline)) void fn_008e4f5d(X86 *RECOMP_CTX c) {
    {   /* 008e4f5d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f62u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4f5du; recomp_jump(c, 0x8e4f62u); return;
}
__attribute__((noinline)) void fn_008e4f62(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4f62 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4f62u; recomp_jump(c, 0x8e4f65u); return;
}
__attribute__((noinline)) void fn_008e4f65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4f65 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4f68 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f69 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f6b PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f6d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f72u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4f6du; recomp_jump(c, 0x8e4f72u); return;
}
__attribute__((noinline)) void fn_008e4f72(X86 *RECOMP_CTX c) {
    {   /* 008e4f72 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4f75u; recomp_jump(c, 0x8e4f7fu); return; }  /* 008e4f75 JNE 0x8e4f7f */
    c->eip = 0x8e4f75u; recomp_jump(c, 0x8e4f77u); return;
}
__attribute__((noinline)) void fn_008e4f77(X86 *RECOMP_CTX c) {
    {   /* 008e4f77 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f7cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4f77u; recomp_jump(c, 0x8e4f7cu); return;
}
__attribute__((noinline)) void fn_008e4f7c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4f7c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4f7cu; recomp_jump(c, 0x8e4f7fu); return;
}
__attribute__((noinline)) void fn_008e4f7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4f7f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4f82 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f83 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f85 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f87 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f8cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4f87u; recomp_jump(c, 0x8e4f8cu); return;
}
__attribute__((noinline)) void fn_008e4f8c(X86 *RECOMP_CTX c) {
    {   /* 008e4f8c CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4f8fu; recomp_jump(c, 0x8e4f99u); return; }  /* 008e4f8f JNE 0x8e4f99 */
    c->eip = 0x8e4f8fu; recomp_jump(c, 0x8e4f91u); return;
}
__attribute__((noinline)) void fn_008e4f91(X86 *RECOMP_CTX c) {
    {   /* 008e4f91 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4f96u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4f91u; recomp_jump(c, 0x8e4f96u); return;
}
__attribute__((noinline)) void fn_008e4f96(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4f96 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4f96u; recomp_jump(c, 0x8e4f99u); return;
}
__attribute__((noinline)) void fn_008e4f99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4f99 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4f9c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f9d PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4f9f PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fa1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4fa6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4fa1u; recomp_jump(c, 0x8e4fa6u); return;
}
__attribute__((noinline)) void fn_008e4fa6(X86 *RECOMP_CTX c) {
    {   /* 008e4fa6 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4fa9u; recomp_jump(c, 0x8e4fb3u); return; }  /* 008e4fa9 JNE 0x8e4fb3 */
    c->eip = 0x8e4fa9u; recomp_jump(c, 0x8e4fabu); return;
}
__attribute__((noinline)) void fn_008e4fab(X86 *RECOMP_CTX c) {
    {   /* 008e4fab CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4fb0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4fabu; recomp_jump(c, 0x8e4fb0u); return;
}
__attribute__((noinline)) void fn_008e4fb0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4fb0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4fb0u; recomp_jump(c, 0x8e4fb3u); return;
}
__attribute__((noinline)) void fn_008e4fb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4fb3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4fb6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fb7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fb8 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fba CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4fbfu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4fbau; recomp_jump(c, 0x8e4fbfu); return;
}
__attribute__((noinline)) void fn_008e4fbf(X86 *RECOMP_CTX c) {
    {   /* 008e4fbf CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4fc2u; recomp_jump(c, 0x8e4fccu); return; }  /* 008e4fc2 JNE 0x8e4fcc */
    c->eip = 0x8e4fc2u; recomp_jump(c, 0x8e4fc4u); return;
}
__attribute__((noinline)) void fn_008e4fc4(X86 *RECOMP_CTX c) {
    {   /* 008e4fc4 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4fc9u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4fc4u; recomp_jump(c, 0x8e4fc9u); return;
}
__attribute__((noinline)) void fn_008e4fc9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4fc9 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4fc9u; recomp_jump(c, 0x8e4fccu); return;
}
__attribute__((noinline)) void fn_008e4fcc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4fcc MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4fcf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fd0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fd2 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fd4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4fd9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4fd4u; recomp_jump(c, 0x8e4fd9u); return;
}
__attribute__((noinline)) void fn_008e4fd9(X86 *RECOMP_CTX c) {
    {   /* 008e4fd9 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4fdcu; recomp_jump(c, 0x8e4fe6u); return; }  /* 008e4fdc JNE 0x8e4fe6 */
    c->eip = 0x8e4fdcu; recomp_jump(c, 0x8e4fdeu); return;
}
__attribute__((noinline)) void fn_008e4fde(X86 *RECOMP_CTX c) {
    {   /* 008e4fde CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4fe3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4fdeu; recomp_jump(c, 0x8e4fe3u); return;
}
__attribute__((noinline)) void fn_008e4fe3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4fe3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4fe3u; recomp_jump(c, 0x8e4fe6u); return;
}
__attribute__((noinline)) void fn_008e4fe6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e4fe6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e4fe9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fea PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fec PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e4fee CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4ff3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e4feeu; recomp_jump(c, 0x8e4ff3u); return;
}
__attribute__((noinline)) void fn_008e4ff3(X86 *RECOMP_CTX c) {
    {   /* 008e4ff3 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e4ff6u; recomp_jump(c, 0x8e5000u); return; }  /* 008e4ff6 JNE 0x8e5000 */
    c->eip = 0x8e4ff6u; recomp_jump(c, 0x8e4ff8u); return;
}
__attribute__((noinline)) void fn_008e4ff8(X86 *RECOMP_CTX c) {
    {   /* 008e4ff8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e4ffdu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e4ff8u; recomp_jump(c, 0x8e4ffdu); return;
}
__attribute__((noinline)) void fn_008e4ffd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e4ffd MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e4ffdu; recomp_jump(c, 0x8e5000u); return;
}
__attribute__((noinline)) void fn_008e5000(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5000 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5003 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5004 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5005 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5007 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e500cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5007u; recomp_jump(c, 0x8e500cu); return;
}
__attribute__((noinline)) void fn_008e500c(X86 *RECOMP_CTX c) {
    {   /* 008e500c CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e500fu; recomp_jump(c, 0x8e5019u); return; }  /* 008e500f JNE 0x8e5019 */
    c->eip = 0x8e500fu; recomp_jump(c, 0x8e5011u); return;
}
__attribute__((noinline)) void fn_008e5011(X86 *RECOMP_CTX c) {
    {   /* 008e5011 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5016u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5011u; recomp_jump(c, 0x8e5016u); return;
}
__attribute__((noinline)) void fn_008e5016(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5016 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5016u; recomp_jump(c, 0x8e5019u); return;
}
__attribute__((noinline)) void fn_008e5019(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5019 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e501c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e501d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e501e PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5020 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5025u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5020u; recomp_jump(c, 0x8e5025u); return;
}
__attribute__((noinline)) void fn_008e5025(X86 *RECOMP_CTX c) {
    {   /* 008e5025 CMP ESI,dword ptr [0xb52004] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb52004u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb505a0u, (uint32_t)(0x1420002u));  /* 008e502b MOV dword ptr [0xb505a0],0x1420002 */
    wr32(0xb50c28u, (uint32_t)(0x20000u));  /* 008e5035 MOV dword ptr [0xb50c28],0x20000 */
    if (c->eflags_zf) { c->eip = 0x8e503fu; recomp_jump(c, 0x8e505eu); return; }  /* 008e503f JE 0x8e505e */
    c->eip = 0x8e503fu; recomp_jump(c, 0x8e5041u); return;
}
__attribute__((noinline)) void fn_008e5041(X86 *RECOMP_CTX c) {
    {   /* 008e5041 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e5044u; recomp_jump(c, 0x8e504du); return; }  /* 008e5044 JNE 0x8e504d */
    c->eip = 0x8e5044u; recomp_jump(c, 0x8e5046u); return;
}
__attribute__((noinline)) void fn_008e5046(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e5046 MOV ECX,ESI */
    {   /* 008e5048 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e504du);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e5048u; recomp_jump(c, 0x8e504du); return;
}
__attribute__((noinline)) void fn_008e504d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb52004u);  /* 008e504d MOV ESI,dword ptr [0xb52004] */
    {   /* 008e5053 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008e5055 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8e5059u; recomp_jump(c, 0x8e505eu); return; }  /* 008e5059 JE 0x8e505e */
    c->eip = 0x8e5059u; recomp_jump(c, 0x8e505bu); return;
}
__attribute__((noinline)) void fn_008e505b(X86 *RECOMP_CTX c) {
    {   /* 008e505b INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e505bu; recomp_jump(c, 0x8e505eu); return;
}
__attribute__((noinline)) void fn_008e505e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516f4u);  /* 008e505e MOV EAX,dword ptr [0xb516f4] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e5063 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e5066 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e5068 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e506au; recomp_jump(c, 0x8e509bu); return; }  /* 008e506a JE 0x8e509b */
    c->eip = 0x8e506au; recomp_jump(c, 0x8e506cu); return;
}
__attribute__((noinline)) void fn_008e506c(X86 *RECOMP_CTX c) {
    {   /* 008e506c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e506eu; recomp_jump(c, 0x8e508au); return; }  /* 008e506e JE 0x8e508a */
    c->eip = 0x8e506eu; recomp_jump(c, 0x8e5070u); return;
}
__attribute__((noinline)) void fn_008e5070(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e5070 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e5073 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5074 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e507au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e5074u; recomp_jump(c, 0x8e507au); return;
}
__attribute__((noinline)) void fn_008e507a(X86 *RECOMP_CTX c) {
    {   /* 008e507a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e507cu; recomp_jump(c, 0x8e508au); return; }  /* 008e507c JNE 0x8e508a */
    c->eip = 0x8e507cu; recomp_jump(c, 0x8e507eu); return;
}
__attribute__((noinline)) void fn_008e507e(X86 *RECOMP_CTX c) {
    {   /* 008e507e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e5080u; recomp_jump(c, 0x8e508au); return; }  /* 008e5080 JE 0x8e508a */
    c->eip = 0x8e5080u; recomp_jump(c, 0x8e5082u); return;
}
__attribute__((noinline)) void fn_008e5082(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e5082 MOV EDX,dword ptr [EDI] */
    {   /* 008e5084 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e5086 MOV ECX,EDI */
    {   /* 008e5088 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e508au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e5088u; recomp_jump(c, 0x8e508au); return;
}
__attribute__((noinline)) void fn_008e508a(X86 *RECOMP_CTX c) {
    {   /* 008e508a CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008e508c MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8e508fu; recomp_jump(c, 0x8e509bu); return; }  /* 008e508f JE 0x8e509b */
    c->eip = 0x8e508fu; recomp_jump(c, 0x8e5091u); return;
}
__attribute__((noinline)) void fn_008e5091(X86 *RECOMP_CTX c) {
    {   /* 008e5091 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e5094 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5095 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e509bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e5095u; recomp_jump(c, 0x8e509bu); return;
}
__attribute__((noinline)) void fn_008e509b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51978u);  /* 008e509b MOV EAX,dword ptr [0xb51978] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e50a0 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e50a3 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e50a5 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e50a7u; recomp_jump(c, 0x8e50d8u); return; }  /* 008e50a7 JE 0x8e50d8 */
    c->eip = 0x8e50a7u; recomp_jump(c, 0x8e50a9u); return;
}
__attribute__((noinline)) void fn_008e50a9(X86 *RECOMP_CTX c) {
    {   /* 008e50a9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e50abu; recomp_jump(c, 0x8e50c7u); return; }  /* 008e50ab JE 0x8e50c7 */
    c->eip = 0x8e50abu; recomp_jump(c, 0x8e50adu); return;
}
__attribute__((noinline)) void fn_008e50ad(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e50ad LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e50b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e50b1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e50b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e50b1u; recomp_jump(c, 0x8e50b7u); return;
}
__attribute__((noinline)) void fn_008e50b7(X86 *RECOMP_CTX c) {
    {   /* 008e50b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e50b9u; recomp_jump(c, 0x8e50c7u); return; }  /* 008e50b9 JNE 0x8e50c7 */
    c->eip = 0x8e50b9u; recomp_jump(c, 0x8e50bbu); return;
}
__attribute__((noinline)) void fn_008e50bb(X86 *RECOMP_CTX c) {
    {   /* 008e50bb CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e50bdu; recomp_jump(c, 0x8e50c7u); return; }  /* 008e50bd JE 0x8e50c7 */
    c->eip = 0x8e50bdu; recomp_jump(c, 0x8e50bfu); return;
}
__attribute__((noinline)) void fn_008e50bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e50bf MOV EDX,dword ptr [EDI] */
    {   /* 008e50c1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e50c3 MOV ECX,EDI */
    {   /* 008e50c5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e50c7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e50c5u; recomp_jump(c, 0x8e50c7u); return;
}
__attribute__((noinline)) void fn_008e50c7(X86 *RECOMP_CTX c) {
    {   /* 008e50c7 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008e50c9 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8e50ccu; recomp_jump(c, 0x8e50d8u); return; }  /* 008e50cc JE 0x8e50d8 */
    c->eip = 0x8e50ccu; recomp_jump(c, 0x8e50ceu); return;
}
__attribute__((noinline)) void fn_008e50ce(X86 *RECOMP_CTX c) {
    {   /* 008e50ce ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e50d1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e50d2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e50d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e50d2u; recomp_jump(c, 0x8e50d8u); return;
}
__attribute__((noinline)) void fn_008e50d8(X86 *RECOMP_CTX c) {
    {   /* 008e50d8 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e50dbu; recomp_jump(c, 0x8e50e5u); return; }  /* 008e50db JNE 0x8e50e5 */
    c->eip = 0x8e50dbu; recomp_jump(c, 0x8e50ddu); return;
}
__attribute__((noinline)) void fn_008e50dd(X86 *RECOMP_CTX c) {
    {   /* 008e50dd CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e50e2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e50ddu; recomp_jump(c, 0x8e50e2u); return;
}
__attribute__((noinline)) void fn_008e50e2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e50e2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e50e2u; recomp_jump(c, 0x8e50e5u); return;
}
__attribute__((noinline)) void fn_008e50e5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e50e5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e50e8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e50e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e50ea PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e50ec CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e50f1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e50ecu; recomp_jump(c, 0x8e50f1u); return;
}
__attribute__((noinline)) void fn_008e50f1(X86 *RECOMP_CTX c) {
    {   /* 008e50f1 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e50f4u; recomp_jump(c, 0x8e50feu); return; }  /* 008e50f4 JNE 0x8e50fe */
    c->eip = 0x8e50f4u; recomp_jump(c, 0x8e50f6u); return;
}
__attribute__((noinline)) void fn_008e50f6(X86 *RECOMP_CTX c) {
    {   /* 008e50f6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e50fbu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e50f6u; recomp_jump(c, 0x8e50fbu); return;
}
__attribute__((noinline)) void fn_008e50fb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e50fb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e50fbu; recomp_jump(c, 0x8e50feu); return;
}
__attribute__((noinline)) void fn_008e50fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e50fe MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5101 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5102 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5103 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5105 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e510au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5105u; recomp_jump(c, 0x8e510au); return;
}
__attribute__((noinline)) void fn_008e510a(X86 *RECOMP_CTX c) {
    {   /* 008e510a CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e510du; recomp_jump(c, 0x8e5117u); return; }  /* 008e510d JNE 0x8e5117 */
    c->eip = 0x8e510du; recomp_jump(c, 0x8e510fu); return;
}
__attribute__((noinline)) void fn_008e510f(X86 *RECOMP_CTX c) {
    {   /* 008e510f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5114u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e510fu; recomp_jump(c, 0x8e5114u); return;
}
__attribute__((noinline)) void fn_008e5114(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5114 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5114u; recomp_jump(c, 0x8e5117u); return;
}
__attribute__((noinline)) void fn_008e5117(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5117 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e511a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e511b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e511c PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e511e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5123u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e511eu; recomp_jump(c, 0x8e5123u); return;
}
__attribute__((noinline)) void fn_008e5123(X86 *RECOMP_CTX c) {
    {   /* 008e5123 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e5126u; recomp_jump(c, 0x8e5130u); return; }  /* 008e5126 JNE 0x8e5130 */
    c->eip = 0x8e5126u; recomp_jump(c, 0x8e5128u); return;
}
__attribute__((noinline)) void fn_008e5128(X86 *RECOMP_CTX c) {
    {   /* 008e5128 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e512du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5128u; recomp_jump(c, 0x8e512du); return;
}
__attribute__((noinline)) void fn_008e512d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e512d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e512du; recomp_jump(c, 0x8e5130u); return;
}
__attribute__((noinline)) void fn_008e5130(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5130 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5133 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5134 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5135 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5137 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e513cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5137u; recomp_jump(c, 0x8e513cu); return;
}
__attribute__((noinline)) void fn_008e513c(X86 *RECOMP_CTX c) {
    {   /* 008e513c CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e513fu; recomp_jump(c, 0x8e5149u); return; }  /* 008e513f JNE 0x8e5149 */
    c->eip = 0x8e513fu; recomp_jump(c, 0x8e5141u); return;
}
__attribute__((noinline)) void fn_008e5141(X86 *RECOMP_CTX c) {
    {   /* 008e5141 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5146u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5141u; recomp_jump(c, 0x8e5146u); return;
}
__attribute__((noinline)) void fn_008e5146(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5146 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5146u; recomp_jump(c, 0x8e5149u); return;
}
__attribute__((noinline)) void fn_008e5149(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5149 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e514c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e514d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e514e PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5150 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5155u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5150u; recomp_jump(c, 0x8e5155u); return;
}
__attribute__((noinline)) void fn_008e5155(X86 *RECOMP_CTX c) {
    {   /* 008e5155 CMP ESI,dword ptr [0xb52008] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb52008u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb505a4u, (uint32_t)(0x2u));  /* 008e515b MOV dword ptr [0xb505a4],0x2 */
    wr32(0xb50c2cu, (uint32_t)(c->r[3]));  /* 008e5165 MOV dword ptr [0xb50c2c],EBX */
    if (c->eflags_zf) { c->eip = 0x8e516bu; recomp_jump(c, 0x8e518au); return; }  /* 008e516b JE 0x8e518a */
    c->eip = 0x8e516bu; recomp_jump(c, 0x8e516du); return;
}
__attribute__((noinline)) void fn_008e516d(X86 *RECOMP_CTX c) {
    {   /* 008e516d DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e5170u; recomp_jump(c, 0x8e5179u); return; }  /* 008e5170 JNE 0x8e5179 */
    c->eip = 0x8e5170u; recomp_jump(c, 0x8e5172u); return;
}
__attribute__((noinline)) void fn_008e5172(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e5172 MOV ECX,ESI */
    {   /* 008e5174 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5179u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e5174u; recomp_jump(c, 0x8e5179u); return;
}
__attribute__((noinline)) void fn_008e5179(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb52008u);  /* 008e5179 MOV ESI,dword ptr [0xb52008] */
    {   /* 008e517f CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008e5181 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8e5185u; recomp_jump(c, 0x8e518au); return; }  /* 008e5185 JE 0x8e518a */
    c->eip = 0x8e5185u; recomp_jump(c, 0x8e5187u); return;
}
__attribute__((noinline)) void fn_008e5187(X86 *RECOMP_CTX c) {
    {   /* 008e5187 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e5187u; recomp_jump(c, 0x8e518au); return;
}
__attribute__((noinline)) void fn_008e518a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516f8u);  /* 008e518a MOV EAX,dword ptr [0xb516f8] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e518f MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e5192 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e5194 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e5196u; recomp_jump(c, 0x8e51c7u); return; }  /* 008e5196 JE 0x8e51c7 */
    c->eip = 0x8e5196u; recomp_jump(c, 0x8e5198u); return;
}
__attribute__((noinline)) void fn_008e5198(X86 *RECOMP_CTX c) {
    {   /* 008e5198 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e519au; recomp_jump(c, 0x8e51b6u); return; }  /* 008e519a JE 0x8e51b6 */
    c->eip = 0x8e519au; recomp_jump(c, 0x8e519cu); return;
}
__attribute__((noinline)) void fn_008e519c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e519c LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e519f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e51a0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e51a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e51a0u; recomp_jump(c, 0x8e51a6u); return;
}
__attribute__((noinline)) void fn_008e51a6(X86 *RECOMP_CTX c) {
    {   /* 008e51a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e51a8u; recomp_jump(c, 0x8e51b6u); return; }  /* 008e51a8 JNE 0x8e51b6 */
    c->eip = 0x8e51a8u; recomp_jump(c, 0x8e51aau); return;
}
__attribute__((noinline)) void fn_008e51aa(X86 *RECOMP_CTX c) {
    {   /* 008e51aa CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e51acu; recomp_jump(c, 0x8e51b6u); return; }  /* 008e51ac JE 0x8e51b6 */
    c->eip = 0x8e51acu; recomp_jump(c, 0x8e51aeu); return;
}
__attribute__((noinline)) void fn_008e51ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e51ae MOV EDX,dword ptr [EDI] */
    {   /* 008e51b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e51b2 MOV ECX,EDI */
    {   /* 008e51b4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e51b6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e51b4u; recomp_jump(c, 0x8e51b6u); return;
}
__attribute__((noinline)) void fn_008e51b6(X86 *RECOMP_CTX c) {
    {   /* 008e51b6 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008e51b8 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8e51bbu; recomp_jump(c, 0x8e51c7u); return; }  /* 008e51bb JE 0x8e51c7 */
    c->eip = 0x8e51bbu; recomp_jump(c, 0x8e51bdu); return;
}
__attribute__((noinline)) void fn_008e51bd(X86 *RECOMP_CTX c) {
    {   /* 008e51bd ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e51c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e51c1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e51c7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e51c1u; recomp_jump(c, 0x8e51c7u); return;
}
__attribute__((noinline)) void fn_008e51c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51978u);  /* 008e51c7 MOV EAX,dword ptr [0xb51978] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e51cc MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e51cf CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008e51d1 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8e51d3u; recomp_jump(c, 0x8e5204u); return; }  /* 008e51d3 JE 0x8e5204 */
    c->eip = 0x8e51d3u; recomp_jump(c, 0x8e51d5u); return;
}
__attribute__((noinline)) void fn_008e51d5(X86 *RECOMP_CTX c) {
    {   /* 008e51d5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e51d7u; recomp_jump(c, 0x8e51f3u); return; }  /* 008e51d7 JE 0x8e51f3 */
    c->eip = 0x8e51d7u; recomp_jump(c, 0x8e51d9u); return;
}
__attribute__((noinline)) void fn_008e51d9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e51d9 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e51dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e51dd CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e51e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e51ddu; recomp_jump(c, 0x8e51e3u); return;
}
__attribute__((noinline)) void fn_008e51e3(X86 *RECOMP_CTX c) {
    {   /* 008e51e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e51e5u; recomp_jump(c, 0x8e51f3u); return; }  /* 008e51e5 JNE 0x8e51f3 */
    c->eip = 0x8e51e5u; recomp_jump(c, 0x8e51e7u); return;
}
__attribute__((noinline)) void fn_008e51e7(X86 *RECOMP_CTX c) {
    {   /* 008e51e7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8e51e9u; recomp_jump(c, 0x8e51f3u); return; }  /* 008e51e9 JE 0x8e51f3 */
    c->eip = 0x8e51e9u; recomp_jump(c, 0x8e51ebu); return;
}
__attribute__((noinline)) void fn_008e51eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e51eb MOV EDX,dword ptr [EDI] */
    {   /* 008e51ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e51ef MOV ECX,EDI */
    {   /* 008e51f1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e51f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e51f1u; recomp_jump(c, 0x8e51f3u); return;
}
__attribute__((noinline)) void fn_008e51f3(X86 *RECOMP_CTX c) {
    {   /* 008e51f3 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008e51f5 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8e51f8u; recomp_jump(c, 0x8e5204u); return; }  /* 008e51f8 JE 0x8e5204 */
    c->eip = 0x8e51f8u; recomp_jump(c, 0x8e51fau); return;
}
__attribute__((noinline)) void fn_008e51fa(X86 *RECOMP_CTX c) {
    {   /* 008e51fa ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e51fd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e51fe CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5204u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e51feu; recomp_jump(c, 0x8e5204u); return;
}
__attribute__((noinline)) void fn_008e5204(X86 *RECOMP_CTX c) {
    {   /* 008e5204 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    {   /* 008e5207 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x8e5208u; recomp_jump(c, 0x8e5212u); return; }  /* 008e5208 JNE 0x8e5212 */
    c->eip = 0x8e5208u; recomp_jump(c, 0x8e520au); return;
}
__attribute__((noinline)) void fn_008e520a(X86 *RECOMP_CTX c) {
    {   /* 008e520a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e520fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e520au; recomp_jump(c, 0x8e520fu); return;
}
__attribute__((noinline)) void fn_008e520f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e520f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e520fu; recomp_jump(c, 0x8e5212u); return;
}
__attribute__((noinline)) void fn_008e5212(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5212 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5215 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5216 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5217 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5219 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e521eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5219u; recomp_jump(c, 0x8e521eu); return;
}
__attribute__((noinline)) void fn_008e521e(X86 *RECOMP_CTX c) {
    {   /* 008e521e CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e5221u; recomp_jump(c, 0x8e522bu); return; }  /* 008e5221 JNE 0x8e522b */
    c->eip = 0x8e5221u; recomp_jump(c, 0x8e5223u); return;
}
__attribute__((noinline)) void fn_008e5223(X86 *RECOMP_CTX c) {
    {   /* 008e5223 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5228u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5223u; recomp_jump(c, 0x8e5228u); return;
}
__attribute__((noinline)) void fn_008e5228(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5228 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5228u; recomp_jump(c, 0x8e522bu); return;
}
__attribute__((noinline)) void fn_008e522b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e522b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e522e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e522f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5230 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5232 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5237u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5232u; recomp_jump(c, 0x8e5237u); return;
}
__attribute__((noinline)) void fn_008e5237(X86 *RECOMP_CTX c) {
    {   /* 008e5237 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e523au; recomp_jump(c, 0x8e5244u); return; }  /* 008e523a JNE 0x8e5244 */
    c->eip = 0x8e523au; recomp_jump(c, 0x8e523cu); return;
}
__attribute__((noinline)) void fn_008e523c(X86 *RECOMP_CTX c) {
    {   /* 008e523c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5241u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e523cu; recomp_jump(c, 0x8e5241u); return;
}
__attribute__((noinline)) void fn_008e5241(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5241 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5241u; recomp_jump(c, 0x8e5244u); return;
}
__attribute__((noinline)) void fn_008e5244(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5244 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5247 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5248 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5249 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e524b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5250u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e524bu; recomp_jump(c, 0x8e5250u); return;
}
__attribute__((noinline)) void fn_008e5250(X86 *RECOMP_CTX c) {
    {   /* 008e5250 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e5253u; recomp_jump(c, 0x8e525du); return; }  /* 008e5253 JNE 0x8e525d */
    c->eip = 0x8e5253u; recomp_jump(c, 0x8e5255u); return;
}
__attribute__((noinline)) void fn_008e5255(X86 *RECOMP_CTX c) {
    {   /* 008e5255 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e525au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5255u; recomp_jump(c, 0x8e525au); return;
}
__attribute__((noinline)) void fn_008e525a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e525a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e525au; recomp_jump(c, 0x8e525du); return;
}
__attribute__((noinline)) void fn_008e525d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e525d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5260 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5261 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5262 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5264 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5269u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5264u; recomp_jump(c, 0x8e5269u); return;
}
__attribute__((noinline)) void fn_008e5269(X86 *RECOMP_CTX c) {
    {   /* 008e5269 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8e526cu; recomp_jump(c, 0x8e5276u); return; }  /* 008e526c JNE 0x8e5276 */
    c->eip = 0x8e526cu; recomp_jump(c, 0x8e526eu); return;
}
__attribute__((noinline)) void fn_008e526e(X86 *RECOMP_CTX c) {
    {   /* 008e526e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5273u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e526eu; recomp_jump(c, 0x8e5273u); return;
}
__attribute__((noinline)) void fn_008e5273(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5273 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5273u; recomp_jump(c, 0x8e5276u); return;
}
__attribute__((noinline)) void fn_008e5276(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5276 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5279 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e527a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e527b PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e527d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5282u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e527du; recomp_jump(c, 0x8e5282u); return;
}
__attribute__((noinline)) void fn_008e5282(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008e5282 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008e5286 CMP ECX,EBX */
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
    wr32(0xb505a8u, (uint32_t)(0x40008u));  /* 008e5288 MOV dword ptr [0xb505a8],0x40008 */
    wr32(0xb50c30u, (uint32_t)(c->r[3]));  /* 008e5292 MOV dword ptr [0xb50c30],EBX */
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 008e5298 MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x8e529cu; recomp_jump(c, 0x8e52a8u); return; }  /* 008e529c JE 0x8e52a8 */
    c->eip = 0x8e529cu; recomp_jump(c, 0x8e529eu); return;
}
__attribute__((noinline)) void fn_008e529e(X86 *RECOMP_CTX c) {
    {   /* 008e529e DEC dword ptr [ECX + 0x5c] */
        uint32_t ad_ = (c->r[1] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8e52a1u; recomp_jump(c, 0x8e52a8u); return; }  /* 008e52a1 JNE 0x8e52a8 */
    c->eip = 0x8e52a1u; recomp_jump(c, 0x8e52a3u); return;
}
__attribute__((noinline)) void fn_008e52a3(X86 *RECOMP_CTX c) {
    {   /* 008e52a3 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e52a8u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8e52a3u; recomp_jump(c, 0x8e52a8u); return;
}
__attribute__((noinline)) void fn_008e52a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008e52a8 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008e52ab DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008e52ac MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008e52b4 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8e52b7u; recomp_jump(c, 0x8e52c0u); return; }  /* 008e52b7 JNE 0x8e52c0 */
    c->eip = 0x8e52b7u; recomp_jump(c, 0x8e52b9u); return;
}
__attribute__((noinline)) void fn_008e52b9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e52b9 MOV ECX,ESI */
    {   /* 008e52bb CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e52c0u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e52bbu; recomp_jump(c, 0x8e52c0u); return;
}
__attribute__((noinline)) void fn_008e52c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008e52c0 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008e52c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008e52c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008e52c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008e52c7 MOV dword ptr FS:[0x0],ECX */
    {   /* 008e52ce ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008e52d1 RET */
}
__attribute__((noinline)) void fn_008e52e0(X86 *RECOMP_CTX c) {
    {   /* 008e52e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e52e2 PUSH 0x9936d0 */
        uint32_t v_ = 0x9936d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008e52e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008e52ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008e52ee MOV dword ptr FS:[0x0],ESP */
    {   /* 008e52f5 SUB ESP,0x8 */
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
    {   /* 008e52f8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e52f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e52fa XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e52fc XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 008e52fe MOV dword ptr [ESP + 0x8],ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 008e5302 MOV dword ptr [ESP + 0x18],EBP */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 008e5306 MOV dword ptr [ESP + 0xc],EBP */
    c->r[0] = rd32(0xb5200cu);  /* 008e530a MOV EAX,dword ptr [0xb5200c] */
    {   /* 008e530f CMP EAX,EBP */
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
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 008e5311 MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x8e5316u; recomp_jump(c, 0x8e5325u); return; }  /* 008e5316 JE 0x8e5325 */
    c->eip = 0x8e5316u; recomp_jump(c, 0x8e5318u); return;
}
__attribute__((noinline)) void fn_008e5318(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008e5318 MOV ESI,EAX */
    {   /* 008e531a CMP ESI,EBP */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 008e531c MOV dword ptr [ESP + 0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x8e5320u; recomp_jump(c, 0x8e5325u); return; }  /* 008e5320 JE 0x8e5325 */
    c->eip = 0x8e5320u; recomp_jump(c, 0x8e5322u); return;
}
__attribute__((noinline)) void fn_008e5322(X86 *RECOMP_CTX c) {
    {   /* 008e5322 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e5322u; recomp_jump(c, 0x8e5325u); return;
}
__attribute__((noinline)) void fn_008e5325(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51710u);  /* 008e5325 MOV EAX,dword ptr [0xb51710] */
    {   /* 008e532a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e532b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e532c MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e532f CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e5331 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e5333u; recomp_jump(c, 0x8e5364u); return; }  /* 008e5333 JE 0x8e5364 */
    c->eip = 0x8e5333u; recomp_jump(c, 0x8e5335u); return;
}
__attribute__((noinline)) void fn_008e5335(X86 *RECOMP_CTX c) {
    {   /* 008e5335 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5337u; recomp_jump(c, 0x8e5353u); return; }  /* 008e5337 JE 0x8e5353 */
    c->eip = 0x8e5337u; recomp_jump(c, 0x8e5339u); return;
}
__attribute__((noinline)) void fn_008e5339(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e5339 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e533c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e533d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5343u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e533du; recomp_jump(c, 0x8e5343u); return;
}
__attribute__((noinline)) void fn_008e5343(X86 *RECOMP_CTX c) {
    {   /* 008e5343 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5345u; recomp_jump(c, 0x8e5353u); return; }  /* 008e5345 JNE 0x8e5353 */
    c->eip = 0x8e5345u; recomp_jump(c, 0x8e5347u); return;
}
__attribute__((noinline)) void fn_008e5347(X86 *RECOMP_CTX c) {
    {   /* 008e5347 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5349u; recomp_jump(c, 0x8e5353u); return; }  /* 008e5349 JE 0x8e5353 */
    c->eip = 0x8e5349u; recomp_jump(c, 0x8e534bu); return;
}
__attribute__((noinline)) void fn_008e534b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e534b MOV EDX,dword ptr [EDI] */
    {   /* 008e534d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e534f MOV ECX,EDI */
    {   /* 008e5351 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5353u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e5351u; recomp_jump(c, 0x8e5353u); return;
}
__attribute__((noinline)) void fn_008e5353(X86 *RECOMP_CTX c) {
    {   /* 008e5353 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 008e5355 MOV dword ptr [ESI + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x8e5358u; recomp_jump(c, 0x8e5364u); return; }  /* 008e5358 JE 0x8e5364 */
    c->eip = 0x8e5358u; recomp_jump(c, 0x8e535au); return;
}
__attribute__((noinline)) void fn_008e535a(X86 *RECOMP_CTX c) {
    {   /* 008e535a ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e535d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e535e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5364u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e535eu; recomp_jump(c, 0x8e5364u); return;
}
__attribute__((noinline)) void fn_008e5364(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51994u);  /* 008e5364 MOV EAX,dword ptr [0xb51994] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e5369 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e536c CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e536e MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e5370u; recomp_jump(c, 0x8e53a1u); return; }  /* 008e5370 JE 0x8e53a1 */
    c->eip = 0x8e5370u; recomp_jump(c, 0x8e5372u); return;
}
__attribute__((noinline)) void fn_008e5372(X86 *RECOMP_CTX c) {
    {   /* 008e5372 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5374u; recomp_jump(c, 0x8e5390u); return; }  /* 008e5374 JE 0x8e5390 */
    c->eip = 0x8e5374u; recomp_jump(c, 0x8e5376u); return;
}
__attribute__((noinline)) void fn_008e5376(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e5376 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e5379 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e537a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5380u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e537au; recomp_jump(c, 0x8e5380u); return;
}
__attribute__((noinline)) void fn_008e5380(X86 *RECOMP_CTX c) {
    {   /* 008e5380 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5382u; recomp_jump(c, 0x8e5390u); return; }  /* 008e5382 JNE 0x8e5390 */
    c->eip = 0x8e5382u; recomp_jump(c, 0x8e5384u); return;
}
__attribute__((noinline)) void fn_008e5384(X86 *RECOMP_CTX c) {
    {   /* 008e5384 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5386u; recomp_jump(c, 0x8e5390u); return; }  /* 008e5386 JE 0x8e5390 */
    c->eip = 0x8e5386u; recomp_jump(c, 0x8e5388u); return;
}
__attribute__((noinline)) void fn_008e5388(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e5388 MOV EDX,dword ptr [EDI] */
    {   /* 008e538a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e538c MOV ECX,EDI */
    {   /* 008e538e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5390u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e538eu; recomp_jump(c, 0x8e5390u); return;
}
__attribute__((noinline)) void fn_008e5390(X86 *RECOMP_CTX c) {
    {   /* 008e5390 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008e5392 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8e5395u; recomp_jump(c, 0x8e53a1u); return; }  /* 008e5395 JE 0x8e53a1 */
    c->eip = 0x8e5395u; recomp_jump(c, 0x8e5397u); return;
}
__attribute__((noinline)) void fn_008e5397(X86 *RECOMP_CTX c) {
    {   /* 008e5397 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e539a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e539b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e53a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e539bu; recomp_jump(c, 0x8e53a1u); return;
}
__attribute__((noinline)) void fn_008e53a1(X86 *RECOMP_CTX c) {
    {   /* 008e53a1 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e53a4u; recomp_jump(c, 0x8e53aeu); return; }  /* 008e53a4 JNE 0x8e53ae */
    c->eip = 0x8e53a4u; recomp_jump(c, 0x8e53a6u); return;
}
__attribute__((noinline)) void fn_008e53a6(X86 *RECOMP_CTX c) {
    {   /* 008e53a6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53abu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e53a6u; recomp_jump(c, 0x8e53abu); return;
}
__attribute__((noinline)) void fn_008e53ab(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e53ab MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e53abu; recomp_jump(c, 0x8e53aeu); return;
}
__attribute__((noinline)) void fn_008e53ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e53ae MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e53b1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53b2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53b3 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53b5 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53bau);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e53b5u; recomp_jump(c, 0x8e53bau); return;
}
__attribute__((noinline)) void fn_008e53ba(X86 *RECOMP_CTX c) {
    {   /* 008e53ba CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e53bdu; recomp_jump(c, 0x8e53c7u); return; }  /* 008e53bd JNE 0x8e53c7 */
    c->eip = 0x8e53bdu; recomp_jump(c, 0x8e53bfu); return;
}
__attribute__((noinline)) void fn_008e53bf(X86 *RECOMP_CTX c) {
    {   /* 008e53bf CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53c4u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e53bfu; recomp_jump(c, 0x8e53c4u); return;
}
__attribute__((noinline)) void fn_008e53c4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e53c4 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e53c4u; recomp_jump(c, 0x8e53c7u); return;
}
__attribute__((noinline)) void fn_008e53c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e53c7 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e53ca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53cb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53cc PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53ce CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53d3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e53ceu; recomp_jump(c, 0x8e53d3u); return;
}
__attribute__((noinline)) void fn_008e53d3(X86 *RECOMP_CTX c) {
    {   /* 008e53d3 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e53d6u; recomp_jump(c, 0x8e53e0u); return; }  /* 008e53d6 JNE 0x8e53e0 */
    c->eip = 0x8e53d6u; recomp_jump(c, 0x8e53d8u); return;
}
__attribute__((noinline)) void fn_008e53d8(X86 *RECOMP_CTX c) {
    {   /* 008e53d8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53ddu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e53d8u; recomp_jump(c, 0x8e53ddu); return;
}
__attribute__((noinline)) void fn_008e53dd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e53dd MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e53ddu; recomp_jump(c, 0x8e53e0u); return;
}
__attribute__((noinline)) void fn_008e53e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e53e0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e53e3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53e6 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53e8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53edu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e53e8u; recomp_jump(c, 0x8e53edu); return;
}
__attribute__((noinline)) void fn_008e53ed(X86 *RECOMP_CTX c) {
    {   /* 008e53ed CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e53f0u; recomp_jump(c, 0x8e53fau); return; }  /* 008e53f0 JNE 0x8e53fa */
    c->eip = 0x8e53f0u; recomp_jump(c, 0x8e53f2u); return;
}
__attribute__((noinline)) void fn_008e53f2(X86 *RECOMP_CTX c) {
    {   /* 008e53f2 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e53f7u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e53f2u; recomp_jump(c, 0x8e53f7u); return;
}
__attribute__((noinline)) void fn_008e53f7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e53f7 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e53f7u; recomp_jump(c, 0x8e53fau); return;
}
__attribute__((noinline)) void fn_008e53fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e53fa MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e53fd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e53fe PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5400 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5402 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5407u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5402u; recomp_jump(c, 0x8e5407u); return;
}
__attribute__((noinline)) void fn_008e5407(X86 *RECOMP_CTX c) {
    {   /* 008e5407 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e540au; recomp_jump(c, 0x8e5414u); return; }  /* 008e540a JNE 0x8e5414 */
    c->eip = 0x8e540au; recomp_jump(c, 0x8e540cu); return;
}
__attribute__((noinline)) void fn_008e540c(X86 *RECOMP_CTX c) {
    {   /* 008e540c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5411u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e540cu; recomp_jump(c, 0x8e5411u); return;
}
__attribute__((noinline)) void fn_008e5411(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5411 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5411u; recomp_jump(c, 0x8e5414u); return;
}
__attribute__((noinline)) void fn_008e5414(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5414 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5417 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5418 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e541a PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e541c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5421u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e541cu; recomp_jump(c, 0x8e5421u); return;
}
__attribute__((noinline)) void fn_008e5421(X86 *RECOMP_CTX c) {
    {   /* 008e5421 CMP ESI,dword ptr [0xb52010] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb52010u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb505acu, (uint32_t)(0x400002u));  /* 008e5427 MOV dword ptr [0xb505ac],0x400002 */
    wr32(0xb50c34u, (uint32_t)(c->r[5]));  /* 008e5431 MOV dword ptr [0xb50c34],EBP */
    if (c->eflags_zf) { c->eip = 0x8e5437u; recomp_jump(c, 0x8e5456u); return; }  /* 008e5437 JE 0x8e5456 */
    c->eip = 0x8e5437u; recomp_jump(c, 0x8e5439u); return;
}
__attribute__((noinline)) void fn_008e5439(X86 *RECOMP_CTX c) {
    {   /* 008e5439 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e543cu; recomp_jump(c, 0x8e5445u); return; }  /* 008e543c JNE 0x8e5445 */
    c->eip = 0x8e543cu; recomp_jump(c, 0x8e543eu); return;
}
__attribute__((noinline)) void fn_008e543e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e543e MOV ECX,ESI */
    {   /* 008e5440 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5445u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e5440u; recomp_jump(c, 0x8e5445u); return;
}
__attribute__((noinline)) void fn_008e5445(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb52010u);  /* 008e5445 MOV ESI,dword ptr [0xb52010] */
    {   /* 008e544b CMP ESI,EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008e544d MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x8e5451u; recomp_jump(c, 0x8e5456u); return; }  /* 008e5451 JE 0x8e5456 */
    c->eip = 0x8e5451u; recomp_jump(c, 0x8e5453u); return;
}
__attribute__((noinline)) void fn_008e5453(X86 *RECOMP_CTX c) {
    {   /* 008e5453 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e5453u; recomp_jump(c, 0x8e5456u); return;
}
__attribute__((noinline)) void fn_008e5456(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51714u);  /* 008e5456 MOV EAX,dword ptr [0xb51714] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e545b MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e545e CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e5460 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e5462u; recomp_jump(c, 0x8e5493u); return; }  /* 008e5462 JE 0x8e5493 */
    c->eip = 0x8e5462u; recomp_jump(c, 0x8e5464u); return;
}
__attribute__((noinline)) void fn_008e5464(X86 *RECOMP_CTX c) {
    {   /* 008e5464 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5466u; recomp_jump(c, 0x8e5482u); return; }  /* 008e5466 JE 0x8e5482 */
    c->eip = 0x8e5466u; recomp_jump(c, 0x8e5468u); return;
}
__attribute__((noinline)) void fn_008e5468(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e5468 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e546b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e546c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5472u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e546cu; recomp_jump(c, 0x8e5472u); return;
}
__attribute__((noinline)) void fn_008e5472(X86 *RECOMP_CTX c) {
    {   /* 008e5472 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5474u; recomp_jump(c, 0x8e5482u); return; }  /* 008e5474 JNE 0x8e5482 */
    c->eip = 0x8e5474u; recomp_jump(c, 0x8e5476u); return;
}
__attribute__((noinline)) void fn_008e5476(X86 *RECOMP_CTX c) {
    {   /* 008e5476 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5478u; recomp_jump(c, 0x8e5482u); return; }  /* 008e5478 JE 0x8e5482 */
    c->eip = 0x8e5478u; recomp_jump(c, 0x8e547au); return;
}
__attribute__((noinline)) void fn_008e547a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e547a MOV EDX,dword ptr [EDI] */
    {   /* 008e547c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e547e MOV ECX,EDI */
    {   /* 008e5480 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5482u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e5480u; recomp_jump(c, 0x8e5482u); return;
}
__attribute__((noinline)) void fn_008e5482(X86 *RECOMP_CTX c) {
    {   /* 008e5482 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 008e5484 MOV dword ptr [ESI + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x8e5487u; recomp_jump(c, 0x8e5493u); return; }  /* 008e5487 JE 0x8e5493 */
    c->eip = 0x8e5487u; recomp_jump(c, 0x8e5489u); return;
}
__attribute__((noinline)) void fn_008e5489(X86 *RECOMP_CTX c) {
    {   /* 008e5489 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e548c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e548d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e5493u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e548du; recomp_jump(c, 0x8e5493u); return;
}
__attribute__((noinline)) void fn_008e5493(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51994u);  /* 008e5493 MOV EAX,dword ptr [0xb51994] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e5498 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e549b CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e549d MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e549fu; recomp_jump(c, 0x8e54d0u); return; }  /* 008e549f JE 0x8e54d0 */
    c->eip = 0x8e549fu; recomp_jump(c, 0x8e54a1u); return;
}
__attribute__((noinline)) void fn_008e54a1(X86 *RECOMP_CTX c) {
    {   /* 008e54a1 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e54a3u; recomp_jump(c, 0x8e54bfu); return; }  /* 008e54a3 JE 0x8e54bf */
    c->eip = 0x8e54a3u; recomp_jump(c, 0x8e54a5u); return;
}
__attribute__((noinline)) void fn_008e54a5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e54a5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e54a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54a9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e54afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e54a9u; recomp_jump(c, 0x8e54afu); return;
}
__attribute__((noinline)) void fn_008e54af(X86 *RECOMP_CTX c) {
    {   /* 008e54af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e54b1u; recomp_jump(c, 0x8e54bfu); return; }  /* 008e54b1 JNE 0x8e54bf */
    c->eip = 0x8e54b1u; recomp_jump(c, 0x8e54b3u); return;
}
__attribute__((noinline)) void fn_008e54b3(X86 *RECOMP_CTX c) {
    {   /* 008e54b3 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e54b5u; recomp_jump(c, 0x8e54bfu); return; }  /* 008e54b5 JE 0x8e54bf */
    c->eip = 0x8e54b5u; recomp_jump(c, 0x8e54b7u); return;
}
__attribute__((noinline)) void fn_008e54b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e54b7 MOV EDX,dword ptr [EDI] */
    {   /* 008e54b9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e54bb MOV ECX,EDI */
    {   /* 008e54bd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e54bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e54bdu; recomp_jump(c, 0x8e54bfu); return;
}
__attribute__((noinline)) void fn_008e54bf(X86 *RECOMP_CTX c) {
    {   /* 008e54bf CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008e54c1 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8e54c4u; recomp_jump(c, 0x8e54d0u); return; }  /* 008e54c4 JE 0x8e54d0 */
    c->eip = 0x8e54c4u; recomp_jump(c, 0x8e54c6u); return;
}
__attribute__((noinline)) void fn_008e54c6(X86 *RECOMP_CTX c) {
    {   /* 008e54c6 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e54c9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54ca CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e54d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e54cau; recomp_jump(c, 0x8e54d0u); return;
}
__attribute__((noinline)) void fn_008e54d0(X86 *RECOMP_CTX c) {
    {   /* 008e54d0 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e54d3u; recomp_jump(c, 0x8e54ddu); return; }  /* 008e54d3 JNE 0x8e54dd */
    c->eip = 0x8e54d3u; recomp_jump(c, 0x8e54d5u); return;
}
__attribute__((noinline)) void fn_008e54d5(X86 *RECOMP_CTX c) {
    {   /* 008e54d5 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e54dau);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e54d5u; recomp_jump(c, 0x8e54dau); return;
}
__attribute__((noinline)) void fn_008e54da(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e54da MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e54dau; recomp_jump(c, 0x8e54ddu); return;
}
__attribute__((noinline)) void fn_008e54dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e54dd MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e54e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54e2 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54e4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e54e9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e54e4u; recomp_jump(c, 0x8e54e9u); return;
}
__attribute__((noinline)) void fn_008e54e9(X86 *RECOMP_CTX c) {
    {   /* 008e54e9 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e54ecu; recomp_jump(c, 0x8e54f6u); return; }  /* 008e54ec JNE 0x8e54f6 */
    c->eip = 0x8e54ecu; recomp_jump(c, 0x8e54eeu); return;
}
__attribute__((noinline)) void fn_008e54ee(X86 *RECOMP_CTX c) {
    {   /* 008e54ee CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e54f3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e54eeu; recomp_jump(c, 0x8e54f3u); return;
}
__attribute__((noinline)) void fn_008e54f3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e54f3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e54f3u; recomp_jump(c, 0x8e54f6u); return;
}
__attribute__((noinline)) void fn_008e54f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e54f6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e54f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54fa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54fb PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e54fd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5502u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e54fdu; recomp_jump(c, 0x8e5502u); return;
}
__attribute__((noinline)) void fn_008e5502(X86 *RECOMP_CTX c) {
    {   /* 008e5502 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5505u; recomp_jump(c, 0x8e550fu); return; }  /* 008e5505 JNE 0x8e550f */
    c->eip = 0x8e5505u; recomp_jump(c, 0x8e5507u); return;
}
__attribute__((noinline)) void fn_008e5507(X86 *RECOMP_CTX c) {
    {   /* 008e5507 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e550cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5507u; recomp_jump(c, 0x8e550cu); return;
}
__attribute__((noinline)) void fn_008e550c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e550c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e550cu; recomp_jump(c, 0x8e550fu); return;
}
__attribute__((noinline)) void fn_008e550f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e550f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5512 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5513 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5515 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5517 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e551cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5517u; recomp_jump(c, 0x8e551cu); return;
}
__attribute__((noinline)) void fn_008e551c(X86 *RECOMP_CTX c) {
    {   /* 008e551c CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e551fu; recomp_jump(c, 0x8e5529u); return; }  /* 008e551f JNE 0x8e5529 */
    c->eip = 0x8e551fu; recomp_jump(c, 0x8e5521u); return;
}
__attribute__((noinline)) void fn_008e5521(X86 *RECOMP_CTX c) {
    {   /* 008e5521 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5526u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5521u; recomp_jump(c, 0x8e5526u); return;
}
__attribute__((noinline)) void fn_008e5526(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5526 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5526u; recomp_jump(c, 0x8e5529u); return;
}
__attribute__((noinline)) void fn_008e5529(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5529 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e552c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e552d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e552f PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5531 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5536u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5531u; recomp_jump(c, 0x8e5536u); return;
}
__attribute__((noinline)) void fn_008e5536(X86 *RECOMP_CTX c) {
    {   /* 008e5536 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5539u; recomp_jump(c, 0x8e5543u); return; }  /* 008e5539 JNE 0x8e5543 */
    c->eip = 0x8e5539u; recomp_jump(c, 0x8e553bu); return;
}
__attribute__((noinline)) void fn_008e553b(X86 *RECOMP_CTX c) {
    {   /* 008e553b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5540u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e553bu; recomp_jump(c, 0x8e5540u); return;
}
__attribute__((noinline)) void fn_008e5540(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5540 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5540u; recomp_jump(c, 0x8e5543u); return;
}
__attribute__((noinline)) void fn_008e5543(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5543 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5546 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5547 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5549 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e554b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5550u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e554bu; recomp_jump(c, 0x8e5550u); return;
}
__attribute__((noinline)) void fn_008e5550(X86 *RECOMP_CTX c) {
    {   /* 008e5550 CMP ESI,dword ptr [0xb52014] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb52014u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb505b0u, (uint32_t)(0x840008u));  /* 008e5556 MOV dword ptr [0xb505b0],0x840008 */
    wr32(0xb50c38u, (uint32_t)(c->r[5]));  /* 008e5560 MOV dword ptr [0xb50c38],EBP */
    if (c->eflags_zf) { c->eip = 0x8e5566u; recomp_jump(c, 0x8e5585u); return; }  /* 008e5566 JE 0x8e5585 */
    c->eip = 0x8e5566u; recomp_jump(c, 0x8e5568u); return;
}
__attribute__((noinline)) void fn_008e5568(X86 *RECOMP_CTX c) {
    {   /* 008e5568 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8e556bu; recomp_jump(c, 0x8e5574u); return; }  /* 008e556b JNE 0x8e5574 */
    c->eip = 0x8e556bu; recomp_jump(c, 0x8e556du); return;
}
__attribute__((noinline)) void fn_008e556d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e556d MOV ECX,ESI */
    {   /* 008e556f CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5574u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e556fu; recomp_jump(c, 0x8e5574u); return;
}
__attribute__((noinline)) void fn_008e5574(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb52014u);  /* 008e5574 MOV ESI,dword ptr [0xb52014] */
    {   /* 008e557a CMP ESI,EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008e557c MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x8e5580u; recomp_jump(c, 0x8e5585u); return; }  /* 008e5580 JE 0x8e5585 */
    c->eip = 0x8e5580u; recomp_jump(c, 0x8e5582u); return;
}
__attribute__((noinline)) void fn_008e5582(X86 *RECOMP_CTX c) {
    {   /* 008e5582 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8e5582u; recomp_jump(c, 0x8e5585u); return;
}
__attribute__((noinline)) void fn_008e5585(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51718u);  /* 008e5585 MOV EAX,dword ptr [0xb51718] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008e558a MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008e558d CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e558f MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e5591u; recomp_jump(c, 0x8e55c2u); return; }  /* 008e5591 JE 0x8e55c2 */
    c->eip = 0x8e5591u; recomp_jump(c, 0x8e5593u); return;
}
__attribute__((noinline)) void fn_008e5593(X86 *RECOMP_CTX c) {
    {   /* 008e5593 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5595u; recomp_jump(c, 0x8e55b1u); return; }  /* 008e5595 JE 0x8e55b1 */
    c->eip = 0x8e5595u; recomp_jump(c, 0x8e5597u); return;
}
__attribute__((noinline)) void fn_008e5597(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e5597 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e559a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e559b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e55a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e559bu; recomp_jump(c, 0x8e55a1u); return;
}
__attribute__((noinline)) void fn_008e55a1(X86 *RECOMP_CTX c) {
    {   /* 008e55a1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e55a3u; recomp_jump(c, 0x8e55b1u); return; }  /* 008e55a3 JNE 0x8e55b1 */
    c->eip = 0x8e55a3u; recomp_jump(c, 0x8e55a5u); return;
}
__attribute__((noinline)) void fn_008e55a5(X86 *RECOMP_CTX c) {
    {   /* 008e55a5 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e55a7u; recomp_jump(c, 0x8e55b1u); return; }  /* 008e55a7 JE 0x8e55b1 */
    c->eip = 0x8e55a7u; recomp_jump(c, 0x8e55a9u); return;
}
__attribute__((noinline)) void fn_008e55a9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e55a9 MOV EDX,dword ptr [EDI] */
    {   /* 008e55ab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e55ad MOV ECX,EDI */
    {   /* 008e55af CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e55b1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e55afu; recomp_jump(c, 0x8e55b1u); return;
}
__attribute__((noinline)) void fn_008e55b1(X86 *RECOMP_CTX c) {
    {   /* 008e55b1 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 008e55b3 MOV dword ptr [ESI + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x8e55b6u; recomp_jump(c, 0x8e55c2u); return; }  /* 008e55b6 JE 0x8e55c2 */
    c->eip = 0x8e55b6u; recomp_jump(c, 0x8e55b8u); return;
}
__attribute__((noinline)) void fn_008e55b8(X86 *RECOMP_CTX c) {
    {   /* 008e55b8 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e55bb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e55bc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e55c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e55bcu; recomp_jump(c, 0x8e55c2u); return;
}
__attribute__((noinline)) void fn_008e55c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51998u);  /* 008e55c2 MOV EAX,dword ptr [0xb51998] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008e55c7 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008e55ca CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008e55cc MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8e55ceu; recomp_jump(c, 0x8e55ffu); return; }  /* 008e55ce JE 0x8e55ff */
    c->eip = 0x8e55ceu; recomp_jump(c, 0x8e55d0u); return;
}
__attribute__((noinline)) void fn_008e55d0(X86 *RECOMP_CTX c) {
    {   /* 008e55d0 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e55d2u; recomp_jump(c, 0x8e55eeu); return; }  /* 008e55d2 JE 0x8e55ee */
    c->eip = 0x8e55d2u; recomp_jump(c, 0x8e55d4u); return;
}
__attribute__((noinline)) void fn_008e55d4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008e55d4 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008e55d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e55d8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8e55deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e55d8u; recomp_jump(c, 0x8e55deu); return;
}
__attribute__((noinline)) void fn_008e55de(X86 *RECOMP_CTX c) {
    {   /* 008e55de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e55e0u; recomp_jump(c, 0x8e55eeu); return; }  /* 008e55e0 JNE 0x8e55ee */
    c->eip = 0x8e55e0u; recomp_jump(c, 0x8e55e2u); return;
}
__attribute__((noinline)) void fn_008e55e2(X86 *RECOMP_CTX c) {
    {   /* 008e55e2 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e55e4u; recomp_jump(c, 0x8e55eeu); return; }  /* 008e55e4 JE 0x8e55ee */
    c->eip = 0x8e55e4u; recomp_jump(c, 0x8e55e6u); return;
}
__attribute__((noinline)) void fn_008e55e6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008e55e6 MOV EDX,dword ptr [EDI] */
    {   /* 008e55e8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008e55ea MOV ECX,EDI */
    {   /* 008e55ec CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8e55eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e55ecu; recomp_jump(c, 0x8e55eeu); return;
}
__attribute__((noinline)) void fn_008e55ee(X86 *RECOMP_CTX c) {
    {   /* 008e55ee CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008e55f0 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8e55f3u; recomp_jump(c, 0x8e55ffu); return; }  /* 008e55f3 JE 0x8e55ff */
    c->eip = 0x8e55f3u; recomp_jump(c, 0x8e55f5u); return;
}
__attribute__((noinline)) void fn_008e55f5(X86 *RECOMP_CTX c) {
    {   /* 008e55f5 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008e55f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e55f9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8e55ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8e55f9u; recomp_jump(c, 0x8e55ffu); return;
}
__attribute__((noinline)) void fn_008e55ff(X86 *RECOMP_CTX c) {
    {   /* 008e55ff CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008e5602 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008e5603 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x8e5604u; recomp_jump(c, 0x8e560eu); return; }  /* 008e5604 JNE 0x8e560e */
    c->eip = 0x8e5604u; recomp_jump(c, 0x8e5606u); return;
}
__attribute__((noinline)) void fn_008e5606(X86 *RECOMP_CTX c) {
    {   /* 008e5606 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e560bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5606u; recomp_jump(c, 0x8e560bu); return;
}
__attribute__((noinline)) void fn_008e560b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e560b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e560bu; recomp_jump(c, 0x8e560eu); return;
}
__attribute__((noinline)) void fn_008e560e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e560e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5611 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5612 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5613 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5615 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e561au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5615u; recomp_jump(c, 0x8e561au); return;
}
__attribute__((noinline)) void fn_008e561a(X86 *RECOMP_CTX c) {
    {   /* 008e561a CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e561du; recomp_jump(c, 0x8e5627u); return; }  /* 008e561d JNE 0x8e5627 */
    c->eip = 0x8e561du; recomp_jump(c, 0x8e561fu); return;
}
__attribute__((noinline)) void fn_008e561f(X86 *RECOMP_CTX c) {
    {   /* 008e561f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5624u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e561fu; recomp_jump(c, 0x8e5624u); return;
}
__attribute__((noinline)) void fn_008e5624(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5624 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5624u; recomp_jump(c, 0x8e5627u); return;
}
__attribute__((noinline)) void fn_008e5627(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5627 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e562a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e562b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e562c PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e562e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5633u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e562eu; recomp_jump(c, 0x8e5633u); return;
}
__attribute__((noinline)) void fn_008e5633(X86 *RECOMP_CTX c) {
    {   /* 008e5633 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5636u; recomp_jump(c, 0x8e5640u); return; }  /* 008e5636 JNE 0x8e5640 */
    c->eip = 0x8e5636u; recomp_jump(c, 0x8e5638u); return;
}
__attribute__((noinline)) void fn_008e5638(X86 *RECOMP_CTX c) {
    {   /* 008e5638 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e563du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5638u; recomp_jump(c, 0x8e563du); return;
}
__attribute__((noinline)) void fn_008e563d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e563d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e563du; recomp_jump(c, 0x8e5640u); return;
}
__attribute__((noinline)) void fn_008e5640(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5640 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5643 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5644 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5646 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5648 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e564du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5648u; recomp_jump(c, 0x8e564du); return;
}
__attribute__((noinline)) void fn_008e564d(X86 *RECOMP_CTX c) {
    {   /* 008e564d CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e5650u; recomp_jump(c, 0x8e565au); return; }  /* 008e5650 JNE 0x8e565a */
    c->eip = 0x8e5650u; recomp_jump(c, 0x8e5652u); return;
}
__attribute__((noinline)) void fn_008e5652(X86 *RECOMP_CTX c) {
    {   /* 008e5652 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5657u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e5652u; recomp_jump(c, 0x8e5657u); return;
}
__attribute__((noinline)) void fn_008e5657(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5657 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5657u; recomp_jump(c, 0x8e565au); return;
}
__attribute__((noinline)) void fn_008e565a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e565a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e565d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e565e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5660 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5662 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5667u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e5662u; recomp_jump(c, 0x8e5667u); return;
}
__attribute__((noinline)) void fn_008e5667(X86 *RECOMP_CTX c) {
    {   /* 008e5667 CMP dword ptr [ESI + 0x30],EBP */
        uint32_t ad_ = (c->r[6] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e566au; recomp_jump(c, 0x8e5674u); return; }  /* 008e566a JNE 0x8e5674 */
    c->eip = 0x8e566au; recomp_jump(c, 0x8e566cu); return;
}
__attribute__((noinline)) void fn_008e566c(X86 *RECOMP_CTX c) {
    {   /* 008e566c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5671u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8e566cu; recomp_jump(c, 0x8e5671u); return;
}
__attribute__((noinline)) void fn_008e5671(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008e5671 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8e5671u; recomp_jump(c, 0x8e5674u); return;
}
__attribute__((noinline)) void fn_008e5674(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008e5674 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008e5677 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e5678 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e567a PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008e567c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5681u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8e567cu; recomp_jump(c, 0x8e5681u); return;
}
__attribute__((noinline)) void fn_008e5681(X86 *RECOMP_CTX c) {
    wr32(0xb505b4u, (uint32_t)(0x2u));  /* 008e5681 MOV dword ptr [0xb505b4],0x2 */
    wr32(0xb50c3cu, (uint32_t)(c->r[5]));  /* 008e568b MOV dword ptr [0xb50c3c],EBP */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008e5691 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008e5694 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 008e5695 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008e569d MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8e56a0u; recomp_jump(c, 0x8e56a9u); return; }  /* 008e56a0 JNE 0x8e56a9 */
    c->eip = 0x8e56a0u; recomp_jump(c, 0x8e56a2u); return;
}
__attribute__((noinline)) void fn_008e56a2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008e56a2 MOV ECX,ESI */
    {   /* 008e56a4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e56a9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8e56a4u; recomp_jump(c, 0x8e56a9u); return;
}
__attribute__((noinline)) void fn_008e56a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008e56a9 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008e56ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008e56ae POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008e56af MOV dword ptr FS:[0x0],ECX */
    {   /* 008e56b6 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008e56b9 RET */
}
__attribute__((noinline)) void fn_008e56c0(X86 *RECOMP_CTX c) {
    {   /* 008e56c0 SUB ESP,0x10 */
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
    c->r[2] = rd32(0xacf828u);  /* 008e56c3 MOV EDX,dword ptr [0xacf828] */
    c->r[1] = rd32(0xacf820u);  /* 008e56c9 MOV ECX,dword ptr [0xacf820] */
    c->r[0] = rd32(0xacf824u);  /* 008e56cf MOV EAX,dword ptr [0xacf824] */
    {   /* 008e56d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 008e56d5 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[6] + 0x208u));  /* 008e56d9 MOV ESI,dword ptr [ESI + 0x208] */
    {   /* 008e56df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 008e56e0 MOV EDI,dword ptr [ESI + 0x24] */
    {   /* 008e56e3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 008e56e5 MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32(0xacf82cu);  /* 008e56e9 MOV EDX,dword ptr [0xacf82c] */
    if (c->eflags_zf) { c->eip = 0x8e56efu; recomp_jump(c, 0x8e56fdu); return; }  /* 008e56ef JE 0x8e56fd */
    c->eip = 0x8e56efu; recomp_jump(c, 0x8e56f1u); return;
}
__attribute__((noinline)) void fn_008e56f1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 008e56f1 MOV dword ptr [ESP + 0x8],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 008e56f9 MOV ECX,dword ptr [ESP + 0x8] */
    c->eip = 0x8e56f9u; recomp_jump(c, 0x8e56fdu); return;
}
__attribute__((noinline)) void fn_008e56fd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 008e56fd MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 008e5701 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5703u; recomp_jump(c, 0x8e5711u); return; }  /* 008e5703 JE 0x8e5711 */
    c->eip = 0x8e5703u; recomp_jump(c, 0x8e5705u); return;
}
__attribute__((noinline)) void fn_008e5705(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f800000u));  /* 008e5705 MOV dword ptr [ESP + 0xc],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008e570d MOV EAX,dword ptr [ESP + 0xc] */
    c->eip = 0x8e570du; recomp_jump(c, 0x8e5711u); return;
}
__attribute__((noinline)) void fn_008e5711(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 008e5711 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 008e5715 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8e5717u; recomp_jump(c, 0x8e5725u); return; }  /* 008e5717 JE 0x8e5725 */
    c->eip = 0x8e5717u; recomp_jump(c, 0x8e5719u); return;
}
__attribute__((noinline)) void fn_008e5719(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x134u));  /* 008e5719 MOV ESI,dword ptr [ESI + 0x134] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008e571f MOV dword ptr [ESP + 0x10],ESI */
    c->eip = 0x8e5723u; recomp_jump(c, 0x8e572du); return;  /* 008e5723 JMP 0x8e572d */
}
__attribute__((noinline)) void fn_008e5725(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x41f00000u));  /* 008e5725 MOV dword ptr [ESP + 0x10],0x41f00000 */
    c->eip = 0x8e5725u; recomp_jump(c, 0x8e572du); return;
}
__attribute__((noinline)) void fn_008e572d(X86 *RECOMP_CTX c) {
    {   /* 008e572d SUB ESP,0x10 */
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
    c->r[6] = c->r[4];  /* 008e5730 MOV ESI,ESP */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 008e5732 MOV dword ptr [ESI],ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 008e5734 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 008e5737 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 008e573b MOV dword ptr [ESI + 0x8],EAX */
    {   /* 008e573e PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 008e5740 MOV dword ptr [ESI + 0xc],EDX */
    {   /* 008e5743 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8e5748u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8e5743u; recomp_jump(c, 0x8e5748u); return;
}
__attribute__((noinline)) void fn_008e5748(X86 *RECOMP_CTX c) {
    {   /* 008e5748 ADD ESP,0x14 */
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
    {   /* 008e574b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008e574c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008e574d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 008e5750 RET 0xc */
}
bool unit_008e4750(X86* c, uint32_t va) {
    switch (va) {
    case 0x8e4750: fn_008e4750(c); return true;
    case 0x8e4753: fn_008e4753(c); return true;
    case 0x8e4760: fn_008e4760(c); return true;
    case 0x8e4765: fn_008e4765(c); return true;
    case 0x8e476a: fn_008e476a(c); return true;
    case 0x8e476d: fn_008e476d(c); return true;
    case 0x8e4779: fn_008e4779(c); return true;
    case 0x8e477e: fn_008e477e(c); return true;
    case 0x8e4783: fn_008e4783(c); return true;
    case 0x8e4786: fn_008e4786(c); return true;
    case 0x8e4793: fn_008e4793(c); return true;
    case 0x8e4798: fn_008e4798(c); return true;
    case 0x8e479d: fn_008e479d(c); return true;
    case 0x8e47a0: fn_008e47a0(c); return true;
    case 0x8e47ad: fn_008e47ad(c); return true;
    case 0x8e47b2: fn_008e47b2(c); return true;
    case 0x8e47b7: fn_008e47b7(c); return true;
    case 0x8e47ba: fn_008e47ba(c); return true;
    case 0x8e47c6: fn_008e47c6(c); return true;
    case 0x8e47cb: fn_008e47cb(c); return true;
    case 0x8e47d0: fn_008e47d0(c); return true;
    case 0x8e47d3: fn_008e47d3(c); return true;
    case 0x8e47df: fn_008e47df(c); return true;
    case 0x8e47f3: fn_008e47f3(c); return true;
    case 0x8e47f8: fn_008e47f8(c); return true;
    case 0x8e47ff: fn_008e47ff(c); return true;
    case 0x8e480d: fn_008e480d(c); return true;
    case 0x8e4810: fn_008e4810(c); return true;
    case 0x8e481a: fn_008e481a(c); return true;
    case 0x8e4824: fn_008e4824(c); return true;
    case 0x8e4832: fn_008e4832(c); return true;
    case 0x8e4836: fn_008e4836(c); return true;
    case 0x8e483b: fn_008e483b(c); return true;
    case 0x8e4842: fn_008e4842(c); return true;
    case 0x8e484c: fn_008e484c(c); return true;
    case 0x8e484f: fn_008e484f(c); return true;
    case 0x8e485c: fn_008e485c(c); return true;
    case 0x8e486d: fn_008e486d(c); return true;
    case 0x8e4872: fn_008e4872(c); return true;
    case 0x8e487d: fn_008e487d(c); return true;
    case 0x8e488c: fn_008e488c(c); return true;
    case 0x8e4896: fn_008e4896(c); return true;
    case 0x8e48a4: fn_008e48a4(c); return true;
    case 0x8e48a8: fn_008e48a8(c); return true;
    case 0x8e48ad: fn_008e48ad(c); return true;
    case 0x8e48b4: fn_008e48b4(c); return true;
    case 0x8e48be: fn_008e48be(c); return true;
    case 0x8e48c1: fn_008e48c1(c); return true;
    case 0x8e48ce: fn_008e48ce(c); return true;
    case 0x8e48df: fn_008e48df(c); return true;
    case 0x8e48e4: fn_008e48e4(c); return true;
    case 0x8e48f0: fn_008e48f0(c); return true;
    case 0x8e48ff: fn_008e48ff(c); return true;
    case 0x8e490d: fn_008e490d(c); return true;
    case 0x8e4911: fn_008e4911(c); return true;
    case 0x8e491b: fn_008e491b(c); return true;
    case 0x8e491f: fn_008e491f(c); return true;
    case 0x8e4923: fn_008e4923(c); return true;
    case 0x8e492b: fn_008e492b(c); return true;
    case 0x8e4932: fn_008e4932(c); return true;
    case 0x8e493c: fn_008e493c(c); return true;
    case 0x8e494a: fn_008e494a(c); return true;
    case 0x8e494e: fn_008e494e(c); return true;
    case 0x8e4958: fn_008e4958(c); return true;
    case 0x8e495c: fn_008e495c(c); return true;
    case 0x8e4960: fn_008e4960(c); return true;
    case 0x8e4968: fn_008e4968(c); return true;
    case 0x8e496f: fn_008e496f(c); return true;
    case 0x8e4979: fn_008e4979(c); return true;
    case 0x8e4981: fn_008e4981(c); return true;
    case 0x8e4986: fn_008e4986(c); return true;
    case 0x8e4989: fn_008e4989(c); return true;
    case 0x8e4998: fn_008e4998(c); return true;
    case 0x8e499d: fn_008e499d(c); return true;
    case 0x8e49a2: fn_008e49a2(c); return true;
    case 0x8e49a5: fn_008e49a5(c); return true;
    case 0x8e49b2: fn_008e49b2(c); return true;
    case 0x8e49b7: fn_008e49b7(c); return true;
    case 0x8e49bc: fn_008e49bc(c); return true;
    case 0x8e49bf: fn_008e49bf(c); return true;
    case 0x8e49cc: fn_008e49cc(c); return true;
    case 0x8e49d1: fn_008e49d1(c); return true;
    case 0x8e49d6: fn_008e49d6(c); return true;
    case 0x8e49d9: fn_008e49d9(c); return true;
    case 0x8e49e5: fn_008e49e5(c); return true;
    case 0x8e49ea: fn_008e49ea(c); return true;
    case 0x8e49ef: fn_008e49ef(c); return true;
    case 0x8e49f2: fn_008e49f2(c); return true;
    case 0x8e49ff: fn_008e49ff(c); return true;
    case 0x8e4a04: fn_008e4a04(c); return true;
    case 0x8e4a09: fn_008e4a09(c); return true;
    case 0x8e4a0c: fn_008e4a0c(c); return true;
    case 0x8e4a19: fn_008e4a19(c); return true;
    case 0x8e4a1e: fn_008e4a1e(c); return true;
    case 0x8e4a23: fn_008e4a23(c); return true;
    case 0x8e4a26: fn_008e4a26(c); return true;
    case 0x8e4a32: fn_008e4a32(c); return true;
    case 0x8e4a37: fn_008e4a37(c); return true;
    case 0x8e4a3c: fn_008e4a3c(c); return true;
    case 0x8e4a3f: fn_008e4a3f(c); return true;
    case 0x8e4a4b: fn_008e4a4b(c); return true;
    case 0x8e4a61: fn_008e4a61(c); return true;
    case 0x8e4a66: fn_008e4a66(c); return true;
    case 0x8e4a6d: fn_008e4a6d(c); return true;
    case 0x8e4a7e: fn_008e4a7e(c); return true;
    case 0x8e4a85: fn_008e4a85(c); return true;
    case 0x8e4aa0: fn_008e4aa0(c); return true;
    case 0x8e4adb: fn_008e4adb(c); return true;
    case 0x8e4ae5: fn_008e4ae5(c); return true;
    case 0x8e4ae8: fn_008e4ae8(c); return true;
    case 0x8e4af1: fn_008e4af1(c); return true;
    case 0x8e4afb: fn_008e4afb(c); return true;
    case 0x8e4b04: fn_008e4b04(c); return true;
    case 0x8e4b11: fn_008e4b11(c); return true;
    case 0x8e4b1e: fn_008e4b1e(c); return true;
    case 0x8e4b2f: fn_008e4b2f(c); return true;
    case 0x8e4b34: fn_008e4b34(c); return true;
    case 0x8e4b3f: fn_008e4b3f(c); return true;
    case 0x8e4b4e: fn_008e4b4e(c); return true;
    case 0x8e4b5c: fn_008e4b5c(c); return true;
    case 0x8e4b60: fn_008e4b60(c); return true;
    case 0x8e4b6a: fn_008e4b6a(c); return true;
    case 0x8e4b6e: fn_008e4b6e(c); return true;
    case 0x8e4b72: fn_008e4b72(c); return true;
    case 0x8e4b7a: fn_008e4b7a(c); return true;
    case 0x8e4b81: fn_008e4b81(c); return true;
    case 0x8e4b8b: fn_008e4b8b(c); return true;
    case 0x8e4b99: fn_008e4b99(c); return true;
    case 0x8e4b9d: fn_008e4b9d(c); return true;
    case 0x8e4ba7: fn_008e4ba7(c); return true;
    case 0x8e4bab: fn_008e4bab(c); return true;
    case 0x8e4baf: fn_008e4baf(c); return true;
    case 0x8e4bb7: fn_008e4bb7(c); return true;
    case 0x8e4bbe: fn_008e4bbe(c); return true;
    case 0x8e4bc8: fn_008e4bc8(c); return true;
    case 0x8e4bcd: fn_008e4bcd(c); return true;
    case 0x8e4bd2: fn_008e4bd2(c); return true;
    case 0x8e4bd5: fn_008e4bd5(c); return true;
    case 0x8e4be1: fn_008e4be1(c); return true;
    case 0x8e4be6: fn_008e4be6(c); return true;
    case 0x8e4beb: fn_008e4beb(c); return true;
    case 0x8e4bee: fn_008e4bee(c); return true;
    case 0x8e4bfa: fn_008e4bfa(c); return true;
    case 0x8e4bff: fn_008e4bff(c); return true;
    case 0x8e4c04: fn_008e4c04(c); return true;
    case 0x8e4c07: fn_008e4c07(c); return true;
    case 0x8e4c14: fn_008e4c14(c); return true;
    case 0x8e4c19: fn_008e4c19(c); return true;
    case 0x8e4c1e: fn_008e4c1e(c); return true;
    case 0x8e4c21: fn_008e4c21(c); return true;
    case 0x8e4c2e: fn_008e4c2e(c); return true;
    case 0x8e4c33: fn_008e4c33(c); return true;
    case 0x8e4c38: fn_008e4c38(c); return true;
    case 0x8e4c3b: fn_008e4c3b(c); return true;
    case 0x8e4c48: fn_008e4c48(c); return true;
    case 0x8e4c4d: fn_008e4c4d(c); return true;
    case 0x8e4c52: fn_008e4c52(c); return true;
    case 0x8e4c55: fn_008e4c55(c); return true;
    case 0x8e4c61: fn_008e4c61(c); return true;
    case 0x8e4c7d: fn_008e4c7d(c); return true;
    case 0x8e4c82: fn_008e4c82(c); return true;
    case 0x8e4c89: fn_008e4c89(c); return true;
    case 0x8e4c97: fn_008e4c97(c); return true;
    case 0x8e4c9a: fn_008e4c9a(c); return true;
    case 0x8e4ca0: fn_008e4ca0(c); return true;
    case 0x8e4caa: fn_008e4caa(c); return true;
    case 0x8e4cbc: fn_008e4cbc(c); return true;
    case 0x8e4cc0: fn_008e4cc0(c); return true;
    case 0x8e4cc5: fn_008e4cc5(c); return true;
    case 0x8e4ccc: fn_008e4ccc(c); return true;
    case 0x8e4cd6: fn_008e4cd6(c); return true;
    case 0x8e4cd9: fn_008e4cd9(c); return true;
    case 0x8e4ce6: fn_008e4ce6(c); return true;
    case 0x8e4cf7: fn_008e4cf7(c); return true;
    case 0x8e4cfc: fn_008e4cfc(c); return true;
    case 0x8e4d07: fn_008e4d07(c); return true;
    case 0x8e4d16: fn_008e4d16(c); return true;
    case 0x8e4d24: fn_008e4d24(c); return true;
    case 0x8e4d28: fn_008e4d28(c); return true;
    case 0x8e4d32: fn_008e4d32(c); return true;
    case 0x8e4d36: fn_008e4d36(c); return true;
    case 0x8e4d3a: fn_008e4d3a(c); return true;
    case 0x8e4d42: fn_008e4d42(c); return true;
    case 0x8e4d49: fn_008e4d49(c); return true;
    case 0x8e4d53: fn_008e4d53(c); return true;
    case 0x8e4d61: fn_008e4d61(c); return true;
    case 0x8e4d65: fn_008e4d65(c); return true;
    case 0x8e4d6f: fn_008e4d6f(c); return true;
    case 0x8e4d73: fn_008e4d73(c); return true;
    case 0x8e4d77: fn_008e4d77(c); return true;
    case 0x8e4d7f: fn_008e4d7f(c); return true;
    case 0x8e4d86: fn_008e4d86(c); return true;
    case 0x8e4d90: fn_008e4d90(c); return true;
    case 0x8e4d95: fn_008e4d95(c); return true;
    case 0x8e4d9a: fn_008e4d9a(c); return true;
    case 0x8e4d9d: fn_008e4d9d(c); return true;
    case 0x8e4da9: fn_008e4da9(c); return true;
    case 0x8e4dae: fn_008e4dae(c); return true;
    case 0x8e4db3: fn_008e4db3(c); return true;
    case 0x8e4db6: fn_008e4db6(c); return true;
    case 0x8e4dc2: fn_008e4dc2(c); return true;
    case 0x8e4dc7: fn_008e4dc7(c); return true;
    case 0x8e4dcc: fn_008e4dcc(c); return true;
    case 0x8e4dcf: fn_008e4dcf(c); return true;
    case 0x8e4ddc: fn_008e4ddc(c); return true;
    case 0x8e4de1: fn_008e4de1(c); return true;
    case 0x8e4de6: fn_008e4de6(c); return true;
    case 0x8e4de9: fn_008e4de9(c); return true;
    case 0x8e4df6: fn_008e4df6(c); return true;
    case 0x8e4dfb: fn_008e4dfb(c); return true;
    case 0x8e4e00: fn_008e4e00(c); return true;
    case 0x8e4e03: fn_008e4e03(c); return true;
    case 0x8e4e10: fn_008e4e10(c); return true;
    case 0x8e4e15: fn_008e4e15(c); return true;
    case 0x8e4e1a: fn_008e4e1a(c); return true;
    case 0x8e4e1d: fn_008e4e1d(c); return true;
    case 0x8e4e29: fn_008e4e29(c); return true;
    case 0x8e4e45: fn_008e4e45(c); return true;
    case 0x8e4e4a: fn_008e4e4a(c); return true;
    case 0x8e4e51: fn_008e4e51(c); return true;
    case 0x8e4e5f: fn_008e4e5f(c); return true;
    case 0x8e4e62: fn_008e4e62(c); return true;
    case 0x8e4e68: fn_008e4e68(c); return true;
    case 0x8e4e72: fn_008e4e72(c); return true;
    case 0x8e4e84: fn_008e4e84(c); return true;
    case 0x8e4e88: fn_008e4e88(c); return true;
    case 0x8e4e8d: fn_008e4e8d(c); return true;
    case 0x8e4e94: fn_008e4e94(c); return true;
    case 0x8e4e9e: fn_008e4e9e(c); return true;
    case 0x8e4ea1: fn_008e4ea1(c); return true;
    case 0x8e4eae: fn_008e4eae(c); return true;
    case 0x8e4ebf: fn_008e4ebf(c); return true;
    case 0x8e4ec4: fn_008e4ec4(c); return true;
    case 0x8e4ecf: fn_008e4ecf(c); return true;
    case 0x8e4ede: fn_008e4ede(c); return true;
    case 0x8e4eec: fn_008e4eec(c); return true;
    case 0x8e4ef0: fn_008e4ef0(c); return true;
    case 0x8e4efa: fn_008e4efa(c); return true;
    case 0x8e4efe: fn_008e4efe(c); return true;
    case 0x8e4f02: fn_008e4f02(c); return true;
    case 0x8e4f0a: fn_008e4f0a(c); return true;
    case 0x8e4f11: fn_008e4f11(c); return true;
    case 0x8e4f1b: fn_008e4f1b(c); return true;
    case 0x8e4f29: fn_008e4f29(c); return true;
    case 0x8e4f2d: fn_008e4f2d(c); return true;
    case 0x8e4f37: fn_008e4f37(c); return true;
    case 0x8e4f3b: fn_008e4f3b(c); return true;
    case 0x8e4f3f: fn_008e4f3f(c); return true;
    case 0x8e4f47: fn_008e4f47(c); return true;
    case 0x8e4f4e: fn_008e4f4e(c); return true;
    case 0x8e4f58: fn_008e4f58(c); return true;
    case 0x8e4f5d: fn_008e4f5d(c); return true;
    case 0x8e4f62: fn_008e4f62(c); return true;
    case 0x8e4f65: fn_008e4f65(c); return true;
    case 0x8e4f72: fn_008e4f72(c); return true;
    case 0x8e4f77: fn_008e4f77(c); return true;
    case 0x8e4f7c: fn_008e4f7c(c); return true;
    case 0x8e4f7f: fn_008e4f7f(c); return true;
    case 0x8e4f8c: fn_008e4f8c(c); return true;
    case 0x8e4f91: fn_008e4f91(c); return true;
    case 0x8e4f96: fn_008e4f96(c); return true;
    case 0x8e4f99: fn_008e4f99(c); return true;
    case 0x8e4fa6: fn_008e4fa6(c); return true;
    case 0x8e4fab: fn_008e4fab(c); return true;
    case 0x8e4fb0: fn_008e4fb0(c); return true;
    case 0x8e4fb3: fn_008e4fb3(c); return true;
    case 0x8e4fbf: fn_008e4fbf(c); return true;
    case 0x8e4fc4: fn_008e4fc4(c); return true;
    case 0x8e4fc9: fn_008e4fc9(c); return true;
    case 0x8e4fcc: fn_008e4fcc(c); return true;
    case 0x8e4fd9: fn_008e4fd9(c); return true;
    case 0x8e4fde: fn_008e4fde(c); return true;
    case 0x8e4fe3: fn_008e4fe3(c); return true;
    case 0x8e4fe6: fn_008e4fe6(c); return true;
    case 0x8e4ff3: fn_008e4ff3(c); return true;
    case 0x8e4ff8: fn_008e4ff8(c); return true;
    case 0x8e4ffd: fn_008e4ffd(c); return true;
    case 0x8e5000: fn_008e5000(c); return true;
    case 0x8e500c: fn_008e500c(c); return true;
    case 0x8e5011: fn_008e5011(c); return true;
    case 0x8e5016: fn_008e5016(c); return true;
    case 0x8e5019: fn_008e5019(c); return true;
    case 0x8e5025: fn_008e5025(c); return true;
    case 0x8e5041: fn_008e5041(c); return true;
    case 0x8e5046: fn_008e5046(c); return true;
    case 0x8e504d: fn_008e504d(c); return true;
    case 0x8e505b: fn_008e505b(c); return true;
    case 0x8e505e: fn_008e505e(c); return true;
    case 0x8e506c: fn_008e506c(c); return true;
    case 0x8e5070: fn_008e5070(c); return true;
    case 0x8e507a: fn_008e507a(c); return true;
    case 0x8e507e: fn_008e507e(c); return true;
    case 0x8e5082: fn_008e5082(c); return true;
    case 0x8e508a: fn_008e508a(c); return true;
    case 0x8e5091: fn_008e5091(c); return true;
    case 0x8e509b: fn_008e509b(c); return true;
    case 0x8e50a9: fn_008e50a9(c); return true;
    case 0x8e50ad: fn_008e50ad(c); return true;
    case 0x8e50b7: fn_008e50b7(c); return true;
    case 0x8e50bb: fn_008e50bb(c); return true;
    case 0x8e50bf: fn_008e50bf(c); return true;
    case 0x8e50c7: fn_008e50c7(c); return true;
    case 0x8e50ce: fn_008e50ce(c); return true;
    case 0x8e50d8: fn_008e50d8(c); return true;
    case 0x8e50dd: fn_008e50dd(c); return true;
    case 0x8e50e2: fn_008e50e2(c); return true;
    case 0x8e50e5: fn_008e50e5(c); return true;
    case 0x8e50f1: fn_008e50f1(c); return true;
    case 0x8e50f6: fn_008e50f6(c); return true;
    case 0x8e50fb: fn_008e50fb(c); return true;
    case 0x8e50fe: fn_008e50fe(c); return true;
    case 0x8e510a: fn_008e510a(c); return true;
    case 0x8e510f: fn_008e510f(c); return true;
    case 0x8e5114: fn_008e5114(c); return true;
    case 0x8e5117: fn_008e5117(c); return true;
    case 0x8e5123: fn_008e5123(c); return true;
    case 0x8e5128: fn_008e5128(c); return true;
    case 0x8e512d: fn_008e512d(c); return true;
    case 0x8e5130: fn_008e5130(c); return true;
    case 0x8e513c: fn_008e513c(c); return true;
    case 0x8e5141: fn_008e5141(c); return true;
    case 0x8e5146: fn_008e5146(c); return true;
    case 0x8e5149: fn_008e5149(c); return true;
    case 0x8e5155: fn_008e5155(c); return true;
    case 0x8e516d: fn_008e516d(c); return true;
    case 0x8e5172: fn_008e5172(c); return true;
    case 0x8e5179: fn_008e5179(c); return true;
    case 0x8e5187: fn_008e5187(c); return true;
    case 0x8e518a: fn_008e518a(c); return true;
    case 0x8e5198: fn_008e5198(c); return true;
    case 0x8e519c: fn_008e519c(c); return true;
    case 0x8e51a6: fn_008e51a6(c); return true;
    case 0x8e51aa: fn_008e51aa(c); return true;
    case 0x8e51ae: fn_008e51ae(c); return true;
    case 0x8e51b6: fn_008e51b6(c); return true;
    case 0x8e51bd: fn_008e51bd(c); return true;
    case 0x8e51c7: fn_008e51c7(c); return true;
    case 0x8e51d5: fn_008e51d5(c); return true;
    case 0x8e51d9: fn_008e51d9(c); return true;
    case 0x8e51e3: fn_008e51e3(c); return true;
    case 0x8e51e7: fn_008e51e7(c); return true;
    case 0x8e51eb: fn_008e51eb(c); return true;
    case 0x8e51f3: fn_008e51f3(c); return true;
    case 0x8e51fa: fn_008e51fa(c); return true;
    case 0x8e5204: fn_008e5204(c); return true;
    case 0x8e520a: fn_008e520a(c); return true;
    case 0x8e520f: fn_008e520f(c); return true;
    case 0x8e5212: fn_008e5212(c); return true;
    case 0x8e521e: fn_008e521e(c); return true;
    case 0x8e5223: fn_008e5223(c); return true;
    case 0x8e5228: fn_008e5228(c); return true;
    case 0x8e522b: fn_008e522b(c); return true;
    case 0x8e5237: fn_008e5237(c); return true;
    case 0x8e523c: fn_008e523c(c); return true;
    case 0x8e5241: fn_008e5241(c); return true;
    case 0x8e5244: fn_008e5244(c); return true;
    case 0x8e5250: fn_008e5250(c); return true;
    case 0x8e5255: fn_008e5255(c); return true;
    case 0x8e525a: fn_008e525a(c); return true;
    case 0x8e525d: fn_008e525d(c); return true;
    case 0x8e5269: fn_008e5269(c); return true;
    case 0x8e526e: fn_008e526e(c); return true;
    case 0x8e5273: fn_008e5273(c); return true;
    case 0x8e5276: fn_008e5276(c); return true;
    case 0x8e5282: fn_008e5282(c); return true;
    case 0x8e529e: fn_008e529e(c); return true;
    case 0x8e52a3: fn_008e52a3(c); return true;
    case 0x8e52a8: fn_008e52a8(c); return true;
    case 0x8e52b9: fn_008e52b9(c); return true;
    case 0x8e52c0: fn_008e52c0(c); return true;
    case 0x8e52e0: fn_008e52e0(c); return true;
    case 0x8e5318: fn_008e5318(c); return true;
    case 0x8e5322: fn_008e5322(c); return true;
    case 0x8e5325: fn_008e5325(c); return true;
    case 0x8e5335: fn_008e5335(c); return true;
    case 0x8e5339: fn_008e5339(c); return true;
    case 0x8e5343: fn_008e5343(c); return true;
    case 0x8e5347: fn_008e5347(c); return true;
    case 0x8e534b: fn_008e534b(c); return true;
    case 0x8e5353: fn_008e5353(c); return true;
    case 0x8e535a: fn_008e535a(c); return true;
    case 0x8e5364: fn_008e5364(c); return true;
    case 0x8e5372: fn_008e5372(c); return true;
    case 0x8e5376: fn_008e5376(c); return true;
    case 0x8e5380: fn_008e5380(c); return true;
    case 0x8e5384: fn_008e5384(c); return true;
    case 0x8e5388: fn_008e5388(c); return true;
    case 0x8e5390: fn_008e5390(c); return true;
    case 0x8e5397: fn_008e5397(c); return true;
    case 0x8e53a1: fn_008e53a1(c); return true;
    case 0x8e53a6: fn_008e53a6(c); return true;
    case 0x8e53ab: fn_008e53ab(c); return true;
    case 0x8e53ae: fn_008e53ae(c); return true;
    case 0x8e53ba: fn_008e53ba(c); return true;
    case 0x8e53bf: fn_008e53bf(c); return true;
    case 0x8e53c4: fn_008e53c4(c); return true;
    case 0x8e53c7: fn_008e53c7(c); return true;
    case 0x8e53d3: fn_008e53d3(c); return true;
    case 0x8e53d8: fn_008e53d8(c); return true;
    case 0x8e53dd: fn_008e53dd(c); return true;
    case 0x8e53e0: fn_008e53e0(c); return true;
    case 0x8e53ed: fn_008e53ed(c); return true;
    case 0x8e53f2: fn_008e53f2(c); return true;
    case 0x8e53f7: fn_008e53f7(c); return true;
    case 0x8e53fa: fn_008e53fa(c); return true;
    case 0x8e5407: fn_008e5407(c); return true;
    case 0x8e540c: fn_008e540c(c); return true;
    case 0x8e5411: fn_008e5411(c); return true;
    case 0x8e5414: fn_008e5414(c); return true;
    case 0x8e5421: fn_008e5421(c); return true;
    case 0x8e5439: fn_008e5439(c); return true;
    case 0x8e543e: fn_008e543e(c); return true;
    case 0x8e5445: fn_008e5445(c); return true;
    case 0x8e5453: fn_008e5453(c); return true;
    case 0x8e5456: fn_008e5456(c); return true;
    case 0x8e5464: fn_008e5464(c); return true;
    case 0x8e5468: fn_008e5468(c); return true;
    case 0x8e5472: fn_008e5472(c); return true;
    case 0x8e5476: fn_008e5476(c); return true;
    case 0x8e547a: fn_008e547a(c); return true;
    case 0x8e5482: fn_008e5482(c); return true;
    case 0x8e5489: fn_008e5489(c); return true;
    case 0x8e5493: fn_008e5493(c); return true;
    case 0x8e54a1: fn_008e54a1(c); return true;
    case 0x8e54a5: fn_008e54a5(c); return true;
    case 0x8e54af: fn_008e54af(c); return true;
    case 0x8e54b3: fn_008e54b3(c); return true;
    case 0x8e54b7: fn_008e54b7(c); return true;
    case 0x8e54bf: fn_008e54bf(c); return true;
    case 0x8e54c6: fn_008e54c6(c); return true;
    case 0x8e54d0: fn_008e54d0(c); return true;
    case 0x8e54d5: fn_008e54d5(c); return true;
    case 0x8e54da: fn_008e54da(c); return true;
    case 0x8e54dd: fn_008e54dd(c); return true;
    case 0x8e54e9: fn_008e54e9(c); return true;
    case 0x8e54ee: fn_008e54ee(c); return true;
    case 0x8e54f3: fn_008e54f3(c); return true;
    case 0x8e54f6: fn_008e54f6(c); return true;
    case 0x8e5502: fn_008e5502(c); return true;
    case 0x8e5507: fn_008e5507(c); return true;
    case 0x8e550c: fn_008e550c(c); return true;
    case 0x8e550f: fn_008e550f(c); return true;
    case 0x8e551c: fn_008e551c(c); return true;
    case 0x8e5521: fn_008e5521(c); return true;
    case 0x8e5526: fn_008e5526(c); return true;
    case 0x8e5529: fn_008e5529(c); return true;
    case 0x8e5536: fn_008e5536(c); return true;
    case 0x8e553b: fn_008e553b(c); return true;
    case 0x8e5540: fn_008e5540(c); return true;
    case 0x8e5543: fn_008e5543(c); return true;
    case 0x8e5550: fn_008e5550(c); return true;
    case 0x8e5568: fn_008e5568(c); return true;
    case 0x8e556d: fn_008e556d(c); return true;
    case 0x8e5574: fn_008e5574(c); return true;
    case 0x8e5582: fn_008e5582(c); return true;
    case 0x8e5585: fn_008e5585(c); return true;
    case 0x8e5593: fn_008e5593(c); return true;
    case 0x8e5597: fn_008e5597(c); return true;
    case 0x8e55a1: fn_008e55a1(c); return true;
    case 0x8e55a5: fn_008e55a5(c); return true;
    case 0x8e55a9: fn_008e55a9(c); return true;
    case 0x8e55b1: fn_008e55b1(c); return true;
    case 0x8e55b8: fn_008e55b8(c); return true;
    case 0x8e55c2: fn_008e55c2(c); return true;
    case 0x8e55d0: fn_008e55d0(c); return true;
    case 0x8e55d4: fn_008e55d4(c); return true;
    case 0x8e55de: fn_008e55de(c); return true;
    case 0x8e55e2: fn_008e55e2(c); return true;
    case 0x8e55e6: fn_008e55e6(c); return true;
    case 0x8e55ee: fn_008e55ee(c); return true;
    case 0x8e55f5: fn_008e55f5(c); return true;
    case 0x8e55ff: fn_008e55ff(c); return true;
    case 0x8e5606: fn_008e5606(c); return true;
    case 0x8e560b: fn_008e560b(c); return true;
    case 0x8e560e: fn_008e560e(c); return true;
    case 0x8e561a: fn_008e561a(c); return true;
    case 0x8e561f: fn_008e561f(c); return true;
    case 0x8e5624: fn_008e5624(c); return true;
    case 0x8e5627: fn_008e5627(c); return true;
    case 0x8e5633: fn_008e5633(c); return true;
    case 0x8e5638: fn_008e5638(c); return true;
    case 0x8e563d: fn_008e563d(c); return true;
    case 0x8e5640: fn_008e5640(c); return true;
    case 0x8e564d: fn_008e564d(c); return true;
    case 0x8e5652: fn_008e5652(c); return true;
    case 0x8e5657: fn_008e5657(c); return true;
    case 0x8e565a: fn_008e565a(c); return true;
    case 0x8e5667: fn_008e5667(c); return true;
    case 0x8e566c: fn_008e566c(c); return true;
    case 0x8e5671: fn_008e5671(c); return true;
    case 0x8e5674: fn_008e5674(c); return true;
    case 0x8e5681: fn_008e5681(c); return true;
    case 0x8e56a2: fn_008e56a2(c); return true;
    case 0x8e56a9: fn_008e56a9(c); return true;
    case 0x8e56c0: fn_008e56c0(c); return true;
    case 0x8e56f1: fn_008e56f1(c); return true;
    case 0x8e56fd: fn_008e56fd(c); return true;
    case 0x8e5705: fn_008e5705(c); return true;
    case 0x8e5711: fn_008e5711(c); return true;
    case 0x8e5719: fn_008e5719(c); return true;
    case 0x8e5725: fn_008e5725(c); return true;
    case 0x8e572d: fn_008e572d(c); return true;
    case 0x8e5748: fn_008e5748(c); return true;
    default: return false;
    }
}
