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
__attribute__((noinline)) void fn_0055c576(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055c576 MOV ECX,ESI */
    {   /* 0055c578 CALL 0x5d7ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c57du);
        recomp_call(c, 0x5d7ca0u);
    }
    c->eip = 0x55c578u; recomp_jump(c, 0x55c57du); return;
}
__attribute__((noinline)) void fn_0055c57d(X86 *RECOMP_CTX c) {
    {   /* 0055c57d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c57fu; recomp_jump(c, 0x55c8edu); return; }  /* 0055c57f JE 0x55c8ed */
    c->eip = 0x55c57fu; recomp_jump(c, 0x55c585u); return;
}
__attribute__((noinline)) void fn_0055c585(X86 *RECOMP_CTX c) {
    {   /* 0055c585 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055c586 MOV ECX,ESI */
    wr8((c->r[4] + 0xau), (uint8_t)(0x0u));  /* 0055c588 MOV byte ptr [ESP + 0xa],0x0 */
    {   /* 0055c58d CALL 0x5d7ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c592u);
        recomp_call(c, 0x5d7ca0u);
    }
    c->eip = 0x55c58du; recomp_jump(c, 0x55c592u); return;
}
__attribute__((noinline)) void fn_0055c592(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055c592 MOV EDI,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0055c594 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055c596 MOV ECX,EDI */
    {   /* 0055c598 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c59eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c598u; recomp_jump(c, 0x55c59eu); return;
}
__attribute__((noinline)) void fn_0055c59e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0055c59e MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0055c5a0 MOV dword ptr [ESP + 0x10],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0055c5a4 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0055c5a7 MOV dword ptr [ESP + 0x14],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0055c5ab MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = c->r[7];  /* 0055c5ae MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0055c5b0 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0055c5b4 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c5b9u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x55c5b4u; recomp_jump(c, 0x55c5b9u); return;
}
__attribute__((noinline)) void fn_0055c5b9(X86 *RECOMP_CTX c) {
    {   /* 0055c5b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c5bbu; recomp_jump(c, 0x55c5d8u); return; }  /* 0055c5bb JE 0x55c5d8 */
    c->eip = 0x55c5bbu; recomp_jump(c, 0x55c5bdu); return;
}
__attribute__((noinline)) void fn_0055c5bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055c5bd MOV ECX,EDI */
    {   /* 0055c5bf CALL 0x4cdeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c5c4u);
        recomp_call(c, 0x4cdeb0u);
    }
    c->eip = 0x55c5bfu; recomp_jump(c, 0x55c5c4u); return;
}
__attribute__((noinline)) void fn_0055c5c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0055c5c4 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0055c5c6 MOV dword ptr [ESP + 0x10],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0055c5ca MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0055c5cd MOV dword ptr [ESP + 0x14],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0055c5d1 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0055c5d4 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x55c5d4u; recomp_jump(c, 0x55c5d8u); return;
}
__attribute__((noinline)) void fn_0055c5d8(X86 *RECOMP_CTX c) {
    {   /* 0055c5d8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055c5d9 MOV ECX,EDI */
    {   /* 0055c5db CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c5e0u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x55c5dbu; recomp_jump(c, 0x55c5e0u); return;
}
__attribute__((noinline)) void fn_0055c5e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055c5e0 MOV ECX,EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055c5e2 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0055c5e6 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c5ebu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x55c5e6u; recomp_jump(c, 0x55c5ebu); return;
}
__attribute__((noinline)) void fn_0055c5eb(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0055c5eb MOV EBP,EAX */
    {   /* 0055c5ed TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c5efu; recomp_jump(c, 0x55c5feu); return; }  /* 0055c5ef JE 0x55c5fe */
    c->eip = 0x55c5efu; recomp_jump(c, 0x55c5f1u); return;
}
__attribute__((noinline)) void fn_0055c5f1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0055c5f1 MOV ECX,EBP */
    {   /* 0055c5f3 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c5f8u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x55c5f3u; recomp_jump(c, 0x55c5f8u); return;
}
__attribute__((noinline)) void fn_0055c5f8(X86 *RECOMP_CTX c) {
    {   /* 0055c5f8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c5fau; recomp_jump(c, 0x55c5feu); return; }  /* 0055c5fa JNE 0x55c5fe */
    c->eip = 0x55c5fau; recomp_jump(c, 0x55c5fcu); return;
}
__attribute__((noinline)) void fn_0055c5fc(X86 *RECOMP_CTX c) {
    {   /* 0055c5fc XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55c5fcu; recomp_jump(c, 0x55c5feu); return;
}
__attribute__((noinline)) void fn_0055c5fe(X86 *RECOMP_CTX c) {
    {   /* 0055c5fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055c5ff MOV ECX,ESI */
    {   /* 0055c601 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c606u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x55c601u; recomp_jump(c, 0x55c606u); return;
}
__attribute__((noinline)) void fn_0055c606(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055c606 MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0055c608 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 0055c60c CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c611u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x55c60cu; recomp_jump(c, 0x55c611u); return;
}
__attribute__((noinline)) void fn_0055c611(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0055c611 MOV EBX,EAX */
    {   /* 0055c613 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c615u; recomp_jump(c, 0x55c626u); return; }  /* 0055c615 JE 0x55c626 */
    c->eip = 0x55c615u; recomp_jump(c, 0x55c617u); return;
}
__attribute__((noinline)) void fn_0055c617(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0055c617 MOV ECX,EBX */
    {   /* 0055c619 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c61eu);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x55c619u; recomp_jump(c, 0x55c61eu); return;
}
__attribute__((noinline)) void fn_0055c61e(X86 *RECOMP_CTX c) {
    {   /* 0055c61e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c620u; recomp_jump(c, 0x55c6d5u); return; }  /* 0055c620 JNE 0x55c6d5 */
    c->eip = 0x55c620u; recomp_jump(c, 0x55c626u); return;
}
__attribute__((noinline)) void fn_0055c626(X86 *RECOMP_CTX c) {
    {   /* 0055c626 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c628u; recomp_jump(c, 0x55c6ddu); return; }  /* 0055c628 JNE 0x55c6dd */
    c->eip = 0x55c628u; recomp_jump(c, 0x55c62eu); return;
}
__attribute__((noinline)) void fn_0055c62e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0055c62e MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0055c632 CMP dword ptr [ESP + 0x34],ECX */
        uint32_t ad_ = (c->r[4] + 0x34u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c636u; recomp_jump(c, 0x55c6ddu); return; }  /* 0055c636 JNE 0x55c6dd */
    c->eip = 0x55c636u; recomp_jump(c, 0x55c63cu); return;
}
__attribute__((noinline)) void fn_0055c63c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0055c63c MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0055c640 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c642 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c643 CALL 0x55b140 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c648u);
        recomp_call(c, 0x55b140u);
    }
    c->eip = 0x55c643u; recomp_jump(c, 0x55c648u); return;
}
__attribute__((noinline)) void fn_0055c648(X86 *RECOMP_CTX c) {
    {   /* 0055c648 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c64du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55c648u; recomp_jump(c, 0x55c64du); return;
}
__attribute__((noinline)) void fn_0055c64d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c64d MOV EDX,dword ptr [ESI] */
    c->r[5] = c->r[0];  /* 0055c64f MOV EBP,EAX */
    c->r[1] = c->r[6];  /* 0055c651 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0055c653 MOV dword ptr [ESP + 0x14],EBP */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0055c657 MOV byte ptr [ESP + 0x13],0x0 */
    {   /* 0055c65c CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c662u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c65cu; recomp_jump(c, 0x55c662u); return;
}
__attribute__((noinline)) void fn_0055c662(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0055c662 FLD float ptr [ESP + 0x18] */
    {   /* 0055c666 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = c->r[7];  /* 0055c668 MOV ECX,EDI */
    {   /* 0055c66a FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0055c66e FLD float ptr [ESP + 0x1c] */
    {   /* 0055c672 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055c675 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0055c679 FLD float ptr [ESP + 0x20] */
    {   /* 0055c67d FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055c680 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055c684 CALL 0x4cdc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c689u);
        recomp_call(c, 0x4cdc70u);
    }
    c->eip = 0x55c684u; recomp_jump(c, 0x55c689u); return;
}
__attribute__((noinline)) void fn_0055c689(X86 *RECOMP_CTX c) {
    {   /* 0055c689 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c68bu; recomp_jump(c, 0x55c6f8u); return; }  /* 0055c68b JE 0x55c6f8 */
    c->eip = 0x55c68bu; recomp_jump(c, 0x55c68du); return;
}
__attribute__((noinline)) void fn_0055c68d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055c68d MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0055c690 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c692u; recomp_jump(c, 0x55c6f8u); return; }  /* 0055c692 JE 0x55c6f8 */
    c->eip = 0x55c692u; recomp_jump(c, 0x55c694u); return;
}
__attribute__((noinline)) void fn_0055c694(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0055c694 MOV EAX,dword ptr [ECX] */
    {   /* 0055c696 CALL dword ptr [EAX + 0x37c] */
        uint32_t t_ = rd32((c->r[0] + 0x37cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c69cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c696u; recomp_jump(c, 0x55c69cu); return;
}
__attribute__((noinline)) void fn_0055c69c(X86 *RECOMP_CTX c) {
    {   /* 0055c69c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c69eu; recomp_jump(c, 0x55c6f8u); return; }  /* 0055c69e JE 0x55c6f8 */
    c->eip = 0x55c69eu; recomp_jump(c, 0x55c6a0u); return;
}
__attribute__((noinline)) void fn_0055c6a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055c6a0 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0055c6a3 MOV EDX,dword ptr [ECX] */
    {   /* 0055c6a5 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c6a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c6a5u; recomp_jump(c, 0x55c6a8u); return;
}
__attribute__((noinline)) void fn_0055c6a8(X86 *RECOMP_CTX c) {
    {   /* 0055c6a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c6aau; recomp_jump(c, 0x55c6cbu); return; }  /* 0055c6aa JNE 0x55c6cb */
    c->eip = 0x55c6aau; recomp_jump(c, 0x55c6acu); return;
}
__attribute__((noinline)) void fn_0055c6ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055c6ac MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0055c6af MOV EAX,dword ptr [ECX] */
    {   /* 0055c6b1 CALL dword ptr [EAX + 0x37c] */
        uint32_t t_ = rd32((c->r[0] + 0x37cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c6b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c6b1u; recomp_jump(c, 0x55c6b7u); return;
}
__attribute__((noinline)) void fn_0055c6b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0055c6b7 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0055c6b9 MOV dword ptr [ESP + 0x18],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0055c6bd MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0055c6c0 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0055c6c4 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0055c6c7 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x55c6c7u; recomp_jump(c, 0x55c6cbu); return;
}
__attribute__((noinline)) void fn_0055c6cb(X86 *RECOMP_CTX c) {
    c->r[5] = 0xau;  /* 0055c6cb MOV EBP,0xa */
    c->eip = 0x55c6d0u; recomp_jump(c, 0x55c799u); return;  /* 0055c6d0 JMP 0x55c799 */
}
__attribute__((noinline)) void fn_0055c6d5(X86 *RECOMP_CTX c) {
    {   /* 0055c6d5 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x55c6d7u; recomp_jump(c, 0x55c63cu); return; }  /* 0055c6d7 JE 0x55c63c */
    c->eip = 0x55c6d7u; recomp_jump(c, 0x55c6ddu); return;
}
__attribute__((noinline)) void fn_0055c6dd(X86 *RECOMP_CTX c) {
    {   /* 0055c6dd XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55c6ddu; recomp_jump(c, 0x55c6dfu); return;
}
__attribute__((noinline)) void fn_0055c6df(X86 *RECOMP_CTX c) {
    {   /* 0055c6df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055c6e0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055c6e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055c6e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x160u));  /* 0055c6e3 MOV ECX,dword ptr [ESP + 0x160] */
    {   /* 0055c6ea CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x55c6efu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x55c6eau; recomp_jump(c, 0x55c6efu); return;
}
__attribute__((noinline)) void fn_0055c6ef(X86 *RECOMP_CTX c) {
    {   /* 0055c6ef ADD ESP,0x164 */
        uint32_t a_ = c->r[4], b_ = 0x164u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055c6f5 RET 0x4 */
}
__attribute__((noinline)) void fn_0055c6f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0055c6f8 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055c6fa MOV ECX,EDI */
    {   /* 0055c6fc CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c702u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c6fcu; recomp_jump(c, 0x55c702u); return;
}
__attribute__((noinline)) void fn_0055c702(X86 *RECOMP_CTX c) {
    {   /* 0055c702 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 0055c704 MOV ECX,EDI */
    if (c->eflags_zf) { c->eip = 0x55c706u; recomp_jump(c, 0x55c772u); return; }  /* 0055c706 JE 0x55c772 */
    c->eip = 0x55c706u; recomp_jump(c, 0x55c708u); return;
}
__attribute__((noinline)) void fn_0055c708(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055c708 MOV EAX,dword ptr [EDI] */
    {   /* 0055c70a CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c710u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c70au; recomp_jump(c, 0x55c710u); return;
}
__attribute__((noinline)) void fn_0055c710(X86 *RECOMP_CTX c) {
    {   /* 0055c710 CMP EAX,0x9 */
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
    if (!c->eflags_zf) { c->eip = 0x55c713u; recomp_jump(c, 0x55c71cu); return; }  /* 0055c713 JNE 0x55c71c */
    c->eip = 0x55c713u; recomp_jump(c, 0x55c715u); return;
}
__attribute__((noinline)) void fn_0055c715(X86 *RECOMP_CTX c) {
    c->r[5] = 0x5au;  /* 0055c715 MOV EBP,0x5a */
    c->eip = 0x55c71au; recomp_jump(c, 0x55c799u); return;  /* 0055c71a JMP 0x55c799 */
}
__attribute__((noinline)) void fn_0055c71c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c71c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c71e MOV ECX,ESI */
    {   /* 0055c720 CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c726u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c720u; recomp_jump(c, 0x55c726u); return;
}
__attribute__((noinline)) void fn_0055c726(X86 *RECOMP_CTX c) {
    {   /* 0055c726 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x55c729u; recomp_jump(c, 0x55c732u); return; }  /* 0055c729 JNE 0x55c732 */
    c->eip = 0x55c729u; recomp_jump(c, 0x55c72bu); return;
}
__attribute__((noinline)) void fn_0055c72b(X86 *RECOMP_CTX c) {
    c->r[5] = 0xc8u;  /* 0055c72b MOV EBP,0xc8 */
    c->eip = 0x55c730u; recomp_jump(c, 0x55c799u); return;  /* 0055c730 JMP 0x55c799 */
}
__attribute__((noinline)) void fn_0055c732(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0055c732 FILD dword ptr [ESP + 0x14] */
    {   /* 0055c736 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055c73c FNSTSW AX */
    {   /* 0055c73e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55c741u; recomp_jump(c, 0x55c7a2u); return; }  /* 0055c741 JP 0x55c7a2 */
    c->eip = 0x55c741u; recomp_jump(c, 0x55c743u); return;
}
__attribute__((noinline)) void fn_0055c743(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055c743 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055c745 MOV ECX,EDI */
    {   /* 0055c747 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c74du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c747u; recomp_jump(c, 0x55c74du); return;
}
__attribute__((noinline)) void fn_0055c74d(X86 *RECOMP_CTX c) {
    {   /* 0055c74d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c74e CALL 0x467130 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c753u);
        recomp_call(c, 0x467130u);
    }
    c->eip = 0x55c74eu; recomp_jump(c, 0x55c753u); return;
}
__attribute__((noinline)) void fn_0055c753(X86 *RECOMP_CTX c) {
    {   /* 0055c753 ADD ESP,0x4 */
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
    {   /* 0055c756 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c75bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55c756u; recomp_jump(c, 0x55c75bu); return;
}
bool unit_0055c576(X86* c, uint32_t va) {
    switch (va) {
    case 0x55c576: fn_0055c576(c); return true;
    case 0x55c57d: fn_0055c57d(c); return true;
    case 0x55c585: fn_0055c585(c); return true;
    case 0x55c592: fn_0055c592(c); return true;
    case 0x55c59e: fn_0055c59e(c); return true;
    case 0x55c5b9: fn_0055c5b9(c); return true;
    case 0x55c5bd: fn_0055c5bd(c); return true;
    case 0x55c5c4: fn_0055c5c4(c); return true;
    case 0x55c5d8: fn_0055c5d8(c); return true;
    case 0x55c5e0: fn_0055c5e0(c); return true;
    case 0x55c5eb: fn_0055c5eb(c); return true;
    case 0x55c5f1: fn_0055c5f1(c); return true;
    case 0x55c5f8: fn_0055c5f8(c); return true;
    case 0x55c5fc: fn_0055c5fc(c); return true;
    case 0x55c5fe: fn_0055c5fe(c); return true;
    case 0x55c606: fn_0055c606(c); return true;
    case 0x55c611: fn_0055c611(c); return true;
    case 0x55c617: fn_0055c617(c); return true;
    case 0x55c61e: fn_0055c61e(c); return true;
    case 0x55c626: fn_0055c626(c); return true;
    case 0x55c62e: fn_0055c62e(c); return true;
    case 0x55c63c: fn_0055c63c(c); return true;
    case 0x55c648: fn_0055c648(c); return true;
    case 0x55c64d: fn_0055c64d(c); return true;
    case 0x55c662: fn_0055c662(c); return true;
    case 0x55c689: fn_0055c689(c); return true;
    case 0x55c68d: fn_0055c68d(c); return true;
    case 0x55c694: fn_0055c694(c); return true;
    case 0x55c69c: fn_0055c69c(c); return true;
    case 0x55c6a0: fn_0055c6a0(c); return true;
    case 0x55c6a8: fn_0055c6a8(c); return true;
    case 0x55c6ac: fn_0055c6ac(c); return true;
    case 0x55c6b7: fn_0055c6b7(c); return true;
    case 0x55c6cb: fn_0055c6cb(c); return true;
    case 0x55c6d5: fn_0055c6d5(c); return true;
    case 0x55c6dd: fn_0055c6dd(c); return true;
    case 0x55c6df: fn_0055c6df(c); return true;
    case 0x55c6ef: fn_0055c6ef(c); return true;
    case 0x55c6f8: fn_0055c6f8(c); return true;
    case 0x55c702: fn_0055c702(c); return true;
    case 0x55c708: fn_0055c708(c); return true;
    case 0x55c710: fn_0055c710(c); return true;
    case 0x55c715: fn_0055c715(c); return true;
    case 0x55c71c: fn_0055c71c(c); return true;
    case 0x55c726: fn_0055c726(c); return true;
    case 0x55c72b: fn_0055c72b(c); return true;
    case 0x55c732: fn_0055c732(c); return true;
    case 0x55c743: fn_0055c743(c); return true;
    case 0x55c74d: fn_0055c74d(c); return true;
    case 0x55c753: fn_0055c753(c); return true;
    default: return false;
    }
}
