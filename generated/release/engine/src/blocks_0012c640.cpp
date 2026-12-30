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
__attribute__((noinline)) void fn_0052c640(X86 *RECOMP_CTX c) {
    {   /* 0052c640 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0052c642 MOV EAX,ESI */
    if (!c->eflags_zf) { c->eip = 0x52c644u; recomp_jump(c, 0x52c630u); return; }  /* 0052c644 JNE 0x52c630 */
    c->eip = 0x52c644u; recomp_jump(c, 0x52c646u); return;
}
__attribute__((noinline)) void fn_0052c646(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0052c646 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0052c649 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c64bu; recomp_jump(c, 0x52c626u); return; }  /* 0052c64b JNE 0x52c626 */
    c->eip = 0x52c64bu; recomp_jump(c, 0x52c64du); return;
}
__attribute__((noinline)) void fn_0052c64d(X86 *RECOMP_CTX c) {
    {   /* 0052c64d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052c64e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052c64f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052c650 RET 0x4 */
}
__attribute__((noinline)) void fn_0052c660(X86 *RECOMP_CTX c) {
    {   /* 0052c660 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052c661 MOV ESI,ECX */
    {   /* 0052c663 CALL 0x52c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c668u);
        recomp_call(c, 0x52c080u);
    }
    c->eip = 0x52c663u; recomp_jump(c, 0x52c668u); return;
}
__attribute__((noinline)) void fn_0052c668(X86 *RECOMP_CTX c) {
    {   /* 0052c668 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c66du; recomp_jump(c, 0x52c67fu); return; }  /* 0052c66d JE 0x52c67f */
    c->eip = 0x52c66du; recomp_jump(c, 0x52c66fu); return;
}
__attribute__((noinline)) void fn_0052c66f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0052c66f MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0052c675 MOV EAX,dword ptr [ECX] */
    {   /* 0052c677 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c679 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c67b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c67c CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c67fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c67cu; recomp_jump(c, 0x52c67fu); return;
}
__attribute__((noinline)) void fn_0052c67f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052c67f MOV EAX,ESI */
    {   /* 0052c681 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052c682 RET 0x4 */
}
__attribute__((noinline)) void fn_0052c690(X86 *RECOMP_CTX c) {
    {   /* 0052c690 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c692 PUSH 0x97dcc8 */
        uint32_t v_ = 0x97dcc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052c697 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052c69d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052c69e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052c6a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c6a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052c6a7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0052c6a9 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0052c6ad CALL 0x759960 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c6b2u);
        recomp_call(c, 0x759960u);
    }
    c->eip = 0x52c6adu; recomp_jump(c, 0x52c6b2u); return;
}
__attribute__((noinline)) void fn_0052c6b2(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa124c0u));  /* 0052c6b2 MOV dword ptr [ESI],0xa124c0 */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052c6b8 MOV dword ptr [ESI + 0x14],0x3f800000 */
    c->r[0] = rd32(0xad84c0u);  /* 0052c6bf MOV EAX,dword ptr [0xad84c0] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 0052c6c4 MOV dword ptr [ESI + 0x20],EAX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[0]);  /* 0052c6c7 IMUL EAX,EAX */
    c->r[1] = c->r[0] * 4u;  /* 0052c6ca LEA ECX,dword ptr [EAX*0x4] */
    {   /* 0052c6d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0052c6d2 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0052c6da CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c6dfu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52c6dau; recomp_jump(c, 0x52c6dfu); return;
}
__attribute__((noinline)) void fn_0052c6df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0052c6df MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0052c6e3 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0052c6e6 ADD ESP,0x4 */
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
    c->r[0] = c->r[6];  /* 0052c6e9 MOV EAX,ESI */
    {   /* 0052c6eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052c6ec MOV dword ptr FS:[0x0],ECX */
    {   /* 0052c6f3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c6f6 RET */
}
__attribute__((noinline)) void fn_0052c700(X86 *RECOMP_CTX c) {
    {   /* 0052c700 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052c701 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0052c703 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0052c706 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa124c0u));  /* 0052c707 MOV dword ptr [ESI],0xa124c0 */
    {   /* 0052c70d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c712u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52c70du; recomp_jump(c, 0x52c712u); return;
}
__attribute__((noinline)) void fn_0052c712(X86 *RECOMP_CTX c) {
    {   /* 0052c712 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0052c715 MOV ECX,ESI */
    {   /* 0052c717 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x52c718u; recomp_jump(c, 0x4c1c10u); return;  /* 0052c718 JMP 0x4c1c10 */
}
__attribute__((noinline)) void fn_0052c720(X86 *RECOMP_CTX c) {
    {   /* 0052c720 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052c721 MOV EBP,ESP */
    {   /* 0052c723 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c726 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c728 PUSH 0x97dceb */
        uint32_t v_ = 0x97dcebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052c72d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052c733 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052c734 MOV dword ptr FS:[0x0],ESP */
    {   /* 0052c73b SUB ESP,0x38 */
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
    {   /* 0052c73e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c73f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0052c740 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0052c743 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c745 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0052c746 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x52c748u; recomp_jump(c, 0x52ca30u); return; }  /* 0052c748 JE 0x52ca30 */
    c->eip = 0x52c748u; recomp_jump(c, 0x52c74eu); return;
}
__attribute__((noinline)) void fn_0052c74e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x14u)));  /* 0052c74e FLD float ptr [EBX + 0x14] */
    {   /* 0052c751 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c757 FNSTSW AX */
    {   /* 0052c759 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c75cu; recomp_jump(c, 0x52ca30u); return; }  /* 0052c75c JE 0x52ca30 */
    c->eip = 0x52c75cu; recomp_jump(c, 0x52c762u); return;
}
__attribute__((noinline)) void fn_0052c762(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0052c762 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0052c765 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c767u; recomp_jump(c, 0x52c777u); return; }  /* 0052c767 JE 0x52c777 */
    c->eip = 0x52c767u; recomp_jump(c, 0x52c769u); return;
}
__attribute__((noinline)) void fn_0052c769(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x50u));  /* 0052c769 MOV ECX,dword ptr [EAX + 0x50] */
    {   /* 0052c76c CALL 0x72b0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c771u);
        recomp_call(c, 0x72b0f0u);
    }
    c->eip = 0x52c76cu; recomp_jump(c, 0x52c771u); return;
}
__attribute__((noinline)) void fn_0052c771(X86 *RECOMP_CTX c) {
    {   /* 0052c771 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52c775u; recomp_jump(c, 0x52c77fu); return;  /* 0052c775 JMP 0x52c77f */
}
__attribute__((noinline)) void fn_0052c777(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0052c777 MOV dword ptr [ESP + 0x1c],0x0 */
    c->eip = 0x52c777u; recomp_jump(c, 0x52c77fu); return;
}
__attribute__((noinline)) void fn_0052c77f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0052c77f MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0052c782 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c784u; recomp_jump(c, 0x52c790u); return; }  /* 0052c784 JE 0x52c790 */
    c->eip = 0x52c784u; recomp_jump(c, 0x52c786u); return;
}
__attribute__((noinline)) void fn_0052c786(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x50u));  /* 0052c786 MOV EAX,dword ptr [EAX + 0x50] */
    {   /* 0052c789 ADD EAX,0xd0 */
        uint32_t a_ = c->r[0], b_ = 0xd0u;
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
    c->eip = 0x52c78eu; recomp_jump(c, 0x52c795u); return;  /* 0052c78e JMP 0x52c795 */
}
__attribute__((noinline)) void fn_0052c790(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48740u;  /* 0052c790 MOV EAX,0xb48740 */
    c->eip = 0x52c790u; recomp_jump(c, 0x52c795u); return;
}
__attribute__((noinline)) void fn_0052c795(X86 *RECOMP_CTX c) {
    {   /* 0052c795 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 0052c796 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 0052c79a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c79b CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c7a0u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x52c79bu; recomp_jump(c, 0x52c7a0u); return;
}
__attribute__((noinline)) void fn_0052c7a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0052c7a0 FLD float ptr [ESP + 0x40] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0052c7a4 FABS */
    {   /* 0052c7a6 ADD ESP,0x8 */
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
    fpush(c, (double)rdf32(0xadd8f0u));  /* 0052c7a9 FLD float ptr [0xadd8f0] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0052c7af FMUL ST1 */
    {   /* 0052c7b1 FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0052c7b5 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0052c7b9 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0052c7bb FLD float ptr [ESP + 0x38] */
    {   /* 0052c7bf FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c7c5 FNSTSW AX */
    {   /* 0052c7c7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c7cau; recomp_jump(c, 0x52c7dau); return; }  /* 0052c7ca JNE 0x52c7da */
    c->eip = 0x52c7cau; recomp_jump(c, 0x52c7ccu); return;
}
__attribute__((noinline)) void fn_0052c7cc(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xade1e8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052c7d6 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52c7d6u; recomp_jump(c, 0x52c7dau); return;
}
__attribute__((noinline)) void fn_0052c7da(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052c7da MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0052c7dc LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0052c7e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052c7e1 MOV ECX,ESI */
    {   /* 0052c7e3 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x52c7e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c7e3u; recomp_jump(c, 0x52c7e9u); return;
}
__attribute__((noinline)) void fn_0052c7e9(X86 *RECOMP_CTX c) {
    {   /* 0052c7e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0052c7ea LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0052c7ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c7ef CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c7f4u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x52c7efu; recomp_jump(c, 0x52c7f4u); return;
}
__attribute__((noinline)) void fn_0052c7f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0052c7f4 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32(0xad51b0u);  /* 0052c7f7 MOV ECX,dword ptr [0xad51b0] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0052c7fd MOV dword ptr [ESP + 0x28],EDX */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 0052c801 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 0052c804 ADD ESP,0x8 */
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
    {   /* 0052c807 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c809u; recomp_jump(c, 0x52c830u); return; }  /* 0052c809 JNE 0x52c830 */
    c->eip = 0x52c809u; recomp_jump(c, 0x52c80bu); return;
}
__attribute__((noinline)) void fn_0052c80b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0052c80b LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0052c80f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 0052c810 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0052c814 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c815 CALL 0x43ce50 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c81au);
        recomp_call(c, 0x43ce50u);
    }
    c->eip = 0x52c815u; recomp_jump(c, 0x52c81au); return;
}
__attribute__((noinline)) void fn_0052c81a(X86 *RECOMP_CTX c) {
    {   /* 0052c81a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c81cu; recomp_jump(c, 0x52c830u); return; }  /* 0052c81c JE 0x52c830 */
    c->eip = 0x52c81cu; recomp_jump(c, 0x52c81eu); return;
}
__attribute__((noinline)) void fn_0052c81e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0052c81e FLD float ptr [ESP + 0x20] */
    {   /* 0052c822 FCOMP float ptr [EBP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[5] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c825 FNSTSW AX */
    {   /* 0052c827 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c82au; recomp_jump(c, 0x52ca30u); return; }  /* 0052c82a JE 0x52ca30 */
    c->eip = 0x52c82au; recomp_jump(c, 0x52c830u); return;
}
__attribute__((noinline)) void fn_0052c830(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0052c830 MOV EAX,dword ptr [0xad51a8] */
    c->r[7] = rd32((c->r[0] + 0x20u));  /* 0052c835 MOV EDI,dword ptr [EAX + 0x20] */
    {   /* 0052c838 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c83au; recomp_jump(c, 0x52ca27u); return; }  /* 0052c83a JE 0x52ca27 */
    c->eip = 0x52c83au; recomp_jump(c, 0x52c840u); return;
}
__attribute__((noinline)) void fn_0052c840(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0052c840 FLD float ptr [ESP + 0x18] */
    {   /* 0052c844 FCOMP float ptr [0xadde28] */
        fcom(c, ST(c, 0), (double)rdf32(0xadde28u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c84a FNSTSW AX */
    {   /* 0052c84c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c84fu; recomp_jump(c, 0x52c874u); return; }  /* 0052c84f JNE 0x52c874 */
    c->eip = 0x52c84fu; recomp_jump(c, 0x52c851u); return;
}
__attribute__((noinline)) void fn_0052c851(X86 *RECOMP_CTX c) {
    {   /* 0052c851 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c853 PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c858 PUSH 0xa124fc */
        uint32_t v_ = 0xa124fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052c85d MOV ECX,EDI */
    {   /* 0052c85f CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c864u);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x52c85fu; recomp_jump(c, 0x52c864u); return;
}
__attribute__((noinline)) void fn_0052c864(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade1d0u);  /* 0052c864 MOV ECX,dword ptr [0xade1d0] */
    c->r[6] = c->r[0];  /* 0052c86a MOV ESI,EAX */
    {   /* 0052c86c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0052c86e MOV dword ptr [ESP + 0x1c],ECX */
    if (!c->eflags_zf) { c->eip = 0x52c872u; recomp_jump(c, 0x52c8e3u); return; }  /* 0052c872 JNE 0x52c8e3 */
    c->eip = 0x52c872u; recomp_jump(c, 0x52c874u); return;
}
__attribute__((noinline)) void fn_0052c874(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0052c874 FLD float ptr [ESP + 0x18] */
    {   /* 0052c878 FCOMP float ptr [0xadda10] */
        fcom(c, ST(c, 0), (double)rdf32(0xadda10u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c87e FNSTSW AX */
    {   /* 0052c880 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c883u; recomp_jump(c, 0x52c8a8u); return; }  /* 0052c883 JNE 0x52c8a8 */
    c->eip = 0x52c883u; recomp_jump(c, 0x52c885u); return;
}
__attribute__((noinline)) void fn_0052c885(X86 *RECOMP_CTX c) {
    {   /* 0052c885 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c887 PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c88c PUSH 0xa124ec */
        uint32_t v_ = 0xa124ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052c891 MOV ECX,EDI */
    {   /* 0052c893 CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c898u);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x52c893u; recomp_jump(c, 0x52c898u); return;
}
__attribute__((noinline)) void fn_0052c898(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadd958u);  /* 0052c898 MOV EDX,dword ptr [0xadd958] */
    c->r[6] = c->r[0];  /* 0052c89e MOV ESI,EAX */
    {   /* 0052c8a0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0052c8a2 MOV dword ptr [ESP + 0x1c],EDX */
    if (!c->eflags_zf) { c->eip = 0x52c8a6u; recomp_jump(c, 0x52c8e3u); return; }  /* 0052c8a6 JNE 0x52c8e3 */
    c->eip = 0x52c8a6u; recomp_jump(c, 0x52c8a8u); return;
}
__attribute__((noinline)) void fn_0052c8a8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0052c8a8 FLD float ptr [ESP + 0x18] */
    {   /* 0052c8ac FCOMP float ptr [0xaddfb8] */
        fcom(c, ST(c, 0), (double)rdf32(0xaddfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c8b2 FNSTSW AX */
    {   /* 0052c8b4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c8b7u; recomp_jump(c, 0x52ca27u); return; }  /* 0052c8b7 JNE 0x52ca27 */
    c->eip = 0x52c8b7u; recomp_jump(c, 0x52c8bdu); return;
}
__attribute__((noinline)) void fn_0052c8bd(X86 *RECOMP_CTX c) {
    {   /* 0052c8bd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c8bf PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c8c4 PUSH 0xa124e0 */
        uint32_t v_ = 0xa124e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052c8c9 MOV ECX,EDI */
    {   /* 0052c8cb CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c8d0u);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x52c8cbu; recomp_jump(c, 0x52c8d0u); return;
}
__attribute__((noinline)) void fn_0052c8d0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052c8d0 MOV ESI,EAX */
    {   /* 0052c8d2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xaddcf0u);  /* 0052c8d4 MOV EAX,dword ptr [0xaddcf0] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0052c8d9 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x52c8ddu; recomp_jump(c, 0x52ca27u); return; }  /* 0052c8dd JE 0x52ca27 */
    c->eip = 0x52c8ddu; recomp_jump(c, 0x52c8e3u); return;
}
__attribute__((noinline)) void fn_0052c8e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0052c8e3 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0052c8e6 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[1];  /* 0052c8ea MOV EDX,ECX */
    {   /* 0052c8ec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0052c8ed MOV dword ptr [ESP + 0x30],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0052c8f1 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0052c8f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c8f6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052c8f7 MOV ECX,ESI */
    {   /* 0052c8f9 CALL 0x69e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c8feu);
        recomp_call(c, 0x69e050u);
    }
    c->eip = 0x52c8f9u; recomp_jump(c, 0x52c8feu); return;
}
__attribute__((noinline)) void fn_0052c8fe(X86 *RECOMP_CTX c) {
    {   /* 0052c8fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052c900 MOV ECX,ESI */
    {   /* 0052c902 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c907u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x52c902u; recomp_jump(c, 0x52c907u); return;
}
__attribute__((noinline)) void fn_0052c907(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0052c907 FLD float ptr [ESP + 0x1c] */
    {   /* 0052c90b FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052c911 FNSTSW AX */
    {   /* 0052c913 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c916u; recomp_jump(c, 0x52ca27u); return; }  /* 0052c916 JNE 0x52ca27 */
    c->eip = 0x52c916u; recomp_jump(c, 0x52c91cu); return;
}
__attribute__((noinline)) void fn_0052c91c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0052c91c MOV ECX,dword ptr [0xad51d4] */
    {   /* 0052c922 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c927u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x52c922u; recomp_jump(c, 0x52c927u); return;
}
__attribute__((noinline)) void fn_0052c927(X86 *RECOMP_CTX c) {
    {   /* 0052c927 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c929u; recomp_jump(c, 0x52ca27u); return; }  /* 0052c929 JE 0x52ca27 */
    c->eip = 0x52c929u; recomp_jump(c, 0x52c92fu); return;
}
__attribute__((noinline)) void fn_0052c92f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0052c92f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0052c935 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c93au);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x52c935u; recomp_jump(c, 0x52c93au); return;
}
__attribute__((noinline)) void fn_0052c93a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052c93a MOV ECX,EAX */
    {   /* 0052c93c CALL 0x4c27a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c941u);
        recomp_call(c, 0x4c27a0u);
    }
    c->eip = 0x52c93cu; recomp_jump(c, 0x52c941u); return;
}
__attribute__((noinline)) void fn_0052c941(X86 *RECOMP_CTX c) {
    {   /* 0052c941 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c943u; recomp_jump(c, 0x52ca27u); return; }  /* 0052c943 JE 0x52ca27 */
    c->eip = 0x52c943u; recomp_jump(c, 0x52c949u); return;
}
__attribute__((noinline)) void fn_0052c949(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0052c949 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0052c94f CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c954u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x52c94fu; recomp_jump(c, 0x52c954u); return;
}
__attribute__((noinline)) void fn_0052c954(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052c954 MOV ECX,EAX */
    {   /* 0052c956 CALL 0x4c27a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c95bu);
        recomp_call(c, 0x4c27a0u);
    }
    c->eip = 0x52c956u; recomp_jump(c, 0x52c95bu); return;
}
__attribute__((noinline)) void fn_0052c95b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0052c95b MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0052c95d MOV ECX,EAX */
    {   /* 0052c95f CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c965u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c95fu; recomp_jump(c, 0x52c965u); return;
}
__attribute__((noinline)) void fn_0052c965(X86 *RECOMP_CTX c) {
    {   /* 0052c965 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c967u; recomp_jump(c, 0x52ca27u); return; }  /* 0052c967 JNE 0x52ca27 */
    c->eip = 0x52c967u; recomp_jump(c, 0x52c96du); return;
}
__attribute__((noinline)) void fn_0052c96d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0052c96d MOV ECX,dword ptr [0xad51d4] */
    {   /* 0052c973 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c978u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x52c973u; recomp_jump(c, 0x52c978u); return;
}
__attribute__((noinline)) void fn_0052c978(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0052c978 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0052c97d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c97e CALL 0x4c1060 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c983u);
        recomp_call(c, 0x4c1060u);
    }
    c->eip = 0x52c97eu; recomp_jump(c, 0x52c983u); return;
}
__attribute__((noinline)) void fn_0052c983(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0052c983 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0052c989 ADD ESP,0x4 */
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
    {   /* 0052c98c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c98e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c98f CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c994u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x52c98fu; recomp_jump(c, 0x52c994u); return;
}
__attribute__((noinline)) void fn_0052c994(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052c994 MOV ECX,EAX */
    {   /* 0052c996 CALL 0x43b8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c99bu);
        recomp_call(c, 0x43b8f0u);
    }
    c->eip = 0x52c996u; recomp_jump(c, 0x52c99bu); return;
}
__attribute__((noinline)) void fn_0052c99b(X86 *RECOMP_CTX c) {
    {   /* 0052c99b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0052c99d MOV EDI,EAX */
    {   /* 0052c99f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c9a4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52c99fu; recomp_jump(c, 0x52c9a4u); return;
}
__attribute__((noinline)) void fn_0052c9a4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052c9a4 MOV ESI,EAX */
    {   /* 0052c9a6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0052c9a9 MOV dword ptr [ESP + 0x18],ESI */
    {   /* 0052c9ad XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c9af CMP ESI,EAX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0052c9b1 MOV dword ptr [ESP + 0x4c],EAX */
    if (c->eflags_zf) { c->eip = 0x52c9b5u; recomp_jump(c, 0x52ca14u); return; }  /* 0052c9b5 JE 0x52ca14 */
    c->eip = 0x52c9b5u; recomp_jump(c, 0x52c9b7u); return;
}
__attribute__((noinline)) void fn_0052c9b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0052c9b7 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052c9bb MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0052c9bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c9c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0052c9c2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0052c9c6 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 0052c9c9 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0052c9cb MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0052c9cd MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0052c9d1 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0052c9d4 MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32(0xacf7ecu);  /* 0052c9d7 MOV EDX,dword ptr [0xacf7ec] */
    c->r[0] = rd32(0xacf7f0u);  /* 0052c9dd MOV EAX,dword ptr [0xacf7f0] */
    {   /* 0052c9e2 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 0052c9e5 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0052c9e7 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xacf7f4u);  /* 0052c9e9 MOV EDX,dword ptr [0xacf7f4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0052c9ef MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32(0xadda60u);  /* 0052c9f2 MOV EAX,dword ptr [0xadda60] */
    {   /* 0052c9f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c9f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0052c9f9 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32(0xad51d4u);  /* 0052c9fc MOV ECX,dword ptr [0xad51d4] */
    {   /* 0052ca02 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ca07 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ca0cu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x52ca07u; recomp_jump(c, 0x52ca0cu); return;
}
__attribute__((noinline)) void fn_0052ca0c(X86 *RECOMP_CTX c) {
    {   /* 0052ca0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ca0d MOV ECX,ESI */
    {   /* 0052ca0f CALL 0x564910 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ca14u);
        recomp_call(c, 0x564910u);
    }
    c->eip = 0x52ca0fu; recomp_jump(c, 0x52ca14u); return;
}
__attribute__((noinline)) void fn_0052ca14(X86 *RECOMP_CTX c) {
    {   /* 0052ca14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0052ca15 MOV ECX,0xae4c60 */
    wr32((c->r[4] + 0x50u), (uint32_t)(0xffffffffu));  /* 0052ca1a MOV dword ptr [ESP + 0x50],0xffffffff */
    {   /* 0052ca22 CALL 0x6637a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ca27u);
        recomp_call(c, 0x6637a0u);
    }
    c->eip = 0x52ca22u; recomp_jump(c, 0x52ca27u); return;
}
__attribute__((noinline)) void fn_0052ca27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade140u);  /* 0052ca27 MOV ECX,dword ptr [0xade140] */
    wr32((c->r[3] + 0x14u), (uint32_t)(c->r[1]));  /* 0052ca2d MOV dword ptr [EBX + 0x14],ECX */
    c->eip = 0x52ca2du; recomp_jump(c, 0x52ca30u); return;
}
__attribute__((noinline)) void fn_0052ca30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0052ca30 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0052ca34 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052ca35 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052ca36 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052ca3d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0052ca3e MOV ESP,EBP */
    {   /* 0052ca40 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0052ca41 RET 0x8 */
}
__attribute__((noinline)) void fn_0052ca50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0052ca50 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0052ca54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ca56 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x52ca57u; recomp_jump(c, 0x52ca5eu); return; }  /* 0052ca57 JE 0x52ca5e */
    c->eip = 0x52ca57u; recomp_jump(c, 0x52ca59u); return;
}
__attribute__((noinline)) void fn_0052ca59(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 0052ca59 MOV ESI,dword ptr [EAX + 0xc] */
    c->eip = 0x52ca5cu; recomp_jump(c, 0x52ca60u); return;  /* 0052ca5c JMP 0x52ca60 */
}
__attribute__((noinline)) void fn_0052ca5e(X86 *RECOMP_CTX c) {
    {   /* 0052ca5e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ca5eu; recomp_jump(c, 0x52ca60u); return;
}
__attribute__((noinline)) void fn_0052ca60(X86 *RECOMP_CTX c) {
    {   /* 0052ca60 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ca62u; recomp_jump(c, 0x52caf7u); return; }  /* 0052ca62 JE 0x52caf7 */
    c->eip = 0x52ca62u; recomp_jump(c, 0x52ca68u); return;
}
__attribute__((noinline)) void fn_0052ca68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0052ca68 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0052ca6a MOV ECX,ESI */
    {   /* 0052ca6c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x52ca6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ca6cu; recomp_jump(c, 0x52ca6fu); return;
}
__attribute__((noinline)) void fn_0052ca6f(X86 *RECOMP_CTX c) {
    {   /* 0052ca6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ca71u; recomp_jump(c, 0x52ca81u); return; }  /* 0052ca71 JE 0x52ca81 */
    c->eip = 0x52ca71u; recomp_jump(c, 0x52ca73u); return;
}
__attribute__((noinline)) void fn_0052ca73(X86 *RECOMP_CTX c) {
    {   /* 0052ca73 CMP EAX,0xb492fc */
        uint32_t a_ = c->r[0], b_ = 0xb492fcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ca78u; recomp_jump(c, 0x52caa1u); return; }  /* 0052ca78 JE 0x52caa1 */
    c->eip = 0x52ca78u; recomp_jump(c, 0x52ca7au); return;
}
__attribute__((noinline)) void fn_0052ca7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0052ca7a MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0052ca7d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ca7fu; recomp_jump(c, 0x52ca73u); return; }  /* 0052ca7f JNE 0x52ca73 */
    c->eip = 0x52ca7fu; recomp_jump(c, 0x52ca81u); return;
}
__attribute__((noinline)) void fn_0052ca81(X86 *RECOMP_CTX c) {
    {   /* 0052ca81 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ca81u; recomp_jump(c, 0x52ca83u); return;
}
__attribute__((noinline)) void fn_0052ca83(X86 *RECOMP_CTX c) {
    {   /* 0052ca83 NEG AL */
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
    {   /* 0052ca85 SBB EAX,EAX */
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
    {   /* 0052ca87 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0052ca89 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x52ca8bu; recomp_jump(c, 0x52caf7u); return; }  /* 0052ca8b JE 0x52caf7 */
    c->eip = 0x52ca8bu; recomp_jump(c, 0x52ca8du); return;
}
__attribute__((noinline)) void fn_0052ca8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0052ca8d MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0052ca90 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ca92u; recomp_jump(c, 0x52caa5u); return; }  /* 0052ca92 JE 0x52caa5 */
    c->eip = 0x52ca92u; recomp_jump(c, 0x52ca94u); return;
}
__attribute__((noinline)) void fn_0052ca94(X86 *RECOMP_CTX c) {
    {   /* 0052ca94 CALL 0x751190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ca99u);
        recomp_call(c, 0x751190u);
    }
    c->eip = 0x52ca94u; recomp_jump(c, 0x52ca99u); return;
}
__attribute__((noinline)) void fn_0052ca99(X86 *RECOMP_CTX c) {
    {   /* 0052ca99 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ca9bu; recomp_jump(c, 0x52caa5u); return; }  /* 0052ca9b JE 0x52caa5 */
    c->eip = 0x52ca9bu; recomp_jump(c, 0x52ca9du); return;
}
__attribute__((noinline)) void fn_0052ca9d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052ca9d MOV ECX,EAX */
    c->eip = 0x52ca9fu; recomp_jump(c, 0x52caafu); return;  /* 0052ca9f JMP 0x52caaf */
}
__attribute__((noinline)) void fn_0052caa1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052caa1 MOV AL,0x1 */
    c->eip = 0x52caa3u; recomp_jump(c, 0x52ca83u); return;  /* 0052caa3 JMP 0x52ca83 */
}
__attribute__((noinline)) void fn_0052caa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0052caa5 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0052caa8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52caaau; recomp_jump(c, 0x52caf7u); return; }  /* 0052caaa JE 0x52caf7 */
    c->eip = 0x52caaau; recomp_jump(c, 0x52caacu); return;
}
__attribute__((noinline)) void fn_0052caac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x50u));  /* 0052caac MOV ECX,dword ptr [EAX + 0x50] */
    c->eip = 0x52caacu; recomp_jump(c, 0x52caafu); return;
}
__attribute__((noinline)) void fn_0052caaf(X86 *RECOMP_CTX c) {
    {   /* 0052caaf CALL 0x72b0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cab4u);
        recomp_call(c, 0x72b0f0u);
    }
    c->eip = 0x52caafu; recomp_jump(c, 0x52cab4u); return;
}
__attribute__((noinline)) void fn_0052cab4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0052cab4 FLD float ptr [0xa60f94] */
    fxch(c, 1);  /* 0052caba FXCH ST0,ST1 */
    {   /* 0052cabc FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052cabe FNSTSW AX */
    {   /* 0052cac0 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x52cac3u; recomp_jump(c, 0x52caf7u); return; }  /* 0052cac3 JNP 0x52caf7 */
    c->eip = 0x52cac3u; recomp_jump(c, 0x52cac5u); return;
}
__attribute__((noinline)) void fn_0052cac5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0052cac5 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0052cac8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cacau; recomp_jump(c, 0x52cad6u); return; }  /* 0052caca JE 0x52cad6 */
    c->eip = 0x52cacau; recomp_jump(c, 0x52caccu); return;
}
__attribute__((noinline)) void fn_0052cacc(X86 *RECOMP_CTX c) {
    {   /* 0052cacc ADD EAX,0x14 */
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
    if (c->eflags_zf) { c->eip = 0x52cacfu; recomp_jump(c, 0x52cad6u); return; }  /* 0052cacf JE 0x52cad6 */
    c->eip = 0x52cacfu; recomp_jump(c, 0x52cad1u); return;
}
__attribute__((noinline)) void fn_0052cad1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0052cad1 MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x52cad4u; recomp_jump(c, 0x52cad8u); return;  /* 0052cad4 JMP 0x52cad8 */
}
__attribute__((noinline)) void fn_0052cad6(X86 *RECOMP_CTX c) {
    {   /* 0052cad6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52cad6u; recomp_jump(c, 0x52cad8u); return;
}
__attribute__((noinline)) void fn_0052cad8(X86 *RECOMP_CTX c) {
    {   /* 0052cad8 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cadb ADD EAX,-0x4 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffcu;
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
    {   /* 0052cade CMP EAX,0xa */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x52cae1u; recomp_jump(c, 0x52caf7u); return; }  /* 0052cae1 JA 0x52caf7 */
    c->eip = 0x52cae1u; recomp_jump(c, 0x52cae3u); return;
}
__attribute__((noinline)) void fn_0052cae3(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x52cb08u)));  /* 0052cae3 MOVZX ECX,byte ptr [EAX + 0x52cb08] */
    {   /* 0052caea JMP dword ptr [ECX*0x4 + 0x52cb00] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x52cb00u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0052caf1(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052caf1 MOV EAX,ESI */
    {   /* 0052caf3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052caf4 RET 0x4 */
}
__attribute__((noinline)) void fn_0052caf7(X86 *RECOMP_CTX c) {
    {   /* 0052caf7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052caf9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052cafa RET 0x4 */
}
__attribute__((noinline)) void fn_0052cb20(X86 *RECOMP_CTX c) {
    {   /* 0052cb20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb22 PUSH 0x97dd0b */
        uint32_t v_ = 0x97dd0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052cb27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052cb2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052cb2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052cb35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadc35cu);  /* 0052cb36 MOV EAX,dword ptr [0xadc35c] */
    {   /* 0052cb3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52cb3du; recomp_jump(c, 0x52cb7au); return; }  /* 0052cb3d JNE 0x52cb7a */
    c->eip = 0x52cb3du; recomp_jump(c, 0x52cb3fu); return;
}
__attribute__((noinline)) void fn_0052cb3f(X86 *RECOMP_CTX c) {
    {   /* 0052cb3f PUSH 0x2c */
        uint32_t v_ = 0x2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb41 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cb46u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52cb41u; recomp_jump(c, 0x52cb46u); return;
}
__attribute__((noinline)) void fn_0052cb46(X86 *RECOMP_CTX c) {
    {   /* 0052cb46 ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0052cb49 MOV dword ptr [ESP],EAX */
    {   /* 0052cb4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0052cb4e MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x52cb56u; recomp_jump(c, 0x52cb73u); return; }  /* 0052cb56 JE 0x52cb73 */
    c->eip = 0x52cb56u; recomp_jump(c, 0x52cb58u); return;
}
__attribute__((noinline)) void fn_0052cb58(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052cb58 MOV ECX,EAX */
    {   /* 0052cb5a CALL 0x52c690 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cb5fu);
        recomp_call(c, 0x52c690u);
    }
    c->eip = 0x52cb5au; recomp_jump(c, 0x52cb5fu); return;
}
__attribute__((noinline)) void fn_0052cb5f(X86 *RECOMP_CTX c) {
    wr32(0xadc35cu, (uint32_t)(c->r[0]));  /* 0052cb5f MOV dword ptr [0xadc35c],EAX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0052cb64 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052cb68 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052cb6f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052cb72 RET */
}
__attribute__((noinline)) void fn_0052cb73(X86 *RECOMP_CTX c) {
    {   /* 0052cb73 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadc35cu, (uint32_t)(c->r[0]));  /* 0052cb75 MOV dword ptr [0xadc35c],EAX */
    c->eip = 0x52cb75u; recomp_jump(c, 0x52cb7au); return;
}
__attribute__((noinline)) void fn_0052cb7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0052cb7a MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052cb7e MOV dword ptr FS:[0x0],ECX */
    {   /* 0052cb85 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052cb88 RET */
}
__attribute__((noinline)) void fn_0052cb90(X86 *RECOMP_CTX c) {
    {   /* 0052cb90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb92 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb94 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cb95 CALL 0x52cb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cb9au);
        recomp_call(c, 0x52cb20u);
    }
    c->eip = 0x52cb95u; recomp_jump(c, 0x52cb9au); return;
}
__attribute__((noinline)) void fn_0052cb9a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0052cb9a MOV EDI,EAX */
    c->r[5] = rd32((c->r[7] + 0x20u));  /* 0052cb9c MOV EBP,dword ptr [EDI + 0x20] */
    {   /* 0052cb9f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cba1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x1cu), (uint32_t)(0xff7fffffu));  /* 0052cba3 MOV dword ptr [EDI + 0x1c],0xff7fffff */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52cbaau; recomp_jump(c, 0x52cc1bu); return; }  /* 0052cbaa JLE 0x52cc1b */
    c->eip = 0x52cbaau; recomp_jump(c, 0x52cbacu); return;
}
__attribute__((noinline)) void fn_0052cbac(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0052cbac LEA ESP,dword ptr [ESP] */
    c->eip = 0x52cbacu; recomp_jump(c, 0x52cbb0u); return;
}
__attribute__((noinline)) void fn_0052cbb0(X86 *RECOMP_CTX c) {
    {   /* 0052cbb0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cbb2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52cbb4u; recomp_jump(c, 0x52cc16u); return; }  /* 0052cbb4 JLE 0x52cc16 */
    c->eip = 0x52cbb4u; recomp_jump(c, 0x52cbb6u); return;
}
__attribute__((noinline)) void fn_0052cbb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 0052cbb6 MOV EAX,dword ptr [0xad51b0] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0052cbbb MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0052cbbe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cbbf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xff7fffffu));  /* 0052cbc0 MOV dword ptr [ESP + 0x18],0xff7fffff */
    {   /* 0052cbc8 CALL 0x47ae10 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cbcdu);
        recomp_call(c, 0x47ae10u);
    }
    c->eip = 0x52cbc8u; recomp_jump(c, 0x52cbcdu); return;
}
__attribute__((noinline)) void fn_0052cbcd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0052cbcd MOV ECX,dword ptr [EAX] */
    {   /* 0052cbcf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cbd1u; recomp_jump(c, 0x52cbe6u); return; }  /* 0052cbd1 JE 0x52cbe6 */
    c->eip = 0x52cbd1u; recomp_jump(c, 0x52cbd3u); return;
}
__attribute__((noinline)) void fn_0052cbd3(X86 *RECOMP_CTX c) {
    {   /* 0052cbd3 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x24u))) & 0xffu);  /* 0052cbd5 MOV DL,byte ptr [ECX + 0x24] */
    c->r[2] = shr32_f(c, c->r[2], 0x1u);  /* 0052cbd8 SHR EDX,0x1 */
    {   /* 0052cbda TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cbddu; recomp_jump(c, 0x52cbe6u); return; }  /* 0052cbdd JE 0x52cbe6 */
    c->eip = 0x52cbddu; recomp_jump(c, 0x52cbdfu); return;
}
__attribute__((noinline)) void fn_0052cbdf(X86 *RECOMP_CTX c) {
    {   /* 0052cbdf CALL 0x4c1020 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cbe4u);
        recomp_call(c, 0x4c1020u);
    }
    c->eip = 0x52cbdfu; recomp_jump(c, 0x52cbe4u); return;
}
__attribute__((noinline)) void fn_0052cbe4(X86 *RECOMP_CTX c) {
    c->eip = 0x52cbe4u; recomp_jump(c, 0x52cbeau); return;  /* 0052cbe4 JMP 0x52cbea */
}
__attribute__((noinline)) void fn_0052cbe6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0052cbe6 FLD float ptr [ESP + 0x10] */
    c->eip = 0x52cbe6u; recomp_jump(c, 0x52cbeau); return;
}
__attribute__((noinline)) void fn_0052cbea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 0052cbea MOV EAX,dword ptr [EDI + 0x20] */
    fpush(c, (double)rdf32(0x9f4c34u));  /* 0052cbed FLD float ptr [0x9f4c34] */
    c->r[1] = rd32((c->r[7] + 0x18u));  /* 0052cbf3 MOV ECX,dword ptr [EDI + 0x18] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[6]);  /* 0052cbf6 IMUL EAX,ESI */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0052cbf9 FMUL ST1 */
    {   /* 0052cbfb ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0052cbfd FSTP float ptr [ECX + EAX*0x4] */
        wrf32((c->r[1] + c->r[0] * 4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x1cu)));  /* 0052cc00 FCOM float ptr [EDI + 0x1c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052cc03 FNSTSW AX */
    {   /* 0052cc05 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52cc08u; recomp_jump(c, 0x52cc0fu); return; }  /* 0052cc08 JNE 0x52cc0f */
    c->eip = 0x52cc08u; recomp_jump(c, 0x52cc0au); return;
}
__attribute__((noinline)) void fn_0052cc0a(X86 *RECOMP_CTX c) {
    {   /* 0052cc0a FSTP float ptr [EDI + 0x1c] */
        wrf32((c->r[7] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52cc0du; recomp_jump(c, 0x52cc11u); return;  /* 0052cc0d JMP 0x52cc11 */
}
__attribute__((noinline)) void fn_0052cc0f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0052cc0f FSTP ST0 */
    c->eip = 0x52cc0fu; recomp_jump(c, 0x52cc11u); return;
}
__attribute__((noinline)) void fn_0052cc11(X86 *RECOMP_CTX c) {
    {   /* 0052cc11 INC ESI */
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
    {   /* 0052cc12 CMP ESI,EBP */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x52cc14u; recomp_jump(c, 0x52cbb6u); return; }  /* 0052cc14 JL 0x52cbb6 */
    c->eip = 0x52cc14u; recomp_jump(c, 0x52cc16u); return;
}
__attribute__((noinline)) void fn_0052cc16(X86 *RECOMP_CTX c) {
    {   /* 0052cc16 INC EBX */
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
    {   /* 0052cc17 CMP EBX,EBP */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x52cc19u; recomp_jump(c, 0x52cbb0u); return; }  /* 0052cc19 JL 0x52cbb0 */
    c->eip = 0x52cc19u; recomp_jump(c, 0x52cc1bu); return;
}
__attribute__((noinline)) void fn_0052cc1b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51b0u);  /* 0052cc1b MOV EDX,dword ptr [0xad51b0] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0052cc21 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0052cc24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cc26 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cc28 CALL 0x47ae10 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cc2du);
        recomp_call(c, 0x47ae10u);
    }
    c->eip = 0x52cc28u; recomp_jump(c, 0x52cc2du); return;
}
__attribute__((noinline)) void fn_0052cc2d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0052cc2d MOV ESI,dword ptr [EAX] */
    {   /* 0052cc2f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cc31u; recomp_jump(c, 0x52cc47u); return; }  /* 0052cc31 JE 0x52cc47 */
    c->eip = 0x52cc31u; recomp_jump(c, 0x52cc33u); return;
}
__attribute__((noinline)) void fn_0052cc33(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0052cc33 MOV ECX,ESI */
    {   /* 0052cc35 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cc3au);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x52cc35u; recomp_jump(c, 0x52cc3au); return;
}
__attribute__((noinline)) void fn_0052cc3a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0052cc3a MOV ECX,ESI */
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 0052cc3c MOV dword ptr [EDI + 0x24],EAX */
    {   /* 0052cc3f CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cc44u);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x52cc3fu; recomp_jump(c, 0x52cc44u); return;
}
__attribute__((noinline)) void fn_0052cc44(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[0]));  /* 0052cc44 MOV dword ptr [EDI + 0x28],EAX */
    c->eip = 0x52cc44u; recomp_jump(c, 0x52cc47u); return;
}
__attribute__((noinline)) void fn_0052cc47(X86 *RECOMP_CTX c) {
    {   /* 0052cc47 CMP dword ptr [EDI + 0x1c],0xff7fffff */
        uint32_t ad_ = (c->r[7] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = 0xff7fffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cc4eu; recomp_jump(c, 0x52cc5bu); return; }  /* 0052cc4e JE 0x52cc5b */
    c->eip = 0x52cc4eu; recomp_jump(c, 0x52cc50u); return;
}
__attribute__((noinline)) void fn_0052cc50(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052cc50 MOV AL,0x1 */
    wr8((c->r[7] + 0x8u), (uint8_t)((uint8_t)c->r[0]));  /* 0052cc52 MOV byte ptr [EDI + 0x8],AL */
    {   /* 0052cc55 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052cc56 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052cc57 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0052cc58 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0052cc59 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052cc5a RET */
}
__attribute__((noinline)) void fn_0052cc5b(X86 *RECOMP_CTX c) {
    {   /* 0052cc5b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[7] + 0x8u), (uint8_t)((uint8_t)c->r[0]));  /* 0052cc5d MOV byte ptr [EDI + 0x8],AL */
    {   /* 0052cc60 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052cc61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052cc62 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0052cc63 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0052cc64 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052cc65 RET */
}
__attribute__((noinline)) void fn_0052cc70(X86 *RECOMP_CTX c) {
    {   /* 0052cc70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cc72 PUSH 0x97dcc8 */
        uint32_t v_ = 0x97dcc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052cc77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052cc7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052cc7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052cc85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cc86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052cc87 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0052cc89 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0052cc8d CALL 0x759960 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cc92u);
        recomp_call(c, 0x759960u);
    }
    c->eip = 0x52cc8du; recomp_jump(c, 0x52cc92u); return;
}
__attribute__((noinline)) void fn_0052cc92(X86 *RECOMP_CTX c) {
    {   /* 0052cc92 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0052cc94 MOV dword ptr [ESP + 0x14],0x0 */
    wr32(c->r[6], (uint32_t)(0xa124c0u));  /* 0052cc9c MOV dword ptr [ESI],0xa124c0 */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052cca2 MOV dword ptr [ESI + 0x14],0x3f800000 */
    wr32((c->r[6] + 0x20u), (uint32_t)(0x1u));  /* 0052cca9 MOV dword ptr [ESI + 0x20],0x1 */
    {   /* 0052ccb0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ccb5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52ccb0u; recomp_jump(c, 0x52ccb5u); return;
}
__attribute__((noinline)) void fn_0052ccb5(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0052ccbf MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0052ccc3 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0052ccc6 ADD ESP,0x4 */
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
    {   /* 0052ccc9 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 0052cccb MOV dword ptr [ESI + 0x24],0x0 */
    wr32((c->r[6] + 0x28u), (uint32_t)(0x0u));  /* 0052ccd2 MOV dword ptr [ESI + 0x28],0x0 */
    c->r[0] = c->r[6];  /* 0052ccd9 MOV EAX,ESI */
    {   /* 0052ccdb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052ccdc MOV dword ptr FS:[0x0],ECX */
    {   /* 0052cce3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052cce6 RET 0x4 */
}
__attribute__((noinline)) void fn_0052ccf0(X86 *RECOMP_CTX c) {
    {   /* 0052ccf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052ccf1 MOV ESI,ECX */
    {   /* 0052ccf3 CALL 0x52c700 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ccf8u);
        recomp_call(c, 0x52c700u);
    }
    c->eip = 0x52ccf3u; recomp_jump(c, 0x52ccf8u); return;
}
__attribute__((noinline)) void fn_0052ccf8(X86 *RECOMP_CTX c) {
    {   /* 0052ccf8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ccfdu; recomp_jump(c, 0x52cd08u); return; }  /* 0052ccfd JE 0x52cd08 */
    c->eip = 0x52ccfdu; recomp_jump(c, 0x52ccffu); return;
}
__attribute__((noinline)) void fn_0052ccff(X86 *RECOMP_CTX c) {
    {   /* 0052ccff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cd00 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cd05u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52cd00u; recomp_jump(c, 0x52cd05u); return;
}
__attribute__((noinline)) void fn_0052cd05(X86 *RECOMP_CTX c) {
    {   /* 0052cd05 ADD ESP,0x4 */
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
    c->eip = 0x52cd05u; recomp_jump(c, 0x52cd08u); return;
}
__attribute__((noinline)) void fn_0052cd08(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052cd08 MOV EAX,ESI */
    {   /* 0052cd0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052cd0b RET 0x4 */
}
__attribute__((noinline)) void fn_0052cd10(X86 *RECOMP_CTX c) {
    {   /* 0052cd10 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052cd11 MOV EBP,ESP */
    {   /* 0052cd13 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cd16 SUB ESP,0x194 */
        uint32_t a_ = c->r[4], b_ = 0x194u;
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
    {   /* 0052cd1c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cd1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052cd1e MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 0052cd20 MOV AL,byte ptr [ESI + 0x8] */
    {   /* 0052cd23 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cd25 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[6]));  /* 0052cd26 MOV dword ptr [ESP + 0x4c],ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0052cd2a MOV dword ptr [ESP + 0x28],0x0 */
    if (c->eflags_zf) { c->eip = 0x52cd32u; recomp_jump(c, 0x52d5e6u); return; }  /* 0052cd32 JE 0x52d5e6 */
    c->eip = 0x52cd32u; recomp_jump(c, 0x52cd38u); return;
}
__attribute__((noinline)) void fn_0052cd38(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x14u)));  /* 0052cd38 FLD float ptr [ESI + 0x14] */
    {   /* 0052cd3b FSUB float ptr [EBP + 0x8] */
        double v_ = (double)rdf32((c->r[5] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0052cd3e FSTP float ptr [ESI + 0x14] */
        wrf32((c->r[6] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0052cd41 MOV ECX,dword ptr [0xad51d4] */
    fpush(c, (double)rdf32(0xaddb28u));  /* 0052cd47 FLD float ptr [0xaddb28] */
    c->r[0] = rd32(c->r[1]);  /* 0052cd4d MOV EAX,dword ptr [ECX] */
    fpush_st(c, 0);  /* 0052cd4f FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0052cd51 FMUL ST1 */
    {   /* 0052cd53 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052cd59 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0052cd5d FSTP ST0 */
    { const uint32_t left_ = rd32(0xaddc68u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052cd6b FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052cd6f CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x52cd75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52cd6fu; recomp_jump(c, 0x52cd75u); return;
}
__attribute__((noinline)) void fn_0052cd75(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052cd7d ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0052cd80 MOV dword ptr [ESP + 0x1c],ESI */
    {   /* 0052cd84 FSTP float ptr [ESP + 0xe0] */
        wrf32((c->r[4] + 0xe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052cd94 FSTP float ptr [ESP + 0xe4] */
        wrf32((c->r[4] + 0xe4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052cda4 FSTP float ptr [ESP + 0xe8] */
        wrf32((c->r[4] + 0xe8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52cdabu; recomp_jump(c, 0x52cdb0u); return;  /* 0052cdab JMP 0x52cdb0 */
}
__attribute__((noinline)) void fn_0052cdb0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0052cdb0 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0052cdb4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cdb6u; recomp_jump(c, 0x52cdd9u); return; }  /* 0052cdb6 JE 0x52cdd9 */
    c->eip = 0x52cdb6u; recomp_jump(c, 0x52cdb8u); return;
}
__attribute__((noinline)) void fn_0052cdb8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x60u);  /* 0052cdb8 LEA ECX,dword ptr [ESP + 0x60] */
    {   /* 0052cdbc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052cdbd MOV ECX,EDI */
    {   /* 0052cdbf CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cdc4u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x52cdbfu; recomp_jump(c, 0x52cdc4u); return;
}
__attribute__((noinline)) void fn_0052cdc4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0052cdc4 MOV EDX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32(c->r[0]);  /* 0052cdc8 MOV ECX,dword ptr [EAX] */
    {   /* 0052cdca OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cdcd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0052cdcf MOV dword ptr [ESP + 0x28],EDX */
    if (c->eflags_zf) { c->eip = 0x52cdd3u; recomp_jump(c, 0x52cdd9u); return; }  /* 0052cdd3 JE 0x52cdd9 */
    c->eip = 0x52cdd3u; recomp_jump(c, 0x52cdd5u); return;
}
__attribute__((noinline)) void fn_0052cdd5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052cdd5 MOV BL,0x1 */
    c->eip = 0x52cdd7u; recomp_jump(c, 0x52cddbu); return;  /* 0052cdd7 JMP 0x52cddb */
}
__attribute__((noinline)) void fn_0052cdd9(X86 *RECOMP_CTX c) {
    {   /* 0052cdd9 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52cdd9u; recomp_jump(c, 0x52cddbu); return;
}
__attribute__((noinline)) void fn_0052cddb(X86 *RECOMP_CTX c) {
    {   /* 0052cddb TEST byte ptr [ESP + 0x28],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x28u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cde0u; recomp_jump(c, 0x52ce0fu); return; }  /* 0052cde0 JE 0x52ce0f */
    c->eip = 0x52cde0u; recomp_jump(c, 0x52cde2u); return;
}
__attribute__((noinline)) void fn_0052cde2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0052cde2 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[6] = rd32((c->r[4] + 0x60u));  /* 0052cde6 MOV ESI,dword ptr [ESP + 0x60] */
    {   /* 0052cdea AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052cded TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0052cdef MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x52cdf3u; recomp_jump(c, 0x52ce0fu); return; }  /* 0052cdf3 JE 0x52ce0f */
    c->eip = 0x52cdf3u; recomp_jump(c, 0x52cdf5u); return;
}
__attribute__((noinline)) void fn_0052cdf5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0052cdf5 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0052cdf8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cdf9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x52cdffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52cdf9u; recomp_jump(c, 0x52cdffu); return;
}
__attribute__((noinline)) void fn_0052cdff(X86 *RECOMP_CTX c) {
    {   /* 0052cdff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ce01u; recomp_jump(c, 0x52ce0fu); return; }  /* 0052ce01 JNE 0x52ce0f */
    c->eip = 0x52ce01u; recomp_jump(c, 0x52ce03u); return;
}
__attribute__((noinline)) void fn_0052ce03(X86 *RECOMP_CTX c) {
    {   /* 0052ce03 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ce05u; recomp_jump(c, 0x52ce0fu); return; }  /* 0052ce05 JE 0x52ce0f */
    c->eip = 0x52ce05u; recomp_jump(c, 0x52ce07u); return;
}
__attribute__((noinline)) void fn_0052ce07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0052ce07 MOV EAX,dword ptr [ESI] */
    {   /* 0052ce09 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ce0b MOV ECX,ESI */
    {   /* 0052ce0d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x52ce0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ce0du; recomp_jump(c, 0x52ce0fu); return;
}
__attribute__((noinline)) void fn_0052ce0f(X86 *RECOMP_CTX c) {
    {   /* 0052ce0f TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ce11u; recomp_jump(c, 0x52d5e6u); return; }  /* 0052ce11 JE 0x52d5e6 */
    c->eip = 0x52ce11u; recomp_jump(c, 0x52ce17u); return;
}
__attribute__((noinline)) void fn_0052ce17(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x68u);  /* 0052ce17 LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 0052ce1b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ce1c MOV ECX,EDI */
    {   /* 0052ce1e CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ce23u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x52ce1eu; recomp_jump(c, 0x52ce23u); return;
}
__attribute__((noinline)) void fn_0052ce23(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0052ce23 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x68u));  /* 0052ce25 MOV EAX,dword ptr [ESP + 0x68] */
    {   /* 0052ce29 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ce2bu; recomp_jump(c, 0x52ce49u); return; }  /* 0052ce2b JE 0x52ce49 */
    c->eip = 0x52ce2bu; recomp_jump(c, 0x52ce2du); return;
}
__attribute__((noinline)) void fn_0052ce2d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052ce2d MOV ESI,EAX */
    {   /* 0052ce2f ADD EAX,0x4 */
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
    {   /* 0052ce32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ce33 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x52ce39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ce33u; recomp_jump(c, 0x52ce39u); return;
}
__attribute__((noinline)) void fn_0052ce39(X86 *RECOMP_CTX c) {
    {   /* 0052ce39 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ce3bu; recomp_jump(c, 0x52ce49u); return; }  /* 0052ce3b JNE 0x52ce49 */
    c->eip = 0x52ce3bu; recomp_jump(c, 0x52ce3du); return;
}
__attribute__((noinline)) void fn_0052ce3d(X86 *RECOMP_CTX c) {
    {   /* 0052ce3d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ce3fu; recomp_jump(c, 0x52ce49u); return; }  /* 0052ce3f JE 0x52ce49 */
    c->eip = 0x52ce3fu; recomp_jump(c, 0x52ce41u); return;
}
__attribute__((noinline)) void fn_0052ce41(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052ce41 MOV EDX,dword ptr [ESI] */
    {   /* 0052ce43 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ce45 MOV ECX,ESI */
    {   /* 0052ce47 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52ce49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ce47u; recomp_jump(c, 0x52ce49u); return;
}
__attribute__((noinline)) void fn_0052ce49(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0052ce49 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 0052ce4c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ce4eu; recomp_jump(c, 0x52d5d6u); return; }  /* 0052ce4e JE 0x52d5d6 */
    c->eip = 0x52ce4eu; recomp_jump(c, 0x52ce54u); return;
}
__attribute__((noinline)) void fn_0052ce54(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x92u))) & 0xffu);  /* 0052ce54 MOV AL,byte ptr [ESI + 0x92] */
    {   /* 0052ce5a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ce5cu; recomp_jump(c, 0x52d5d6u); return; }  /* 0052ce5c JNE 0x52d5d6 */
    c->eip = 0x52ce5cu; recomp_jump(c, 0x52ce62u); return;
}
__attribute__((noinline)) void fn_0052ce62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0052ce62 MOV EAX,dword ptr [ESI + 0x50] */
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 0052ce65 FLD float ptr [ESP + 0x78] */
    {   /* 0052ce69 MOVAPS XMM1,xmmword ptr [EAX + 0x40] */
        uint32_t s0_ = rd32((c->r[0] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x40u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052ce6d MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052ce70 SUBPS XMM0,xmmword ptr [ESP + 0xe0] */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0xe0u) + 0u));
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0xe0u) + 4u));
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0xe0u) + 8u));
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0xe0u) + 12u));
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0052ce78 MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052ce7b MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052ce7e SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    {   /* 0052ce82 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 0052ce85 ADDSS XMM2,XMM0 */
    {   /* 0052ce89 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 0052ce8d LEA ECX,dword ptr [ESP + 0x5c] */
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 0052ce91 ADDSS XMM3,XMM2 */
    wrf32(c->r[1], xmm_f32(c, 3));  /* 0052ce95 MOVSS dword ptr [ECX],XMM3 */
    {   /* 0052ce99 FCOMP float ptr [ESP + 0x5c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x5cu)));
        fdrop(c);
    }
    {   /* 0052ce9d MOVAPS xmmword ptr [ESP + 0xf0],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052cea5 FNSTSW AX */
    {   /* 0052cea7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52ceaau; recomp_jump(c, 0x52cee6u); return; }  /* 0052ceaa JP 0x52cee6 */
    c->eip = 0x52ceaau; recomp_jump(c, 0x52ceacu); return;
}
__attribute__((noinline)) void fn_0052ceac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 0052ceac MOV EDX,dword ptr [EDI + 0x18] */
    c->r[2] = shr32_f(c, c->r[2], 0x3u);  /* 0052ceaf SHR EDX,0x3 */
    {   /* 0052ceb2 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ceb5u; recomp_jump(c, 0x52ced6u); return; }  /* 0052ceb5 JE 0x52ced6 */
    c->eip = 0x52ceb5u; recomp_jump(c, 0x52ceb7u); return;
}
__attribute__((noinline)) void fn_0052ceb7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x2fu);  /* 0052ceb7 LEA EAX,dword ptr [ESP + 0x2f] */
    {   /* 0052cebb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052cebc MOV ECX,ESI */
    {   /* 0052cebe CALL 0x73fcd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cec3u);
        recomp_call(c, 0x73fcd0u);
    }
    c->eip = 0x52cebeu; recomp_jump(c, 0x52cec3u); return;
}
__attribute__((noinline)) void fn_0052cec3(X86 *RECOMP_CTX c) {
    {   /* 0052cec3 CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x52cec6u; recomp_jump(c, 0x52ced6u); return; }  /* 0052cec6 JE 0x52ced6 */
    c->eip = 0x52cec6u; recomp_jump(c, 0x52cec8u); return;
}
__attribute__((noinline)) void fn_0052cec8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0052cec8 MOV EDI,dword ptr [EDI + 0x8] */
    {   /* 0052cecb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52cecdu; recomp_jump(c, 0x52ced6u); return; }  /* 0052cecd JE 0x52ced6 */
    c->eip = 0x52cecdu; recomp_jump(c, 0x52cecfu); return;
}
__attribute__((noinline)) void fn_0052cecf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0052cecf MOV ECX,EDI */
    {   /* 0052ced1 CALL 0x73fd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ced6u);
        recomp_call(c, 0x73fd20u);
    }
    c->eip = 0x52ced1u; recomp_jump(c, 0x52ced6u); return;
}
__attribute__((noinline)) void fn_0052ced6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0052ced6 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0052ceda MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0052cedd MOV dword ptr [ESP + 0x1c],EDX */
    c->eip = 0x52cee1u; recomp_jump(c, 0x52cdb0u); return;  /* 0052cee1 JMP 0x52cdb0 */
}
__attribute__((noinline)) void fn_0052cee6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x4cu));  /* 0052cee6 MOV EBX,dword ptr [ESP + 0x4c] */
    c->r[0] = rd32((c->r[3] + 0x20u));  /* 0052ceea MOV EAX,dword ptr [EBX + 0x20] */
    {   /* 0052ceed CMP EAX,0x1 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x52cef0u; recomp_jump(c, 0x52cf5bu); return; }  /* 0052cef0 JBE 0x52cf5b */
    c->eip = 0x52cef0u; recomp_jump(c, 0x52cef2u); return;
}
__attribute__((noinline)) void fn_0052cef2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xf0u);  /* 0052cef2 LEA EAX,dword ptr [ESP + 0xf0] */
    {   /* 0052cef9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x108u);  /* 0052cefa LEA ECX,dword ptr [ESP + 0x108] */
    {   /* 0052cf01 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052cf02 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cf07u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x52cf02u; recomp_jump(c, 0x52cf07u); return;
}
__attribute__((noinline)) void fn_0052cf07(X86 *RECOMP_CTX c) {
    {   /* 0052cf07 ADD ESP,0x8 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x104u)));  /* 0052cf0a FLD float ptr [ESP + 0x104] */
    {   /* 0052cf11 FISTP dword ptr [ESP + 0x64] */
        wr32((c->r[4] + 0x64u), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x108u)));  /* 0052cf15 FLD float ptr [ESP + 0x108] */
    {   /* 0052cf1c FISTP dword ptr [ESP + 0x7c] */
        wr32((c->r[4] + 0x7cu), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x7cu));  /* 0052cf20 MOV EAX,dword ptr [ESP + 0x7c] */
    c->r[2] = rd32((c->r[3] + 0x28u));  /* 0052cf24 MOV EDX,dword ptr [EBX + 0x28] */
    c->r[1] = rd32((c->r[3] + 0x20u));  /* 0052cf27 MOV ECX,dword ptr [EBX + 0x20] */
    c->r[0] = sar32_f(c, c->r[0], 0xcu);  /* 0052cf2a SAR EAX,0xc */
    {   /* 0052cf2d SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 0052cf2f MOV EDX,dword ptr [ESP + 0x64] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 0052cf33 IMUL EAX,ECX */
    {   /* 0052cf36 MOVAPS XMM1,xmmword ptr [ESP + 0xf0] */
        uint32_t s0_ = rd32((c->r[4] + 0xf0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xf0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xf0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xf0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[2] = sar32_f(c, c->r[2], 0xcu);  /* 0052cf3e SAR EDX,0xc */
    {   /* 0052cf41 ADD EAX,EDX */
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
    {   /* 0052cf43 SUB EAX,dword ptr [EBX + 0x24] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[3] + 0x24u));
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
    c->r[2] = c->r[1];  /* 0052cf46 MOV EDX,ECX */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[1]);  /* 0052cf48 IMUL EDX,ECX */
    {   /* 0052cf4b CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x52cf4du; recomp_jump(c, 0x52cf6fu); return; }  /* 0052cf4d JAE 0x52cf6f */
    c->eip = 0x52cf4du; recomp_jump(c, 0x52cf4fu); return;
}
__attribute__((noinline)) void fn_0052cf4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x18u));  /* 0052cf4f MOV ECX,dword ptr [EBX + 0x18] */
    fpush(c, (double)rdf32((c->r[1] + c->r[0] * 4u)));  /* 0052cf52 FLD float ptr [ECX + EAX*0x4] */
    {   /* 0052cf55 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52cf59u; recomp_jump(c, 0x52cf77u); return;  /* 0052cf59 JMP 0x52cf77 */
}
__attribute__((noinline)) void fn_0052cf5b(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0052cf5b MOV EDX,EAX */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[0]);  /* 0052cf5d IMUL EDX,EAX */
    {   /* 0052cf60 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x52cf62u; recomp_jump(c, 0x52cf6fu); return; }  /* 0052cf62 JBE 0x52cf6f */
    c->eip = 0x52cf62u; recomp_jump(c, 0x52cf64u); return;
}
__attribute__((noinline)) void fn_0052cf64(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 0052cf64 MOV EAX,dword ptr [EBX + 0x18] */
    c->r[1] = rd32(c->r[0]);  /* 0052cf67 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0052cf69 MOV dword ptr [ESP + 0x20],ECX */
    c->eip = 0x52cf6du; recomp_jump(c, 0x52cf77u); return;  /* 0052cf6d JMP 0x52cf77 */
}
__attribute__((noinline)) void fn_0052cf6f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0xff7fffffu));  /* 0052cf6f MOV dword ptr [ESP + 0x20],0xff7fffff */
    c->eip = 0x52cf6fu; recomp_jump(c, 0x52cf77u); return;
}
__attribute__((noinline)) void fn_0052cf77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0052cf77 FLD float ptr [ESP + 0x20] */
    {   /* 0052cf7b MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052cf7e FADD float ptr [ESP + 0x74] */
        double v_ = (double)rdf32((c->r[4] + 0x74u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = (c->r[4] + 0x6cu);  /* 0052cf82 LEA EDX,dword ptr [ESP + 0x6c] */
    {   /* 0052cf86 SHUFPS XMM0,XMM1,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0052cf8a MOVSS dword ptr [EDX],XMM0 */
    {   /* 0052cf8e FCOMP float ptr [ESP + 0x6c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x6cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052cf92 FNSTSW AX */
    {   /* 0052cf94 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52cf97u; recomp_jump(c, 0x52cfa9u); return; }  /* 0052cf97 JP 0x52cfa9 */
    c->eip = 0x52cf97u; recomp_jump(c, 0x52cf99u); return;
}
__attribute__((noinline)) void fn_0052cf99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052cf99 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0052cf9d MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0052cfa0 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x52cfa4u; recomp_jump(c, 0x52cdb0u); return;  /* 0052cfa4 JMP 0x52cdb0 */
}
__attribute__((noinline)) void fn_0052cfa9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052cfa9 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0xc0u);  /* 0052cfab LEA EAX,dword ptr [ESP + 0xc0] */
    {   /* 0052cfb2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052cfb3 MOV ECX,EDI */
    {   /* 0052cfb5 CALL dword ptr [EDX + 0xb0] */
        uint32_t t_ = rd32((c->r[2] + 0xb0u));
        c->r[4] -= 4; wr32(c->r[4], 0x52cfbbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52cfb5u; recomp_jump(c, 0x52cfbbu); return;
}
__attribute__((noinline)) void fn_0052cfbb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xc8u)));  /* 0052cfbb FLD float ptr [ESP + 0xc8] */
    {   /* 0052cfc2 FCOMP float ptr [ESP + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x20u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052cfc6 FNSTSW AX */
    {   /* 0052cfc8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52cfcbu; recomp_jump(c, 0x52d5b1u); return; }  /* 0052cfcb JP 0x52d5b1 */
    c->eip = 0x52cfcbu; recomp_jump(c, 0x52cfd1u); return;
}
__attribute__((noinline)) void fn_0052cfd1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0052cfd1 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0052cfd4 MOVAPS XMM0,xmmword ptr [ECX + 0x20] */
        uint32_t s0_ = rd32((c->r[1] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0052cfd8 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 0052cfdb MOVAPS xmmword ptr [ESP + 0x110],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x110u) + 0u, s0_);
        wr32((c->r[4] + 0x110u) + 4u, s1_);
        wr32((c->r[4] + 0x110u) + 8u, s2_);
        wr32((c->r[4] + 0x110u) + 12u, s3_);
    }
    {   /* 0052cfe3 MOVAPS XMM0,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052cfea MOVAPS xmmword ptr [ESP + 0x170],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x170u) + 0u, s0_);
        wr32((c->r[4] + 0x170u) + 4u, s1_);
        wr32((c->r[4] + 0x170u) + 8u, s2_);
        wr32((c->r[4] + 0x170u) + 12u, s3_);
    }
    {   /* 0052cff2 CALL 0x72b0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52cff7u);
        recomp_call(c, 0x72b0f0u);
    }
    c->eip = 0x52cff2u; recomp_jump(c, 0x52cff7u); return;
}
__attribute__((noinline)) void fn_0052cff7(X86 *RECOMP_CTX c) {
    {   /* 0052cff7 FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xd8u)));  /* 0052cffb FLD float ptr [ESP + 0xd8] */
    {   /* 0052d002 FSUB float ptr [ESP + 0xc8] */
        double v_ = (double)rdf32((c->r[4] + 0xc8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(0x9f833cu));  /* 0052d009 FLD float ptr [0x9f833c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0052d00f FMUL ST1 */
    {   /* 0052d011 FADD float ptr [ESP + 0xc8] */
        double v_ = (double)rdf32((c->r[4] + 0xc8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0052d018 FLD float ptr [ESP + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0052d01c FSUB ST1 */
    fxch(c, 2);  /* 0052d01e FXCH ST0,ST2 */
    {   /* 0052d020 FMUL float ptr [0xa1250c] */
        double v_ = (double)rdf32(0xa1250cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052d026 FADD float ptr [ESP + 0xc8] */
        double v_ = (double)rdf32((c->r[4] + 0xc8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0052d02d FSUB ST1 */
    {   /* 0052d02f FDIVP ST2 */
        fset(c, 2, fx87(c, fdivz(c, ST(c, 2), ST(c, 0))));
        fdrop(c);
    }
    fxch(c, 1);  /* 0052d031 FXCH ST0,ST1 */
    {   /* 0052d033 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0052d037 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0052d039 FLD float ptr [ESP + 0x24] */
    {   /* 0052d03d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d043 FNSTSW AX */
    {   /* 0052d045 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d048u; recomp_jump(c, 0x52d05au); return; }  /* 0052d048 JP 0x52d05a */
    c->eip = 0x52d048u; recomp_jump(c, 0x52d04au); return;
}
__attribute__((noinline)) void fn_0052d04a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0052d04a MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0052d04e MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0052d051 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x52d055u; recomp_jump(c, 0x52cdb0u); return;  /* 0052d055 JMP 0x52cdb0 */
}
__attribute__((noinline)) void fn_0052d05a(X86 *RECOMP_CTX c) {
    {   /* 0052d05a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d05b CALL 0x52b2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d060u);
        recomp_call(c, 0x52b2b0u);
    }
    c->eip = 0x52d05bu; recomp_jump(c, 0x52d060u); return;
}
__attribute__((noinline)) void fn_0052d060(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0052d060 FLD float ptr [ESP + 0x28] */
    {   /* 0052d064 FCOMP float ptr [0xabd270] */
        fcom(c, ST(c, 0), (double)rdf32(0xabd270u));
        fdrop(c);
    }
    {   /* 0052d06a ADD ESP,0x4 */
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
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x1u));  /* 0052d06d MOV byte ptr [ESP + 0x1b],0x1 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d072 FNSTSW AX */
    {   /* 0052d074 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d077u; recomp_jump(c, 0x52d105u); return; }  /* 0052d077 JP 0x52d105 */
    c->eip = 0x52d077u; recomp_jump(c, 0x52d07du); return;
}
__attribute__((noinline)) void fn_0052d07d(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0052d07d FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d083 FNSTSW AX */
    {   /* 0052d085 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d088u; recomp_jump(c, 0x52d105u); return; }  /* 0052d088 JNE 0x52d105 */
    c->eip = 0x52d088u; recomp_jump(c, 0x52d08au); return;
}
__attribute__((noinline)) void fn_0052d08a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0052d08a FLD float ptr [ESP + 0x24] */
    {   /* 0052d08e FCOMP float ptr [0xabd26c] */
        fcom(c, ST(c, 0), (double)rdf32(0xabd26cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d094 FNSTSW AX */
    {   /* 0052d096 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d099u; recomp_jump(c, 0x52d0a5u); return; }  /* 0052d099 JNE 0x52d0a5 */
    c->eip = 0x52d099u; recomp_jump(c, 0x52d09bu); return;
}
__attribute__((noinline)) void fn_0052d09b(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0052d09b FSTP ST0 */
    fpush(c, (double)rdf32(0xabd268u));  /* 0052d09d FLD float ptr [0xabd268] */
    c->eip = 0x52d0a3u; recomp_jump(c, 0x52d0d9u); return;  /* 0052d0a3 JMP 0x52d0d9 */
}
__attribute__((noinline)) void fn_0052d0a5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0052d0a5 FLD float ptr [ESP + 0x24] */
    {   /* 0052d0a9 FCOMP float ptr [0xabd264] */
        fcom(c, ST(c, 0), (double)rdf32(0xabd264u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d0af FNSTSW AX */
    {   /* 0052d0b1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d0b4u; recomp_jump(c, 0x52d0c0u); return; }  /* 0052d0b4 JNE 0x52d0c0 */
    c->eip = 0x52d0b4u; recomp_jump(c, 0x52d0b6u); return;
}
__attribute__((noinline)) void fn_0052d0b6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0052d0b6 FSTP ST0 */
    fpush(c, (double)rdf32(0xadc3bcu));  /* 0052d0b8 FLD float ptr [0xadc3bc] */
    c->eip = 0x52d0beu; recomp_jump(c, 0x52d0d9u); return;  /* 0052d0be JMP 0x52d0d9 */
}
__attribute__((noinline)) void fn_0052d0c0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0052d0c0 FLD float ptr [ESP + 0x24] */
    {   /* 0052d0c4 FCOMP float ptr [0xadc3b8] */
        fcom(c, ST(c, 0), (double)rdf32(0xadc3b8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d0ca FNSTSW AX */
    {   /* 0052d0cc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d0cfu; recomp_jump(c, 0x52d0d9u); return; }  /* 0052d0cf JNE 0x52d0d9 */
    c->eip = 0x52d0cfu; recomp_jump(c, 0x52d0d1u); return;
}
__attribute__((noinline)) void fn_0052d0d1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0052d0d1 FSTP ST0 */
    fpush(c, (double)rdf32(0xabd260u));  /* 0052d0d3 FLD float ptr [0xabd260] */
    c->eip = 0x52d0d3u; recomp_jump(c, 0x52d0d9u); return;
}
__attribute__((noinline)) void fn_0052d0d9(X86 *RECOMP_CTX c) {
    {   /* 0052d0d9 MOVAPS XMM0,xmmword ptr [ESP + 0x170] */
        uint32_t s0_ = rd32((c->r[4] + 0x170u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x170u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x170u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x170u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 0052d0e1 LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 0052d0e5 SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    wrf32(c->r[1], xmm_f32(c, 0));  /* 0052d0e9 MOVSS dword ptr [ECX],XMM0 */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 0052d0ed FLD float ptr [ESP + 0x58] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0052d0f1 FABS */
    {   /* 0052d0f3 FCOMP float ptr [0xabd25c] */
        fcom(c, ST(c, 0), (double)rdf32(0xabd25cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d0f9 FNSTSW AX */
    {   /* 0052d0fb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d0feu; recomp_jump(c, 0x52d105u); return; }  /* 0052d0fe JP 0x52d105 */
    c->eip = 0x52d0feu; recomp_jump(c, 0x52d100u); return;
}
__attribute__((noinline)) void fn_0052d100(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x0u));  /* 0052d100 MOV byte ptr [ESP + 0x1b],0x0 */
    c->eip = 0x52d100u; recomp_jump(c, 0x52d105u); return;
}
__attribute__((noinline)) void fn_0052d105(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x78u));  /* 0052d105 MOV EDX,dword ptr [ESI + 0x78] */
    fset(c, 0, -(ST(c, 0)));  /* 0052d108 FCHS */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0052d10a MOV EAX,dword ptr [ESI + 0x6c] */
    wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));  /* 0052d10d FST float ptr [ESP + 0x24] */
    {   /* 0052d111 ADD EDX,EAX */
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
    {   /* 0052d113 FMUL float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052d117 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d11b MOVSS XMM0,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x14u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0052d121 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052d124 SHUFPS XMM1,XMM0,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 0052d128 MULPS XMM1,xmmword ptr [ESP + 0x110] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x110u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x110u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x110u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x110u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d130 MOVAPS xmmword ptr [ESP + 0x160],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x160u) + 0u, s0_);
        wr32((c->r[4] + 0x160u) + 4u, s1_);
        wr32((c->r[4] + 0x160u) + 8u, s2_);
        wr32((c->r[4] + 0x160u) + 12u, s3_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d138u; recomp_jump(c, 0x52d38eu); return; }  /* 0052d138 JNE 0x52d38e */
    c->eip = 0x52d138u; recomp_jump(c, 0x52d13eu); return;
}
__attribute__((noinline)) void fn_0052d13e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x180u);  /* 0052d13e LEA EAX,dword ptr [ESP + 0x180] */
    {   /* 0052d145 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052d146 MOV ECX,EDI */
    {   /* 0052d148 CALL 0x735ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d14du);
        recomp_call(c, 0x735ee0u);
    }
    c->eip = 0x52d148u; recomp_jump(c, 0x52d14du); return;
}
__attribute__((noinline)) void fn_0052d14d(X86 *RECOMP_CTX c) {
    {   /* 0052d14d MOVAPS XMM0,xmmword ptr [ESP + 0x180] */
        uint32_t s0_ = rd32((c->r[4] + 0x180u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x180u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x180u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x180u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052d155 MOVAPS XMM1,xmmword ptr [ESP + 0x190] */
        uint32_t s0_ = rd32((c->r[4] + 0x190u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x190u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x190u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x190u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052d15d SUBPS XMM1,XMM0 */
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
    {   /* 0052d160 MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0052d165 FLD float ptr [ESP + 0x30] */
    {   /* 0052d169 FCOMP float ptr [ESP + 0x34] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x34u)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x0u));  /* 0052d16d MOV dword ptr [ESP + 0x90],0x0 */
    wr32((c->r[4] + 0x94u), (uint32_t)(0x0u));  /* 0052d178 MOV dword ptr [ESP + 0x94],0x0 */
    wr32((c->r[4] + 0x98u), (uint32_t)(0x0u));  /* 0052d183 MOV dword ptr [ESP + 0x98],0x0 */
    wr32((c->r[4] + 0x9cu), (uint32_t)(0x0u));  /* 0052d18e MOV dword ptr [ESP + 0x9c],0x0 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d199 FNSTSW AX */
    {   /* 0052d19b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d19eu; recomp_jump(c, 0x52d1bdu); return; }  /* 0052d19e JP 0x52d1bd */
    c->eip = 0x52d19eu; recomp_jump(c, 0x52d1a0u); return;
}
__attribute__((noinline)) void fn_0052d1a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0052d1a0 FLD float ptr [ESP + 0x34] */
    {   /* 0052d1a4 FCOMP float ptr [ESP + 0x38] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d1a8 FNSTSW AX */
    {   /* 0052d1aa TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d1adu; recomp_jump(c, 0x52d1b6u); return; }  /* 0052d1ad JP 0x52d1b6 */
    c->eip = 0x52d1adu; recomp_jump(c, 0x52d1afu); return;
}
__attribute__((noinline)) void fn_0052d1af(X86 *RECOMP_CTX c) {
    c->r[1] = 0x2u;  /* 0052d1af MOV ECX,0x2 */
    c->eip = 0x52d1b4u; recomp_jump(c, 0x52d1d5u); return;  /* 0052d1b4 JMP 0x52d1d5 */
}
__attribute__((noinline)) void fn_0052d1b6(X86 *RECOMP_CTX c) {
    c->r[1] = 0x1u;  /* 0052d1b6 MOV ECX,0x1 */
    c->eip = 0x52d1bbu; recomp_jump(c, 0x52d1d5u); return;  /* 0052d1bb JMP 0x52d1d5 */
}
__attribute__((noinline)) void fn_0052d1bd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0052d1bd FLD float ptr [ESP + 0x30] */
    {   /* 0052d1c1 FCOMP float ptr [ESP + 0x38] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d1c5 FNSTSW AX */
    {   /* 0052d1c7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d1cau; recomp_jump(c, 0x52d1d3u); return; }  /* 0052d1ca JP 0x52d1d3 */
    c->eip = 0x52d1cau; recomp_jump(c, 0x52d1ccu); return;
}
__attribute__((noinline)) void fn_0052d1cc(X86 *RECOMP_CTX c) {
    c->r[1] = 0x2u;  /* 0052d1cc MOV ECX,0x2 */
    c->eip = 0x52d1d1u; recomp_jump(c, 0x52d1d5u); return;  /* 0052d1d1 JMP 0x52d1d5 */
}
__attribute__((noinline)) void fn_0052d1d3(X86 *RECOMP_CTX c) {
    {   /* 0052d1d3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52d1d3u; recomp_jump(c, 0x52d1d5u); return;
}
__attribute__((noinline)) void fn_0052d1d5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0052d1d5 FLD float ptr [ESP + 0x30] */
    {   /* 0052d1d9 FCOMP float ptr [ESP + 0x34] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x34u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d1dd FNSTSW AX */
    {   /* 0052d1df TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d1e2u; recomp_jump(c, 0x52d201u); return; }  /* 0052d1e2 JNE 0x52d201 */
    c->eip = 0x52d1e2u; recomp_jump(c, 0x52d1e4u); return;
}
__attribute__((noinline)) void fn_0052d1e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0052d1e4 FLD float ptr [ESP + 0x34] */
    {   /* 0052d1e8 FCOMP float ptr [ESP + 0x38] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d1ec FNSTSW AX */
    {   /* 0052d1ee TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d1f1u; recomp_jump(c, 0x52d1fau); return; }  /* 0052d1f1 JNE 0x52d1fa */
    c->eip = 0x52d1f1u; recomp_jump(c, 0x52d1f3u); return;
}
__attribute__((noinline)) void fn_0052d1f3(X86 *RECOMP_CTX c) {
    c->r[3] = 0x2u;  /* 0052d1f3 MOV EBX,0x2 */
    c->eip = 0x52d1f8u; recomp_jump(c, 0x52d219u); return;  /* 0052d1f8 JMP 0x52d219 */
}
__attribute__((noinline)) void fn_0052d1fa(X86 *RECOMP_CTX c) {
    c->r[3] = 0x1u;  /* 0052d1fa MOV EBX,0x1 */
    c->eip = 0x52d1ffu; recomp_jump(c, 0x52d219u); return;  /* 0052d1ff JMP 0x52d219 */
}
__attribute__((noinline)) void fn_0052d201(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0052d201 FLD float ptr [ESP + 0x30] */
    {   /* 0052d205 FCOMP float ptr [ESP + 0x38] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d209 FNSTSW AX */
    {   /* 0052d20b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d20eu; recomp_jump(c, 0x52d217u); return; }  /* 0052d20e JNE 0x52d217 */
    c->eip = 0x52d20eu; recomp_jump(c, 0x52d210u); return;
}
__attribute__((noinline)) void fn_0052d210(X86 *RECOMP_CTX c) {
    c->r[3] = 0x2u;  /* 0052d210 MOV EBX,0x2 */
    c->eip = 0x52d215u; recomp_jump(c, 0x52d219u); return;  /* 0052d215 JMP 0x52d219 */
}
__attribute__((noinline)) void fn_0052d217(X86 *RECOMP_CTX c) {
    {   /* 0052d217 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52d217u; recomp_jump(c, 0x52d219u); return;
}
__attribute__((noinline)) void fn_0052d219(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[3] * 4u + 0x30u)));  /* 0052d219 FLD float ptr [ESP + EBX*0x4 + 0x30] */
    c->r[0] = (c->r[4] + c->r[1] * 4u + 0x30u);  /* 0052d21d LEA EAX,dword ptr [ESP + ECX*0x4 + 0x30] */
    {   /* 0052d221 FMUL float ptr [0xa12508] */
        double v_ = (double)rdf32(0xa12508u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0052d227 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0052d22b FCOMP float ptr [EAX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[0]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d22d FNSTSW AX */
    {   /* 0052d22f TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52d232u; recomp_jump(c, 0x52d385u); return; }  /* 0052d232 JP 0x52d385 */
    c->eip = 0x52d232u; recomp_jump(c, 0x52d238u); return;
}
__attribute__((noinline)) void fn_0052d238(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0052d238 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0052d23c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d23d CALL 0x6c7160 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d242u);
        recomp_call(c, 0x6c7160u);
    }
    c->eip = 0x52d23du; recomp_jump(c, 0x52d242u); return;
}
__attribute__((noinline)) void fn_0052d242(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0052d242 MOV EDX,dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32(c->r[2]));  /* 0052d246 FLD float ptr [EDX] */
    c->r[0] = rd32(c->r[7]);  /* 0052d248 MOV EAX,dword ptr [EDI] */
    {   /* 0052d24a FDIV float ptr [ESP + EBX*0x4 + 0x34] */
        double v_ = (double)rdf32((c->r[4] + c->r[3] * 4u + 0x34u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0052d24e ADD ESP,0x4 */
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
    c->r[1] = (c->r[4] + 0xb0u);  /* 0052d251 LEA ECX,dword ptr [ESP + 0xb0] */
    {   /* 0052d258 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052d259 MOV ECX,EDI */
    {   /* 0052d25b FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d25d FMUL float ptr [0x9eb6c0] */
        double v_ = (double)rdf32(0x9eb6c0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052d263 FSTP float ptr [ESP + EBX*0x4 + 0x94] */
        wrf32((c->r[4] + c->r[3] * 4u + 0x94u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d26a CALL dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x52d270u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d26au; recomp_jump(c, 0x52d270u); return;
}
__attribute__((noinline)) void fn_0052d270(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xbcu)));  /* 0052d270 FLD float ptr [ESP + 0xbc] */
    {   /* 0052d277 MOVAPS XMM0,xmmword ptr [ESP + 0xb0] */
        uint32_t s0_ = rd32((c->r[4] + 0xb0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xb0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xb0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xb0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052d27f FMUL float ptr [ESP + 0xbc] */
        double v_ = (double)rdf32((c->r[4] + 0xbcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052d286 MOVAPS XMM1,xmmword ptr [ESP + 0x90] */
        uint32_t s0_ = rd32((c->r[4] + 0x90u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x90u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x90u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x90u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052d28e MOVAPS xmmword ptr [ESP + 0x120],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x120u) + 0u, s0_);
        wr32((c->r[4] + 0x120u) + 4u, s1_);
        wr32((c->r[4] + 0x120u) + 8u, s2_);
        wr32((c->r[4] + 0x120u) + 12u, s3_);
    }
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0052d296 MOV EAX,dword ptr [ESI + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0052d299 FADD ST0,ST0 */
    wr32((c->r[4] + 0x12cu), (uint32_t)(0x0u));  /* 0052d29b MOV dword ptr [ESP + 0x12c],0x0 */
    {   /* 0052d2a6 MOVAPS XMM2,xmmword ptr [ESP + 0x120] */
        uint32_t s0_ = rd32((c->r[4] + 0x120u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x120u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x120u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x120u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052d2ae MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052d2b1 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0052d2b7 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d2ba MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0052d2bd SHUFPS XMM4,XMM0,0x55 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d1_;
        c->xmm[4][1] = d1_;
        c->xmm[4][2] = s1_;
        c->xmm[4][3] = s1_;
    }
    xmm_set_f32(c, 4, xmm_f32(c, 4) + xmm_f32(c, 0));  /* 0052d2c1 ADDSS XMM4,XMM0 */
    {   /* 0052d2c5 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d2c9 MOVSS XMM3,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0x14u)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    {   /* 0052d2cf MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0052d2d2 SHUFPS XMM5,XMM0,0xaa */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d2_;
        c->xmm[5][1] = d2_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s2_;
    }
    xmm_set_f32(c, 5, xmm_f32(c, 5) + xmm_f32(c, 4));  /* 0052d2d6 ADDSS XMM5,XMM4 */
    c->r[2] = (c->r[4] + 0x54u);  /* 0052d2da LEA EDX,dword ptr [ESP + 0x54] */
    wrf32(c->r[2], xmm_f32(c, 5));  /* 0052d2de MOVSS dword ptr [EDX],XMM5 */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 0052d2e2 FLD float ptr [ESP + 0x54] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0052d2e6 FADD ST0,ST0 */
    {   /* 0052d2e8 MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0052d2eb SHUFPS XMM5,XMM1,0xc9 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d2_;
        c->xmm[5][2] = s0_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0052d2ef MOVAPS XMM6,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 0052d2f2 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d2f6 SHUFPS XMM6,XMM2,0xd2 */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[6][0] = d2_;
        c->xmm[6][1] = d0_;
        c->xmm[6][2] = s1_;
        c->xmm[6][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0xbcu)));  /* 0052d2fa FLD float ptr [ESP + 0xbc] */
    {   /* 0052d301 MOVSS XMM0,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x14u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0052d307 MULPS XMM6,XMM5 */
        float a0_ = sse_float(c->xmm[6][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[6][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[6][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[6][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[6][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[6][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[6][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[6][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0052d30a FADD ST0,ST0 */
    {   /* 0052d30c MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0052d30f SHUFPS XMM5,XMM1,0xd2 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = d2_;
        c->xmm[5][1] = d0_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0052d313 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 0052d316 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d31a MOVSS XMM4,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 4, rdf32((c->r[4] + 0x14u)));
        c->xmm[4][1] = 0u;
        c->xmm[4][2] = 0u;
        c->xmm[4][3] = 0u;
    }
    {   /* 0052d320 SHUFPS XMM7,XMM2,0xc9 */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = d1_;
        c->xmm[7][1] = d2_;
        c->xmm[7][2] = s0_;
        c->xmm[7][3] = s3_;
    }
    {   /* 0052d324 MULPS XMM7,XMM5 */
        float a0_ = sse_float(c->xmm[7][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[7][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[7][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[7][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[7][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[7][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[7][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[7][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d327 MOVAPS XMM5,XMM4 */
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0052d32a SHUFPS XMM5,XMM4,0x0 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[5][0] = d0_;
        c->xmm[5][1] = d0_;
        c->xmm[5][2] = s0_;
        c->xmm[5][3] = s0_;
    }
    {   /* 0052d32e MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0052d331 SHUFPS XMM4,XMM0,0x0 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d0_;
        c->xmm[4][1] = d0_;
        c->xmm[4][2] = s0_;
        c->xmm[4][3] = s0_;
    }
    {   /* 0052d335 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d337 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052d33a SHUFPS XMM0,XMM3,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0052d33e MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d341 SUBPS XMM7,XMM6 */
        float a0_ = sse_float(c->xmm[7][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[7][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[7][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[7][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[7][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[7][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[7][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[7][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0052d344 MULPS XMM4,XMM2 */
        float a0_ = sse_float(c->xmm[4][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[4][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[4][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[4][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[4][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[4][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[4][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[4][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d347 ADDPS XMM0,XMM4 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0052d34a PUSH 0xff7fff00 */
        uint32_t v_ = 0xff7fff00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d34f MULPS XMM5,XMM7 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[7][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[7][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[7][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[7][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d352 ADDPS XMM0,XMM5 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0052d355 MOVAPS xmmword ptr [ESP + 0xa8],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa8u) + 0u, s0_);
        wr32((c->r[4] + 0xa8u) + 4u, s1_);
        wr32((c->r[4] + 0xa8u) + 8u, s2_);
        wr32((c->r[4] + 0xa8u) + 12u, s3_);
    }
    {   /* 0052d35d MOVAPS XMM1,xmmword ptr [EAX + 0x60] */
        uint32_t s0_ = rd32((c->r[0] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x60u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052d361 ADD EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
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
    c->r[1] = (c->r[4] + 0xa8u);  /* 0052d364 LEA ECX,dword ptr [ESP + 0xa8] */
    {   /* 0052d36b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb49788u);  /* 0052d36c MOV ECX,dword ptr [0xb49788] */
    {   /* 0052d372 ADDPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0052d375 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d376 MOVAPS xmmword ptr [ESP + 0xb0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xb0u) + 0u, s0_);
        wr32((c->r[4] + 0xb0u) + 4u, s1_);
        wr32((c->r[4] + 0xb0u) + 8u, s2_);
        wr32((c->r[4] + 0xb0u) + 12u, s3_);
    }
    {   /* 0052d37e CALL 0x74bae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d383u);
        recomp_call(c, 0x74bae0u);
    }
    c->eip = 0x52d37eu; recomp_jump(c, 0x52d383u); return;
}
__attribute__((noinline)) void fn_0052d383(X86 *RECOMP_CTX c) {
    c->eip = 0x52d383u; recomp_jump(c, 0x52d39du); return;  /* 0052d383 JMP 0x52d39d */
}
__attribute__((noinline)) void fn_0052d385(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x50u));  /* 0052d385 MOV EDX,dword ptr [ESI + 0x50] */
    {   /* 0052d388 MOVAPS XMM0,xmmword ptr [EDX + 0x60] */
        uint32_t s0_ = rd32((c->r[2] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->eip = 0x52d38cu; recomp_jump(c, 0x52d395u); return;  /* 0052d38c JMP 0x52d395 */
}
__attribute__((noinline)) void fn_0052d38e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0052d38e MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0052d391 MOVAPS XMM0,xmmword ptr [EAX + 0x60] */
        uint32_t s0_ = rd32((c->r[0] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->eip = 0x52d391u; recomp_jump(c, 0x52d395u); return;
}
__attribute__((noinline)) void fn_0052d395(X86 *RECOMP_CTX c) {
    {   /* 0052d395 MOVAPS xmmword ptr [ESP + 0xa0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    c->eip = 0x52d395u; recomp_jump(c, 0x52d39du); return;
}
__attribute__((noinline)) void fn_0052d39d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0052d39d MOV ECX,ESI */
    {   /* 0052d39f CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d3a4u);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x52d39fu; recomp_jump(c, 0x52d3a4u); return;
}
__attribute__((noinline)) void fn_0052d3a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0052d3a4 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0052d3a7 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0052d3aa MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0xa0u);  /* 0052d3ac LEA EAX,dword ptr [ESP + 0xa0] */
    {   /* 0052d3b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x164u);  /* 0052d3b4 LEA EAX,dword ptr [ESP + 0x164] */
    {   /* 0052d3bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d3bc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d3bd CALL dword ptr [EDX + 0x68] */
        uint32_t t_ = rd32((c->r[2] + 0x68u));
        c->r[4] -= 4; wr32(c->r[4], 0x52d3c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d3bdu; recomp_jump(c, 0x52d3c0u); return;
}
__attribute__((noinline)) void fn_0052d3c0(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f0cd8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[1] = c->r[6];  /* 0052d3ca MOV ECX,ESI */
    {   /* 0052d3cc FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d3d0 MOVSS XMM0,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x14u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0052d3d6 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052d3d9 SHUFPS XMM1,XMM0,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 0052d3dd MULPS XMM1,xmmword ptr [ESP + 0x110] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x110u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x110u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x110u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x110u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d3e5 MOVAPS xmmword ptr [ESP + 0x140],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x140u) + 0u, s0_);
        wr32((c->r[4] + 0x140u) + 4u, s1_);
        wr32((c->r[4] + 0x140u) + 8u, s2_);
        wr32((c->r[4] + 0x140u) + 12u, s3_);
    }
    {   /* 0052d3ed CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d3f2u);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x52d3edu; recomp_jump(c, 0x52d3f2u); return;
}
__attribute__((noinline)) void fn_0052d3f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0052d3f2 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0052d3f5 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x140u);  /* 0052d3f7 LEA EAX,dword ptr [ESP + 0x140] */
    {   /* 0052d3fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d3ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d400 CALL dword ptr [EDX + 0x6c] */
        uint32_t t_ = rd32((c->r[2] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x52d403u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d400u; recomp_jump(c, 0x52d403u); return;
}
__attribute__((noinline)) void fn_0052d403(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0052d403 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 0052d406 MOVAPS XMM0,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0052d40d MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0052d411 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052d413 MOVAPS xmmword ptr [ESP + 0x80],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x80u) + 0u, s0_);
        wr32((c->r[4] + 0x80u) + 4u, s1_);
        wr32((c->r[4] + 0x80u) + 8u, s2_);
        wr32((c->r[4] + 0x80u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 0052d41b FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0x88u), (uint32_t)(0x0u));  /* 0052d422 MOV dword ptr [ESP + 0x88],0x0 */
    if (c->eflags_zf) { c->eip = 0x52d42du; recomp_jump(c, 0x52d456u); return; }  /* 0052d42d JE 0x52d456 */
    c->eip = 0x52d42du; recomp_jump(c, 0x52d42fu); return;
}
__attribute__((noinline)) void fn_0052d42f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xaddab8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052d438 FMUL float ptr [0x9f0cd8] */
        double v_ = (double)rdf32(0x9f0cd8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, 1.44269504088896340736);  /* 0052d43e FLDL2E */
    {   /* 0052d440 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0052d442 FLD ST0 */
    fset(c, 0, fx87_exact(c, fround_cw(c, ST(c, 0))));  /* 0052d444 FRNDINT */
    fxch(c, 1);  /* 0052d446 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0052d448 FSUB ST1 */
    fset(c, 0, fx87_exact(c, expm1(ST(c, 0) * M_LN2)));  /* 0052d44a F2XM1 */
    fpush(c, 1.0);  /* 0052d44c FLD1 */
    {   /* 0052d44e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87_exact(c, fscale(ST(c, 0), ST(c, 1))));  /* 0052d450 FSCALE */
    {   /* 0052d452 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    {   /* 0052d454 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52d454u; recomp_jump(c, 0x52d456u); return;
}
__attribute__((noinline)) void fn_0052d456(X86 *RECOMP_CTX c) {
    {   /* 0052d456 MOVAPS XMM1,xmmword ptr [ESP + 0x80] */
        uint32_t s0_ = rd32((c->r[4] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x80u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052d45e MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052d461 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d464 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052d467 SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    {   /* 0052d46b MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 0052d46e ADDSS XMM2,XMM0 */
    {   /* 0052d472 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0052d476 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 0052d479 ADDSS XMM0,XMM2 */
    {   /* 0052d47d MOVAPS xmmword ptr [ESP + 0x130],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x130u) + 0u, s0_);
        wr32((c->r[4] + 0x130u) + 4u, s1_);
        wr32((c->r[4] + 0x130u) + 8u, s2_);
        wr32((c->r[4] + 0x130u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0052d485 SQRTSS XMM0,XMM0 */
    wrf32((c->r[4] + 0x130u), xmm_f32(c, 0));  /* 0052d489 MOVSS dword ptr [ESP + 0x130],XMM0 */
    {   /* 0052d492 MOVAPS XMM0,xmmword ptr [ESP + 0x130] */
        uint32_t s0_ = rd32((c->r[4] + 0x130u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x130u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x130u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x130u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x70u);  /* 0052d49a LEA EDX,dword ptr [ESP + 0x70] */
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0052d49e MOVSS dword ptr [EDX],XMM0 */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 0052d4a2 FLD float ptr [ESP + 0x70] */
    {   /* 0052d4a6 FCOMP float ptr [0xadde68] */
        fcom(c, ST(c, 0), (double)rdf32(0xadde68u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d4ac FNSTSW AX */
    {   /* 0052d4ae TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d4b1u; recomp_jump(c, 0x52d4f4u); return; }  /* 0052d4b1 JNE 0x52d4f4 */
    c->eip = 0x52d4b1u; recomp_jump(c, 0x52d4b3u); return;
}
__attribute__((noinline)) void fn_0052d4b3(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xaddf48u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052d4bc FMUL float ptr [0x9f0cd8] */
        double v_ = (double)rdf32(0x9f0cd8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, 1.44269504088896340736);  /* 0052d4c2 FLDL2E */
    {   /* 0052d4c4 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0052d4c6 FLD ST0 */
    fset(c, 0, fx87_exact(c, fround_cw(c, ST(c, 0))));  /* 0052d4c8 FRNDINT */
    fxch(c, 1);  /* 0052d4ca FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0052d4cc FSUB ST1 */
    fset(c, 0, fx87_exact(c, expm1(ST(c, 0) * M_LN2)));  /* 0052d4ce F2XM1 */
    fpush(c, 1.0);  /* 0052d4d0 FLD1 */
    {   /* 0052d4d2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87_exact(c, fscale(ST(c, 0), ST(c, 1))));  /* 0052d4d4 FSCALE */
    {   /* 0052d4d6 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    {   /* 0052d4d8 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d4dc MOVSS XMM0,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x14u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0052d4e2 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052d4e5 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 0052d4e9 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d4ec MOVAPS xmmword ptr [ESP + 0x80],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x80u) + 0u, s0_);
        wr32((c->r[4] + 0x80u) + 4u, s1_);
        wr32((c->r[4] + 0x80u) + 8u, s2_);
        wr32((c->r[4] + 0x80u) + 12u, s3_);
    }
    c->eip = 0x52d4ecu; recomp_jump(c, 0x52d4f4u); return;
}
__attribute__((noinline)) void fn_0052d4f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0052d4f4 MOV ECX,ESI */
    {   /* 0052d4f6 FSTP float ptr [ESP + 0x88] */
        wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d4fd CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d502u);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x52d4fdu; recomp_jump(c, 0x52d502u); return;
}
__attribute__((noinline)) void fn_0052d502(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0052d502 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[0] = rd32(c->r[1]);  /* 0052d505 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x80u);  /* 0052d507 LEA EDX,dword ptr [ESP + 0x80] */
    {   /* 0052d50e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d50f CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x52d512u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d50fu; recomp_jump(c, 0x52d512u); return;
}
__attribute__((noinline)) void fn_0052d512(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xaddf90u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0052d51b MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0052d51e MOVAPS XMM1,xmmword ptr [EAX + 0xe0] */
        uint32_t s0_ = rd32((c->r[0] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0xe0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = c->r[6];  /* 0052d525 MOV ECX,ESI */
    {   /* 0052d527 FMUL float ptr [0x9f0cd8] */
        double v_ = (double)rdf32(0x9f0cd8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, 1.44269504088896340736);  /* 0052d52d FLDL2E */
    {   /* 0052d52f FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0052d531 FLD ST0 */
    fset(c, 0, fx87_exact(c, fround_cw(c, ST(c, 0))));  /* 0052d533 FRNDINT */
    fxch(c, 1);  /* 0052d535 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0052d537 FSUB ST1 */
    fset(c, 0, fx87_exact(c, expm1(ST(c, 0) * M_LN2)));  /* 0052d539 F2XM1 */
    fpush(c, 1.0);  /* 0052d53b FLD1 */
    {   /* 0052d53d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87_exact(c, fscale(ST(c, 0), ST(c, 1))));  /* 0052d53f FSCALE */
    {   /* 0052d541 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    {   /* 0052d543 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d547 MOVSS XMM0,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x14u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0052d54d MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052d550 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 0052d554 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052d557 MOVAPS xmmword ptr [ESP + 0x150],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x150u) + 0u, s0_);
        wr32((c->r[4] + 0x150u) + 4u, s1_);
        wr32((c->r[4] + 0x150u) + 8u, s2_);
        wr32((c->r[4] + 0x150u) + 12u, s3_);
    }
    {   /* 0052d55f CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d564u);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x52d55fu; recomp_jump(c, 0x52d564u); return;
}
__attribute__((noinline)) void fn_0052d564(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x50u));  /* 0052d564 MOV ESI,dword ptr [ESI + 0x50] */
    c->r[2] = rd32(c->r[6]);  /* 0052d567 MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0x150u);  /* 0052d569 LEA EAX,dword ptr [ESP + 0x150] */
    {   /* 0052d570 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052d571 MOV ECX,ESI */
    {   /* 0052d573 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x52d576u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d573u; recomp_jump(c, 0x52d576u); return;
}
__attribute__((noinline)) void fn_0052d576(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 0052d576 MOV EAX,dword ptr [EDI + 0x18] */
    c->r[1] = c->r[0];  /* 0052d579 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x3u);  /* 0052d57b SHR ECX,0x3 */
    {   /* 0052d57e TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d581u; recomp_jump(c, 0x52d5d6u); return; }  /* 0052d581 JNE 0x52d5d6 */
    c->eip = 0x52d581u; recomp_jump(c, 0x52d583u); return;
}
__attribute__((noinline)) void fn_0052d583(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0052d583 FLD float ptr [ESP + 0x20] */
    {   /* 0052d587 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d588 FMUL float ptr [0x9f2e90] */
        double v_ = (double)rdf32(0x9f2e90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0052d58e MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0052d592 OR EAX,0x8 */
        uint32_t r_ = (c->r[0] | 0x8u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x18u), (uint32_t)(c->r[0]));  /* 0052d595 MOV dword ptr [EDI + 0x18],EAX */
    {   /* 0052d598 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d59b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d59c CALL 0x52c720 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d5a1u);
        recomp_call(c, 0x52c720u);
    }
    c->eip = 0x52d59cu; recomp_jump(c, 0x52d5a1u); return;
}
__attribute__((noinline)) void fn_0052d5a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052d5a1 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0052d5a5 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0052d5a8 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x52d5acu; recomp_jump(c, 0x52cdb0u); return;  /* 0052d5ac JMP 0x52cdb0 */
}
__attribute__((noinline)) void fn_0052d5b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 0052d5b1 MOV EDX,dword ptr [EDI + 0x18] */
    c->r[2] = shr32_f(c, c->r[2], 0x3u);  /* 0052d5b4 SHR EDX,0x3 */
    {   /* 0052d5b7 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d5bau; recomp_jump(c, 0x52d5d2u); return; }  /* 0052d5ba JE 0x52d5d2 */
    c->eip = 0x52d5bau; recomp_jump(c, 0x52d5bcu); return;
}
__attribute__((noinline)) void fn_0052d5bc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0052d5bc FLD float ptr [ESP + 0x20] */
    {   /* 0052d5c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d5c1 FMUL float ptr [0x9f2e90] */
        double v_ = (double)rdf32(0x9f2e90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = c->r[3];  /* 0052d5c7 MOV ECX,EBX */
    {   /* 0052d5c9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052d5cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d5cd CALL 0x52c720 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d5d2u);
        recomp_call(c, 0x52c720u);
    }
    c->eip = 0x52d5cdu; recomp_jump(c, 0x52d5d2u); return;
}
__attribute__((noinline)) void fn_0052d5d2(X86 *RECOMP_CTX c) {
    {   /* 0052d5d2 AND dword ptr [EDI + 0x18],0xfffffff7 */
        uint32_t ad_ = (c->r[7] + 0x18u);
        uint32_t r_ = (rd32(ad_) & 0xfffffff7u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52d5d2u; recomp_jump(c, 0x52d5d6u); return;
}
__attribute__((noinline)) void fn_0052d5d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052d5d6 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0052d5da MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0052d5dd MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x52d5e1u; recomp_jump(c, 0x52cdb0u); return;  /* 0052d5e1 JMP 0x52cdb0 */
}
__attribute__((noinline)) void fn_0052d5e6(X86 *RECOMP_CTX c) {
    {   /* 0052d5e6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052d5e7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052d5e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0052d5e9 MOV ESP,EBP */
    {   /* 0052d5eb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052d5ec RET 0x4 */
}
__attribute__((noinline)) void fn_0052d5f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0052d5f0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052d5f6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d5f8 PUSH 0x97dd28 */
        uint32_t v_ = 0x97dd28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d5fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052d5fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0052d605 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d606 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d607 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d608 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052d609 MOV EDI,ECX */
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0052d60b MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 0052d60f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0052d611 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x52d619u; recomp_jump(c, 0x52d6e4u); return; }  /* 0052d619 JE 0x52d6e4 */
    c->eip = 0x52d619u; recomp_jump(c, 0x52d61fu); return;
}
__attribute__((noinline)) void fn_0052d61f(X86 *RECOMP_CTX c) {
    {   /* 0052d61f CALL 0x662f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d624u);
        recomp_call(c, 0x662f10u);
    }
    c->eip = 0x52d61fu; recomp_jump(c, 0x52d624u); return;
}
__attribute__((noinline)) void fn_0052d624(X86 *RECOMP_CTX c) {
    {   /* 0052d624 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d626u; recomp_jump(c, 0x52d6e4u); return; }  /* 0052d626 JNE 0x52d6e4 */
    c->eip = 0x52d626u; recomp_jump(c, 0x52d62cu); return;
}
__attribute__((noinline)) void fn_0052d62c(X86 *RECOMP_CTX c) {
    {   /* 0052d62c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[7];  /* 0052d62e MOV ESI,EDI */
    c->r[0] = c->r[7];  /* 0052d630 MOV EAX,EDI */
    if (c->eflags_zf) { c->eip = 0x52d632u; recomp_jump(c, 0x52d6d6u); return; }  /* 0052d632 JE 0x52d6d6 */
    c->eip = 0x52d632u; recomp_jump(c, 0x52d638u); return;
}
__attribute__((noinline)) void fn_0052d638(X86 *RECOMP_CTX c) {
    {   /* 0052d638 CMP dword ptr [ESI],EBP */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x52d63au; recomp_jump(c, 0x52d656u); return; }  /* 0052d63a JE 0x52d656 */
    c->eip = 0x52d63au; recomp_jump(c, 0x52d63cu); return;
}
__attribute__((noinline)) void fn_0052d63c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052d63c MOV EAX,ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0052d63e MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0052d641 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d643u; recomp_jump(c, 0x52d638u); return; }  /* 0052d643 JNE 0x52d638 */
    c->eip = 0x52d643u; recomp_jump(c, 0x52d645u); return;
}
__attribute__((noinline)) void fn_0052d645(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0052d645 LEA ECX,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0052d648 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0052d650 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x52d651u; recomp_jump(c, 0x52d6f4u); return;  /* 0052d651 JMP 0x52d6f4 */
}
__attribute__((noinline)) void fn_0052d656(X86 *RECOMP_CTX c) {
    {   /* 0052d656 CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x52d658u; recomp_jump(c, 0x52d6a7u); return; }  /* 0052d658 JNE 0x52d6a7 */
    c->eip = 0x52d658u; recomp_jump(c, 0x52d65au); return;
}
__attribute__((noinline)) void fn_0052d65a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0052d65a MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0052d65d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 0052d65f MOV ECX,EDI */
    if (c->eflags_zf) { c->eip = 0x52d661u; recomp_jump(c, 0x52d692u); return; }  /* 0052d661 JE 0x52d692 */
    c->eip = 0x52d661u; recomp_jump(c, 0x52d663u); return;
}
__attribute__((noinline)) void fn_0052d663(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0052d663 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0052d666 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0052d667 MOV dword ptr [EDI + 0x4],EAX */
    {   /* 0052d66a CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d66fu);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x52d66au; recomp_jump(c, 0x52d66fu); return;
}
__attribute__((noinline)) void fn_0052d66f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0052d66f MOV ESI,dword ptr [EBX] */
    {   /* 0052d671 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d673u; recomp_jump(c, 0x52d68fu); return; }  /* 0052d673 JE 0x52d68f */
    c->eip = 0x52d673u; recomp_jump(c, 0x52d675u); return;
}
__attribute__((noinline)) void fn_0052d675(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0052d675 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0052d678 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d679 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x52d67fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d679u; recomp_jump(c, 0x52d67fu); return;
}
__attribute__((noinline)) void fn_0052d67f(X86 *RECOMP_CTX c) {
    {   /* 0052d67f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d681u; recomp_jump(c, 0x52d68fu); return; }  /* 0052d681 JNE 0x52d68f */
    c->eip = 0x52d681u; recomp_jump(c, 0x52d683u); return;
}
__attribute__((noinline)) void fn_0052d683(X86 *RECOMP_CTX c) {
    {   /* 0052d683 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d685u; recomp_jump(c, 0x52d68fu); return; }  /* 0052d685 JE 0x52d68f */
    c->eip = 0x52d685u; recomp_jump(c, 0x52d687u); return;
}
__attribute__((noinline)) void fn_0052d687(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052d687 MOV EDX,dword ptr [ESI] */
    {   /* 0052d689 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052d68b MOV ECX,ESI */
    {   /* 0052d68d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52d68fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d68du; recomp_jump(c, 0x52d68fu); return;
}
__attribute__((noinline)) void fn_0052d68f(X86 *RECOMP_CTX c) {
    {   /* 0052d68f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x52d690u; recomp_jump(c, 0x52d6ceu); return;  /* 0052d690 JMP 0x52d6ce */
}
__attribute__((noinline)) void fn_0052d692(X86 *RECOMP_CTX c) {
    {   /* 0052d692 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d694 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d699u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x52d694u; recomp_jump(c, 0x52d699u); return;
}
__attribute__((noinline)) void fn_0052d699(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0052d699 LEA ECX,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0052d69c MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0052d6a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x52d6a5u; recomp_jump(c, 0x52d6f4u); return;  /* 0052d6a5 JMP 0x52d6f4 */
}
__attribute__((noinline)) void fn_0052d6a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0052d6a7 MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0052d6aa MOV dword ptr [EAX + 0x4],ECX */
    c->r[7] = rd32(c->r[6]);  /* 0052d6ad MOV EDI,dword ptr [ESI] */
    {   /* 0052d6af TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d6b1u; recomp_jump(c, 0x52d6cdu); return; }  /* 0052d6b1 JE 0x52d6cd */
    c->eip = 0x52d6b1u; recomp_jump(c, 0x52d6b3u); return;
}
__attribute__((noinline)) void fn_0052d6b3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0052d6b3 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0052d6b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d6b7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x52d6bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d6b7u; recomp_jump(c, 0x52d6bdu); return;
}
__attribute__((noinline)) void fn_0052d6bd(X86 *RECOMP_CTX c) {
    {   /* 0052d6bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d6bfu; recomp_jump(c, 0x52d6cdu); return; }  /* 0052d6bf JNE 0x52d6cd */
    c->eip = 0x52d6bfu; recomp_jump(c, 0x52d6c1u); return;
}
__attribute__((noinline)) void fn_0052d6c1(X86 *RECOMP_CTX c) {
    {   /* 0052d6c1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d6c3u; recomp_jump(c, 0x52d6cdu); return; }  /* 0052d6c3 JE 0x52d6cd */
    c->eip = 0x52d6c3u; recomp_jump(c, 0x52d6c5u); return;
}
__attribute__((noinline)) void fn_0052d6c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0052d6c5 MOV EAX,dword ptr [EDI] */
    {   /* 0052d6c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052d6c9 MOV ECX,EDI */
    {   /* 0052d6cb CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x52d6cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d6cbu; recomp_jump(c, 0x52d6cdu); return;
}
__attribute__((noinline)) void fn_0052d6cd(X86 *RECOMP_CTX c) {
    {   /* 0052d6cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x52d6cdu; recomp_jump(c, 0x52d6ceu); return;
}
__attribute__((noinline)) void fn_0052d6ce(X86 *RECOMP_CTX c) {
    {   /* 0052d6ce CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d6d3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52d6ceu; recomp_jump(c, 0x52d6d3u); return;
}
__attribute__((noinline)) void fn_0052d6d3(X86 *RECOMP_CTX c) {
    {   /* 0052d6d3 ADD ESP,0x4 */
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
    c->eip = 0x52d6d3u; recomp_jump(c, 0x52d6d6u); return;
}
__attribute__((noinline)) void fn_0052d6d6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0052d6d6 LEA ECX,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0052d6d9 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0052d6e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x52d6e2u; recomp_jump(c, 0x52d6f4u); return;  /* 0052d6e2 JMP 0x52d6f4 */
}
__attribute__((noinline)) void fn_0052d6e4(X86 *RECOMP_CTX c) {
    {   /* 0052d6e4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0052d6e6 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x52d6eeu; recomp_jump(c, 0x52d707u); return; }  /* 0052d6ee JE 0x52d707 */
    c->eip = 0x52d6eeu; recomp_jump(c, 0x52d6f0u); return;
}
__attribute__((noinline)) void fn_0052d6f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 0052d6f0 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0052d6f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x52d6f3u; recomp_jump(c, 0x52d6f4u); return;
}
__attribute__((noinline)) void fn_0052d6f4(X86 *RECOMP_CTX c) {
    {   /* 0052d6f4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x52d6fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d6f4u; recomp_jump(c, 0x52d6fau); return;
}
__attribute__((noinline)) void fn_0052d6fa(X86 *RECOMP_CTX c) {
    {   /* 0052d6fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d6fcu; recomp_jump(c, 0x52d707u); return; }  /* 0052d6fc JNE 0x52d707 */
    c->eip = 0x52d6fcu; recomp_jump(c, 0x52d6feu); return;
}
__attribute__((noinline)) void fn_0052d6fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0052d6fe MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0052d701 MOV ECX,EBP */
    {   /* 0052d703 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d705 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52d707u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d705u; recomp_jump(c, 0x52d707u); return;
}
__attribute__((noinline)) void fn_0052d707(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0052d707 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0052d70b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052d70c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052d70d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052d70e MOV dword ptr FS:[0x0],ECX */
    {   /* 0052d715 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0052d716 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052d719 RET 0x4 */
}
__attribute__((noinline)) void fn_0052d720(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0052d720 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0052d724 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052d726 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d727 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052d728 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x52d72au; recomp_jump(c, 0x52d731u); return; }  /* 0052d72a JE 0x52d731 */
    c->eip = 0x52d72au; recomp_jump(c, 0x52d72cu); return;
}
__attribute__((noinline)) void fn_0052d72c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 0052d72c MOV ESI,dword ptr [EAX + 0xc] */
    c->eip = 0x52d72fu; recomp_jump(c, 0x52d733u); return;  /* 0052d72f JMP 0x52d733 */
}
__attribute__((noinline)) void fn_0052d731(X86 *RECOMP_CTX c) {
    {   /* 0052d731 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52d731u; recomp_jump(c, 0x52d733u); return;
}
__attribute__((noinline)) void fn_0052d733(X86 *RECOMP_CTX c) {
    {   /* 0052d733 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d735u; recomp_jump(c, 0x52d775u); return; }  /* 0052d735 JE 0x52d775 */
    c->eip = 0x52d735u; recomp_jump(c, 0x52d737u); return;
}
__attribute__((noinline)) void fn_0052d737(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0052d737 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0052d739 MOV ECX,ESI */
    {   /* 0052d73b CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x52d73eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d73bu; recomp_jump(c, 0x52d73eu); return;
}
__attribute__((noinline)) void fn_0052d73e(X86 *RECOMP_CTX c) {
    {   /* 0052d73e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d740u; recomp_jump(c, 0x52d750u); return; }  /* 0052d740 JE 0x52d750 */
    c->eip = 0x52d740u; recomp_jump(c, 0x52d742u); return;
}
__attribute__((noinline)) void fn_0052d742(X86 *RECOMP_CTX c) {
    {   /* 0052d742 CMP EAX,0xb492fc */
        uint32_t a_ = c->r[0], b_ = 0xb492fcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d747u; recomp_jump(c, 0x52d77au); return; }  /* 0052d747 JE 0x52d77a */
    c->eip = 0x52d747u; recomp_jump(c, 0x52d749u); return;
}
__attribute__((noinline)) void fn_0052d749(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0052d749 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0052d74c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d74eu; recomp_jump(c, 0x52d742u); return; }  /* 0052d74e JNE 0x52d742 */
    c->eip = 0x52d74eu; recomp_jump(c, 0x52d750u); return;
}
__attribute__((noinline)) void fn_0052d750(X86 *RECOMP_CTX c) {
    {   /* 0052d750 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52d750u; recomp_jump(c, 0x52d752u); return;
}
__attribute__((noinline)) void fn_0052d752(X86 *RECOMP_CTX c) {
    {   /* 0052d752 NEG AL */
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
    {   /* 0052d754 SBB EAX,EAX */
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
    {   /* 0052d756 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d758u; recomp_jump(c, 0x52d775u); return; }  /* 0052d758 JE 0x52d775 */
    c->eip = 0x52d758u; recomp_jump(c, 0x52d75au); return;
}
__attribute__((noinline)) void fn_0052d75a(X86 *RECOMP_CTX c) {
    {   /* 0052d75a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[4];  /* 0052d75b MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0052d75d MOV dword ptr [ECX],EAX */
    {   /* 0052d75f ADD EAX,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[4]));  /* 0052d762 MOV dword ptr [ESP + 0x10],ESP */
    {   /* 0052d766 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d767 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x52d76du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d767u; recomp_jump(c, 0x52d76du); return;
}
__attribute__((noinline)) void fn_0052d76d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0xcu);  /* 0052d76d LEA ECX,dword ptr [EDI + 0xc] */
    {   /* 0052d770 CALL 0x52d5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d775u);
        recomp_call(c, 0x52d5f0u);
    }
    c->eip = 0x52d770u; recomp_jump(c, 0x52d775u); return;
}
__attribute__((noinline)) void fn_0052d775(X86 *RECOMP_CTX c) {
    {   /* 0052d775 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052d776 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052d777 RET 0x4 */
}
__attribute__((noinline)) void fn_0052d77a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052d77a MOV AL,0x1 */
    c->eip = 0x52d77cu; recomp_jump(c, 0x52d752u); return;  /* 0052d77c JMP 0x52d752 */
}
__attribute__((noinline)) void fn_0052d780(X86 *RECOMP_CTX c) {
    {   /* 0052d780 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d781 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d783 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d788u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x52d783u; recomp_jump(c, 0x52d788u); return;
}
__attribute__((noinline)) void fn_0052d788(X86 *RECOMP_CTX c) {
    {   /* 0052d788 SUB EAX,0x3fff */
        uint32_t a_ = c->r[0], b_ = 0x3fffu;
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0052d78d MOV dword ptr [ESP + 0x4],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0052d791 FILD dword ptr [ESP + 0x4] */
    {   /* 0052d795 FMUL float ptr [0xa124b8] */
        double v_ = (double)rdf32(0xa124b8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052d79b FMUL float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052d79f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052d7a2 RET 0x4 */
}
__attribute__((noinline)) void fn_0052d7b0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0052d7b0 FLD float ptr [ECX + 0x14] */
    {   /* 0052d7b3 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052d7b9 FNSTSW AX */
    {   /* 0052d7bb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0052d7be MOV EAX,dword ptr [ESP + 0x4] */
    if (c->eflags_pf) { c->eip = 0x52d7c2u; recomp_jump(c, 0x52d7cbu); return; }  /* 0052d7c2 JP 0x52d7cb */
    c->eip = 0x52d7c2u; recomp_jump(c, 0x52d7c4u); return;
}
__attribute__((noinline)) void fn_0052d7c4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052d7c4 MOV CL,0x1 */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 0052d7c6 MOV byte ptr [EAX],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052d7c8 RET 0x4 */
}
__attribute__((noinline)) void fn_0052d7cb(X86 *RECOMP_CTX c) {
    {   /* 0052d7cb XOR CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 0052d7cd MOV byte ptr [EAX],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052d7cf RET 0x4 */
}
__attribute__((noinline)) void fn_0052d7e0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x4u))) & 0xffu);  /* 0052d7e0 MOV AL,byte ptr [ECX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052d7e3 RET */
}
__attribute__((noinline)) void fn_0052d7f0(X86 *RECOMP_CTX c) {
    {   /* 0052d7f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d7f2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d7f4 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d7f6 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d7fbu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d7f6u; recomp_jump(c, 0x52d7fbu); return;
}
__attribute__((noinline)) void fn_0052d7fb(X86 *RECOMP_CTX c) {
    {   /* 0052d7fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d7fd PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d7ff PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d801 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d806u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d801u; recomp_jump(c, 0x52d806u); return;
}
__attribute__((noinline)) void fn_0052d806(X86 *RECOMP_CTX c) {
    {   /* 0052d806 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d808 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d80a PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d80c CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d811u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d80cu; recomp_jump(c, 0x52d811u); return;
}
__attribute__((noinline)) void fn_0052d811(X86 *RECOMP_CTX c) {
    {   /* 0052d811 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d813 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d815 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d817 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d81cu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d817u; recomp_jump(c, 0x52d81cu); return;
}
__attribute__((noinline)) void fn_0052d81c(X86 *RECOMP_CTX c) {
    {   /* 0052d81c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d81e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d820 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d822 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d827u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d822u; recomp_jump(c, 0x52d827u); return;
}
__attribute__((noinline)) void fn_0052d827(X86 *RECOMP_CTX c) {
    {   /* 0052d827 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d829 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d82b PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d82d CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d832u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d82du; recomp_jump(c, 0x52d832u); return;
}
__attribute__((noinline)) void fn_0052d832(X86 *RECOMP_CTX c) {
    {   /* 0052d832 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 0052d835 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d837 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d839 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d83b CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d840u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d83bu; recomp_jump(c, 0x52d840u); return;
}
__attribute__((noinline)) void fn_0052d840(X86 *RECOMP_CTX c) {
    {   /* 0052d840 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d842 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d844 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d846 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d84bu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d846u; recomp_jump(c, 0x52d84bu); return;
}
__attribute__((noinline)) void fn_0052d84b(X86 *RECOMP_CTX c) {
    {   /* 0052d84b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d84d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d84f PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d851 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d856u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d851u; recomp_jump(c, 0x52d856u); return;
}
__attribute__((noinline)) void fn_0052d856(X86 *RECOMP_CTX c) {
    {   /* 0052d856 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d858 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d85a PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d85c CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d861u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d85cu; recomp_jump(c, 0x52d861u); return;
}
__attribute__((noinline)) void fn_0052d861(X86 *RECOMP_CTX c) {
    {   /* 0052d861 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d863 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d865 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d867 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d86cu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d867u; recomp_jump(c, 0x52d86cu); return;
}
__attribute__((noinline)) void fn_0052d86c(X86 *RECOMP_CTX c) {
    {   /* 0052d86c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d86e PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d870 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d872 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d877u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d872u; recomp_jump(c, 0x52d877u); return;
}
__attribute__((noinline)) void fn_0052d877(X86 *RECOMP_CTX c) {
    {   /* 0052d877 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 0052d87a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d87c PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d87e PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d880 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d885u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d880u; recomp_jump(c, 0x52d885u); return;
}
__attribute__((noinline)) void fn_0052d885(X86 *RECOMP_CTX c) {
    {   /* 0052d885 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d887 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d889 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d88b CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d890u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d88bu; recomp_jump(c, 0x52d890u); return;
}
__attribute__((noinline)) void fn_0052d890(X86 *RECOMP_CTX c) {
    {   /* 0052d890 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d892 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d894 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d896 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d89bu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d896u; recomp_jump(c, 0x52d89bu); return;
}
__attribute__((noinline)) void fn_0052d89b(X86 *RECOMP_CTX c) {
    {   /* 0052d89b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d89d PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d89f PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8a1 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8a6u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8a1u; recomp_jump(c, 0x52d8a6u); return;
}
__attribute__((noinline)) void fn_0052d8a6(X86 *RECOMP_CTX c) {
    {   /* 0052d8a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8a8 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8aa PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8ac CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8b1u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8acu; recomp_jump(c, 0x52d8b1u); return;
}
__attribute__((noinline)) void fn_0052d8b1(X86 *RECOMP_CTX c) {
    {   /* 0052d8b1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8b3 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8b5 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8b7 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8bcu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8b7u; recomp_jump(c, 0x52d8bcu); return;
}
__attribute__((noinline)) void fn_0052d8bc(X86 *RECOMP_CTX c) {
    {   /* 0052d8bc ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 0052d8bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8c1 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8c3 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8c5 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8cau);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8c5u; recomp_jump(c, 0x52d8cau); return;
}
__attribute__((noinline)) void fn_0052d8ca(X86 *RECOMP_CTX c) {
    {   /* 0052d8ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8cc PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8ce PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8d0 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8d5u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8d0u; recomp_jump(c, 0x52d8d5u); return;
}
__attribute__((noinline)) void fn_0052d8d5(X86 *RECOMP_CTX c) {
    {   /* 0052d8d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8d7 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8d9 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8db CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8e0u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8dbu; recomp_jump(c, 0x52d8e0u); return;
}
__attribute__((noinline)) void fn_0052d8e0(X86 *RECOMP_CTX c) {
    {   /* 0052d8e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8e2 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8e4 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8e6 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8ebu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8e6u; recomp_jump(c, 0x52d8ebu); return;
}
__attribute__((noinline)) void fn_0052d8eb(X86 *RECOMP_CTX c) {
    {   /* 0052d8eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8ed PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8ef PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8f1 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d8f6u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8f1u; recomp_jump(c, 0x52d8f6u); return;
}
__attribute__((noinline)) void fn_0052d8f6(X86 *RECOMP_CTX c) {
    {   /* 0052d8f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8f8 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8fa PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d8fc CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d901u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d8fcu; recomp_jump(c, 0x52d901u); return;
}
__attribute__((noinline)) void fn_0052d901(X86 *RECOMP_CTX c) {
    {   /* 0052d901 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 0052d904 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d906 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d908 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d90a CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d90fu);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d90au; recomp_jump(c, 0x52d90fu); return;
}
__attribute__((noinline)) void fn_0052d90f(X86 *RECOMP_CTX c) {
    {   /* 0052d90f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d911 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d913 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d915 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d91au);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d915u; recomp_jump(c, 0x52d91au); return;
}
__attribute__((noinline)) void fn_0052d91a(X86 *RECOMP_CTX c) {
    {   /* 0052d91a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d91c PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d91e PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d920 CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d925u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d920u; recomp_jump(c, 0x52d925u); return;
}
__attribute__((noinline)) void fn_0052d925(X86 *RECOMP_CTX c) {
    {   /* 0052d925 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d927 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d929 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d92b CALL 0x74a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52d930u);
        recomp_call(c, 0x74a250u);
    }
    c->eip = 0x52d92bu; recomp_jump(c, 0x52d930u); return;
}
__attribute__((noinline)) void fn_0052d930(X86 *RECOMP_CTX c) {
    {   /* 0052d930 ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052d933 RET */
}
__attribute__((noinline)) void fn_0052d940(X86 *RECOMP_CTX c) {
    {   /* 0052d940 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d942 PUSH 0x97dd48 */
        uint32_t v_ = 0x97dd48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052d947 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052d94d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052d94e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052d955 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 0052d956 MOV EAX,ECX */
    {   /* 0052d958 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0052d95a MOV dword ptr [EAX],ECX */
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0052d95c MOV byte ptr [EAX + 0x4],CL */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0052d95f MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0052d962 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052d966 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052d96d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052d970 RET */
}
__attribute__((noinline)) void fn_0052d980(X86 *RECOMP_CTX c) {
    {   /* 0052d980 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d982 PUSH 0x97dd48 */
        uint32_t v_ = 0x97dd48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052d987 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052d98d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052d98e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052d995 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d996 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d997 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d998 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052d999 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0052d99b MOV dword ptr [ESP + 0xc],EDI */
    c->r[6] = rd32(c->r[7]);  /* 0052d99f MOV ESI,dword ptr [EDI] */
    {   /* 0052d9a1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(0x9eb07cu);  /* 0052d9a3 MOV EBX,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0052d9a9 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x52d9b1u; recomp_jump(c, 0x52d9cfu); return; }  /* 0052d9b1 JE 0x52d9cf */
    c->eip = 0x52d9b1u; recomp_jump(c, 0x52d9b3u); return;
}
__attribute__((noinline)) void fn_0052d9b3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0052d9b3 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0052d9b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d9b7 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x52d9b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d9b7u; recomp_jump(c, 0x52d9b9u); return;
}
__attribute__((noinline)) void fn_0052d9b9(X86 *RECOMP_CTX c) {
    {   /* 0052d9b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d9bbu; recomp_jump(c, 0x52d9c9u); return; }  /* 0052d9bb JNE 0x52d9c9 */
    c->eip = 0x52d9bbu; recomp_jump(c, 0x52d9bdu); return;
}
__attribute__((noinline)) void fn_0052d9bd(X86 *RECOMP_CTX c) {
    {   /* 0052d9bd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d9bfu; recomp_jump(c, 0x52d9c9u); return; }  /* 0052d9bf JE 0x52d9c9 */
    c->eip = 0x52d9bfu; recomp_jump(c, 0x52d9c1u); return;
}
__attribute__((noinline)) void fn_0052d9c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052d9c1 MOV EDX,dword ptr [ESI] */
    {   /* 0052d9c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052d9c5 MOV ECX,ESI */
    {   /* 0052d9c7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52d9c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d9c7u; recomp_jump(c, 0x52d9c9u); return;
}
__attribute__((noinline)) void fn_0052d9c9(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0052d9c9 MOV dword ptr [EDI],0x0 */
    c->eip = 0x52d9c9u; recomp_jump(c, 0x52d9cfu); return;
}
__attribute__((noinline)) void fn_0052d9cf(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0052d9cf MOV ESI,dword ptr [EDI] */
    {   /* 0052d9d1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0052d9d3 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x52d9dbu; recomp_jump(c, 0x52d9f3u); return; }  /* 0052d9db JE 0x52d9f3 */
    c->eip = 0x52d9dbu; recomp_jump(c, 0x52d9ddu); return;
}
__attribute__((noinline)) void fn_0052d9dd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0052d9dd LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0052d9e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052d9e1 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x52d9e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d9e1u; recomp_jump(c, 0x52d9e3u); return;
}
__attribute__((noinline)) void fn_0052d9e3(X86 *RECOMP_CTX c) {
    {   /* 0052d9e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52d9e5u; recomp_jump(c, 0x52d9f3u); return; }  /* 0052d9e5 JNE 0x52d9f3 */
    c->eip = 0x52d9e5u; recomp_jump(c, 0x52d9e7u); return;
}
__attribute__((noinline)) void fn_0052d9e7(X86 *RECOMP_CTX c) {
    {   /* 0052d9e7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52d9e9u; recomp_jump(c, 0x52d9f3u); return; }  /* 0052d9e9 JE 0x52d9f3 */
    c->eip = 0x52d9e9u; recomp_jump(c, 0x52d9ebu); return;
}
__attribute__((noinline)) void fn_0052d9eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052d9eb MOV EDX,dword ptr [ESI] */
    {   /* 0052d9ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052d9ef MOV ECX,ESI */
    {   /* 0052d9f1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52d9f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52d9f1u; recomp_jump(c, 0x52d9f3u); return;
}
__attribute__((noinline)) void fn_0052d9f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0052d9f3 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0052d9f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052d9f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052d9f9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052d9fa MOV dword ptr FS:[0x0],ECX */
    {   /* 0052da01 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052da04 RET */
}
__attribute__((noinline)) void fn_0052da10(X86 *RECOMP_CTX c) {
    {   /* 0052da10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052da11 MOV ESI,ECX */
    c->r[1] = rd32(c->r[6]);  /* 0052da13 MOV ECX,dword ptr [ESI] */
    {   /* 0052da15 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52da17u; recomp_jump(c, 0x52da2au); return; }  /* 0052da17 JE 0x52da2a */
    c->eip = 0x52da17u; recomp_jump(c, 0x52da19u); return;
}
__attribute__((noinline)) void fn_0052da19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0052da19 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0052da1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52da1eu; recomp_jump(c, 0x52da2au); return; }  /* 0052da1e JE 0x52da2a */
    c->eip = 0x52da1eu; recomp_jump(c, 0x52da20u); return;
}
__attribute__((noinline)) void fn_0052da20(X86 *RECOMP_CTX c) {
    {   /* 0052da20 ADD EAX,0x14 */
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
    if (c->eflags_zf) { c->eip = 0x52da23u; recomp_jump(c, 0x52da2au); return; }  /* 0052da23 JE 0x52da2a */
    c->eip = 0x52da23u; recomp_jump(c, 0x52da25u); return;
}
__attribute__((noinline)) void fn_0052da25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0052da25 MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x52da28u; recomp_jump(c, 0x52da2cu); return;  /* 0052da28 JMP 0x52da2c */
}
__attribute__((noinline)) void fn_0052da2a(X86 *RECOMP_CTX c) {
    {   /* 0052da2a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52da2au; recomp_jump(c, 0x52da2cu); return;
}
__attribute__((noinline)) void fn_0052da2c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0052da2c MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0052da30 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 0052da33 AND EAX,0xffff */
        uint32_t r_ = (c->r[0] & 0xffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x10u);  /* 0052da38 SHL EDX,0x10 */
    {   /* 0052da3b OR EAX,EDX */
        uint32_t r_ = (c->r[0] | c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052da3d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052da3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x52da40u; recomp_jump(c, 0x52da51u); return; }  /* 0052da40 JE 0x52da51 */
    c->eip = 0x52da40u; recomp_jump(c, 0x52da42u); return;
}
__attribute__((noinline)) void fn_0052da42(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0052da42 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0052da45 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52da47u; recomp_jump(c, 0x52da51u); return; }  /* 0052da47 JE 0x52da51 */
    c->eip = 0x52da47u; recomp_jump(c, 0x52da49u); return;
}
__attribute__((noinline)) void fn_0052da49(X86 *RECOMP_CTX c) {
    {   /* 0052da49 ADD EDX,0x14 */
        uint32_t a_ = c->r[2], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x52da4cu; recomp_jump(c, 0x52da51u); return; }  /* 0052da4c JE 0x52da51 */
    c->eip = 0x52da4cu; recomp_jump(c, 0x52da4eu); return;
}
__attribute__((noinline)) void fn_0052da4e(X86 *RECOMP_CTX c) {
    wr32((c->r[2] + 0x1cu), (uint32_t)(c->r[0]));  /* 0052da4e MOV dword ptr [EDX + 0x1c],EAX */
    c->eip = 0x52da4eu; recomp_jump(c, 0x52da51u); return;
}
__attribute__((noinline)) void fn_0052da51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0052da51 MOV EAX,dword ptr [ECX] */
    {   /* 0052da53 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x52da59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52da53u; recomp_jump(c, 0x52da59u); return;
}
__attribute__((noinline)) void fn_0052da59(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052da59 RET 0x4 */
}
__attribute__((noinline)) void fn_0052da60(X86 *RECOMP_CTX c) {
    {   /* 0052da60 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052da61 MOV EDI,ECX */
    c->r[1] = rd32(c->r[7]);  /* 0052da63 MOV ECX,dword ptr [EDI] */
    {   /* 0052da65 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52da67u; recomp_jump(c, 0x52da97u); return; }  /* 0052da67 JE 0x52da97 */
    c->eip = 0x52da67u; recomp_jump(c, 0x52da69u); return;
}
__attribute__((noinline)) void fn_0052da69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0052da69 MOV EAX,dword ptr [ECX] */
    {   /* 0052da6b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0052da6c MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0052da70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052da71 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x52da74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52da71u; recomp_jump(c, 0x52da74u); return;
}
__attribute__((noinline)) void fn_0052da74(X86 *RECOMP_CTX c) {
    {   /* 0052da74 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52da76u; recomp_jump(c, 0x52da96u); return; }  /* 0052da76 JE 0x52da96 */
    c->eip = 0x52da76u; recomp_jump(c, 0x52da78u); return;
}
__attribute__((noinline)) void fn_0052da78(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0052da78 MOV EDI,dword ptr [EDI] */
    {   /* 0052da7a PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052da7c PUSH 0x56 */
        uint32_t v_ = 0x56u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052da7e PUSH 0xad */
        uint32_t v_ = 0xadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052da83 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052da85 CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x52da8au);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x52da85u; recomp_jump(c, 0x52da8au); return;
}
__attribute__((noinline)) void fn_0052da8a(X86 *RECOMP_CTX c) {
    {   /* 0052da8a ADD ESP,0x10 */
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
    {   /* 0052da8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052da8e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052da8f MOV ECX,ESI */
    {   /* 0052da91 CALL 0x6f6970 */
        c->r[4] -= 4; wr32(c->r[4], 0x52da96u);
        recomp_call(c, 0x6f6970u);
    }
    c->eip = 0x52da91u; recomp_jump(c, 0x52da96u); return;
}
__attribute__((noinline)) void fn_0052da96(X86 *RECOMP_CTX c) {
    {   /* 0052da96 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x52da96u; recomp_jump(c, 0x52da97u); return;
}
__attribute__((noinline)) void fn_0052da97(X86 *RECOMP_CTX c) {
    {   /* 0052da97 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052da98 RET 0x4 */
}
__attribute__((noinline)) void fn_0052daa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0052daa0 MOV ECX,dword ptr [ECX] */
    {   /* 0052daa2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052daa4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52daa6u; recomp_jump(c, 0x52dabau); return; }  /* 0052daa6 JE 0x52daba */
    c->eip = 0x52daa6u; recomp_jump(c, 0x52daa8u); return;
}
__attribute__((noinline)) void fn_0052daa8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0052daa8 MOV EAX,dword ptr [ECX] */
    {   /* 0052daaa CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x52daadu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52daaau; recomp_jump(c, 0x52daadu); return;
}
__attribute__((noinline)) void fn_0052daad(X86 *RECOMP_CTX c) {
    {   /* 0052daad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52daafu; recomp_jump(c, 0x52dab8u); return; }  /* 0052daaf JE 0x52dab8 */
    c->eip = 0x52daafu; recomp_jump(c, 0x52dab1u); return;
}
__attribute__((noinline)) void fn_0052dab1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 0052dab1 MOV EAX,dword ptr [EAX + 0x2b0] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052dab7 RET */
}
__attribute__((noinline)) void fn_0052dab8(X86 *RECOMP_CTX c) {
    {   /* 0052dab8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52dab8u; recomp_jump(c, 0x52dabau); return;
}
__attribute__((noinline)) void fn_0052daba(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052daba RET */
}
__attribute__((noinline)) void fn_0052dac0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0052dac0 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0052dac2 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0052dac6 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052dac9 MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 0052dacc MOVAPS XMM0,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052dad0 MOVAPS xmmword ptr [EAX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    c->r[2] = rd32((c->r[1] + 0x20u));  /* 0052dad4 MOV EDX,dword ptr [ECX + 0x20] */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[2]));  /* 0052dad7 MOV dword ptr [EAX + 0x20],EDX */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 0052dada MOV EDX,dword ptr [ECX + 0x24] */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[2]));  /* 0052dadd MOV dword ptr [EAX + 0x24],EDX */
    c->r[2] = rd32((c->r[1] + 0x28u));  /* 0052dae0 MOV EDX,dword ptr [ECX + 0x28] */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[2]));  /* 0052dae3 MOV dword ptr [EAX + 0x28],EDX */
    c->r[1] = rd32((c->r[1] + 0x2cu));  /* 0052dae6 MOV ECX,dword ptr [ECX + 0x2c] */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[1]));  /* 0052dae9 MOV dword ptr [EAX + 0x2c],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052daec RET 0x4 */
}
__attribute__((noinline)) void fn_0052daf0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0052daf0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0xa1252cu));  /* 0052daf2 MOV dword ptr [EAX],0xa1252c */
    wr32((c->r[0] + 0x18u), (uint32_t)(0x80000008u));  /* 0052daf8 MOV dword ptr [EAX + 0x18],0x80000008 */
    {   /* 0052daff XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0052db01 MOV dword ptr [EAX + 0x14],ECX */
    c->r[2] = (c->r[0] + 0x20u);  /* 0052db04 LEA EDX,dword ptr [EAX + 0x20] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0052db07 MOV dword ptr [EAX + 0x10],EDX */
    wr32((c->r[2] + 0x20u), (uint32_t)(c->r[1]));  /* 0052db0a MOV dword ptr [EDX + 0x20],ECX */
    wr32((c->r[2] + 0x50u), (uint32_t)(c->r[1]));  /* 0052db0d MOV dword ptr [EDX + 0x50],ECX */
    {   /* 0052db10 ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x50u), (uint32_t)(c->r[1]));  /* 0052db13 MOV dword ptr [EDX + 0x50],ECX */
    {   /* 0052db16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = 0x3f800000u;  /* 0052db17 MOV ESI,0x3f800000 */
    wr32((c->r[2] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 0052db1c MOV dword ptr [EDX + -0x1c],ESI */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[6]));  /* 0052db1f MOV dword ptr [EDX + 0x14],ESI */
    wr32((c->r[2] + 0x44u), (uint32_t)(c->r[6]));  /* 0052db22 MOV dword ptr [EDX + 0x44],ESI */
    {   /* 0052db25 ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x44u), (uint32_t)(c->r[6]));  /* 0052db28 MOV dword ptr [EDX + 0x44],ESI */
    wr32((c->r[2] + 0x50u), (uint32_t)(c->r[1]));  /* 0052db2b MOV dword ptr [EDX + 0x50],ECX */
    {   /* 0052db2e ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x44u), (uint32_t)(c->r[6]));  /* 0052db31 MOV dword ptr [EDX + 0x44],ESI */
    wr32((c->r[2] + 0x50u), (uint32_t)(c->r[1]));  /* 0052db34 MOV dword ptr [EDX + 0x50],ECX */
    {   /* 0052db37 ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x44u), (uint32_t)(c->r[6]));  /* 0052db3a MOV dword ptr [EDX + 0x44],ESI */
    {   /* 0052db3d ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x20u), (uint32_t)(c->r[1]));  /* 0052db40 MOV dword ptr [EDX + 0x20],ECX */
    {   /* 0052db43 ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[6]));  /* 0052db46 MOV dword ptr [EDX + 0x14],ESI */
    wr32((c->r[2] + 0x20u), (uint32_t)(c->r[1]));  /* 0052db49 MOV dword ptr [EDX + 0x20],ECX */
    {   /* 0052db4c ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[6]));  /* 0052db4f MOV dword ptr [EDX + 0x14],ESI */
    wr32((c->r[2] + 0x20u), (uint32_t)(c->r[1]));  /* 0052db52 MOV dword ptr [EDX + 0x20],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0052db55 MOV dword ptr [EAX + 0x4],ESI */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0052db58 MOV dword ptr [EAX + 0x14],ECX */
    {   /* 0052db5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052db5c RET */
}
__attribute__((noinline)) void fn_0052db60(X86 *RECOMP_CTX c) {
    {   /* 0052db60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052db62 PUSH 0x97dd68 */
        uint32_t v_ = 0x97dd68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052db67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052db6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052db6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052db75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052db76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052db77 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0052db79 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa1252cu));  /* 0052db7d MOV dword ptr [ESI],0xa1252c */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0052db83 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0052db86 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0052db88 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_sf) { c->eip = 0x52db90u; recomp_jump(c, 0x52dbc9u); return; }  /* 0052db90 JS 0x52dbc9 */
    c->eip = 0x52db90u; recomp_jump(c, 0x52db92u); return;
}
__attribute__((noinline)) void fn_0052db92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0052db92 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0052db98 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0052db9f MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0052dba2 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0052dba8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52dbaau; recomp_jump(c, 0x52dbb2u); return; }  /* 0052dbaa JNE 0x52dbb2 */
    c->eip = 0x52dbaau; recomp_jump(c, 0x52dbacu); return;
}
__attribute__((noinline)) void fn_0052dbac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0052dbac MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x52dbacu; recomp_jump(c, 0x52dbb2u); return;
}
__attribute__((noinline)) void fn_0052dbb2(X86 *RECOMP_CTX c) {
    {   /* 0052dbb2 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0052dbb7 LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0052dbba MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0052dbbd PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0052dbbf SHL EDX,0x4 */
    {   /* 0052dbc2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dbc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dbc4 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dbc9u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x52dbc4u; recomp_jump(c, 0x52dbc9u); return;
}
__attribute__((noinline)) void fn_0052dbc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0052dbc9 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa04624u));  /* 0052dbcd MOV dword ptr [ESI],0xa04624 */
    {   /* 0052dbd3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052dbd4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052dbdb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052dbde RET */
}
__attribute__((noinline)) void fn_0052dbe0(X86 *RECOMP_CTX c) {
    {   /* 0052dbe0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052dbe1 MOV EBP,ESP */
    {   /* 0052dbe3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dbe6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dbe8 PUSH 0x97dd9e */
        uint32_t v_ = 0x97dd9eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052dbed MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052dbf3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052dbf4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0052dbfb SUB ESP,0x68 */
        uint32_t a_ = c->r[4], b_ = 0x68u;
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
    {   /* 0052dbfe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dbff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dc00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dc01 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0052dc03 MOV EBX,ECX */
    {   /* 0052dc05 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dc0au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52dc05u; recomp_jump(c, 0x52dc0au); return;
}
__attribute__((noinline)) void fn_0052dc0a(X86 *RECOMP_CTX c) {
    {   /* 0052dc0a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0052dc0d MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0052dc11 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dc13 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0052dc15 MOV dword ptr [ESP + 0x7c],EDI */
    if (c->eflags_zf) { c->eip = 0x52dc19u; recomp_jump(c, 0x52dc2cu); return; }  /* 0052dc19 JE 0x52dc2c */
    c->eip = 0x52dc19u; recomp_jump(c, 0x52dc1bu); return;
}
__attribute__((noinline)) void fn_0052dc1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0052dc1b MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0052dc1e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dc20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0052dc21 MOV ECX,EAX */
    {   /* 0052dc23 CALL 0x526eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dc28u);
        recomp_call(c, 0x526eb0u);
    }
    c->eip = 0x52dc23u; recomp_jump(c, 0x52dc28u); return;
}
__attribute__((noinline)) void fn_0052dc28(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052dc28 MOV ESI,EAX */
    c->eip = 0x52dc2au; recomp_jump(c, 0x52dc2eu); return;  /* 0052dc2a JMP 0x52dc2e */
}
__attribute__((noinline)) void fn_0052dc2c(X86 *RECOMP_CTX c) {
    {   /* 0052dc2c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52dc2cu; recomp_jump(c, 0x52dc2eu); return;
}
__attribute__((noinline)) void fn_0052dc2e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0052dc2e LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0052dc32 CALL 0x5270e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dc37u);
        recomp_call(c, 0x5270e0u);
    }
    c->eip = 0x52dc32u; recomp_jump(c, 0x52dc37u); return;
}
__attribute__((noinline)) void fn_0052dc37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0052dc37 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = c->r[1];  /* 0052dc3a MOV EAX,ECX */
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0052dc3c SHL EAX,0x10 */
    {   /* 0052dc3f OR EAX,0x1d */
        uint32_t r_ = (c->r[0] | 0x1du) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dc42 CMP ESI,EDI */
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
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x1u));  /* 0052dc44 MOV dword ptr [ESP + 0x7c],0x1 */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[1]));  /* 0052dc4c MOV dword ptr [EBX + 0x8],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0052dc4f MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x52dc53u; recomp_jump(c, 0x52dc5eu); return; }  /* 0052dc53 JE 0x52dc5e */
    c->eip = 0x52dc53u; recomp_jump(c, 0x52dc55u); return;
}
__attribute__((noinline)) void fn_0052dc55(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0052dc55 MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0052dc58 MOV dword ptr [ESP + 0x14],EDX */
    c->eip = 0x52dc5cu; recomp_jump(c, 0x52dc62u); return;  /* 0052dc5c JMP 0x52dc62 */
}
__attribute__((noinline)) void fn_0052dc5e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0052dc5e MOV dword ptr [ESP + 0x14],EDI */
    c->eip = 0x52dc5eu; recomp_jump(c, 0x52dc62u); return;
}
__attribute__((noinline)) void fn_0052dc62(X86 *RECOMP_CTX c) {
    {   /* 0052dc62 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0052dc64 MOV dword ptr [ESP + 0x38],0x0 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 0052dc6c MOV dword ptr [ESP + 0x3c],0x0 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0052dc74 MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0052dc7c MOV dword ptr [ESP + 0x44],0x0 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 0052dc84 MOV dword ptr [ESP + 0x4c],0x0 */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 0052dc8c MOV dword ptr [ESP + 0x50],0x0 */
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0052dc94 MOV dword ptr [ESP + 0x54],0x0 */
    wr32((c->r[4] + 0x58u), (uint32_t)(0x0u));  /* 0052dc9c MOV dword ptr [ESP + 0x58],0x0 */
    wr32((c->r[4] + 0x60u), (uint32_t)(0x0u));  /* 0052dca4 MOV dword ptr [ESP + 0x60],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052dcac MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f800000u));  /* 0052dcb4 MOV dword ptr [ESP + 0x48],0x3f800000 */
    wr32((c->r[4] + 0x5cu), (uint32_t)(0x3f800000u));  /* 0052dcbc MOV dword ptr [ESP + 0x5c],0x3f800000 */
    wr32((c->r[4] + 0x64u), (uint32_t)(0x0u));  /* 0052dcc4 MOV dword ptr [ESP + 0x64],0x0 */
    wr32((c->r[4] + 0x68u), (uint32_t)(0x0u));  /* 0052dccc MOV dword ptr [ESP + 0x68],0x0 */
    wr32((c->r[4] + 0x6cu), (uint32_t)(0x0u));  /* 0052dcd4 MOV dword ptr [ESP + 0x6c],0x0 */
    wr32((c->r[4] + 0x70u), (uint32_t)(0x0u));  /* 0052dcdc MOV dword ptr [ESP + 0x70],0x0 */
    {   /* 0052dce4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dce9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52dce4u; recomp_jump(c, 0x52dce9u); return;
}
__attribute__((noinline)) void fn_0052dce9(X86 *RECOMP_CTX c) {
    {   /* 0052dce9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0052dcec MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0052dcf0 CMP EAX,EDI */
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
    wr8((c->r[4] + 0x7cu), (uint8_t)(0x2u));  /* 0052dcf2 MOV byte ptr [ESP + 0x7c],0x2 */
    if (c->eflags_zf) { c->eip = 0x52dcf7u; recomp_jump(c, 0x52dd07u); return; }  /* 0052dcf7 JE 0x52dd07 */
    c->eip = 0x52dcf7u; recomp_jump(c, 0x52dcf9u); return;
}
__attribute__((noinline)) void fn_0052dcf9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0052dcf9 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0052dcfd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0052dcfe MOV ECX,EAX */
    {   /* 0052dd00 CALL 0x526de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dd05u);
        recomp_call(c, 0x526de0u);
    }
    c->eip = 0x52dd00u; recomp_jump(c, 0x52dd05u); return;
}
__attribute__((noinline)) void fn_0052dd05(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0052dd05 MOV EDI,EAX */
    c->eip = 0x52dd05u; recomp_jump(c, 0x52dd07u); return;
}
__attribute__((noinline)) void fn_0052dd07(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0052dd07 MOV ESI,dword ptr [EBX] */
    {   /* 0052dd09 CMP ESI,EDI */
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
    wr8((c->r[4] + 0x7cu), (uint8_t)(0x1u));  /* 0052dd0b MOV byte ptr [ESP + 0x7c],0x1 */
    if (c->eflags_zf) { c->eip = 0x52dd10u; recomp_jump(c, 0x52dd40u); return; }  /* 0052dd10 JE 0x52dd40 */
    c->eip = 0x52dd10u; recomp_jump(c, 0x52dd12u); return;
}
__attribute__((noinline)) void fn_0052dd12(X86 *RECOMP_CTX c) {
    {   /* 0052dd12 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52dd14u; recomp_jump(c, 0x52dd30u); return; }  /* 0052dd14 JE 0x52dd30 */
    c->eip = 0x52dd14u; recomp_jump(c, 0x52dd16u); return;
}
__attribute__((noinline)) void fn_0052dd16(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0052dd16 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0052dd19 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dd1a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x52dd20u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52dd1au; recomp_jump(c, 0x52dd20u); return;
}
__attribute__((noinline)) void fn_0052dd20(X86 *RECOMP_CTX c) {
    {   /* 0052dd20 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52dd22u; recomp_jump(c, 0x52dd30u); return; }  /* 0052dd22 JNE 0x52dd30 */
    c->eip = 0x52dd22u; recomp_jump(c, 0x52dd24u); return;
}
__attribute__((noinline)) void fn_0052dd24(X86 *RECOMP_CTX c) {
    {   /* 0052dd24 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52dd26u; recomp_jump(c, 0x52dd30u); return; }  /* 0052dd26 JE 0x52dd30 */
    c->eip = 0x52dd26u; recomp_jump(c, 0x52dd28u); return;
}
__attribute__((noinline)) void fn_0052dd28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0052dd28 MOV EAX,dword ptr [ESI] */
    {   /* 0052dd2a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052dd2c MOV ECX,ESI */
    {   /* 0052dd2e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x52dd30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52dd2eu; recomp_jump(c, 0x52dd30u); return;
}
__attribute__((noinline)) void fn_0052dd30(X86 *RECOMP_CTX c) {
    {   /* 0052dd30 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0052dd32 MOV dword ptr [EBX],EDI */
    if (c->eflags_zf) { c->eip = 0x52dd34u; recomp_jump(c, 0x52dd40u); return; }  /* 0052dd34 JE 0x52dd40 */
    c->eip = 0x52dd34u; recomp_jump(c, 0x52dd36u); return;
}
__attribute__((noinline)) void fn_0052dd36(X86 *RECOMP_CTX c) {
    {   /* 0052dd36 ADD EDI,0x4 */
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
    {   /* 0052dd39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dd3a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x52dd40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52dd3au; recomp_jump(c, 0x52dd40u); return;
}
__attribute__((noinline)) void fn_0052dd40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052dd40 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0052dd44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x4u), (uint8_t)(0x1u));  /* 0052dd46 MOV byte ptr [EBX + 0x4],0x1 */
    wr32((c->r[4] + 0x7cu), (uint32_t)(0xffffffffu));  /* 0052dd4a MOV dword ptr [ESP + 0x7c],0xffffffff */
    if (c->eflags_sf) { c->eip = 0x52dd52u; recomp_jump(c, 0x52dd89u); return; }  /* 0052dd52 JS 0x52dd89 */
    c->eip = 0x52dd52u; recomp_jump(c, 0x52dd54u); return;
}
__attribute__((noinline)) void fn_0052dd54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0052dd54 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0052dd5a MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0052dd61 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0052dd64 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0052dd6a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52dd6cu; recomp_jump(c, 0x52dd74u); return; }  /* 0052dd6c JNE 0x52dd74 */
    c->eip = 0x52dd6cu; recomp_jump(c, 0x52dd6eu); return;
}
__attribute__((noinline)) void fn_0052dd6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0052dd6e MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x52dd6eu; recomp_jump(c, 0x52dd74u); return;
}
__attribute__((noinline)) void fn_0052dd74(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0052dd74 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0052dd78 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dd7d PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0052dd7f SHL EAX,0x3 */
    {   /* 0052dd82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dd83 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dd84 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dd89u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x52dd84u; recomp_jump(c, 0x52dd89u); return;
}
__attribute__((noinline)) void fn_0052dd89(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x74u));  /* 0052dd89 MOV ECX,dword ptr [ESP + 0x74] */
    {   /* 0052dd8d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052dd8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052dd8f MOV dword ptr FS:[0x0],ECX */
    {   /* 0052dd96 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0052dd97 MOV ESP,EBP */
    {   /* 0052dd99 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0052dd9a RET 0x8 */
}
__attribute__((noinline)) void fn_0052dda0(X86 *RECOMP_CTX c) {
    {   /* 0052dda0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052dda1 MOV EBP,ESP */
    {   /* 0052dda3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dda6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052dda8 PUSH 0x97ddd1 */
        uint32_t v_ = 0x97ddd1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052ddad MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052ddb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052ddb4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0052ddbb SUB ESP,0x588 */
        uint32_t a_ = c->r[4], b_ = 0x588u;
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
    {   /* 0052ddc1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ddc2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ddc3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ddc5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052ddc6 MOV EDI,ECX */
    wr32(0xadc3c0u, (uint32_t)(c->r[6]));  /* 0052ddc8 MOV dword ptr [0xadc3c0],ESI */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0052ddce MOV CL,byte ptr [EDI + 0x4] */
    {   /* 0052ddd1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ddd3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[7]));  /* 0052ddd5 MOV dword ptr [ESP + 0x74],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0052ddd9 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x52ddddu; recomp_jump(c, 0x52e74cu); return; }  /* 0052dddd JE 0x52e74c */
    c->eip = 0x52ddddu; recomp_jump(c, 0x52dde3u); return;
}
__attribute__((noinline)) void fn_0052dde3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x270u);  /* 0052dde3 LEA EAX,dword ptr [ESP + 0x270] */
    wr32((c->r[4] + 0x250u), (uint32_t)(0xa11edcu));  /* 0052ddea MOV dword ptr [ESP + 0x250],0xa11edc */
    wr32((c->r[4] + 0x260u), (uint32_t)(c->r[0]));  /* 0052ddf5 MOV dword ptr [ESP + 0x260],EAX */
    wr32((c->r[4] + 0x268u), (uint32_t)(0x80000008u));  /* 0052ddfc MOV dword ptr [ESP + 0x268],0x80000008 */
    wr32((c->r[4] + 0x264u), (uint32_t)(c->r[6]));  /* 0052de07 MOV dword ptr [ESP + 0x264],ESI */
    wr32((c->r[4] + 0x254u), (uint32_t)(0x7f7fffffu));  /* 0052de0e MOV dword ptr [ESP + 0x254],0x7f7fffff */
    c->r[1] = rd32(c->r[7]);  /* 0052de19 MOV ECX,dword ptr [EDI] */
    {   /* 0052de1b CMP ECX,ESI */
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
    wr32((c->r[4] + 0x59cu), (uint32_t)(c->r[6]));  /* 0052de1d MOV dword ptr [ESP + 0x59c],ESI */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[6]));  /* 0052de24 MOV dword ptr [ESP + 0x7c],ESI */
    if (c->eflags_zf) { c->eip = 0x52de28u; recomp_jump(c, 0x52de41u); return; }  /* 0052de28 JE 0x52de41 */
    c->eip = 0x52de28u; recomp_jump(c, 0x52de2au); return;
}
__attribute__((noinline)) void fn_0052de2a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0052de2a MOV EDX,dword ptr [ECX] */
    {   /* 0052de2c CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x52de2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52de2cu; recomp_jump(c, 0x52de2fu); return;
}
__attribute__((noinline)) void fn_0052de2f(X86 *RECOMP_CTX c) {
    {   /* 0052de2f CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x52de31u; recomp_jump(c, 0x52de3bu); return; }  /* 0052de31 JE 0x52de3b */
    c->eip = 0x52de31u; recomp_jump(c, 0x52de33u); return;
}
__attribute__((noinline)) void fn_0052de33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 0052de33 MOV EAX,dword ptr [EAX + 0x2b0] */
    c->eip = 0x52de39u; recomp_jump(c, 0x52de3du); return;  /* 0052de39 JMP 0x52de3d */
}
__attribute__((noinline)) void fn_0052de3b(X86 *RECOMP_CTX c) {
    {   /* 0052de3b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52de3bu; recomp_jump(c, 0x52de3du); return;
}
__attribute__((noinline)) void fn_0052de3d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 0052de3d MOV dword ptr [ESP + 0x7c],EAX */
    c->eip = 0x52de3du; recomp_jump(c, 0x52de41u); return;
}
__attribute__((noinline)) void fn_0052de41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0052de41 MOV EAX,dword ptr [EBP + 0xc] */
    { const uint32_t left_ = rd32((c->r[5] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0052de4a MOV ESI,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32((c->r[5] + 0x10u)));  /* 0052de4d FLD float ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 0052de50 MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 0052de53 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[5] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0052de5b MOV EAX,dword ptr [EBP + 0x18] */
    {   /* 0052de5e FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0052de62 FXCH ST0,ST1 */
    {   /* 0052de64 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0052de67 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052de6b FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0052de6e FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0052de78 MOV byte ptr [EAX],0x0 */
    wr32(c->r[1], (uint32_t)(0x7f7fffffu));  /* 0052de7b MOV dword ptr [ECX],0x7f7fffff */
    c->r[1] = (c->r[4] + 0x100u);  /* 0052de81 LEA ECX,dword ptr [ESP + 0x100] */
    {   /* 0052de88 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052de8c CALL 0x6a1e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x52de91u);
        recomp_call(c, 0x6a1e70u);
    }
    c->eip = 0x52de8cu; recomp_jump(c, 0x52de91u); return;
}
__attribute__((noinline)) void fn_0052de91(X86 *RECOMP_CTX c) {
    wr32(0xae14f4u, (uint32_t)(0xdadu));  /* 0052de91 MOV dword ptr [0xae14f4],0xdad */
    { const uint32_t left_ = rd32(c->r[6]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32(c->r[7]);  /* 0052dea3 MOV EAX,dword ptr [EDI] */
    {   /* 0052dea5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x59cu), (uint8_t)(0x1u));  /* 0052dea7 MOV byte ptr [ESP + 0x59c],0x1 */
    {   /* 0052deaf FSTP float ptr [ESP + 0xa0] */
        wrf32((c->r[4] + 0xa0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0052deb6 FLD float ptr [ESI + 0x4] */
    wr8((c->r[4] + 0x110u), (uint8_t)(0x0u));  /* 0052deb9 MOV byte ptr [ESP + 0x110],0x0 */
    {   /* 0052dec1 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr8((c->r[4] + 0x111u), (uint8_t)(0x1u));  /* 0052dec7 MOV byte ptr [ESP + 0x111],0x1 */
    {   /* 0052decf FSTP float ptr [ESP + 0xa4] */
        wrf32((c->r[4] + 0xa4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 0052ded6 FLD float ptr [ESI + 0x8] */
    {   /* 0052ded9 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dedb CMP EAX,ESI */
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
    {   /* 0052dedd FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0052dee3 FSTP float ptr [ESP + 0xa8] */
        wrf32((c->r[4] + 0xa8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052def4 FSTP float ptr [ESP + 0xb0] */
        wrf32((c->r[4] + 0xb0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052df05 FSTP float ptr [ESP + 0xb4] */
        wrf32((c->r[4] + 0xb4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052df16 FSTP float ptr [ESP + 0xb8] */
        wrf32((c->r[4] + 0xb8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x52df1du; recomp_jump(c, 0x52dfaau); return; }  /* 0052df1d JE 0x52dfaa */
    c->eip = 0x52df1du; recomp_jump(c, 0x52df23u); return;
}
__attribute__((noinline)) void fn_0052df23(X86 *RECOMP_CTX c) {
    {   /* 0052df23 MOVAPS XMM0,xmmword ptr [ESP + 0xb0] */
        uint32_t s0_ = rd32((c->r[4] + 0xb0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xb0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xb0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xb0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = c->r[7];  /* 0052df2b MOV ECX,EDI */
    wr32((c->r[4] + 0xd4u), (uint32_t)(0x3c23d70au));  /* 0052df2d MOV dword ptr [ESP + 0xd4],0x3c23d70a */
    wr32((c->r[4] + 0xd0u), (uint32_t)(0x3c23d70au));  /* 0052df38 MOV dword ptr [ESP + 0xd0],0x3c23d70a */
    {   /* 0052df43 MOVAPS xmmword ptr [ESP + 0xc0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xc0u) + 0u, s0_);
        wr32((c->r[4] + 0xc0u) + 4u, s1_);
        wr32((c->r[4] + 0xc0u) + 8u, s2_);
        wr32((c->r[4] + 0xc0u) + 12u, s3_);
    }
    {   /* 0052df4b CALL 0x52d7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52df50u);
        recomp_call(c, 0x52d7f0u);
    }
    c->eip = 0x52df4bu; recomp_jump(c, 0x52df50u); return;
}
__attribute__((noinline)) void fn_0052df50(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0052df50 MOV EDI,dword ptr [EDI] */
    {   /* 0052df52 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52df54u; recomp_jump(c, 0x52df8eu); return; }  /* 0052df54 JE 0x52df8e */
    c->eip = 0x52df54u; recomp_jump(c, 0x52df56u); return;
}
__attribute__((noinline)) void fn_0052df56(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0052df56 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 0052df59 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52df5bu; recomp_jump(c, 0x52df8cu); return; }  /* 0052df5b JE 0x52df8c */
    c->eip = 0x52df5bu; recomp_jump(c, 0x52df5du); return;
}
__attribute__((noinline)) void fn_0052df5d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0052df5d MOV ECX,EDI */
    {   /* 0052df5f CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x52df64u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x52df5fu; recomp_jump(c, 0x52df64u); return;
}
__attribute__((noinline)) void fn_0052df64(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052df64 MOV EDX,dword ptr [ESI] */
    {   /* 0052df66 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x254u);  /* 0052df68 LEA EAX,dword ptr [ESP + 0x254] */
    {   /* 0052df6f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xc8u);  /* 0052df70 LEA ECX,dword ptr [ESP + 0xc8] */
    {   /* 0052df77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xacu);  /* 0052df78 LEA EAX,dword ptr [ESP + 0xac] */
    {   /* 0052df7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052df80 MOV ECX,ESI */
    {   /* 0052df82 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x52df85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52df82u; recomp_jump(c, 0x52df85u); return;
}
__attribute__((noinline)) void fn_0052df85(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0052df85 MOV ECX,EDI */
    {   /* 0052df87 CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x52df8cu);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x52df87u; recomp_jump(c, 0x52df8cu); return;
}
__attribute__((noinline)) void fn_0052df8c(X86 *RECOMP_CTX c) {
    {   /* 0052df8c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52df8cu; recomp_jump(c, 0x52df8eu); return;
}
__attribute__((noinline)) void fn_0052df8e(X86 *RECOMP_CTX c) {
    {   /* 0052df8e CMP dword ptr [ESP + 0x264],ESI */
        uint32_t ad_ = (c->r[4] + 0x264u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0052df95 SETG AL */
    {   /* 0052df98 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52df9au; recomp_jump(c, 0x52dfaau); return; }  /* 0052df9a JE 0x52dfaa */
    c->eip = 0x52df9au; recomp_jump(c, 0x52df9cu); return;
}
__attribute__((noinline)) void fn_0052df9c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x250u);  /* 0052df9c LEA ECX,dword ptr [ESP + 0x250] */
    {   /* 0052dfa3 CALL 0x7571e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52dfa8u);
        recomp_call(c, 0x7571e0u);
    }
    c->eip = 0x52dfa3u; recomp_jump(c, 0x52dfa8u); return;
}
__attribute__((noinline)) void fn_0052dfa8(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052dfa8 MOV BL,0x1 */
    c->eip = 0x52dfa8u; recomp_jump(c, 0x52dfaau); return;
}
__attribute__((noinline)) void fn_0052dfaa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadc40cu)) & 0xffu);  /* 0052dfaa MOV CL,byte ptr [0xadc40c] */
    {   /* 0052dfb0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052dfb2 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[7]));  /* 0052dfb4 MOV dword ptr [ESP + 0x80],EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x7f7fffffu));  /* 0052dfbb MOV dword ptr [ESP + 0x1c],0x7f7fffff */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0052dfc3 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x7f7fffffu));  /* 0052dfc7 MOV dword ptr [ESP + 0x30],0x7f7fffff */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x7f7fffffu));  /* 0052dfcf MOV dword ptr [ESP + 0x2c],0x7f7fffff */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[6]));  /* 0052dfd7 MOV dword ptr [ESP + 0x6c],ESI */
    wr8((c->r[4] + 0x1bu), (uint8_t)((uint8_t)c->r[1]));  /* 0052dfdb MOV byte ptr [ESP + 0x1b],CL */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[6]));  /* 0052dfdf MOV dword ptr [ESP + 0x60],ESI */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[6]));  /* 0052dfe3 MOV dword ptr [ESP + 0x5c],ESI */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[6]));  /* 0052dfe7 MOV dword ptr [ESP + 0x64],ESI */
    if (c->eflags_zf) { c->eip = 0x52dfebu; recomp_jump(c, 0x52e60cu); return; }  /* 0052dfeb JE 0x52e60c */
    c->eip = 0x52dfebu; recomp_jump(c, 0x52dff1u); return;
}
__attribute__((noinline)) void fn_0052dff1(X86 *RECOMP_CTX c) {
    {   /* 0052dff1 CMP dword ptr [ESP + 0x264],ESI */
        uint32_t ad_ = (c->r[4] + 0x264u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 0052dff8 MOV dword ptr [ESP + 0x28],ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0052dffc MOV dword ptr [ESP + 0x24],ESI */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[6]));  /* 0052e000 MOV dword ptr [ESP + 0x78],ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[6]));  /* 0052e004 MOV dword ptr [ESP + 0x3c],ESI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52e008u; recomp_jump(c, 0x52e60cu); return; }  /* 0052e008 JLE 0x52e60c */
    c->eip = 0x52e008u; recomp_jump(c, 0x52e00eu); return;
}
__attribute__((noinline)) void fn_0052e00e(X86 *RECOMP_CTX c) {
    {   /* 0052e00e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 0052e010 MOV dword ptr [ESP + 0x38],EBX */
    c->eip = 0x52e010u; recomp_jump(c, 0x52e014u); return;
}
__attribute__((noinline)) void fn_0052e014(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x260u));  /* 0052e014 MOV EAX,dword ptr [ESP + 0x260] */
    wr32(0xae14f4u, (uint32_t)(0xdafu));  /* 0052e01b MOV dword ptr [0xae14f4],0xdaf */
    c->r[6] = rd32((c->r[3] + c->r[0] + 0x28u));  /* 0052e025 MOV ESI,dword ptr [EBX + EAX*0x1 + 0x28] */
    {   /* 0052e029 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e02b MOVAPS XMM0,xmmword ptr [EBX + EAX*0x1] */
        uint32_t s0_ = rd32((c->r[3] + c->r[0]) + 0u);
        uint32_t s1_ = rd32((c->r[3] + c->r[0]) + 4u);
        uint32_t s2_ = rd32((c->r[3] + c->r[0]) + 8u);
        uint32_t s3_ = rd32((c->r[3] + c->r[0]) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e02f MOVAPS xmmword ptr [ESP + 0x220],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x220u) + 0u, s0_);
        wr32((c->r[4] + 0x220u) + 4u, s1_);
        wr32((c->r[4] + 0x220u) + 8u, s2_);
        wr32((c->r[4] + 0x220u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x52e037u; recomp_jump(c, 0x52e5ebu); return; }  /* 0052e037 JE 0x52e5eb */
    c->eip = 0x52e037u; recomp_jump(c, 0x52e03du); return;
}
__attribute__((noinline)) void fn_0052e03d(X86 *RECOMP_CTX c) {
    {   /* 0052e03d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae14f4u, (uint32_t)(0xdb0u));  /* 0052e03e MOV dword ptr [0xae14f4],0xdb0 */
    {   /* 0052e048 CALL 0x479420 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e04du);
        recomp_call(c, 0x479420u);
    }
    c->eip = 0x52e048u; recomp_jump(c, 0x52e04du); return;
}
__attribute__((noinline)) void fn_0052e04d(X86 *RECOMP_CTX c) {
    {   /* 0052e04d ADD ESP,0x4 */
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
    {   /* 0052e050 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae14f4u, (uint32_t)(0xdb1u));  /* 0052e052 MOV dword ptr [0xae14f4],0xdb1 */
    if (c->eflags_zf) { c->eip = 0x52e05cu; recomp_jump(c, 0x52e06bu); return; }  /* 0052e05c JE 0x52e06b */
    c->eip = 0x52e05cu; recomp_jump(c, 0x52e05eu); return;
}
__attribute__((noinline)) void fn_0052e05e(X86 *RECOMP_CTX c) {
    {   /* 0052e05e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e05f CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e064u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x52e05fu; recomp_jump(c, 0x52e064u); return;
}
__attribute__((noinline)) void fn_0052e064(X86 *RECOMP_CTX c) {
    {   /* 0052e064 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0052e067 MOV dword ptr [ESP + 0x24],EAX */
    c->eip = 0x52e067u; recomp_jump(c, 0x52e06bu); return;
}
__attribute__((noinline)) void fn_0052e06b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052e06b MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0052e06f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e071u; recomp_jump(c, 0x52e5ebu); return; }  /* 0052e071 JE 0x52e5eb */
    c->eip = 0x52e071u; recomp_jump(c, 0x52e077u); return;
}
__attribute__((noinline)) void fn_0052e077(X86 *RECOMP_CTX c) {
    {   /* 0052e077 CMP EAX,dword ptr [0xad51d4] */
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
    if (c->eflags_zf) { c->eip = 0x52e07du; recomp_jump(c, 0x52e5ebu); return; }  /* 0052e07d JE 0x52e5eb */
    c->eip = 0x52e07du; recomp_jump(c, 0x52e083u); return;
}
__attribute__((noinline)) void fn_0052e083(X86 *RECOMP_CTX c) {
    {   /* 0052e083 CMP byte ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52e087u; recomp_jump(c, 0x52e090u); return; }  /* 0052e087 JNE 0x52e090 */
    c->eip = 0x52e087u; recomp_jump(c, 0x52e089u); return;
}
__attribute__((noinline)) void fn_0052e089(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 0052e089 MOV EDI,dword ptr [ESI + 0x10] */
    {   /* 0052e08c ADD EDI,ESI */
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
    c->eip = 0x52e08eu; recomp_jump(c, 0x52e092u); return;  /* 0052e08e JMP 0x52e092 */
}
__attribute__((noinline)) void fn_0052e090(X86 *RECOMP_CTX c) {
    {   /* 0052e090 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52e090u; recomp_jump(c, 0x52e092u); return;
}
__attribute__((noinline)) void fn_0052e092(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0052e092 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0052e095 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e098 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e09a CMP EAX,0x1 */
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
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[0]));  /* 0052e09d MOV dword ptr [ESP + 0x84],EAX */
    if (c->eflags_zf) { c->eip = 0x52e0a4u; recomp_jump(c, 0x52e0b2u); return; }  /* 0052e0a4 JE 0x52e0b2 */
    c->eip = 0x52e0a4u; recomp_jump(c, 0x52e0a6u); return;
}
__attribute__((noinline)) void fn_0052e0a6(X86 *RECOMP_CTX c) {
    {   /* 0052e0a6 CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52e0a9u; recomp_jump(c, 0x52e0c4u); return; }  /* 0052e0a9 JLE 0x52e0c4 */
    c->eip = 0x52e0a9u; recomp_jump(c, 0x52e0abu); return;
}
__attribute__((noinline)) void fn_0052e0ab(X86 *RECOMP_CTX c) {
    {   /* 0052e0ab CMP EAX,0x6 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x52e0aeu; recomp_jump(c, 0x52e0c4u); return; }  /* 0052e0ae JG 0x52e0c4 */
    c->eip = 0x52e0aeu; recomp_jump(c, 0x52e0b0u); return;
}
__attribute__((noinline)) void fn_0052e0b0(X86 *RECOMP_CTX c) {
    c->eip = 0x52e0b0u; recomp_jump(c, 0x52e0c2u); return;  /* 0052e0b0 JMP 0x52e0c2 */
}
__attribute__((noinline)) void fn_0052e0b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0052e0b2 MOV ECX,dword ptr [ESI] */
    {   /* 0052e0b4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e0b6u; recomp_jump(c, 0x52e0c4u); return; }  /* 0052e0b6 JE 0x52e0c4 */
    c->eip = 0x52e0b6u; recomp_jump(c, 0x52e0b8u); return;
}
__attribute__((noinline)) void fn_0052e0b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0052e0b8 MOV EDX,dword ptr [ECX] */
    {   /* 0052e0ba CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e0bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e0bau; recomp_jump(c, 0x52e0bdu); return;
}
__attribute__((noinline)) void fn_0052e0bd(X86 *RECOMP_CTX c) {
    {   /* 0052e0bd CMP EAX,0x18 */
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
    if (!c->eflags_zf) { c->eip = 0x52e0c0u; recomp_jump(c, 0x52e0c4u); return; }  /* 0052e0c0 JNE 0x52e0c4 */
    c->eip = 0x52e0c0u; recomp_jump(c, 0x52e0c2u); return;
}
__attribute__((noinline)) void fn_0052e0c2(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052e0c2 MOV BL,0x1 */
    c->eip = 0x52e0c2u; recomp_jump(c, 0x52e0c4u); return;
}
__attribute__((noinline)) void fn_0052e0c4(X86 *RECOMP_CTX c) {
    {   /* 0052e0c4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e0c6 CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x52e0c8u; recomp_jump(c, 0x52e1fbu); return; }  /* 0052e0c8 JE 0x52e1fb */
    c->eip = 0x52e0c8u; recomp_jump(c, 0x52e0ceu); return;
}
__attribute__((noinline)) void fn_0052e0ce(X86 *RECOMP_CTX c) {
    {   /* 0052e0ce CMP EDI,dword ptr [ESP + 0x78] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x78u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e0d2u; recomp_jump(c, 0x52e1fbu); return; }  /* 0052e0d2 JE 0x52e1fb */
    c->eip = 0x52e0d2u; recomp_jump(c, 0x52e0d8u); return;
}
__attribute__((noinline)) void fn_0052e0d8(X86 *RECOMP_CTX c) {
    {   /* 0052e0d8 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e0dau; recomp_jump(c, 0x52e1fbu); return; }  /* 0052e0da JE 0x52e1fb */
    c->eip = 0x52e0dau; recomp_jump(c, 0x52e0e0u); return;
}
__attribute__((noinline)) void fn_0052e0e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 0052e0e0 MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 0052e0e4 CMP ECX,dword ptr [0xadc3ec] */
        uint32_t a_ = c->r[1], b_ = rd32(0xadc3ecu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[7]));  /* 0052e0ea MOV dword ptr [ESP + 0x78],EDI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x52e0eeu; recomp_jump(c, 0x52e257u); return; }  /* 0052e0ee JGE 0x52e257 */
    c->eip = 0x52e0eeu; recomp_jump(c, 0x52e0f4u); return;
}
__attribute__((noinline)) void fn_0052e0f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 0052e0f4 MOV EDX,dword ptr [ESP + 0x74] */
    c->r[3] = c->r[1];  /* 0052e0f8 MOV EBX,ECX */
    c->r[1] = rd32(c->r[2]);  /* 0052e0fa MOV ECX,dword ptr [EDX] */
    wr32((c->r[4] + 0x150u), (uint32_t)(c->r[0]));  /* 0052e0fc MOV dword ptr [ESP + 0x150],EAX */
    wr32((c->r[4] + 0x154u), (uint32_t)(c->r[0]));  /* 0052e103 MOV dword ptr [ESP + 0x154],EAX */
    c->r[0] = (c->r[4] + 0xe8u);  /* 0052e10a LEA EAX,dword ptr [ESP + 0xe8] */
    {   /* 0052e111 INC EBX */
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
    {   /* 0052e112 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[3]));  /* 0052e113 MOV dword ptr [ESP + 0x60],EBX */
    {   /* 0052e117 CALL 0x48fd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e11cu);
        recomp_call(c, 0x48fd40u);
    }
    c->eip = 0x52e117u; recomp_jump(c, 0x52e11cu); return;
}
__attribute__((noinline)) void fn_0052e11c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0052e11c MOV ECX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[7] + 0x50u));  /* 0052e11e MOV EAX,dword ptr [EDI + 0x50] */
    wr32((c->r[4] + 0x150u), (uint32_t)(c->r[1]));  /* 0052e121 MOV dword ptr [ESP + 0x150],ECX */
    {   /* 0052e128 MOVAPS XMM0,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e12c MOVAPS xmmword ptr [ESP + 0x160],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x160u) + 0u, s0_);
        wr32((c->r[4] + 0x160u) + 4u, s1_);
        wr32((c->r[4] + 0x160u) + 8u, s2_);
        wr32((c->r[4] + 0x160u) + 12u, s3_);
    }
    {   /* 0052e134 MOVAPS XMM0,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e138 MOVAPS xmmword ptr [ESP + 0x170],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x170u) + 0u, s0_);
        wr32((c->r[4] + 0x170u) + 4u, s1_);
        wr32((c->r[4] + 0x170u) + 8u, s2_);
        wr32((c->r[4] + 0x170u) + 12u, s3_);
    }
    {   /* 0052e140 MOVAPS XMM0,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e144 MOVAPS xmmword ptr [ESP + 0x180],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x180u) + 0u, s0_);
        wr32((c->r[4] + 0x180u) + 4u, s1_);
        wr32((c->r[4] + 0x180u) + 8u, s2_);
        wr32((c->r[4] + 0x180u) + 12u, s3_);
    }
    {   /* 0052e14c MOVAPS XMM0,xmmword ptr [EAX + 0x40] */
        uint32_t s0_ = rd32((c->r[0] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0xa0u);  /* 0052e150 LEA EDX,dword ptr [ESP + 0xa0] */
    {   /* 0052e157 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x164u);  /* 0052e158 LEA EAX,dword ptr [ESP + 0x164] */
    {   /* 0052e15f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x138u);  /* 0052e160 LEA ECX,dword ptr [ESP + 0x138] */
    {   /* 0052e167 MOVAPS xmmword ptr [ESP + 0x198],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x198u) + 0u, s0_);
        wr32((c->r[4] + 0x198u) + 4u, s1_);
        wr32((c->r[4] + 0x198u) + 8u, s2_);
        wr32((c->r[4] + 0x198u) + 12u, s3_);
    }
    {   /* 0052e16f CALL 0x718d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e174u);
        recomp_call(c, 0x718d70u);
    }
    c->eip = 0x52e16fu; recomp_jump(c, 0x52e174u); return;
}
__attribute__((noinline)) void fn_0052e174(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xb0u);  /* 0052e174 LEA ECX,dword ptr [ESP + 0xb0] */
    {   /* 0052e17b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x164u);  /* 0052e17c LEA EDX,dword ptr [ESP + 0x164] */
    {   /* 0052e183 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x148u);  /* 0052e184 LEA ECX,dword ptr [ESP + 0x148] */
    {   /* 0052e18b CALL 0x718d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e190u);
        recomp_call(c, 0x718d70u);
    }
    c->eip = 0x52e18bu; recomp_jump(c, 0x52e190u); return;
}
__attribute__((noinline)) void fn_0052e190(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xc0u);  /* 0052e190 LEA EDX,dword ptr [ESP + 0xc0] */
    {   /* 0052e197 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x134u);  /* 0052e198 LEA EDX,dword ptr [ESP + 0x134] */
    wr32((c->r[4] + 0xd8u), (uint32_t)(0x3f800000u));  /* 0052e19f MOV dword ptr [ESP + 0xd8],0x3f800000 */
    c->r[1] = rd32(c->r[6]);  /* 0052e1aa MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0052e1ac MOV EAX,dword ptr [ECX] */
    {   /* 0052e1ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x73u);  /* 0052e1af LEA EDX,dword ptr [ESP + 0x73] */
    {   /* 0052e1b3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e1b4 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e1b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e1b4u; recomp_jump(c, 0x52e1b7u); return;
}
__attribute__((noinline)) void fn_0052e1b7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x73u);  /* 0052e1b7 LEA EAX,dword ptr [ESP + 0x73] */
    {   /* 0052e1bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xc4u);  /* 0052e1bc LEA ECX,dword ptr [ESP + 0xc4] */
    {   /* 0052e1c3 CALL 0x52d7b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e1c8u);
        recomp_call(c, 0x52d7b0u);
    }
    c->eip = 0x52e1c3u; recomp_jump(c, 0x52e1c8u); return;
}
__attribute__((noinline)) void fn_0052e1c8(X86 *RECOMP_CTX c) {
    {   /* 0052e1c8 CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x52e1cbu; recomp_jump(c, 0x52e257u); return; }  /* 0052e1cb JE 0x52e257 */
    c->eip = 0x52e1cbu; recomp_jump(c, 0x52e1d1u); return;
}
__attribute__((noinline)) void fn_0052e1d1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xd4u)));  /* 0052e1d1 FLD float ptr [ESP + 0xd4] */
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 0052e1d8 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 0052e1dc FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052e1e0 FNSTSW AX */
    {   /* 0052e1e2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52e1e5u; recomp_jump(c, 0x52e25bu); return; }  /* 0052e1e5 JP 0x52e25b */
    c->eip = 0x52e1e5u; recomp_jump(c, 0x52e1e7u); return;
}
__attribute__((noinline)) void fn_0052e1e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xd4u));  /* 0052e1e7 MOV ECX,dword ptr [ESP + 0xd4] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[3]));  /* 0052e1ee MOV dword ptr [ESP + 0x80],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0052e1f5 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x52e1f9u; recomp_jump(c, 0x52e25bu); return;  /* 0052e1f9 JMP 0x52e25b */
}
__attribute__((noinline)) void fn_0052e1fb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0052e1fb MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0052e1ff CMP dword ptr [ESP + 0x28],ESI */
        uint32_t ad_ = (c->r[4] + 0x28u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae14f4u, (uint32_t)(0xdb2u));  /* 0052e203 MOV dword ptr [0xae14f4],0xdb2 */
    if (c->eflags_zf) { c->eip = 0x52e20du; recomp_jump(c, 0x52e257u); return; }  /* 0052e20d JE 0x52e257 */
    c->eip = 0x52e20du; recomp_jump(c, 0x52e20fu); return;
}
__attribute__((noinline)) void fn_0052e20f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052e20f MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0052e211 MOV ECX,ESI */
    {   /* 0052e213 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e219u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e213u; recomp_jump(c, 0x52e219u); return;
}
__attribute__((noinline)) void fn_0052e219(X86 *RECOMP_CTX c) {
    {   /* 0052e219 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e21bu; recomp_jump(c, 0x52e257u); return; }  /* 0052e21b JE 0x52e257 */
    c->eip = 0x52e21bu; recomp_jump(c, 0x52e21du); return;
}
__attribute__((noinline)) void fn_0052e21d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0052e21d MOV EAX,dword ptr [ESP + 0x64] */
    {   /* 0052e221 CMP EAX,dword ptr [0xadc3f4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadc3f4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x52e227u; recomp_jump(c, 0x52e257u); return; }  /* 0052e227 JGE 0x52e257 */
    c->eip = 0x52e227u; recomp_jump(c, 0x52e229u); return;
}
__attribute__((noinline)) void fn_0052e229(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052e229 MOV EDX,dword ptr [ESI] */
    {   /* 0052e22b INC EAX */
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
    {   /* 0052e22c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052e22e MOV ECX,ESI */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[0]));  /* 0052e230 MOV dword ptr [ESP + 0x68],EAX */
    {   /* 0052e234 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e23au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e234u; recomp_jump(c, 0x52e23au); return;
}
__attribute__((noinline)) void fn_0052e23a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0052e23a MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0052e23d MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0052e240 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0052e241 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0052e244 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e245 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e246 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x114u);  /* 0052e247 LEA EAX,dword ptr [ESP + 0x114] */
    {   /* 0052e24e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e24f CALL 0x47a560 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e254u);
        recomp_call(c, 0x47a560u);
    }
    c->eip = 0x52e24fu; recomp_jump(c, 0x52e254u); return;
}
__attribute__((noinline)) void fn_0052e254(X86 *RECOMP_CTX c) {
    {   /* 0052e254 ADD ESP,0x18 */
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
    c->eip = 0x52e254u; recomp_jump(c, 0x52e257u); return;
}
__attribute__((noinline)) void fn_0052e257(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 0052e257 MOV EBX,dword ptr [ESP + 0x24] */
    c->eip = 0x52e257u; recomp_jump(c, 0x52e25bu); return;
}
__attribute__((noinline)) void fn_0052e25b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x84u));  /* 0052e25b MOV EAX,dword ptr [ESP + 0x84] */
    {   /* 0052e262 DEC EAX */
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
    {   /* 0052e263 CMP EAX,0x11 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x52e266u; recomp_jump(c, 0x52e27eu); return; }  /* 0052e266 JA 0x52e27e */
    c->eip = 0x52e266u; recomp_jump(c, 0x52e268u); return;
}
__attribute__((noinline)) void fn_0052e268(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x52e770u)));  /* 0052e268 MOVZX ECX,byte ptr [EAX + 0x52e770] */
    {   /* 0052e26f JMP dword ptr [ECX*0x4 + 0x52e764] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x52e764u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0052e276(X86 *RECOMP_CTX c) {
    {   /* 0052e276 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e278u; recomp_jump(c, 0x52e5dcu); return; }  /* 0052e278 JE 0x52e5dc */
    c->eip = 0x52e278u; recomp_jump(c, 0x52e27eu); return;
}
__attribute__((noinline)) void fn_0052e27e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0052e27e MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0052e282 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e284u; recomp_jump(c, 0x52e5dcu); return; }  /* 0052e284 JE 0x52e5dc */
    c->eip = 0x52e284u; recomp_jump(c, 0x52e28au); return;
}
__attribute__((noinline)) void fn_0052e28a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x7cu));  /* 0052e28a MOV ESI,dword ptr [ESP + 0x7c] */
    {   /* 0052e28e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e290u; recomp_jump(c, 0x52e5dcu); return; }  /* 0052e290 JE 0x52e5dc */
    c->eip = 0x52e290u; recomp_jump(c, 0x52e296u); return;
}
__attribute__((noinline)) void fn_0052e296(X86 *RECOMP_CTX c) {
    {   /* 0052e296 MOVAPS XMM0,xmmword ptr [ESP + 0xa0] */
        uint32_t s0_ = rd32((c->r[4] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e29e MOVAPS XMM3,xmmword ptr [ESP + 0x220] */
        uint32_t s0_ = rd32((c->r[4] + 0x220u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x220u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x220u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x220u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0052e2a6 MOVAPS XMM1,xmmword ptr [ESP + 0xb0] */
        uint32_t s0_ = rd32((c->r[4] + 0xb0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xb0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xb0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xb0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e2ae SUBPS XMM1,XMM0 */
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
    {   /* 0052e2b1 SUBPS XMM3,XMM0 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0052e2b4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e2b7 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e2ba MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052e2bd SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 0052e2c1 ADDSS XMM2,XMM0 */
    {   /* 0052e2c5 SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 0052e2c9 ADDSS XMM0,XMM2 */
    {   /* 0052e2cd MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 0052e2d2 RSQRTSS XMM2,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[2][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x3f000000u));  /* 0052e2d6 MOV dword ptr [ESP + 0x98],0x3f000000 */
    {   /* 0052e2e1 MOVSS XMM4,dword ptr [ESP + 0x98] */
        xmm_set_f32(c, 4, rdf32((c->r[4] + 0x98u)));
        c->xmm[4][1] = 0u;
        c->xmm[4][2] = 0u;
        c->xmm[4][3] = 0u;
    }
    wrf32((c->r[4] + 0x40u), xmm_f32(c, 2));  /* 0052e2ea MOVSS dword ptr [ESP + 0x40],XMM2 */
    {   /* 0052e2f0 MOVAPS XMM2,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0052e2f5 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0052e2f9 MULSS XMM0,XMM2 */
    wr32((c->r[4] + 0x8cu), (uint32_t)(0x40400000u));  /* 0052e2fd MOV dword ptr [ESP + 0x8c],0x40400000 */
    {   /* 0052e308 MOVSS XMM5,dword ptr [ESP + 0x8c] */
        xmm_set_f32(c, 5, rdf32((c->r[4] + 0x8cu)));
        c->xmm[5][1] = 0u;
        c->xmm[5][2] = 0u;
        c->xmm[5][3] = 0u;
    }
    xmm_set_f32(c, 5, xmm_f32(c, 5) - xmm_f32(c, 0));  /* 0052e311 SUBSS XMM5,XMM0 */
    xmm_set_f32(c, 4, xmm_f32(c, 4) * xmm_f32(c, 2));  /* 0052e315 MULSS XMM4,XMM2 */
    xmm_set_f32(c, 4, xmm_f32(c, 4) * xmm_f32(c, 5));  /* 0052e319 MULSS XMM4,XMM5 */
    {   /* 0052e31d MOVAPS XMM0,XMM4 */
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e320 SHUFPS XMM0,XMM0,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0052e324 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e327 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0052e32a MULPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e32d MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e330 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0052e334 ADDSS XMM1,XMM0 */
    {   /* 0052e338 SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0052e33c ADDSS XMM0,XMM1 */
    {   /* 0052e340 SHUFPS XMM0,XMM0,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0052e344 MULPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e347 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e34a MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e34d SUBPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0052e350 MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e353 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e356 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0052e35a ADDSS XMM1,XMM0 */
    {   /* 0052e35e SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0052e362 ADDSS XMM0,XMM1 */
    {   /* 0052e366 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0052e36b SQRTSS XMM0,XMM0 */
    wrf32((c->r[4] + 0x40u), xmm_f32(c, 0));  /* 0052e36f MOVSS dword ptr [ESP + 0x40],XMM0 */
    {   /* 0052e375 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x9cu);  /* 0052e37a LEA EDX,dword ptr [ESP + 0x9c] */
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0052e381 MOVSS dword ptr [EDX],XMM0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x9cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2e90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052e392 MOVAPS xmmword ptr [ESP + 0xf0],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));  /* 0052e39a FST float ptr [ESP + 0x28] */
    {   /* 0052e39e FCOMP float ptr [ESP + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052e3a2 FNSTSW AX */
    {   /* 0052e3a4 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x52e3a7u; recomp_jump(c, 0x52e5dcu); return; }  /* 0052e3a7 JP 0x52e5dc */
    c->eip = 0x52e3a7u; recomp_jump(c, 0x52e3adu); return;
}
__attribute__((noinline)) void fn_0052e3ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 0052e3ad MOV EAX,dword ptr [ESP + 0x60] */
    {   /* 0052e3b1 CMP EAX,dword ptr [0xadc414] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadc414u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x52e3b7u; recomp_jump(c, 0x52e5dcu); return; }  /* 0052e3b7 JGE 0x52e5dc */
    c->eip = 0x52e3b7u; recomp_jump(c, 0x52e3bdu); return;
}
__attribute__((noinline)) void fn_0052e3bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0052e3bd MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0052e3c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e3c3u; recomp_jump(c, 0x52e41fu); return; }  /* 0052e3c3 JE 0x52e41f */
    c->eip = 0x52e3c3u; recomp_jump(c, 0x52e3c5u); return;
}
__attribute__((noinline)) void fn_0052e3c5(X86 *RECOMP_CTX c) {
    {   /* 0052e3c5 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x52e3c7u; recomp_jump(c, 0x52e41fu); return; }  /* 0052e3c7 JNE 0x52e41f */
    c->eip = 0x52e3c7u; recomp_jump(c, 0x52e3c9u); return;
}
__attribute__((noinline)) void fn_0052e3c9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0052e3c9 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0052e3cd MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e3d0 MULPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e3d3 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e3d6 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0052e3da ADDSS XMM1,XMM0 */
    {   /* 0052e3de SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0052e3e2 ADDSS XMM0,XMM1 */
    {   /* 0052e3e6 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0052e3eb SQRTSS XMM0,XMM0 */
    wrf32((c->r[4] + 0x40u), xmm_f32(c, 0));  /* 0052e3ef MOVSS dword ptr [ESP + 0x40],XMM0 */
    {   /* 0052e3f5 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0x94u);  /* 0052e3fa LEA ECX,dword ptr [ESP + 0x94] */
    wrf32(c->r[1], xmm_f32(c, 0));  /* 0052e401 MOVSS dword ptr [ECX],XMM0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x94u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2e90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0052e412 MOV dword ptr [ESP + 0x2c],EDX */
    {   /* 0052e416 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x52e41au; recomp_jump(c, 0x52e5dcu); return;  /* 0052e41a JMP 0x52e5dc */
}
__attribute__((noinline)) void fn_0052e41f(X86 *RECOMP_CTX c) {
    {   /* 0052e41f INC dword ptr [ESP + 0x60] */
        uint32_t ad_ = (c->r[4] + 0x60u);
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
    c->r[1] = (c->r[4] + 0x1a0u);  /* 0052e423 LEA ECX,dword ptr [ESP + 0x1a0] */
    {   /* 0052e42a CALL 0x4ea280 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e42fu);
        recomp_call(c, 0x4ea280u);
    }
    c->eip = 0x52e42au; recomp_jump(c, 0x52e42fu); return;
}
__attribute__((noinline)) void fn_0052e42f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x74u));  /* 0052e42f MOV EAX,dword ptr [ESP + 0x74] */
    c->r[1] = rd32(c->r[0]);  /* 0052e433 MOV ECX,dword ptr [EAX] */
    c->r[2] = (c->r[4] + 0xecu);  /* 0052e435 LEA EDX,dword ptr [ESP + 0xec] */
    {   /* 0052e43c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e43d CALL 0x48fd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e442u);
        recomp_call(c, 0x48fd40u);
    }
    c->eip = 0x52e43du; recomp_jump(c, 0x52e442u); return;
}
__attribute__((noinline)) void fn_0052e442(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0052e442 MOV EAX,dword ptr [EAX] */
    {   /* 0052e444 MOVAPS XMM0,xmmword ptr [ESP + 0xa0] */
        uint32_t s0_ = rd32((c->r[4] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e44c MOVAPS xmmword ptr [ESP + 0x1a0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x1a0u) + 0u, s0_);
        wr32((c->r[4] + 0x1a0u) + 4u, s1_);
        wr32((c->r[4] + 0x1a0u) + 8u, s2_);
        wr32((c->r[4] + 0x1a0u) + 12u, s3_);
    }
    {   /* 0052e454 MOVAPS XMM0,xmmword ptr [0xb48740] */
        uint32_t s0_ = rd32(0xb48740u + 0u);
        uint32_t s1_ = rd32(0xb48740u + 4u);
        uint32_t s2_ = rd32(0xb48740u + 8u);
        uint32_t s3_ = rd32(0xb48740u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e45b MOVAPS xmmword ptr [ESP + 0x200],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x200u) + 0u, s0_);
        wr32((c->r[4] + 0x200u) + 4u, s1_);
        wr32((c->r[4] + 0x200u) + 8u, s2_);
        wr32((c->r[4] + 0x200u) + 12u, s3_);
    }
    {   /* 0052e463 MOVAPS XMM0,xmmword ptr [ESP + 0x220] */
        uint32_t s0_ = rd32((c->r[4] + 0x220u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x220u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x220u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x220u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0x3f0u);  /* 0052e46b LEA ECX,dword ptr [ESP + 0x3f0] */
    wr32((c->r[4] + 0x1c4u), (uint32_t)(c->r[0]));  /* 0052e472 MOV dword ptr [ESP + 0x1c4],EAX */
    {   /* 0052e479 MOVAPS xmmword ptr [ESP + 0x1b0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x1b0u) + 0u, s0_);
        wr32((c->r[4] + 0x1b0u) + 4u, s1_);
        wr32((c->r[4] + 0x1b0u) + 8u, s2_);
        wr32((c->r[4] + 0x1b0u) + 12u, s3_);
    }
    {   /* 0052e481 CALL 0x52daf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e486u);
        recomp_call(c, 0x52daf0u);
    }
    c->eip = 0x52e481u; recomp_jump(c, 0x52e486u); return;
}
__attribute__((noinline)) void fn_0052e486(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052e486 MOV EDX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x3f0u);  /* 0052e488 LEA ECX,dword ptr [ESP + 0x3f0] */
    c->r[0] = (c->r[4] + 0x1a0u);  /* 0052e48f LEA EAX,dword ptr [ESP + 0x1a0] */
    wr32((c->r[4] + 0x218u), (uint32_t)(c->r[1]));  /* 0052e496 MOV dword ptr [ESP + 0x218],ECX */
    {   /* 0052e49d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052e49e MOV ECX,ESI */
    wr8((c->r[4] + 0x5a0u), (uint8_t)(0x2u));  /* 0052e4a0 MOV byte ptr [ESP + 0x5a0],0x2 */
    wr32((c->r[4] + 0x218u), (uint32_t)(0x0u));  /* 0052e4a8 MOV dword ptr [ESP + 0x218],0x0 */
    {   /* 0052e4b3 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e4b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e4b3u; recomp_jump(c, 0x52e4b9u); return;
}
__attribute__((noinline)) void fn_0052e4b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x404u));  /* 0052e4b9 MOV EAX,dword ptr [ESP + 0x404] */
    {   /* 0052e4c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52e4c2u; recomp_jump(c, 0x52e55fu); return; }  /* 0052e4c2 JLE 0x52e55f */
    c->eip = 0x52e4c2u; recomp_jump(c, 0x52e4c8u); return;
}
__attribute__((noinline)) void fn_0052e4c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x400u));  /* 0052e4c8 MOV ECX,dword ptr [ESP + 0x400] */
    c->r[2] = rd32((c->r[1] + 0x20u));  /* 0052e4cf MOV EDX,dword ptr [ECX + 0x20] */
    {   /* 0052e4d2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e4d3 CALL 0x479420 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e4d8u);
        recomp_call(c, 0x479420u);
    }
    c->eip = 0x52e4d3u; recomp_jump(c, 0x52e4d8u); return;
}
__attribute__((noinline)) void fn_0052e4d8(X86 *RECOMP_CTX c) {
    {   /* 0052e4d8 ADD ESP,0x4 */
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
    {   /* 0052e4db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e4ddu; recomp_jump(c, 0x52e5c8u); return; }  /* 0052e4dd JE 0x52e5c8 */
    c->eip = 0x52e4ddu; recomp_jump(c, 0x52e4e3u); return;
}
__attribute__((noinline)) void fn_0052e4e3(X86 *RECOMP_CTX c) {
    {   /* 0052e4e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e4e4 CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e4e9u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x52e4e4u; recomp_jump(c, 0x52e4e9u); return;
}
__attribute__((noinline)) void fn_0052e4e9(X86 *RECOMP_CTX c) {
    {   /* 0052e4e9 ADD ESP,0x4 */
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
    {   /* 0052e4ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e4eeu; recomp_jump(c, 0x52e5c8u); return; }  /* 0052e4ee JE 0x52e5c8 */
    c->eip = 0x52e4eeu; recomp_jump(c, 0x52e4f4u); return;
}
__attribute__((noinline)) void fn_0052e4f4(X86 *RECOMP_CTX c) {
    {   /* 0052e4f4 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x52e4f6u; recomp_jump(c, 0x52e5c8u); return; }  /* 0052e4f6 JNE 0x52e5c8 */
    c->eip = 0x52e4f6u; recomp_jump(c, 0x52e4fcu); return;
}
__attribute__((noinline)) void fn_0052e4fc(X86 *RECOMP_CTX c) {
    {   /* 0052e4fc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e4fe MOVAPS XMM0,xmmword ptr [ESP + 0xf0] */
        uint32_t s0_ = rd32((c->r[4] + 0xf0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xf0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xf0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xf0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0052e506 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0052e50a MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e50d MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e510 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0052e514 ADDSS XMM1,XMM0 */
    {   /* 0052e518 SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0052e51c ADDSS XMM0,XMM1 */
    {   /* 0052e520 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0052e525 SQRTSS XMM0,XMM0 */
    wrf32((c->r[4] + 0x40u), xmm_f32(c, 0));  /* 0052e529 MOVSS dword ptr [ESP + 0x40],XMM0 */
    {   /* 0052e52f MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x88u);  /* 0052e534 LEA EAX,dword ptr [ESP + 0x88] */
    wrf32(c->r[0], xmm_f32(c, 0));  /* 0052e53b MOVSS dword ptr [EAX],XMM0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x88u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2e90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0052e54c MOV dword ptr [ESP + 0x34],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0052e550 MOV dword ptr [ESP + 0x2c],ECX */
    {   /* 0052e554 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x52e558u; recomp_jump(c, 0x52e5c2u); return; }  /* 0052e558 JE 0x52e5c2 */
    c->eip = 0x52e558u; recomp_jump(c, 0x52e55au); return;
}
__attribute__((noinline)) void fn_0052e55a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 0052e55a MOV EDI,dword ptr [EDI + 0xc] */
    c->eip = 0x52e55du; recomp_jump(c, 0x52e5c4u); return;  /* 0052e55d JMP 0x52e5c4 */
}
__attribute__((noinline)) void fn_0052e55f(X86 *RECOMP_CTX c) {
    {   /* 0052e55f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e561 MOVAPS XMM0,xmmword ptr [ESP + 0xf0] */
        uint32_t s0_ = rd32((c->r[4] + 0xf0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xf0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xf0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xf0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0052e569 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0052e56d MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0052e570 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0052e573 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0052e577 ADDSS XMM1,XMM0 */
    {   /* 0052e57b SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0052e57f ADDSS XMM0,XMM1 */
    {   /* 0052e583 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0052e588 SQRTSS XMM0,XMM0 */
    wrf32((c->r[4] + 0x40u), xmm_f32(c, 0));  /* 0052e58c MOVSS dword ptr [ESP + 0x40],XMM0 */
    {   /* 0052e592 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x90u);  /* 0052e597 LEA EDX,dword ptr [ESP + 0x90] */
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0052e59e MOVSS dword ptr [EDX],XMM0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x90u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2e90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0052e5af MOV dword ptr [ESP + 0x34],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0052e5b3 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0052e5b7 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x52e5bbu; recomp_jump(c, 0x52e5c2u); return; }  /* 0052e5bb JE 0x52e5c2 */
    c->eip = 0x52e5bbu; recomp_jump(c, 0x52e5bdu); return;
}
__attribute__((noinline)) void fn_0052e5bd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 0052e5bd MOV EDI,dword ptr [EDI + 0xc] */
    c->eip = 0x52e5c0u; recomp_jump(c, 0x52e5c4u); return;  /* 0052e5c0 JMP 0x52e5c4 */
}
__attribute__((noinline)) void fn_0052e5c2(X86 *RECOMP_CTX c) {
    {   /* 0052e5c2 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52e5c2u; recomp_jump(c, 0x52e5c4u); return;
}
__attribute__((noinline)) void fn_0052e5c4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[7]));  /* 0052e5c4 MOV dword ptr [ESP + 0x6c],EDI */
    c->eip = 0x52e5c4u; recomp_jump(c, 0x52e5c8u); return;
}
__attribute__((noinline)) void fn_0052e5c8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x3f0u);  /* 0052e5c8 LEA ECX,dword ptr [ESP + 0x3f0] */
    wr8((c->r[4] + 0x59cu), (uint8_t)(0x1u));  /* 0052e5cf MOV byte ptr [ESP + 0x59c],0x1 */
    {   /* 0052e5d7 CALL 0x52db60 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e5dcu);
        recomp_call(c, 0x52db60u);
    }
    c->eip = 0x52e5d7u; recomp_jump(c, 0x52e5dcu); return;
}
__attribute__((noinline)) void fn_0052e5dc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x80u));  /* 0052e5dc MOV EDI,dword ptr [ESP + 0x80] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0052e5e3 MOV dword ptr [ESP + 0x28],EBX */
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 0052e5e7 MOV EBX,dword ptr [ESP + 0x38] */
    c->eip = 0x52e5e7u; recomp_jump(c, 0x52e5ebu); return;
}
__attribute__((noinline)) void fn_0052e5eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0052e5eb MOV EAX,dword ptr [ESP + 0x3c] */
    c->r[1] = rd32((c->r[4] + 0x264u));  /* 0052e5ef MOV ECX,dword ptr [ESP + 0x264] */
    {   /* 0052e5f6 INC EAX */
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
    {   /* 0052e5f7 ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    {   /* 0052e5fa CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0052e5fc MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 0052e600 MOV dword ptr [ESP + 0x38],EBX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x52e604u; recomp_jump(c, 0x52e014u); return; }  /* 0052e604 JL 0x52e014 */
    c->eip = 0x52e604u; recomp_jump(c, 0x52e60au); return;
}
__attribute__((noinline)) void fn_0052e60a(X86 *RECOMP_CTX c) {
    {   /* 0052e60a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52e60au; recomp_jump(c, 0x52e60cu); return;
}
__attribute__((noinline)) void fn_0052e60c(X86 *RECOMP_CTX c) {
    {   /* 0052e60c CMP word ptr [ESP + 0x122],SI */
        uint32_t ad_ = (c->r[4] + 0x122u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052e61b FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x52e61fu; recomp_jump(c, 0x52e687u); return; }  /* 0052e61f JBE 0x52e687 */
    c->eip = 0x52e61fu; recomp_jump(c, 0x52e621u); return;
}
__attribute__((noinline)) void fn_0052e621(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 0052e621 MOV ECX,dword ptr [ESP + 0x11c] */
    wr32(0xae14f4u, (uint32_t)(0xdb6u));  /* 0052e628 MOV dword ptr [0xae14f4],0xdb6 */
    c->r[2] = rd32(c->r[1]);  /* 0052e632 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32(c->r[2]);  /* 0052e634 MOV EAX,dword ptr [EDX] */
    {   /* 0052e636 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae14f4u, (uint32_t)(0xdb7u));  /* 0052e637 MOV dword ptr [0xae14f4],0xdb7 */
    {   /* 0052e641 CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e646u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x52e641u; recomp_jump(c, 0x52e646u); return;
}
__attribute__((noinline)) void fn_0052e646(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 0052e646 MOV ESI,dword ptr [EBP + 0x14] */
    wr32(0xae14f4u, (uint32_t)(0xdb8u));  /* 0052e649 MOV dword ptr [0xae14f4],0xdb8 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0052e653 MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[4] + 0x120u));  /* 0052e657 MOV EAX,dword ptr [ESP + 0x120] */
    c->r[1] = rd32(c->r[0]);  /* 0052e65e MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0052e660 MOV EDX,dword ptr [ECX + 0x14] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0052e663 MOV dword ptr [ESI],EDX */
    wr32(0xae14f4u, (uint32_t)(0xdb9u));  /* 0052e665 MOV dword ptr [0xae14f4],0xdb9 */
    fpush(c, (double)rdf32(c->r[6]));  /* 0052e66f FLD float ptr [ESI] */
    {   /* 0052e671 FCOMP float ptr [ESP + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x20u)));
        fdrop(c);
    }
    {   /* 0052e675 ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052e678 FNSTSW AX */
    {   /* 0052e67a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52e67du; recomp_jump(c, 0x52e69au); return; }  /* 0052e67d JNE 0x52e69a */
    c->eip = 0x52e67du; recomp_jump(c, 0x52e67fu); return;
}
__attribute__((noinline)) void fn_0052e67f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052e67f MOV EAX,dword ptr [ESP + 0x1c] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0052e683 MOV dword ptr [ESI],EAX */
    c->eip = 0x52e685u; recomp_jump(c, 0x52e696u); return;  /* 0052e685 JMP 0x52e696 */
}
__attribute__((noinline)) void fn_0052e687(X86 *RECOMP_CTX c) {
    {   /* 0052e687 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 0052e689 MOV ESI,dword ptr [EBP + 0x14] */
    if (c->eflags_zf) { c->eip = 0x52e68cu; recomp_jump(c, 0x52e69au); return; }  /* 0052e68c JE 0x52e69a */
    c->eip = 0x52e68cu; recomp_jump(c, 0x52e68eu); return;
}
__attribute__((noinline)) void fn_0052e68e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0052e68e MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = c->r[6];  /* 0052e692 MOV EDX,ESI */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0052e694 MOV dword ptr [EDX],ECX */
    c->eip = 0x52e694u; recomp_jump(c, 0x52e696u); return;
}
__attribute__((noinline)) void fn_0052e696(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0052e696 MOV dword ptr [ESP + 0x20],EDI */
    c->eip = 0x52e696u; recomp_jump(c, 0x52e69au); return;
}
__attribute__((noinline)) void fn_0052e69a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0052e69a MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0052e69e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 0052e6a0 MOV EBX,dword ptr [ESP + 0x20] */
    wr32(0xae14f4u, (uint32_t)(0xdbau));  /* 0052e6a4 MOV dword ptr [0xae14f4],0xdba */
    if (c->eflags_zf) { c->eip = 0x52e6aeu; recomp_jump(c, 0x52e71fu); return; }  /* 0052e6ae JE 0x52e71f */
    c->eip = 0x52e6aeu; recomp_jump(c, 0x52e6b0u); return;
}
__attribute__((noinline)) void fn_0052e6b0(X86 *RECOMP_CTX c) {
    {   /* 0052e6b0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e6b2u; recomp_jump(c, 0x52e6f5u); return; }  /* 0052e6b2 JE 0x52e6f5 */
    c->eip = 0x52e6b2u; recomp_jump(c, 0x52e6b4u); return;
}
__attribute__((noinline)) void fn_0052e6b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0052e6b4 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0052e6b6 MOV ECX,EBX */
    {   /* 0052e6b8 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e6beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e6b8u; recomp_jump(c, 0x52e6beu); return;
}
__attribute__((noinline)) void fn_0052e6be(X86 *RECOMP_CTX c) {
    {   /* 0052e6be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e6c0u; recomp_jump(c, 0x52e6f5u); return; }  /* 0052e6c0 JE 0x52e6f5 */
    c->eip = 0x52e6c0u; recomp_jump(c, 0x52e6c2u); return;
}
__attribute__((noinline)) void fn_0052e6c2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0052e6c2 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0052e6c4 MOV ECX,EBX */
    {   /* 0052e6c6 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e6ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e6c6u; recomp_jump(c, 0x52e6ccu); return;
}
__attribute__((noinline)) void fn_0052e6cc(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0052e6cc MOVZX EAX,byte ptr [EAX + 0x4] */
    {   /* 0052e6d0 SUB EAX,0x1a */
        uint32_t a_ = c->r[0], b_ = 0x1au;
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
    if (c->eflags_zf) { c->eip = 0x52e6d3u; recomp_jump(c, 0x52e6e1u); return; }  /* 0052e6d3 JE 0x52e6e1 */
    c->eip = 0x52e6d3u; recomp_jump(c, 0x52e6d5u); return;
}
__attribute__((noinline)) void fn_0052e6d5(X86 *RECOMP_CTX c) {
    {   /* 0052e6d5 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    if (c->eflags_zf) { c->eip = 0x52e6d8u; recomp_jump(c, 0x52e6f5u); return; }  /* 0052e6d8 JE 0x52e6f5 */
    c->eip = 0x52e6d8u; recomp_jump(c, 0x52e6dau); return;
}
__attribute__((noinline)) void fn_0052e6da(X86 *RECOMP_CTX c) {
    {   /* 0052e6da SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    if (c->eflags_zf) { c->eip = 0x52e6ddu; recomp_jump(c, 0x52e6f5u); return; }  /* 0052e6dd JE 0x52e6f5 */
    c->eip = 0x52e6ddu; recomp_jump(c, 0x52e6dfu); return;
}
__attribute__((noinline)) void fn_0052e6df(X86 *RECOMP_CTX c) {
    c->eip = 0x52e6dfu; recomp_jump(c, 0x52e71fu); return;  /* 0052e6df JMP 0x52e71f */
}
__attribute__((noinline)) void fn_0052e6e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0052e6e1 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0052e6e3 MOV ECX,EBX */
    {   /* 0052e6e5 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x52e6ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52e6e5u; recomp_jump(c, 0x52e6ebu); return;
}
__attribute__((noinline)) void fn_0052e6eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x7cu));  /* 0052e6eb MOV ECX,dword ptr [EAX + 0x7c] */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0052e6ee SHR ECX,0x1 */
    {   /* 0052e6f0 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52e6f3u; recomp_jump(c, 0x52e71fu); return; }  /* 0052e6f3 JNE 0x52e71f */
    c->eip = 0x52e6f3u; recomp_jump(c, 0x52e6f5u); return;
}
__attribute__((noinline)) void fn_0052e6f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0052e6f5 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0052e6f9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e6fbu; recomp_jump(c, 0x52e71fu); return; }  /* 0052e6fb JE 0x52e71f */
    c->eip = 0x52e6fbu; recomp_jump(c, 0x52e6fdu); return;
}
__attribute__((noinline)) void fn_0052e6fd(X86 *RECOMP_CTX c) {
    {   /* 0052e6fd CMP EBX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x52e6ffu; recomp_jump(c, 0x52e71fu); return; }  /* 0052e6ff JE 0x52e71f */
    c->eip = 0x52e6ffu; recomp_jump(c, 0x52e701u); return;
}
__attribute__((noinline)) void fn_0052e701(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0052e701 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 0052e705 MOV ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0052e709 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0052e70d MOV EAX,dword ptr [EBP + 0x18] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 0052e710 MOV EBX,dword ptr [ESP + 0x20] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0052e714 MOV dword ptr [ESI],EDX */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0052e716 MOV byte ptr [EAX],0x1 */
    wr32(0xadc3c0u, (uint32_t)(c->r[1]));  /* 0052e719 MOV dword ptr [0xadc3c0],ECX */
    c->eip = 0x52e719u; recomp_jump(c, 0x52e71fu); return;
}
__attribute__((noinline)) void fn_0052e71f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x100u);  /* 0052e71f LEA ECX,dword ptr [ESP + 0x100] */
    wr8((c->r[4] + 0x59cu), (uint8_t)(0x0u));  /* 0052e726 MOV byte ptr [ESP + 0x59c],0x0 */
    {   /* 0052e72e CALL 0x6a2160 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e733u);
        recomp_call(c, 0x6a2160u);
    }
    c->eip = 0x52e72eu; recomp_jump(c, 0x52e733u); return;
}
__attribute__((noinline)) void fn_0052e733(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x250u);  /* 0052e733 LEA ECX,dword ptr [ESP + 0x250] */
    wr32((c->r[4] + 0x59cu), (uint32_t)(0xffffffffu));  /* 0052e73a MOV dword ptr [ESP + 0x59c],0xffffffff */
    {   /* 0052e745 CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e74au);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x52e745u; recomp_jump(c, 0x52e74au); return;
}
__attribute__((noinline)) void fn_0052e74a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0052e74a MOV EAX,EBX */
    c->eip = 0x52e74au; recomp_jump(c, 0x52e74cu); return;
}
__attribute__((noinline)) void fn_0052e74c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x594u));  /* 0052e74c MOV ECX,dword ptr [ESP + 0x594] */
    {   /* 0052e753 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052e754 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052e755 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052e75c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0052e75d MOV ESP,EBP */
    {   /* 0052e75f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0052e760 RET 0x14 */
}
__attribute__((noinline)) void fn_0052e790(X86 *RECOMP_CTX c) {
    {   /* 0052e790 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052e791 MOV ESI,ECX */
    {   /* 0052e793 CALL 0x52db60 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e798u);
        recomp_call(c, 0x52db60u);
    }
    c->eip = 0x52e793u; recomp_jump(c, 0x52e798u); return;
}
__attribute__((noinline)) void fn_0052e798(X86 *RECOMP_CTX c) {
    {   /* 0052e798 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e79du; recomp_jump(c, 0x52e7a8u); return; }  /* 0052e79d JE 0x52e7a8 */
    c->eip = 0x52e79du; recomp_jump(c, 0x52e79fu); return;
}
__attribute__((noinline)) void fn_0052e79f(X86 *RECOMP_CTX c) {
    {   /* 0052e79f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e7a0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e7a5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52e7a0u; recomp_jump(c, 0x52e7a5u); return;
}
__attribute__((noinline)) void fn_0052e7a5(X86 *RECOMP_CTX c) {
    {   /* 0052e7a5 ADD ESP,0x4 */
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
    c->eip = 0x52e7a5u; recomp_jump(c, 0x52e7a8u); return;
}
__attribute__((noinline)) void fn_0052e7a8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052e7a8 MOV EAX,ESI */
    {   /* 0052e7aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052e7ab RET 0x4 */
}
__attribute__((noinline)) void fn_0052e7b0(X86 *RECOMP_CTX c) {
    {   /* 0052e7b0 SUB ESP,0xc */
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
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052e7b3 MOV ECX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0052e7b7 FLD float ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052e7b9 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0052e7bd FLD float ptr [ECX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0x18u)));  /* 0052e7c0 FLD float ptr [ECX + 0x18] */
    fxch(c, 2);  /* 0052e7c3 FXCH ST0,ST2 */
    {   /* 0052e7c5 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e7c7 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e7ca FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0x1cu));  /* 0052e7cd MOV EDX,dword ptr [ECX + 0x1c] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0052e7d0 FLD float ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0052e7d3 MOV dword ptr [ESP + 0x8],EDX */
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0052e7d7 FLD float ptr [ECX + 0x10] */
    fxch(c, 1);  /* 0052e7da FXCH ST0,ST1 */
    {   /* 0052e7dc FSTP float ptr [EAX + 0x10] */
        wrf32((c->r[0] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e7df FSTP float ptr [EAX + 0x14] */
        wrf32((c->r[0] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[2]));  /* 0052e7e2 MOV dword ptr [EAX + 0x18],EDX */
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 0052e7e5 FLD float ptr [ECX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0052e7e8 FLD float ptr [ECX + 0x14] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 0052e7eb MOV ECX,dword ptr [ECX + 0x20] */
    fxch(c, 1);  /* 0052e7ee FXCH ST0,ST1 */
    c->r[2] = c->r[1];  /* 0052e7f0 MOV EDX,ECX */
    {   /* 0052e7f2 FSTP float ptr [EAX + 0x20] */
        wrf32((c->r[0] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0052e7f5 MOV dword ptr [ESP + 0x8],ECX */
    {   /* 0052e7f9 FSTP float ptr [EAX + 0x24] */
        wrf32((c->r[0] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[2]));  /* 0052e7fc MOV dword ptr [EAX + 0x28],EDX */
    {   /* 0052e7ff ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052e802 RET */
}
__attribute__((noinline)) void fn_0052e810(X86 *RECOMP_CTX c) {
    {   /* 0052e810 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052e811 MOV EBP,ESP */
    {   /* 0052e813 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052e816 SUB ESP,0x10 */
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
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0052e819 MOV ECX,dword ptr [EBP + 0xc] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0052e81c FLD float ptr [ECX] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0052e81e MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0052e821 FLD float ptr [ECX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0x18u)));  /* 0052e824 FLD float ptr [ECX + 0x18] */
    fxch(c, 2);  /* 0052e827 FXCH ST0,ST2 */
    {   /* 0052e829 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e82b FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e82e FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0x1cu));  /* 0052e831 MOV EDX,dword ptr [ECX + 0x1c] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0052e834 FLD float ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0052e837 MOV dword ptr [ESP + 0x8],EDX */
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0052e83b FLD float ptr [ECX + 0x10] */
    fxch(c, 1);  /* 0052e83e FXCH ST0,ST1 */
    {   /* 0052e840 FSTP float ptr [EAX + 0x10] */
        wrf32((c->r[0] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e843 FSTP float ptr [EAX + 0x14] */
        wrf32((c->r[0] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[2]));  /* 0052e846 MOV dword ptr [EAX + 0x18],EDX */
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 0052e849 FLD float ptr [ECX + 0x8] */
    c->r[2] = rd32((c->r[1] + 0x20u));  /* 0052e84c MOV EDX,dword ptr [ECX + 0x20] */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0052e84f FLD float ptr [ECX + 0x14] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0052e852 MOV dword ptr [ESP + 0x8],EDX */
    fxch(c, 1);  /* 0052e856 FXCH ST0,ST1 */
    {   /* 0052e858 FSTP float ptr [EAX + 0x20] */
        wrf32((c->r[0] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e85b FSTP float ptr [EAX + 0x24] */
        wrf32((c->r[0] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[2]));  /* 0052e85e MOV dword ptr [EAX + 0x28],EDX */
    { const uint32_t left_ = rd32((c->r[1] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052e86a FSTP float ptr [ESP] */
        wrf32(c->r[4], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052e876 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0052e883 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0052e887 MOVAPS XMM0,xmmword ptr [ESP] */
        uint32_t s0_ = rd32(c->r[4] + 0u);
        uint32_t s1_ = rd32(c->r[4] + 4u);
        uint32_t s2_ = rd32(c->r[4] + 8u);
        uint32_t s3_ = rd32(c->r[4] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052e88b MOVAPS xmmword ptr [EAX + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x30u) + 0u, s0_);
        wr32((c->r[0] + 0x30u) + 4u, s1_);
        wr32((c->r[0] + 0x30u) + 8u, s2_);
        wr32((c->r[0] + 0x30u) + 12u, s3_);
    }
    c->r[4] = c->r[5];  /* 0052e88f MOV ESP,EBP */
    {   /* 0052e891 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052e892 RET */
}
__attribute__((noinline)) void fn_0052e8a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb492c8u;  /* 0052e8a0 MOV EAX,0xb492c8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052e8a5 RET */
}
__attribute__((noinline)) void fn_0052e8b0(X86 *RECOMP_CTX c) {
    {   /* 0052e8b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052e8b1 MOV ESI,ECX */
    {   /* 0052e8b3 CALL 0x7326b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e8b8u);
        recomp_call(c, 0x7326b0u);
    }
    c->eip = 0x52e8b3u; recomp_jump(c, 0x52e8b8u); return;
}
__attribute__((noinline)) void fn_0052e8b8(X86 *RECOMP_CTX c) {
    {   /* 0052e8b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e8bdu; recomp_jump(c, 0x52e8c8u); return; }  /* 0052e8bd JE 0x52e8c8 */
    c->eip = 0x52e8bdu; recomp_jump(c, 0x52e8bfu); return;
}
__attribute__((noinline)) void fn_0052e8bf(X86 *RECOMP_CTX c) {
    {   /* 0052e8bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e8c0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e8c5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52e8c0u; recomp_jump(c, 0x52e8c5u); return;
}
__attribute__((noinline)) void fn_0052e8c5(X86 *RECOMP_CTX c) {
    {   /* 0052e8c5 ADD ESP,0x4 */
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
    c->eip = 0x52e8c5u; recomp_jump(c, 0x52e8c8u); return;
}
__attribute__((noinline)) void fn_0052e8c8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052e8c8 MOV EAX,ESI */
    {   /* 0052e8ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052e8cb RET 0x4 */
}
__attribute__((noinline)) void fn_0052e900(X86 *RECOMP_CTX c) {
    {   /* 0052e900 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e902 PUSH 0x97dde8 */
        uint32_t v_ = 0x97dde8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052e907 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052e90d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052e90e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052e915 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e916 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052e917 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0052e919 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0052e91d CALL 0x72acc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e922u);
        recomp_call(c, 0x72acc0u);
    }
    c->eip = 0x52e91du; recomp_jump(c, 0x52e922u); return;
}
__attribute__((noinline)) void fn_0052e922(X86 *RECOMP_CTX c) {
    {   /* 0052e922 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0052e924 MOV dword ptr [ESI + 0xc],EAX */
    wr32(c->r[6], (uint32_t)(0xa125ecu));  /* 0052e927 MOV dword ptr [ESI],0xa125ec */
    {   /* 0052e92d INC dword ptr [0xb492c4] */
        uint32_t ad_ = 0xb492c4u;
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
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0052e933 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0052e937 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0052e939 MOV dword ptr [ESP + 0x10],EAX */
    wr32(c->r[6], (uint32_t)(0xa12684u));  /* 0052e93d MOV dword ptr [ESI],0xa12684 */
    if (c->eflags_zf) { c->eip = 0x52e943u; recomp_jump(c, 0x52e948u); return; }  /* 0052e943 JE 0x52e948 */
    c->eip = 0x52e943u; recomp_jump(c, 0x52e945u); return;
}
__attribute__((noinline)) void fn_0052e945(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x4u);  /* 0052e945 LEA EAX,dword ptr [ECX + 0x4] */
    c->eip = 0x52e945u; recomp_jump(c, 0x52e948u); return;
}
__attribute__((noinline)) void fn_0052e948(X86 *RECOMP_CTX c) {
    {   /* 0052e948 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052e949 MOV ECX,ESI */
    {   /* 0052e94b CALL 0x732a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e950u);
        recomp_call(c, 0x732a20u);
    }
    c->eip = 0x52e94bu; recomp_jump(c, 0x52e950u); return;
}
__attribute__((noinline)) void fn_0052e950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49838u);  /* 0052e950 MOV EAX,dword ptr [0xb49838] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0052e955 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0052e959 INC EAX */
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
    wr32(0xb49838u, (uint32_t)(c->r[0]));  /* 0052e95a MOV dword ptr [0xb49838],EAX */
    c->r[0] = c->r[6];  /* 0052e95f MOV EAX,ESI */
    {   /* 0052e961 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052e962 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052e969 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052e96c RET 0x4 */
}
__attribute__((noinline)) void fn_0052e970(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4983cu;  /* 0052e970 MOV EAX,0xb4983c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052e975 RET */
}
__attribute__((noinline)) void fn_0052e980(X86 *RECOMP_CTX c) {
    c->r[0] = 0x14u;  /* 0052e980 MOV EAX,0x14 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052e985 RET */
}
__attribute__((noinline)) void fn_0052e990(X86 *RECOMP_CTX c) {
    {   /* 0052e990 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052e991 MOV ESI,ECX */
    {   /* 0052e993 CALL 0x75a370 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e998u);
        recomp_call(c, 0x75a370u);
    }
    c->eip = 0x52e993u; recomp_jump(c, 0x52e998u); return;
}
__attribute__((noinline)) void fn_0052e998(X86 *RECOMP_CTX c) {
    {   /* 0052e998 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52e99du; recomp_jump(c, 0x52e9a8u); return; }  /* 0052e99d JE 0x52e9a8 */
    c->eip = 0x52e99du; recomp_jump(c, 0x52e99fu); return;
}
__attribute__((noinline)) void fn_0052e99f(X86 *RECOMP_CTX c) {
    {   /* 0052e99f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052e9a0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e9a5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52e9a0u; recomp_jump(c, 0x52e9a5u); return;
}
__attribute__((noinline)) void fn_0052e9a5(X86 *RECOMP_CTX c) {
    {   /* 0052e9a5 ADD ESP,0x4 */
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
    c->eip = 0x52e9a5u; recomp_jump(c, 0x52e9a8u); return;
}
__attribute__((noinline)) void fn_0052e9a8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052e9a8 MOV EAX,ESI */
    {   /* 0052e9aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052e9ab RET 0x4 */
}
__attribute__((noinline)) void fn_0052e9b0(X86 *RECOMP_CTX c) {
    {   /* 0052e9b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(0xa125d0u));  /* 0052e9b2 MOV dword ptr [ECX],0xa125d0 */
    {   /* 0052e9b8 CALL 0x732660 */
        c->r[4] -= 4; wr32(c->r[4], 0x52e9bdu);
        recomp_call(c, 0x732660u);
    }
    c->eip = 0x52e9b8u; recomp_jump(c, 0x52e9bdu); return;
}
__attribute__((noinline)) void fn_0052e9bd(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052e9bd RET */
}
__attribute__((noinline)) void fn_0052e9c0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0052e9c0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0052e9c2 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0052e9c8 MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 0052e9cf XORPS XMM0,XMM0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 0052e9d2 MOVAPS xmmword ptr [EAX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    {   /* 0052e9d6 MOVAPS xmmword ptr [EAX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x20u) + 0u, s0_);
        wr32((c->r[0] + 0x20u) + 4u, s1_);
        wr32((c->r[0] + 0x20u) + 8u, s2_);
        wr32((c->r[0] + 0x20u) + 12u, s3_);
    }
    {   /* 0052e9da MOVAPS xmmword ptr [EAX + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x30u) + 0u, s0_);
        wr32((c->r[0] + 0x30u) + 4u, s1_);
        wr32((c->r[0] + 0x30u) + 8u, s2_);
        wr32((c->r[0] + 0x30u) + 12u, s3_);
    }
    {   /* 0052e9de MOVAPS xmmword ptr [EAX + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x40u) + 0u, s0_);
        wr32((c->r[0] + 0x40u) + 4u, s1_);
        wr32((c->r[0] + 0x40u) + 8u, s2_);
        wr32((c->r[0] + 0x40u) + 12u, s3_);
    }
    {   /* 0052e9e2 MOVAPS xmmword ptr [EAX + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x50u) + 0u, s0_);
        wr32((c->r[0] + 0x50u) + 4u, s1_);
        wr32((c->r[0] + 0x50u) + 8u, s2_);
        wr32((c->r[0] + 0x50u) + 12u, s3_);
    }
    {   /* 0052e9e6 MOVAPS xmmword ptr [EAX + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x60u) + 0u, s0_);
        wr32((c->r[0] + 0x60u) + 4u, s1_);
        wr32((c->r[0] + 0x60u) + 8u, s2_);
        wr32((c->r[0] + 0x60u) + 12u, s3_);
    }
    {   /* 0052e9ea MOVAPS xmmword ptr [EAX + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x70u) + 0u, s0_);
        wr32((c->r[0] + 0x70u) + 4u, s1_);
        wr32((c->r[0] + 0x70u) + 8u, s2_);
        wr32((c->r[0] + 0x70u) + 12u, s3_);
    }
    c->r[1] = 0x3f800000u;  /* 0052e9ee MOV ECX,0x3f800000 */
    wr32((c->r[0] + 0x50u), (uint32_t)(c->r[1]));  /* 0052e9f3 MOV dword ptr [EAX + 0x50],ECX */
    wr32((c->r[0] + 0x64u), (uint32_t)(c->r[1]));  /* 0052e9f6 MOV dword ptr [EAX + 0x64],ECX */
    wr32((c->r[0] + 0x78u), (uint32_t)(c->r[1]));  /* 0052e9f9 MOV dword ptr [EAX + 0x78],ECX */
    {   /* 0052e9fc MOVAPS xmmword ptr [EAX + 0x80],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x80u) + 0u, s0_);
        wr32((c->r[0] + 0x80u) + 4u, s1_);
        wr32((c->r[0] + 0x80u) + 8u, s2_);
        wr32((c->r[0] + 0x80u) + 12u, s3_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052ea03 RET */
}
__attribute__((noinline)) void fn_0052ea10(X86 *RECOMP_CTX c) {
    {   /* 0052ea10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ea12 PUSH 0x97de08 */
        uint32_t v_ = 0x97de08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052ea17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052ea1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052ea1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052ea25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ea26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ea27 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052ea28 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0052ea2a MOV dword ptr [ESP + 0x8],EDI */
    wr32(c->r[7], (uint32_t)(0xa1271cu));  /* 0052ea2e MOV dword ptr [EDI],0xa1271c */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0052ea34 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0052ea3c CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ea41u);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x52ea3cu; recomp_jump(c, 0x52ea41u); return;
}
__attribute__((noinline)) void fn_0052ea41(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052ea41 MOV ESI,EAX */
    {   /* 0052ea43 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ea45u; recomp_jump(c, 0x52ea5fu); return; }  /* 0052ea45 JE 0x52ea5f */
    c->eip = 0x52ea45u; recomp_jump(c, 0x52ea47u); return;
}
__attribute__((noinline)) void fn_0052ea47(X86 *RECOMP_CTX c) {
    {   /* 0052ea47 PUSH 0xb497ac */
        uint32_t v_ = 0xb497acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ea4c MOV ECX,ESI */
    {   /* 0052ea4e CALL 0x6f2120 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ea53u);
        recomp_call(c, 0x6f2120u);
    }
    c->eip = 0x52ea4eu; recomp_jump(c, 0x52ea53u); return;
}
__attribute__((noinline)) void fn_0052ea53(X86 *RECOMP_CTX c) {
    {   /* 0052ea53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ea55u; recomp_jump(c, 0x52ea5fu); return; }  /* 0052ea55 JE 0x52ea5f */
    c->eip = 0x52ea55u; recomp_jump(c, 0x52ea57u); return;
}
__attribute__((noinline)) void fn_0052ea57(X86 *RECOMP_CTX c) {
    {   /* 0052ea57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ea58 MOV ECX,ESI */
    {   /* 0052ea5a CALL 0x6f1f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ea5fu);
        recomp_call(c, 0x6f1f90u);
    }
    c->eip = 0x52ea5au; recomp_jump(c, 0x52ea5fu); return;
}
__attribute__((noinline)) void fn_0052ea5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0052ea5f MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0052ea61 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0052ea69 CALL 0x710600 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ea6eu);
        recomp_call(c, 0x710600u);
    }
    c->eip = 0x52ea69u; recomp_jump(c, 0x52ea6eu); return;
}
__attribute__((noinline)) void fn_0052ea6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0052ea6e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0052ea72 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052ea73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052ea74 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052ea7b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052ea7e RET */
}
__attribute__((noinline)) void fn_0052ea80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xadc43cu;  /* 0052ea80 MOV EAX,0xadc43c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052ea85 RET */
}
__attribute__((noinline)) void fn_0052ea90(X86 *RECOMP_CTX c) {
    {   /* 0052ea90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052ea91 MOV ESI,ECX */
    {   /* 0052ea93 CALL 0x52ea10 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ea98u);
        recomp_call(c, 0x52ea10u);
    }
    c->eip = 0x52ea93u; recomp_jump(c, 0x52ea98u); return;
}
__attribute__((noinline)) void fn_0052ea98(X86 *RECOMP_CTX c) {
    {   /* 0052ea98 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ea9du; recomp_jump(c, 0x52eaa8u); return; }  /* 0052ea9d JE 0x52eaa8 */
    c->eip = 0x52ea9du; recomp_jump(c, 0x52ea9fu); return;
}
__attribute__((noinline)) void fn_0052ea9f(X86 *RECOMP_CTX c) {
    {   /* 0052ea9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eaa0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eaa5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52eaa0u; recomp_jump(c, 0x52eaa5u); return;
}
__attribute__((noinline)) void fn_0052eaa5(X86 *RECOMP_CTX c) {
    {   /* 0052eaa5 ADD ESP,0x4 */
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
    c->eip = 0x52eaa5u; recomp_jump(c, 0x52eaa8u); return;
}
__attribute__((noinline)) void fn_0052eaa8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052eaa8 MOV EAX,ESI */
    {   /* 0052eaaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052eaab RET 0x4 */
}
__attribute__((noinline)) void fn_0052eab0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0052eab0 MOV EAX,ECX */
    {   /* 0052eab2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0052eab4 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0052eab7 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0052eaba MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(0x1u));  /* 0052eabd MOV dword ptr [EAX + 0x8],0x1 */
    wr32(c->r[0], (uint32_t)(0xa127a0u));  /* 0052eac4 MOV dword ptr [EAX],0xa127a0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052eaca RET */
}
__attribute__((noinline)) void fn_0052ead0(X86 *RECOMP_CTX c) {
    {   /* 0052ead0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052ead1 MOV EBP,ESP */
    {   /* 0052ead3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ead6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ead8 PUSH 0x97de39 */
        uint32_t v_ = 0x97de39u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052eadd MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052eae3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052eae4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0052eaeb SUB ESP,0xc8 */
        uint32_t a_ = c->r[4], b_ = 0xc8u;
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
    {   /* 0052eaf1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eaf2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eaf3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0052eaf4 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0052eaf7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052eaf9 CMP EDI,EBX */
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
    c->r[6] = c->r[1];  /* 0052eafb MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x52eafdu; recomp_jump(c, 0x52ed10u); return; }  /* 0052eafd JE 0x52ed10 */
    c->eip = 0x52eafdu; recomp_jump(c, 0x52eb03u); return;
}
__attribute__((noinline)) void fn_0052eb03(X86 *RECOMP_CTX c) {
    {   /* 0052eb03 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eb05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052eb06 MOV ECX,EDI */
    {   /* 0052eb08 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eb0du);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x52eb08u; recomp_jump(c, 0x52eb0du); return;
}
__attribute__((noinline)) void fn_0052eb0d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x104u));  /* 0052eb0d MOV EDI,dword ptr [EDI + 0x104] */
    {   /* 0052eb13 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52eb15u; recomp_jump(c, 0x52ed10u); return; }  /* 0052eb15 JE 0x52ed10 */
    c->eip = 0x52eb15u; recomp_jump(c, 0x52eb1bu); return;
}
__attribute__((noinline)) void fn_0052eb1b(X86 *RECOMP_CTX c) {
    {   /* 0052eb1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eb1c CALL 0x4786b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eb21u);
        recomp_call(c, 0x4786b0u);
    }
    c->eip = 0x52eb1cu; recomp_jump(c, 0x52eb21u); return;
}
__attribute__((noinline)) void fn_0052eb21(X86 *RECOMP_CTX c) {
    {   /* 0052eb21 ADD ESP,0x4 */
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
    {   /* 0052eb24 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0052eb26 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x52eb2au; recomp_jump(c, 0x52ed10u); return; }  /* 0052eb2a JE 0x52ed10 */
    c->eip = 0x52eb2au; recomp_jump(c, 0x52eb30u); return;
}
__attribute__((noinline)) void fn_0052eb30(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0052eb30 MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0052eb34 MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0052eb38 MOV dword ptr [ESP + 0x24],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 0052eb3c MOV dword ptr [ESP + 0x1c],0x1 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xa127a0u));  /* 0052eb44 MOV dword ptr [ESP + 0x14],0xa127a0 */
    c->r[1] = c->r[6];  /* 0052eb4c MOV ECX,ESI */
    wr32((c->r[4] + 0xdcu), (uint32_t)(c->r[3]));  /* 0052eb4e MOV dword ptr [ESP + 0xdc],EBX */
    {   /* 0052eb55 CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eb5au);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x52eb55u; recomp_jump(c, 0x52eb5au); return;
}
__attribute__((noinline)) void fn_0052eb5a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0052eb5a LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0052eb5e CALL 0x75a300 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eb63u);
        recomp_call(c, 0x75a300u);
    }
    c->eip = 0x52eb5eu; recomp_jump(c, 0x52eb63u); return;
}
__attribute__((noinline)) void fn_0052eb63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0052eb63 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[6] = rd32((c->r[6] + 0x10u));  /* 0052eb67 MOV ESI,dword ptr [ESI + 0x10] */
    {   /* 0052eb6a CMP ESI,EBX */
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
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0052eb6c MOV EAX,dword ptr [EAX + 0x10] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0052eb6f MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x52eb73u; recomp_jump(c, 0x52eb7eu); return; }  /* 0052eb73 JE 0x52eb7e */
    c->eip = 0x52eb73u; recomp_jump(c, 0x52eb75u); return;
}
__attribute__((noinline)) void fn_0052eb75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0052eb75 MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0052eb78 MOV dword ptr [ESP + 0x20],ECX */
    c->eip = 0x52eb7cu; recomp_jump(c, 0x52eb82u); return;  /* 0052eb7c JMP 0x52eb82 */
}
__attribute__((noinline)) void fn_0052eb7e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0052eb7e MOV dword ptr [ESP + 0x20],EBX */
    c->eip = 0x52eb7eu; recomp_jump(c, 0x52eb82u); return;
}
__attribute__((noinline)) void fn_0052eb82(X86 *RECOMP_CTX c) {
    {   /* 0052eb82 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52eb84u; recomp_jump(c, 0x52eb8fu); return; }  /* 0052eb84 JE 0x52eb8f */
    c->eip = 0x52eb84u; recomp_jump(c, 0x52eb86u); return;
}
__attribute__((noinline)) void fn_0052eb86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0052eb86 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0052eb89 MOV dword ptr [ESP + 0x24],EDX */
    c->eip = 0x52eb8du; recomp_jump(c, 0x52eb93u); return;  /* 0052eb8d JMP 0x52eb93 */
}
__attribute__((noinline)) void fn_0052eb8f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0052eb8f MOV dword ptr [ESP + 0x24],EBX */
    c->eip = 0x52eb8fu; recomp_jump(c, 0x52eb93u); return;
}
__attribute__((noinline)) void fn_0052eb93(X86 *RECOMP_CTX c) {
    {   /* 0052eb93 ADD EDI,0x14c */
        uint32_t a_ = c->r[7], b_ = 0x14cu;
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
    c->r[0] = (c->r[4] + 0x50u);  /* 0052eb99 LEA EAX,dword ptr [ESP + 0x50] */
    {   /* 0052eb9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eb9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eb9f CALL 0x52e810 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eba4u);
        recomp_call(c, 0x52e810u);
    }
    c->eip = 0x52eb9fu; recomp_jump(c, 0x52eba4u); return;
}
__attribute__((noinline)) void fn_0052eba4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052eba4 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[3]));  /* 0052eba8 MOV dword ptr [ECX + 0xc],EBX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0052ebab MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x10u), (uint32_t)(0x3dcccccdu));  /* 0052ebaf MOV dword ptr [EDX + 0x10],0x3dcccccd */
    {   /* 0052ebb6 MOVAPS XMM0,xmmword ptr [ESP + 0x58] */
        uint32_t s0_ = rd32((c->r[4] + 0x58u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x58u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x58u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x58u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052ebbb ADD ESP,0x8 */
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
    c->r[0] = (c->r[4] + 0x30u);  /* 0052ebbe LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0052ebc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ebc3 MOVAPS xmmword ptr [ESP + 0x94],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x94u) + 0u, s0_);
        wr32((c->r[4] + 0x94u) + 4u, s1_);
        wr32((c->r[4] + 0x94u) + 8u, s2_);
        wr32((c->r[4] + 0x94u) + 12u, s3_);
    }
    {   /* 0052ebcb MOVAPS XMM0,xmmword ptr [ESP + 0x64] */
        uint32_t s0_ = rd32((c->r[4] + 0x64u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x64u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x64u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x64u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0x84u);  /* 0052ebd0 LEA ECX,dword ptr [ESP + 0x84] */
    {   /* 0052ebd7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052ebd8 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0052ebdc MOVAPS xmmword ptr [ESP + 0xa8],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa8u) + 0u, s0_);
        wr32((c->r[4] + 0xa8u) + 4u, s1_);
        wr32((c->r[4] + 0xa8u) + 8u, s2_);
        wr32((c->r[4] + 0xa8u) + 12u, s3_);
    }
    {   /* 0052ebe4 MOVAPS XMM0,xmmword ptr [ESP + 0x78] */
        uint32_t s0_ = rd32((c->r[4] + 0x78u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x78u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x78u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x78u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 0052ebe9 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 0052ebed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x9cu);  /* 0052ebee LEA EAX,dword ptr [ESP + 0x9c] */
    {   /* 0052ebf5 MOVAPS xmmword ptr [ESP + 0xbc],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xbcu) + 0u, s0_);
        wr32((c->r[4] + 0xbcu) + 4u, s1_);
        wr32((c->r[4] + 0xbcu) + 8u, s2_);
        wr32((c->r[4] + 0xbcu) + 12u, s3_);
    }
    {   /* 0052ebfd MOVAPS XMM0,xmmword ptr [ESP + 0x8c] */
        uint32_t s0_ = rd32((c->r[4] + 0x8cu) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x8cu) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x8cu) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x8cu) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052ec05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ec06 MOVAPS xmmword ptr [ESP + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xd0u) + 0u, s0_);
        wr32((c->r[4] + 0xd0u) + 4u, s1_);
        wr32((c->r[4] + 0xd0u) + 8u, s2_);
        wr32((c->r[4] + 0xd0u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0052ec0e MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0052ec16 MOV dword ptr [ESP + 0x44],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f800000u));  /* 0052ec1e MOV dword ptr [ESP + 0x48],0x3f800000 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 0052ec26 MOV dword ptr [ESP + 0x4c],0x0 */
    {   /* 0052ec2e CALL 0x759bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ec33u);
        recomp_call(c, 0x759bc0u);
    }
    c->eip = 0x52ec2eu; recomp_jump(c, 0x52ec33u); return;
}
__attribute__((noinline)) void fn_0052ec33(X86 *RECOMP_CTX c) {
    {   /* 0052ec33 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ec35 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ec3au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52ec35u; recomp_jump(c, 0x52ec3au); return;
}
__attribute__((noinline)) void fn_0052ec3a(X86 *RECOMP_CTX c) {
    {   /* 0052ec3a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0052ec3d MOV dword ptr [ESP + 0x4c],EAX */
    {   /* 0052ec41 CMP EAX,EBX */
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
    wr8((c->r[4] + 0xdcu), (uint8_t)(0x1u));  /* 0052ec43 MOV byte ptr [ESP + 0xdc],0x1 */
    if (c->eflags_zf) { c->eip = 0x52ec4bu; recomp_jump(c, 0x52ec5bu); return; }  /* 0052ec4b JE 0x52ec5b */
    c->eip = 0x52ec4bu; recomp_jump(c, 0x52ec4du); return;
}
__attribute__((noinline)) void fn_0052ec4d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0052ec4d LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0052ec51 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0052ec52 MOV ECX,EAX */
    {   /* 0052ec54 CALL 0x52e900 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ec59u);
        recomp_call(c, 0x52e900u);
    }
    c->eip = 0x52ec54u; recomp_jump(c, 0x52ec59u); return;
}
__attribute__((noinline)) void fn_0052ec59(X86 *RECOMP_CTX c) {
    c->eip = 0x52ec59u; recomp_jump(c, 0x52ec5du); return;  /* 0052ec59 JMP 0x52ec5d */
}
__attribute__((noinline)) void fn_0052ec5b(X86 *RECOMP_CTX c) {
    {   /* 0052ec5b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ec5bu; recomp_jump(c, 0x52ec5du); return;
}
__attribute__((noinline)) void fn_0052ec5d(X86 *RECOMP_CTX c) {
    {   /* 0052ec5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ec5e MOV ECX,ESI */
    wr8((c->r[4] + 0xe0u), (uint8_t)((uint8_t)c->r[3]));  /* 0052ec60 MOV byte ptr [ESP + 0xe0],BL */
    {   /* 0052ec67 CALL 0x736700 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ec6cu);
        recomp_call(c, 0x736700u);
    }
    c->eip = 0x52ec67u; recomp_jump(c, 0x52ec6cu); return;
}
__attribute__((noinline)) void fn_0052ec6c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 0052ec6c MOV EDI,dword ptr [ESP + 0x2c] */
    {   /* 0052ec70 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ec72u; recomp_jump(c, 0x52ec87u); return; }  /* 0052ec72 JE 0x52ec87 */
    c->eip = 0x52ec72u; recomp_jump(c, 0x52ec74u); return;
}
__attribute__((noinline)) void fn_0052ec74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0052ec74 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0052ec77 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ec79u; recomp_jump(c, 0x52ec87u); return; }  /* 0052ec79 JE 0x52ec87 */
    c->eip = 0x52ec79u; recomp_jump(c, 0x52ec7bu); return;
}
__attribute__((noinline)) void fn_0052ec7b(X86 *RECOMP_CTX c) {
    {   /* 0052ec7b ADD EAX,0x14 */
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
    {   /* 0052ec7e CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ec80u; recomp_jump(c, 0x52ec87u); return; }  /* 0052ec80 JE 0x52ec87 */
    c->eip = 0x52ec80u; recomp_jump(c, 0x52ec82u); return;
}
__attribute__((noinline)) void fn_0052ec82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0052ec82 MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x52ec85u; recomp_jump(c, 0x52ec89u); return;  /* 0052ec85 JMP 0x52ec89 */
}
__attribute__((noinline)) void fn_0052ec87(X86 *RECOMP_CTX c) {
    {   /* 0052ec87 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ec87u; recomp_jump(c, 0x52ec89u); return;
}
__attribute__((noinline)) void fn_0052ec89(X86 *RECOMP_CTX c) {
    {   /* 0052ec89 AND EAX,0xfffff6c0 */
        uint32_t r_ = (c->r[0] & 0xfffff6c0u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ec8e OR EAX,0x1600 */
        uint32_t r_ = (c->r[0] | 0x1600u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ec93 OR EAX,0x8 */
        uint32_t r_ = (c->r[0] | 0x8u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ec96 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ec98u; recomp_jump(c, 0x52ecabu); return; }  /* 0052ec98 JE 0x52ecab */
    c->eip = 0x52ec98u; recomp_jump(c, 0x52ec9au); return;
}
__attribute__((noinline)) void fn_0052ec9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0052ec9a MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0052ec9d CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ec9fu; recomp_jump(c, 0x52ecabu); return; }  /* 0052ec9f JE 0x52ecab */
    c->eip = 0x52ec9fu; recomp_jump(c, 0x52eca1u); return;
}
__attribute__((noinline)) void fn_0052eca1(X86 *RECOMP_CTX c) {
    {   /* 0052eca1 ADD ECX,0x14 */
        uint32_t a_ = c->r[1], b_ = 0x14u;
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
    {   /* 0052eca4 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52eca6u; recomp_jump(c, 0x52ecabu); return; }  /* 0052eca6 JE 0x52ecab */
    c->eip = 0x52eca6u; recomp_jump(c, 0x52eca8u); return;
}
__attribute__((noinline)) void fn_0052eca8(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 0052eca8 MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = 0x52eca8u; recomp_jump(c, 0x52ecabu); return;
}
__attribute__((noinline)) void fn_0052ecab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052ecab MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0052ecad MOV ECX,ESI */
    {   /* 0052ecaf CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x52ecb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ecafu; recomp_jump(c, 0x52ecb5u); return;
}
__attribute__((noinline)) void fn_0052ecb5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0052ecb5 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0052ecb7 MOV ECX,EDI */
    {   /* 0052ecb9 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x52ecbcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ecb9u; recomp_jump(c, 0x52ecbcu); return;
}
__attribute__((noinline)) void fn_0052ecbc(X86 *RECOMP_CTX c) {
    {   /* 0052ecbc CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ecbeu; recomp_jump(c, 0x52ecc8u); return; }  /* 0052ecbe JE 0x52ecc8 */
    c->eip = 0x52ecbeu; recomp_jump(c, 0x52ecc0u); return;
}
__attribute__((noinline)) void fn_0052ecc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 0052ecc0 MOV EAX,dword ptr [EAX + 0x2b0] */
    c->eip = 0x52ecc6u; recomp_jump(c, 0x52eccau); return;  /* 0052ecc6 JMP 0x52ecca */
}
__attribute__((noinline)) void fn_0052ecc8(X86 *RECOMP_CTX c) {
    {   /* 0052ecc8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ecc8u; recomp_jump(c, 0x52eccau); return;
}
__attribute__((noinline)) void fn_0052ecca(X86 *RECOMP_CTX c) {
    {   /* 0052ecca CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x52ecccu; recomp_jump(c, 0x52ecebu); return; }  /* 0052eccc JNE 0x52eceb */
    c->eip = 0x52ecccu; recomp_jump(c, 0x52ecceu); return;
}
__attribute__((noinline)) void fn_0052ecce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0052ecce MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0052ecd2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ecd3 PUSH 0xb48690 */
        uint32_t v_ = 0xb48690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ecd8 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ecddu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x52ecd8u; recomp_jump(c, 0x52ecddu); return;
}
__attribute__((noinline)) void fn_0052ecdd(X86 *RECOMP_CTX c) {
    {   /* 0052ecdd ADD ESP,0x8 */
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
    {   /* 0052ece0 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ece2u; recomp_jump(c, 0x52ecf3u); return; }  /* 0052ece2 JE 0x52ecf3 */
    c->eip = 0x52ece2u; recomp_jump(c, 0x52ece4u); return;
}
__attribute__((noinline)) void fn_0052ece4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x20u));  /* 0052ece4 MOV EAX,dword ptr [EAX + 0x20] */
    {   /* 0052ece7 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ece9u; recomp_jump(c, 0x52ecf3u); return; }  /* 0052ece9 JE 0x52ecf3 */
    c->eip = 0x52ece9u; recomp_jump(c, 0x52ecebu); return;
}
__attribute__((noinline)) void fn_0052eceb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052eceb MOV EDX,dword ptr [ESI] */
    {   /* 0052eced PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ecee MOV ECX,ESI */
    {   /* 0052ecf0 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x52ecf3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ecf0u; recomp_jump(c, 0x52ecf3u); return;
}
__attribute__((noinline)) void fn_0052ecf3(X86 *RECOMP_CTX c) {
    {   /* 0052ecf3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0052ecf4 LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0xffffffffu));  /* 0052ecf8 MOV dword ptr [ESP + 0xe0],0xffffffff */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xa125d0u));  /* 0052ed03 MOV dword ptr [ESP + 0x18],0xa125d0 */
    {   /* 0052ed0b CALL 0x732660 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ed10u);
        recomp_call(c, 0x732660u);
    }
    c->eip = 0x52ed0bu; recomp_jump(c, 0x52ed10u); return;
}
__attribute__((noinline)) void fn_0052ed10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xd4u));  /* 0052ed10 MOV ECX,dword ptr [ESP + 0xd4] */
    {   /* 0052ed17 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052ed18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052ed19 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052ed20 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0052ed21 MOV ESP,EBP */
    {   /* 0052ed23 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052ed24 RET 0x4 */
}
__attribute__((noinline)) void fn_0052ed30(X86 *RECOMP_CTX c) {
    {   /* 0052ed30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0052ed31 MOV EBP,ESP */
    {   /* 0052ed33 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ed36 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ed38 PUSH 0x97de85 */
        uint32_t v_ = 0x97de85u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052ed3d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052ed43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052ed44 MOV dword ptr FS:[0x0],ESP */
    {   /* 0052ed4b SUB ESP,0x19c */
        uint32_t a_ = c->r[4], b_ = 0x19cu;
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
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0052ed51 FLD float ptr [EBP + 0x8] */
    {   /* 0052ed54 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ed55 FCOMP float ptr [0x9f2a2c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f2a2cu));
        fdrop(c);
    }
    {   /* 0052ed5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0052ed5c MOV EDI,ECX */
    {   /* 0052ed5e OR byte ptr [EDI + 0xc],0x41 */
        uint32_t ad_ = (c->r[7] + 0xcu);
        uint32_t r_ = (rd8(ad_) | 0x41u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052ed62 MOV dword ptr [EDI + 0x14],0x3f800000 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052ed69 FNSTSW AX */
    {   /* 0052ed6b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ed6eu; recomp_jump(c, 0x52ed77u); return; }  /* 0052ed6e JNE 0x52ed77 */
    c->eip = 0x52ed6eu; recomp_jump(c, 0x52ed70u); return;
}
__attribute__((noinline)) void fn_0052ed70(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(0x42800000u));  /* 0052ed70 MOV dword ptr [EBP + 0x8],0x42800000 */
    c->eip = 0x52ed70u; recomp_jump(c, 0x52ed77u); return;
}
__attribute__((noinline)) void fn_0052ed77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0052ed77 FLD float ptr [EBP + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0052ed7a MOV dword ptr [ESP + 0x8],0x0 */
    {   /* 0052ed82 FSUB float ptr [EBP + 0xc] */
        double v_ = (double)rdf32((c->r[5] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0052ed85 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0052ed89 MOV dword ptr [ESP + 0x10],0x0 */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0052ed91 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0052ed95 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0052ed99 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0052ed9d MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0052eda1 MOV EAX,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0052eda4 MOV dword ptr [ESP + 0x2c],EDX */
    c->r[2] = c->r[0];  /* 0052eda8 MOV EDX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0052edaa MOV dword ptr [ESP + 0x28],ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0052edae MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0052edb2 MOV dword ptr [ESP + 0x8],0x0 */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0052edba MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0052edbe MOV dword ptr [ESP + 0x10],0x0 */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052edc6 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0052edca PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0052edcc MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0052edd0 MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0052edd4 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0052edd8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52edddu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52edd8u; recomp_jump(c, 0x52edddu); return;
}
__attribute__((noinline)) void fn_0052eddd(X86 *RECOMP_CTX c) {
    {   /* 0052eddd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0052ede0 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0052ede4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1acu), (uint32_t)(0x0u));  /* 0052ede6 MOV dword ptr [ESP + 0x1ac],0x0 */
    if (c->eflags_zf) { c->eip = 0x52edf1u; recomp_jump(c, 0x52ee0cu); return; }  /* 0052edf1 JE 0x52ee0c */
    c->eip = 0x52edf1u; recomp_jump(c, 0x52edf3u); return;
}
__attribute__((noinline)) void fn_0052edf3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0052edf3 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0052edf6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0052edf7 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0052edfb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0052edfc LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0052ee00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0052ee01 MOV ECX,EAX */
    {   /* 0052ee03 CALL 0x75e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ee08u);
        recomp_call(c, 0x75e250u);
    }
    c->eip = 0x52ee03u; recomp_jump(c, 0x52ee08u); return;
}
__attribute__((noinline)) void fn_0052ee08(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052ee08 MOV ESI,EAX */
    c->eip = 0x52ee0au; recomp_jump(c, 0x52ee0eu); return;  /* 0052ee0a JMP 0x52ee0e */
}
__attribute__((noinline)) void fn_0052ee0c(X86 *RECOMP_CTX c) {
    {   /* 0052ee0c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ee0cu; recomp_jump(c, 0x52ee0eu); return;
}
__attribute__((noinline)) void fn_0052ee0e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xc0u);  /* 0052ee0e LEA ECX,dword ptr [ESP + 0xc0] */
    wr32((c->r[4] + 0x1acu), (uint32_t)(0xffffffffu));  /* 0052ee15 MOV dword ptr [ESP + 0x1ac],0xffffffff */
    {   /* 0052ee20 CALL 0x7377a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ee25u);
        recomp_call(c, 0x7377a0u);
    }
    c->eip = 0x52ee20u; recomp_jump(c, 0x52ee25u); return;
}
__attribute__((noinline)) void fn_0052ee25(X86 *RECOMP_CTX c) {
    {   /* 0052ee25 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1acu), (uint32_t)(0x1u));  /* 0052ee27 MOV dword ptr [ESP + 0x1ac],0x1 */
    wr32((c->r[4] + 0xc0u), (uint32_t)(0x0u));  /* 0052ee32 MOV dword ptr [ESP + 0xc0],0x0 */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0x0u));  /* 0052ee3d MOV dword ptr [ESP + 0xe0],0x0 */
    if (c->eflags_zf) { c->eip = 0x52ee48u; recomp_jump(c, 0x52ee4fu); return; }  /* 0052ee48 JE 0x52ee4f */
    c->eip = 0x52ee48u; recomp_jump(c, 0x52ee4au); return;
}
__attribute__((noinline)) void fn_0052ee4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0052ee4a MOV EAX,dword ptr [ESI + 0x8] */
    c->eip = 0x52ee4du; recomp_jump(c, 0x52ee51u); return;  /* 0052ee4d JMP 0x52ee51 */
}
__attribute__((noinline)) void fn_0052ee4f(X86 *RECOMP_CTX c) {
    {   /* 0052ee4f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ee4fu; recomp_jump(c, 0x52ee51u); return;
}
__attribute__((noinline)) void fn_0052ee51(X86 *RECOMP_CTX c) {
    {   /* 0052ee51 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ee53 XORPS XMM0,XMM0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 0052ee56 MOVAPS xmmword ptr [ESP + 0x80],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x80u) + 0u, s0_);
        wr32((c->r[4] + 0x80u) + 4u, s1_);
        wr32((c->r[4] + 0x80u) + 8u, s2_);
        wr32((c->r[4] + 0x80u) + 12u, s3_);
    }
    {   /* 0052ee5e MOVAPS xmmword ptr [ESP + 0x90],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x90u) + 0u, s0_);
        wr32((c->r[4] + 0x90u) + 4u, s1_);
        wr32((c->r[4] + 0x90u) + 8u, s2_);
        wr32((c->r[4] + 0x90u) + 12u, s3_);
    }
    {   /* 0052ee66 MOVAPS xmmword ptr [ESP + 0xa0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[0]));  /* 0052ee6e MOV dword ptr [ESP + 0xc4],EAX */
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[0]));  /* 0052ee75 MOV dword ptr [ESP + 0xe4],EAX */
    wr32((c->r[4] + 0x170u), (uint32_t)(0x40000000u));  /* 0052ee7c MOV dword ptr [ESP + 0x170],0x40000000 */
    wr32((c->r[4] + 0x178u), (uint32_t)(0x40000000u));  /* 0052ee87 MOV dword ptr [ESP + 0x178],0x40000000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0052ee92 MOV dword ptr [ESP + 0x30],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0052ee9a MOV dword ptr [ESP + 0x34],0x0 */
    {   /* 0052eea2 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 0052eea7 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    {   /* 0052eeac MOVAPS xmmword ptr [ESP + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x60u) + 0u, s0_);
        wr32((c->r[4] + 0x60u) + 4u, s1_);
        wr32((c->r[4] + 0x60u) + 8u, s2_);
        wr32((c->r[4] + 0x60u) + 12u, s3_);
    }
    {   /* 0052eeb1 MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x80u), (uint32_t)(0x3f800000u));  /* 0052eeb6 MOV dword ptr [ESP + 0x80],0x3f800000 */
    wr32((c->r[4] + 0x94u), (uint32_t)(0x3f800000u));  /* 0052eec1 MOV dword ptr [ESP + 0x94],0x3f800000 */
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x3f800000u));  /* 0052eecc MOV dword ptr [ESP + 0xa8],0x3f800000 */
    {   /* 0052eed7 MOVAPS xmmword ptr [ESP + 0xb0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xb0u) + 0u, s0_);
        wr32((c->r[4] + 0xb0u) + 4u, s1_);
        wr32((c->r[4] + 0xb0u) + 8u, s2_);
        wr32((c->r[4] + 0xb0u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x52eedfu; recomp_jump(c, 0x52eee6u); return; }  /* 0052eedf JE 0x52eee6 */
    c->eip = 0x52eedfu; recomp_jump(c, 0x52eee1u); return;
}
__attribute__((noinline)) void fn_0052eee1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0052eee1 MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x52eee4u; recomp_jump(c, 0x52eee8u); return;  /* 0052eee4 JMP 0x52eee8 */
}
__attribute__((noinline)) void fn_0052eee6(X86 *RECOMP_CTX c) {
    {   /* 0052eee6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52eee6u; recomp_jump(c, 0x52eee8u); return;
}
__attribute__((noinline)) void fn_0052eee8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x30u);  /* 0052eee8 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0052eeec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eeed PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eef2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052eef3 CALL 0x75dde0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52eef8u);
        recomp_call(c, 0x75dde0u);
    }
    c->eip = 0x52eef3u; recomp_jump(c, 0x52eef8u); return;
}
__attribute__((noinline)) void fn_0052eef8(X86 *RECOMP_CTX c) {
    {   /* 0052eef8 MOVAPS XMM0,xmmword ptr [ESP + 0x4c] */
        uint32_t s0_ = rd32((c->r[4] + 0x4cu) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x4cu) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x4cu) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x4cu) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052eefd MOVAPS xmmword ptr [ESP + 0x16c],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x16cu) + 0u, s0_);
        wr32((c->r[4] + 0x16cu) + 4u, s1_);
        wr32((c->r[4] + 0x16cu) + 8u, s2_);
        wr32((c->r[4] + 0x16cu) + 12u, s3_);
    }
    {   /* 0052ef05 MOVAPS XMM0,xmmword ptr [ESP + 0x5c] */
        uint32_t s0_ = rd32((c->r[4] + 0x5cu) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x5cu) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x5cu) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x5cu) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052ef0a MOVAPS xmmword ptr [ESP + 0x13c],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x13cu) + 0u, s0_);
        wr32((c->r[4] + 0x13cu) + 4u, s1_);
        wr32((c->r[4] + 0x13cu) + 8u, s2_);
        wr32((c->r[4] + 0x13cu) + 12u, s3_);
    }
    {   /* 0052ef12 MOVAPS XMM0,xmmword ptr [ESP + 0x6c] */
        uint32_t s0_ = rd32((c->r[4] + 0x6cu) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x6cu) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x6cu) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x6cu) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052ef17 MOVAPS xmmword ptr [ESP + 0x14c],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x14cu) + 0u, s0_);
        wr32((c->r[4] + 0x14cu) + 4u, s1_);
        wr32((c->r[4] + 0x14cu) + 8u, s2_);
        wr32((c->r[4] + 0x14cu) + 12u, s3_);
    }
    {   /* 0052ef1f MOVAPS XMM0,xmmword ptr [ESP + 0x7c] */
        uint32_t s0_ = rd32((c->r[4] + 0x7cu) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x7cu) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x7cu) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x7cu) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0052ef24 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ef26 MOVAPS xmmword ptr [ESP + 0x160],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x160u) + 0u, s0_);
        wr32((c->r[4] + 0x160u) + 4u, s1_);
        wr32((c->r[4] + 0x160u) + 8u, s2_);
        wr32((c->r[4] + 0x160u) + 12u, s3_);
    }
    wr8((c->r[4] + 0x1a0u), (uint8_t)(0x6u));  /* 0052ef2e MOV byte ptr [ESP + 0x1a0],0x6 */
    {   /* 0052ef36 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ef3bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52ef36u; recomp_jump(c, 0x52ef3bu); return;
}
__attribute__((noinline)) void fn_0052ef3b(X86 *RECOMP_CTX c) {
    {   /* 0052ef3b ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0052ef3e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0052ef42 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1acu), (uint8_t)(0x2u));  /* 0052ef44 MOV byte ptr [ESP + 0x1ac],0x2 */
    if (c->eflags_zf) { c->eip = 0x52ef4cu; recomp_jump(c, 0x52ef5fu); return; }  /* 0052ef4c JE 0x52ef5f */
    c->eip = 0x52ef4cu; recomp_jump(c, 0x52ef4eu); return;
}
__attribute__((noinline)) void fn_0052ef4e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xc0u);  /* 0052ef4e LEA ECX,dword ptr [ESP + 0xc0] */
    {   /* 0052ef55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0052ef56 MOV ECX,EAX */
    {   /* 0052ef58 CALL 0x528280 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ef5du);
        recomp_call(c, 0x528280u);
    }
    c->eip = 0x52ef58u; recomp_jump(c, 0x52ef5du); return;
}
__attribute__((noinline)) void fn_0052ef5d(X86 *RECOMP_CTX c) {
    c->eip = 0x52ef5du; recomp_jump(c, 0x52ef61u); return;  /* 0052ef5d JMP 0x52ef61 */
}
__attribute__((noinline)) void fn_0052ef5f(X86 *RECOMP_CTX c) {
    {   /* 0052ef5f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52ef5fu; recomp_jump(c, 0x52ef61u); return;
}
__attribute__((noinline)) void fn_0052ef61(X86 *RECOMP_CTX c) {
    {   /* 0052ef61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ef62 MOV ECX,EDI */
    wr8((c->r[4] + 0x1b0u), (uint8_t)(0x1u));  /* 0052ef64 MOV byte ptr [ESP + 0x1b0],0x1 */
    {   /* 0052ef6c CALL 0x7190f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ef71u);
        recomp_call(c, 0x7190f0u);
    }
    c->eip = 0x52ef6cu; recomp_jump(c, 0x52ef71u); return;
}
__attribute__((noinline)) void fn_0052ef71(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 0052ef71 MOV EDX,dword ptr [EBP + 0x14] */
    {   /* 0052ef74 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ef75 MOV ECX,EDI */
    {   /* 0052ef77 CALL 0x52ead0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ef7cu);
        recomp_call(c, 0x52ead0u);
    }
    c->eip = 0x52ef77u; recomp_jump(c, 0x52ef7cu); return;
}
__attribute__((noinline)) void fn_0052ef7c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0052ef7c MOV ECX,EDI */
    {   /* 0052ef7e CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ef83u);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x52ef7eu; recomp_jump(c, 0x52ef83u); return;
}
__attribute__((noinline)) void fn_0052ef83(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052ef83 MOV ESI,EAX */
    {   /* 0052ef85 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52ef87u; recomp_jump(c, 0x52efd2u); return; }  /* 0052ef87 JE 0x52efd2 */
    c->eip = 0x52ef87u; recomp_jump(c, 0x52ef89u); return;
}
__attribute__((noinline)) void fn_0052ef89(X86 *RECOMP_CTX c) {
    {   /* 0052ef89 PUSH 0xb497ac */
        uint32_t v_ = 0xb497acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052ef8e MOV ECX,ESI */
    {   /* 0052ef90 CALL 0x6f2120 */
        c->r[4] -= 4; wr32(c->r[4], 0x52ef95u);
        recomp_call(c, 0x6f2120u);
    }
    c->eip = 0x52ef90u; recomp_jump(c, 0x52ef95u); return;
}
__attribute__((noinline)) void fn_0052ef95(X86 *RECOMP_CTX c) {
    {   /* 0052ef95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ef97u; recomp_jump(c, 0x52efc6u); return; }  /* 0052ef97 JNE 0x52efc6 */
    c->eip = 0x52ef97u; recomp_jump(c, 0x52ef99u); return;
}
__attribute__((noinline)) void fn_0052ef99(X86 *RECOMP_CTX c) {
    {   /* 0052ef99 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ef9b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52efa0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x52ef9bu; recomp_jump(c, 0x52efa0u); return;
}
__attribute__((noinline)) void fn_0052efa0(X86 *RECOMP_CTX c) {
    {   /* 0052efa0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0052efa3 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0052efa7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1acu), (uint8_t)(0x3u));  /* 0052efa9 MOV byte ptr [ESP + 0x1ac],0x3 */
    if (c->eflags_zf) { c->eip = 0x52efb1u; recomp_jump(c, 0x52efbcu); return; }  /* 0052efb1 JE 0x52efbc */
    c->eip = 0x52efb1u; recomp_jump(c, 0x52efb3u); return;
}
__attribute__((noinline)) void fn_0052efb3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052efb3 MOV ECX,EAX */
    {   /* 0052efb5 CALL 0x7522d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52efbau);
        recomp_call(c, 0x7522d0u);
    }
    c->eip = 0x52efb5u; recomp_jump(c, 0x52efbau); return;
}
__attribute__((noinline)) void fn_0052efba(X86 *RECOMP_CTX c) {
    c->eip = 0x52efbau; recomp_jump(c, 0x52efbeu); return;  /* 0052efba JMP 0x52efbe */
}
__attribute__((noinline)) void fn_0052efbc(X86 *RECOMP_CTX c) {
    {   /* 0052efbc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52efbcu; recomp_jump(c, 0x52efbeu); return;
}
__attribute__((noinline)) void fn_0052efbe(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1acu), (uint8_t)(0x1u));  /* 0052efbe MOV byte ptr [ESP + 0x1ac],0x1 */
    c->eip = 0x52efbeu; recomp_jump(c, 0x52efc6u); return;
}
__attribute__((noinline)) void fn_0052efc6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0052efc6 MOV EDX,dword ptr [EAX] */
    {   /* 0052efc8 OR byte ptr [EAX + 0x8],0x8 */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052efcc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0052efcd MOV ECX,EAX */
    {   /* 0052efcf CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x52efd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52efcfu; recomp_jump(c, 0x52efd2u); return;
}
__attribute__((noinline)) void fn_0052efd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xd4u));  /* 0052efd2 MOV EAX,dword ptr [ESP + 0xd4] */
    {   /* 0052efd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1acu), (uint32_t)(0xffffffffu));  /* 0052efdb MOV dword ptr [ESP + 0x1ac],0xffffffff */
    if (c->eflags_sf) { c->eip = 0x52efe6u; recomp_jump(c, 0x52f020u); return; }  /* 0052efe6 JS 0x52f020 */
    c->eip = 0x52efe6u; recomp_jump(c, 0x52efe8u); return;
}
__attribute__((noinline)) void fn_0052efe8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0052efe8 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0052efee MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0052eff5 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0052eff8 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0052effe TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52f000u; recomp_jump(c, 0x52f008u); return; }  /* 0052f000 JNE 0x52f008 */
    c->eip = 0x52f000u; recomp_jump(c, 0x52f002u); return;
}
__attribute__((noinline)) void fn_0052f002(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0052f002 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x52f002u; recomp_jump(c, 0x52f008u); return;
}
__attribute__((noinline)) void fn_0052f008(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xccu));  /* 0052f008 MOV EDX,dword ptr [ESP + 0xcc] */
    {   /* 0052f00f AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052f014 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0052f016 SHL EAX,0x3 */
    {   /* 0052f019 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f01a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f01b CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x52f020u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x52f01bu; recomp_jump(c, 0x52f020u); return;
}
__attribute__((noinline)) void fn_0052f020(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1a4u));  /* 0052f020 MOV ECX,dword ptr [ESP + 0x1a4] */
    {   /* 0052f027 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052f028 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052f02f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0052f030 MOV ESP,EBP */
    {   /* 0052f032 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0052f033 RET 0x10 */
}
__attribute__((noinline)) void fn_0052f040(X86 *RECOMP_CTX c) {
    {   /* 0052f040 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f042 PUSH 0x97de08 */
        uint32_t v_ = 0x97de08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052f047 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052f04d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052f04e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052f055 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f056 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f057 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0052f058 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[6] = c->r[1];  /* 0052f05c MOV ESI,ECX */
    {   /* 0052f05e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0052f05f MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0052f063 CALL 0x710760 */
        c->r[4] -= 4; wr32(c->r[4], 0x52f068u);
        recomp_call(c, 0x710760u);
    }
    c->eip = 0x52f063u; recomp_jump(c, 0x52f068u); return;
}
__attribute__((noinline)) void fn_0052f068(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0052f068 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052f06c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0052f070 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0052f074 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f075 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f076 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f077 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052f078 MOV ECX,ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0052f07a MOV dword ptr [ESP + 0x24],0x0 */
    wr32(c->r[6], (uint32_t)(0xa1271cu));  /* 0052f082 MOV dword ptr [ESI],0xa1271c */
    {   /* 0052f088 CALL 0x52ed30 */
        c->r[4] -= 4; wr32(c->r[4], 0x52f08du);
        recomp_call(c, 0x52ed30u);
    }
    c->eip = 0x52f088u; recomp_jump(c, 0x52f08du); return;
}
__attribute__((noinline)) void fn_0052f08d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0052f08d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0052f091 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0052f092 MOV EAX,ESI */
    {   /* 0052f094 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052f095 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052f09c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0052f09f RET 0x10 */
}
__attribute__((noinline)) void fn_0052f0b0(X86 *RECOMP_CTX c) {
    {   /* 0052f0b0 SUB ESP,0x8 */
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
    c->r[2] = rd32(0xadc704u);  /* 0052f0b3 MOV EDX,dword ptr [0xadc704] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0052f0b9 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0052f0bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0052f0be LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0052f0c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f0c3 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f0c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f0c9 MOV dword ptr [ESP + 0x10],0x3f800000 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f0d1 MOV dword ptr [ESP + 0x14],0x3f800000 */
    {   /* 0052f0d9 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f0deu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f0d9u; recomp_jump(c, 0x52f0deu); return;
}
__attribute__((noinline)) void fn_0052f0de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052f0de MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052f0e2 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0052f0e6 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0052f0ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fc8u, (uint32_t)(c->r[0]));  /* 0052f0eb MOV dword ptr [0xad0fc8],EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0052f0f0 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0052f0f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fccu, (uint32_t)(c->r[1]));  /* 0052f0f5 MOV dword ptr [0xad0fcc],ECX */
    c->r[1] = rd32(0xadc694u);  /* 0052f0fb MOV ECX,dword ptr [0xadc694] */
    {   /* 0052f101 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f106 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f107 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f10f MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f117 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f11cu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f117u; recomp_jump(c, 0x52f11cu); return;
}
__attribute__((noinline)) void fn_0052f11c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0052f11c MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0052f120 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x20u);  /* 0052f124 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0052f128 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fd0u, (uint32_t)(c->r[2]));  /* 0052f129 MOV dword ptr [0xad0fd0],EDX */
    c->r[2] = (c->r[4] + 0x28u);  /* 0052f12f LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0052f133 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fd4u, (uint32_t)(c->r[0]));  /* 0052f134 MOV dword ptr [0xad0fd4],EAX */
    c->r[0] = rd32(0xadc5bcu);  /* 0052f139 MOV EAX,dword ptr [0xadc5bc] */
    {   /* 0052f13e PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f143 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f144 MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f14c MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f154 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f159u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f154u; recomp_jump(c, 0x52f159u); return;
}
__attribute__((noinline)) void fn_0052f159(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0052f159 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0052f15d MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0052f161 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0052f165 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fd8u, (uint32_t)(c->r[1]));  /* 0052f166 MOV dword ptr [0xad0fd8],ECX */
    c->r[1] = (c->r[4] + 0x38u);  /* 0052f16c LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0052f170 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fdcu, (uint32_t)(c->r[2]));  /* 0052f171 MOV dword ptr [0xad0fdc],EDX */
    c->r[2] = rd32(0xadc654u);  /* 0052f177 MOV EDX,dword ptr [0xadc654] */
    {   /* 0052f17d PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f182 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052f183 MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052f18b MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052f193 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f198u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f193u; recomp_jump(c, 0x52f198u); return;
}
__attribute__((noinline)) void fn_0052f198(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0052f198 MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0052f19c MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0052f1a0 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[2] = c->r[4];  /* 0052f1a3 LEA EDX,dword ptr [ESP] */
    {   /* 0052f1a6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fe0u, (uint32_t)(c->r[0]));  /* 0052f1a7 MOV dword ptr [0xad0fe0],EAX */
    c->r[0] = (c->r[4] + 0x8u);  /* 0052f1ac LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0052f1b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fe4u, (uint32_t)(c->r[1]));  /* 0052f1b1 MOV dword ptr [0xad0fe4],ECX */
    c->r[1] = rd32(0xadc5ecu);  /* 0052f1b7 MOV ECX,dword ptr [0xadc5ec] */
    {   /* 0052f1bd PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f1c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f1c3 MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f1cb MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f1d3 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f1d8u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f1d3u; recomp_jump(c, 0x52f1d8u); return;
}
__attribute__((noinline)) void fn_0052f1d8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052f1d8 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052f1dc MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0052f1e0 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0052f1e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fe8u, (uint32_t)(c->r[2]));  /* 0052f1e5 MOV dword ptr [0xad0fe8],EDX */
    c->r[2] = (c->r[4] + 0x18u);  /* 0052f1eb LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0052f1ef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0fecu, (uint32_t)(c->r[0]));  /* 0052f1f0 MOV dword ptr [0xad0fec],EAX */
    c->r[0] = rd32(0xadc6e4u);  /* 0052f1f5 MOV EAX,dword ptr [0xadc6e4] */
    {   /* 0052f1fa PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f1ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f200 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f208 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f210 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f215u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f210u; recomp_jump(c, 0x52f215u); return;
}
__attribute__((noinline)) void fn_0052f215(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0052f215 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0052f219 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0052f21d LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0052f221 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0ff0u, (uint32_t)(c->r[1]));  /* 0052f222 MOV dword ptr [0xad0ff0],ECX */
    c->r[1] = (c->r[4] + 0x28u);  /* 0052f228 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0052f22c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0ff4u, (uint32_t)(c->r[2]));  /* 0052f22d MOV dword ptr [0xad0ff4],EDX */
    c->r[2] = rd32(0xadc684u);  /* 0052f233 MOV EDX,dword ptr [0xadc684] */
    {   /* 0052f239 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f23e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f23f MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f247 MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f24f CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f254u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f24fu; recomp_jump(c, 0x52f254u); return;
}
__attribute__((noinline)) void fn_0052f254(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0052f254 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0052f258 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = (c->r[4] + 0x30u);  /* 0052f25c LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0052f260 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0ff8u, (uint32_t)(c->r[0]));  /* 0052f261 MOV dword ptr [0xad0ff8],EAX */
    c->r[0] = (c->r[4] + 0x38u);  /* 0052f266 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0052f26a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0ffcu, (uint32_t)(c->r[1]));  /* 0052f26b MOV dword ptr [0xad0ffc],ECX */
    c->r[1] = rd32(0xadc6ecu);  /* 0052f271 MOV ECX,dword ptr [0xadc6ec] */
    {   /* 0052f277 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f27c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052f27d MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052f285 MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052f28d CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f292u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f28du; recomp_jump(c, 0x52f292u); return;
}
__attribute__((noinline)) void fn_0052f292(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0052f292 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0052f296 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0052f29a ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[1] = c->r[4];  /* 0052f29d LEA ECX,dword ptr [ESP] */
    {   /* 0052f2a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1018u, (uint32_t)(c->r[2]));  /* 0052f2a1 MOV dword ptr [0xad1018],EDX */
    c->r[2] = (c->r[4] + 0x8u);  /* 0052f2a7 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0052f2ab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad101cu, (uint32_t)(c->r[0]));  /* 0052f2ac MOV dword ptr [0xad101c],EAX */
    c->r[0] = rd32(0xadc6b4u);  /* 0052f2b1 MOV EAX,dword ptr [0xadc6b4] */
    {   /* 0052f2b6 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f2bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f2bc MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f2c4 MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f2cc CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f2d1u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f2ccu; recomp_jump(c, 0x52f2d1u); return;
}
__attribute__((noinline)) void fn_0052f2d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052f2d1 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0052f2d5 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0052f2d9 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0052f2dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1020u, (uint32_t)(c->r[1]));  /* 0052f2de MOV dword ptr [0xad1020],ECX */
    c->r[1] = (c->r[4] + 0x18u);  /* 0052f2e4 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0052f2e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1024u, (uint32_t)(c->r[2]));  /* 0052f2e9 MOV dword ptr [0xad1024],EDX */
    c->r[2] = rd32(0xadc6bcu);  /* 0052f2ef MOV EDX,dword ptr [0xadc6bc] */
    {   /* 0052f2f5 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f2fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f2fb MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f303 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f30b CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f310u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f30bu; recomp_jump(c, 0x52f310u); return;
}
__attribute__((noinline)) void fn_0052f310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052f310 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052f314 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(0xadc584u);  /* 0052f318 MOV EDX,dword ptr [0xadc584] */
    wr32(0xad1028u, (uint32_t)(c->r[0]));  /* 0052f31e MOV dword ptr [0xad1028],EAX */
    c->r[0] = rd32(0xadc72cu);  /* 0052f323 MOV EAX,dword ptr [0xadc72c] */
    {   /* 0052f328 ADD ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    wr32(0xad102cu, (uint32_t)(c->r[1]));  /* 0052f32b MOV dword ptr [0xad102c],ECX */
    wr32(0xad0fb4u, (uint32_t)(c->r[2]));  /* 0052f331 MOV dword ptr [0xad0fb4],EDX */
    wr32(0xad0fb0u, (uint32_t)(c->r[0]));  /* 0052f337 MOV dword ptr [0xad0fb0],EAX */
    {   /* 0052f33c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0052f33e MOV EDI,EDI */
    c->eip = 0x52f33eu; recomp_jump(c, 0x52f340u); return;
}
__attribute__((noinline)) void fn_0052f340(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xad11c0u)));  /* 0052f340 FLD float ptr [ECX + 0xad11c0] */
    {   /* 0052f346 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052f34c FNSTSW AX */
    {   /* 0052f34e TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52f351u; recomp_jump(c, 0x52f35fu); return; }  /* 0052f351 JNE 0x52f35f */
    c->eip = 0x52f351u; recomp_jump(c, 0x52f353u); return;
}
__attribute__((noinline)) void fn_0052f353(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadc62cu);  /* 0052f353 MOV EDX,dword ptr [0xadc62c] */
    wr32((c->r[1] + 0xad11c0u), (uint32_t)(c->r[2]));  /* 0052f359 MOV dword ptr [ECX + 0xad11c0],EDX */
    c->eip = 0x52f359u; recomp_jump(c, 0x52f35fu); return;
}
__attribute__((noinline)) void fn_0052f35f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xad1240u)));  /* 0052f35f FLD float ptr [ECX + 0xad1240] */
    {   /* 0052f365 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0052f36b FNSTSW AX */
    {   /* 0052f36d TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52f370u; recomp_jump(c, 0x52f37du); return; }  /* 0052f370 JNE 0x52f37d */
    c->eip = 0x52f370u; recomp_jump(c, 0x52f372u); return;
}
__attribute__((noinline)) void fn_0052f372(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadc60cu);  /* 0052f372 MOV EAX,dword ptr [0xadc60c] */
    wr32((c->r[1] + 0xad1240u), (uint32_t)(c->r[0]));  /* 0052f377 MOV dword ptr [ECX + 0xad1240],EAX */
    c->eip = 0x52f377u; recomp_jump(c, 0x52f37du); return;
}
__attribute__((noinline)) void fn_0052f37d(X86 *RECOMP_CTX c) {
    {   /* 0052f37d ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 0052f380 CMP ECX,0x80 */
        uint32_t a_ = c->r[1], b_ = 0x80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x52f386u; recomp_jump(c, 0x52f340u); return; }  /* 0052f386 JB 0x52f340 */
    c->eip = 0x52f386u; recomp_jump(c, 0x52f388u); return;
}
__attribute__((noinline)) void fn_0052f388(X86 *RECOMP_CTX c) {
    {   /* 0052f388 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052f38b RET */
}
__attribute__((noinline)) void fn_0052f390(X86 *RECOMP_CTX c) {
    {   /* 0052f390 SUB ESP,0x8 */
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
    c->r[2] = rd32(0xadc5fcu);  /* 0052f393 MOV EDX,dword ptr [0xadc5fc] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0052f399 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0052f39d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0052f39e LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0052f3a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f3a3 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f3a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f3a9 MOV dword ptr [ESP + 0x10],0x3f800000 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f3b1 MOV dword ptr [ESP + 0x14],0x3f800000 */
    {   /* 0052f3b9 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f3beu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f3b9u; recomp_jump(c, 0x52f3beu); return;
}
__attribute__((noinline)) void fn_0052f3be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052f3be MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052f3c2 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0052f3c6 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0052f3ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10c8u, (uint32_t)(c->r[0]));  /* 0052f3cb MOV dword ptr [0xad10c8],EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0052f3d0 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0052f3d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10ccu, (uint32_t)(c->r[1]));  /* 0052f3d5 MOV dword ptr [0xad10cc],ECX */
    c->r[1] = rd32(0xadc70cu);  /* 0052f3db MOV ECX,dword ptr [0xadc70c] */
    {   /* 0052f3e1 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f3e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f3e7 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f3ef MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f3f7 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f3fcu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f3f7u; recomp_jump(c, 0x52f3fcu); return;
}
__attribute__((noinline)) void fn_0052f3fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0052f3fc MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0052f400 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x20u);  /* 0052f404 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0052f408 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10d0u, (uint32_t)(c->r[2]));  /* 0052f409 MOV dword ptr [0xad10d0],EDX */
    c->r[2] = (c->r[4] + 0x28u);  /* 0052f40f LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0052f413 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10d4u, (uint32_t)(c->r[0]));  /* 0052f414 MOV dword ptr [0xad10d4],EAX */
    c->r[0] = rd32(0xadc5ccu);  /* 0052f419 MOV EAX,dword ptr [0xadc5cc] */
    {   /* 0052f41e PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f423 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f424 MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f42c MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f434 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f439u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f434u; recomp_jump(c, 0x52f439u); return;
}
__attribute__((noinline)) void fn_0052f439(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0052f439 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0052f43d MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0052f441 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0052f445 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10d8u, (uint32_t)(c->r[1]));  /* 0052f446 MOV dword ptr [0xad10d8],ECX */
    c->r[1] = (c->r[4] + 0x38u);  /* 0052f44c LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0052f450 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10dcu, (uint32_t)(c->r[2]));  /* 0052f451 MOV dword ptr [0xad10dc],EDX */
    c->r[2] = rd32(0xadc6dcu);  /* 0052f457 MOV EDX,dword ptr [0xadc6dc] */
    {   /* 0052f45d PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f462 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052f463 MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052f46b MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052f473 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f478u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f473u; recomp_jump(c, 0x52f478u); return;
}
__attribute__((noinline)) void fn_0052f478(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0052f478 MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0052f47c MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0052f480 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[2] = c->r[4];  /* 0052f483 LEA EDX,dword ptr [ESP] */
    {   /* 0052f486 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10e0u, (uint32_t)(c->r[0]));  /* 0052f487 MOV dword ptr [0xad10e0],EAX */
    c->r[0] = (c->r[4] + 0x8u);  /* 0052f48c LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0052f490 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10e4u, (uint32_t)(c->r[1]));  /* 0052f491 MOV dword ptr [0xad10e4],ECX */
    c->r[1] = rd32(0xadc604u);  /* 0052f497 MOV ECX,dword ptr [0xadc604] */
    {   /* 0052f49d PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f4a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f4a3 MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f4ab MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f4b3 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f4b8u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f4b3u; recomp_jump(c, 0x52f4b8u); return;
}
__attribute__((noinline)) void fn_0052f4b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052f4b8 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052f4bc MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0052f4c0 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0052f4c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10e8u, (uint32_t)(c->r[2]));  /* 0052f4c5 MOV dword ptr [0xad10e8],EDX */
    c->r[2] = (c->r[4] + 0x18u);  /* 0052f4cb LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0052f4cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10ecu, (uint32_t)(c->r[0]));  /* 0052f4d0 MOV dword ptr [0xad10ec],EAX */
    c->r[0] = rd32(0xadc674u);  /* 0052f4d5 MOV EAX,dword ptr [0xadc674] */
    {   /* 0052f4da PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f4df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f4e0 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f4e8 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f4f0 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f4f5u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f4f0u; recomp_jump(c, 0x52f4f5u); return;
}
__attribute__((noinline)) void fn_0052f4f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0052f4f5 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0052f4f9 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0052f4fd LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0052f501 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10f0u, (uint32_t)(c->r[1]));  /* 0052f502 MOV dword ptr [0xad10f0],ECX */
    c->r[1] = (c->r[4] + 0x28u);  /* 0052f508 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0052f50c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad10f4u, (uint32_t)(c->r[2]));  /* 0052f50d MOV dword ptr [0xad10f4],EDX */
    c->r[2] = rd32(0xadc724u);  /* 0052f513 MOV EDX,dword ptr [0xadc724] */
    {   /* 0052f519 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f51e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f51f MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f527 MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f52f CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f534u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f52fu; recomp_jump(c, 0x52f534u); return;
}
__attribute__((noinline)) void fn_0052f534(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0052f534 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0052f538 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = (c->r[4] + 0x30u);  /* 0052f53c LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0052f540 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1100u, (uint32_t)(c->r[0]));  /* 0052f541 MOV dword ptr [0xad1100],EAX */
    c->r[0] = (c->r[4] + 0x38u);  /* 0052f546 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0052f54a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1104u, (uint32_t)(c->r[1]));  /* 0052f54b MOV dword ptr [0xad1104],ECX */
    c->r[1] = rd32(0xadc5acu);  /* 0052f551 MOV ECX,dword ptr [0xadc5ac] */
    {   /* 0052f557 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f55c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052f55d MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052f565 MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052f56d CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f572u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f56du; recomp_jump(c, 0x52f572u); return;
}
__attribute__((noinline)) void fn_0052f572(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0052f572 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0052f576 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0052f57a ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[1] = c->r[4];  /* 0052f57d LEA ECX,dword ptr [ESP] */
    {   /* 0052f580 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1108u, (uint32_t)(c->r[2]));  /* 0052f581 MOV dword ptr [0xad1108],EDX */
    c->r[2] = (c->r[4] + 0x8u);  /* 0052f587 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0052f58b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad110cu, (uint32_t)(c->r[0]));  /* 0052f58c MOV dword ptr [0xad110c],EAX */
    c->r[0] = rd32(0xadc5d4u);  /* 0052f591 MOV EAX,dword ptr [0xadc5d4] */
    {   /* 0052f596 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f59b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f59c MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f5a4 MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f5ac CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f5b1u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f5acu; recomp_jump(c, 0x52f5b1u); return;
}
__attribute__((noinline)) void fn_0052f5b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052f5b1 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0052f5b5 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0052f5b9 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0052f5bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1118u, (uint32_t)(c->r[1]));  /* 0052f5be MOV dword ptr [0xad1118],ECX */
    c->r[1] = (c->r[4] + 0x18u);  /* 0052f5c4 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0052f5c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad111cu, (uint32_t)(c->r[2]));  /* 0052f5c9 MOV dword ptr [0xad111c],EDX */
    c->r[2] = rd32(0xadc624u);  /* 0052f5cf MOV EDX,dword ptr [0xadc624] */
    {   /* 0052f5d5 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f5da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f5db MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f5e3 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f5eb CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f5f0u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f5ebu; recomp_jump(c, 0x52f5f0u); return;
}
__attribute__((noinline)) void fn_0052f5f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052f5f0 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052f5f4 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[4] + 0x20u);  /* 0052f5f8 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0052f5fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1120u, (uint32_t)(c->r[0]));  /* 0052f5fd MOV dword ptr [0xad1120],EAX */
    c->r[0] = (c->r[4] + 0x28u);  /* 0052f602 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0052f606 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad1124u, (uint32_t)(c->r[1]));  /* 0052f607 MOV dword ptr [0xad1124],ECX */
    c->r[1] = rd32(0xadc5c4u);  /* 0052f60d MOV ECX,dword ptr [0xadc5c4] */
    {   /* 0052f613 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f618 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f619 MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f621 MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f629 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f62eu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f629u; recomp_jump(c, 0x52f62eu); return;
}
__attribute__((noinline)) void fn_0052f62e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0052f62e MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0052f632 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[4] + 0x30u);  /* 0052f636 LEA ECX,dword ptr [ESP + 0x30] */
    wr32(0xad1130u, (uint32_t)(c->r[2]));  /* 0052f63a MOV dword ptr [0xad1130],EDX */
    {   /* 0052f640 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 0052f641 LEA EDX,dword ptr [ESP + 0x38] */
    wr32(0xad1134u, (uint32_t)(c->r[0]));  /* 0052f645 MOV dword ptr [0xad1134],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 0052f64a MOV dword ptr [ESP + 0x38],0x3f800000 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f652 MOV dword ptr [ESP + 0x34],0x3f800000 */
    {   /* 0052f65a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadc68cu);  /* 0052f65b MOV EAX,dword ptr [0xadc68c] */
    {   /* 0052f660 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f665 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f666 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f66bu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f666u; recomp_jump(c, 0x52f66bu); return;
}
__attribute__((noinline)) void fn_0052f66b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0052f66b MOV ECX,dword ptr [ESP + 0x44] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0052f66f MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0052f673 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    wr32(0xad1138u, (uint32_t)(c->r[1]));  /* 0052f676 MOV dword ptr [0xad1138],ECX */
    wr32(0xad113cu, (uint32_t)(c->r[2]));  /* 0052f67c MOV dword ptr [0xad113c],EDX */
    {   /* 0052f682 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052f685 RET */
}
__attribute__((noinline)) void fn_0052f690(X86 *RECOMP_CTX c) {
    {   /* 0052f690 SUB ESP,0x8 */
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
    c->r[2] = rd32(0xadc5f4u);  /* 0052f693 MOV EDX,dword ptr [0xadc5f4] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0052f699 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0052f69d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0052f69e LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0052f6a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f6a3 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f6a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f6a9 MOV dword ptr [ESP + 0x10],0x3f800000 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f6b1 MOV dword ptr [ESP + 0x14],0x3f800000 */
    {   /* 0052f6b9 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f6beu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f6b9u; recomp_jump(c, 0x52f6beu); return;
}
__attribute__((noinline)) void fn_0052f6be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052f6be MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052f6c2 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0052f6c6 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0052f6ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a10u, (uint32_t)(c->r[0]));  /* 0052f6cb MOV dword ptr [0xad0a10],EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0052f6d0 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0052f6d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a14u, (uint32_t)(c->r[1]));  /* 0052f6d5 MOV dword ptr [0xad0a14],ECX */
    c->r[1] = rd32(0xadc564u);  /* 0052f6db MOV ECX,dword ptr [0xadc564] */
    {   /* 0052f6e1 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f6e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f6e7 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f6ef MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f6f7 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f6fcu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f6f7u; recomp_jump(c, 0x52f6fcu); return;
}
__attribute__((noinline)) void fn_0052f6fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0052f6fc MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0052f700 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x20u);  /* 0052f704 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0052f708 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a18u, (uint32_t)(c->r[2]));  /* 0052f709 MOV dword ptr [0xad0a18],EDX */
    c->r[2] = (c->r[4] + 0x28u);  /* 0052f70f LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0052f713 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a1cu, (uint32_t)(c->r[0]));  /* 0052f714 MOV dword ptr [0xad0a1c],EAX */
    c->r[0] = rd32(0xadc65cu);  /* 0052f719 MOV EAX,dword ptr [0xadc65c] */
    {   /* 0052f71e PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f723 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f724 MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f72c MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f734 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f739u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f734u; recomp_jump(c, 0x52f739u); return;
}
__attribute__((noinline)) void fn_0052f739(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0052f739 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0052f73d MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0052f741 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0052f745 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a20u, (uint32_t)(c->r[1]));  /* 0052f746 MOV dword ptr [0xad0a20],ECX */
    c->r[1] = (c->r[4] + 0x38u);  /* 0052f74c LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0052f750 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a24u, (uint32_t)(c->r[2]));  /* 0052f751 MOV dword ptr [0xad0a24],EDX */
    c->r[2] = rd32(0xadc714u);  /* 0052f757 MOV EDX,dword ptr [0xadc714] */
    {   /* 0052f75d PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f762 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052f763 MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052f76b MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052f773 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f778u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f773u; recomp_jump(c, 0x52f778u); return;
}
__attribute__((noinline)) void fn_0052f778(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0052f778 MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0052f77c MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0052f780 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[2] = c->r[4];  /* 0052f783 LEA EDX,dword ptr [ESP] */
    {   /* 0052f786 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a28u, (uint32_t)(c->r[0]));  /* 0052f787 MOV dword ptr [0xad0a28],EAX */
    c->r[0] = (c->r[4] + 0x8u);  /* 0052f78c LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0052f790 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a2cu, (uint32_t)(c->r[1]));  /* 0052f791 MOV dword ptr [0xad0a2c],ECX */
    c->r[1] = rd32(0xadc644u);  /* 0052f797 MOV ECX,dword ptr [0xadc644] */
    {   /* 0052f79d PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f7a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f7a3 MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f7ab MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f7b3 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f7b8u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f7b3u; recomp_jump(c, 0x52f7b8u); return;
}
__attribute__((noinline)) void fn_0052f7b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052f7b8 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052f7bc MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0052f7c0 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0052f7c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a30u, (uint32_t)(c->r[2]));  /* 0052f7c5 MOV dword ptr [0xad0a30],EDX */
    c->r[2] = (c->r[4] + 0x18u);  /* 0052f7cb LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0052f7cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a34u, (uint32_t)(c->r[0]));  /* 0052f7d0 MOV dword ptr [0xad0a34],EAX */
    c->r[0] = rd32(0xadc6d4u);  /* 0052f7d5 MOV EAX,dword ptr [0xadc6d4] */
    {   /* 0052f7da PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f7df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f7e0 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f7e8 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f7f0 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f7f5u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f7f0u; recomp_jump(c, 0x52f7f5u); return;
}
__attribute__((noinline)) void fn_0052f7f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0052f7f5 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0052f7f9 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0052f7fd LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0052f801 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a38u, (uint32_t)(c->r[1]));  /* 0052f802 MOV dword ptr [0xad0a38],ECX */
    c->r[1] = (c->r[4] + 0x28u);  /* 0052f808 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0052f80c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a3cu, (uint32_t)(c->r[2]));  /* 0052f80d MOV dword ptr [0xad0a3c],EDX */
    c->r[2] = rd32(0xadc5a4u);  /* 0052f813 MOV EDX,dword ptr [0xadc5a4] */
    {   /* 0052f819 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f81e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f81f MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f827 MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f82f CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f834u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f82fu; recomp_jump(c, 0x52f834u); return;
}
__attribute__((noinline)) void fn_0052f834(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0052f834 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0052f838 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = (c->r[4] + 0x30u);  /* 0052f83c LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0052f840 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a40u, (uint32_t)(c->r[0]));  /* 0052f841 MOV dword ptr [0xad0a40],EAX */
    c->r[0] = (c->r[4] + 0x38u);  /* 0052f846 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0052f84a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a44u, (uint32_t)(c->r[1]));  /* 0052f84b MOV dword ptr [0xad0a44],ECX */
    c->r[1] = rd32(0xadc734u);  /* 0052f851 MOV ECX,dword ptr [0xadc734] */
    {   /* 0052f857 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f85c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052f85d MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052f865 MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052f86d CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f872u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f86du; recomp_jump(c, 0x52f872u); return;
}
__attribute__((noinline)) void fn_0052f872(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0052f872 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0052f876 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0052f87a ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[1] = c->r[4];  /* 0052f87d LEA ECX,dword ptr [ESP] */
    {   /* 0052f880 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a48u, (uint32_t)(c->r[2]));  /* 0052f881 MOV dword ptr [0xad0a48],EDX */
    c->r[2] = (c->r[4] + 0x8u);  /* 0052f887 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0052f88b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a4cu, (uint32_t)(c->r[0]));  /* 0052f88c MOV dword ptr [0xad0a4c],EAX */
    c->r[0] = rd32(0xadc63cu);  /* 0052f891 MOV EAX,dword ptr [0xadc63c] */
    {   /* 0052f896 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f89b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f89c MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f8a4 MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f8ac CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f8b1u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f8acu; recomp_jump(c, 0x52f8b1u); return;
}
__attribute__((noinline)) void fn_0052f8b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052f8b1 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0052f8b5 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0052f8b9 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0052f8bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a50u, (uint32_t)(c->r[1]));  /* 0052f8be MOV dword ptr [0xad0a50],ECX */
    c->r[1] = (c->r[4] + 0x18u);  /* 0052f8c4 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0052f8c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a54u, (uint32_t)(c->r[2]));  /* 0052f8c9 MOV dword ptr [0xad0a54],EDX */
    c->r[2] = rd32(0xadc61cu);  /* 0052f8cf MOV EDX,dword ptr [0xadc61c] */
    {   /* 0052f8d5 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f8da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f8db MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f8e3 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f8eb CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f8f0u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f8ebu; recomp_jump(c, 0x52f8f0u); return;
}
__attribute__((noinline)) void fn_0052f8f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052f8f0 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052f8f4 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[4] + 0x20u);  /* 0052f8f8 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0052f8fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a58u, (uint32_t)(c->r[0]));  /* 0052f8fd MOV dword ptr [0xad0a58],EAX */
    c->r[0] = (c->r[4] + 0x28u);  /* 0052f902 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0052f906 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a5cu, (uint32_t)(c->r[1]));  /* 0052f907 MOV dword ptr [0xad0a5c],ECX */
    c->r[1] = rd32(0xadc5dcu);  /* 0052f90d MOV ECX,dword ptr [0xadc5dc] */
    {   /* 0052f913 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f918 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f919 MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052f921 MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052f929 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f92eu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f929u; recomp_jump(c, 0x52f92eu); return;
}
__attribute__((noinline)) void fn_0052f92e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0052f92e MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0052f932 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[4] + 0x30u);  /* 0052f936 LEA ECX,dword ptr [ESP + 0x30] */
    wr32(0xad0a60u, (uint32_t)(c->r[2]));  /* 0052f93a MOV dword ptr [0xad0a60],EDX */
    {   /* 0052f940 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 0052f941 LEA EDX,dword ptr [ESP + 0x38] */
    wr32(0xad0a64u, (uint32_t)(c->r[0]));  /* 0052f945 MOV dword ptr [0xad0a64],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 0052f94a MOV dword ptr [ESP + 0x38],0x3f800000 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052f952 MOV dword ptr [ESP + 0x34],0x3f800000 */
    {   /* 0052f95a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadc71cu);  /* 0052f95b MOV EAX,dword ptr [0xadc71c] */
    {   /* 0052f960 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f965 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f966 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f96bu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f966u; recomp_jump(c, 0x52f96bu); return;
}
__attribute__((noinline)) void fn_0052f96b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0052f96b MOV ECX,dword ptr [ESP + 0x44] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0052f96f MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0052f973 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = c->r[4];  /* 0052f976 LEA EAX,dword ptr [ESP] */
    {   /* 0052f979 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a68u, (uint32_t)(c->r[1]));  /* 0052f97a MOV dword ptr [0xad0a68],ECX */
    c->r[1] = (c->r[4] + 0x8u);  /* 0052f980 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0052f984 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a6cu, (uint32_t)(c->r[2]));  /* 0052f985 MOV dword ptr [0xad0a6c],EDX */
    c->r[2] = rd32(0xadc6c4u);  /* 0052f98b MOV EDX,dword ptr [0xadc6c4] */
    {   /* 0052f991 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f996 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052f997 MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052f99f MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052f9a7 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f9acu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f9a7u; recomp_jump(c, 0x52f9acu); return;
}
__attribute__((noinline)) void fn_0052f9ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0052f9ac MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0052f9b0 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0052f9b4 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0052f9b8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a70u, (uint32_t)(c->r[0]));  /* 0052f9b9 MOV dword ptr [0xad0a70],EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0052f9be LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0052f9c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a74u, (uint32_t)(c->r[1]));  /* 0052f9c3 MOV dword ptr [0xad0a74],ECX */
    c->r[1] = rd32(0xadc664u);  /* 0052f9c9 MOV ECX,dword ptr [0xadc664] */
    {   /* 0052f9cf PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052f9d4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052f9d5 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052f9dd MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052f9e5 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52f9eau);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52f9e5u; recomp_jump(c, 0x52f9eau); return;
}
__attribute__((noinline)) void fn_0052f9ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0052f9ea MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0052f9ee MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x20u);  /* 0052f9f2 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0052f9f6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a78u, (uint32_t)(c->r[2]));  /* 0052f9f7 MOV dword ptr [0xad0a78],EDX */
    c->r[2] = (c->r[4] + 0x28u);  /* 0052f9fd LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0052fa01 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a7cu, (uint32_t)(c->r[0]));  /* 0052fa02 MOV dword ptr [0xad0a7c],EAX */
    c->r[0] = rd32(0xadc64cu);  /* 0052fa07 MOV EAX,dword ptr [0xadc64c] */
    {   /* 0052fa0c PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fa11 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052fa12 MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052fa1a MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052fa22 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fa27u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fa22u; recomp_jump(c, 0x52fa27u); return;
}
__attribute__((noinline)) void fn_0052fa27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0052fa27 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0052fa2b MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0052fa2f LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0052fa33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a80u, (uint32_t)(c->r[1]));  /* 0052fa34 MOV dword ptr [0xad0a80],ECX */
    c->r[1] = (c->r[4] + 0x38u);  /* 0052fa3a LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0052fa3e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a84u, (uint32_t)(c->r[2]));  /* 0052fa3f MOV dword ptr [0xad0a84],EDX */
    c->r[2] = rd32(0xadc56cu);  /* 0052fa45 MOV EDX,dword ptr [0xadc56c] */
    {   /* 0052fa4b PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fa50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052fa51 MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052fa59 MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052fa61 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fa66u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fa61u; recomp_jump(c, 0x52fa66u); return;
}
__attribute__((noinline)) void fn_0052fa66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0052fa66 MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0052fa6a MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0052fa6e ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[2] = c->r[4];  /* 0052fa71 LEA EDX,dword ptr [ESP] */
    {   /* 0052fa74 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a88u, (uint32_t)(c->r[0]));  /* 0052fa75 MOV dword ptr [0xad0a88],EAX */
    c->r[0] = (c->r[4] + 0x8u);  /* 0052fa7a LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0052fa7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a8cu, (uint32_t)(c->r[1]));  /* 0052fa7f MOV dword ptr [0xad0a8c],ECX */
    c->r[1] = rd32(0xadc614u);  /* 0052fa85 MOV ECX,dword ptr [0xadc614] */
    {   /* 0052fa8b PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fa90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052fa91 MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052fa99 MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052faa1 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52faa6u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52faa1u; recomp_jump(c, 0x52faa6u); return;
}
__attribute__((noinline)) void fn_0052faa6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052faa6 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0052faaa MOV EAX,dword ptr [ESP + 0x10] */
    wr32(0xad0a90u, (uint32_t)(c->r[2]));  /* 0052faae MOV dword ptr [0xad0a90],EDX */
    wr32(0xad0a94u, (uint32_t)(c->r[0]));  /* 0052fab4 MOV dword ptr [0xad0a94],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052fab9 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->r[0] = rd32(0xadc6ccu);  /* 0052fac1 MOV EAX,dword ptr [0xadc6cc] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0052fac6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0052faca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0052facb LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0052facf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fad0 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fad5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052fad6 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052fade CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fae3u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fadeu; recomp_jump(c, 0x52fae3u); return;
}
__attribute__((noinline)) void fn_0052fae3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0052fae3 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0052fae7 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0052faeb LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0052faef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a98u, (uint32_t)(c->r[1]));  /* 0052faf0 MOV dword ptr [0xad0a98],ECX */
    c->r[1] = (c->r[4] + 0x28u);  /* 0052faf6 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0052fafa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a9cu, (uint32_t)(c->r[2]));  /* 0052fafb MOV dword ptr [0xad0a9c],EDX */
    c->r[2] = rd32(0xadc5e4u);  /* 0052fb01 MOV EDX,dword ptr [0xadc5e4] */
    {   /* 0052fb07 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fb0c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0052fb0d MOV dword ptr [ESP + 0x34],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0052fb15 MOV dword ptr [ESP + 0x30],0x3f800000 */
    {   /* 0052fb1d CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fb22u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fb1du; recomp_jump(c, 0x52fb22u); return;
}
__attribute__((noinline)) void fn_0052fb22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0052fb22 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0052fb26 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = (c->r[4] + 0x30u);  /* 0052fb2a LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0052fb2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0aa0u, (uint32_t)(c->r[0]));  /* 0052fb2f MOV dword ptr [0xad0aa0],EAX */
    c->r[0] = (c->r[4] + 0x38u);  /* 0052fb34 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0052fb38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0aa4u, (uint32_t)(c->r[1]));  /* 0052fb39 MOV dword ptr [0xad0aa4],ECX */
    c->r[1] = rd32(0xadc5b4u);  /* 0052fb3f MOV ECX,dword ptr [0xadc5b4] */
    {   /* 0052fb45 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fb4a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 0052fb4b MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0052fb53 MOV dword ptr [ESP + 0x40],0x3f800000 */
    {   /* 0052fb5b CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fb60u);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fb5bu; recomp_jump(c, 0x52fb60u); return;
}
__attribute__((noinline)) void fn_0052fb60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0052fb60 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0052fb64 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0052fb68 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[1] = c->r[4];  /* 0052fb6b LEA ECX,dword ptr [ESP] */
    {   /* 0052fb6e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0aa8u, (uint32_t)(c->r[2]));  /* 0052fb6f MOV dword ptr [0xad0aa8],EDX */
    c->r[2] = (c->r[4] + 0x8u);  /* 0052fb75 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0052fb79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0aacu, (uint32_t)(c->r[0]));  /* 0052fb7a MOV dword ptr [0xad0aac],EAX */
    c->r[0] = rd32(0xadc634u);  /* 0052fb7f MOV EAX,dword ptr [0xadc634] */
    {   /* 0052fb84 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fb89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0052fb8a MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0052fb92 MOV dword ptr [ESP + 0x10],0x3f800000 */
    {   /* 0052fb9a CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fb9fu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fb9au; recomp_jump(c, 0x52fb9fu); return;
}
__attribute__((noinline)) void fn_0052fb9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052fb9f MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0052fba3 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0052fba7 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0052fbab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0ab0u, (uint32_t)(c->r[1]));  /* 0052fbac MOV dword ptr [0xad0ab0],ECX */
    c->r[1] = (c->r[4] + 0x18u);  /* 0052fbb2 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0052fbb6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0ab4u, (uint32_t)(c->r[2]));  /* 0052fbb7 MOV dword ptr [0xad0ab4],EDX */
    c->r[2] = rd32(0xadc58cu);  /* 0052fbbd MOV EDX,dword ptr [0xadc58c] */
    {   /* 0052fbc3 PUSH 0xa127e8 */
        uint32_t v_ = 0xa127e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fbc8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0052fbc9 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0052fbd1 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 0052fbd9 CALL 0x9638ab */
        c->r[4] -= 4; wr32(c->r[4], 0x52fbdeu);
        recomp_call(c, 0x9638abu);
    }
    c->eip = 0x52fbd9u; recomp_jump(c, 0x52fbdeu); return;
}
__attribute__((noinline)) void fn_0052fbde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052fbde MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052fbe2 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32(0xadc744u);  /* 0052fbe6 MOV EDX,dword ptr [0xadc744] */
    wr32(0xad0ac4u, (uint32_t)(c->r[1]));  /* 0052fbec MOV dword ptr [0xad0ac4],ECX */
    c->r[1] = rd32(0xadc6a4u);  /* 0052fbf2 MOV ECX,dword ptr [0xadc6a4] */
    wr32(0xad0ac0u, (uint32_t)(c->r[0]));  /* 0052fbf8 MOV dword ptr [0xad0ac0],EAX */
    c->r[0] = rd32(0xadc6f4u);  /* 0052fbfd MOV EAX,dword ptr [0xadc6f4] */
    {   /* 0052fc02 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadc6fcu);  /* 0052fc03 MOV ECX,dword ptr [0xadc6fc] */
    wr32(0xad0fb8u, (uint32_t)(c->r[2]));  /* 0052fc09 MOV dword ptr [0xad0fb8],EDX */
    c->r[2] = rd32(0xadc59cu);  /* 0052fc0f MOV EDX,dword ptr [0xadc59c] */
    wr32(0xad0fbcu, (uint32_t)(c->r[0]));  /* 0052fc15 MOV dword ptr [0xad0fbc],EAX */
    c->r[0] = rd32(0xadc69cu);  /* 0052fc1a MOV EAX,dword ptr [0xadc69c] */
    {   /* 0052fc1f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fc20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fc21 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fc22 CALL 0x735260 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fc27u);
        recomp_call(c, 0x735260u);
    }
    c->eip = 0x52fc22u; recomp_jump(c, 0x52fc27u); return;
}
__attribute__((noinline)) void fn_0052fc27(X86 *RECOMP_CTX c) {
    {   /* 0052fc27 ADD ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052fc2a RET */
}
__attribute__((noinline)) void fn_0052fc30(X86 *RECOMP_CTX c) {
    {   /* 0052fc30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fc32 PUSH 0x97de98 */
        uint32_t v_ = 0x97de98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052fc37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052fc3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052fc3e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052fc45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0052fc46 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0052fc4a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052fc4b MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0052fc4d MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0052fc51 MOV dword ptr [ESP + 0x4],ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0052fc55 MOV dword ptr [ESI + 0x4],EAX */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0052fc58 MOV dword ptr [ESI],ECX */
    {   /* 0052fc5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc448u;  /* 0052fc5b MOV ECX,0xadc448 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0052fc60 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0052fc68 CALL 0x404220 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fc6du);
        recomp_call(c, 0x404220u);
    }
    c->eip = 0x52fc68u; recomp_jump(c, 0x52fc6du); return;
}
__attribute__((noinline)) void fn_0052fc6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0052fc6d MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0052fc71 MOV EAX,ESI */
    {   /* 0052fc73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052fc74 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052fc7b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0052fc7e RET 0x8 */
}
__attribute__((noinline)) void fn_0052fcc0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0052fcc0 MOV EAX,ECX */
    {   /* 0052fcc2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x108u), (uint32_t)(c->r[1]));  /* 0052fcc4 MOV dword ptr [EAX + 0x108],ECX */
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0052fcca MOV byte ptr [EAX + 0x4],CL */
    wr32((c->r[0] + 0x10cu), (uint32_t)(c->r[1]));  /* 0052fccd MOV dword ptr [EAX + 0x10c],ECX */
    wr32((c->r[0] + 0x110u), (uint32_t)(c->r[1]));  /* 0052fcd3 MOV dword ptr [EAX + 0x110],ECX */
    wr32(c->r[0], (uint32_t)(0xa127f4u));  /* 0052fcd9 MOV dword ptr [EAX],0xa127f4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052fcdf RET */
}
__attribute__((noinline)) void fn_0052fce0(X86 *RECOMP_CTX c) {
    {   /* 0052fce0 SUB ESP,0x108 */
        uint32_t a_ = c->r[4], b_ = 0x108u;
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
    c->r[0] = rd32(0xad3404u);  /* 0052fce6 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[0]));  /* 0052fceb MOV dword ptr [ESP + 0x104],EAX */
    c->r[0] = rd32(0xabd390u);  /* 0052fcf2 MOV EAX,dword ptr [0xabd390] */
    {   /* 0052fcf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fcf8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fcfa PUSH 0xa12820 */
        uint32_t v_ = 0xa12820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fcff PUSH 0xa12818 */
        uint32_t v_ = 0xa12818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fd04 CALL dword ptr [0x9eb0e4] */
        uint32_t t_ = rd32(0x9eb0e4u);
        c->r[4] -= 4; wr32(c->r[4], 0x52fd0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fd04u; recomp_jump(c, 0x52fd0au); return;
}
__attribute__((noinline)) void fn_0052fd0a(X86 *RECOMP_CTX c) {
    {   /* 0052fd0a CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x52fd0du; recomp_jump(c, 0x52fd5fu); return; }  /* 0052fd0d JB 0x52fd5f */
    c->eip = 0x52fd0du; recomp_jump(c, 0x52fd0fu); return;
}
__attribute__((noinline)) void fn_0052fd0f(X86 *RECOMP_CTX c) {
    {   /* 0052fd0f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52fd0fu; recomp_jump(c, 0x52fd11u); return;
}
__attribute__((noinline)) void fn_0052fd11(X86 *RECOMP_CTX c) {
L_0052fd11: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xae7c28u))) & 0xffu);  /* 0052fd11 MOV CL,byte ptr [EAX + 0xae7c28] */
    wr8((c->r[4] + c->r[0]), (uint8_t)((uint8_t)c->r[1]));  /* 0052fd17 MOV byte ptr [ESP + EAX*0x1],CL */
    {   /* 0052fd1a INC EAX */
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
    {   /* 0052fd1b TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fd11u); }  /* 0052fd1d JNE 0x52fd11 */
    c->eip = 0x52fd1du; recomp_jump(c, 0x52fd1fu); return;
}
__attribute__((noinline)) void fn_0052fd1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabd390u);  /* 0052fd1f MOV EAX,dword ptr [0xabd390] */
    c->r[2] = c->r[0];  /* 0052fd24 MOV EDX,EAX */
    c->eip = 0x52fd24u; recomp_jump(c, 0x52fd26u); return;
}
__attribute__((noinline)) void fn_0052fd26(X86 *RECOMP_CTX c) {
L_0052fd26: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0052fd26 MOV CL,byte ptr [EAX] */
    {   /* 0052fd28 INC EAX */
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
    {   /* 0052fd29 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fd26u); }  /* 0052fd2b JNE 0x52fd26 */
    c->eip = 0x52fd2bu; recomp_jump(c, 0x52fd2du); return;
}
__attribute__((noinline)) void fn_0052fd2d(X86 *RECOMP_CTX c) {
    {   /* 0052fd2d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fd2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x8u);  /* 0052fd2f LEA EDI,dword ptr [ESP + 0x8] */
    {   /* 0052fd33 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 0052fd35 DEC EDI */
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
    c->eip = 0x52fd35u; recomp_jump(c, 0x52fd36u); return;
}
__attribute__((noinline)) void fn_0052fd36(X86 *RECOMP_CTX c) {
L_0052fd36: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0052fd36 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 0052fd39 INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052fd3a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fd36u); }  /* 0052fd3c JNE 0x52fd36 */
    c->eip = 0x52fd3cu; recomp_jump(c, 0x52fd3eu); return;
}
__attribute__((noinline)) void fn_0052fd3e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052fd3e MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0052fd40 SHR ECX,0x2 */
    c->r[6] = c->r[2];  /* 0052fd43 MOV ESI,EDX */
    rep_movsd(c);  /* 0052fd45 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0052fd47 MOV ECX,EAX */
    {   /* 0052fd49 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0052fd4c MOVSB.REP */
    c->r[1] = (c->r[4] + 0x8u);  /* 0052fd4e LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0052fd52 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc448u;  /* 0052fd53 MOV ECX,0xadc448 */
    {   /* 0052fd58 CALL 0x4085d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fd5du);
        recomp_call(c, 0x4085d0u);
    }
    c->eip = 0x52fd58u; recomp_jump(c, 0x52fd5du); return;
}
__attribute__((noinline)) void fn_0052fd5d(X86 *RECOMP_CTX c) {
    {   /* 0052fd5d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052fd5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x52fd5eu; recomp_jump(c, 0x52fd5fu); return;
}
__attribute__((noinline)) void fn_0052fd5f(X86 *RECOMP_CTX c) {
    {   /* 0052fd5f CALL 0x52f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fd64u);
        recomp_call(c, 0x52f0b0u);
    }
    c->eip = 0x52fd5fu; recomp_jump(c, 0x52fd64u); return;
}
__attribute__((noinline)) void fn_0052fd64(X86 *RECOMP_CTX c) {
    {   /* 0052fd64 CALL 0x52f390 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fd69u);
        recomp_call(c, 0x52f390u);
    }
    c->eip = 0x52fd64u; recomp_jump(c, 0x52fd69u); return;
}
__attribute__((noinline)) void fn_0052fd69(X86 *RECOMP_CTX c) {
    {   /* 0052fd69 CALL 0x52f690 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fd6eu);
        recomp_call(c, 0x52f690u);
    }
    c->eip = 0x52fd69u; recomp_jump(c, 0x52fd6eu); return;
}
__attribute__((noinline)) void fn_0052fd6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x104u));  /* 0052fd6e MOV ECX,dword ptr [ESP + 0x104] */
    {   /* 0052fd75 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x52fd7au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x52fd75u; recomp_jump(c, 0x52fd7au); return;
}
__attribute__((noinline)) void fn_0052fd7a(X86 *RECOMP_CTX c) {
    {   /* 0052fd7a ADD ESP,0x108 */
        uint32_t a_ = c->r[4], b_ = 0x108u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052fd80 RET */
}
__attribute__((noinline)) void fn_0052fd90(X86 *RECOMP_CTX c) {
    {   /* 0052fd90 SUB ESP,0x148 */
        uint32_t a_ = c->r[4], b_ = 0x148u;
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
    c->r[0] = rd32(0xad3404u);  /* 0052fd96 MOV EAX,dword ptr [0xad3404] */
    {   /* 0052fd9b PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x148u), (uint32_t)(c->r[0]));  /* 0052fd9d MOV dword ptr [ESP + 0x148],EAX */
    c->r[0] = (c->r[4] + 0x4u);  /* 0052fda4 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0052fda8 PUSH 0x9eb468 */
        uint32_t v_ = 0x9eb468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fdad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fdae CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fdb3u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x52fdaeu; recomp_jump(c, 0x52fdb3u); return;
}
__attribute__((noinline)) void fn_0052fdb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xabd390u);  /* 0052fdb3 MOV ECX,dword ptr [0xabd390] */
    {   /* 0052fdb9 ADD ESP,0xc */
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
    {   /* 0052fdbc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x4u);  /* 0052fdbd LEA EDX,dword ptr [ESP + 0x4] */
    {   /* 0052fdc1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fdc2 PUSH 0xa12820 */
        uint32_t v_ = 0xa12820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fdc7 PUSH 0xa12818 */
        uint32_t v_ = 0xa12818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fdcc CALL dword ptr [0x9eb0ac] */
        uint32_t t_ = rd32(0x9eb0acu);
        c->r[4] -= 4; wr32(c->r[4], 0x52fdd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fdccu; recomp_jump(c, 0x52fdd2u); return;
}
__attribute__((noinline)) void fn_0052fdd2(X86 *RECOMP_CTX c) {
    {   /* 0052fdd2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52fdd2u; recomp_jump(c, 0x52fdd4u); return;
}
__attribute__((noinline)) void fn_0052fdd4(X86 *RECOMP_CTX c) {
L_0052fdd4: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xae7c28u))) & 0xffu);  /* 0052fdd4 MOV CL,byte ptr [EAX + 0xae7c28] */
    wr8((c->r[4] + c->r[0] + 0x40u), (uint8_t)((uint8_t)c->r[1]));  /* 0052fdda MOV byte ptr [ESP + EAX*0x1 + 0x40],CL */
    {   /* 0052fdde INC EAX */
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
    {   /* 0052fddf TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fdd4u); }  /* 0052fde1 JNE 0x52fdd4 */
    c->eip = 0x52fde1u; recomp_jump(c, 0x52fde3u); return;
}
__attribute__((noinline)) void fn_0052fde3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabd390u);  /* 0052fde3 MOV EAX,dword ptr [0xabd390] */
    c->r[2] = c->r[0];  /* 0052fde8 MOV EDX,EAX */
    c->r[3] = c->r[3];  /* 0052fdea LEA EBX,dword ptr [EBX] */
    c->eip = 0x52fdeau; recomp_jump(c, 0x52fdf0u); return;
}
__attribute__((noinline)) void fn_0052fdf0(X86 *RECOMP_CTX c) {
L_0052fdf0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0052fdf0 MOV CL,byte ptr [EAX] */
    {   /* 0052fdf2 INC EAX */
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
    {   /* 0052fdf3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fdf0u); }  /* 0052fdf5 JNE 0x52fdf0 */
    c->eip = 0x52fdf5u; recomp_jump(c, 0x52fdf7u); return;
}
__attribute__((noinline)) void fn_0052fdf7(X86 *RECOMP_CTX c) {
    {   /* 0052fdf7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fdf8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x48u);  /* 0052fdf9 LEA EDI,dword ptr [ESP + 0x48] */
    {   /* 0052fdfd SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 0052fdff DEC EDI */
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
    c->eip = 0x52fdffu; recomp_jump(c, 0x52fe00u); return;
}
__attribute__((noinline)) void fn_0052fe00(X86 *RECOMP_CTX c) {
L_0052fe00: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0052fe00 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 0052fe03 INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052fe04 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fe00u); }  /* 0052fe06 JNE 0x52fe00 */
    c->eip = 0x52fe06u; recomp_jump(c, 0x52fe08u); return;
}
__attribute__((noinline)) void fn_0052fe08(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052fe08 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0052fe0a SHR ECX,0x2 */
    c->r[6] = c->r[2];  /* 0052fe0d MOV ESI,EDX */
    rep_movsd(c);  /* 0052fe0f MOVSD.REP */
    c->r[1] = c->r[0];  /* 0052fe11 MOV ECX,EAX */
    {   /* 0052fe13 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0052fe16 MOVSB.REP */
    {   /* 0052fe18 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052fe19 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052fe1b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[4];  /* 0052fe1c LEA ESP,dword ptr [ESP] */
    c->eip = 0x52fe1cu; recomp_jump(c, 0x52fe20u); return;
}
__attribute__((noinline)) void fn_0052fe20(X86 *RECOMP_CTX c) {
L_0052fe20: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + c->r[0] + 0x40u))) & 0xffu);  /* 0052fe20 MOV CL,byte ptr [ESP + EAX*0x1 + 0x40] */
    wr8((c->r[0] + 0xadc44cu), (uint8_t)((uint8_t)c->r[1]));  /* 0052fe24 MOV byte ptr [EAX + 0xadc44c],CL */
    {   /* 0052fe2a INC EAX */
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
    {   /* 0052fe2b TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0052fe20u); }  /* 0052fe2d JNE 0x52fe20 */
    c->eip = 0x52fe2du; recomp_jump(c, 0x52fe2fu); return;
}
__attribute__((noinline)) void fn_0052fe2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadc448u);  /* 0052fe2f MOV EAX,dword ptr [0xadc448] */
    {   /* 0052fe34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc448u;  /* 0052fe36 MOV ECX,0xadc448 */
    {   /* 0052fe3b CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x52fe3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fe3bu; recomp_jump(c, 0x52fe3eu); return;
}
__attribute__((noinline)) void fn_0052fe3e(X86 *RECOMP_CTX c) {
    {   /* 0052fe3e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52fe40u; recomp_jump(c, 0x52fe5du); return; }  /* 0052fe40 JE 0x52fe5d */
    c->eip = 0x52fe40u; recomp_jump(c, 0x52fe42u); return;
}
__attribute__((noinline)) void fn_0052fe42(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadc448u);  /* 0052fe42 MOV EDX,dword ptr [0xadc448] */
    c->r[1] = 0xadc448u;  /* 0052fe48 MOV ECX,0xadc448 */
    {   /* 0052fe4d CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x52fe50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fe4du; recomp_jump(c, 0x52fe50u); return;
}
__attribute__((noinline)) void fn_0052fe50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadc448u);  /* 0052fe50 MOV EAX,dword ptr [0xadc448] */
    c->r[1] = 0xadc448u;  /* 0052fe55 MOV ECX,0xadc448 */
    {   /* 0052fe5a CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x52fe5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fe5au; recomp_jump(c, 0x52fe5du); return;
}
__attribute__((noinline)) void fn_0052fe5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x144u));  /* 0052fe5d MOV ECX,dword ptr [ESP + 0x144] */
    {   /* 0052fe64 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x52fe69u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x52fe64u; recomp_jump(c, 0x52fe69u); return;
}
__attribute__((noinline)) void fn_0052fe69(X86 *RECOMP_CTX c) {
    {   /* 0052fe69 ADD ESP,0x148 */
        uint32_t a_ = c->r[4], b_ = 0x148u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052fe6f RET */
}
__attribute__((noinline)) void fn_0052fe70(X86 *RECOMP_CTX c) {
    {   /* 0052fe70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fe72 PUSH 0x97dee4 */
        uint32_t v_ = 0x97dee4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052fe77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052fe7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052fe7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052fe85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fe86 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fe87 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fe88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052fe89 MOV ESI,ECX */
    {   /* 0052fe8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0052fe8c MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0052fe90 CALL 0x538860 */
        c->r[4] -= 4; wr32(c->r[4], 0x52fe95u);
        recomp_call(c, 0x538860u);
    }
    c->eip = 0x52fe90u; recomp_jump(c, 0x52fe95u); return;
}
__attribute__((noinline)) void fn_0052fe95(X86 *RECOMP_CTX c) {
    {   /* 0052fe95 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa12c9cu));  /* 0052fe97 MOV dword ptr [ESI],0xa12c9c */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0052fe9d MOV dword ptr [ESP + 0x1c],EBP */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 0052fea1 MOV dword ptr [ESI + 0x8],EBP */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[5]));  /* 0052fea4 MOV dword ptr [ESI + 0xc],EBP */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[5]));  /* 0052fea7 MOV dword ptr [ESI + 0x10],EBP */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0052feaa MOV dword ptr [ESI + 0x14],EBP */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0052fead MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0052feb0 CMP EDI,EBP */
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
    c->r[3] = rd32(0x9eb07cu);  /* 0052feb2 MOV EBX,dword ptr [0x9eb07c] */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x4u));  /* 0052feb8 MOV byte ptr [ESP + 0x1c],0x4 */
    if (c->eflags_zf) { c->eip = 0x52febdu; recomp_jump(c, 0x52fed8u); return; }  /* 0052febd JE 0x52fed8 */
    c->eip = 0x52febdu; recomp_jump(c, 0x52febfu); return;
}
__attribute__((noinline)) void fn_0052febf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052febf LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052fec2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fec3 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x52fec5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fec3u; recomp_jump(c, 0x52fec5u); return;
}
__attribute__((noinline)) void fn_0052fec5(X86 *RECOMP_CTX c) {
    {   /* 0052fec5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52fec7u; recomp_jump(c, 0x52fed5u); return; }  /* 0052fec7 JNE 0x52fed5 */
    c->eip = 0x52fec7u; recomp_jump(c, 0x52fec9u); return;
}
__attribute__((noinline)) void fn_0052fec9(X86 *RECOMP_CTX c) {
    {   /* 0052fec9 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52fecbu; recomp_jump(c, 0x52fed5u); return; }  /* 0052fecb JE 0x52fed5 */
    c->eip = 0x52fecbu; recomp_jump(c, 0x52fecdu); return;
}
__attribute__((noinline)) void fn_0052fecd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052fecd MOV EDX,dword ptr [EDI] */
    {   /* 0052fecf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052fed1 MOV ECX,EDI */
    {   /* 0052fed3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52fed5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fed3u; recomp_jump(c, 0x52fed5u); return;
}
__attribute__((noinline)) void fn_0052fed5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 0052fed5 MOV dword ptr [ESI + 0x8],EBP */
    c->eip = 0x52fed5u; recomp_jump(c, 0x52fed8u); return;
}
__attribute__((noinline)) void fn_0052fed8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x14u));  /* 0052fed8 MOV EDI,dword ptr [ESI + 0x14] */
    {   /* 0052fedb CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52feddu; recomp_jump(c, 0x52fef8u); return; }  /* 0052fedd JE 0x52fef8 */
    c->eip = 0x52feddu; recomp_jump(c, 0x52fedfu); return;
}
__attribute__((noinline)) void fn_0052fedf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052fedf LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052fee2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052fee3 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x52fee5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fee3u; recomp_jump(c, 0x52fee5u); return;
}
__attribute__((noinline)) void fn_0052fee5(X86 *RECOMP_CTX c) {
    {   /* 0052fee5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52fee7u; recomp_jump(c, 0x52fef5u); return; }  /* 0052fee7 JNE 0x52fef5 */
    c->eip = 0x52fee7u; recomp_jump(c, 0x52fee9u); return;
}
__attribute__((noinline)) void fn_0052fee9(X86 *RECOMP_CTX c) {
    {   /* 0052fee9 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52feebu; recomp_jump(c, 0x52fef5u); return; }  /* 0052feeb JE 0x52fef5 */
    c->eip = 0x52feebu; recomp_jump(c, 0x52feedu); return;
}
__attribute__((noinline)) void fn_0052feed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052feed MOV EDX,dword ptr [EDI] */
    {   /* 0052feef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052fef1 MOV ECX,EDI */
    {   /* 0052fef3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52fef5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fef3u; recomp_jump(c, 0x52fef5u); return;
}
__attribute__((noinline)) void fn_0052fef5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0052fef5 MOV dword ptr [ESI + 0x14],EBP */
    c->eip = 0x52fef5u; recomp_jump(c, 0x52fef8u); return;
}
__attribute__((noinline)) void fn_0052fef8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 0052fef8 MOV EDI,dword ptr [ESI + 0x10] */
    {   /* 0052fefb CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52fefdu; recomp_jump(c, 0x52ff18u); return; }  /* 0052fefd JE 0x52ff18 */
    c->eip = 0x52fefdu; recomp_jump(c, 0x52feffu); return;
}
__attribute__((noinline)) void fn_0052feff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052feff LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052ff02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ff03 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x52ff05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ff03u; recomp_jump(c, 0x52ff05u); return;
}
__attribute__((noinline)) void fn_0052ff05(X86 *RECOMP_CTX c) {
    {   /* 0052ff05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ff07u; recomp_jump(c, 0x52ff15u); return; }  /* 0052ff07 JNE 0x52ff15 */
    c->eip = 0x52ff07u; recomp_jump(c, 0x52ff09u); return;
}
__attribute__((noinline)) void fn_0052ff09(X86 *RECOMP_CTX c) {
    {   /* 0052ff09 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52ff0bu; recomp_jump(c, 0x52ff15u); return; }  /* 0052ff0b JE 0x52ff15 */
    c->eip = 0x52ff0bu; recomp_jump(c, 0x52ff0du); return;
}
__attribute__((noinline)) void fn_0052ff0d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052ff0d MOV EDX,dword ptr [EDI] */
    {   /* 0052ff0f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ff11 MOV ECX,EDI */
    {   /* 0052ff13 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52ff15u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ff13u; recomp_jump(c, 0x52ff15u); return;
}
__attribute__((noinline)) void fn_0052ff15(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[5]));  /* 0052ff15 MOV dword ptr [ESI + 0x10],EBP */
    c->eip = 0x52ff15u; recomp_jump(c, 0x52ff18u); return;
}
__attribute__((noinline)) void fn_0052ff18(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0052ff18 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 0052ff1b CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52ff1du; recomp_jump(c, 0x52ff38u); return; }  /* 0052ff1d JE 0x52ff38 */
    c->eip = 0x52ff1du; recomp_jump(c, 0x52ff1fu); return;
}
__attribute__((noinline)) void fn_0052ff1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052ff1f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052ff22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ff23 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x52ff25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ff23u; recomp_jump(c, 0x52ff25u); return;
}
__attribute__((noinline)) void fn_0052ff25(X86 *RECOMP_CTX c) {
    {   /* 0052ff25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ff27u; recomp_jump(c, 0x52ff35u); return; }  /* 0052ff27 JNE 0x52ff35 */
    c->eip = 0x52ff27u; recomp_jump(c, 0x52ff29u); return;
}
__attribute__((noinline)) void fn_0052ff29(X86 *RECOMP_CTX c) {
    {   /* 0052ff29 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x52ff2bu; recomp_jump(c, 0x52ff35u); return; }  /* 0052ff2b JE 0x52ff35 */
    c->eip = 0x52ff2bu; recomp_jump(c, 0x52ff2du); return;
}
__attribute__((noinline)) void fn_0052ff2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052ff2d MOV EDX,dword ptr [EDI] */
    {   /* 0052ff2f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ff31 MOV ECX,EDI */
    {   /* 0052ff33 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52ff35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ff33u; recomp_jump(c, 0x52ff35u); return;
}
__attribute__((noinline)) void fn_0052ff35(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[5]));  /* 0052ff35 MOV dword ptr [ESI + 0xc],EBP */
    c->eip = 0x52ff35u; recomp_jump(c, 0x52ff38u); return;
}
__attribute__((noinline)) void fn_0052ff38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0052ff38 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0052ff3c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x18u), (uint8_t)(0x1u));  /* 0052ff3d MOV byte ptr [ESI + 0x18],0x1 */
    c->r[0] = c->r[6];  /* 0052ff41 MOV EAX,ESI */
    {   /* 0052ff43 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052ff44 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0052ff45 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052ff46 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052ff4d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052ff50 RET */
}
__attribute__((noinline)) void fn_0052ff60(X86 *RECOMP_CTX c) {
    {   /* 0052ff60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ff62 PUSH 0x97dee4 */
        uint32_t v_ = 0x97dee4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052ff67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052ff6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052ff6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052ff75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ff76 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ff77 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ff78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052ff79 MOV ESI,ECX */
    {   /* 0052ff7b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0052ff7c MOV dword ptr [ESP + 0x10],ESI */
    wr32(c->r[6], (uint32_t)(0xa12c9cu));  /* 0052ff80 MOV dword ptr [ESI],0xa12c9c */
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0052ff86 MOV EDI,dword ptr [ESI + 0xc] */
    c->r[5] = rd32(0x9eb07cu);  /* 0052ff89 MOV EBP,dword ptr [0x9eb07c] */
    {   /* 0052ff8f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052ff91 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0052ff93 MOV dword ptr [ESP + 0x1c],0x4 */
    if (c->eflags_zf) { c->eip = 0x52ff9bu; recomp_jump(c, 0x52ffb6u); return; }  /* 0052ff9b JE 0x52ffb6 */
    c->eip = 0x52ff9bu; recomp_jump(c, 0x52ff9du); return;
}
__attribute__((noinline)) void fn_0052ff9d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052ff9d LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052ffa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ffa1 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x52ffa3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ffa1u; recomp_jump(c, 0x52ffa3u); return;
}
__attribute__((noinline)) void fn_0052ffa3(X86 *RECOMP_CTX c) {
    {   /* 0052ffa3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ffa5u; recomp_jump(c, 0x52ffb3u); return; }  /* 0052ffa5 JNE 0x52ffb3 */
    c->eip = 0x52ffa5u; recomp_jump(c, 0x52ffa7u); return;
}
__attribute__((noinline)) void fn_0052ffa7(X86 *RECOMP_CTX c) {
    {   /* 0052ffa7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ffa9u; recomp_jump(c, 0x52ffb3u); return; }  /* 0052ffa9 JE 0x52ffb3 */
    c->eip = 0x52ffa9u; recomp_jump(c, 0x52ffabu); return;
}
__attribute__((noinline)) void fn_0052ffab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052ffab MOV EDX,dword ptr [EDI] */
    {   /* 0052ffad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ffaf MOV ECX,EDI */
    {   /* 0052ffb1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52ffb3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ffb1u; recomp_jump(c, 0x52ffb3u); return;
}
__attribute__((noinline)) void fn_0052ffb3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0052ffb3 MOV dword ptr [ESI + 0xc],EBX */
    c->eip = 0x52ffb3u; recomp_jump(c, 0x52ffb6u); return;
}
__attribute__((noinline)) void fn_0052ffb6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0052ffb6 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0052ffb9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ffbbu; recomp_jump(c, 0x52ffd6u); return; }  /* 0052ffbb JE 0x52ffd6 */
    c->eip = 0x52ffbbu; recomp_jump(c, 0x52ffbdu); return;
}
__attribute__((noinline)) void fn_0052ffbd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052ffbd LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052ffc0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ffc1 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x52ffc3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ffc1u; recomp_jump(c, 0x52ffc3u); return;
}
__attribute__((noinline)) void fn_0052ffc3(X86 *RECOMP_CTX c) {
    {   /* 0052ffc3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ffc5u; recomp_jump(c, 0x52ffd3u); return; }  /* 0052ffc5 JNE 0x52ffd3 */
    c->eip = 0x52ffc5u; recomp_jump(c, 0x52ffc7u); return;
}
__attribute__((noinline)) void fn_0052ffc7(X86 *RECOMP_CTX c) {
    {   /* 0052ffc7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ffc9u; recomp_jump(c, 0x52ffd3u); return; }  /* 0052ffc9 JE 0x52ffd3 */
    c->eip = 0x52ffc9u; recomp_jump(c, 0x52ffcbu); return;
}
__attribute__((noinline)) void fn_0052ffcb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052ffcb MOV EDX,dword ptr [EDI] */
    {   /* 0052ffcd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ffcf MOV ECX,EDI */
    {   /* 0052ffd1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52ffd3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ffd1u; recomp_jump(c, 0x52ffd3u); return;
}
__attribute__((noinline)) void fn_0052ffd3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0052ffd3 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x52ffd3u; recomp_jump(c, 0x52ffd6u); return;
}
__attribute__((noinline)) void fn_0052ffd6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x14u));  /* 0052ffd6 MOV EDI,dword ptr [ESI + 0x14] */
    {   /* 0052ffd9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ffdbu; recomp_jump(c, 0x52fff6u); return; }  /* 0052ffdb JE 0x52fff6 */
    c->eip = 0x52ffdbu; recomp_jump(c, 0x52ffddu); return;
}
__attribute__((noinline)) void fn_0052ffdd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052ffdd LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0052ffe0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052ffe1 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x52ffe3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52ffe1u; recomp_jump(c, 0x52ffe3u); return;
}
__attribute__((noinline)) void fn_0052ffe3(X86 *RECOMP_CTX c) {
    {   /* 0052ffe3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52ffe5u; recomp_jump(c, 0x52fff3u); return; }  /* 0052ffe5 JNE 0x52fff3 */
    c->eip = 0x52ffe5u; recomp_jump(c, 0x52ffe7u); return;
}
__attribute__((noinline)) void fn_0052ffe7(X86 *RECOMP_CTX c) {
    {   /* 0052ffe7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52ffe9u; recomp_jump(c, 0x52fff3u); return; }  /* 0052ffe9 JE 0x52fff3 */
    c->eip = 0x52ffe9u; recomp_jump(c, 0x52ffebu); return;
}
__attribute__((noinline)) void fn_0052ffeb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052ffeb MOV EDX,dword ptr [EDI] */
    {   /* 0052ffed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0052ffef MOV ECX,EDI */
    {   /* 0052fff1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x52fff3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52fff1u; recomp_jump(c, 0x52fff3u); return;
}
__attribute__((noinline)) void fn_0052fff3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0052fff3 MOV dword ptr [ESI + 0x14],EBX */
    c->eip = 0x52fff3u; recomp_jump(c, 0x52fff6u); return;
}
__attribute__((noinline)) void fn_0052fff6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 0052fff6 MOV EDI,dword ptr [ESI + 0x10] */
    {   /* 0052fff9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x52fffbu; recomp_jump(c, 0x530016u); return; }  /* 0052fffb JE 0x530016 */
    c->eip = 0x52fffbu; recomp_jump(c, 0x52fffdu); return;
}
__attribute__((noinline)) void fn_0052fffd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0052fffd LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00530000 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00530001 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x530003u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x530001u; recomp_jump(c, 0x530003u); return;
}
bool unit_0052c640(X86* c, uint32_t va) {
    switch (va) {
    case 0x52c640: fn_0052c640(c); return true;
    case 0x52c646: fn_0052c646(c); return true;
    case 0x52c64d: fn_0052c64d(c); return true;
    case 0x52c660: fn_0052c660(c); return true;
    case 0x52c668: fn_0052c668(c); return true;
    case 0x52c66f: fn_0052c66f(c); return true;
    case 0x52c67f: fn_0052c67f(c); return true;
    case 0x52c690: fn_0052c690(c); return true;
    case 0x52c6b2: fn_0052c6b2(c); return true;
    case 0x52c6df: fn_0052c6df(c); return true;
    case 0x52c700: fn_0052c700(c); return true;
    case 0x52c712: fn_0052c712(c); return true;
    case 0x52c720: fn_0052c720(c); return true;
    case 0x52c74e: fn_0052c74e(c); return true;
    case 0x52c762: fn_0052c762(c); return true;
    case 0x52c769: fn_0052c769(c); return true;
    case 0x52c771: fn_0052c771(c); return true;
    case 0x52c777: fn_0052c777(c); return true;
    case 0x52c77f: fn_0052c77f(c); return true;
    case 0x52c786: fn_0052c786(c); return true;
    case 0x52c790: fn_0052c790(c); return true;
    case 0x52c795: fn_0052c795(c); return true;
    case 0x52c7a0: fn_0052c7a0(c); return true;
    case 0x52c7cc: fn_0052c7cc(c); return true;
    case 0x52c7da: fn_0052c7da(c); return true;
    case 0x52c7e9: fn_0052c7e9(c); return true;
    case 0x52c7f4: fn_0052c7f4(c); return true;
    case 0x52c80b: fn_0052c80b(c); return true;
    case 0x52c81a: fn_0052c81a(c); return true;
    case 0x52c81e: fn_0052c81e(c); return true;
    case 0x52c830: fn_0052c830(c); return true;
    case 0x52c840: fn_0052c840(c); return true;
    case 0x52c851: fn_0052c851(c); return true;
    case 0x52c864: fn_0052c864(c); return true;
    case 0x52c874: fn_0052c874(c); return true;
    case 0x52c885: fn_0052c885(c); return true;
    case 0x52c898: fn_0052c898(c); return true;
    case 0x52c8a8: fn_0052c8a8(c); return true;
    case 0x52c8bd: fn_0052c8bd(c); return true;
    case 0x52c8d0: fn_0052c8d0(c); return true;
    case 0x52c8e3: fn_0052c8e3(c); return true;
    case 0x52c8fe: fn_0052c8fe(c); return true;
    case 0x52c907: fn_0052c907(c); return true;
    case 0x52c91c: fn_0052c91c(c); return true;
    case 0x52c927: fn_0052c927(c); return true;
    case 0x52c92f: fn_0052c92f(c); return true;
    case 0x52c93a: fn_0052c93a(c); return true;
    case 0x52c941: fn_0052c941(c); return true;
    case 0x52c949: fn_0052c949(c); return true;
    case 0x52c954: fn_0052c954(c); return true;
    case 0x52c95b: fn_0052c95b(c); return true;
    case 0x52c965: fn_0052c965(c); return true;
    case 0x52c96d: fn_0052c96d(c); return true;
    case 0x52c978: fn_0052c978(c); return true;
    case 0x52c983: fn_0052c983(c); return true;
    case 0x52c994: fn_0052c994(c); return true;
    case 0x52c99b: fn_0052c99b(c); return true;
    case 0x52c9a4: fn_0052c9a4(c); return true;
    case 0x52c9b7: fn_0052c9b7(c); return true;
    case 0x52ca0c: fn_0052ca0c(c); return true;
    case 0x52ca14: fn_0052ca14(c); return true;
    case 0x52ca27: fn_0052ca27(c); return true;
    case 0x52ca30: fn_0052ca30(c); return true;
    case 0x52ca50: fn_0052ca50(c); return true;
    case 0x52ca59: fn_0052ca59(c); return true;
    case 0x52ca5e: fn_0052ca5e(c); return true;
    case 0x52ca60: fn_0052ca60(c); return true;
    case 0x52ca68: fn_0052ca68(c); return true;
    case 0x52ca6f: fn_0052ca6f(c); return true;
    case 0x52ca73: fn_0052ca73(c); return true;
    case 0x52ca7a: fn_0052ca7a(c); return true;
    case 0x52ca81: fn_0052ca81(c); return true;
    case 0x52ca83: fn_0052ca83(c); return true;
    case 0x52ca8d: fn_0052ca8d(c); return true;
    case 0x52ca94: fn_0052ca94(c); return true;
    case 0x52ca99: fn_0052ca99(c); return true;
    case 0x52ca9d: fn_0052ca9d(c); return true;
    case 0x52caa1: fn_0052caa1(c); return true;
    case 0x52caa5: fn_0052caa5(c); return true;
    case 0x52caac: fn_0052caac(c); return true;
    case 0x52caaf: fn_0052caaf(c); return true;
    case 0x52cab4: fn_0052cab4(c); return true;
    case 0x52cac5: fn_0052cac5(c); return true;
    case 0x52cacc: fn_0052cacc(c); return true;
    case 0x52cad1: fn_0052cad1(c); return true;
    case 0x52cad6: fn_0052cad6(c); return true;
    case 0x52cad8: fn_0052cad8(c); return true;
    case 0x52cae3: fn_0052cae3(c); return true;
    case 0x52caf1: fn_0052caf1(c); return true;
    case 0x52caf7: fn_0052caf7(c); return true;
    case 0x52cb20: fn_0052cb20(c); return true;
    case 0x52cb3f: fn_0052cb3f(c); return true;
    case 0x52cb46: fn_0052cb46(c); return true;
    case 0x52cb58: fn_0052cb58(c); return true;
    case 0x52cb5f: fn_0052cb5f(c); return true;
    case 0x52cb73: fn_0052cb73(c); return true;
    case 0x52cb7a: fn_0052cb7a(c); return true;
    case 0x52cb90: fn_0052cb90(c); return true;
    case 0x52cb9a: fn_0052cb9a(c); return true;
    case 0x52cbac: fn_0052cbac(c); return true;
    case 0x52cbb0: fn_0052cbb0(c); return true;
    case 0x52cbb6: fn_0052cbb6(c); return true;
    case 0x52cbcd: fn_0052cbcd(c); return true;
    case 0x52cbd3: fn_0052cbd3(c); return true;
    case 0x52cbdf: fn_0052cbdf(c); return true;
    case 0x52cbe4: fn_0052cbe4(c); return true;
    case 0x52cbe6: fn_0052cbe6(c); return true;
    case 0x52cbea: fn_0052cbea(c); return true;
    case 0x52cc0a: fn_0052cc0a(c); return true;
    case 0x52cc0f: fn_0052cc0f(c); return true;
    case 0x52cc11: fn_0052cc11(c); return true;
    case 0x52cc16: fn_0052cc16(c); return true;
    case 0x52cc1b: fn_0052cc1b(c); return true;
    case 0x52cc2d: fn_0052cc2d(c); return true;
    case 0x52cc33: fn_0052cc33(c); return true;
    case 0x52cc3a: fn_0052cc3a(c); return true;
    case 0x52cc44: fn_0052cc44(c); return true;
    case 0x52cc47: fn_0052cc47(c); return true;
    case 0x52cc50: fn_0052cc50(c); return true;
    case 0x52cc5b: fn_0052cc5b(c); return true;
    case 0x52cc70: fn_0052cc70(c); return true;
    case 0x52cc92: fn_0052cc92(c); return true;
    case 0x52ccb5: fn_0052ccb5(c); return true;
    case 0x52ccf0: fn_0052ccf0(c); return true;
    case 0x52ccf8: fn_0052ccf8(c); return true;
    case 0x52ccff: fn_0052ccff(c); return true;
    case 0x52cd05: fn_0052cd05(c); return true;
    case 0x52cd08: fn_0052cd08(c); return true;
    case 0x52cd10: fn_0052cd10(c); return true;
    case 0x52cd38: fn_0052cd38(c); return true;
    case 0x52cd75: fn_0052cd75(c); return true;
    case 0x52cdb0: fn_0052cdb0(c); return true;
    case 0x52cdb8: fn_0052cdb8(c); return true;
    case 0x52cdc4: fn_0052cdc4(c); return true;
    case 0x52cdd5: fn_0052cdd5(c); return true;
    case 0x52cdd9: fn_0052cdd9(c); return true;
    case 0x52cddb: fn_0052cddb(c); return true;
    case 0x52cde2: fn_0052cde2(c); return true;
    case 0x52cdf5: fn_0052cdf5(c); return true;
    case 0x52cdff: fn_0052cdff(c); return true;
    case 0x52ce03: fn_0052ce03(c); return true;
    case 0x52ce07: fn_0052ce07(c); return true;
    case 0x52ce0f: fn_0052ce0f(c); return true;
    case 0x52ce17: fn_0052ce17(c); return true;
    case 0x52ce23: fn_0052ce23(c); return true;
    case 0x52ce2d: fn_0052ce2d(c); return true;
    case 0x52ce39: fn_0052ce39(c); return true;
    case 0x52ce3d: fn_0052ce3d(c); return true;
    case 0x52ce41: fn_0052ce41(c); return true;
    case 0x52ce49: fn_0052ce49(c); return true;
    case 0x52ce54: fn_0052ce54(c); return true;
    case 0x52ce62: fn_0052ce62(c); return true;
    case 0x52ceac: fn_0052ceac(c); return true;
    case 0x52ceb7: fn_0052ceb7(c); return true;
    case 0x52cec3: fn_0052cec3(c); return true;
    case 0x52cec8: fn_0052cec8(c); return true;
    case 0x52cecf: fn_0052cecf(c); return true;
    case 0x52ced6: fn_0052ced6(c); return true;
    case 0x52cee6: fn_0052cee6(c); return true;
    case 0x52cef2: fn_0052cef2(c); return true;
    case 0x52cf07: fn_0052cf07(c); return true;
    case 0x52cf4f: fn_0052cf4f(c); return true;
    case 0x52cf5b: fn_0052cf5b(c); return true;
    case 0x52cf64: fn_0052cf64(c); return true;
    case 0x52cf6f: fn_0052cf6f(c); return true;
    case 0x52cf77: fn_0052cf77(c); return true;
    case 0x52cf99: fn_0052cf99(c); return true;
    case 0x52cfa9: fn_0052cfa9(c); return true;
    case 0x52cfbb: fn_0052cfbb(c); return true;
    case 0x52cfd1: fn_0052cfd1(c); return true;
    case 0x52cff7: fn_0052cff7(c); return true;
    case 0x52d04a: fn_0052d04a(c); return true;
    case 0x52d05a: fn_0052d05a(c); return true;
    case 0x52d060: fn_0052d060(c); return true;
    case 0x52d07d: fn_0052d07d(c); return true;
    case 0x52d08a: fn_0052d08a(c); return true;
    case 0x52d09b: fn_0052d09b(c); return true;
    case 0x52d0a5: fn_0052d0a5(c); return true;
    case 0x52d0b6: fn_0052d0b6(c); return true;
    case 0x52d0c0: fn_0052d0c0(c); return true;
    case 0x52d0d1: fn_0052d0d1(c); return true;
    case 0x52d0d9: fn_0052d0d9(c); return true;
    case 0x52d100: fn_0052d100(c); return true;
    case 0x52d105: fn_0052d105(c); return true;
    case 0x52d13e: fn_0052d13e(c); return true;
    case 0x52d14d: fn_0052d14d(c); return true;
    case 0x52d1a0: fn_0052d1a0(c); return true;
    case 0x52d1af: fn_0052d1af(c); return true;
    case 0x52d1b6: fn_0052d1b6(c); return true;
    case 0x52d1bd: fn_0052d1bd(c); return true;
    case 0x52d1cc: fn_0052d1cc(c); return true;
    case 0x52d1d3: fn_0052d1d3(c); return true;
    case 0x52d1d5: fn_0052d1d5(c); return true;
    case 0x52d1e4: fn_0052d1e4(c); return true;
    case 0x52d1f3: fn_0052d1f3(c); return true;
    case 0x52d1fa: fn_0052d1fa(c); return true;
    case 0x52d201: fn_0052d201(c); return true;
    case 0x52d210: fn_0052d210(c); return true;
    case 0x52d217: fn_0052d217(c); return true;
    case 0x52d219: fn_0052d219(c); return true;
    case 0x52d238: fn_0052d238(c); return true;
    case 0x52d242: fn_0052d242(c); return true;
    case 0x52d270: fn_0052d270(c); return true;
    case 0x52d383: fn_0052d383(c); return true;
    case 0x52d385: fn_0052d385(c); return true;
    case 0x52d38e: fn_0052d38e(c); return true;
    case 0x52d395: fn_0052d395(c); return true;
    case 0x52d39d: fn_0052d39d(c); return true;
    case 0x52d3a4: fn_0052d3a4(c); return true;
    case 0x52d3c0: fn_0052d3c0(c); return true;
    case 0x52d3f2: fn_0052d3f2(c); return true;
    case 0x52d403: fn_0052d403(c); return true;
    case 0x52d42f: fn_0052d42f(c); return true;
    case 0x52d456: fn_0052d456(c); return true;
    case 0x52d4b3: fn_0052d4b3(c); return true;
    case 0x52d4f4: fn_0052d4f4(c); return true;
    case 0x52d502: fn_0052d502(c); return true;
    case 0x52d512: fn_0052d512(c); return true;
    case 0x52d564: fn_0052d564(c); return true;
    case 0x52d576: fn_0052d576(c); return true;
    case 0x52d583: fn_0052d583(c); return true;
    case 0x52d5a1: fn_0052d5a1(c); return true;
    case 0x52d5b1: fn_0052d5b1(c); return true;
    case 0x52d5bc: fn_0052d5bc(c); return true;
    case 0x52d5d2: fn_0052d5d2(c); return true;
    case 0x52d5d6: fn_0052d5d6(c); return true;
    case 0x52d5e6: fn_0052d5e6(c); return true;
    case 0x52d5f0: fn_0052d5f0(c); return true;
    case 0x52d61f: fn_0052d61f(c); return true;
    case 0x52d624: fn_0052d624(c); return true;
    case 0x52d62c: fn_0052d62c(c); return true;
    case 0x52d638: fn_0052d638(c); return true;
    case 0x52d63c: fn_0052d63c(c); return true;
    case 0x52d645: fn_0052d645(c); return true;
    case 0x52d656: fn_0052d656(c); return true;
    case 0x52d65a: fn_0052d65a(c); return true;
    case 0x52d663: fn_0052d663(c); return true;
    case 0x52d66f: fn_0052d66f(c); return true;
    case 0x52d675: fn_0052d675(c); return true;
    case 0x52d67f: fn_0052d67f(c); return true;
    case 0x52d683: fn_0052d683(c); return true;
    case 0x52d687: fn_0052d687(c); return true;
    case 0x52d68f: fn_0052d68f(c); return true;
    case 0x52d692: fn_0052d692(c); return true;
    case 0x52d699: fn_0052d699(c); return true;
    case 0x52d6a7: fn_0052d6a7(c); return true;
    case 0x52d6b3: fn_0052d6b3(c); return true;
    case 0x52d6bd: fn_0052d6bd(c); return true;
    case 0x52d6c1: fn_0052d6c1(c); return true;
    case 0x52d6c5: fn_0052d6c5(c); return true;
    case 0x52d6cd: fn_0052d6cd(c); return true;
    case 0x52d6ce: fn_0052d6ce(c); return true;
    case 0x52d6d3: fn_0052d6d3(c); return true;
    case 0x52d6d6: fn_0052d6d6(c); return true;
    case 0x52d6e4: fn_0052d6e4(c); return true;
    case 0x52d6f0: fn_0052d6f0(c); return true;
    case 0x52d6f4: fn_0052d6f4(c); return true;
    case 0x52d6fa: fn_0052d6fa(c); return true;
    case 0x52d6fe: fn_0052d6fe(c); return true;
    case 0x52d707: fn_0052d707(c); return true;
    case 0x52d720: fn_0052d720(c); return true;
    case 0x52d72c: fn_0052d72c(c); return true;
    case 0x52d731: fn_0052d731(c); return true;
    case 0x52d733: fn_0052d733(c); return true;
    case 0x52d737: fn_0052d737(c); return true;
    case 0x52d73e: fn_0052d73e(c); return true;
    case 0x52d742: fn_0052d742(c); return true;
    case 0x52d749: fn_0052d749(c); return true;
    case 0x52d750: fn_0052d750(c); return true;
    case 0x52d752: fn_0052d752(c); return true;
    case 0x52d75a: fn_0052d75a(c); return true;
    case 0x52d76d: fn_0052d76d(c); return true;
    case 0x52d775: fn_0052d775(c); return true;
    case 0x52d77a: fn_0052d77a(c); return true;
    case 0x52d780: fn_0052d780(c); return true;
    case 0x52d788: fn_0052d788(c); return true;
    case 0x52d7b0: fn_0052d7b0(c); return true;
    case 0x52d7c4: fn_0052d7c4(c); return true;
    case 0x52d7cb: fn_0052d7cb(c); return true;
    case 0x52d7e0: fn_0052d7e0(c); return true;
    case 0x52d7f0: fn_0052d7f0(c); return true;
    case 0x52d7fb: fn_0052d7fb(c); return true;
    case 0x52d806: fn_0052d806(c); return true;
    case 0x52d811: fn_0052d811(c); return true;
    case 0x52d81c: fn_0052d81c(c); return true;
    case 0x52d827: fn_0052d827(c); return true;
    case 0x52d832: fn_0052d832(c); return true;
    case 0x52d840: fn_0052d840(c); return true;
    case 0x52d84b: fn_0052d84b(c); return true;
    case 0x52d856: fn_0052d856(c); return true;
    case 0x52d861: fn_0052d861(c); return true;
    case 0x52d86c: fn_0052d86c(c); return true;
    case 0x52d877: fn_0052d877(c); return true;
    case 0x52d885: fn_0052d885(c); return true;
    case 0x52d890: fn_0052d890(c); return true;
    case 0x52d89b: fn_0052d89b(c); return true;
    case 0x52d8a6: fn_0052d8a6(c); return true;
    case 0x52d8b1: fn_0052d8b1(c); return true;
    case 0x52d8bc: fn_0052d8bc(c); return true;
    case 0x52d8ca: fn_0052d8ca(c); return true;
    case 0x52d8d5: fn_0052d8d5(c); return true;
    case 0x52d8e0: fn_0052d8e0(c); return true;
    case 0x52d8eb: fn_0052d8eb(c); return true;
    case 0x52d8f6: fn_0052d8f6(c); return true;
    case 0x52d901: fn_0052d901(c); return true;
    case 0x52d90f: fn_0052d90f(c); return true;
    case 0x52d91a: fn_0052d91a(c); return true;
    case 0x52d925: fn_0052d925(c); return true;
    case 0x52d930: fn_0052d930(c); return true;
    case 0x52d940: fn_0052d940(c); return true;
    case 0x52d980: fn_0052d980(c); return true;
    case 0x52d9b3: fn_0052d9b3(c); return true;
    case 0x52d9b9: fn_0052d9b9(c); return true;
    case 0x52d9bd: fn_0052d9bd(c); return true;
    case 0x52d9c1: fn_0052d9c1(c); return true;
    case 0x52d9c9: fn_0052d9c9(c); return true;
    case 0x52d9cf: fn_0052d9cf(c); return true;
    case 0x52d9dd: fn_0052d9dd(c); return true;
    case 0x52d9e3: fn_0052d9e3(c); return true;
    case 0x52d9e7: fn_0052d9e7(c); return true;
    case 0x52d9eb: fn_0052d9eb(c); return true;
    case 0x52d9f3: fn_0052d9f3(c); return true;
    case 0x52da10: fn_0052da10(c); return true;
    case 0x52da19: fn_0052da19(c); return true;
    case 0x52da20: fn_0052da20(c); return true;
    case 0x52da25: fn_0052da25(c); return true;
    case 0x52da2a: fn_0052da2a(c); return true;
    case 0x52da2c: fn_0052da2c(c); return true;
    case 0x52da42: fn_0052da42(c); return true;
    case 0x52da49: fn_0052da49(c); return true;
    case 0x52da4e: fn_0052da4e(c); return true;
    case 0x52da51: fn_0052da51(c); return true;
    case 0x52da59: fn_0052da59(c); return true;
    case 0x52da60: fn_0052da60(c); return true;
    case 0x52da69: fn_0052da69(c); return true;
    case 0x52da74: fn_0052da74(c); return true;
    case 0x52da78: fn_0052da78(c); return true;
    case 0x52da8a: fn_0052da8a(c); return true;
    case 0x52da96: fn_0052da96(c); return true;
    case 0x52da97: fn_0052da97(c); return true;
    case 0x52daa0: fn_0052daa0(c); return true;
    case 0x52daa8: fn_0052daa8(c); return true;
    case 0x52daad: fn_0052daad(c); return true;
    case 0x52dab1: fn_0052dab1(c); return true;
    case 0x52dab8: fn_0052dab8(c); return true;
    case 0x52daba: fn_0052daba(c); return true;
    case 0x52dac0: fn_0052dac0(c); return true;
    case 0x52daf0: fn_0052daf0(c); return true;
    case 0x52db60: fn_0052db60(c); return true;
    case 0x52db92: fn_0052db92(c); return true;
    case 0x52dbac: fn_0052dbac(c); return true;
    case 0x52dbb2: fn_0052dbb2(c); return true;
    case 0x52dbc9: fn_0052dbc9(c); return true;
    case 0x52dbe0: fn_0052dbe0(c); return true;
    case 0x52dc0a: fn_0052dc0a(c); return true;
    case 0x52dc1b: fn_0052dc1b(c); return true;
    case 0x52dc28: fn_0052dc28(c); return true;
    case 0x52dc2c: fn_0052dc2c(c); return true;
    case 0x52dc2e: fn_0052dc2e(c); return true;
    case 0x52dc37: fn_0052dc37(c); return true;
    case 0x52dc55: fn_0052dc55(c); return true;
    case 0x52dc5e: fn_0052dc5e(c); return true;
    case 0x52dc62: fn_0052dc62(c); return true;
    case 0x52dce9: fn_0052dce9(c); return true;
    case 0x52dcf9: fn_0052dcf9(c); return true;
    case 0x52dd05: fn_0052dd05(c); return true;
    case 0x52dd07: fn_0052dd07(c); return true;
    case 0x52dd12: fn_0052dd12(c); return true;
    case 0x52dd16: fn_0052dd16(c); return true;
    case 0x52dd20: fn_0052dd20(c); return true;
    case 0x52dd24: fn_0052dd24(c); return true;
    case 0x52dd28: fn_0052dd28(c); return true;
    case 0x52dd30: fn_0052dd30(c); return true;
    case 0x52dd36: fn_0052dd36(c); return true;
    case 0x52dd40: fn_0052dd40(c); return true;
    case 0x52dd54: fn_0052dd54(c); return true;
    case 0x52dd6e: fn_0052dd6e(c); return true;
    case 0x52dd74: fn_0052dd74(c); return true;
    case 0x52dd89: fn_0052dd89(c); return true;
    case 0x52dda0: fn_0052dda0(c); return true;
    case 0x52dde3: fn_0052dde3(c); return true;
    case 0x52de2a: fn_0052de2a(c); return true;
    case 0x52de2f: fn_0052de2f(c); return true;
    case 0x52de33: fn_0052de33(c); return true;
    case 0x52de3b: fn_0052de3b(c); return true;
    case 0x52de3d: fn_0052de3d(c); return true;
    case 0x52de41: fn_0052de41(c); return true;
    case 0x52de91: fn_0052de91(c); return true;
    case 0x52df23: fn_0052df23(c); return true;
    case 0x52df50: fn_0052df50(c); return true;
    case 0x52df56: fn_0052df56(c); return true;
    case 0x52df5d: fn_0052df5d(c); return true;
    case 0x52df64: fn_0052df64(c); return true;
    case 0x52df85: fn_0052df85(c); return true;
    case 0x52df8c: fn_0052df8c(c); return true;
    case 0x52df8e: fn_0052df8e(c); return true;
    case 0x52df9c: fn_0052df9c(c); return true;
    case 0x52dfa8: fn_0052dfa8(c); return true;
    case 0x52dfaa: fn_0052dfaa(c); return true;
    case 0x52dff1: fn_0052dff1(c); return true;
    case 0x52e00e: fn_0052e00e(c); return true;
    case 0x52e014: fn_0052e014(c); return true;
    case 0x52e03d: fn_0052e03d(c); return true;
    case 0x52e04d: fn_0052e04d(c); return true;
    case 0x52e05e: fn_0052e05e(c); return true;
    case 0x52e064: fn_0052e064(c); return true;
    case 0x52e06b: fn_0052e06b(c); return true;
    case 0x52e077: fn_0052e077(c); return true;
    case 0x52e083: fn_0052e083(c); return true;
    case 0x52e089: fn_0052e089(c); return true;
    case 0x52e090: fn_0052e090(c); return true;
    case 0x52e092: fn_0052e092(c); return true;
    case 0x52e0a6: fn_0052e0a6(c); return true;
    case 0x52e0ab: fn_0052e0ab(c); return true;
    case 0x52e0b0: fn_0052e0b0(c); return true;
    case 0x52e0b2: fn_0052e0b2(c); return true;
    case 0x52e0b8: fn_0052e0b8(c); return true;
    case 0x52e0bd: fn_0052e0bd(c); return true;
    case 0x52e0c2: fn_0052e0c2(c); return true;
    case 0x52e0c4: fn_0052e0c4(c); return true;
    case 0x52e0ce: fn_0052e0ce(c); return true;
    case 0x52e0d8: fn_0052e0d8(c); return true;
    case 0x52e0e0: fn_0052e0e0(c); return true;
    case 0x52e0f4: fn_0052e0f4(c); return true;
    case 0x52e11c: fn_0052e11c(c); return true;
    case 0x52e174: fn_0052e174(c); return true;
    case 0x52e190: fn_0052e190(c); return true;
    case 0x52e1b7: fn_0052e1b7(c); return true;
    case 0x52e1c8: fn_0052e1c8(c); return true;
    case 0x52e1d1: fn_0052e1d1(c); return true;
    case 0x52e1e7: fn_0052e1e7(c); return true;
    case 0x52e1fb: fn_0052e1fb(c); return true;
    case 0x52e20f: fn_0052e20f(c); return true;
    case 0x52e219: fn_0052e219(c); return true;
    case 0x52e21d: fn_0052e21d(c); return true;
    case 0x52e229: fn_0052e229(c); return true;
    case 0x52e23a: fn_0052e23a(c); return true;
    case 0x52e254: fn_0052e254(c); return true;
    case 0x52e257: fn_0052e257(c); return true;
    case 0x52e25b: fn_0052e25b(c); return true;
    case 0x52e268: fn_0052e268(c); return true;
    case 0x52e276: fn_0052e276(c); return true;
    case 0x52e27e: fn_0052e27e(c); return true;
    case 0x52e28a: fn_0052e28a(c); return true;
    case 0x52e296: fn_0052e296(c); return true;
    case 0x52e3ad: fn_0052e3ad(c); return true;
    case 0x52e3bd: fn_0052e3bd(c); return true;
    case 0x52e3c5: fn_0052e3c5(c); return true;
    case 0x52e3c9: fn_0052e3c9(c); return true;
    case 0x52e41f: fn_0052e41f(c); return true;
    case 0x52e42f: fn_0052e42f(c); return true;
    case 0x52e442: fn_0052e442(c); return true;
    case 0x52e486: fn_0052e486(c); return true;
    case 0x52e4b9: fn_0052e4b9(c); return true;
    case 0x52e4c8: fn_0052e4c8(c); return true;
    case 0x52e4d8: fn_0052e4d8(c); return true;
    case 0x52e4e3: fn_0052e4e3(c); return true;
    case 0x52e4e9: fn_0052e4e9(c); return true;
    case 0x52e4f4: fn_0052e4f4(c); return true;
    case 0x52e4fc: fn_0052e4fc(c); return true;
    case 0x52e55a: fn_0052e55a(c); return true;
    case 0x52e55f: fn_0052e55f(c); return true;
    case 0x52e5bd: fn_0052e5bd(c); return true;
    case 0x52e5c2: fn_0052e5c2(c); return true;
    case 0x52e5c4: fn_0052e5c4(c); return true;
    case 0x52e5c8: fn_0052e5c8(c); return true;
    case 0x52e5dc: fn_0052e5dc(c); return true;
    case 0x52e5eb: fn_0052e5eb(c); return true;
    case 0x52e60a: fn_0052e60a(c); return true;
    case 0x52e60c: fn_0052e60c(c); return true;
    case 0x52e621: fn_0052e621(c); return true;
    case 0x52e646: fn_0052e646(c); return true;
    case 0x52e67f: fn_0052e67f(c); return true;
    case 0x52e687: fn_0052e687(c); return true;
    case 0x52e68e: fn_0052e68e(c); return true;
    case 0x52e696: fn_0052e696(c); return true;
    case 0x52e69a: fn_0052e69a(c); return true;
    case 0x52e6b0: fn_0052e6b0(c); return true;
    case 0x52e6b4: fn_0052e6b4(c); return true;
    case 0x52e6be: fn_0052e6be(c); return true;
    case 0x52e6c2: fn_0052e6c2(c); return true;
    case 0x52e6cc: fn_0052e6cc(c); return true;
    case 0x52e6d5: fn_0052e6d5(c); return true;
    case 0x52e6da: fn_0052e6da(c); return true;
    case 0x52e6df: fn_0052e6df(c); return true;
    case 0x52e6e1: fn_0052e6e1(c); return true;
    case 0x52e6eb: fn_0052e6eb(c); return true;
    case 0x52e6f5: fn_0052e6f5(c); return true;
    case 0x52e6fd: fn_0052e6fd(c); return true;
    case 0x52e701: fn_0052e701(c); return true;
    case 0x52e71f: fn_0052e71f(c); return true;
    case 0x52e733: fn_0052e733(c); return true;
    case 0x52e74a: fn_0052e74a(c); return true;
    case 0x52e74c: fn_0052e74c(c); return true;
    case 0x52e790: fn_0052e790(c); return true;
    case 0x52e798: fn_0052e798(c); return true;
    case 0x52e79f: fn_0052e79f(c); return true;
    case 0x52e7a5: fn_0052e7a5(c); return true;
    case 0x52e7a8: fn_0052e7a8(c); return true;
    case 0x52e7b0: fn_0052e7b0(c); return true;
    case 0x52e810: fn_0052e810(c); return true;
    case 0x52e8a0: fn_0052e8a0(c); return true;
    case 0x52e8b0: fn_0052e8b0(c); return true;
    case 0x52e8b8: fn_0052e8b8(c); return true;
    case 0x52e8bf: fn_0052e8bf(c); return true;
    case 0x52e8c5: fn_0052e8c5(c); return true;
    case 0x52e8c8: fn_0052e8c8(c); return true;
    case 0x52e900: fn_0052e900(c); return true;
    case 0x52e922: fn_0052e922(c); return true;
    case 0x52e945: fn_0052e945(c); return true;
    case 0x52e948: fn_0052e948(c); return true;
    case 0x52e950: fn_0052e950(c); return true;
    case 0x52e970: fn_0052e970(c); return true;
    case 0x52e980: fn_0052e980(c); return true;
    case 0x52e990: fn_0052e990(c); return true;
    case 0x52e998: fn_0052e998(c); return true;
    case 0x52e99f: fn_0052e99f(c); return true;
    case 0x52e9a5: fn_0052e9a5(c); return true;
    case 0x52e9a8: fn_0052e9a8(c); return true;
    case 0x52e9b0: fn_0052e9b0(c); return true;
    case 0x52e9bd: fn_0052e9bd(c); return true;
    case 0x52e9c0: fn_0052e9c0(c); return true;
    case 0x52ea10: fn_0052ea10(c); return true;
    case 0x52ea41: fn_0052ea41(c); return true;
    case 0x52ea47: fn_0052ea47(c); return true;
    case 0x52ea53: fn_0052ea53(c); return true;
    case 0x52ea57: fn_0052ea57(c); return true;
    case 0x52ea5f: fn_0052ea5f(c); return true;
    case 0x52ea6e: fn_0052ea6e(c); return true;
    case 0x52ea80: fn_0052ea80(c); return true;
    case 0x52ea90: fn_0052ea90(c); return true;
    case 0x52ea98: fn_0052ea98(c); return true;
    case 0x52ea9f: fn_0052ea9f(c); return true;
    case 0x52eaa5: fn_0052eaa5(c); return true;
    case 0x52eaa8: fn_0052eaa8(c); return true;
    case 0x52eab0: fn_0052eab0(c); return true;
    case 0x52ead0: fn_0052ead0(c); return true;
    case 0x52eb03: fn_0052eb03(c); return true;
    case 0x52eb0d: fn_0052eb0d(c); return true;
    case 0x52eb1b: fn_0052eb1b(c); return true;
    case 0x52eb21: fn_0052eb21(c); return true;
    case 0x52eb30: fn_0052eb30(c); return true;
    case 0x52eb5a: fn_0052eb5a(c); return true;
    case 0x52eb63: fn_0052eb63(c); return true;
    case 0x52eb75: fn_0052eb75(c); return true;
    case 0x52eb7e: fn_0052eb7e(c); return true;
    case 0x52eb82: fn_0052eb82(c); return true;
    case 0x52eb86: fn_0052eb86(c); return true;
    case 0x52eb8f: fn_0052eb8f(c); return true;
    case 0x52eb93: fn_0052eb93(c); return true;
    case 0x52eba4: fn_0052eba4(c); return true;
    case 0x52ec33: fn_0052ec33(c); return true;
    case 0x52ec3a: fn_0052ec3a(c); return true;
    case 0x52ec4d: fn_0052ec4d(c); return true;
    case 0x52ec59: fn_0052ec59(c); return true;
    case 0x52ec5b: fn_0052ec5b(c); return true;
    case 0x52ec5d: fn_0052ec5d(c); return true;
    case 0x52ec6c: fn_0052ec6c(c); return true;
    case 0x52ec74: fn_0052ec74(c); return true;
    case 0x52ec7b: fn_0052ec7b(c); return true;
    case 0x52ec82: fn_0052ec82(c); return true;
    case 0x52ec87: fn_0052ec87(c); return true;
    case 0x52ec89: fn_0052ec89(c); return true;
    case 0x52ec9a: fn_0052ec9a(c); return true;
    case 0x52eca1: fn_0052eca1(c); return true;
    case 0x52eca8: fn_0052eca8(c); return true;
    case 0x52ecab: fn_0052ecab(c); return true;
    case 0x52ecb5: fn_0052ecb5(c); return true;
    case 0x52ecbc: fn_0052ecbc(c); return true;
    case 0x52ecc0: fn_0052ecc0(c); return true;
    case 0x52ecc8: fn_0052ecc8(c); return true;
    case 0x52ecca: fn_0052ecca(c); return true;
    case 0x52ecce: fn_0052ecce(c); return true;
    case 0x52ecdd: fn_0052ecdd(c); return true;
    case 0x52ece4: fn_0052ece4(c); return true;
    case 0x52eceb: fn_0052eceb(c); return true;
    case 0x52ecf3: fn_0052ecf3(c); return true;
    case 0x52ed10: fn_0052ed10(c); return true;
    case 0x52ed30: fn_0052ed30(c); return true;
    case 0x52ed70: fn_0052ed70(c); return true;
    case 0x52ed77: fn_0052ed77(c); return true;
    case 0x52eddd: fn_0052eddd(c); return true;
    case 0x52edf3: fn_0052edf3(c); return true;
    case 0x52ee08: fn_0052ee08(c); return true;
    case 0x52ee0c: fn_0052ee0c(c); return true;
    case 0x52ee0e: fn_0052ee0e(c); return true;
    case 0x52ee25: fn_0052ee25(c); return true;
    case 0x52ee4a: fn_0052ee4a(c); return true;
    case 0x52ee4f: fn_0052ee4f(c); return true;
    case 0x52ee51: fn_0052ee51(c); return true;
    case 0x52eee1: fn_0052eee1(c); return true;
    case 0x52eee6: fn_0052eee6(c); return true;
    case 0x52eee8: fn_0052eee8(c); return true;
    case 0x52eef8: fn_0052eef8(c); return true;
    case 0x52ef3b: fn_0052ef3b(c); return true;
    case 0x52ef4e: fn_0052ef4e(c); return true;
    case 0x52ef5d: fn_0052ef5d(c); return true;
    case 0x52ef5f: fn_0052ef5f(c); return true;
    case 0x52ef61: fn_0052ef61(c); return true;
    case 0x52ef71: fn_0052ef71(c); return true;
    case 0x52ef7c: fn_0052ef7c(c); return true;
    case 0x52ef83: fn_0052ef83(c); return true;
    case 0x52ef89: fn_0052ef89(c); return true;
    case 0x52ef95: fn_0052ef95(c); return true;
    case 0x52ef99: fn_0052ef99(c); return true;
    case 0x52efa0: fn_0052efa0(c); return true;
    case 0x52efb3: fn_0052efb3(c); return true;
    case 0x52efba: fn_0052efba(c); return true;
    case 0x52efbc: fn_0052efbc(c); return true;
    case 0x52efbe: fn_0052efbe(c); return true;
    case 0x52efc6: fn_0052efc6(c); return true;
    case 0x52efd2: fn_0052efd2(c); return true;
    case 0x52efe8: fn_0052efe8(c); return true;
    case 0x52f002: fn_0052f002(c); return true;
    case 0x52f008: fn_0052f008(c); return true;
    case 0x52f020: fn_0052f020(c); return true;
    case 0x52f040: fn_0052f040(c); return true;
    case 0x52f068: fn_0052f068(c); return true;
    case 0x52f08d: fn_0052f08d(c); return true;
    case 0x52f0b0: fn_0052f0b0(c); return true;
    case 0x52f0de: fn_0052f0de(c); return true;
    case 0x52f11c: fn_0052f11c(c); return true;
    case 0x52f159: fn_0052f159(c); return true;
    case 0x52f198: fn_0052f198(c); return true;
    case 0x52f1d8: fn_0052f1d8(c); return true;
    case 0x52f215: fn_0052f215(c); return true;
    case 0x52f254: fn_0052f254(c); return true;
    case 0x52f292: fn_0052f292(c); return true;
    case 0x52f2d1: fn_0052f2d1(c); return true;
    case 0x52f310: fn_0052f310(c); return true;
    case 0x52f340: fn_0052f340(c); return true;
    case 0x52f353: fn_0052f353(c); return true;
    case 0x52f35f: fn_0052f35f(c); return true;
    case 0x52f372: fn_0052f372(c); return true;
    case 0x52f37d: fn_0052f37d(c); return true;
    case 0x52f388: fn_0052f388(c); return true;
    case 0x52f390: fn_0052f390(c); return true;
    case 0x52f3be: fn_0052f3be(c); return true;
    case 0x52f3fc: fn_0052f3fc(c); return true;
    case 0x52f439: fn_0052f439(c); return true;
    case 0x52f478: fn_0052f478(c); return true;
    case 0x52f4b8: fn_0052f4b8(c); return true;
    case 0x52f4f5: fn_0052f4f5(c); return true;
    case 0x52f534: fn_0052f534(c); return true;
    case 0x52f572: fn_0052f572(c); return true;
    case 0x52f5b1: fn_0052f5b1(c); return true;
    case 0x52f5f0: fn_0052f5f0(c); return true;
    case 0x52f62e: fn_0052f62e(c); return true;
    case 0x52f66b: fn_0052f66b(c); return true;
    case 0x52f690: fn_0052f690(c); return true;
    case 0x52f6be: fn_0052f6be(c); return true;
    case 0x52f6fc: fn_0052f6fc(c); return true;
    case 0x52f739: fn_0052f739(c); return true;
    case 0x52f778: fn_0052f778(c); return true;
    case 0x52f7b8: fn_0052f7b8(c); return true;
    case 0x52f7f5: fn_0052f7f5(c); return true;
    case 0x52f834: fn_0052f834(c); return true;
    case 0x52f872: fn_0052f872(c); return true;
    case 0x52f8b1: fn_0052f8b1(c); return true;
    case 0x52f8f0: fn_0052f8f0(c); return true;
    case 0x52f92e: fn_0052f92e(c); return true;
    case 0x52f96b: fn_0052f96b(c); return true;
    case 0x52f9ac: fn_0052f9ac(c); return true;
    case 0x52f9ea: fn_0052f9ea(c); return true;
    case 0x52fa27: fn_0052fa27(c); return true;
    case 0x52fa66: fn_0052fa66(c); return true;
    case 0x52faa6: fn_0052faa6(c); return true;
    case 0x52fae3: fn_0052fae3(c); return true;
    case 0x52fb22: fn_0052fb22(c); return true;
    case 0x52fb60: fn_0052fb60(c); return true;
    case 0x52fb9f: fn_0052fb9f(c); return true;
    case 0x52fbde: fn_0052fbde(c); return true;
    case 0x52fc27: fn_0052fc27(c); return true;
    case 0x52fc30: fn_0052fc30(c); return true;
    case 0x52fc6d: fn_0052fc6d(c); return true;
    case 0x52fcc0: fn_0052fcc0(c); return true;
    case 0x52fce0: fn_0052fce0(c); return true;
    case 0x52fd0a: fn_0052fd0a(c); return true;
    case 0x52fd0f: fn_0052fd0f(c); return true;
    case 0x52fd11: fn_0052fd11(c); return true;
    case 0x52fd1f: fn_0052fd1f(c); return true;
    case 0x52fd26: fn_0052fd26(c); return true;
    case 0x52fd2d: fn_0052fd2d(c); return true;
    case 0x52fd36: fn_0052fd36(c); return true;
    case 0x52fd3e: fn_0052fd3e(c); return true;
    case 0x52fd5d: fn_0052fd5d(c); return true;
    case 0x52fd5f: fn_0052fd5f(c); return true;
    case 0x52fd64: fn_0052fd64(c); return true;
    case 0x52fd69: fn_0052fd69(c); return true;
    case 0x52fd6e: fn_0052fd6e(c); return true;
    case 0x52fd7a: fn_0052fd7a(c); return true;
    case 0x52fd90: fn_0052fd90(c); return true;
    case 0x52fdb3: fn_0052fdb3(c); return true;
    case 0x52fdd2: fn_0052fdd2(c); return true;
    case 0x52fdd4: fn_0052fdd4(c); return true;
    case 0x52fde3: fn_0052fde3(c); return true;
    case 0x52fdf0: fn_0052fdf0(c); return true;
    case 0x52fdf7: fn_0052fdf7(c); return true;
    case 0x52fe00: fn_0052fe00(c); return true;
    case 0x52fe08: fn_0052fe08(c); return true;
    case 0x52fe20: fn_0052fe20(c); return true;
    case 0x52fe2f: fn_0052fe2f(c); return true;
    case 0x52fe3e: fn_0052fe3e(c); return true;
    case 0x52fe42: fn_0052fe42(c); return true;
    case 0x52fe50: fn_0052fe50(c); return true;
    case 0x52fe5d: fn_0052fe5d(c); return true;
    case 0x52fe69: fn_0052fe69(c); return true;
    case 0x52fe70: fn_0052fe70(c); return true;
    case 0x52fe95: fn_0052fe95(c); return true;
    case 0x52febf: fn_0052febf(c); return true;
    case 0x52fec5: fn_0052fec5(c); return true;
    case 0x52fec9: fn_0052fec9(c); return true;
    case 0x52fecd: fn_0052fecd(c); return true;
    case 0x52fed5: fn_0052fed5(c); return true;
    case 0x52fed8: fn_0052fed8(c); return true;
    case 0x52fedf: fn_0052fedf(c); return true;
    case 0x52fee5: fn_0052fee5(c); return true;
    case 0x52fee9: fn_0052fee9(c); return true;
    case 0x52feed: fn_0052feed(c); return true;
    case 0x52fef5: fn_0052fef5(c); return true;
    case 0x52fef8: fn_0052fef8(c); return true;
    case 0x52feff: fn_0052feff(c); return true;
    case 0x52ff05: fn_0052ff05(c); return true;
    case 0x52ff09: fn_0052ff09(c); return true;
    case 0x52ff0d: fn_0052ff0d(c); return true;
    case 0x52ff15: fn_0052ff15(c); return true;
    case 0x52ff18: fn_0052ff18(c); return true;
    case 0x52ff1f: fn_0052ff1f(c); return true;
    case 0x52ff25: fn_0052ff25(c); return true;
    case 0x52ff29: fn_0052ff29(c); return true;
    case 0x52ff2d: fn_0052ff2d(c); return true;
    case 0x52ff35: fn_0052ff35(c); return true;
    case 0x52ff38: fn_0052ff38(c); return true;
    case 0x52ff60: fn_0052ff60(c); return true;
    case 0x52ff9d: fn_0052ff9d(c); return true;
    case 0x52ffa3: fn_0052ffa3(c); return true;
    case 0x52ffa7: fn_0052ffa7(c); return true;
    case 0x52ffab: fn_0052ffab(c); return true;
    case 0x52ffb3: fn_0052ffb3(c); return true;
    case 0x52ffb6: fn_0052ffb6(c); return true;
    case 0x52ffbd: fn_0052ffbd(c); return true;
    case 0x52ffc3: fn_0052ffc3(c); return true;
    case 0x52ffc7: fn_0052ffc7(c); return true;
    case 0x52ffcb: fn_0052ffcb(c); return true;
    case 0x52ffd3: fn_0052ffd3(c); return true;
    case 0x52ffd6: fn_0052ffd6(c); return true;
    case 0x52ffdd: fn_0052ffdd(c); return true;
    case 0x52ffe3: fn_0052ffe3(c); return true;
    case 0x52ffe7: fn_0052ffe7(c); return true;
    case 0x52ffeb: fn_0052ffeb(c); return true;
    case 0x52fff3: fn_0052fff3(c); return true;
    case 0x52fff6: fn_0052fff6(c); return true;
    case 0x52fffd: fn_0052fffd(c); return true;
    default: return false;
    }
}
