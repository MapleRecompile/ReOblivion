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
__attribute__((noinline)) void fn_00407711(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51f4u);  /* 00407711 MOV ECX,dword ptr [0xad51f4] */
    c->r[1] = rd32((c->r[1] + 0x208u));  /* 00407717 MOV ECX,dword ptr [ECX + 0x208] */
    {   /* 0040771d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407722 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407727 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407729 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040772b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040772d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040772f CALL 0x6f8e60 */
        c->r[4] -= 4; wr32(c->r[4], 0x407734u);
        recomp_call(c, 0x6f8e60u);
    }
    c->eip = 0x40772fu; recomp_jump(c, 0x407734u); return;
}
__attribute__((noinline)) void fn_00407734(X86 *RECOMP_CTX c) {
    {   /* 00407734 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407739 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40773eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x407739u; recomp_jump(c, 0x40773eu); return;
}
__attribute__((noinline)) void fn_0040773e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040773e MOV ESI,EAX */
    {   /* 00407740 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00407743 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 00407747 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x10u));  /* 00407749 MOV dword ptr [ESP + 0x28],0x10 */
    if (c->eflags_zf) { c->eip = 0x407751u; recomp_jump(c, 0x40776bu); return; }  /* 00407751 JE 0x40776b */
    c->eip = 0x407751u; recomp_jump(c, 0x407753u); return;
}
__attribute__((noinline)) void fn_00407753(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00407753 MOV ECX,ESI */
    {   /* 00407755 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40775au);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x407755u; recomp_jump(c, 0x40775au); return;
}
__attribute__((noinline)) void fn_0040775a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9eb78cu));  /* 0040775a MOV dword ptr [ESI],0x9eb78c */
    wr16((c->r[6] + 0x100u), (uint16_t)(0x8u));  /* 00407760 MOV word ptr [ESI + 0x100],0x8 */
    c->eip = 0x407769u; recomp_jump(c, 0x40776du); return;  /* 00407769 JMP 0x40776d */
}
__attribute__((noinline)) void fn_0040776b(X86 *RECOMP_CTX c) {
    {   /* 0040776b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40776bu; recomp_jump(c, 0x40776du); return;
}
__attribute__((noinline)) void fn_0040776d(X86 *RECOMP_CTX c) {
    {   /* 0040776d AND byte ptr [ESI + 0x100],0xc7 */
        uint32_t ad_ = (c->r[6] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xc7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xad51f4u);  /* 00407774 MOV ECX,dword ptr [0xad51f4] */
    {   /* 0040777a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0040777b MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0040777f CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x407784u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x40777fu; recomp_jump(c, 0x407784u); return;
}
__attribute__((noinline)) void fn_00407784(X86 *RECOMP_CTX c) {
    {   /* 00407784 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407789 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40778eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x407789u; recomp_jump(c, 0x40778eu); return;
}
__attribute__((noinline)) void fn_0040778e(X86 *RECOMP_CTX c) {
    {   /* 0040778e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00407791 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00407795 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x11u));  /* 00407797 MOV dword ptr [ESP + 0x28],0x11 */
    if (c->eflags_zf) { c->eip = 0x40779fu; recomp_jump(c, 0x4077aau); return; }  /* 0040779f JE 0x4077aa */
    c->eip = 0x40779fu; recomp_jump(c, 0x4077a1u); return;
}
__attribute__((noinline)) void fn_004077a1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004077a1 MOV ECX,EAX */
    {   /* 004077a3 CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4077a8u);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x4077a3u; recomp_jump(c, 0x4077a8u); return;
}
__attribute__((noinline)) void fn_004077a8(X86 *RECOMP_CTX c) {
    c->eip = 0x4077a8u; recomp_jump(c, 0x4077acu); return;  /* 004077a8 JMP 0x4077ac */
}
__attribute__((noinline)) void fn_004077aa(X86 *RECOMP_CTX c) {
    {   /* 004077aa XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4077aau; recomp_jump(c, 0x4077acu); return;
}
__attribute__((noinline)) void fn_004077ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xacf814u);  /* 004077ac MOV ECX,dword ptr [0xacf814] */
    c->r[3] = rd32((c->r[0] + 0x13cu));  /* 004077b2 MOV EBX,dword ptr [EAX + 0x13c] */
    c->r[2] = (c->r[0] + 0x128u);  /* 004077b8 LEA EDX,dword ptr [EAX + 0x128] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 004077be MOV dword ptr [EDX],ECX */
    c->r[1] = rd32(0xacf818u);  /* 004077c0 MOV ECX,dword ptr [0xacf818] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 004077c6 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32(0xacf81cu);  /* 004077c9 MOV ECX,dword ptr [0xacf81c] */
    {   /* 004077cf INC EBX */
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
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 004077d0 MOV dword ptr [EDX + 0x8],ECX */
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[3]));  /* 004077d3 MOV dword ptr [EAX + 0x13c],EBX */
    c->r[1] = rd32(0xad51f4u);  /* 004077d9 MOV ECX,dword ptr [0xad51f4] */
    {   /* 004077df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 004077e0 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 004077e4 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4077e9u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x4077e4u; recomp_jump(c, 0x4077e9u); return;
}
__attribute__((noinline)) void fn_004077e9(X86 *RECOMP_CTX c) {
    {   /* 004077e9 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077ee CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4077f3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4077eeu; recomp_jump(c, 0x4077f3u); return;
}
__attribute__((noinline)) void fn_004077f3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004077f3 MOV ESI,EAX */
    {   /* 004077f5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004077f8 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 004077fc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x12u));  /* 004077fe MOV dword ptr [ESP + 0x28],0x12 */
    if (c->eflags_zf) { c->eip = 0x407806u; recomp_jump(c, 0x407820u); return; }  /* 00407806 JE 0x407820 */
    c->eip = 0x407806u; recomp_jump(c, 0x407808u); return;
}
__attribute__((noinline)) void fn_00407808(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00407808 MOV ECX,ESI */
    {   /* 0040780a CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40780fu);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x40780au; recomp_jump(c, 0x40780fu); return;
}
__attribute__((noinline)) void fn_0040780f(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9eb83cu));  /* 0040780f MOV dword ptr [ESI],0x9eb83c */
    wr16((c->r[6] + 0x100u), (uint16_t)(0xfu));  /* 00407815 MOV word ptr [ESI + 0x100],0xf */
    c->eip = 0x40781eu; recomp_jump(c, 0x407822u); return;  /* 0040781e JMP 0x407822 */
}
__attribute__((noinline)) void fn_00407820(X86 *RECOMP_CTX c) {
    {   /* 00407820 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407820u; recomp_jump(c, 0x407822u); return;
}
__attribute__((noinline)) void fn_00407822(X86 *RECOMP_CTX c) {
    {   /* 00407822 AND byte ptr [ESI + 0x100],0xfc */
        uint32_t ad_ = (c->r[6] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfcu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xad51f4u);  /* 00407829 MOV ECX,dword ptr [0xad51f4] */
    {   /* 0040782f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 00407830 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 00407834 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x407839u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x407834u; recomp_jump(c, 0x407839u); return;
}
__attribute__((noinline)) void fn_00407839(X86 *RECOMP_CTX c) {
    {   /* 00407839 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040783e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407843u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x40783eu; recomp_jump(c, 0x407843u); return;
}
__attribute__((noinline)) void fn_00407843(X86 *RECOMP_CTX c) {
    {   /* 00407843 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00407846 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0040784a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x13u));  /* 0040784c MOV dword ptr [ESP + 0x28],0x13 */
    if (c->eflags_zf) { c->eip = 0x407854u; recomp_jump(c, 0x407861u); return; }  /* 00407854 JE 0x407861 */
    c->eip = 0x407854u; recomp_jump(c, 0x407856u); return;
}
__attribute__((noinline)) void fn_00407856(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00407856 MOV ECX,EAX */
    {   /* 00407858 CALL 0x6fa150 */
        c->r[4] -= 4; wr32(c->r[4], 0x40785du);
        recomp_call(c, 0x6fa150u);
    }
    c->eip = 0x407858u; recomp_jump(c, 0x40785du); return;
}
__attribute__((noinline)) void fn_0040785d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040785d MOV ESI,EAX */
    c->eip = 0x40785fu; recomp_jump(c, 0x407863u); return;  /* 0040785f JMP 0x407863 */
}
__attribute__((noinline)) void fn_00407861(X86 *RECOMP_CTX c) {
    {   /* 00407861 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407861u; recomp_jump(c, 0x407863u); return;
}
__attribute__((noinline)) void fn_00407863(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad52e4u);  /* 00407863 MOV ECX,dword ptr [0xad52e4] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 00407869 MOV dword ptr [ESP + 0x28],EDI */
    {   /* 0040786d CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407872u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x40786du; recomp_jump(c, 0x407872u); return;
}
__attribute__((noinline)) void fn_00407872(X86 *RECOMP_CTX c) {
    {   /* 00407872 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00407873 MOV ECX,ESI */
    {   /* 00407875 CALL 0x405130 */
        c->r[4] -= 4; wr32(c->r[4], 0x40787au);
        recomp_call(c, 0x405130u);
    }
    c->eip = 0x407875u; recomp_jump(c, 0x40787au); return;
}
__attribute__((noinline)) void fn_0040787a(X86 *RECOMP_CTX c) {
    {   /* 0040787a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0040787c MOV ECX,ESI */
    {   /* 0040787e CALL 0x405280 */
        c->r[4] -= 4; wr32(c->r[4], 0x407883u);
        recomp_call(c, 0x405280u);
    }
    c->eip = 0x40787eu; recomp_jump(c, 0x407883u); return;
}
__attribute__((noinline)) void fn_00407883(X86 *RECOMP_CTX c) {
    {   /* 00407883 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00407885 MOV ECX,ESI */
    {   /* 00407887 CALL 0x4051f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40788cu);
        recomp_call(c, 0x4051f0u);
    }
    c->eip = 0x407887u; recomp_jump(c, 0x40788cu); return;
}
__attribute__((noinline)) void fn_0040788c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51f4u);  /* 0040788c MOV ECX,dword ptr [0xad51f4] */
    {   /* 00407892 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407893 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x407898u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x407893u; recomp_jump(c, 0x407898u); return;
}
__attribute__((noinline)) void fn_00407898(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51f4u);  /* 00407898 MOV ECX,dword ptr [0xad51f4] */
    {   /* 0040789e CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4078a3u);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x40789eu; recomp_jump(c, 0x4078a3u); return;
}
__attribute__((noinline)) void fn_004078a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51f4u);  /* 004078a3 MOV ECX,dword ptr [0xad51f4] */
    {   /* 004078a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004078ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004078ad CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x4078b2u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x4078adu; recomp_jump(c, 0x4078b2u); return;
}
__attribute__((noinline)) void fn_004078b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004078b2 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 004078b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004078b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004078b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004078b9 MOV dword ptr FS:[0x0],ECX */
    {   /* 004078c0 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004078c3 RET */
}
__attribute__((noinline)) void fn_004078d0(X86 *RECOMP_CTX c) {
    {   /* 004078d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004078d2 PUSH 0x975023 */
        uint32_t v_ = 0x975023u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004078d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004078dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004078de MOV dword ptr FS:[0x0],ESP */
    {   /* 004078e5 SUB ESP,0x34 */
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
    {   /* 004078e8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004078e9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004078ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004078eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004078ec MOV EDI,ECX */
    c->r[1] = rd32(0xad51b0u);  /* 004078ee MOV ECX,dword ptr [0xad51b0] */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 004078f4 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 004078f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 004078f9 MOV dword ptr [ESP + 0x2c],EDI */
    if (c->eflags_zf) { c->eip = 0x4078fdu; recomp_jump(c, 0x40791fu); return; }  /* 004078fd JE 0x40791f */
    c->eip = 0x4078fdu; recomp_jump(c, 0x4078ffu); return;
}
__attribute__((noinline)) void fn_004078ff(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x24u)));  /* 004078ff MOVSX EAX,byte ptr [EAX + 0x24] */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 00407903 SHR EAX,0x1 */
    {   /* 00407905 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407907u; recomp_jump(c, 0x407985u); return; }  /* 00407907 JE 0x407985 */
    c->eip = 0x407907u; recomp_jump(c, 0x407909u); return;
}
__attribute__((noinline)) void fn_00407909(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad52dcu);  /* 00407909 MOV EDX,dword ptr [0xad52dc] */
    c->r[0] = rd32((c->r[2] + 0x280u));  /* 0040790f MOV EAX,dword ptr [EDX + 0x280] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 00407915 MOV ECX,dword ptr [ECX + 0x58] */
    {   /* 00407918 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040791a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040791c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40791du; recomp_jump(c, 0x407946u); return;  /* 0040791d JMP 0x407946 */
}
__attribute__((noinline)) void fn_0040791f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad84c0u);  /* 0040791f MOV EAX,dword ptr [0xad84c0] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00407924 MOV ECX,dword ptr [ECX + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 00407927 SHR EAX,0x1 */
    {   /* 00407929 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040792a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040792b CALL 0x47ae10 */
        c->r[4] -= 4; wr32(c->r[4], 0x407930u);
        recomp_call(c, 0x47ae10u);
    }
    c->eip = 0x40792bu; recomp_jump(c, 0x407930u); return;
}
__attribute__((noinline)) void fn_00407930(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad52dcu);  /* 00407930 MOV EDX,dword ptr [0xad52dc] */
    c->r[1] = rd32((c->r[2] + 0x280u));  /* 00407936 MOV ECX,dword ptr [EDX + 0x280] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0040793c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0040793f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407941 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407943 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00407944 MOV ECX,EAX */
    c->eip = 0x407944u; recomp_jump(c, 0x407946u); return;
}
__attribute__((noinline)) void fn_00407946(X86 *RECOMP_CTX c) {
    {   /* 00407946 CALL 0x493140 */
        c->r[4] -= 4; wr32(c->r[4], 0x40794bu);
        recomp_call(c, 0x493140u);
    }
    c->eip = 0x407946u; recomp_jump(c, 0x40794bu); return;
}
__attribute__((noinline)) void fn_0040794b(X86 *RECOMP_CTX c) {
    {   /* 0040794b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040794d CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x407952u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x40794du; recomp_jump(c, 0x407952u); return;
}
__attribute__((noinline)) void fn_00407952(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407952 MOV ESI,EAX */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x2d0u))) & 0xffu);  /* 00407954 MOV BL,byte ptr [ESI + 0x2d0] */
    wr8((c->r[6] + 0x2d0u), (uint8_t)(0x1u));  /* 0040795a MOV byte ptr [ESI + 0x2d0],0x1 */
    c->r[0] = rd32(0xad52dcu);  /* 00407961 MOV EAX,dword ptr [0xad52dc] */
    c->r[1] = rd32(0xad51b0u);  /* 00407966 MOV ECX,dword ptr [0xad51b0] */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 0040796c MOV EAX,dword ptr [EAX + 0x280] */
    c->r[1] = rd32((c->r[1] + 0x54u));  /* 00407972 MOV ECX,dword ptr [ECX + 0x54] */
    {   /* 00407975 ADD ESP,0x4 */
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
    {   /* 00407978 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407979 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040797a CALL 0x496f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x40797fu);
        recomp_call(c, 0x496f50u);
    }
    c->eip = 0x40797au; recomp_jump(c, 0x40797fu); return;
}
__attribute__((noinline)) void fn_0040797f(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x2d0u), (uint8_t)((uint8_t)c->r[3]));  /* 0040797f MOV byte ptr [ESI + 0x2d0],BL */
    c->eip = 0x40797fu; recomp_jump(c, 0x407985u); return;
}
__attribute__((noinline)) void fn_00407985(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8018u);  /* 00407985 MOV EAX,dword ptr [0xae8018] */
    {   /* 0040798a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40798cu; recomp_jump(c, 0x4079a7u); return; }  /* 0040798c JE 0x4079a7 */
    c->eip = 0x40798cu; recomp_jump(c, 0x40798eu); return;
}
__attribute__((noinline)) void fn_0040798e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x1b0u))) & 0xffu);  /* 0040798e MOV CL,byte ptr [EAX + 0x1b0] */
    {   /* 00407994 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407996u; recomp_jump(c, 0x40799du); return; }  /* 00407996 JE 0x40799d */
    c->eip = 0x407996u; recomp_jump(c, 0x407998u); return;
}
__attribute__((noinline)) void fn_00407998(X86 *RECOMP_CTX c) {
    {   /* 00407998 CALL 0x6f35a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40799du);
        recomp_call(c, 0x6f35a0u);
    }
    c->eip = 0x407998u; recomp_jump(c, 0x40799du); return;
}
__attribute__((noinline)) void fn_0040799d(X86 *RECOMP_CTX c) {
    {   /* 0040799d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040799f CALL 0x4044a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4079a4u);
        recomp_call(c, 0x4044a0u);
    }
    c->eip = 0x40799fu; recomp_jump(c, 0x4079a4u); return;
}
__attribute__((noinline)) void fn_004079a4(X86 *RECOMP_CTX c) {
    {   /* 004079a4 ADD ESP,0x4 */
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
    c->eip = 0x4079a4u; recomp_jump(c, 0x4079a7u); return;
}
__attribute__((noinline)) void fn_004079a7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004079a7 MOV ECX,EDI */
    {   /* 004079a9 CALL 0x406350 */
        c->r[4] -= 4; wr32(c->r[4], 0x4079aeu);
        recomp_call(c, 0x406350u);
    }
    c->eip = 0x4079a9u; recomp_jump(c, 0x4079aeu); return;
}
__attribute__((noinline)) void fn_004079ae(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xad52dcu);  /* 004079ae MOV EBX,dword ptr [0xad52dc] */
    c->r[2] = rd32((c->r[3] + 0x288u));  /* 004079b4 MOV EDX,dword ptr [EBX + 0x288] */
    c->r[5] = rd32(0xae8000u);  /* 004079ba MOV EBP,dword ptr [0xae8000] */
    c->r[1] = rd32(0xad51d4u);  /* 004079c0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004079c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 004079c8 MOV dword ptr [ESP + 0x2c],EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 004079cc MOV dword ptr [ESP + 0x24],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 004079d0 MOV dword ptr [ESP + 0x20],EBP */
    {   /* 004079d4 CALL 0x64cca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4079d9u);
        recomp_call(c, 0x64cca0u);
    }
    c->eip = 0x4079d4u; recomp_jump(c, 0x4079d9u); return;
}
__attribute__((noinline)) void fn_004079d9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x100u))) & 0xffu);  /* 004079d9 MOV CL,byte ptr [EAX + 0x100] */
    {   /* 004079df AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004079e2 MOV dword ptr [ESP + 0x24],EAX */
    wr8((c->r[4] + 0x12u), (uint8_t)((uint8_t)c->r[1]));  /* 004079e6 MOV byte ptr [ESP + 0x12],CL */
    if (!c->eflags_zf) { c->eip = 0x4079eau; recomp_jump(c, 0x4079f3u); return; }  /* 004079ea JNE 0x4079f3 */
    c->eip = 0x4079eau; recomp_jump(c, 0x4079ecu); return;
}
__attribute__((noinline)) void fn_004079ec(X86 *RECOMP_CTX c) {
    {   /* 004079ec OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4079ecu; recomp_jump(c, 0x4079f3u); return;
}
__attribute__((noinline)) void fn_004079f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad52dcu);  /* 004079f3 MOV EAX,dword ptr [0xad52dc] */
    {   /* 004079f8 CMP word ptr [EAX + 0x20a],0x0 */
        uint32_t ad_ = (c->r[0] + 0x20au);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x407a00u; recomp_jump(c, 0x407a06u); return; }  /* 00407a00 JA 0x407a06 */
    c->eip = 0x407a00u; recomp_jump(c, 0x407a02u); return;
}
__attribute__((noinline)) void fn_00407a02(X86 *RECOMP_CTX c) {
    {   /* 00407a02 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407a04u; recomp_jump(c, 0x407a0eu); return;  /* 00407a04 JMP 0x407a0e */
}
__attribute__((noinline)) void fn_00407a06(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x204u));  /* 00407a06 MOV EAX,dword ptr [EAX + 0x204] */
    c->r[0] = rd32(c->r[0]);  /* 00407a0c MOV EAX,dword ptr [EAX] */
    c->eip = 0x407a0cu; recomp_jump(c, 0x407a0eu); return;
}
__attribute__((noinline)) void fn_00407a0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad52b0u);  /* 00407a0e MOV ECX,dword ptr [0xad52b0] */
    {   /* 00407a14 ADD EAX,0x13c */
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
    c->r[2] = rd32(c->r[0]);  /* 00407a19 MOV EDX,dword ptr [EAX] */
    {   /* 00407a1b ADD ECX,0x13c */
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00407a21 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00407a23 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00407a26 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00407a29 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00407a2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 00407a2e MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = rd32(0xad52b0u);  /* 00407a31 MOV ECX,dword ptr [0xad52b0] */
    {   /* 00407a37 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407a39 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x407a3eu);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x407a39u; recomp_jump(c, 0x407a3eu); return;
}
__attribute__((noinline)) void fn_00407a3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad52dcu);  /* 00407a3e MOV EAX,dword ptr [0xad52dc] */
    {   /* 00407a43 CMP word ptr [EAX + 0x20a],0x0 */
        uint32_t ad_ = (c->r[0] + 0x20au);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x407a4bu; recomp_jump(c, 0x407a51u); return; }  /* 00407a4b JA 0x407a51 */
    c->eip = 0x407a4bu; recomp_jump(c, 0x407a4du); return;
}
__attribute__((noinline)) void fn_00407a4d(X86 *RECOMP_CTX c) {
    {   /* 00407a4d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407a4fu; recomp_jump(c, 0x407a59u); return;  /* 00407a4f JMP 0x407a59 */
}
__attribute__((noinline)) void fn_00407a51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x204u));  /* 00407a51 MOV ECX,dword ptr [EAX + 0x204] */
    c->r[0] = rd32(c->r[1]);  /* 00407a57 MOV EAX,dword ptr [ECX] */
    c->eip = 0x407a57u; recomp_jump(c, 0x407a59u); return;
}
__attribute__((noinline)) void fn_00407a59(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51e8u);  /* 00407a59 MOV EDX,dword ptr [0xad51e8] */
    {   /* 00407a5f ADD EAX,0x13c */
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
    c->r[1] = rd32(c->r[0]);  /* 00407a64 MOV ECX,dword ptr [EAX] */
    {   /* 00407a66 ADD EDX,0x13c */
        uint32_t a_ = c->r[2], b_ = 0x13cu;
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
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00407a6c MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00407a6e MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00407a71 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00407a74 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00407a77 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00407a79 MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32(0xad51e8u);  /* 00407a7c MOV ECX,dword ptr [0xad51e8] */
    {   /* 00407a82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407a84 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x407a89u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x407a84u; recomp_jump(c, 0x407a89u); return;
}
__attribute__((noinline)) void fn_00407a89(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad9178u);  /* 00407a89 MOV EDX,dword ptr [0xad9178] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xb4f239u)) & 0xffu);  /* 00407a8f MOV CL,byte ptr [0xb4f239] */
    {   /* 00407a95 CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_sf == c->eflags_of) ? 1u : 0u) & 0xffu);  /* 00407a98 SETGE AL */
    {   /* 00407a9b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407a9d TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 00407a9f MOV ECX,dword ptr [ESP + 0x54] */
    wr8((c->r[4] + 0x11u), (uint8_t)((uint8_t)c->r[0]));  /* 00407aa3 MOV byte ptr [ESP + 0x11],AL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00407aa7 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x407aabu; recomp_jump(c, 0x407caau); return; }  /* 00407aab JE 0x407caa */
    c->eip = 0x407aabu; recomp_jump(c, 0x407ab1u); return;
}
__attribute__((noinline)) void fn_00407ab1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 00407ab1 MOV ECX,dword ptr [0xb4f248] */
    {   /* 00407ab7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407ab9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407aba CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x407abfu);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x407abau; recomp_jump(c, 0x407abfu); return;
}
__attribute__((noinline)) void fn_00407abf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00407abf MOV EDI,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 00407ac1 MOV AL,byte ptr [ESP + 0x11] */
    {   /* 00407ac5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00407ac7 MOV dword ptr [ESP + 0x14],EDI */
    if (!c->eflags_zf) { c->eip = 0x407acbu; recomp_jump(c, 0x407cb2u); return; }  /* 00407acb JNE 0x407cb2 */
    c->eip = 0x407acbu; recomp_jump(c, 0x407ad1u); return;
}
__attribute__((noinline)) void fn_00407ad1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00407ad1 MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 00407ad4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407ad6u; recomp_jump(c, 0x407ae1u); return; }  /* 00407ad6 JE 0x407ae1 */
    c->eip = 0x407ad6u; recomp_jump(c, 0x407ad8u); return;
}
__attribute__((noinline)) void fn_00407ad8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00407ad8 MOV EAX,dword ptr [ECX] */
    {   /* 00407ada CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407addu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407adau; recomp_jump(c, 0x407addu); return;
}
__attribute__((noinline)) void fn_00407add(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407add MOV ESI,EAX */
    c->eip = 0x407adfu; recomp_jump(c, 0x407ae3u); return;  /* 00407adf JMP 0x407ae3 */
}
__attribute__((noinline)) void fn_00407ae1(X86 *RECOMP_CTX c) {
    {   /* 00407ae1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407ae1u; recomp_jump(c, 0x407ae3u); return;
}
__attribute__((noinline)) void fn_00407ae3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00407ae3 MOV ECX,EBP */
    {   /* 00407ae5 CALL 0x6f30d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407aeau);
        recomp_call(c, 0x6f30d0u);
    }
    c->eip = 0x407ae5u; recomp_jump(c, 0x407aeau); return;
}
__attribute__((noinline)) void fn_00407aea(X86 *RECOMP_CTX c) {
    {   /* 00407aea CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x407aecu; recomp_jump(c, 0x407b0fu); return; }  /* 00407aec JNE 0x407b0f */
    c->eip = 0x407aecu; recomp_jump(c, 0x407aeeu); return;
}
__attribute__((noinline)) void fn_00407aee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00407aee MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 00407af1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407af3u; recomp_jump(c, 0x407afeu); return; }  /* 00407af3 JE 0x407afe */
    c->eip = 0x407af3u; recomp_jump(c, 0x407af5u); return;
}
__attribute__((noinline)) void fn_00407af5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00407af5 MOV EDX,dword ptr [ECX] */
    {   /* 00407af7 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x407afau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407af7u; recomp_jump(c, 0x407afau); return;
}
__attribute__((noinline)) void fn_00407afa(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407afa MOV ESI,EAX */
    c->eip = 0x407afcu; recomp_jump(c, 0x407b00u); return;  /* 00407afc JMP 0x407b00 */
}
__attribute__((noinline)) void fn_00407afe(X86 *RECOMP_CTX c) {
    {   /* 00407afe XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407afeu; recomp_jump(c, 0x407b00u); return;
}
__attribute__((noinline)) void fn_00407b00(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00407b00 MOV ECX,EBP */
    {   /* 00407b02 CALL 0x6f30f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407b07u);
        recomp_call(c, 0x6f30f0u);
    }
    c->eip = 0x407b02u; recomp_jump(c, 0x407b07u); return;
}
__attribute__((noinline)) void fn_00407b07(X86 *RECOMP_CTX c) {
    {   /* 00407b07 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x407b09u; recomp_jump(c, 0x407c99u); return; }  /* 00407b09 JE 0x407c99 */
    c->eip = 0x407b09u; recomp_jump(c, 0x407b0fu); return;
}
__attribute__((noinline)) void fn_00407b0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00407b0f MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 00407b12 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407b14u; recomp_jump(c, 0x407b1fu); return; }  /* 00407b14 JE 0x407b1f */
    c->eip = 0x407b14u; recomp_jump(c, 0x407b16u); return;
}
__attribute__((noinline)) void fn_00407b16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00407b16 MOV EAX,dword ptr [ECX] */
    {   /* 00407b18 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407b1bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407b18u; recomp_jump(c, 0x407b1bu); return;
}
__attribute__((noinline)) void fn_00407b1b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407b1b MOV ESI,EAX */
    c->eip = 0x407b1du; recomp_jump(c, 0x407b21u); return;  /* 00407b1d JMP 0x407b21 */
}
__attribute__((noinline)) void fn_00407b1f(X86 *RECOMP_CTX c) {
    {   /* 00407b1f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407b1fu; recomp_jump(c, 0x407b21u); return;
}
__attribute__((noinline)) void fn_00407b21(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00407b21 MOV ECX,EBP */
    {   /* 00407b23 CALL 0x6f30d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407b28u);
        recomp_call(c, 0x6f30d0u);
    }
    c->eip = 0x407b23u; recomp_jump(c, 0x407b28u); return;
}
__attribute__((noinline)) void fn_00407b28(X86 *RECOMP_CTX c) {
    {   /* 00407b28 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00407b2a MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00407b2e FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407b32u; recomp_jump(c, 0x407b3au); return; }  /* 00407b32 JGE 0x407b3a */
    c->eip = 0x407b32u; recomp_jump(c, 0x407b34u); return;
}
__attribute__((noinline)) void fn_00407b34(X86 *RECOMP_CTX c) {
    {   /* 00407b34 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407b34u; recomp_jump(c, 0x407b3au); return;
}
__attribute__((noinline)) void fn_00407b3a(X86 *RECOMP_CTX c) {
    {   /* 00407b3a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407b3c FMUL double ptr [0x9ebfc8] */
        double v_ = rdf64(0x9ebfc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00407b42 MOV dword ptr [ESP + 0x18],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00407b46 FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407b4au; recomp_jump(c, 0x407b52u); return; }  /* 00407b4a JGE 0x407b52 */
    c->eip = 0x407b4au; recomp_jump(c, 0x407b4cu); return;
}
__attribute__((noinline)) void fn_00407b4c(X86 *RECOMP_CTX c) {
    {   /* 00407b4c FADD double ptr [0x9ebfc0] */
        double v_ = rdf64(0x9ebfc0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407b4cu; recomp_jump(c, 0x407b52u); return;
}
__attribute__((noinline)) void fn_00407b52(X86 *RECOMP_CTX c) {
    {   /* 00407b52 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 00407b54 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00407b5a FNSTSW AX */
    {   /* 00407b5c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x407b5fu; recomp_jump(c, 0x407ba8u); return; }  /* 00407b5f JP 0x407ba8 */
    c->eip = 0x407b5fu; recomp_jump(c, 0x407b61u); return;
}
__attribute__((noinline)) void fn_00407b61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00407b61 MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 00407b64 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407b66u; recomp_jump(c, 0x407b71u); return; }  /* 00407b66 JE 0x407b71 */
    c->eip = 0x407b66u; recomp_jump(c, 0x407b68u); return;
}
__attribute__((noinline)) void fn_00407b68(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00407b68 MOV EDX,dword ptr [ECX] */
    {   /* 00407b6a CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407b6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407b6au; recomp_jump(c, 0x407b6du); return;
}
__attribute__((noinline)) void fn_00407b6d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407b6d MOV ESI,EAX */
    c->eip = 0x407b6fu; recomp_jump(c, 0x407b73u); return;  /* 00407b6f JMP 0x407b73 */
}
__attribute__((noinline)) void fn_00407b71(X86 *RECOMP_CTX c) {
    {   /* 00407b71 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407b71u; recomp_jump(c, 0x407b73u); return;
}
__attribute__((noinline)) void fn_00407b73(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00407b73 MOV ECX,EBP */
    {   /* 00407b75 CALL 0x6f30d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407b7au);
        recomp_call(c, 0x6f30d0u);
    }
    c->eip = 0x407b75u; recomp_jump(c, 0x407b7au); return;
}
__attribute__((noinline)) void fn_00407b7a(X86 *RECOMP_CTX c) {
    {   /* 00407b7a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00407b7c MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00407b80 FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407b84u; recomp_jump(c, 0x407b8cu); return; }  /* 00407b84 JGE 0x407b8c */
    c->eip = 0x407b84u; recomp_jump(c, 0x407b86u); return;
}
__attribute__((noinline)) void fn_00407b86(X86 *RECOMP_CTX c) {
    {   /* 00407b86 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407b86u; recomp_jump(c, 0x407b8cu); return;
}
__attribute__((noinline)) void fn_00407b8c(X86 *RECOMP_CTX c) {
    {   /* 00407b8c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407b8e FMUL double ptr [0x9ebfc8] */
        double v_ = rdf64(0x9ebfc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00407b94 MOV dword ptr [ESP + 0x18],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00407b98 FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407b9cu; recomp_jump(c, 0x407ba4u); return; }  /* 00407b9c JGE 0x407ba4 */
    c->eip = 0x407b9cu; recomp_jump(c, 0x407b9eu); return;
}
__attribute__((noinline)) void fn_00407b9e(X86 *RECOMP_CTX c) {
    {   /* 00407b9e FADD double ptr [0x9ebfc0] */
        double v_ = rdf64(0x9ebfc0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407b9eu; recomp_jump(c, 0x407ba4u); return;
}
__attribute__((noinline)) void fn_00407ba4(X86 *RECOMP_CTX c) {
    {   /* 00407ba4 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->eip = 0x407ba6u; recomp_jump(c, 0x407baeu); return;  /* 00407ba6 JMP 0x407bae */
}
__attribute__((noinline)) void fn_00407ba8(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 00407ba8 FLD double ptr [0x9ebfb8] */
    c->eip = 0x407ba8u; recomp_jump(c, 0x407baeu); return;
}
__attribute__((noinline)) void fn_00407bae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00407bae MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 00407bb1 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00407bb5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407bb7u; recomp_jump(c, 0x407bc2u); return; }  /* 00407bb7 JE 0x407bc2 */
    c->eip = 0x407bb7u; recomp_jump(c, 0x407bb9u); return;
}
__attribute__((noinline)) void fn_00407bb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00407bb9 MOV EAX,dword ptr [ECX] */
    {   /* 00407bbb CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x407bbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407bbbu; recomp_jump(c, 0x407bbeu); return;
}
__attribute__((noinline)) void fn_00407bbe(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407bbe MOV ESI,EAX */
    c->eip = 0x407bc0u; recomp_jump(c, 0x407bc4u); return;  /* 00407bc0 JMP 0x407bc4 */
}
__attribute__((noinline)) void fn_00407bc2(X86 *RECOMP_CTX c) {
    {   /* 00407bc2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407bc2u; recomp_jump(c, 0x407bc4u); return;
}
__attribute__((noinline)) void fn_00407bc4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00407bc4 MOV ECX,EBP */
    {   /* 00407bc6 CALL 0x6f30f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407bcbu);
        recomp_call(c, 0x6f30f0u);
    }
    c->eip = 0x407bc6u; recomp_jump(c, 0x407bcbu); return;
}
__attribute__((noinline)) void fn_00407bcb(X86 *RECOMP_CTX c) {
    {   /* 00407bcb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00407bcd MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 00407bd1 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407bd5u; recomp_jump(c, 0x407bddu); return; }  /* 00407bd5 JGE 0x407bdd */
    c->eip = 0x407bd5u; recomp_jump(c, 0x407bd7u); return;
}
__attribute__((noinline)) void fn_00407bd7(X86 *RECOMP_CTX c) {
    {   /* 00407bd7 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407bd7u; recomp_jump(c, 0x407bddu); return;
}
__attribute__((noinline)) void fn_00407bdd(X86 *RECOMP_CTX c) {
    {   /* 00407bdd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407bdf FMUL double ptr [0x9ebfc8] */
        double v_ = rdf64(0x9ebfc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 00407be5 MOV dword ptr [ESP + 0x30],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 00407be9 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407bedu; recomp_jump(c, 0x407bf5u); return; }  /* 00407bed JGE 0x407bf5 */
    c->eip = 0x407bedu; recomp_jump(c, 0x407befu); return;
}
__attribute__((noinline)) void fn_00407bef(X86 *RECOMP_CTX c) {
    {   /* 00407bef FADD double ptr [0x9ebfc0] */
        double v_ = rdf64(0x9ebfc0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407befu; recomp_jump(c, 0x407bf5u); return;
}
__attribute__((noinline)) void fn_00407bf5(X86 *RECOMP_CTX c) {
    {   /* 00407bf5 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 00407bf7 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00407bfd FNSTSW AX */
    {   /* 00407bff TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x407c02u; recomp_jump(c, 0x407c4bu); return; }  /* 00407c02 JP 0x407c4b */
    c->eip = 0x407c02u; recomp_jump(c, 0x407c04u); return;
}
__attribute__((noinline)) void fn_00407c04(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00407c04 MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 00407c07 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407c09u; recomp_jump(c, 0x407c14u); return; }  /* 00407c09 JE 0x407c14 */
    c->eip = 0x407c09u; recomp_jump(c, 0x407c0bu); return;
}
__attribute__((noinline)) void fn_00407c0b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00407c0b MOV EDX,dword ptr [ECX] */
    {   /* 00407c0d CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x407c10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407c0du; recomp_jump(c, 0x407c10u); return;
}
__attribute__((noinline)) void fn_00407c10(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00407c10 MOV ESI,EAX */
    c->eip = 0x407c12u; recomp_jump(c, 0x407c16u); return;  /* 00407c12 JMP 0x407c16 */
}
__attribute__((noinline)) void fn_00407c14(X86 *RECOMP_CTX c) {
    {   /* 00407c14 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x407c14u; recomp_jump(c, 0x407c16u); return;
}
__attribute__((noinline)) void fn_00407c16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00407c16 MOV ECX,EBP */
    {   /* 00407c18 CALL 0x6f30f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407c1du);
        recomp_call(c, 0x6f30f0u);
    }
    c->eip = 0x407c18u; recomp_jump(c, 0x407c1du); return;
}
__attribute__((noinline)) void fn_00407c1d(X86 *RECOMP_CTX c) {
    {   /* 00407c1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00407c1f MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 00407c23 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407c27u; recomp_jump(c, 0x407c2fu); return; }  /* 00407c27 JGE 0x407c2f */
    c->eip = 0x407c27u; recomp_jump(c, 0x407c29u); return;
}
__attribute__((noinline)) void fn_00407c29(X86 *RECOMP_CTX c) {
    {   /* 00407c29 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407c29u; recomp_jump(c, 0x407c2fu); return;
}
__attribute__((noinline)) void fn_00407c2f(X86 *RECOMP_CTX c) {
    {   /* 00407c2f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407c31 FMUL double ptr [0x9ebfc8] */
        double v_ = rdf64(0x9ebfc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 00407c37 MOV dword ptr [ESP + 0x30],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 00407c3b FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x407c3fu; recomp_jump(c, 0x407c47u); return; }  /* 00407c3f JGE 0x407c47 */
    c->eip = 0x407c3fu; recomp_jump(c, 0x407c41u); return;
}
__attribute__((noinline)) void fn_00407c41(X86 *RECOMP_CTX c) {
    {   /* 00407c41 FADD double ptr [0x9ebfc0] */
        double v_ = rdf64(0x9ebfc0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x407c41u; recomp_jump(c, 0x407c47u); return;
}
__attribute__((noinline)) void fn_00407c47(X86 *RECOMP_CTX c) {
    {   /* 00407c47 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->eip = 0x407c49u; recomp_jump(c, 0x407c51u); return;  /* 00407c49 JMP 0x407c51 */
}
__attribute__((noinline)) void fn_00407c4b(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 00407c4b FLD double ptr [0x9ebfb8] */
    c->eip = 0x407c4bu; recomp_jump(c, 0x407c51u); return;
}
__attribute__((noinline)) void fn_00407c51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad52dcu);  /* 00407c51 MOV ECX,dword ptr [0xad52dc] */
    {   /* 00407c57 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00407c5b MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00407c5f MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = rd32((c->r[1] + 0x280u));  /* 00407c63 MOV EAX,dword ptr [ECX + 0x280] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00407c69 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 00407c6d ADD EAX,0x264 */
        uint32_t a_ = c->r[0], b_ = 0x264u;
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
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 00407c72 MOV dword ptr [ESP + 0x34],0x0 */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 00407c7a MOV EDX,dword ptr [ESP + 0x34] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00407c7e MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 00407c80 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00407c84 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 00407c87 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00407c8f MOV ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00407c93 MOV dword ptr [EAX + 0x8],EDX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 00407c96 MOV dword ptr [EAX + 0xc],ECX */
    c->eip = 0x407c96u; recomp_jump(c, 0x407c99u); return;
}
__attribute__((noinline)) void fn_00407c99(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00407c99 MOV ECX,EDI */
    c->eip = 0x407c99u; recomp_jump(c, 0x407c9bu); return;
}
__attribute__((noinline)) void fn_00407c9b(X86 *RECOMP_CTX c) {
    {   /* 00407c9b CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x407ca0u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x407c9bu; recomp_jump(c, 0x407ca0u); return;
}
__attribute__((noinline)) void fn_00407ca0(X86 *RECOMP_CTX c) {
    {   /* 00407ca0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407ca1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407ca3 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x407ca8u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x407ca3u; recomp_jump(c, 0x407ca8u); return;
}
__attribute__((noinline)) void fn_00407ca8(X86 *RECOMP_CTX c) {
    c->eip = 0x407ca8u; recomp_jump(c, 0x407ccdu); return;  /* 00407ca8 JMP 0x407ccd */
}
__attribute__((noinline)) void fn_00407caa(X86 *RECOMP_CTX c) {
    {   /* 00407caa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407cacu; recomp_jump(c, 0x407cc4u); return; }  /* 00407cac JE 0x407cc4 */
    c->eip = 0x407cacu; recomp_jump(c, 0x407caeu); return;
}
__attribute__((noinline)) void fn_00407cae(X86 *RECOMP_CTX c) {
    {   /* 00407cae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407cb0u; recomp_jump(c, 0x407c9bu); return; }  /* 00407cb0 JE 0x407c9b */
    c->eip = 0x407cb0u; recomp_jump(c, 0x407cb2u); return;
}
__attribute__((noinline)) void fn_00407cb2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00407cb2 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00407cb5 MOV ECX,EBP */
    {   /* 00407cb7 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407cbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407cb7u; recomp_jump(c, 0x407cbau); return;
}
__attribute__((noinline)) void fn_00407cba(X86 *RECOMP_CTX c) {
    {   /* 00407cba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407cbb PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407cbd CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x407cc2u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x407cbdu; recomp_jump(c, 0x407cc2u); return;
}
__attribute__((noinline)) void fn_00407cc2(X86 *RECOMP_CTX c) {
    c->eip = 0x407cc2u; recomp_jump(c, 0x407ccdu); return;  /* 00407cc2 JMP 0x407ccd */
}
__attribute__((noinline)) void fn_00407cc4(X86 *RECOMP_CTX c) {
    {   /* 00407cc4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407cc6 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407cc8 CALL 0x87b130 */
        c->r[4] -= 4; wr32(c->r[4], 0x407ccdu);
        recomp_call(c, 0x87b130u);
    }
    c->eip = 0x407cc8u; recomp_jump(c, 0x407ccdu); return;
}
__attribute__((noinline)) void fn_00407ccd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f524u)) & 0xffu);  /* 00407ccd MOV AL,byte ptr [0xb4f524] */
    {   /* 00407cd2 ADD ESP,0x8 */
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
    {   /* 00407cd5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407cd7u; recomp_jump(c, 0x407ce7u); return; }  /* 00407cd7 JE 0x407ce7 */
    c->eip = 0x407cd7u; recomp_jump(c, 0x407cd9u); return;
}
__attribute__((noinline)) void fn_00407cd9(X86 *RECOMP_CTX c) {
    wr8(0xb4f524u, (uint8_t)(0x0u));  /* 00407cd9 MOV byte ptr [0xb4f524],0x0 */
    wr8(0xb4f525u, (uint8_t)(0x1u));  /* 00407ce0 MOV byte ptr [0xb4f525],0x1 */
    c->eip = 0x407ce0u; recomp_jump(c, 0x407ce7u); return;
}
__attribute__((noinline)) void fn_00407ce7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad52f0u)) & 0xffu);  /* 00407ce7 MOV AL,byte ptr [0xad52f0] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad5278u)) & 0xffu);  /* 00407cec MOV CL,byte ptr [0xad5278] */
    c->r[2] = rd32(0xad51b0u);  /* 00407cf2 MOV EDX,dword ptr [0xad51b0] */
    wr8(0xb4f52au, (uint8_t)((uint8_t)c->r[0]));  /* 00407cf8 MOV byte ptr [0xb4f52a],AL */
    wr8(0xb4f52bu, (uint8_t)(0x1u));  /* 00407cfd MOV byte ptr [0xb4f52b],0x1 */
    wr8(0xb4f52cu, (uint8_t)((uint8_t)c->r[1]));  /* 00407d04 MOV byte ptr [0xb4f52c],CL */
    c->r[0] = rd32((c->r[2] + 0x5cu));  /* 00407d0a MOV EAX,dword ptr [EDX + 0x5c] */
    {   /* 00407d0d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407d0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00407d11 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x407d15u; recomp_jump(c, 0x407d3cu); return; }  /* 00407d15 JE 0x407d3c */
    c->eip = 0x407d15u; recomp_jump(c, 0x407d17u); return;
}
__attribute__((noinline)) void fn_00407d17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 00407d17 MOV ECX,dword ptr [EAX + 0x28] */
    {   /* 00407d1a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407d1cu; recomp_jump(c, 0x407d3cu); return; }  /* 00407d1c JE 0x407d3c */
    c->eip = 0x407d1cu; recomp_jump(c, 0x407d1eu); return;
}
__attribute__((noinline)) void fn_00407d1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xdcu));  /* 00407d1e MOV ECX,dword ptr [EAX + 0xdc] */
    {   /* 00407d24 CMP ECX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x407d27u; recomp_jump(c, 0x407d2eu); return; }  /* 00407d27 JE 0x407d2e */
    c->eip = 0x407d27u; recomp_jump(c, 0x407d29u); return;
}
__attribute__((noinline)) void fn_00407d29(X86 *RECOMP_CTX c) {
    {   /* 00407d29 CMP ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407d2cu; recomp_jump(c, 0x407d3cu); return; }  /* 00407d2c JNE 0x407d3c */
    c->eip = 0x407d2cu; recomp_jump(c, 0x407d2eu); return;
}
__attribute__((noinline)) void fn_00407d2e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x28u));  /* 00407d2e MOV ESI,dword ptr [EAX + 0x28] */
    c->r[1] = c->r[6];  /* 00407d31 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00407d33 MOV dword ptr [ESP + 0x18],ESI */
    {   /* 00407d37 CALL 0x539720 */
        c->r[4] -= 4; wr32(c->r[4], 0x407d3cu);
        recomp_call(c, 0x539720u);
    }
    c->eip = 0x407d37u; recomp_jump(c, 0x407d3cu); return;
}
__attribute__((noinline)) void fn_00407d3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00407d3c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[3] + 0x280u));  /* 00407d40 MOV EAX,dword ptr [EBX + 0x280] */
    {   /* 00407d46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407d48 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407d49 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407d4a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407d4b CALL 0x702c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x407d50u);
        recomp_call(c, 0x702c00u);
    }
    c->eip = 0x407d4bu; recomp_jump(c, 0x407d50u); return;
}
__attribute__((noinline)) void fn_00407d50(X86 *RECOMP_CTX c) {
    {   /* 00407d50 ADD ESP,0x10 */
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
    {   /* 00407d53 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407d55u; recomp_jump(c, 0x407d60u); return; }  /* 00407d55 JE 0x407d60 */
    c->eip = 0x407d55u; recomp_jump(c, 0x407d57u); return;
}
__attribute__((noinline)) void fn_00407d57(X86 *RECOMP_CTX c) {
    {   /* 00407d57 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00407d59 MOV ECX,ESI */
    {   /* 00407d5b CALL 0x53ab70 */
        c->r[4] -= 4; wr32(c->r[4], 0x407d60u);
        recomp_call(c, 0x53ab70u);
    }
    c->eip = 0x407d5bu; recomp_jump(c, 0x407d60u); return;
}
__attribute__((noinline)) void fn_00407d60(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f239u)) & 0xffu);  /* 00407d60 MOV AL,byte ptr [0xb4f239] */
    {   /* 00407d65 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xb4f52au, (uint8_t)(0x0u));  /* 00407d67 MOV byte ptr [0xb4f52a],0x0 */
    wr8(0xb4f52bu, (uint8_t)(0x0u));  /* 00407d6e MOV byte ptr [0xb4f52b],0x0 */
    if (c->eflags_zf) { c->eip = 0x407d75u; recomp_jump(c, 0x407df0u); return; }  /* 00407d75 JE 0x407df0 */
    c->eip = 0x407d75u; recomp_jump(c, 0x407d77u); return;
}
__attribute__((noinline)) void fn_00407d77(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f168u)) & 0xffu);  /* 00407d77 MOV AL,byte ptr [0xb4f168] */
    {   /* 00407d7c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407d7eu; recomp_jump(c, 0x407df0u); return; }  /* 00407d7e JE 0x407df0 */
    c->eip = 0x407d7eu; recomp_jump(c, 0x407d80u); return;
}
__attribute__((noinline)) void fn_00407d80(X86 *RECOMP_CTX c) {
    {   /* 00407d80 CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x407d87u; recomp_jump(c, 0x407df0u); return; }  /* 00407d87 JL 0x407df0 */
    c->eip = 0x407d87u; recomp_jump(c, 0x407d89u); return;
}
__attribute__((noinline)) void fn_00407d89(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad52dcu);  /* 00407d89 MOV EDX,dword ptr [0xad52dc] */
    c->r[6] = rd32((c->r[2] + 0x280u));  /* 00407d8f MOV ESI,dword ptr [EDX + 0x280] */
    c->r[1] = c->r[7];  /* 00407d95 MOV ECX,EDI */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 00407d97 MOV byte ptr [ESP + 0x13],0x1 */
    {   /* 00407d9c CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x407da1u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x407d9cu; recomp_jump(c, 0x407da1u); return;
}
__attribute__((noinline)) void fn_00407da1(X86 *RECOMP_CTX c) {
    {   /* 00407da1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407da2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407da3 CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x407da8u);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x407da3u; recomp_jump(c, 0x407da8u); return;
}
__attribute__((noinline)) void fn_00407da8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00407da8 MOV ECX,EAX */
    {   /* 00407daa CALL 0x858820 */
        c->r[4] -= 4; wr32(c->r[4], 0x407dafu);
        recomp_call(c, 0x858820u);
    }
    c->eip = 0x407daau; recomp_jump(c, 0x407dafu); return;
}
__attribute__((noinline)) void fn_00407daf(X86 *RECOMP_CTX c) {
    {   /* 00407daf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407db1u; recomp_jump(c, 0x407df5u); return; }  /* 00407db1 JE 0x407df5 */
    c->eip = 0x407db1u; recomp_jump(c, 0x407db3u); return;
}
__attribute__((noinline)) void fn_00407db3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 00407db3 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 00407db7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407db9u; recomp_jump(c, 0x407f42u); return; }  /* 00407db9 JNE 0x407f42 */
    c->eip = 0x407db9u; recomp_jump(c, 0x407dbfu); return;
}
__attribute__((noinline)) void fn_00407dbf(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(0xb4f527u)) & 0xffu);  /* 00407dbf MOV BL,byte ptr [0xb4f527] */
    {   /* 00407dc5 CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x407dcau);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x407dc5u; recomp_jump(c, 0x407dcau); return;
}
__attribute__((noinline)) void fn_00407dca(X86 *RECOMP_CTX c) {
    {   /* 00407dca TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407dccu; recomp_jump(c, 0x407e01u); return; }  /* 00407dcc JNE 0x407e01 */
    c->eip = 0x407dccu; recomp_jump(c, 0x407dceu); return;
}
__attribute__((noinline)) void fn_00407dce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 00407dce MOV AL,byte ptr [ESP + 0x11] */
    {   /* 00407dd2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407dd4u; recomp_jump(c, 0x408035u); return; }  /* 00407dd4 JE 0x408035 */
    c->eip = 0x407dd4u; recomp_jump(c, 0x407ddau); return;
}
__attribute__((noinline)) void fn_00407dda(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00407dda MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32(c->r[1]);  /* 00407dde MOV EAX,dword ptr [ECX] */
    {   /* 00407de0 CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407de3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407de0u; recomp_jump(c, 0x407de3u); return;
}
__attribute__((noinline)) void fn_00407de3(X86 *RECOMP_CTX c) {
    {   /* 00407de3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407de4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407de6 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x407debu);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x407de6u; recomp_jump(c, 0x407debu); return;
}
__attribute__((noinline)) void fn_00407deb(X86 *RECOMP_CTX c) {
    {   /* 00407deb ADD ESP,0x8 */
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
    c->eip = 0x407deeu; recomp_jump(c, 0x407e01u); return;  /* 00407dee JMP 0x407e01 */
}
__attribute__((noinline)) void fn_00407df0(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 00407df0 MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x407df0u; recomp_jump(c, 0x407df5u); return;
}
__attribute__((noinline)) void fn_00407df5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 00407df5 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 00407df9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407dfbu; recomp_jump(c, 0x407f42u); return; }  /* 00407dfb JNE 0x407f42 */
    c->eip = 0x407dfbu; recomp_jump(c, 0x407e01u); return;
}
__attribute__((noinline)) void fn_00407e01(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(0xb4f527u)) & 0xffu);  /* 00407e01 MOV BL,byte ptr [0xb4f527] */
    {   /* 00407e07 CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x407e0cu);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x407e07u; recomp_jump(c, 0x407e0cu); return;
}
__attribute__((noinline)) void fn_00407e0c(X86 *RECOMP_CTX c) {
    {   /* 00407e0c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407e0eu; recomp_jump(c, 0x407f42u); return; }  /* 00407e0e JNE 0x407f42 */
    c->eip = 0x407e0eu; recomp_jump(c, 0x407e14u); return;
}
__attribute__((noinline)) void fn_00407e14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad52dcu);  /* 00407e14 MOV ECX,dword ptr [0xad52dc] */
    c->r[5] = rd32((c->r[1] + 0x280u));  /* 00407e1a MOV EBP,dword ptr [ECX + 0x280] */
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00407e20 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 00407e24 AND byte ptr [ESI + 0x100],0xfe */
        uint32_t ad_ = (c->r[6] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00407e2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407e2d CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x407e32u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x407e2du; recomp_jump(c, 0x407e32u); return;
}
__attribute__((noinline)) void fn_00407e32(X86 *RECOMP_CTX c) {
    {   /* 00407e32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407e34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407e35 CALL 0x8659f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407e3au);
        recomp_call(c, 0x8659f0u);
    }
    c->eip = 0x407e35u; recomp_jump(c, 0x407e3au); return;
}
__attribute__((noinline)) void fn_00407e3a(X86 *RECOMP_CTX c) {
    {   /* 00407e3a ADD ESP,0xc */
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
    {   /* 00407e3d CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x407e42u);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x407e3du; recomp_jump(c, 0x407e42u); return;
}
__attribute__((noinline)) void fn_00407e42(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 00407e42 MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 00407e46 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 00407e49 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 00407e4b MOV ESI,EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00407e4d MOV dword ptr [ESP + 0x30],EDI */
    if (c->eflags_zf) { c->eip = 0x407e51u; recomp_jump(c, 0x407e5du); return; }  /* 00407e51 JE 0x407e5d */
    c->eip = 0x407e51u; recomp_jump(c, 0x407e53u); return;
}
__attribute__((noinline)) void fn_00407e53(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00407e53 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00407e56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407e57 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x407e5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407e57u; recomp_jump(c, 0x407e5du); return;
}
__attribute__((noinline)) void fn_00407e5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x200u));  /* 00407e5d MOV ECX,dword ptr [EBX + 0x200] */
    c->r[0] = 0x1u;  /* 00407e63 MOV EAX,0x1 */
    {   /* 00407e68 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 00407e6a MOV dword ptr [ESP + 0x4c],0x0 */
    if (c->eflags_zf) { c->eip = 0x407e72u; recomp_jump(c, 0x407e7cu); return; }  /* 00407e72 JE 0x407e7c */
    c->eip = 0x407e72u; recomp_jump(c, 0x407e74u); return;
}
__attribute__((noinline)) void fn_00407e74(X86 *RECOMP_CTX c) {
    {   /* 00407e74 CMP dword ptr [EBX + 0x204],EAX */
        uint32_t ad_ = (c->r[3] + 0x204u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407e7au; recomp_jump(c, 0x407e93u); return; }  /* 00407e7a JNE 0x407e93 */
    c->eip = 0x407e7au; recomp_jump(c, 0x407e7cu); return;
}
__attribute__((noinline)) void fn_00407e7c(X86 *RECOMP_CTX c) {
    {   /* 00407e7c CMP byte ptr [EBX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[3] + 0x20cu);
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
    if (!c->eflags_zf) { c->eip = 0x407e83u; recomp_jump(c, 0x407e93u); return; }  /* 00407e83 JNE 0x407e93 */
    c->eip = 0x407e83u; recomp_jump(c, 0x407e85u); return;
}
__attribute__((noinline)) void fn_00407e85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00407e85 MOV EAX,dword ptr [EBX] */
    {   /* 00407e87 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407e89 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00407e8b MOV ECX,EBX */
    {   /* 00407e8d CALL dword ptr [EAX + 0x13c] */
        uint32_t t_ = rd32((c->r[0] + 0x13cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407e93u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407e8du; recomp_jump(c, 0x407e93u); return;
}
__attribute__((noinline)) void fn_00407e93(X86 *RECOMP_CTX c) {
    {   /* 00407e93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00407e94 MOV ECX,EBX */
    {   /* 00407e96 CALL 0x4050e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407e9bu);
        recomp_call(c, 0x4050e0u);
    }
    c->eip = 0x407e96u; recomp_jump(c, 0x407e9bu); return;
}
__attribute__((noinline)) void fn_00407e9b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00407e9b MOV EDX,dword ptr [ESI] */
    {   /* 00407e9d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00407e9e MOV ECX,ESI */
    {   /* 00407ea0 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407ea3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407ea0u; recomp_jump(c, 0x407ea3u); return;
}
__attribute__((noinline)) void fn_00407ea3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00407ea3 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00407ea7 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00407eab MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 00407eaf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407eb1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0x1b3au), (uint8_t)(0x1u));  /* 00407eb2 MOV byte ptr [ESI + 0x1b3a],0x1 */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 00407eb9 MOV EAX,dword ptr [EAX + 0x280] */
    {   /* 00407ebf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407ec0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407ec1 CALL 0x702c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x407ec6u);
        recomp_call(c, 0x702c00u);
    }
    c->eip = 0x407ec1u; recomp_jump(c, 0x407ec6u); return;
}
__attribute__((noinline)) void fn_00407ec6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00407ec6 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00407eca ADD ESP,0x10 */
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
    {   /* 00407ecd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407ecfu; recomp_jump(c, 0x407ed8u); return; }  /* 00407ecf JE 0x407ed8 */
    c->eip = 0x407ecfu; recomp_jump(c, 0x407ed1u); return;
}
__attribute__((noinline)) void fn_00407ed1(X86 *RECOMP_CTX c) {
    {   /* 00407ed1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407ed3 CALL 0x53ab70 */
        c->r[4] -= 4; wr32(c->r[4], 0x407ed8u);
        recomp_call(c, 0x53ab70u);
    }
    c->eip = 0x407ed3u; recomp_jump(c, 0x407ed8u); return;
}
__attribute__((noinline)) void fn_00407ed8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00407ed8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00407eda MOV ECX,ESI */
    wr8((c->r[6] + 0x1b39u), (uint8_t)(0x1u));  /* 00407edc MOV byte ptr [ESI + 0x1b39],0x1 */
    {   /* 00407ee3 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x407ee6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407ee3u; recomp_jump(c, 0x407ee6u); return;
}
__attribute__((noinline)) void fn_00407ee6(X86 *RECOMP_CTX c) {
    {   /* 00407ee6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00407ee7 MOV ECX,EBX */
    wr8((c->r[6] + 0x1b3au), (uint8_t)(0x0u));  /* 00407ee9 MOV byte ptr [ESI + 0x1b3a],0x0 */
    {   /* 00407ef0 CALL 0x4050e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407ef5u);
        recomp_call(c, 0x4050e0u);
    }
    c->eip = 0x407ef0u; recomp_jump(c, 0x407ef5u); return;
}
__attribute__((noinline)) void fn_00407ef5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 00407ef5 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 00407ef9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407efbu; recomp_jump(c, 0x407f20u); return; }  /* 00407efb JE 0x407f20 */
    c->eip = 0x407efbu; recomp_jump(c, 0x407efdu); return;
}
__attribute__((noinline)) void fn_00407efd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad52dcu);  /* 00407efd MOV ECX,dword ptr [0xad52dc] */
    c->r[6] = rd32((c->r[1] + 0x280u));  /* 00407f03 MOV ESI,dword ptr [ECX + 0x280] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00407f09 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00407f0d CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x407f12u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x407f0du; recomp_jump(c, 0x407f12u); return;
}
__attribute__((noinline)) void fn_00407f12(X86 *RECOMP_CTX c) {
    {   /* 00407f12 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407f13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407f14 CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x407f19u);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x407f14u; recomp_jump(c, 0x407f19u); return;
}
__attribute__((noinline)) void fn_00407f19(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00407f19 MOV ECX,EAX */
    {   /* 00407f1b CALL 0x858820 */
        c->r[4] -= 4; wr32(c->r[4], 0x407f20u);
        recomp_call(c, 0x858820u);
    }
    c->eip = 0x407f1bu; recomp_jump(c, 0x407f20u); return;
}
__attribute__((noinline)) void fn_00407f20(X86 *RECOMP_CTX c) {
    {   /* 00407f20 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 00407f22 MOV dword ptr [ESP + 0x4c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x407f2au; recomp_jump(c, 0x407f42u); return; }  /* 00407f2a JE 0x407f42 */
    c->eip = 0x407f2au; recomp_jump(c, 0x407f2cu); return;
}
__attribute__((noinline)) void fn_00407f2c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00407f2c LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00407f2f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407f30 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x407f36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407f30u; recomp_jump(c, 0x407f36u); return;
}
__attribute__((noinline)) void fn_00407f36(X86 *RECOMP_CTX c) {
    {   /* 00407f36 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407f38u; recomp_jump(c, 0x407f42u); return; }  /* 00407f38 JNE 0x407f42 */
    c->eip = 0x407f38u; recomp_jump(c, 0x407f3au); return;
}
__attribute__((noinline)) void fn_00407f3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00407f3a MOV EAX,dword ptr [EDI] */
    {   /* 00407f3c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00407f3e MOV ECX,EDI */
    {   /* 00407f40 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x407f42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407f40u; recomp_jump(c, 0x407f42u); return;
}
__attribute__((noinline)) void fn_00407f42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00407f42 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00407f46 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407f48u; recomp_jump(c, 0x407f4fu); return; }  /* 00407f48 JE 0x407f4f */
    c->eip = 0x407f48u; recomp_jump(c, 0x407f4au); return;
}
__attribute__((noinline)) void fn_00407f4a(X86 *RECOMP_CTX c) {
    {   /* 00407f4a CALL 0x539740 */
        c->r[4] -= 4; wr32(c->r[4], 0x407f4fu);
        recomp_call(c, 0x539740u);
    }
    c->eip = 0x407f4au; recomp_jump(c, 0x407f4fu); return;
}
__attribute__((noinline)) void fn_00407f4f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f239u)) & 0xffu);  /* 00407f4f MOV AL,byte ptr [0xb4f239] */
    {   /* 00407f54 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407f56u; recomp_jump(c, 0x40804eu); return; }  /* 00407f56 JE 0x40804e */
    c->eip = 0x407f56u; recomp_jump(c, 0x407f5cu); return;
}
__attribute__((noinline)) void fn_00407f5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00407f5c MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 00407f62 MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 00407f68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x407f6au; recomp_jump(c, 0x407f76u); return; }  /* 00407f6a JNE 0x407f76 */
    c->eip = 0x407f6au; recomp_jump(c, 0x407f6cu); return;
}
__attribute__((noinline)) void fn_00407f6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x204u));  /* 00407f6c MOV EAX,dword ptr [ECX + 0x204] */
    {   /* 00407f72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407f74u; recomp_jump(c, 0x407f81u); return; }  /* 00407f74 JE 0x407f81 */
    c->eip = 0x407f74u; recomp_jump(c, 0x407f76u); return;
}
__attribute__((noinline)) void fn_00407f76(X86 *RECOMP_CTX c) {
    {   /* 00407f76 CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x407f7bu);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x407f76u; recomp_jump(c, 0x407f7bu); return;
}
__attribute__((noinline)) void fn_00407f7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00407f7b MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x407f7bu; recomp_jump(c, 0x407f81u); return;
}
__attribute__((noinline)) void fn_00407f81(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 00407f81 MOV AL,byte ptr [ESP + 0x11] */
    {   /* 00407f85 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x407f87u; recomp_jump(c, 0x407fd1u); return; }  /* 00407f87 JE 0x407fd1 */
    c->eip = 0x407f87u; recomp_jump(c, 0x407f89u); return;
}
__attribute__((noinline)) void fn_00407f89(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00407f89 MOV EDX,dword ptr [ECX] */
    {   /* 00407f8b CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x407f8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407f8bu; recomp_jump(c, 0x407f8eu); return;
}
__attribute__((noinline)) void fn_00407f8e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00407f8e MOV EDX,dword ptr [EAX] */
    {   /* 00407f90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00407f92 MOV ECX,EAX */
    {   /* 00407f94 CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x407f9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407f94u; recomp_jump(c, 0x407f9au); return;
}
__attribute__((noinline)) void fn_00407f9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00407f9a MOV ECX,dword ptr [ESP + 0x14] */
    c->r[6] = c->r[0];  /* 00407f9e MOV ESI,EAX */
    {   /* 00407fa0 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407fa5u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x407fa0u; recomp_jump(c, 0x407fa5u); return;
}
__attribute__((noinline)) void fn_00407fa5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00407fa5 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 00407fa7 MOV ECX,EAX */
    {   /* 00407fa9 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x407facu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407fa9u; recomp_jump(c, 0x407facu); return;
}
__attribute__((noinline)) void fn_00407fac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 00407fac MOV ECX,dword ptr [EAX + 0x10] */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 00407faf MOV ECX,dword ptr [ECX + 0xc] */
    c->r[0] = rd32(0xae8000u);  /* 00407fb2 MOV EAX,dword ptr [0xae8000] */
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 00407fb7 MOV ESI,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 00407fba MOV EAX,dword ptr [EAX + 0x280] */
    c->r[2] = rd32(c->r[0]);  /* 00407fc0 MOV EDX,dword ptr [EAX] */
    {   /* 00407fc2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fc4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fc6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fc7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fc9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fcb CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x407fd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x407fcbu; recomp_jump(c, 0x407fd1u); return;
}
__attribute__((noinline)) void fn_00407fd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 00407fd1 MOV EAX,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00407fd5 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00407fd9 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00407fdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fdf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407fe0 CALL 0x84d1d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x407fe5u);
        recomp_call(c, 0x84d1d0u);
    }
    c->eip = 0x407fe0u; recomp_jump(c, 0x407fe5u); return;
}
__attribute__((noinline)) void fn_00407fe5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad52dcu);  /* 00407fe5 MOV EAX,dword ptr [0xad52dc] */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 00407fea MOV EAX,dword ptr [EAX + 0x280] */
    {   /* 00407ff0 ADD ESP,0xc */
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
    {   /* 00407ff3 ADD EAX,0x264 */
        uint32_t a_ = c->r[0], b_ = 0x264u;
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
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 00407ff8 MOV dword ptr [ESP + 0x34],0x0 */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00408000 MOV ECX,dword ptr [ESP + 0x34] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00408004 MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 00408006 MOV dword ptr [ESP + 0x38],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0040800e MOV EDX,dword ptr [ESP + 0x38] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00408012 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 00408015 MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0040801d MOV ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 00408021 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 00408029 MOV EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0040802d MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 00408030 MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x408033u; recomp_jump(c, 0x4080afu); return;  /* 00408033 JMP 0x4080af */
}
__attribute__((noinline)) void fn_00408035(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00408035 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00408039 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x40803eu);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x408039u; recomp_jump(c, 0x40803eu); return;
}
__attribute__((noinline)) void fn_0040803e(X86 *RECOMP_CTX c) {
    {   /* 0040803e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040803f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408041 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x408046u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x408041u; recomp_jump(c, 0x408046u); return;
}
__attribute__((noinline)) void fn_00408046(X86 *RECOMP_CTX c) {
    {   /* 00408046 ADD ESP,0x8 */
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
    c->eip = 0x408049u; recomp_jump(c, 0x407e01u); return;  /* 00408049 JMP 0x407e01 */
}
__attribute__((noinline)) void fn_0040804e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x54u));  /* 0040804e MOV EDI,dword ptr [ESP + 0x54] */
    {   /* 00408052 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408054u; recomp_jump(c, 0x4080afu); return; }  /* 00408054 JE 0x4080af */
    c->eip = 0x408054u; recomp_jump(c, 0x408056u); return;
}
__attribute__((noinline)) void fn_00408056(X86 *RECOMP_CTX c) {
    {   /* 00408056 CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x40805bu);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x408056u; recomp_jump(c, 0x40805bu); return;
}
__attribute__((noinline)) void fn_0040805b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0040805b MOV AL,byte ptr [ESP + 0x11] */
    {   /* 0040805f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408061u; recomp_jump(c, 0x4080afu); return; }  /* 00408061 JE 0x4080af */
    c->eip = 0x408061u; recomp_jump(c, 0x408063u); return;
}
__attribute__((noinline)) void fn_00408063(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00408063 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32(c->r[1]);  /* 00408069 MOV EAX,dword ptr [ECX] */
    {   /* 0040806b CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40806eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40806bu; recomp_jump(c, 0x40806eu); return;
}
__attribute__((noinline)) void fn_0040806e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0040806e MOV EDX,dword ptr [EAX] */
    {   /* 00408070 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00408072 MOV ECX,EAX */
    {   /* 00408074 CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x40807au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408074u; recomp_jump(c, 0x40807au); return;
}
__attribute__((noinline)) void fn_0040807a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0040807a MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 0040807c MOV ESI,EAX */
    {   /* 0040807e CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x408083u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x40807eu; recomp_jump(c, 0x408083u); return;
}
__attribute__((noinline)) void fn_00408083(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00408083 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 00408085 MOV ECX,EAX */
    {   /* 00408087 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x40808au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408087u; recomp_jump(c, 0x40808au); return;
}
__attribute__((noinline)) void fn_0040808a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0040808a MOV ECX,dword ptr [EAX + 0x10] */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0040808d MOV ECX,dword ptr [ECX + 0xc] */
    c->r[0] = rd32(0xae8000u);  /* 00408090 MOV EAX,dword ptr [0xae8000] */
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 00408095 MOV ESI,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 00408098 MOV EAX,dword ptr [EAX + 0x280] */
    c->r[2] = rd32(c->r[0]);  /* 0040809e MOV EDX,dword ptr [EAX] */
    {   /* 004080a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080a2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080a9 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x4080afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4080a9u; recomp_jump(c, 0x4080afu); return;
}
__attribute__((noinline)) void fn_004080af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004080af MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004080b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4080b5u; recomp_jump(c, 0x4080c3u); return; }  /* 004080b5 JE 0x4080c3 */
    c->eip = 0x4080b5u; recomp_jump(c, 0x4080b7u); return;
}
__attribute__((noinline)) void fn_004080b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 004080b7 MOV ECX,dword ptr [0xb4f248] */
    {   /* 004080bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080be CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4080c3u);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x4080beu; recomp_jump(c, 0x4080c3u); return;
}
__attribute__((noinline)) void fn_004080c3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xae8018u);  /* 004080c3 MOV ESI,dword ptr [0xae8018] */
    {   /* 004080c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4080cbu; recomp_jump(c, 0x4080eau); return; }  /* 004080cb JE 0x4080ea */
    c->eip = 0x4080cbu; recomp_jump(c, 0x4080cdu); return;
}
__attribute__((noinline)) void fn_004080cd(X86 *RECOMP_CTX c) {
    {   /* 004080cd ADD ESI,0x190 */
        uint32_t a_ = c->r[6], b_ = 0x190u;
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
    {   /* 004080d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080d4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x4080dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4080d4u; recomp_jump(c, 0x4080dau); return;
}
__attribute__((noinline)) void fn_004080da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004080da MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004080dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080e2 CALL dword ptr [0x9eb0b4] */
        uint32_t t_ = rd32(0x9eb0b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x4080e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4080e2u; recomp_jump(c, 0x4080e8u); return;
}
__attribute__((noinline)) void fn_004080e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004080e8 MOV ECX,dword ptr [ESI] */
    c->eip = 0x4080e8u; recomp_jump(c, 0x4080eau); return;
}
__attribute__((noinline)) void fn_004080ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f584u);  /* 004080ea MOV EAX,dword ptr [0xb4f584] */
    {   /* 004080ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4080f1u; recomp_jump(c, 0x40819eu); return; }  /* 004080f1 JE 0x40819e */
    c->eip = 0x4080f1u; recomp_jump(c, 0x4080f7u); return;
}
__attribute__((noinline)) void fn_004080f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51acu);  /* 004080f7 MOV ECX,dword ptr [0xad51ac] */
    {   /* 004080fd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4080ffu; recomp_jump(c, 0x408111u); return; }  /* 004080ff JE 0x408111 */
    c->eip = 0x4080ffu; recomp_jump(c, 0x408101u); return;
}
__attribute__((noinline)) void fn_00408101(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[1];  /* 00408101 MOV ESI,ECX */
    {   /* 00408103 CALL 0x48dd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x408108u);
        recomp_call(c, 0x48dd60u);
    }
    c->eip = 0x408103u; recomp_jump(c, 0x408108u); return;
}
__attribute__((noinline)) void fn_00408108(X86 *RECOMP_CTX c) {
    {   /* 00408108 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408109 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40810eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x408109u; recomp_jump(c, 0x40810eu); return;
}
__attribute__((noinline)) void fn_0040810e(X86 *RECOMP_CTX c) {
    {   /* 0040810e ADD ESP,0x4 */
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
    c->eip = 0x40810eu; recomp_jump(c, 0x408111u); return;
}
__attribute__((noinline)) void fn_00408111(X86 *RECOMP_CTX c) {
    {   /* 00408111 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408113 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x408118u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x408113u; recomp_jump(c, 0x408118u); return;
}
__attribute__((noinline)) void fn_00408118(X86 *RECOMP_CTX c) {
    {   /* 00408118 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 0040811b MOV dword ptr [ESP + 0x54],EAX */
    {   /* 0040811f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x1u));  /* 00408121 MOV dword ptr [ESP + 0x4c],0x1 */
    if (c->eflags_zf) { c->eip = 0x408129u; recomp_jump(c, 0x408160u); return; }  /* 00408129 JE 0x408160 */
    c->eip = 0x408129u; recomp_jump(c, 0x40812bu); return;
}
__attribute__((noinline)) void fn_0040812b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0040812b MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0040812f MOV EDX,dword ptr [ECX + 0x8] */
    c->r[6] = rd32((c->r[1] + 0xcu));  /* 00408132 MOV ESI,dword ptr [ECX + 0xc] */
    c->r[1] = rd32(0xb4f584u);  /* 00408135 MOV ECX,dword ptr [0xb4f584] */
    {   /* 0040813b PUSH 0x258 */
        uint32_t v_ = 0x258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408140 PUSH 0x320 */
        uint32_t v_ = 0x320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408145 PUSH 0x80000000 */
        uint32_t v_ = 0x80000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040814a PUSH 0x80000000 */
        uint32_t v_ = 0x80000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040814f PUSH 0x9ebfa4 */
        uint32_t v_ = 0x9ebfa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408154 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408155 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408156 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00408157 MOV ECX,EAX */
    {   /* 00408159 CALL 0x48f840 */
        c->r[4] -= 4; wr32(c->r[4], 0x40815eu);
        recomp_call(c, 0x48f840u);
    }
    c->eip = 0x408159u; recomp_jump(c, 0x40815eu); return;
}
__attribute__((noinline)) void fn_0040815e(X86 *RECOMP_CTX c) {
    c->eip = 0x40815eu; recomp_jump(c, 0x408162u); return;  /* 0040815e JMP 0x408162 */
}
__attribute__((noinline)) void fn_00408160(X86 *RECOMP_CTX c) {
    {   /* 00408160 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x408160u; recomp_jump(c, 0x408162u); return;
}
__attribute__((noinline)) void fn_00408162(X86 *RECOMP_CTX c) {
    wr32(0xad51acu, (uint32_t)(c->r[0]));  /* 00408162 MOV dword ptr [0xad51ac],EAX */
    c->r[0] = rd32(0xb4f584u);  /* 00408167 MOV EAX,dword ptr [0xb4f584] */
    {   /* 0040816c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0040816e MOV dword ptr [ESP + 0x4c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x408176u; recomp_jump(c, 0x40819eu); return; }  /* 00408176 JE 0x40819e */
    c->eip = 0x408176u; recomp_jump(c, 0x408178u); return;
}
__attribute__((noinline)) void fn_00408178(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00408178 MOV ESI,EAX */
    {   /* 0040817a ADD EAX,0x4 */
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
    {   /* 0040817d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040817e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x408184u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40817eu; recomp_jump(c, 0x408184u); return;
}
__attribute__((noinline)) void fn_00408184(X86 *RECOMP_CTX c) {
    {   /* 00408184 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408186u; recomp_jump(c, 0x408194u); return; }  /* 00408186 JNE 0x408194 */
    c->eip = 0x408186u; recomp_jump(c, 0x408188u); return;
}
__attribute__((noinline)) void fn_00408188(X86 *RECOMP_CTX c) {
    {   /* 00408188 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40818au; recomp_jump(c, 0x408194u); return; }  /* 0040818a JE 0x408194 */
    c->eip = 0x40818au; recomp_jump(c, 0x40818cu); return;
}
__attribute__((noinline)) void fn_0040818c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040818c MOV EDX,dword ptr [ESI] */
    {   /* 0040818e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00408190 MOV ECX,ESI */
    {   /* 00408192 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x408194u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408192u; recomp_jump(c, 0x408194u); return;
}
__attribute__((noinline)) void fn_00408194(X86 *RECOMP_CTX c) {
    wr32(0xb4f584u, (uint32_t)(0x0u));  /* 00408194 MOV dword ptr [0xb4f584],0x0 */
    c->eip = 0x408194u; recomp_jump(c, 0x40819eu); return;
}
__attribute__((noinline)) void fn_0040819e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0040819e MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 004081a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004081a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004081a4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004081a5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004081a6 MOV dword ptr FS:[0x0],ECX */
    {   /* 004081ad ADD ESP,0x40 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004081b0 RET 0x4 */
}
__attribute__((noinline)) void fn_004081c0(X86 *RECOMP_CTX c) {
    {   /* 004081c0 SUB ESP,0x18 */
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
    {   /* 004081c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004081c4 MOV EBX,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 004081c6 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004081cc CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4081d1u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4081ccu; recomp_jump(c, 0x4081d1u); return;
}
__attribute__((noinline)) void fn_004081d1(X86 *RECOMP_CTX c) {
    {   /* 004081d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4081d3u; recomp_jump(c, 0x408518u); return; }  /* 004081d3 JE 0x408518 */
    c->eip = 0x4081d3u; recomp_jump(c, 0x4081d9u); return;
}
__attribute__((noinline)) void fn_004081d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004081d9 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 004081df MOV EAX,dword ptr [ECX] */
    {   /* 004081e1 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4081e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4081e1u; recomp_jump(c, 0x4081e7u); return;
}
__attribute__((noinline)) void fn_004081e7(X86 *RECOMP_CTX c) {
    {   /* 004081e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4081e9u; recomp_jump(c, 0x408518u); return; }  /* 004081e9 JE 0x408518 */
    c->eip = 0x4081e9u; recomp_jump(c, 0x4081efu); return;
}
__attribute__((noinline)) void fn_004081ef(X86 *RECOMP_CTX c) {
    {   /* 004081ef PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004081f1 CALL 0x775f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4081f6u);
        recomp_call(c, 0x775f20u);
    }
    c->eip = 0x4081f1u; recomp_jump(c, 0x4081f6u); return;
}
__attribute__((noinline)) void fn_004081f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad52e4u);  /* 004081f6 MOV EAX,dword ptr [0xad52e4] */
    {   /* 004081fb ADD ESP,0x4 */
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
    {   /* 004081fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408200u; recomp_jump(c, 0x40820eu); return; }  /* 00408200 JE 0x40820e */
    c->eip = 0x408200u; recomp_jump(c, 0x408202u); return;
}
__attribute__((noinline)) void fn_00408202(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 00408202 MOV ECX,dword ptr [0xb4f248] */
    {   /* 00408208 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408209 CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x40820eu);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x408209u; recomp_jump(c, 0x40820eu); return;
}
__attribute__((noinline)) void fn_0040820e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0040820e MOV ECX,dword ptr [0xae8000] */
    {   /* 00408214 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408215 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408216 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408218 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f248u);  /* 00408219 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0040821f CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x408224u);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x40821fu; recomp_jump(c, 0x408224u); return;
}
__attribute__((noinline)) void fn_00408224(X86 *RECOMP_CTX c) {
    {   /* 00408224 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad52e4u;  /* 00408225 MOV ECX,0xad52e4 */
    {   /* 0040822a CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x40822fu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x40822au; recomp_jump(c, 0x40822fu); return;
}
__attribute__((noinline)) void fn_0040822f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0040822f MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 00408235 MOV EDX,dword ptr [ECX] */
    {   /* 00408237 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40823au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408237u; recomp_jump(c, 0x40823au); return;
}
__attribute__((noinline)) void fn_0040823a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040823a MOV ESI,EAX */
    c->r[0] = rd32(0xad52e4u);  /* 0040823c MOV EAX,dword ptr [0xad52e4] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00408241 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00408244 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408246u; recomp_jump(c, 0x408251u); return; }  /* 00408246 JE 0x408251 */
    c->eip = 0x408246u; recomp_jump(c, 0x408248u); return;
}
__attribute__((noinline)) void fn_00408248(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00408248 MOV EDX,dword ptr [ECX] */
    {   /* 0040824a CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40824du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40824au; recomp_jump(c, 0x40824du); return;
}
__attribute__((noinline)) void fn_0040824d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0040824d MOV EDI,EAX */
    c->eip = 0x40824fu; recomp_jump(c, 0x408253u); return;  /* 0040824f JMP 0x408253 */
}
__attribute__((noinline)) void fn_00408251(X86 *RECOMP_CTX c) {
    {   /* 00408251 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x408251u; recomp_jump(c, 0x408253u); return;
}
__attribute__((noinline)) void fn_00408253(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00408253 MOV EAX,dword ptr [ESI] */
    {   /* 00408255 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00408257 MOV ECX,ESI */
    {   /* 00408259 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40825cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408259u; recomp_jump(c, 0x40825cu); return;
}
__attribute__((noinline)) void fn_0040825c(X86 *RECOMP_CTX c) {
    {   /* 0040825c CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x40825eu; recomp_jump(c, 0x408295u); return; }  /* 0040825e JNE 0x408295 */
    c->eip = 0x40825eu; recomp_jump(c, 0x408260u); return;
}
__attribute__((noinline)) void fn_00408260(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00408260 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 00408266 MOV EDX,dword ptr [ECX] */
    {   /* 00408268 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40826bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408268u; recomp_jump(c, 0x40826bu); return;
}
__attribute__((noinline)) void fn_0040826b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040826b MOV ESI,EAX */
    c->r[0] = rd32(0xad52e4u);  /* 0040826d MOV EAX,dword ptr [0xad52e4] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00408272 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00408275 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408277u; recomp_jump(c, 0x408282u); return; }  /* 00408277 JE 0x408282 */
    c->eip = 0x408277u; recomp_jump(c, 0x408279u); return;
}
__attribute__((noinline)) void fn_00408279(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00408279 MOV EDX,dword ptr [ECX] */
    {   /* 0040827b CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x40827eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40827bu; recomp_jump(c, 0x40827eu); return;
}
__attribute__((noinline)) void fn_0040827e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0040827e MOV EDI,EAX */
    c->eip = 0x408280u; recomp_jump(c, 0x408284u); return;  /* 00408280 JMP 0x408284 */
}
__attribute__((noinline)) void fn_00408282(X86 *RECOMP_CTX c) {
    {   /* 00408282 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x408282u; recomp_jump(c, 0x408284u); return;
}
__attribute__((noinline)) void fn_00408284(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00408284 MOV EAX,dword ptr [ESI] */
    {   /* 00408286 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00408288 MOV ECX,ESI */
    {   /* 0040828a CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x40828du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40828au; recomp_jump(c, 0x40828du); return;
}
__attribute__((noinline)) void fn_0040828d(X86 *RECOMP_CTX c) {
    {   /* 0040828d CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x40828fu; recomp_jump(c, 0x408459u); return; }  /* 0040828f JE 0x408459 */
    c->eip = 0x40828fu; recomp_jump(c, 0x408295u); return;
}
__attribute__((noinline)) void fn_00408295(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00408295 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 0040829b MOV EDX,dword ptr [ECX] */
    {   /* 0040829d CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4082a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40829du; recomp_jump(c, 0x4082a0u); return;
}
__attribute__((noinline)) void fn_004082a0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004082a0 MOV ESI,EAX */
    c->r[0] = rd32(0xad52e4u);  /* 004082a2 MOV EAX,dword ptr [0xad52e4] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 004082a7 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 004082aa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4082acu; recomp_jump(c, 0x4082b7u); return; }  /* 004082ac JE 0x4082b7 */
    c->eip = 0x4082acu; recomp_jump(c, 0x4082aeu); return;
}
__attribute__((noinline)) void fn_004082ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004082ae MOV EDX,dword ptr [ECX] */
    {   /* 004082b0 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4082b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4082b0u; recomp_jump(c, 0x4082b3u); return;
}
__attribute__((noinline)) void fn_004082b3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004082b3 MOV EDI,EAX */
    c->eip = 0x4082b5u; recomp_jump(c, 0x4082b9u); return;  /* 004082b5 JMP 0x4082b9 */
}
__attribute__((noinline)) void fn_004082b7(X86 *RECOMP_CTX c) {
    {   /* 004082b7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4082b7u; recomp_jump(c, 0x4082b9u); return;
}
__attribute__((noinline)) void fn_004082b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004082b9 MOV EAX,dword ptr [ESI] */
    {   /* 004082bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004082bd MOV ECX,ESI */
    {   /* 004082bf CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4082c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4082bfu; recomp_jump(c, 0x4082c2u); return;
}
__attribute__((noinline)) void fn_004082c2(X86 *RECOMP_CTX c) {
    {   /* 004082c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 004082c4 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 004082c8 FILD dword ptr [ESP + 0xc] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4082ccu; recomp_jump(c, 0x4082d4u); return; }  /* 004082cc JGE 0x4082d4 */
    c->eip = 0x4082ccu; recomp_jump(c, 0x4082ceu); return;
}
__attribute__((noinline)) void fn_004082ce(X86 *RECOMP_CTX c) {
    {   /* 004082ce FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4082ceu; recomp_jump(c, 0x4082d4u); return;
}
__attribute__((noinline)) void fn_004082d4(X86 *RECOMP_CTX c) {
    {   /* 004082d4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 004082d6 MOV dword ptr [ESP + 0xc],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 004082da FILD dword ptr [ESP + 0xc] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4082deu; recomp_jump(c, 0x4082e6u); return; }  /* 004082de JGE 0x4082e6 */
    c->eip = 0x4082deu; recomp_jump(c, 0x4082e0u); return;
}
__attribute__((noinline)) void fn_004082e0(X86 *RECOMP_CTX c) {
    {   /* 004082e0 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4082e0u; recomp_jump(c, 0x4082e6u); return;
}
__attribute__((noinline)) void fn_004082e6(X86 *RECOMP_CTX c) {
    {   /* 004082e6 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 004082e8 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004082ee FNSTSW AX */
    {   /* 004082f0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4082f3u; recomp_jump(c, 0x40834eu); return; }  /* 004082f3 JP 0x40834e */
    c->eip = 0x4082f3u; recomp_jump(c, 0x4082f5u); return;
}
__attribute__((noinline)) void fn_004082f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 004082f5 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 004082fb MOV EDX,dword ptr [ECX] */
    {   /* 004082fd CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x408300u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4082fdu; recomp_jump(c, 0x408300u); return;
}
__attribute__((noinline)) void fn_00408300(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00408300 MOV ESI,EAX */
    c->r[0] = rd32(0xad52e4u);  /* 00408302 MOV EAX,dword ptr [0xad52e4] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00408307 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0040830a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40830cu; recomp_jump(c, 0x408317u); return; }  /* 0040830c JE 0x408317 */
    c->eip = 0x40830cu; recomp_jump(c, 0x40830eu); return;
}
__attribute__((noinline)) void fn_0040830e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0040830e MOV EDX,dword ptr [ECX] */
    {   /* 00408310 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x408313u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408310u; recomp_jump(c, 0x408313u); return;
}
__attribute__((noinline)) void fn_00408313(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00408313 MOV EDI,EAX */
    c->eip = 0x408315u; recomp_jump(c, 0x408319u); return;  /* 00408315 JMP 0x408319 */
}
__attribute__((noinline)) void fn_00408317(X86 *RECOMP_CTX c) {
    {   /* 00408317 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x408317u; recomp_jump(c, 0x408319u); return;
}
__attribute__((noinline)) void fn_00408319(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00408319 MOV EAX,dword ptr [ESI] */
    {   /* 0040831b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0040831d MOV ECX,ESI */
    {   /* 0040831f CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x408322u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40831fu; recomp_jump(c, 0x408322u); return;
}
__attribute__((noinline)) void fn_00408322(X86 *RECOMP_CTX c) {
    {   /* 00408322 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00408324 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00408328 FILD dword ptr [ESP + 0xc] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40832cu; recomp_jump(c, 0x408334u); return; }  /* 0040832c JGE 0x408334 */
    c->eip = 0x40832cu; recomp_jump(c, 0x40832eu); return;
}
__attribute__((noinline)) void fn_0040832e(X86 *RECOMP_CTX c) {
    {   /* 0040832e FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x40832eu; recomp_jump(c, 0x408334u); return;
}
__attribute__((noinline)) void fn_00408334(X86 *RECOMP_CTX c) {
    {   /* 00408334 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 00408336 MOV dword ptr [ESP + 0xc],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0040833a FILD dword ptr [ESP + 0xc] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40833eu; recomp_jump(c, 0x408346u); return; }  /* 0040833e JGE 0x408346 */
    c->eip = 0x40833eu; recomp_jump(c, 0x408340u); return;
}
__attribute__((noinline)) void fn_00408340(X86 *RECOMP_CTX c) {
    {   /* 00408340 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x408340u; recomp_jump(c, 0x408346u); return;
}
__attribute__((noinline)) void fn_00408346(X86 *RECOMP_CTX c) {
    {   /* 00408346 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 00408348 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x40834cu; recomp_jump(c, 0x408356u); return;  /* 0040834c JMP 0x408356 */
}
__attribute__((noinline)) void fn_0040834e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f800000u));  /* 0040834e MOV dword ptr [ESP + 0xc],0x3f800000 */
    c->eip = 0x40834eu; recomp_jump(c, 0x408356u); return;
}
__attribute__((noinline)) void fn_00408356(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00408356 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 0040835c MOV EDX,dword ptr [ECX] */
    {   /* 0040835e CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x408361u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40835eu; recomp_jump(c, 0x408361u); return;
}
__attribute__((noinline)) void fn_00408361(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00408361 MOV ESI,EAX */
    c->r[0] = rd32(0xad52e4u);  /* 00408363 MOV EAX,dword ptr [0xad52e4] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00408368 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0040836b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40836du; recomp_jump(c, 0x408378u); return; }  /* 0040836d JE 0x408378 */
    c->eip = 0x40836du; recomp_jump(c, 0x40836fu); return;
}
__attribute__((noinline)) void fn_0040836f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0040836f MOV EDX,dword ptr [ECX] */
    {   /* 00408371 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x408374u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408371u; recomp_jump(c, 0x408374u); return;
}
__attribute__((noinline)) void fn_00408374(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00408374 MOV EDI,EAX */
    c->eip = 0x408376u; recomp_jump(c, 0x40837au); return;  /* 00408376 JMP 0x40837a */
}
__attribute__((noinline)) void fn_00408378(X86 *RECOMP_CTX c) {
    {   /* 00408378 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x408378u; recomp_jump(c, 0x40837au); return;
}
__attribute__((noinline)) void fn_0040837a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040837a MOV EAX,dword ptr [ESI] */
    {   /* 0040837c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0040837e MOV ECX,ESI */
    {   /* 00408380 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x408383u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408380u; recomp_jump(c, 0x408383u); return;
}
__attribute__((noinline)) void fn_00408383(X86 *RECOMP_CTX c) {
    {   /* 00408383 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00408385 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 00408389 FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40838du; recomp_jump(c, 0x408395u); return; }  /* 0040838d JGE 0x408395 */
    c->eip = 0x40838du; recomp_jump(c, 0x40838fu); return;
}
__attribute__((noinline)) void fn_0040838f(X86 *RECOMP_CTX c) {
    {   /* 0040838f FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x40838fu; recomp_jump(c, 0x408395u); return;
}
__attribute__((noinline)) void fn_00408395(X86 *RECOMP_CTX c) {
    {   /* 00408395 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 00408397 MOV dword ptr [ESP + 0x10],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0040839b FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40839fu; recomp_jump(c, 0x4083a7u); return; }  /* 0040839f JGE 0x4083a7 */
    c->eip = 0x40839fu; recomp_jump(c, 0x4083a1u); return;
}
__attribute__((noinline)) void fn_004083a1(X86 *RECOMP_CTX c) {
    {   /* 004083a1 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4083a1u; recomp_jump(c, 0x4083a7u); return;
}
__attribute__((noinline)) void fn_004083a7(X86 *RECOMP_CTX c) {
    {   /* 004083a7 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 004083a9 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004083af FNSTSW AX */
    {   /* 004083b1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4083b4u; recomp_jump(c, 0x40840bu); return; }  /* 004083b4 JP 0x40840b */
    c->eip = 0x4083b4u; recomp_jump(c, 0x4083b6u); return;
}
__attribute__((noinline)) void fn_004083b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 004083b6 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 004083bc MOV EDX,dword ptr [ECX] */
    {   /* 004083be CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4083c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4083beu; recomp_jump(c, 0x4083c1u); return;
}
__attribute__((noinline)) void fn_004083c1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004083c1 MOV ESI,EAX */
    c->r[0] = rd32(0xad52e4u);  /* 004083c3 MOV EAX,dword ptr [0xad52e4] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 004083c8 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 004083cb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4083cdu; recomp_jump(c, 0x4083d8u); return; }  /* 004083cd JE 0x4083d8 */
    c->eip = 0x4083cdu; recomp_jump(c, 0x4083cfu); return;
}
__attribute__((noinline)) void fn_004083cf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004083cf MOV EDX,dword ptr [ECX] */
    {   /* 004083d1 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x4083d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4083d1u; recomp_jump(c, 0x4083d4u); return;
}
__attribute__((noinline)) void fn_004083d4(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004083d4 MOV EDI,EAX */
    c->eip = 0x4083d6u; recomp_jump(c, 0x4083dau); return;  /* 004083d6 JMP 0x4083da */
}
__attribute__((noinline)) void fn_004083d8(X86 *RECOMP_CTX c) {
    {   /* 004083d8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4083d8u; recomp_jump(c, 0x4083dau); return;
}
__attribute__((noinline)) void fn_004083da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004083da MOV EAX,dword ptr [ESI] */
    {   /* 004083dc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004083de MOV ECX,ESI */
    {   /* 004083e0 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x4083e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4083e0u; recomp_jump(c, 0x4083e3u); return;
}
__attribute__((noinline)) void fn_004083e3(X86 *RECOMP_CTX c) {
    {   /* 004083e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004083e5 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 004083e9 FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4083edu; recomp_jump(c, 0x4083f5u); return; }  /* 004083ed JGE 0x4083f5 */
    c->eip = 0x4083edu; recomp_jump(c, 0x4083efu); return;
}
__attribute__((noinline)) void fn_004083ef(X86 *RECOMP_CTX c) {
    {   /* 004083ef FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4083efu; recomp_jump(c, 0x4083f5u); return;
}
__attribute__((noinline)) void fn_004083f5(X86 *RECOMP_CTX c) {
    {   /* 004083f5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 004083f7 MOV dword ptr [ESP + 0x10],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 004083fb FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4083ffu; recomp_jump(c, 0x408407u); return; }  /* 004083ff JGE 0x408407 */
    c->eip = 0x4083ffu; recomp_jump(c, 0x408401u); return;
}
__attribute__((noinline)) void fn_00408401(X86 *RECOMP_CTX c) {
    {   /* 00408401 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x408401u; recomp_jump(c, 0x408407u); return;
}
__attribute__((noinline)) void fn_00408407(X86 *RECOMP_CTX c) {
    {   /* 00408407 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->eip = 0x408409u; recomp_jump(c, 0x408411u); return;  /* 00408409 JMP 0x408411 */
}
__attribute__((noinline)) void fn_0040840b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0040840b FLD float ptr [0x9eb4e0] */
    c->eip = 0x40840bu; recomp_jump(c, 0x408411u); return;
}
__attribute__((noinline)) void fn_00408411(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad52dcu);  /* 00408411 MOV EDX,dword ptr [0xad52dc] */
    {   /* 00408417 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[2] + 0x280u));  /* 0040841b MOV EAX,dword ptr [EDX + 0x280] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00408421 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 00408425 MOV dword ptr [ESP + 0x18],ECX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00408429 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0040842d ADD EAX,0x264 */
        uint32_t a_ = c->r[0], b_ = 0x264u;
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00408432 MOV dword ptr [ESP + 0x14],0x0 */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0040843a MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0040843e MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00408440 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00408444 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00408447 MOV dword ptr [ESP + 0x20],0x0 */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0040844f MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00408453 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 00408456 MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x408456u; recomp_jump(c, 0x408459u); return;
}
__attribute__((noinline)) void fn_00408459(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad52e4u);  /* 00408459 MOV EAX,dword ptr [0xad52e4] */
    {   /* 0040845e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0040845f MOV ECX,EBX */
    {   /* 00408461 CALL 0x4078d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x408466u);
        recomp_call(c, 0x4078d0u);
    }
    c->eip = 0x408461u; recomp_jump(c, 0x408466u); return;
}
__attribute__((noinline)) void fn_00408466(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f239u)) & 0xffu);  /* 00408466 MOV AL,byte ptr [0xb4f239] */
    {   /* 0040846b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xad51c9u, (uint8_t)(0x1u));  /* 0040846d MOV byte ptr [0xad51c9],0x1 */
    if (!c->eflags_zf) { c->eip = 0x408474u; recomp_jump(c, 0x4084c0u); return; }  /* 00408474 JNE 0x4084c0 */
    c->eip = 0x408474u; recomp_jump(c, 0x408476u); return;
}
__attribute__((noinline)) void fn_00408476(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 00408476 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0040847a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51f4u);  /* 0040847b MOV ECX,dword ptr [0xad51f4] */
    {   /* 00408481 CALL 0x405060 */
        c->r[4] -= 4; wr32(c->r[4], 0x408486u);
        recomp_call(c, 0x405060u);
    }
    c->eip = 0x408481u; recomp_jump(c, 0x408486u); return;
}
__attribute__((noinline)) void fn_00408486(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00408486 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0040848a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0040848c MOV EDX,dword ptr [EAX] */
    c->r[7] = rd32((c->r[2] + 0x20u));  /* 0040848e MOV EDI,dword ptr [EDX + 0x20] */
    if (c->eflags_zf) { c->eip = 0x408491u; recomp_jump(c, 0x4084adu); return; }  /* 00408491 JE 0x4084ad */
    c->eip = 0x408491u; recomp_jump(c, 0x408493u); return;
}
__attribute__((noinline)) void fn_00408493(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00408493 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00408496 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408497 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x40849du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408497u; recomp_jump(c, 0x40849du); return;
}
__attribute__((noinline)) void fn_0040849d(X86 *RECOMP_CTX c) {
    {   /* 0040849d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40849fu; recomp_jump(c, 0x4084adu); return; }  /* 0040849f JNE 0x4084ad */
    c->eip = 0x40849fu; recomp_jump(c, 0x4084a1u); return;
}
__attribute__((noinline)) void fn_004084a1(X86 *RECOMP_CTX c) {
    {   /* 004084a1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4084a3u; recomp_jump(c, 0x4084adu); return; }  /* 004084a3 JE 0x4084ad */
    c->eip = 0x4084a3u; recomp_jump(c, 0x4084a5u); return;
}
__attribute__((noinline)) void fn_004084a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004084a5 MOV EDX,dword ptr [ESI] */
    {   /* 004084a7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004084a9 MOV ECX,ESI */
    {   /* 004084ab CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4084adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4084abu; recomp_jump(c, 0x4084adu); return;
}
__attribute__((noinline)) void fn_004084ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad52e4u);  /* 004084ad MOV ECX,dword ptr [0xad52e4] */
    {   /* 004084b3 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4084b8u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x4084b3u; recomp_jump(c, 0x4084b8u); return;
}
__attribute__((noinline)) void fn_004084b8(X86 *RECOMP_CTX c) {
    {   /* 004084b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004084b9 MOV ECX,EDI */
    {   /* 004084bb CALL 0x405130 */
        c->r[4] -= 4; wr32(c->r[4], 0x4084c0u);
        recomp_call(c, 0x405130u);
    }
    c->eip = 0x4084bbu; recomp_jump(c, 0x4084c0u); return;
}
__attribute__((noinline)) void fn_004084c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad52dcu);  /* 004084c0 MOV EAX,dword ptr [0xad52dc] */
    c->r[1] = rd32((c->r[0] + 0x280u));  /* 004084c5 MOV ECX,dword ptr [EAX + 0x280] */
    {   /* 004084cb ADD ECX,0x264 */
        uint32_t a_ = c->r[1], b_ = 0x264u;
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 004084d1 MOV dword ptr [ESP + 0x14],0x0 */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004084d9 MOV EDX,dword ptr [ESP + 0x14] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 004084dd MOV dword ptr [ECX],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 004084df MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004084e7 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 004084eb MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f800000u));  /* 004084ee MOV dword ptr [ESP + 0x1c],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004084f6 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 004084fa MOV dword ptr [ESP + 0x20],0x0 */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00408502 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00408506 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 00408509 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0040850b MOV dword ptr [ECX + 0xc],EAX */
    {   /* 0040850e CALL 0x775f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x408513u);
        recomp_call(c, 0x775f20u);
    }
    c->eip = 0x40850eu; recomp_jump(c, 0x408513u); return;
}
__attribute__((noinline)) void fn_00408513(X86 *RECOMP_CTX c) {
    {   /* 00408513 ADD ESP,0x4 */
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
    {   /* 00408516 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408517 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x408517u; recomp_jump(c, 0x408518u); return;
}
__attribute__((noinline)) void fn_00408518(X86 *RECOMP_CTX c) {
    {   /* 00408518 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00408519 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040851c RET */
}
__attribute__((noinline)) void fn_00408520(X86 *RECOMP_CTX c) {
    {   /* 00408520 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408522 PUSH 0x975068 */
        uint32_t v_ = 0x975068u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00408527 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0040852d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0040852e MOV dword ptr FS:[0x0],ESP */
    {   /* 00408535 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408536 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00408537 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00408539 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0040853d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0040853f MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x408547u; recomp_jump(c, 0x40855bu); return; }  /* 00408547 JE 0x40855b */
    c->eip = 0x408547u; recomp_jump(c, 0x408549u); return;
}
__attribute__((noinline)) void fn_00408549(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00408549 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0040854c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40854eu; recomp_jump(c, 0x40855bu); return; }  /* 0040854e JE 0x40855b */
    c->eip = 0x40854eu; recomp_jump(c, 0x408550u); return;
}
__attribute__((noinline)) void fn_00408550(X86 *RECOMP_CTX c) {
    {   /* 00408550 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9dacu;  /* 00408551 MOV ECX,0xad9dac */
    {   /* 00408556 CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x40855bu);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x408556u; recomp_jump(c, 0x40855bu); return;
}
__attribute__((noinline)) void fn_0040855b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0040855b MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0040855e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408560u; recomp_jump(c, 0x408570u); return; }  /* 00408560 JE 0x408570 */
    c->eip = 0x408560u; recomp_jump(c, 0x408562u); return;
}
__attribute__((noinline)) void fn_00408562(X86 *RECOMP_CTX c) {
    {   /* 00408562 CMP byte ptr [ESI],0x53 */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0x53u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408565u; recomp_jump(c, 0x408570u); return; }  /* 00408565 JNE 0x408570 */
    c->eip = 0x408565u; recomp_jump(c, 0x408567u); return;
}
__attribute__((noinline)) void fn_00408567(X86 *RECOMP_CTX c) {
    {   /* 00408567 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408568 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40856du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x408568u; recomp_jump(c, 0x40856du); return;
}
__attribute__((noinline)) void fn_0040856d(X86 *RECOMP_CTX c) {
    {   /* 0040856d ADD ESP,0x4 */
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
    c->eip = 0x40856du; recomp_jump(c, 0x408570u); return;
}
__attribute__((noinline)) void fn_00408570(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00408570 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00408574 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408575 MOV dword ptr FS:[0x0],ECX */
    {   /* 0040857c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040857f RET */
}
__attribute__((noinline)) void fn_00408580(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00408580 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00408584 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408586 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00408587 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x408589u; recomp_jump(c, 0x40859cu); return; }  /* 00408589 JE 0x40859c */
    c->eip = 0x408589u; recomp_jump(c, 0x40858bu); return;
}
bool unit_00407711(X86* c, uint32_t va) {
    switch (va) {
    case 0x407711: fn_00407711(c); return true;
    case 0x407734: fn_00407734(c); return true;
    case 0x40773e: fn_0040773e(c); return true;
    case 0x407753: fn_00407753(c); return true;
    case 0x40775a: fn_0040775a(c); return true;
    case 0x40776b: fn_0040776b(c); return true;
    case 0x40776d: fn_0040776d(c); return true;
    case 0x407784: fn_00407784(c); return true;
    case 0x40778e: fn_0040778e(c); return true;
    case 0x4077a1: fn_004077a1(c); return true;
    case 0x4077a8: fn_004077a8(c); return true;
    case 0x4077aa: fn_004077aa(c); return true;
    case 0x4077ac: fn_004077ac(c); return true;
    case 0x4077e9: fn_004077e9(c); return true;
    case 0x4077f3: fn_004077f3(c); return true;
    case 0x407808: fn_00407808(c); return true;
    case 0x40780f: fn_0040780f(c); return true;
    case 0x407820: fn_00407820(c); return true;
    case 0x407822: fn_00407822(c); return true;
    case 0x407839: fn_00407839(c); return true;
    case 0x407843: fn_00407843(c); return true;
    case 0x407856: fn_00407856(c); return true;
    case 0x40785d: fn_0040785d(c); return true;
    case 0x407861: fn_00407861(c); return true;
    case 0x407863: fn_00407863(c); return true;
    case 0x407872: fn_00407872(c); return true;
    case 0x40787a: fn_0040787a(c); return true;
    case 0x407883: fn_00407883(c); return true;
    case 0x40788c: fn_0040788c(c); return true;
    case 0x407898: fn_00407898(c); return true;
    case 0x4078a3: fn_004078a3(c); return true;
    case 0x4078b2: fn_004078b2(c); return true;
    case 0x4078d0: fn_004078d0(c); return true;
    case 0x4078ff: fn_004078ff(c); return true;
    case 0x407909: fn_00407909(c); return true;
    case 0x40791f: fn_0040791f(c); return true;
    case 0x407930: fn_00407930(c); return true;
    case 0x407946: fn_00407946(c); return true;
    case 0x40794b: fn_0040794b(c); return true;
    case 0x407952: fn_00407952(c); return true;
    case 0x40797f: fn_0040797f(c); return true;
    case 0x407985: fn_00407985(c); return true;
    case 0x40798e: fn_0040798e(c); return true;
    case 0x407998: fn_00407998(c); return true;
    case 0x40799d: fn_0040799d(c); return true;
    case 0x4079a4: fn_004079a4(c); return true;
    case 0x4079a7: fn_004079a7(c); return true;
    case 0x4079ae: fn_004079ae(c); return true;
    case 0x4079d9: fn_004079d9(c); return true;
    case 0x4079ec: fn_004079ec(c); return true;
    case 0x4079f3: fn_004079f3(c); return true;
    case 0x407a02: fn_00407a02(c); return true;
    case 0x407a06: fn_00407a06(c); return true;
    case 0x407a0e: fn_00407a0e(c); return true;
    case 0x407a3e: fn_00407a3e(c); return true;
    case 0x407a4d: fn_00407a4d(c); return true;
    case 0x407a51: fn_00407a51(c); return true;
    case 0x407a59: fn_00407a59(c); return true;
    case 0x407a89: fn_00407a89(c); return true;
    case 0x407ab1: fn_00407ab1(c); return true;
    case 0x407abf: fn_00407abf(c); return true;
    case 0x407ad1: fn_00407ad1(c); return true;
    case 0x407ad8: fn_00407ad8(c); return true;
    case 0x407add: fn_00407add(c); return true;
    case 0x407ae1: fn_00407ae1(c); return true;
    case 0x407ae3: fn_00407ae3(c); return true;
    case 0x407aea: fn_00407aea(c); return true;
    case 0x407aee: fn_00407aee(c); return true;
    case 0x407af5: fn_00407af5(c); return true;
    case 0x407afa: fn_00407afa(c); return true;
    case 0x407afe: fn_00407afe(c); return true;
    case 0x407b00: fn_00407b00(c); return true;
    case 0x407b07: fn_00407b07(c); return true;
    case 0x407b0f: fn_00407b0f(c); return true;
    case 0x407b16: fn_00407b16(c); return true;
    case 0x407b1b: fn_00407b1b(c); return true;
    case 0x407b1f: fn_00407b1f(c); return true;
    case 0x407b21: fn_00407b21(c); return true;
    case 0x407b28: fn_00407b28(c); return true;
    case 0x407b34: fn_00407b34(c); return true;
    case 0x407b3a: fn_00407b3a(c); return true;
    case 0x407b4c: fn_00407b4c(c); return true;
    case 0x407b52: fn_00407b52(c); return true;
    case 0x407b61: fn_00407b61(c); return true;
    case 0x407b68: fn_00407b68(c); return true;
    case 0x407b6d: fn_00407b6d(c); return true;
    case 0x407b71: fn_00407b71(c); return true;
    case 0x407b73: fn_00407b73(c); return true;
    case 0x407b7a: fn_00407b7a(c); return true;
    case 0x407b86: fn_00407b86(c); return true;
    case 0x407b8c: fn_00407b8c(c); return true;
    case 0x407b9e: fn_00407b9e(c); return true;
    case 0x407ba4: fn_00407ba4(c); return true;
    case 0x407ba8: fn_00407ba8(c); return true;
    case 0x407bae: fn_00407bae(c); return true;
    case 0x407bb9: fn_00407bb9(c); return true;
    case 0x407bbe: fn_00407bbe(c); return true;
    case 0x407bc2: fn_00407bc2(c); return true;
    case 0x407bc4: fn_00407bc4(c); return true;
    case 0x407bcb: fn_00407bcb(c); return true;
    case 0x407bd7: fn_00407bd7(c); return true;
    case 0x407bdd: fn_00407bdd(c); return true;
    case 0x407bef: fn_00407bef(c); return true;
    case 0x407bf5: fn_00407bf5(c); return true;
    case 0x407c04: fn_00407c04(c); return true;
    case 0x407c0b: fn_00407c0b(c); return true;
    case 0x407c10: fn_00407c10(c); return true;
    case 0x407c14: fn_00407c14(c); return true;
    case 0x407c16: fn_00407c16(c); return true;
    case 0x407c1d: fn_00407c1d(c); return true;
    case 0x407c29: fn_00407c29(c); return true;
    case 0x407c2f: fn_00407c2f(c); return true;
    case 0x407c41: fn_00407c41(c); return true;
    case 0x407c47: fn_00407c47(c); return true;
    case 0x407c4b: fn_00407c4b(c); return true;
    case 0x407c51: fn_00407c51(c); return true;
    case 0x407c99: fn_00407c99(c); return true;
    case 0x407c9b: fn_00407c9b(c); return true;
    case 0x407ca0: fn_00407ca0(c); return true;
    case 0x407ca8: fn_00407ca8(c); return true;
    case 0x407caa: fn_00407caa(c); return true;
    case 0x407cae: fn_00407cae(c); return true;
    case 0x407cb2: fn_00407cb2(c); return true;
    case 0x407cba: fn_00407cba(c); return true;
    case 0x407cc2: fn_00407cc2(c); return true;
    case 0x407cc4: fn_00407cc4(c); return true;
    case 0x407ccd: fn_00407ccd(c); return true;
    case 0x407cd9: fn_00407cd9(c); return true;
    case 0x407ce7: fn_00407ce7(c); return true;
    case 0x407d17: fn_00407d17(c); return true;
    case 0x407d1e: fn_00407d1e(c); return true;
    case 0x407d29: fn_00407d29(c); return true;
    case 0x407d2e: fn_00407d2e(c); return true;
    case 0x407d3c: fn_00407d3c(c); return true;
    case 0x407d50: fn_00407d50(c); return true;
    case 0x407d57: fn_00407d57(c); return true;
    case 0x407d60: fn_00407d60(c); return true;
    case 0x407d77: fn_00407d77(c); return true;
    case 0x407d80: fn_00407d80(c); return true;
    case 0x407d89: fn_00407d89(c); return true;
    case 0x407da1: fn_00407da1(c); return true;
    case 0x407da8: fn_00407da8(c); return true;
    case 0x407daf: fn_00407daf(c); return true;
    case 0x407db3: fn_00407db3(c); return true;
    case 0x407dbf: fn_00407dbf(c); return true;
    case 0x407dca: fn_00407dca(c); return true;
    case 0x407dce: fn_00407dce(c); return true;
    case 0x407dda: fn_00407dda(c); return true;
    case 0x407de3: fn_00407de3(c); return true;
    case 0x407deb: fn_00407deb(c); return true;
    case 0x407df0: fn_00407df0(c); return true;
    case 0x407df5: fn_00407df5(c); return true;
    case 0x407e01: fn_00407e01(c); return true;
    case 0x407e0c: fn_00407e0c(c); return true;
    case 0x407e14: fn_00407e14(c); return true;
    case 0x407e32: fn_00407e32(c); return true;
    case 0x407e3a: fn_00407e3a(c); return true;
    case 0x407e42: fn_00407e42(c); return true;
    case 0x407e53: fn_00407e53(c); return true;
    case 0x407e5d: fn_00407e5d(c); return true;
    case 0x407e74: fn_00407e74(c); return true;
    case 0x407e7c: fn_00407e7c(c); return true;
    case 0x407e85: fn_00407e85(c); return true;
    case 0x407e93: fn_00407e93(c); return true;
    case 0x407e9b: fn_00407e9b(c); return true;
    case 0x407ea3: fn_00407ea3(c); return true;
    case 0x407ec6: fn_00407ec6(c); return true;
    case 0x407ed1: fn_00407ed1(c); return true;
    case 0x407ed8: fn_00407ed8(c); return true;
    case 0x407ee6: fn_00407ee6(c); return true;
    case 0x407ef5: fn_00407ef5(c); return true;
    case 0x407efd: fn_00407efd(c); return true;
    case 0x407f12: fn_00407f12(c); return true;
    case 0x407f19: fn_00407f19(c); return true;
    case 0x407f20: fn_00407f20(c); return true;
    case 0x407f2c: fn_00407f2c(c); return true;
    case 0x407f36: fn_00407f36(c); return true;
    case 0x407f3a: fn_00407f3a(c); return true;
    case 0x407f42: fn_00407f42(c); return true;
    case 0x407f4a: fn_00407f4a(c); return true;
    case 0x407f4f: fn_00407f4f(c); return true;
    case 0x407f5c: fn_00407f5c(c); return true;
    case 0x407f6c: fn_00407f6c(c); return true;
    case 0x407f76: fn_00407f76(c); return true;
    case 0x407f7b: fn_00407f7b(c); return true;
    case 0x407f81: fn_00407f81(c); return true;
    case 0x407f89: fn_00407f89(c); return true;
    case 0x407f8e: fn_00407f8e(c); return true;
    case 0x407f9a: fn_00407f9a(c); return true;
    case 0x407fa5: fn_00407fa5(c); return true;
    case 0x407fac: fn_00407fac(c); return true;
    case 0x407fd1: fn_00407fd1(c); return true;
    case 0x407fe5: fn_00407fe5(c); return true;
    case 0x408035: fn_00408035(c); return true;
    case 0x40803e: fn_0040803e(c); return true;
    case 0x408046: fn_00408046(c); return true;
    case 0x40804e: fn_0040804e(c); return true;
    case 0x408056: fn_00408056(c); return true;
    case 0x40805b: fn_0040805b(c); return true;
    case 0x408063: fn_00408063(c); return true;
    case 0x40806e: fn_0040806e(c); return true;
    case 0x40807a: fn_0040807a(c); return true;
    case 0x408083: fn_00408083(c); return true;
    case 0x40808a: fn_0040808a(c); return true;
    case 0x4080af: fn_004080af(c); return true;
    case 0x4080b7: fn_004080b7(c); return true;
    case 0x4080c3: fn_004080c3(c); return true;
    case 0x4080cd: fn_004080cd(c); return true;
    case 0x4080da: fn_004080da(c); return true;
    case 0x4080e8: fn_004080e8(c); return true;
    case 0x4080ea: fn_004080ea(c); return true;
    case 0x4080f7: fn_004080f7(c); return true;
    case 0x408101: fn_00408101(c); return true;
    case 0x408108: fn_00408108(c); return true;
    case 0x40810e: fn_0040810e(c); return true;
    case 0x408111: fn_00408111(c); return true;
    case 0x408118: fn_00408118(c); return true;
    case 0x40812b: fn_0040812b(c); return true;
    case 0x40815e: fn_0040815e(c); return true;
    case 0x408160: fn_00408160(c); return true;
    case 0x408162: fn_00408162(c); return true;
    case 0x408178: fn_00408178(c); return true;
    case 0x408184: fn_00408184(c); return true;
    case 0x408188: fn_00408188(c); return true;
    case 0x40818c: fn_0040818c(c); return true;
    case 0x408194: fn_00408194(c); return true;
    case 0x40819e: fn_0040819e(c); return true;
    case 0x4081c0: fn_004081c0(c); return true;
    case 0x4081d1: fn_004081d1(c); return true;
    case 0x4081d9: fn_004081d9(c); return true;
    case 0x4081e7: fn_004081e7(c); return true;
    case 0x4081ef: fn_004081ef(c); return true;
    case 0x4081f6: fn_004081f6(c); return true;
    case 0x408202: fn_00408202(c); return true;
    case 0x40820e: fn_0040820e(c); return true;
    case 0x408224: fn_00408224(c); return true;
    case 0x40822f: fn_0040822f(c); return true;
    case 0x40823a: fn_0040823a(c); return true;
    case 0x408248: fn_00408248(c); return true;
    case 0x40824d: fn_0040824d(c); return true;
    case 0x408251: fn_00408251(c); return true;
    case 0x408253: fn_00408253(c); return true;
    case 0x40825c: fn_0040825c(c); return true;
    case 0x408260: fn_00408260(c); return true;
    case 0x40826b: fn_0040826b(c); return true;
    case 0x408279: fn_00408279(c); return true;
    case 0x40827e: fn_0040827e(c); return true;
    case 0x408282: fn_00408282(c); return true;
    case 0x408284: fn_00408284(c); return true;
    case 0x40828d: fn_0040828d(c); return true;
    case 0x408295: fn_00408295(c); return true;
    case 0x4082a0: fn_004082a0(c); return true;
    case 0x4082ae: fn_004082ae(c); return true;
    case 0x4082b3: fn_004082b3(c); return true;
    case 0x4082b7: fn_004082b7(c); return true;
    case 0x4082b9: fn_004082b9(c); return true;
    case 0x4082c2: fn_004082c2(c); return true;
    case 0x4082ce: fn_004082ce(c); return true;
    case 0x4082d4: fn_004082d4(c); return true;
    case 0x4082e0: fn_004082e0(c); return true;
    case 0x4082e6: fn_004082e6(c); return true;
    case 0x4082f5: fn_004082f5(c); return true;
    case 0x408300: fn_00408300(c); return true;
    case 0x40830e: fn_0040830e(c); return true;
    case 0x408313: fn_00408313(c); return true;
    case 0x408317: fn_00408317(c); return true;
    case 0x408319: fn_00408319(c); return true;
    case 0x408322: fn_00408322(c); return true;
    case 0x40832e: fn_0040832e(c); return true;
    case 0x408334: fn_00408334(c); return true;
    case 0x408340: fn_00408340(c); return true;
    case 0x408346: fn_00408346(c); return true;
    case 0x40834e: fn_0040834e(c); return true;
    case 0x408356: fn_00408356(c); return true;
    case 0x408361: fn_00408361(c); return true;
    case 0x40836f: fn_0040836f(c); return true;
    case 0x408374: fn_00408374(c); return true;
    case 0x408378: fn_00408378(c); return true;
    case 0x40837a: fn_0040837a(c); return true;
    case 0x408383: fn_00408383(c); return true;
    case 0x40838f: fn_0040838f(c); return true;
    case 0x408395: fn_00408395(c); return true;
    case 0x4083a1: fn_004083a1(c); return true;
    case 0x4083a7: fn_004083a7(c); return true;
    case 0x4083b6: fn_004083b6(c); return true;
    case 0x4083c1: fn_004083c1(c); return true;
    case 0x4083cf: fn_004083cf(c); return true;
    case 0x4083d4: fn_004083d4(c); return true;
    case 0x4083d8: fn_004083d8(c); return true;
    case 0x4083da: fn_004083da(c); return true;
    case 0x4083e3: fn_004083e3(c); return true;
    case 0x4083ef: fn_004083ef(c); return true;
    case 0x4083f5: fn_004083f5(c); return true;
    case 0x408401: fn_00408401(c); return true;
    case 0x408407: fn_00408407(c); return true;
    case 0x40840b: fn_0040840b(c); return true;
    case 0x408411: fn_00408411(c); return true;
    case 0x408459: fn_00408459(c); return true;
    case 0x408466: fn_00408466(c); return true;
    case 0x408476: fn_00408476(c); return true;
    case 0x408486: fn_00408486(c); return true;
    case 0x408493: fn_00408493(c); return true;
    case 0x40849d: fn_0040849d(c); return true;
    case 0x4084a1: fn_004084a1(c); return true;
    case 0x4084a5: fn_004084a5(c); return true;
    case 0x4084ad: fn_004084ad(c); return true;
    case 0x4084b8: fn_004084b8(c); return true;
    case 0x4084c0: fn_004084c0(c); return true;
    case 0x408513: fn_00408513(c); return true;
    case 0x408518: fn_00408518(c); return true;
    case 0x408520: fn_00408520(c); return true;
    case 0x408549: fn_00408549(c); return true;
    case 0x408550: fn_00408550(c); return true;
    case 0x40855b: fn_0040855b(c); return true;
    case 0x408562: fn_00408562(c); return true;
    case 0x408567: fn_00408567(c); return true;
    case 0x40856d: fn_0040856d(c); return true;
    case 0x408570: fn_00408570(c); return true;
    case 0x408580: fn_00408580(c); return true;
    default: return false;
    }
}
