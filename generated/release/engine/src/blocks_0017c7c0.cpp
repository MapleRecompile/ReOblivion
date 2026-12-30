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
__attribute__((noinline)) void fn_0057c7c0(X86 *RECOMP_CTX c) {
    {   /* 0057c7c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c7c1 PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057c7c6 MOV ESI,ECX */
    {   /* 0057c7c8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57c7cdu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57c7c8u; recomp_jump(c, 0x57c7cdu); return;
}
__attribute__((noinline)) void fn_0057c7cd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x10u));  /* 0057c7cd MOV ESI,dword ptr [ESI + 0x10] */
    {   /* 0057c7d0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c7d2u; recomp_jump(c, 0x57c83cu); return; }  /* 0057c7d2 JE 0x57c83c */
    c->eip = 0x57c7d2u; recomp_jump(c, 0x57c7d4u); return;
}
__attribute__((noinline)) void fn_0057c7d4(X86 *RECOMP_CTX c) {
    {   /* 0057c7d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x57c7d4u; recomp_jump(c, 0x57c7d5u); return;
}
__attribute__((noinline)) void fn_0057c7d5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x18u));  /* 0057c7d5 MOV EDI,dword ptr [ESI + 0x18] */
    c->r[0] = c->r[7];  /* 0057c7d8 MOV EAX,EDI */
    {   /* 0057c7da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c7dcu; recomp_jump(c, 0x57c834u); return; }  /* 0057c7dc JE 0x57c834 */
    c->eip = 0x57c7dcu; recomp_jump(c, 0x57c7deu); return;
}
__attribute__((noinline)) void fn_0057c7de(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0057c7de MOV EDI,EDI */
    c->eip = 0x57c7deu; recomp_jump(c, 0x57c7e0u); return;
}
__attribute__((noinline)) void fn_0057c7e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057c7e0 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057c7e3 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057c7e6 MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057c7ea CMP CX,0xfa6 */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfa6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057c7ef MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57c7f1u; recomp_jump(c, 0x57c7fbu); return; }  /* 0057c7f1 JE 0x57c7fb */
    c->eip = 0x57c7f1u; recomp_jump(c, 0x57c7f3u); return;
}
__attribute__((noinline)) void fn_0057c7f3(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57c7f3u; recomp_jump(c, 0x57c834u); return; }  /* 0057c7f3 JA 0x57c834 */
    c->eip = 0x57c7f3u; recomp_jump(c, 0x57c7f5u); return;
}
__attribute__((noinline)) void fn_0057c7f5(X86 *RECOMP_CTX c) {
    {   /* 0057c7f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c7f7u; recomp_jump(c, 0x57c7e0u); return; }  /* 0057c7f7 JNE 0x57c7e0 */
    c->eip = 0x57c7f7u; recomp_jump(c, 0x57c7f9u); return;
}
__attribute__((noinline)) void fn_0057c7f9(X86 *RECOMP_CTX c) {
    c->eip = 0x57c7f9u; recomp_jump(c, 0x57c834u); return;  /* 0057c7f9 JMP 0x57c834 */
}
__attribute__((noinline)) void fn_0057c7fb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057c7fb FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057c801 FLD float ptr [EDX + 0x4] */
    {   /* 0057c804 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057c806 FNSTSW AX */
    {   /* 0057c808 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57c80bu; recomp_jump(c, 0x57c834u); return; }  /* 0057c80b JNP 0x57c834 */
    c->eip = 0x57c80bu; recomp_jump(c, 0x57c80du); return;
}
__attribute__((noinline)) void fn_0057c80d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0057c80d MOV EAX,EDI */
    {   /* 0057c80f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c811u; recomp_jump(c, 0x57c82cu); return; }  /* 0057c811 JE 0x57c82c */
    c->eip = 0x57c811u; recomp_jump(c, 0x57c813u); return;
}
__attribute__((noinline)) void fn_0057c813(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057c813 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057c816 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057c819 MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057c81d CMP CX,0xfac */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfacu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057c822 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57c824u; recomp_jump(c, 0x57c83eu); return; }  /* 0057c824 JE 0x57c83e */
    c->eip = 0x57c824u; recomp_jump(c, 0x57c826u); return;
}
__attribute__((noinline)) void fn_0057c826(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57c826u; recomp_jump(c, 0x57c82cu); return; }  /* 0057c826 JA 0x57c82c */
    c->eip = 0x57c826u; recomp_jump(c, 0x57c828u); return;
}
__attribute__((noinline)) void fn_0057c828(X86 *RECOMP_CTX c) {
    {   /* 0057c828 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c82au; recomp_jump(c, 0x57c813u); return; }  /* 0057c82a JNE 0x57c813 */
    c->eip = 0x57c82au; recomp_jump(c, 0x57c82cu); return;
}
__attribute__((noinline)) void fn_0057c82c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057c82c FLD float ptr [0xa60f94] */
    c->eip = 0x57c82cu; recomp_jump(c, 0x57c832u); return;
}
__attribute__((noinline)) void fn_0057c832(X86 *RECOMP_CTX c) {
    {   /* 0057c832 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57c832u; recomp_jump(c, 0x57c834u); return;
}
__attribute__((noinline)) void fn_0057c834(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x10u));  /* 0057c834 MOV ESI,dword ptr [ESI + 0x10] */
    {   /* 0057c837 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c839u; recomp_jump(c, 0x57c7d5u); return; }  /* 0057c839 JNE 0x57c7d5 */
    c->eip = 0x57c839u; recomp_jump(c, 0x57c83bu); return;
}
__attribute__((noinline)) void fn_0057c83b(X86 *RECOMP_CTX c) {
    {   /* 0057c83b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x57c83bu; recomp_jump(c, 0x57c83cu); return;
}
__attribute__((noinline)) void fn_0057c83c(X86 *RECOMP_CTX c) {
    {   /* 0057c83c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057c83d RET */
}
__attribute__((noinline)) void fn_0057c83e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057c83e FLD float ptr [EDX + 0x4] */
    c->eip = 0x57c841u; recomp_jump(c, 0x57c832u); return;  /* 0057c841 JMP 0x57c832 */
}
__attribute__((noinline)) void fn_0057c850(X86 *RECOMP_CTX c) {
    {   /* 0057c850 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c851 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c852 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c853 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057c858 MOV ESI,ECX */
    {   /* 0057c85a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57c85fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57c85au; recomp_jump(c, 0x57c85fu); return;
}
__attribute__((noinline)) void fn_0057c85f(X86 *RECOMP_CTX c) {
    {   /* 0057c85f FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 0057c863 MOV EDI,dword ptr [ESI + 0x10] */
    {   /* 0057c866 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c868u; recomp_jump(c, 0x57c902u); return; }  /* 0057c868 JE 0x57c902 */
    c->eip = 0x57c868u; recomp_jump(c, 0x57c86eu); return;
}
__attribute__((noinline)) void fn_0057c86e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0057c86e MOV EDI,EDI */
    c->eip = 0x57c86eu; recomp_jump(c, 0x57c870u); return;
}
__attribute__((noinline)) void fn_0057c870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 0057c870 MOV EAX,dword ptr [EDI + 0x18] */
    {   /* 0057c873 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c875u; recomp_jump(c, 0x57c8adu); return; }  /* 0057c875 JE 0x57c8ad */
    c->eip = 0x57c875u; recomp_jump(c, 0x57c877u); return;
}
__attribute__((noinline)) void fn_0057c877(X86 *RECOMP_CTX c) {
    c->eip = 0x57c877u; recomp_jump(c, 0x57c880u); return;  /* 0057c877 JMP 0x57c880 */
}
__attribute__((noinline)) void fn_0057c880(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057c880 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057c883 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057c886 MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057c88a CMP CX,0xfa6 */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfa6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057c88f MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57c891u; recomp_jump(c, 0x57c89bu); return; }  /* 0057c891 JE 0x57c89b */
    c->eip = 0x57c891u; recomp_jump(c, 0x57c893u); return;
}
__attribute__((noinline)) void fn_0057c893(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57c893u; recomp_jump(c, 0x57c8adu); return; }  /* 0057c893 JA 0x57c8ad */
    c->eip = 0x57c893u; recomp_jump(c, 0x57c895u); return;
}
__attribute__((noinline)) void fn_0057c895(X86 *RECOMP_CTX c) {
    {   /* 0057c895 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c897u; recomp_jump(c, 0x57c880u); return; }  /* 0057c897 JNE 0x57c880 */
    c->eip = 0x57c897u; recomp_jump(c, 0x57c899u); return;
}
__attribute__((noinline)) void fn_0057c899(X86 *RECOMP_CTX c) {
    c->eip = 0x57c899u; recomp_jump(c, 0x57c8adu); return;  /* 0057c899 JMP 0x57c8ad */
}
__attribute__((noinline)) void fn_0057c89b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057c89b FLD float ptr [0x9f5b50] */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057c8a1 FLD float ptr [EDX + 0x4] */
    {   /* 0057c8a4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057c8a6 FNSTSW AX */
    {   /* 0057c8a8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57c8abu; recomp_jump(c, 0x57c8c3u); return; }  /* 0057c8ab JNP 0x57c8c3 */
    c->eip = 0x57c8abu; recomp_jump(c, 0x57c8adu); return;
}
__attribute__((noinline)) void fn_0057c8ad(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x10u));  /* 0057c8ad MOV ESI,dword ptr [EDI + 0x10] */
    {   /* 0057c8b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c8b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c8b4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57c8b9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x57c8b4u; recomp_jump(c, 0x57c8b9u); return;
}
__attribute__((noinline)) void fn_0057c8b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0057c8b9 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0057c8bc ADD ESP,0x8 */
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
    {   /* 0057c8bf CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c8c1u; recomp_jump(c, 0x57c8f7u); return; }  /* 0057c8c1 JNE 0x57c8f7 */
    c->eip = 0x57c8c1u; recomp_jump(c, 0x57c8c3u); return;
}
__attribute__((noinline)) void fn_0057c8c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 0057c8c3 MOV EAX,dword ptr [EDI + 0x18] */
    {   /* 0057c8c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c8c8u; recomp_jump(c, 0x57c8e9u); return; }  /* 0057c8c8 JE 0x57c8e9 */
    c->eip = 0x57c8c8u; recomp_jump(c, 0x57c8cau); return;
}
__attribute__((noinline)) void fn_0057c8ca(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0057c8ca LEA EBX,dword ptr [EBX] */
    c->eip = 0x57c8cau; recomp_jump(c, 0x57c8d0u); return;
}
__attribute__((noinline)) void fn_0057c8d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057c8d0 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057c8d3 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057c8d6 MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057c8da CMP CX,0xfab */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfabu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057c8df MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57c8e1u; recomp_jump(c, 0x57c90au); return; }  /* 0057c8e1 JE 0x57c90a */
    c->eip = 0x57c8e1u; recomp_jump(c, 0x57c8e3u); return;
}
__attribute__((noinline)) void fn_0057c8e3(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57c8e3u; recomp_jump(c, 0x57c8e9u); return; }  /* 0057c8e3 JA 0x57c8e9 */
    c->eip = 0x57c8e3u; recomp_jump(c, 0x57c8e5u); return;
}
__attribute__((noinline)) void fn_0057c8e5(X86 *RECOMP_CTX c) {
    {   /* 0057c8e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c8e7u; recomp_jump(c, 0x57c8d0u); return; }  /* 0057c8e7 JNE 0x57c8d0 */
    c->eip = 0x57c8e7u; recomp_jump(c, 0x57c8e9u); return;
}
__attribute__((noinline)) void fn_0057c8e9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057c8e9 FLD float ptr [0xa60f94] */
    c->eip = 0x57c8e9u; recomp_jump(c, 0x57c8efu); return;
}
__attribute__((noinline)) void fn_0057c8ef(X86 *RECOMP_CTX c) {
    {   /* 0057c8ef FADD float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0057c8f3 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57c8f3u; recomp_jump(c, 0x57c8f7u); return;
}
__attribute__((noinline)) void fn_0057c8f7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0057c8f7 MOV EDI,dword ptr [EDI + 0x10] */
    {   /* 0057c8fa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c8fcu; recomp_jump(c, 0x57c870u); return; }  /* 0057c8fc JNE 0x57c870 */
    c->eip = 0x57c8fcu; recomp_jump(c, 0x57c902u); return;
}
__attribute__((noinline)) void fn_0057c902(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0057c902 FLD float ptr [ESP + 0x8] */
    {   /* 0057c906 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057c907 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057c908 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057c909 RET */
}
__attribute__((noinline)) void fn_0057c90a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057c90a FLD float ptr [EDX + 0x4] */
    c->eip = 0x57c90du; recomp_jump(c, 0x57c8efu); return;  /* 0057c90d JMP 0x57c8ef */
}
__attribute__((noinline)) void fn_0057c910(X86 *RECOMP_CTX c) {
    {   /* 0057c910 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0057c911 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0057c913 MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 0057c916 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c918u; recomp_jump(c, 0x57c96cu); return; }  /* 0057c918 JE 0x57c96c */
    c->eip = 0x57c918u; recomp_jump(c, 0x57c91au); return;
}
__attribute__((noinline)) void fn_0057c91a(X86 *RECOMP_CTX c) {
    {   /* 0057c91a CMP word ptr [EAX + 0x14],0x0 */
        uint32_t ad_ = (c->r[0] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x57c91fu; recomp_jump(c, 0x57c96cu); return; }  /* 0057c91f JE 0x57c96c */
    c->eip = 0x57c91fu; recomp_jump(c, 0x57c921u); return;
}
__attribute__((noinline)) void fn_0057c921(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0057c921 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 0057c924 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0057c925 MOV ESI,dword ptr [EAX] */
    {   /* 0057c927 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c928 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057c92a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c92cu; recomp_jump(c, 0x57c96au); return; }  /* 0057c92c JE 0x57c96a */
    c->eip = 0x57c92cu; recomp_jump(c, 0x57c92eu); return;
}
__attribute__((noinline)) void fn_0057c92e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0057c92e MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0057c930 MOV ECX,ESI */
    {   /* 0057c932 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x57c935u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57c932u; recomp_jump(c, 0x57c935u); return;
}
__attribute__((noinline)) void fn_0057c935(X86 *RECOMP_CTX c) {
    {   /* 0057c935 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c937u; recomp_jump(c, 0x57c94eu); return; }  /* 0057c937 JE 0x57c94e */
    c->eip = 0x57c937u; recomp_jump(c, 0x57c939u); return;
}
__attribute__((noinline)) void fn_0057c939(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0057c939 LEA ESP,dword ptr [ESP] */
    c->eip = 0x57c939u; recomp_jump(c, 0x57c940u); return;
}
__attribute__((noinline)) void fn_0057c940(X86 *RECOMP_CTX c) {
    {   /* 0057c940 CMP EAX,0xb49394 */
        uint32_t a_ = c->r[0], b_ = 0xb49394u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c945u; recomp_jump(c, 0x57c963u); return; }  /* 0057c945 JE 0x57c963 */
    c->eip = 0x57c945u; recomp_jump(c, 0x57c947u); return;
}
__attribute__((noinline)) void fn_0057c947(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0057c947 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0057c94a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c94cu; recomp_jump(c, 0x57c940u); return; }  /* 0057c94c JNE 0x57c940 */
    c->eip = 0x57c94cu; recomp_jump(c, 0x57c94eu); return;
}
__attribute__((noinline)) void fn_0057c94e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0057c94e MOV ECX,dword ptr [EBX + 0x24] */
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0057c951 MOV EDX,dword ptr [ECX + 0x10] */
    {   /* 0057c954 INC EDI */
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
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 0057c955 MOVZX EAX,DI */
    c->r[6] = rd32((c->r[2] + c->r[0] * 4u));  /* 0057c958 MOV ESI,dword ptr [EDX + EAX*0x4] */
    {   /* 0057c95b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c95du; recomp_jump(c, 0x57c92eu); return; }  /* 0057c95d JNE 0x57c92e */
    c->eip = 0x57c95du; recomp_jump(c, 0x57c95fu); return;
}
__attribute__((noinline)) void fn_0057c95f(X86 *RECOMP_CTX c) {
    {   /* 0057c95f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057c960 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057c961 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057c962 RET */
}
__attribute__((noinline)) void fn_0057c963(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0057c963 MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x57c963u; recomp_jump(c, 0x57c96au); return;
}
__attribute__((noinline)) void fn_0057c96a(X86 *RECOMP_CTX c) {
    {   /* 0057c96a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057c96b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x57c96bu; recomp_jump(c, 0x57c96cu); return;
}
__attribute__((noinline)) void fn_0057c96c(X86 *RECOMP_CTX c) {
    {   /* 0057c96c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057c96d RET */
}
__attribute__((noinline)) void fn_0057c970(X86 *RECOMP_CTX c) {
    {   /* 0057c970 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0057c971 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0057c975 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c977u; recomp_jump(c, 0x57ca36u); return; }  /* 0057c977 JE 0x57ca36 */
    c->eip = 0x57c977u; recomp_jump(c, 0x57c97du); return;
}
__attribute__((noinline)) void fn_0057c97d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[3])) & 0xffu);  /* 0057c97d MOV AL,byte ptr [EBX] */
    {   /* 0057c97f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c981u; recomp_jump(c, 0x57ca36u); return; }  /* 0057c981 JE 0x57ca36 */
    c->eip = 0x57c981u; recomp_jump(c, 0x57c987u); return;
}
__attribute__((noinline)) void fn_0057c987(X86 *RECOMP_CTX c) {
    {   /* 0057c987 CMP AL,0x26 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x26u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057c989 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c98a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c98bu; recomp_jump(c, 0x57c9c8u); return; }  /* 0057c98b JNE 0x57c9c8 */
    c->eip = 0x57c98bu; recomp_jump(c, 0x57c98du); return;
}
__attribute__((noinline)) void fn_0057c98d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1bu;  /* 0057c98d MOV EAX,0x1b */
    c->eip = 0x57c98du; recomp_jump(c, 0x57c992u); return;
}
__attribute__((noinline)) void fn_0057c992(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0057c992 SHL EAX,0x4 */
    c->r[6] = rd32((c->r[0] + 0xae2164u));  /* 0057c995 MOV ESI,dword ptr [EAX + 0xae2164] */
    {   /* 0057c99b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c99du; recomp_jump(c, 0x57c9c2u); return; }  /* 0057c99d JE 0x57c9c2 */
    c->eip = 0x57c99du; recomp_jump(c, 0x57c99fu); return;
}
__attribute__((noinline)) void fn_0057c99f(X86 *RECOMP_CTX c) {
    ;  /* 0057c99f NOP */
    c->eip = 0x57c99fu; recomp_jump(c, 0x57c9a0u); return;
}
__attribute__((noinline)) void fn_0057c9a0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0057c9a0 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0057c9a3 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0057c9a6 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0057c9a9 CMP byte ptr [EAX],0x0 */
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
    c->r[6] = rd32(c->r[6]);  /* 0057c9ac MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x57c9aeu; recomp_jump(c, 0x57c9beu); return; }  /* 0057c9ae JE 0x57c9be */
    c->eip = 0x57c9aeu; recomp_jump(c, 0x57c9b0u); return;
}
__attribute__((noinline)) void fn_0057c9b0(X86 *RECOMP_CTX c) {
    {   /* 0057c9b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c9b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057c9b2 CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x57c9b7u);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x57c9b2u; recomp_jump(c, 0x57c9b7u); return;
}
__attribute__((noinline)) void fn_0057c9b7(X86 *RECOMP_CTX c) {
    {   /* 0057c9b7 ADD ESP,0x8 */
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
    {   /* 0057c9ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c9bcu; recomp_jump(c, 0x57ca2du); return; }  /* 0057c9bc JE 0x57ca2d */
    c->eip = 0x57c9bcu; recomp_jump(c, 0x57c9beu); return;
}
__attribute__((noinline)) void fn_0057c9be(X86 *RECOMP_CTX c) {
    {   /* 0057c9be TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57c9c0u; recomp_jump(c, 0x57c9a0u); return; }  /* 0057c9c0 JNE 0x57c9a0 */
    c->eip = 0x57c9c0u; recomp_jump(c, 0x57c9c2u); return;
}
__attribute__((noinline)) void fn_0057c9c2(X86 *RECOMP_CTX c) {
    {   /* 0057c9c2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057c9c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057c9c4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057c9c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057c9c7 RET */
}
__attribute__((noinline)) void fn_0057c9c8(X86 *RECOMP_CTX c) {
    {   /* 0057c9c8 CMP AL,0x5f */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57c9cau; recomp_jump(c, 0x57c9e7u); return; }  /* 0057c9ca JE 0x57c9e7 */
    c->eip = 0x57c9cau; recomp_jump(c, 0x57c9ccu); return;
}
__attribute__((noinline)) void fn_0057c9cc(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0057c9cc MOVSX EAX,AL */
    {   /* 0057c9cf SUB EAX,0x40 */
        uint32_t a_ = c->r[0], b_ = 0x40u;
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
    {   /* 0057c9d2 CMP EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x57c9d5u; recomp_jump(c, 0x57c9dau); return; }  /* 0057c9d5 JLE 0x57c9da */
    c->eip = 0x57c9d5u; recomp_jump(c, 0x57c9d7u); return;
}
__attribute__((noinline)) void fn_0057c9d7(X86 *RECOMP_CTX c) {
    {   /* 0057c9d7 SUB EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x57c9d7u; recomp_jump(c, 0x57c9dau); return;
}
__attribute__((noinline)) void fn_0057c9da(X86 *RECOMP_CTX c) {
    {   /* 0057c9da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57c9dcu; recomp_jump(c, 0x57c9e3u); return; }  /* 0057c9dc JL 0x57c9e3 */
    c->eip = 0x57c9dcu; recomp_jump(c, 0x57c9deu); return;
}
__attribute__((noinline)) void fn_0057c9de(X86 *RECOMP_CTX c) {
    {   /* 0057c9de CMP EAX,0x1a */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x57c9e1u; recomp_jump(c, 0x57c992u); return; }  /* 0057c9e1 JLE 0x57c992 */
    c->eip = 0x57c9e1u; recomp_jump(c, 0x57c9e3u); return;
}
__attribute__((noinline)) void fn_0057c9e3(X86 *RECOMP_CTX c) {
    {   /* 0057c9e3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57c9e5u; recomp_jump(c, 0x57c992u); return;  /* 0057c9e5 JMP 0x57c992 */
}
__attribute__((noinline)) void fn_0057c9e7(X86 *RECOMP_CTX c) {
    {   /* 0057c9e7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057c9e9 CMP word ptr [0xabf09e],DI */
        uint32_t ad_ = 0xabf09eu;
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x57c9f0u; recomp_jump(c, 0x57c9c2u); return; }  /* 0057c9f0 JBE 0x57c9c2 */
    c->eip = 0x57c9f0u; recomp_jump(c, 0x57c9f2u); return;
}
__attribute__((noinline)) void fn_0057c9f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabf098u);  /* 0057c9f2 MOV EAX,dword ptr [0xabf098] */
    c->r[6] = rd32((c->r[0] + c->r[7] * 4u));  /* 0057c9f7 MOV ESI,dword ptr [EAX + EDI*0x4] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057c9fa MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0057c9fd CMP byte ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x57ca00u; recomp_jump(c, 0x57ca12u); return; }  /* 0057ca00 JE 0x57ca12 */
    c->eip = 0x57ca00u; recomp_jump(c, 0x57ca02u); return;
}
__attribute__((noinline)) void fn_0057ca02(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0057ca02 MOV EAX,ECX */
    {   /* 0057ca04 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ca05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ca06 CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x57ca0bu);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x57ca06u; recomp_jump(c, 0x57ca0bu); return;
}
__attribute__((noinline)) void fn_0057ca0b(X86 *RECOMP_CTX c) {
    {   /* 0057ca0b ADD ESP,0x8 */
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
    {   /* 0057ca0e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ca10u; recomp_jump(c, 0x57ca24u); return; }  /* 0057ca10 JE 0x57ca24 */
    c->eip = 0x57ca10u; recomp_jump(c, 0x57ca12u); return;
}
__attribute__((noinline)) void fn_0057ca12(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(0xabf09eu));  /* 0057ca12 MOVZX EDX,word ptr [0xabf09e] */
    {   /* 0057ca19 INC EDI */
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
    {   /* 0057ca1a CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x57ca1cu; recomp_jump(c, 0x57c9f2u); return; }  /* 0057ca1c JB 0x57c9f2 */
    c->eip = 0x57ca1cu; recomp_jump(c, 0x57ca1eu); return;
}
__attribute__((noinline)) void fn_0057ca1e(X86 *RECOMP_CTX c) {
    {   /* 0057ca1e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ca1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ca20 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ca22 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ca23 RET */
}
__attribute__((noinline)) void fn_0057ca24(X86 *RECOMP_CTX c) {
    {   /* 0057ca24 INC dword ptr [ESI + 0x4] */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    c->r[0] = rd32(c->r[6]);  /* 0057ca27 MOV EAX,dword ptr [ESI] */
    {   /* 0057ca29 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ca2a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ca2b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ca2c RET */
}
__attribute__((noinline)) void fn_0057ca2d(X86 *RECOMP_CTX c) {
    {   /* 0057ca2d INC dword ptr [EDI + 0x4] */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    c->r[0] = rd32(c->r[7]);  /* 0057ca30 MOV EAX,dword ptr [EDI] */
    {   /* 0057ca32 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ca33 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ca34 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ca35 RET */
}
__attribute__((noinline)) void fn_0057ca36(X86 *RECOMP_CTX c) {
    {   /* 0057ca36 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ca38 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ca39 RET */
}
__attribute__((noinline)) void fn_0057ca40(X86 *RECOMP_CTX c) {
    {   /* 0057ca40 SUB ESP,0x104 */
        uint32_t a_ = c->r[4], b_ = 0x104u;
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
    c->r[0] = rd32(0xad3404u);  /* 0057ca46 MOV EAX,dword ptr [0xad3404] */
    {   /* 0057ca4b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ca4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x110u));  /* 0057ca4d MOV EDI,dword ptr [ESP + 0x110] */
    {   /* 0057ca54 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ca56 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[0]));  /* 0057ca58 MOV dword ptr [ESP + 0x108],EAX */
    if (c->eflags_zf) { c->eip = 0x57ca5fu; recomp_jump(c, 0x57cadeu); return; }  /* 0057ca5f JE 0x57cade */
    c->eip = 0x57ca5fu; recomp_jump(c, 0x57ca61u); return;
}
__attribute__((noinline)) void fn_0057ca61(X86 *RECOMP_CTX c) {
    {   /* 0057ca61 CMP byte ptr [EDI],BL */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ca63u; recomp_jump(c, 0x57cadeu); return; }  /* 0057ca63 JE 0x57cade */
    c->eip = 0x57ca63u; recomp_jump(c, 0x57ca65u); return;
}
__attribute__((noinline)) void fn_0057ca65(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x114u));  /* 0057ca65 MOV EDX,dword ptr [ESP + 0x114] */
    {   /* 0057ca6c CMP EDX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57ca6eu; recomp_jump(c, 0x57cadeu); return; }  /* 0057ca6e JE 0x57cade */
    c->eip = 0x57ca6eu; recomp_jump(c, 0x57ca70u); return;
}
__attribute__((noinline)) void fn_0057ca70(X86 *RECOMP_CTX c) {
    {   /* 0057ca70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ca71 OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[3]));  /* 0057ca74 MOV byte ptr [EDX],BL */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 0057ca76 MOV byte ptr [ESP + 0xc],BL */
    {   /* 0057ca7a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 0057ca7c LEA ESP,dword ptr [ESP] */
    c->eip = 0x57ca7cu; recomp_jump(c, 0x57ca80u); return;
}
__attribute__((noinline)) void fn_0057ca80(X86 *RECOMP_CTX c) {
    {   /* 0057ca80 CMP byte ptr [EAX + EDI*0x1],BL */
        uint32_t ad_ = (c->r[0] + c->r[7]);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ca83u; recomp_jump(c, 0x57cabbu); return; }  /* 0057ca83 JE 0x57cabb */
    c->eip = 0x57ca83u; recomp_jump(c, 0x57ca85u); return;
}
__attribute__((noinline)) void fn_0057ca85(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + c->r[2] + 0x1u), (uint8_t)((uint8_t)c->r[3]));  /* 0057ca85 MOV byte ptr [EAX + EDX*0x1 + 0x1],BL */
    wr8((c->r[4] + c->r[0] + 0xdu), (uint8_t)((uint8_t)c->r[3]));  /* 0057ca89 MOV byte ptr [ESP + EAX*0x1 + 0xd],BL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + c->r[7]))) & 0xffu);  /* 0057ca8d MOV CL,byte ptr [EAX + EDI*0x1] */
    {   /* 0057ca90 CMP CL,0x28 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ca93u; recomp_jump(c, 0x57ca99u); return; }  /* 0057ca93 JNE 0x57ca99 */
    c->eip = 0x57ca93u; recomp_jump(c, 0x57ca95u); return;
}
__attribute__((noinline)) void fn_0057ca95(X86 *RECOMP_CTX c) {
    {   /* 0057ca95 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ca97u; recomp_jump(c, 0x57cab3u); return;  /* 0057ca97 JMP 0x57cab3 */
}
__attribute__((noinline)) void fn_0057ca99(X86 *RECOMP_CTX c) {
    {   /* 0057ca99 CMP CL,0x29 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x29u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ca9cu; recomp_jump(c, 0x57caa5u); return; }  /* 0057ca9c JNE 0x57caa5 */
    c->eip = 0x57ca9cu; recomp_jump(c, 0x57ca9eu); return;
}
__attribute__((noinline)) void fn_0057ca9e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x100u;  /* 0057ca9e MOV EAX,0x100 */
    c->eip = 0x57caa3u; recomp_jump(c, 0x57cab3u); return;  /* 0057caa3 JMP 0x57cab3 */
}
__attribute__((noinline)) void fn_0057caa5(X86 *RECOMP_CTX c) {
    {   /* 0057caa5 CMP ESI,EBX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57caa7u; recomp_jump(c, 0x57caafu); return; }  /* 0057caa7 JL 0x57caaf */
    c->eip = 0x57caa7u; recomp_jump(c, 0x57caa9u); return;
}
__attribute__((noinline)) void fn_0057caa9(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + c->r[2]), (uint8_t)((uint8_t)c->r[1]));  /* 0057caa9 MOV byte ptr [ESI + EDX*0x1],CL */
    {   /* 0057caac INC ESI */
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
    c->eip = 0x57caadu; recomp_jump(c, 0x57cab3u); return;  /* 0057caad JMP 0x57cab3 */
}
__attribute__((noinline)) void fn_0057caaf(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[1]));  /* 0057caaf MOV byte ptr [ESP + EAX*0x1 + 0xc],CL */
    c->eip = 0x57caafu; recomp_jump(c, 0x57cab3u); return;
}
__attribute__((noinline)) void fn_0057cab3(X86 *RECOMP_CTX c) {
    {   /* 0057cab3 INC EAX */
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
    {   /* 0057cab4 CMP EAX,0xff */
        uint32_t a_ = c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57cab9u; recomp_jump(c, 0x57ca80u); return; }  /* 0057cab9 JL 0x57ca80 */
    c->eip = 0x57cab9u; recomp_jump(c, 0x57cabbu); return;
}
__attribute__((noinline)) void fn_0057cabb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0057cabb LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0057cabf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cac0 CALL 0x57c970 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cac5u);
        recomp_call(c, 0x57c970u);
    }
    c->eip = 0x57cac0u; recomp_jump(c, 0x57cac5u); return;
}
__attribute__((noinline)) void fn_0057cac5(X86 *RECOMP_CTX c) {
    {   /* 0057cac5 ADD ESP,0x4 */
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
    {   /* 0057cac8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057cac9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057caca POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x100u));  /* 0057cacb MOV ECX,dword ptr [ESP + 0x100] */
    {   /* 0057cad2 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57cad7u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57cad2u; recomp_jump(c, 0x57cad7u); return;
}
__attribute__((noinline)) void fn_0057cad7(X86 *RECOMP_CTX c) {
    {   /* 0057cad7 ADD ESP,0x104 */
        uint32_t a_ = c->r[4], b_ = 0x104u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cadd RET */
}
__attribute__((noinline)) void fn_0057cade(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x108u));  /* 0057cade MOV ECX,dword ptr [ESP + 0x108] */
    {   /* 0057cae5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cae6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057cae8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057cae9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57caeeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57cae9u; recomp_jump(c, 0x57caeeu); return;
}
__attribute__((noinline)) void fn_0057caee(X86 *RECOMP_CTX c) {
    {   /* 0057caee ADD ESP,0x104 */
        uint32_t a_ = c->r[4], b_ = 0x104u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057caf4 RET */
}
__attribute__((noinline)) void fn_0057cb00(X86 *RECOMP_CTX c) {
    {   /* 0057cb00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0057cb01 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0057cb05 CMP ESI,0x2710 */
        uint32_t a_ = c->r[6], b_ = 0x2710u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57cb0bu; recomp_jump(c, 0x57cb45u); return; }  /* 0057cb0b JL 0x57cb45 */
    c->eip = 0x57cb0bu; recomp_jump(c, 0x57cb0du); return;
}
__attribute__((noinline)) void fn_0057cb0d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x68db8badu;  /* 0057cb0d MOV EAX,0x68db8bad */
    imul32(c, (uint32_t)(c->r[6]));  /* 0057cb12 IMUL ESI */
    c->r[2] = sar32_f(c, c->r[2], 0xcu);  /* 0057cb14 SAR EDX,0xc */
    c->r[0] = c->r[2];  /* 0057cb17 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0057cb19 SHR EAX,0x1f */
    {   /* 0057cb1c ADD EAX,EDX */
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
    c->r[2] = rd32(0xabf098u);  /* 0057cb1e MOV EDX,dword ptr [0xabf098] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x2710u);  /* 0057cb24 IMUL EAX,EAX,0x2710 */
    c->r[1] = c->r[6];  /* 0057cb2a MOV ECX,ESI */
    {   /* 0057cb2c SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[2] + c->r[1] * 4u));  /* 0057cb2e MOV EAX,dword ptr [EDX + ECX*0x4] */
    {   /* 0057cb31 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cb33u; recomp_jump(c, 0x57cb41u); return; }  /* 0057cb33 JE 0x57cb41 */
    c->eip = 0x57cb33u; recomp_jump(c, 0x57cb35u); return;
}
__attribute__((noinline)) void fn_0057cb35(X86 *RECOMP_CTX c) {
    {   /* 0057cb35 CMP ESI,dword ptr [EAX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cb37u; recomp_jump(c, 0x57cb41u); return; }  /* 0057cb37 JNE 0x57cb41 */
    c->eip = 0x57cb37u; recomp_jump(c, 0x57cb39u); return;
}
__attribute__((noinline)) void fn_0057cb39(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0057cb39 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0057cb3c CMP byte ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x57cb3fu; recomp_jump(c, 0x57cb7bu); return; }  /* 0057cb3f JNE 0x57cb7b */
    c->eip = 0x57cb3fu; recomp_jump(c, 0x57cb41u); return;
}
__attribute__((noinline)) void fn_0057cb41(X86 *RECOMP_CTX c) {
    {   /* 0057cb41 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057cb43 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cb44 RET */
}
__attribute__((noinline)) void fn_0057cb45(X86 *RECOMP_CTX c) {
    c->r[2] = 0xae2164u;  /* 0057cb45 MOV EDX,0xae2164 */
    {   /* 0057cb4a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x57cb4bu; recomp_jump(c, 0x57cb50u); return;  /* 0057cb4b JMP 0x57cb50 */
}
__attribute__((noinline)) void fn_0057cb50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 0057cb50 MOV EAX,dword ptr [EDX] */
    {   /* 0057cb52 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cb54u; recomp_jump(c, 0x57cb6du); return; }  /* 0057cb54 JE 0x57cb6d */
    c->eip = 0x57cb54u; recomp_jump(c, 0x57cb56u); return;
}
__attribute__((noinline)) void fn_0057cb56(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x8u);  /* 0057cb56 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 0057cb59 MOV ECX,dword ptr [ECX] */
    {   /* 0057cb5b CMP ESI,dword ptr [ECX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057cb5d MOV EAX,dword ptr [EAX] */
    if (!c->eflags_zf) { c->eip = 0x57cb5fu; recomp_jump(c, 0x57cb69u); return; }  /* 0057cb5f JNE 0x57cb69 */
    c->eip = 0x57cb5fu; recomp_jump(c, 0x57cb61u); return;
}
__attribute__((noinline)) void fn_0057cb61(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0057cb61 MOV EDI,dword ptr [ECX + 0x8] */
    {   /* 0057cb64 CMP byte ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x57cb67u; recomp_jump(c, 0x57cb7du); return; }  /* 0057cb67 JNE 0x57cb7d */
    c->eip = 0x57cb67u; recomp_jump(c, 0x57cb69u); return;
}
__attribute__((noinline)) void fn_0057cb69(X86 *RECOMP_CTX c) {
    {   /* 0057cb69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cb6bu; recomp_jump(c, 0x57cb56u); return; }  /* 0057cb6b JNE 0x57cb56 */
    c->eip = 0x57cb6bu; recomp_jump(c, 0x57cb6du); return;
}
__attribute__((noinline)) void fn_0057cb6d(X86 *RECOMP_CTX c) {
    {   /* 0057cb6d ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0057cb70 CMP EDX,0xae2324 */
        uint32_t a_ = c->r[2], b_ = 0xae2324u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57cb76u; recomp_jump(c, 0x57cb50u); return; }  /* 0057cb76 JL 0x57cb50 */
    c->eip = 0x57cb76u; recomp_jump(c, 0x57cb78u); return;
}
__attribute__((noinline)) void fn_0057cb78(X86 *RECOMP_CTX c) {
    {   /* 0057cb78 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cb79 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57cb79u; recomp_jump(c, 0x57cb7bu); return;
}
__attribute__((noinline)) void fn_0057cb7b(X86 *RECOMP_CTX c) {
    {   /* 0057cb7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cb7c RET */
}
__attribute__((noinline)) void fn_0057cb7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0057cb7d MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0057cb80 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cb81 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cb82 RET */
}
__attribute__((noinline)) void fn_0057cb90(X86 *RECOMP_CTX c) {
    {   /* 0057cb90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057cb91 MOV ESI,ECX */
    {   /* 0057cb93 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cb95u; recomp_jump(c, 0x57cbabu); return; }  /* 0057cb95 JE 0x57cbab */
    c->eip = 0x57cb95u; recomp_jump(c, 0x57cb97u); return;
}
__attribute__((noinline)) void fn_0057cb97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0057cb97 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0057cb9a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cb9cu; recomp_jump(c, 0x57cbafu); return; }  /* 0057cb9c JE 0x57cbaf */
    c->eip = 0x57cb9cu; recomp_jump(c, 0x57cb9eu); return;
}
__attribute__((noinline)) void fn_0057cb9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0057cb9e MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0057cba1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cba3u; recomp_jump(c, 0x57cbafu); return; }  /* 0057cba3 JE 0x57cbaf */
    c->eip = 0x57cba3u; recomp_jump(c, 0x57cba5u); return;
}
__attribute__((noinline)) void fn_0057cba5(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057cba5 MOV ESI,EAX */
    {   /* 0057cba7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cba9u; recomp_jump(c, 0x57cb97u); return; }  /* 0057cba9 JNE 0x57cb97 */
    c->eip = 0x57cba9u; recomp_jump(c, 0x57cbabu); return;
}
__attribute__((noinline)) void fn_0057cbab(X86 *RECOMP_CTX c) {
    {   /* 0057cbab XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057cbad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cbae RET */
}
__attribute__((noinline)) void fn_0057cbaf(X86 *RECOMP_CTX c) {
    {   /* 0057cbaf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cbb1u; recomp_jump(c, 0x57cbabu); return; }  /* 0057cbb1 JE 0x57cbab */
    c->eip = 0x57cbb1u; recomp_jump(c, 0x57cbb3u); return;
}
__attribute__((noinline)) void fn_0057cbb3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057cbb3 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0057cbb5 MOV ECX,ESI */
    {   /* 0057cbb7 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57cbbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57cbb7u; recomp_jump(c, 0x57cbbau); return;
}
__attribute__((noinline)) void fn_0057cbba(X86 *RECOMP_CTX c) {
    {   /* 0057cbba CMP EAX,0x389 */
        uint32_t a_ = c->r[0], b_ = 0x389u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cbbfu; recomp_jump(c, 0x57cbabu); return; }  /* 0057cbbf JNE 0x57cbab */
    c->eip = 0x57cbbfu; recomp_jump(c, 0x57cbc1u); return;
}
__attribute__((noinline)) void fn_0057cbc1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0057cbc1 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0057cbc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cbc5 RET */
}
__attribute__((noinline)) void fn_0057cbd0(X86 *RECOMP_CTX c) {
    {   /* 0057cbd0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cbd1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x34u));  /* 0057cbd2 MOV ESI,dword ptr [ECX + 0x34] */
    {   /* 0057cbd5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057cbd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x57cbd8u; recomp_jump(c, 0x57cc09u); return; }  /* 0057cbd8 JE 0x57cc09 */
    c->eip = 0x57cbd8u; recomp_jump(c, 0x57cbdau); return;
}
__attribute__((noinline)) void fn_0057cbda(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0057cbda MOV EBX,dword ptr [ESP + 0x10] */
    c->r[7] = c->r[7];  /* 0057cbde MOV EDI,EDI */
    c->eip = 0x57cbdeu; recomp_jump(c, 0x57cbe0u); return;
}
__attribute__((noinline)) void fn_0057cbe0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0057cbe0 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0057cbe3 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0057cbe6 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 0057cbe9 MOV ESI,dword ptr [ESI] */
    {   /* 0057cbeb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cbec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cbed CALL 0x963037 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cbf2u);
        recomp_call(c, 0x963037u);
    }
    c->eip = 0x57cbedu; recomp_jump(c, 0x57cbf2u); return;
}
__attribute__((noinline)) void fn_0057cbf2(X86 *RECOMP_CTX c) {
    {   /* 0057cbf2 ADD ESP,0x8 */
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
    {   /* 0057cbf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cbf7u; recomp_jump(c, 0x57cc11u); return; }  /* 0057cbf7 JE 0x57cc11 */
    c->eip = 0x57cbf7u; recomp_jump(c, 0x57cbf9u); return;
}
__attribute__((noinline)) void fn_0057cbf9(X86 *RECOMP_CTX c) {
    {   /* 0057cbf9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057cbfa MOV ECX,EDI */
    {   /* 0057cbfc CALL 0x57cbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cc01u);
        recomp_call(c, 0x57cbd0u);
    }
    c->eip = 0x57cbfcu; recomp_jump(c, 0x57cc01u); return;
}
__attribute__((noinline)) void fn_0057cc01(X86 *RECOMP_CTX c) {
    {   /* 0057cc01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cc03u; recomp_jump(c, 0x57cc0bu); return; }  /* 0057cc03 JNE 0x57cc0b */
    c->eip = 0x57cc03u; recomp_jump(c, 0x57cc05u); return;
}
__attribute__((noinline)) void fn_0057cc05(X86 *RECOMP_CTX c) {
    {   /* 0057cc05 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cc07u; recomp_jump(c, 0x57cbe0u); return; }  /* 0057cc07 JNE 0x57cbe0 */
    c->eip = 0x57cc07u; recomp_jump(c, 0x57cc09u); return;
}
__attribute__((noinline)) void fn_0057cc09(X86 *RECOMP_CTX c) {
    {   /* 0057cc09 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57cc09u; recomp_jump(c, 0x57cc0bu); return;
}
__attribute__((noinline)) void fn_0057cc0b(X86 *RECOMP_CTX c) {
    {   /* 0057cc0b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cc0c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057cc0d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057cc0e RET 0x4 */
}
__attribute__((noinline)) void fn_0057cc11(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0057cc11 MOV EAX,EDI */
    {   /* 0057cc13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cc14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057cc15 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057cc16 RET 0x4 */
}
__attribute__((noinline)) void fn_0057cc20(X86 *RECOMP_CTX c) {
    {   /* 0057cc20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cc21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0057cc22 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x34u));  /* 0057cc24 MOV ESI,dword ptr [EDI + 0x34] */
    {   /* 0057cc27 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cc29u; recomp_jump(c, 0x57cc46u); return; }  /* 0057cc29 JE 0x57cc46 */
    c->eip = 0x57cc29u; recomp_jump(c, 0x57cc2bu); return;
}
__attribute__((noinline)) void fn_0057cc2b(X86 *RECOMP_CTX c) {
    c->eip = 0x57cc2bu; recomp_jump(c, 0x57cc30u); return;  /* 0057cc2b JMP 0x57cc30 */
}
__attribute__((noinline)) void fn_0057cc30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057cc30 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0057cc33 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0057cc35 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 0057cc38 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x57cc3au; recomp_jump(c, 0x57cc42u); return; }  /* 0057cc3a JE 0x57cc42 */
    c->eip = 0x57cc3au; recomp_jump(c, 0x57cc3cu); return;
}
__attribute__((noinline)) void fn_0057cc3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0057cc3c MOV EAX,dword ptr [ECX] */
    {   /* 0057cc3e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cc40 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x57cc42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57cc40u; recomp_jump(c, 0x57cc42u); return;
}
__attribute__((noinline)) void fn_0057cc42(X86 *RECOMP_CTX c) {
    {   /* 0057cc42 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cc44u; recomp_jump(c, 0x57cc30u); return; }  /* 0057cc44 JNE 0x57cc30 */
    c->eip = 0x57cc44u; recomp_jump(c, 0x57cc46u); return;
}
__attribute__((noinline)) void fn_0057cc46(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x30u);  /* 0057cc46 LEA ECX,dword ptr [EDI + 0x30] */
    {   /* 0057cc49 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cc4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x57cc4bu; recomp_jump(c, 0x564b40u); return;  /* 0057cc4b JMP 0x564b40 */
}
__attribute__((noinline)) void fn_0057cc50(X86 *RECOMP_CTX c) {
    {   /* 0057cc50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x34u));  /* 0057cc51 MOV EDI,dword ptr [ECX + 0x34] */
    {   /* 0057cc54 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cc56u; recomp_jump(c, 0x57cc93u); return; }  /* 0057cc56 JE 0x57cc93 */
    c->eip = 0x57cc56u; recomp_jump(c, 0x57cc58u); return;
}
__attribute__((noinline)) void fn_0057cc58(X86 *RECOMP_CTX c) {
    {   /* 0057cc58 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 0057cc59 LEA ESP,dword ptr [ESP] */
    c->eip = 0x57cc59u; recomp_jump(c, 0x57cc60u); return;
}
__attribute__((noinline)) void fn_0057cc60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0057cc60 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = (c->r[7] + 0x8u);  /* 0057cc63 LEA EAX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[1] + 0x18u));  /* 0057cc66 MOV EAX,dword ptr [ECX + 0x18] */
    {   /* 0057cc69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[7]);  /* 0057cc6b MOV EDI,dword ptr [EDI] */
    if (c->eflags_zf) { c->eip = 0x57cc6du; recomp_jump(c, 0x57cc89u); return; }  /* 0057cc6d JE 0x57cc89 */
    c->eip = 0x57cc6du; recomp_jump(c, 0x57cc6fu); return;
}
__attribute__((noinline)) void fn_0057cc6f(X86 *RECOMP_CTX c) {
    ;  /* 0057cc6f NOP */
    c->eip = 0x57cc6fu; recomp_jump(c, 0x57cc70u); return;
}
__attribute__((noinline)) void fn_0057cc70(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0057cc70 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[0] + 0x8u);  /* 0057cc73 LEA EDX,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0x18u))) & 0xffffu);  /* 0057cc76 MOV DX,word ptr [ESI + 0x18] */
    {   /* 0057cc7a CMP DX,0xfa4 */
        uint32_t a_ = (uint16_t)c->r[2], b_ = 0xfa4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057cc7f MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57cc81u; recomp_jump(c, 0x57cc95u); return; }  /* 0057cc81 JE 0x57cc95 */
    c->eip = 0x57cc81u; recomp_jump(c, 0x57cc83u); return;
}
__attribute__((noinline)) void fn_0057cc83(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57cc83u; recomp_jump(c, 0x57cc89u); return; }  /* 0057cc83 JA 0x57cc89 */
    c->eip = 0x57cc83u; recomp_jump(c, 0x57cc85u); return;
}
__attribute__((noinline)) void fn_0057cc85(X86 *RECOMP_CTX c) {
    {   /* 0057cc85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cc87u; recomp_jump(c, 0x57cc70u); return; }  /* 0057cc87 JNE 0x57cc70 */
    c->eip = 0x57cc87u; recomp_jump(c, 0x57cc89u); return;
}
__attribute__((noinline)) void fn_0057cc89(X86 *RECOMP_CTX c) {
    {   /* 0057cc89 CALL 0x57cc50 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cc8eu);
        recomp_call(c, 0x57cc50u);
    }
    c->eip = 0x57cc89u; recomp_jump(c, 0x57cc8eu); return;
}
__attribute__((noinline)) void fn_0057cc8e(X86 *RECOMP_CTX c) {
    {   /* 0057cc8e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cc90u; recomp_jump(c, 0x57cc60u); return; }  /* 0057cc90 JNE 0x57cc60 */
    c->eip = 0x57cc90u; recomp_jump(c, 0x57cc92u); return;
}
__attribute__((noinline)) void fn_0057cc92(X86 *RECOMP_CTX c) {
    {   /* 0057cc92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x57cc92u; recomp_jump(c, 0x57cc93u); return;
}
__attribute__((noinline)) void fn_0057cc93(X86 *RECOMP_CTX c) {
    {   /* 0057cc93 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cc94 RET */
}
__attribute__((noinline)) void fn_0057cc95(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057cc95 FLD float ptr [0x9f5b50] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057cc9b FLD float ptr [ESI + 0x4] */
    {   /* 0057cc9e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057cca0 FNSTSW AX */
    {   /* 0057cca2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57cca5u; recomp_jump(c, 0x57cc89u); return; }  /* 0057cca5 JP 0x57cc89 */
    c->eip = 0x57cca5u; recomp_jump(c, 0x57cca7u); return;
}
__attribute__((noinline)) void fn_0057cca7(X86 *RECOMP_CTX c) {
    {   /* 0057cca7 OR dword ptr [ECX + 0x2c],0x100 */
        uint32_t ad_ = (c->r[1] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x100u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ccaeu; recomp_jump(c, 0x57cc8eu); return;  /* 0057ccae JMP 0x57cc8e */
}
__attribute__((noinline)) void fn_0057ccb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0057ccb0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057ccb6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ccb8 PUSH 0x981c8b */
        uint32_t v_ = 0x981c8bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ccbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057ccbe MOV dword ptr FS:[0x0],ESP */
    {   /* 0057ccc5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0057ccc6 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0057ccca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0057cccb MOV EBP,ECX */
    c->r[1] = rd32((c->r[5] + 0x28u));  /* 0057cccd MOV ECX,dword ptr [EBP + 0x28] */
    {   /* 0057ccd0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ccd2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ccd3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x57ccd4u; recomp_jump(c, 0x57cd4du); return; }  /* 0057ccd4 JE 0x57cd4d */
    c->eip = 0x57ccd4u; recomp_jump(c, 0x57ccd6u); return;
}
__attribute__((noinline)) void fn_0057ccd6(X86 *RECOMP_CTX c) {
    {   /* 0057ccd6 CMP dword ptr [ECX + 0x4],EBX */
        uint32_t ad_ = (c->r[1] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x57ccd9u; recomp_jump(c, 0x57cd46u); return; }  /* 0057ccd9 JNE 0x57cd46 */
    c->eip = 0x57ccd9u; recomp_jump(c, 0x57ccdbu); return;
}
__attribute__((noinline)) void fn_0057ccdb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0057ccdb FLD float ptr [ECX + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0057ccde FLD float ptr [ESP + 0x28] */
    {   /* 0057cce2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057cce4 FNSTSW AX */
    {   /* 0057cce6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57cce9u; recomp_jump(c, 0x57cd94u); return; }  /* 0057cce9 JNP 0x57cd94 */
    c->eip = 0x57cce9u; recomp_jump(c, 0x57ccefu); return;
}
__attribute__((noinline)) void fn_0057ccef(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0057ccef MOV ESI,dword ptr [ECX] */
    c->r[7] = rd32((c->r[6] + 0x28u));  /* 0057ccf1 MOV EDI,dword ptr [ESI + 0x28] */
    c->r[0] = c->r[7];  /* 0057ccf4 MOV EAX,EDI */
    {   /* 0057ccf6 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ccf8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ccfau; recomp_jump(c, 0x57cd0du); return; }  /* 0057ccfa JE 0x57cd0d */
    c->eip = 0x57ccfau; recomp_jump(c, 0x57ccfcu); return;
}
__attribute__((noinline)) void fn_0057ccfc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0057ccfc LEA ESP,dword ptr [ESP] */
    c->eip = 0x57ccfcu; recomp_jump(c, 0x57cd00u); return;
}
__attribute__((noinline)) void fn_0057cd00(X86 *RECOMP_CTX c) {
    {   /* 0057cd00 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x57cd02u; recomp_jump(c, 0x57cd11u); return; }  /* 0057cd02 JE 0x57cd11 */
    c->eip = 0x57cd02u; recomp_jump(c, 0x57cd04u); return;
}
__attribute__((noinline)) void fn_0057cd04(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0057cd04 MOV EDX,EAX */
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0057cd06 MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 0057cd09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cd0bu; recomp_jump(c, 0x57cd00u); return; }  /* 0057cd0b JNE 0x57cd00 */
    c->eip = 0x57cd0bu; recomp_jump(c, 0x57cd0du); return;
}
__attribute__((noinline)) void fn_0057cd0d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0057cd0d MOV ECX,EDI */
    c->eip = 0x57cd0fu; recomp_jump(c, 0x57cd49u); return;  /* 0057cd0f JMP 0x57cd49 */
}
__attribute__((noinline)) void fn_0057cd11(X86 *RECOMP_CTX c) {
    {   /* 0057cd11 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cd13u; recomp_jump(c, 0x57cd0du); return; }  /* 0057cd13 JE 0x57cd0d */
    c->eip = 0x57cd13u; recomp_jump(c, 0x57cd15u); return;
}
__attribute__((noinline)) void fn_0057cd15(X86 *RECOMP_CTX c) {
    {   /* 0057cd15 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cd17u; recomp_jump(c, 0x57cd2eu); return; }  /* 0057cd17 JE 0x57cd2e */
    c->eip = 0x57cd17u; recomp_jump(c, 0x57cd19u); return;
}
__attribute__((noinline)) void fn_0057cd19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0057cd19 MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 0057cd1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[1]));  /* 0057cd1d MOV dword ptr [EDX + 0x14],ECX */
    c->r[6] = c->r[1];  /* 0057cd20 MOV ESI,ECX */
    {   /* 0057cd22 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cd27u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57cd22u; recomp_jump(c, 0x57cd27u); return;
}
__attribute__((noinline)) void fn_0057cd27(X86 *RECOMP_CTX c) {
    {   /* 0057cd27 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0057cd2a MOV ECX,ESI */
    c->eip = 0x57cd2cu; recomp_jump(c, 0x57cd49u); return;  /* 0057cd2c JMP 0x57cd49 */
}
__attribute__((noinline)) void fn_0057cd2e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x14u));  /* 0057cd2e MOV EDX,dword ptr [EAX + 0x14] */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[2]));  /* 0057cd31 MOV dword ptr [ESI + 0x28],EDX */
    c->r[1] = rd32(c->r[1]);  /* 0057cd34 MOV ECX,dword ptr [ECX] */
    c->r[6] = rd32((c->r[1] + 0x28u));  /* 0057cd36 MOV ESI,dword ptr [ECX + 0x28] */
    {   /* 0057cd39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cd3a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cd3fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57cd3au; recomp_jump(c, 0x57cd3fu); return;
}
__attribute__((noinline)) void fn_0057cd3f(X86 *RECOMP_CTX c) {
    {   /* 0057cd3f ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0057cd42 MOV ECX,ESI */
    c->eip = 0x57cd44u; recomp_jump(c, 0x57cd49u); return;  /* 0057cd44 JMP 0x57cd49 */
}
__attribute__((noinline)) void fn_0057cd46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x14u));  /* 0057cd46 MOV ECX,dword ptr [ECX + 0x14] */
    c->eip = 0x57cd46u; recomp_jump(c, 0x57cd49u); return;
}
__attribute__((noinline)) void fn_0057cd49(X86 *RECOMP_CTX c) {
    {   /* 0057cd49 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cd4bu; recomp_jump(c, 0x57ccd6u); return; }  /* 0057cd4b JNE 0x57ccd6 */
    c->eip = 0x57cd4bu; recomp_jump(c, 0x57cd4du); return;
}
__attribute__((noinline)) void fn_0057cd4d(X86 *RECOMP_CTX c) {
    {   /* 0057cd4d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0057cd4e MOV ECX,EBP */
    {   /* 0057cd50 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cd55u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57cd50u; recomp_jump(c, 0x57cd55u); return;
}
__attribute__((noinline)) void fn_0057cd55(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0057cd55 FLD float ptr [ESP + 0x28] */
    {   /* 0057cd59 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057cd5b FNSTSW AX */
    {   /* 0057cd5d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57cd60u; recomp_jump(c, 0x57cd94u); return; }  /* 0057cd60 JNP 0x57cd94 */
    c->eip = 0x57cd60u; recomp_jump(c, 0x57cd62u); return;
}
__attribute__((noinline)) void fn_0057cd62(X86 *RECOMP_CTX c) {
    {   /* 0057cd62 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cd64 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cd69u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57cd64u; recomp_jump(c, 0x57cd69u); return;
}
__attribute__((noinline)) void fn_0057cd69(X86 *RECOMP_CTX c) {
    {   /* 0057cd69 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0057cd6c MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0057cd70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0057cd72 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x57cd7au; recomp_jump(c, 0x57cd94u); return; }  /* 0057cd7a JE 0x57cd94 */
    c->eip = 0x57cd7au; recomp_jump(c, 0x57cd7cu); return;
}
__attribute__((noinline)) void fn_0057cd7c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0057cd7c MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0057cd80 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0057cd84 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0057cd85 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0057cd89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cd8a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cd8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cd8c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057cd8d MOV ECX,EAX */
    {   /* 0057cd8f CALL 0x57c570 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cd94u);
        recomp_call(c, 0x57c570u);
    }
    c->eip = 0x57cd8fu; recomp_jump(c, 0x57cd94u); return;
}
__attribute__((noinline)) void fn_0057cd94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057cd94 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0057cd98 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cd99 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057cd9a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057cd9b MOV dword ptr FS:[0x0],ECX */
    {   /* 0057cda2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057cda3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0057cda6 RET 0x10 */
}
__attribute__((noinline)) void fn_0057cdb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0057cdb0 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 0057cdb3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0057cdb5 MOV EDX,dword ptr [ESP + 0x4] */
    if (c->eflags_zf) { c->eip = 0x57cdb9u; recomp_jump(c, 0x57cdccu); return; }  /* 0057cdb9 JE 0x57cdcc */
    c->eip = 0x57cdb9u; recomp_jump(c, 0x57cdbbu); return;
}
__attribute__((noinline)) void fn_0057cdbb(X86 *RECOMP_CTX c) {
    c->eip = 0x57cdbbu; recomp_jump(c, 0x57cdc0u); return;  /* 0057cdbb JMP 0x57cdc0 */
}
__attribute__((noinline)) void fn_0057cdc0(X86 *RECOMP_CTX c) {
    {   /* 0057cdc0 CMP dword ptr [EAX + 0x4],EDX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cdc3u; recomp_jump(c, 0x57cdd5u); return; }  /* 0057cdc3 JE 0x57cdd5 */
    c->eip = 0x57cdc3u; recomp_jump(c, 0x57cdc5u); return;
}
__attribute__((noinline)) void fn_0057cdc5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0057cdc5 MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 0057cdc8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cdcau; recomp_jump(c, 0x57cdc0u); return; }  /* 0057cdca JNE 0x57cdc0 */
    c->eip = 0x57cdcau; recomp_jump(c, 0x57cdccu); return;
}
__attribute__((noinline)) void fn_0057cdcc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0057cdcc MOV dword ptr [ESP + 0x4],EDX */
    c->eip = 0x57cdd0u; recomp_jump(c, 0x57c6b0u); return;  /* 0057cdd0 JMP 0x57c6b0 */
}
__attribute__((noinline)) void fn_0057cdd5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0057cdd5 FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057cdd8 RET 0x4 */
}
__attribute__((noinline)) void fn_0057cde0(X86 *RECOMP_CTX c) {
    {   /* 0057cde0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cde1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cde2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0057cde3 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x24u));  /* 0057cde5 MOV ESI,dword ptr [EDI + 0x24] */
    {   /* 0057cde8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cdeau; recomp_jump(c, 0x57ce4eu); return; }  /* 0057cdea JE 0x57ce4e */
    c->eip = 0x57cdeau; recomp_jump(c, 0x57cdecu); return;
}
__attribute__((noinline)) void fn_0057cdec(X86 *RECOMP_CTX c) {
    {   /* 0057cdec CALL 0x57c910 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cdf1u);
        recomp_call(c, 0x57c910u);
    }
    c->eip = 0x57cdecu; recomp_jump(c, 0x57cdf1u); return;
}
__attribute__((noinline)) void fn_0057cdf1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x104u));  /* 0057cdf1 MOV EAX,dword ptr [ESI + 0x104] */
    {   /* 0057cdf7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cdf9u; recomp_jump(c, 0x57ce47u); return; }  /* 0057cdf9 JE 0x57ce47 */
    c->eip = 0x57cdf9u; recomp_jump(c, 0x57cdfbu); return;
}
__attribute__((noinline)) void fn_0057cdfb(X86 *RECOMP_CTX c) {
    {   /* 0057cdfb PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cdfd CALL 0x775f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ce02u);
        recomp_call(c, 0x775f20u);
    }
    c->eip = 0x57cdfdu; recomp_jump(c, 0x57ce02u); return;
}
__attribute__((noinline)) void fn_0057ce02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x104u));  /* 0057ce02 MOV ECX,dword ptr [ESI + 0x104] */
    c->r[0] = rd32(c->r[1]);  /* 0057ce08 MOV EAX,dword ptr [ECX] */
    {   /* 0057ce0a ADD ESP,0x4 */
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
    {   /* 0057ce0d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0057ce0e LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0057ce12 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce13 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x57ce19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57ce13u; recomp_jump(c, 0x57ce19u); return;
}
__attribute__((noinline)) void fn_0057ce19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0057ce19 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0057ce1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ce1fu; recomp_jump(c, 0x57ce3du); return; }  /* 0057ce1f JE 0x57ce3d */
    c->eip = 0x57ce1fu; recomp_jump(c, 0x57ce21u); return;
}
__attribute__((noinline)) void fn_0057ce21(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057ce21 MOV ESI,EAX */
    {   /* 0057ce23 ADD EAX,0x4 */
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
    {   /* 0057ce26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce27 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x57ce2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57ce27u; recomp_jump(c, 0x57ce2du); return;
}
__attribute__((noinline)) void fn_0057ce2d(X86 *RECOMP_CTX c) {
    {   /* 0057ce2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ce2fu; recomp_jump(c, 0x57ce3du); return; }  /* 0057ce2f JNE 0x57ce3d */
    c->eip = 0x57ce2fu; recomp_jump(c, 0x57ce31u); return;
}
__attribute__((noinline)) void fn_0057ce31(X86 *RECOMP_CTX c) {
    {   /* 0057ce31 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ce33u; recomp_jump(c, 0x57ce3du); return; }  /* 0057ce33 JE 0x57ce3d */
    c->eip = 0x57ce33u; recomp_jump(c, 0x57ce35u); return;
}
__attribute__((noinline)) void fn_0057ce35(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057ce35 MOV EAX,dword ptr [ESI] */
    {   /* 0057ce37 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ce39 MOV ECX,ESI */
    {   /* 0057ce3b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x57ce3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57ce3bu; recomp_jump(c, 0x57ce3du); return;
}
__attribute__((noinline)) void fn_0057ce3d(X86 *RECOMP_CTX c) {
    {   /* 0057ce3d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce3f CALL 0x775f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ce44u);
        recomp_call(c, 0x775f20u);
    }
    c->eip = 0x57ce3fu; recomp_jump(c, 0x57ce44u); return;
}
__attribute__((noinline)) void fn_0057ce44(X86 *RECOMP_CTX c) {
    {   /* 0057ce44 ADD ESP,0x4 */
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
    c->eip = 0x57ce44u; recomp_jump(c, 0x57ce47u); return;
}
__attribute__((noinline)) void fn_0057ce47(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x24u), (uint32_t)(0x0u));  /* 0057ce47 MOV dword ptr [EDI + 0x24],0x0 */
    c->eip = 0x57ce47u; recomp_jump(c, 0x57ce4eu); return;
}
__attribute__((noinline)) void fn_0057ce4e(X86 *RECOMP_CTX c) {
    {   /* 0057ce4e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ce4f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ce50 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ce51 RET */
}
__attribute__((noinline)) void fn_0057ce60(X86 *RECOMP_CTX c) {
    {   /* 0057ce60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0057ce61 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0057ce65 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ce67u; recomp_jump(c, 0x57ce6du); return; }  /* 0057ce67 JNE 0x57ce6d */
    c->eip = 0x57ce67u; recomp_jump(c, 0x57ce69u); return;
}
__attribute__((noinline)) void fn_0057ce69(X86 *RECOMP_CTX c) {
    {   /* 0057ce69 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ce6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ce6c RET */
}
__attribute__((noinline)) void fn_0057ce6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057ce6d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0057ce70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ce72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0057ce73 MOV EDI,dword ptr [ESP + 0x10] */
    if (c->eflags_zf) { c->eip = 0x57ce77u; recomp_jump(c, 0x57ce8cu); return; }  /* 0057ce77 JE 0x57ce8c */
    c->eip = 0x57ce77u; recomp_jump(c, 0x57ce79u); return;
}
__attribute__((noinline)) void fn_0057ce79(X86 *RECOMP_CTX c) {
    {   /* 0057ce79 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce7b CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x57ce80u);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x57ce7bu; recomp_jump(c, 0x57ce80u); return;
}
__attribute__((noinline)) void fn_0057ce80(X86 *RECOMP_CTX c) {
    {   /* 0057ce80 ADD ESP,0x8 */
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
    {   /* 0057ce83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ce85u; recomp_jump(c, 0x57ce8cu); return; }  /* 0057ce85 JNE 0x57ce8c */
    c->eip = 0x57ce85u; recomp_jump(c, 0x57ce87u); return;
}
__attribute__((noinline)) void fn_0057ce87(X86 *RECOMP_CTX c) {
    {   /* 0057ce87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0057ce88 MOV EAX,ESI */
    {   /* 0057ce8a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ce8b RET */
}
__attribute__((noinline)) void fn_0057ce8c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 0057ce8c MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 0057ce8f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ce91u; recomp_jump(c, 0x57ceacu); return; }  /* 0057ce91 JE 0x57ceac */
    c->eip = 0x57ce91u; recomp_jump(c, 0x57ce93u); return;
}
__attribute__((noinline)) void fn_0057ce93(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x8u);  /* 0057ce93 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0057ce96 MOV EAX,dword ptr [EAX] */
    c->r[6] = rd32(c->r[6]);  /* 0057ce98 MOV ESI,dword ptr [ESI] */
    {   /* 0057ce9a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ce9c CALL 0x57ce60 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cea1u);
        recomp_call(c, 0x57ce60u);
    }
    c->eip = 0x57ce9cu; recomp_jump(c, 0x57cea1u); return;
}
__attribute__((noinline)) void fn_0057cea1(X86 *RECOMP_CTX c) {
    {   /* 0057cea1 ADD ESP,0x8 */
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
    {   /* 0057cea4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cea6u; recomp_jump(c, 0x57ceaeu); return; }  /* 0057cea6 JNE 0x57ceae */
    c->eip = 0x57cea6u; recomp_jump(c, 0x57cea8u); return;
}
__attribute__((noinline)) void fn_0057cea8(X86 *RECOMP_CTX c) {
    {   /* 0057cea8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ceaau; recomp_jump(c, 0x57ce93u); return; }  /* 0057ceaa JNE 0x57ce93 */
    c->eip = 0x57ceaau; recomp_jump(c, 0x57ceacu); return;
}
__attribute__((noinline)) void fn_0057ceac(X86 *RECOMP_CTX c) {
    {   /* 0057ceac XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ceacu; recomp_jump(c, 0x57ceaeu); return;
}
__attribute__((noinline)) void fn_0057ceae(X86 *RECOMP_CTX c) {
    {   /* 0057ceae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ceaf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ceb0 RET */
}
__attribute__((noinline)) void fn_0057cec0(X86 *RECOMP_CTX c) {
    {   /* 0057cec0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0057cec1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0057cec5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cec7u; recomp_jump(c, 0x57cee6u); return; }  /* 0057cec7 JE 0x57cee6 */
    c->eip = 0x57cec7u; recomp_jump(c, 0x57cec9u); return;
}
__attribute__((noinline)) void fn_0057cec9(X86 *RECOMP_CTX c) {
    {   /* 0057cec9 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057cece MOV ECX,ESI */
    {   /* 0057ced0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ced5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57ced0u; recomp_jump(c, 0x57ced5u); return;
}
__attribute__((noinline)) void fn_0057ced5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057ced5 FILD dword ptr [ESP + 0xc] */
    {   /* 0057ced9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057cedb FNSTSW AX */
    {   /* 0057cedd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57cee0u; recomp_jump(c, 0x57cee6u); return; }  /* 0057cee0 JP 0x57cee6 */
    c->eip = 0x57cee0u; recomp_jump(c, 0x57cee2u); return;
}
__attribute__((noinline)) void fn_0057cee2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057cee2 MOV EAX,ESI */
    {   /* 0057cee4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cee5 RET */
}
__attribute__((noinline)) void fn_0057cee6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 0057cee6 MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 0057cee9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ceeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x57ceecu; recomp_jump(c, 0x57cf0bu); return; }  /* 0057ceec JE 0x57cf0b */
    c->eip = 0x57ceecu; recomp_jump(c, 0x57ceeeu); return;
}
__attribute__((noinline)) void fn_0057ceee(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0057ceee MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x57ceeeu; recomp_jump(c, 0x57cef2u); return;
}
__attribute__((noinline)) void fn_0057cef2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x8u);  /* 0057cef2 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0057cef5 MOV EAX,dword ptr [EAX] */
    c->r[6] = rd32(c->r[6]);  /* 0057cef7 MOV ESI,dword ptr [ESI] */
    {   /* 0057cef9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cefa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cefb CALL 0x57cec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cf00u);
        recomp_call(c, 0x57cec0u);
    }
    c->eip = 0x57cefbu; recomp_jump(c, 0x57cf00u); return;
}
__attribute__((noinline)) void fn_0057cf00(X86 *RECOMP_CTX c) {
    {   /* 0057cf00 ADD ESP,0x8 */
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
    {   /* 0057cf03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cf05u; recomp_jump(c, 0x57cf0du); return; }  /* 0057cf05 JNE 0x57cf0d */
    c->eip = 0x57cf05u; recomp_jump(c, 0x57cf07u); return;
}
__attribute__((noinline)) void fn_0057cf07(X86 *RECOMP_CTX c) {
    {   /* 0057cf07 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cf09u; recomp_jump(c, 0x57cef2u); return; }  /* 0057cf09 JNE 0x57cef2 */
    c->eip = 0x57cf09u; recomp_jump(c, 0x57cf0bu); return;
}
__attribute__((noinline)) void fn_0057cf0b(X86 *RECOMP_CTX c) {
    {   /* 0057cf0b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57cf0bu; recomp_jump(c, 0x57cf0du); return;
}
__attribute__((noinline)) void fn_0057cf0d(X86 *RECOMP_CTX c) {
    {   /* 0057cf0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057cf0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cf0f RET */
}
__attribute__((noinline)) void fn_0057cf10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0057cf10 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0057cf14 CMP EAX,0x3e9 */
        uint32_t a_ = c->r[0], b_ = 0x3e9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57cf19u; recomp_jump(c, 0x57cf41u); return; }  /* 0057cf19 JL 0x57cf41 */
    c->eip = 0x57cf19u; recomp_jump(c, 0x57cf1bu); return;
}
__attribute__((noinline)) void fn_0057cf1b(X86 *RECOMP_CTX c) {
    {   /* 0057cf1b CMP EAX,0x41b */
        uint32_t a_ = c->r[0], b_ = 0x41bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57cf20u; recomp_jump(c, 0x57cf41u); return; }  /* 0057cf20 JG 0x57cf41 */
    c->eip = 0x57cf20u; recomp_jump(c, 0x57cf22u); return;
}
__attribute__((noinline)) void fn_0057cf22(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(0xabee72u));  /* 0057cf22 MOVZX EDX,word ptr [0xabee72] */
    c->r[1] = (c->r[0] + 0xfffffc17u);  /* 0057cf29 LEA ECX,dword ptr [EAX + -0x3e9] */
    {   /* 0057cf2f CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x57cf31u; recomp_jump(c, 0x57cf41u); return; }  /* 0057cf31 JBE 0x57cf41 */
    c->eip = 0x57cf31u; recomp_jump(c, 0x57cf33u); return;
}
__attribute__((noinline)) void fn_0057cf33(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xabee6cu);  /* 0057cf33 MOV ECX,dword ptr [0xabee6c] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u + 0xfffff05cu));  /* 0057cf39 MOV EAX,dword ptr [ECX + EAX*0x4 + -0xfa4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cf40 RET */
}
__attribute__((noinline)) void fn_0057cf41(X86 *RECOMP_CTX c) {
    {   /* 0057cf41 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057cf43 RET */
}
__attribute__((noinline)) void fn_0057cf50(X86 *RECOMP_CTX c) {
    {   /* 0057cf50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057cf51 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0057cf53 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0057cf56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cf58u; recomp_jump(c, 0x57cf9eu); return; }  /* 0057cf58 JE 0x57cf9e */
    c->eip = 0x57cf58u; recomp_jump(c, 0x57cf5au); return;
}
__attribute__((noinline)) void fn_0057cf5a(X86 *RECOMP_CTX c) {
    {   /* 0057cf5a CMP word ptr [EAX + 0x20a],0x0 */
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
    {   /* 0057cf62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57cf63u; recomp_jump(c, 0x57cf69u); return; }  /* 0057cf63 JA 0x57cf69 */
    c->eip = 0x57cf63u; recomp_jump(c, 0x57cf65u); return;
}
__attribute__((noinline)) void fn_0057cf65(X86 *RECOMP_CTX c) {
    {   /* 0057cf65 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57cf67u; recomp_jump(c, 0x57cf71u); return;  /* 0057cf67 JMP 0x57cf71 */
}
__attribute__((noinline)) void fn_0057cf69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x204u));  /* 0057cf69 MOV EAX,dword ptr [EAX + 0x204] */
    c->r[7] = rd32(c->r[0]);  /* 0057cf6f MOV EDI,dword ptr [EAX] */
    c->eip = 0x57cf6fu; recomp_jump(c, 0x57cf71u); return;
}
__attribute__((noinline)) void fn_0057cf71(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0057cf71 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0057cf73 MOV ECX,ESI */
    {   /* 0057cf75 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57cf78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57cf75u; recomp_jump(c, 0x57cf78u); return;
}
__attribute__((noinline)) void fn_0057cf78(X86 *RECOMP_CTX c) {
    {   /* 0057cf78 CMP EAX,0x386 */
        uint32_t a_ = c->r[0], b_ = 0x386u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cf7du; recomp_jump(c, 0x57cf9du); return; }  /* 0057cf7d JNE 0x57cf9d */
    c->eip = 0x57cf7du; recomp_jump(c, 0x57cf7fu); return;
}
__attribute__((noinline)) void fn_0057cf7f(X86 *RECOMP_CTX c) {
    {   /* 0057cf7f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cf81u; recomp_jump(c, 0x57cf9du); return; }  /* 0057cf81 JE 0x57cf9d */
    c->eip = 0x57cf81u; recomp_jump(c, 0x57cf83u); return;
}
__attribute__((noinline)) void fn_0057cf83(X86 *RECOMP_CTX c) {
    {   /* 0057cf83 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057cf85 MOV ECX,EDI */
    {   /* 0057cf87 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cf8cu);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x57cf87u; recomp_jump(c, 0x57cf8cu); return;
}
__attribute__((noinline)) void fn_0057cf8c(X86 *RECOMP_CTX c) {
    {   /* 0057cf8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cf8eu; recomp_jump(c, 0x57cf9du); return; }  /* 0057cf8e JE 0x57cf9d */
    c->eip = 0x57cf8eu; recomp_jump(c, 0x57cf90u); return;
}
__attribute__((noinline)) void fn_0057cf90(X86 *RECOMP_CTX c) {
    {   /* 0057cf90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057cf92 MOV ECX,EAX */
    {   /* 0057cf94 CALL 0x405130 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cf99u);
        recomp_call(c, 0x405130u);
    }
    c->eip = 0x57cf94u; recomp_jump(c, 0x57cf99u); return;
}
__attribute__((noinline)) void fn_0057cf99(X86 *RECOMP_CTX c) {
    {   /* 0057cf99 OR dword ptr [ESI + 0x2c],0x20 */
        uint32_t ad_ = (c->r[6] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57cf99u; recomp_jump(c, 0x57cf9du); return;
}
__attribute__((noinline)) void fn_0057cf9d(X86 *RECOMP_CTX c) {
    {   /* 0057cf9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x57cf9du; recomp_jump(c, 0x57cf9eu); return;
}
__attribute__((noinline)) void fn_0057cf9e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 0057cf9e MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 0057cfa1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57cfa3u; recomp_jump(c, 0x57cfb8u); return; }  /* 0057cfa3 JE 0x57cfb8 */
    c->eip = 0x57cfa3u; recomp_jump(c, 0x57cfa5u); return;
}
__attribute__((noinline)) void fn_0057cfa5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057cfa5 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0057cfa8 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 0057cfab MOV ESI,dword ptr [ESI] */
    {   /* 0057cfad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cfaf CALL 0x57cf50 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cfb4u);
        recomp_call(c, 0x57cf50u);
    }
    c->eip = 0x57cfafu; recomp_jump(c, 0x57cfb4u); return;
}
__attribute__((noinline)) void fn_0057cfb4(X86 *RECOMP_CTX c) {
    {   /* 0057cfb4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57cfb6u; recomp_jump(c, 0x57cfa5u); return; }  /* 0057cfb6 JNE 0x57cfa5 */
    c->eip = 0x57cfb6u; recomp_jump(c, 0x57cfb8u); return;
}
__attribute__((noinline)) void fn_0057cfb8(X86 *RECOMP_CTX c) {
    {   /* 0057cfb8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057cfb9 RET 0x4 */
}
__attribute__((noinline)) void fn_0057cfc0(X86 *RECOMP_CTX c) {
    {   /* 0057cfc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cfc2 PUSH 0x981bc8 */
        uint32_t v_ = 0x981bc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057cfc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057cfcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057cfce MOV dword ptr FS:[0x0],ESP */
    {   /* 0057cfd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057cfd6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057cfd7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0057cfd9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa26694u));  /* 0057cfdd MOV dword ptr [ESI],0xa26694 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0057cfe3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0057cfeb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57cff0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x57cfebu; recomp_jump(c, 0x57cff0u); return;
}
__attribute__((noinline)) void fn_0057cff0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057cff0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa26674u));  /* 0057cff4 MOV dword ptr [ESI],0xa26674 */
    {   /* 0057cffa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057cffb MOV dword ptr FS:[0x0],ECX */
    {   /* 0057d002 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d005 RET */
}
__attribute__((noinline)) void fn_0057d010(X86 *RECOMP_CTX c) {
    {   /* 0057d010 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d012 PUSH 0x981be8 */
        uint32_t v_ = 0x981be8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057d017 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057d01d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057d01e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057d025 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d026 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d027 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0057d029 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa266a4u));  /* 0057d02d MOV dword ptr [ESI],0xa266a4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0057d033 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0057d03b CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d040u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x57d03bu; recomp_jump(c, 0x57d040u); return;
}
__attribute__((noinline)) void fn_0057d040(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057d040 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa26684u));  /* 0057d044 MOV dword ptr [ESI],0xa26684 */
    {   /* 0057d04a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057d04b MOV dword ptr FS:[0x0],ECX */
    {   /* 0057d052 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d055 RET */
}
__attribute__((noinline)) void fn_0057d060(X86 *RECOMP_CTX c) {
    {   /* 0057d060 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d061 MOV ESI,ECX */
    {   /* 0057d063 CALL 0x578310 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d068u);
        recomp_call(c, 0x578310u);
    }
    c->eip = 0x57d063u; recomp_jump(c, 0x57d068u); return;
}
__attribute__((noinline)) void fn_0057d068(X86 *RECOMP_CTX c) {
    {   /* 0057d068 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d06du; recomp_jump(c, 0x57d078u); return; }  /* 0057d06d JE 0x57d078 */
    c->eip = 0x57d06du; recomp_jump(c, 0x57d06fu); return;
}
__attribute__((noinline)) void fn_0057d06f(X86 *RECOMP_CTX c) {
    {   /* 0057d06f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d070 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d075u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57d070u; recomp_jump(c, 0x57d075u); return;
}
__attribute__((noinline)) void fn_0057d075(X86 *RECOMP_CTX c) {
    {   /* 0057d075 ADD ESP,0x4 */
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
    c->eip = 0x57d075u; recomp_jump(c, 0x57d078u); return;
}
__attribute__((noinline)) void fn_0057d078(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057d078 MOV EAX,ESI */
    {   /* 0057d07a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057d07b RET 0x4 */
}
__attribute__((noinline)) void fn_0057d080(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0057d080 MOV EAX,ECX */
    {   /* 0057d082 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0057d084 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0057d087 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0057d08a MOV dword ptr [EAX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(0xa266c4u));  /* 0057d08d MOV dword ptr [EAX],0xa266c4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d093 RET */
}
__attribute__((noinline)) void fn_0057d0a0(X86 *RECOMP_CTX c) {
    {   /* 0057d0a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d0a1 MOV ESI,ECX */
    {   /* 0057d0a3 CALL 0x57cfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d0a8u);
        recomp_call(c, 0x57cfc0u);
    }
    c->eip = 0x57d0a3u; recomp_jump(c, 0x57d0a8u); return;
}
__attribute__((noinline)) void fn_0057d0a8(X86 *RECOMP_CTX c) {
    {   /* 0057d0a8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d0adu; recomp_jump(c, 0x57d0b8u); return; }  /* 0057d0ad JE 0x57d0b8 */
    c->eip = 0x57d0adu; recomp_jump(c, 0x57d0afu); return;
}
__attribute__((noinline)) void fn_0057d0af(X86 *RECOMP_CTX c) {
    {   /* 0057d0af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d0b0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d0b5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57d0b0u; recomp_jump(c, 0x57d0b5u); return;
}
__attribute__((noinline)) void fn_0057d0b5(X86 *RECOMP_CTX c) {
    {   /* 0057d0b5 ADD ESP,0x4 */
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
    c->eip = 0x57d0b5u; recomp_jump(c, 0x57d0b8u); return;
}
__attribute__((noinline)) void fn_0057d0b8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057d0b8 MOV EAX,ESI */
    {   /* 0057d0ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057d0bb RET 0x4 */
}
__attribute__((noinline)) void fn_0057d0c0(X86 *RECOMP_CTX c) {
    {   /* 0057d0c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d0c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0057d0c2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0057d0c6 CMP ESI,0xfad */
        uint32_t a_ = c->r[6], b_ = 0xfadu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d0cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0057d0cd MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x57d0cfu; recomp_jump(c, 0x57d30au); return; }  /* 0057d0cf JE 0x57d30a */
    c->eip = 0x57d0cfu; recomp_jump(c, 0x57d0d5u); return;
}
__attribute__((noinline)) void fn_0057d0d5(X86 *RECOMP_CTX c) {
    {   /* 0057d0d5 CMP ESI,0xfac */
        uint32_t a_ = c->r[6], b_ = 0xfacu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d0dbu; recomp_jump(c, 0x57d30au); return; }  /* 0057d0db JE 0x57d30a */
    c->eip = 0x57d0dbu; recomp_jump(c, 0x57d0e1u); return;
}
__attribute__((noinline)) void fn_0057d0e1(X86 *RECOMP_CTX c) {
    {   /* 0057d0e1 CMP ESI,0xfab */
        uint32_t a_ = c->r[6], b_ = 0xfabu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d0e7u; recomp_jump(c, 0x57d316u); return; }  /* 0057d0e7 JE 0x57d316 */
    c->eip = 0x57d0e7u; recomp_jump(c, 0x57d0edu); return;
}
__attribute__((noinline)) void fn_0057d0ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0057d0ed MOV EAX,dword ptr [EDI] */
    {   /* 0057d0ef CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d0f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d0efu; recomp_jump(c, 0x57d0f2u); return;
}
__attribute__((noinline)) void fn_0057d0f2(X86 *RECOMP_CTX c) {
    {   /* 0057d0f2 CMP EAX,0x387 */
        uint32_t a_ = c->r[0], b_ = 0x387u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d0f7u; recomp_jump(c, 0x57d135u); return; }  /* 0057d0f7 JNE 0x57d135 */
    c->eip = 0x57d0f7u; recomp_jump(c, 0x57d0f9u); return;
}
__attribute__((noinline)) void fn_0057d0f9(X86 *RECOMP_CTX c) {
    {   /* 0057d0f9 CMP ESI,0xfd4 */
        uint32_t a_ = c->r[6], b_ = 0xfd4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d0ffu; recomp_jump(c, 0x57d129u); return; }  /* 0057d0ff JE 0x57d129 */
    c->eip = 0x57d0ffu; recomp_jump(c, 0x57d101u); return;
}
__attribute__((noinline)) void fn_0057d101(X86 *RECOMP_CTX c) {
    {   /* 0057d101 CMP ESI,0xfd5 */
        uint32_t a_ = c->r[6], b_ = 0xfd5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d107u; recomp_jump(c, 0x57d129u); return; }  /* 0057d107 JE 0x57d129 */
    c->eip = 0x57d107u; recomp_jump(c, 0x57d109u); return;
}
__attribute__((noinline)) void fn_0057d109(X86 *RECOMP_CTX c) {
    {   /* 0057d109 CMP ESI,0xfd6 */
        uint32_t a_ = c->r[6], b_ = 0xfd6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d10fu; recomp_jump(c, 0x57d129u); return; }  /* 0057d10f JE 0x57d129 */
    c->eip = 0x57d10fu; recomp_jump(c, 0x57d111u); return;
}
__attribute__((noinline)) void fn_0057d111(X86 *RECOMP_CTX c) {
    {   /* 0057d111 CMP ESI,0xfd7 */
        uint32_t a_ = c->r[6], b_ = 0xfd7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d117u; recomp_jump(c, 0x57d129u); return; }  /* 0057d117 JE 0x57d129 */
    c->eip = 0x57d117u; recomp_jump(c, 0x57d119u); return;
}
__attribute__((noinline)) void fn_0057d119(X86 *RECOMP_CTX c) {
    {   /* 0057d119 CMP ESI,0xfd8 */
        uint32_t a_ = c->r[6], b_ = 0xfd8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d11fu; recomp_jump(c, 0x57d129u); return; }  /* 0057d11f JE 0x57d129 */
    c->eip = 0x57d11fu; recomp_jump(c, 0x57d121u); return;
}
__attribute__((noinline)) void fn_0057d121(X86 *RECOMP_CTX c) {
    {   /* 0057d121 CMP ESI,0xfd3 */
        uint32_t a_ = c->r[6], b_ = 0xfd3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d127u; recomp_jump(c, 0x57d135u); return; }  /* 0057d127 JNE 0x57d135 */
    c->eip = 0x57d127u; recomp_jump(c, 0x57d129u); return;
}
__attribute__((noinline)) void fn_0057d129(X86 *RECOMP_CTX c) {
    {   /* 0057d129 OR dword ptr [EDI + 0x2c],0x2 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d12d MOV EAX,EDI */
    {   /* 0057d12f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d130 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d131 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d132 RET 0xc */
}
__attribute__((noinline)) void fn_0057d135(X86 *RECOMP_CTX c) {
    {   /* 0057d135 CMP ESI,0xfcb */
        uint32_t a_ = c->r[6], b_ = 0xfcbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d13bu; recomp_jump(c, 0x57d155u); return; }  /* 0057d13b JE 0x57d155 */
    c->eip = 0x57d13bu; recomp_jump(c, 0x57d13du); return;
}
__attribute__((noinline)) void fn_0057d13d(X86 *RECOMP_CTX c) {
    {   /* 0057d13d CMP ESI,0xfca */
        uint32_t a_ = c->r[6], b_ = 0xfcau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d143u; recomp_jump(c, 0x57d155u); return; }  /* 0057d143 JE 0x57d155 */
    c->eip = 0x57d143u; recomp_jump(c, 0x57d145u); return;
}
__attribute__((noinline)) void fn_0057d145(X86 *RECOMP_CTX c) {
    {   /* 0057d145 CMP ESI,0xfda */
        uint32_t a_ = c->r[6], b_ = 0xfdau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d14bu; recomp_jump(c, 0x57d155u); return; }  /* 0057d14b JE 0x57d155 */
    c->eip = 0x57d14bu; recomp_jump(c, 0x57d14du); return;
}
__attribute__((noinline)) void fn_0057d14d(X86 *RECOMP_CTX c) {
    {   /* 0057d14d CMP ESI,0xfd9 */
        uint32_t a_ = c->r[6], b_ = 0xfd9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d153u; recomp_jump(c, 0x57d179u); return; }  /* 0057d153 JNE 0x57d179 */
    c->eip = 0x57d153u; recomp_jump(c, 0x57d155u); return;
}
__attribute__((noinline)) void fn_0057d155(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0057d155 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d157 MOV ECX,EDI */
    {   /* 0057d159 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d15cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d159u; recomp_jump(c, 0x57d15cu); return;
}
__attribute__((noinline)) void fn_0057d15c(X86 *RECOMP_CTX c) {
    {   /* 0057d15c CMP EAX,0x386 */
        uint32_t a_ = c->r[0], b_ = 0x386u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d161u; recomp_jump(c, 0x57d2dcu); return; }  /* 0057d161 JE 0x57d2dc */
    c->eip = 0x57d161u; recomp_jump(c, 0x57d167u); return;
}
__attribute__((noinline)) void fn_0057d167(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0057d167 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d169 MOV ECX,EDI */
    {   /* 0057d16b CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d16eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d16bu; recomp_jump(c, 0x57d16eu); return;
}
__attribute__((noinline)) void fn_0057d16e(X86 *RECOMP_CTX c) {
    {   /* 0057d16e CMP EAX,0x385 */
        uint32_t a_ = c->r[0], b_ = 0x385u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d173u; recomp_jump(c, 0x57d2dcu); return; }  /* 0057d173 JE 0x57d2dc */
    c->eip = 0x57d173u; recomp_jump(c, 0x57d179u); return;
}
__attribute__((noinline)) void fn_0057d179(X86 *RECOMP_CTX c) {
    {   /* 0057d179 CMP ESI,0xfa4 */
        uint32_t a_ = c->r[6], b_ = 0xfa4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d17fu; recomp_jump(c, 0x57d1b0u); return; }  /* 0057d17f JNE 0x57d1b0 */
    c->eip = 0x57d17fu; recomp_jump(c, 0x57d181u); return;
}
__attribute__((noinline)) void fn_0057d181(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0057d181 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d183 MOV ECX,EDI */
    {   /* 0057d185 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d188u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d185u; recomp_jump(c, 0x57d188u); return;
}
__attribute__((noinline)) void fn_0057d188(X86 *RECOMP_CTX c) {
    {   /* 0057d188 CMP EAX,0x386 */
        uint32_t a_ = c->r[0], b_ = 0x386u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d18du; recomp_jump(c, 0x57d1a1u); return; }  /* 0057d18d JE 0x57d1a1 */
    c->eip = 0x57d18du; recomp_jump(c, 0x57d18fu); return;
}
__attribute__((noinline)) void fn_0057d18f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0057d18f MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d191 MOV ECX,EDI */
    {   /* 0057d193 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d196u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d193u; recomp_jump(c, 0x57d196u); return;
}
__attribute__((noinline)) void fn_0057d196(X86 *RECOMP_CTX c) {
    {   /* 0057d196 CMP EAX,0x385 */
        uint32_t a_ = c->r[0], b_ = 0x385u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d19bu; recomp_jump(c, 0x57d2bcu); return; }  /* 0057d19b JNE 0x57d2bc */
    c->eip = 0x57d19bu; recomp_jump(c, 0x57d1a1u); return;
}
__attribute__((noinline)) void fn_0057d1a1(X86 *RECOMP_CTX c) {
    {   /* 0057d1a1 OR dword ptr [EDI + 0x2c],0x100 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x100u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d1a8 MOV EAX,EDI */
    {   /* 0057d1aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d1ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d1ac POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d1ad RET 0xc */
}
__attribute__((noinline)) void fn_0057d1b0(X86 *RECOMP_CTX c) {
    {   /* 0057d1b0 CMP ESI,0xfc8 */
        uint32_t a_ = c->r[6], b_ = 0xfc8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d1b6u; recomp_jump(c, 0x57d1f5u); return; }  /* 0057d1b6 JNE 0x57d1f5 */
    c->eip = 0x57d1b6u; recomp_jump(c, 0x57d1b8u); return;
}
__attribute__((noinline)) void fn_0057d1b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0057d1b8 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d1ba MOV ECX,EDI */
    {   /* 0057d1bc CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d1bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d1bcu; recomp_jump(c, 0x57d1bfu); return;
}
__attribute__((noinline)) void fn_0057d1bf(X86 *RECOMP_CTX c) {
    {   /* 0057d1bf CMP EAX,0x386 */
        uint32_t a_ = c->r[0], b_ = 0x386u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d1c4u; recomp_jump(c, 0x57d1e6u); return; }  /* 0057d1c4 JE 0x57d1e6 */
    c->eip = 0x57d1c4u; recomp_jump(c, 0x57d1c6u); return;
}
__attribute__((noinline)) void fn_0057d1c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0057d1c6 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d1c8 MOV ECX,EDI */
    {   /* 0057d1ca CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d1cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d1cau; recomp_jump(c, 0x57d1cdu); return;
}
__attribute__((noinline)) void fn_0057d1cd(X86 *RECOMP_CTX c) {
    {   /* 0057d1cd CMP EAX,0x385 */
        uint32_t a_ = c->r[0], b_ = 0x385u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d1d2u; recomp_jump(c, 0x57d1e6u); return; }  /* 0057d1d2 JE 0x57d1e6 */
    c->eip = 0x57d1d2u; recomp_jump(c, 0x57d1d4u); return;
}
__attribute__((noinline)) void fn_0057d1d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0057d1d4 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d1d6 MOV ECX,EDI */
    {   /* 0057d1d8 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d1dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d1d8u; recomp_jump(c, 0x57d1dbu); return;
}
__attribute__((noinline)) void fn_0057d1db(X86 *RECOMP_CTX c) {
    {   /* 0057d1db CMP EAX,0x387 */
        uint32_t a_ = c->r[0], b_ = 0x387u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d1e0u; recomp_jump(c, 0x57d2bcu); return; }  /* 0057d1e0 JNE 0x57d2bc */
    c->eip = 0x57d1e0u; recomp_jump(c, 0x57d1e6u); return;
}
__attribute__((noinline)) void fn_0057d1e6(X86 *RECOMP_CTX c) {
    {   /* 0057d1e6 OR dword ptr [EDI + 0x2c],0x200 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x200u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d1ed MOV EAX,EDI */
    {   /* 0057d1ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d1f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d1f1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d1f2 RET 0xc */
}
__attribute__((noinline)) void fn_0057d1f5(X86 *RECOMP_CTX c) {
    {   /* 0057d1f5 CMP ESI,0xfa1 */
        uint32_t a_ = c->r[6], b_ = 0xfa1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d1fbu; recomp_jump(c, 0x57d2d0u); return; }  /* 0057d1fb JE 0x57d2d0 */
    c->eip = 0x57d1fbu; recomp_jump(c, 0x57d201u); return;
}
__attribute__((noinline)) void fn_0057d201(X86 *RECOMP_CTX c) {
    {   /* 0057d201 CMP ESI,0xfa3 */
        uint32_t a_ = c->r[6], b_ = 0xfa3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d207u; recomp_jump(c, 0x57d2d0u); return; }  /* 0057d207 JE 0x57d2d0 */
    c->eip = 0x57d207u; recomp_jump(c, 0x57d20du); return;
}
__attribute__((noinline)) void fn_0057d20d(X86 *RECOMP_CTX c) {
    {   /* 0057d20d CMP ESI,0xfa7 */
        uint32_t a_ = c->r[6], b_ = 0xfa7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d213u; recomp_jump(c, 0x57d2c4u); return; }  /* 0057d213 JE 0x57d2c4 */
    c->eip = 0x57d213u; recomp_jump(c, 0x57d219u); return;
}
__attribute__((noinline)) void fn_0057d219(X86 *RECOMP_CTX c) {
    {   /* 0057d219 CMP ESI,0xfcc */
        uint32_t a_ = c->r[6], b_ = 0xfccu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d21fu; recomp_jump(c, 0x57d2c4u); return; }  /* 0057d21f JE 0x57d2c4 */
    c->eip = 0x57d21fu; recomp_jump(c, 0x57d225u); return;
}
__attribute__((noinline)) void fn_0057d225(X86 *RECOMP_CTX c) {
    {   /* 0057d225 CMP ESI,0xfcd */
        uint32_t a_ = c->r[6], b_ = 0xfcdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d22bu; recomp_jump(c, 0x57d2c4u); return; }  /* 0057d22b JE 0x57d2c4 */
    c->eip = 0x57d22bu; recomp_jump(c, 0x57d231u); return;
}
__attribute__((noinline)) void fn_0057d231(X86 *RECOMP_CTX c) {
    {   /* 0057d231 CMP ESI,0xfce */
        uint32_t a_ = c->r[6], b_ = 0xfceu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d237u; recomp_jump(c, 0x57d2c4u); return; }  /* 0057d237 JE 0x57d2c4 */
    c->eip = 0x57d237u; recomp_jump(c, 0x57d23du); return;
}
__attribute__((noinline)) void fn_0057d23d(X86 *RECOMP_CTX c) {
    {   /* 0057d23d CMP ESI,0xfe6 */
        uint32_t a_ = c->r[6], b_ = 0xfe6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d243u; recomp_jump(c, 0x57d295u); return; }  /* 0057d243 JNE 0x57d295 */
    c->eip = 0x57d243u; recomp_jump(c, 0x57d245u); return;
}
__attribute__((noinline)) void fn_0057d245(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0057d245 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d247 MOV ECX,EDI */
    {   /* 0057d249 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d24cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d249u; recomp_jump(c, 0x57d24cu); return;
}
__attribute__((noinline)) void fn_0057d24c(X86 *RECOMP_CTX c) {
    {   /* 0057d24c CMP EAX,0x386 */
        uint32_t a_ = c->r[0], b_ = 0x386u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d251u; recomp_jump(c, 0x57d26bu); return; }  /* 0057d251 JNE 0x57d26b */
    c->eip = 0x57d251u; recomp_jump(c, 0x57d253u); return;
}
__attribute__((noinline)) void fn_0057d253(X86 *RECOMP_CTX c) {
    {   /* 0057d253 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057d254 MOV ECX,EDI */
    {   /* 0057d256 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d25bu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x57d256u; recomp_jump(c, 0x57d25bu); return;
}
__attribute__((noinline)) void fn_0057d25b(X86 *RECOMP_CTX c) {
    {   /* 0057d25b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d25du; recomp_jump(c, 0x57d26bu); return; }  /* 0057d25d JE 0x57d26b */
    c->eip = 0x57d25du; recomp_jump(c, 0x57d25fu); return;
}
__attribute__((noinline)) void fn_0057d25f(X86 *RECOMP_CTX c) {
    {   /* 0057d25f OR dword ptr [EDI + 0x2c],0x20 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d263 MOV EAX,EDI */
    {   /* 0057d265 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d266 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d267 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d268 RET 0xc */
}
__attribute__((noinline)) void fn_0057d26b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0057d26b MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0057d26d MOV ECX,EDI */
    {   /* 0057d26f CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57d272u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d26fu; recomp_jump(c, 0x57d272u); return;
}
__attribute__((noinline)) void fn_0057d272(X86 *RECOMP_CTX c) {
    {   /* 0057d272 CMP EAX,0x388 */
        uint32_t a_ = c->r[0], b_ = 0x388u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d277u; recomp_jump(c, 0x57d2bcu); return; }  /* 0057d277 JNE 0x57d2bc */
    c->eip = 0x57d277u; recomp_jump(c, 0x57d279u); return;
}
__attribute__((noinline)) void fn_0057d279(X86 *RECOMP_CTX c) {
    {   /* 0057d279 PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057d27e MOV ECX,EDI */
    {   /* 0057d280 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d285u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x57d280u; recomp_jump(c, 0x57d285u); return;
}
__attribute__((noinline)) void fn_0057d285(X86 *RECOMP_CTX c) {
    {   /* 0057d285 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d287u; recomp_jump(c, 0x57d2bcu); return; }  /* 0057d287 JE 0x57d2bc */
    c->eip = 0x57d287u; recomp_jump(c, 0x57d289u); return;
}
__attribute__((noinline)) void fn_0057d289(X86 *RECOMP_CTX c) {
    {   /* 0057d289 OR dword ptr [EDI + 0x2c],0x40 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x40u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d28d MOV EAX,EDI */
    {   /* 0057d28f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d290 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d291 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d292 RET 0xc */
}
__attribute__((noinline)) void fn_0057d295(X86 *RECOMP_CTX c) {
    {   /* 0057d295 CMP ESI,0xfa8 */
        uint32_t a_ = c->r[6], b_ = 0xfa8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d29bu; recomp_jump(c, 0x57d2bcu); return; }  /* 0057d29b JNE 0x57d2bc */
    c->eip = 0x57d29bu; recomp_jump(c, 0x57d29du); return;
}
__attribute__((noinline)) void fn_0057d29d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0057d29d MOV ECX,EDI */
    {   /* 0057d29f CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d2a4u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x57d29fu; recomp_jump(c, 0x57d2a4u); return;
}
__attribute__((noinline)) void fn_0057d2a4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057d2a4 MOV ESI,EAX */
    {   /* 0057d2a6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d2a8u; recomp_jump(c, 0x57d2bcu); return; }  /* 0057d2a8 JE 0x57d2bc */
    c->eip = 0x57d2a8u; recomp_jump(c, 0x57d2aau); return;
}
__attribute__((noinline)) void fn_0057d2aa(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0057d2aa FLD float ptr [ESP + 0x14] */
    c->r[3] = rd32(c->r[6]);  /* 0057d2ae MOV EBX,dword ptr [ESI] */
    {   /* 0057d2b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d2b1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d2b6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57d2b1u; recomp_jump(c, 0x57d2b6u); return;
}
__attribute__((noinline)) void fn_0057d2b6(X86 *RECOMP_CTX c) {
    {   /* 0057d2b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057d2b7 MOV ECX,ESI */
    {   /* 0057d2b9 CALL dword ptr [EBX + 0x4] */
        uint32_t t_ = rd32((c->r[3] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x57d2bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d2b9u; recomp_jump(c, 0x57d2bcu); return;
}
__attribute__((noinline)) void fn_0057d2bc(X86 *RECOMP_CTX c) {
    {   /* 0057d2bc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d2bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d2be XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d2c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d2c1 RET 0xc */
}
__attribute__((noinline)) void fn_0057d2c4(X86 *RECOMP_CTX c) {
    {   /* 0057d2c4 OR dword ptr [EDI + 0x2c],0x8 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x8u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d2c8 MOV EAX,EDI */
    {   /* 0057d2ca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d2cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d2cc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d2cd RET 0xc */
}
__attribute__((noinline)) void fn_0057d2d0(X86 *RECOMP_CTX c) {
    {   /* 0057d2d0 OR dword ptr [EDI + 0x2c],0x4 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x4u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d2d4 MOV EAX,EDI */
    {   /* 0057d2d6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d2d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d2d8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d2d9 RET 0xc */
}
__attribute__((noinline)) void fn_0057d2dc(X86 *RECOMP_CTX c) {
    {   /* 0057d2dc PUSH 0xfa4 */
        uint32_t v_ = 0xfa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057d2e1 MOV ECX,EDI */
    {   /* 0057d2e3 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d2e8u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57d2e3u; recomp_jump(c, 0x57d2e8u); return;
}
__attribute__((noinline)) void fn_0057d2e8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057d2e8 FLD float ptr [0x9f5b50] */
    {   /* 0057d2ee FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057d2f0 FNSTSW AX */
    {   /* 0057d2f2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57d2f5u; recomp_jump(c, 0x57d2feu); return; }  /* 0057d2f5 JP 0x57d2fe */
    c->eip = 0x57d2f5u; recomp_jump(c, 0x57d2f7u); return;
}
__attribute__((noinline)) void fn_0057d2f7(X86 *RECOMP_CTX c) {
    {   /* 0057d2f7 OR dword ptr [EDI + 0x2c],0x100 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x100u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57d2f7u; recomp_jump(c, 0x57d2feu); return;
}
__attribute__((noinline)) void fn_0057d2fe(X86 *RECOMP_CTX c) {
    {   /* 0057d2fe OR dword ptr [EDI + 0x2c],0x10 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x10u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d302 MOV EAX,EDI */
    {   /* 0057d304 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d305 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d306 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d307 RET 0xc */
}
__attribute__((noinline)) void fn_0057d30a(X86 *RECOMP_CTX c) {
    {   /* 0057d30a CMP ESI,0xfab */
        uint32_t a_ = c->r[6], b_ = 0xfabu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d310u; recomp_jump(c, 0x57d3e4u); return; }  /* 0057d310 JNE 0x57d3e4 */
    c->eip = 0x57d310u; recomp_jump(c, 0x57d316u); return;
}
__attribute__((noinline)) void fn_0057d316(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x10u));  /* 0057d316 MOV ECX,dword ptr [EDI + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0057d319 FLD float ptr [ESP + 0x14] */
    {   /* 0057d31d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d31f MOV EAX,EDI */
    if (c->eflags_zf) { c->eip = 0x57d321u; recomp_jump(c, 0x57d39au); return; }  /* 0057d321 JE 0x57d39a */
    c->eip = 0x57d321u; recomp_jump(c, 0x57d323u); return;
}
__attribute__((noinline)) void fn_0057d323(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[1];  /* 0057d323 MOV EBX,ECX */
    c->eip = 0x57d323u; recomp_jump(c, 0x57d325u); return;
}
__attribute__((noinline)) void fn_0057d325(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 0057d325 MOV ECX,dword ptr [EBX + 0x10] */
    {   /* 0057d328 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d32au; recomp_jump(c, 0x57d39au); return; }  /* 0057d32a JE 0x57d39a */
    c->eip = 0x57d32au; recomp_jump(c, 0x57d32cu); return;
}
__attribute__((noinline)) void fn_0057d32c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x18u));  /* 0057d32c MOV ESI,dword ptr [EAX + 0x18] */
    c->r[0] = c->r[6];  /* 0057d32f MOV EAX,ESI */
    {   /* 0057d331 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d333u; recomp_jump(c, 0x57d391u); return; }  /* 0057d333 JE 0x57d391 */
    c->eip = 0x57d333u; recomp_jump(c, 0x57d335u); return;
}
__attribute__((noinline)) void fn_0057d335(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057d335 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057d338 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057d33b MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057d33f CMP CX,0xfa6 */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfa6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057d344 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57d346u; recomp_jump(c, 0x57d350u); return; }  /* 0057d346 JE 0x57d350 */
    c->eip = 0x57d346u; recomp_jump(c, 0x57d348u); return;
}
__attribute__((noinline)) void fn_0057d348(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57d348u; recomp_jump(c, 0x57d391u); return; }  /* 0057d348 JA 0x57d391 */
    c->eip = 0x57d348u; recomp_jump(c, 0x57d34au); return;
}
__attribute__((noinline)) void fn_0057d34a(X86 *RECOMP_CTX c) {
    {   /* 0057d34a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d34cu; recomp_jump(c, 0x57d335u); return; }  /* 0057d34c JNE 0x57d335 */
    c->eip = 0x57d34cu; recomp_jump(c, 0x57d34eu); return;
}
__attribute__((noinline)) void fn_0057d34e(X86 *RECOMP_CTX c) {
    c->eip = 0x57d34eu; recomp_jump(c, 0x57d391u); return;  /* 0057d34e JMP 0x57d391 */
}
__attribute__((noinline)) void fn_0057d350(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057d350 FLD float ptr [0x9f5b50] */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057d356 FLD float ptr [EDX + 0x4] */
    {   /* 0057d359 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057d35b FNSTSW AX */
    {   /* 0057d35d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57d360u; recomp_jump(c, 0x57d391u); return; }  /* 0057d360 JP 0x57d391 */
    c->eip = 0x57d360u; recomp_jump(c, 0x57d362u); return;
}
__attribute__((noinline)) void fn_0057d362(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057d362 MOV EAX,ESI */
    {   /* 0057d364 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d366u; recomp_jump(c, 0x57d389u); return; }  /* 0057d366 JE 0x57d389 */
    c->eip = 0x57d366u; recomp_jump(c, 0x57d368u); return;
}
__attribute__((noinline)) void fn_0057d368(X86 *RECOMP_CTX c) {
    c->eip = 0x57d368u; recomp_jump(c, 0x57d370u); return;  /* 0057d368 JMP 0x57d370 */
}
__attribute__((noinline)) void fn_0057d370(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057d370 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057d373 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057d376 MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057d37a CMP CX,0xfab */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfabu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057d37f MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57d381u; recomp_jump(c, 0x57d3ddu); return; }  /* 0057d381 JE 0x57d3dd */
    c->eip = 0x57d381u; recomp_jump(c, 0x57d383u); return;
}
__attribute__((noinline)) void fn_0057d383(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57d383u; recomp_jump(c, 0x57d389u); return; }  /* 0057d383 JA 0x57d389 */
    c->eip = 0x57d383u; recomp_jump(c, 0x57d385u); return;
}
__attribute__((noinline)) void fn_0057d385(X86 *RECOMP_CTX c) {
    {   /* 0057d385 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d387u; recomp_jump(c, 0x57d370u); return; }  /* 0057d387 JNE 0x57d370 */
    c->eip = 0x57d387u; recomp_jump(c, 0x57d389u); return;
}
__attribute__((noinline)) void fn_0057d389(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057d389 FLD float ptr [0xa60f94] */
    c->eip = 0x57d389u; recomp_jump(c, 0x57d38fu); return;
}
bool unit_0057c7c0(X86* c, uint32_t va) {
    switch (va) {
    case 0x57c7c0: fn_0057c7c0(c); return true;
    case 0x57c7cd: fn_0057c7cd(c); return true;
    case 0x57c7d4: fn_0057c7d4(c); return true;
    case 0x57c7d5: fn_0057c7d5(c); return true;
    case 0x57c7de: fn_0057c7de(c); return true;
    case 0x57c7e0: fn_0057c7e0(c); return true;
    case 0x57c7f3: fn_0057c7f3(c); return true;
    case 0x57c7f5: fn_0057c7f5(c); return true;
    case 0x57c7f9: fn_0057c7f9(c); return true;
    case 0x57c7fb: fn_0057c7fb(c); return true;
    case 0x57c80d: fn_0057c80d(c); return true;
    case 0x57c813: fn_0057c813(c); return true;
    case 0x57c826: fn_0057c826(c); return true;
    case 0x57c828: fn_0057c828(c); return true;
    case 0x57c82c: fn_0057c82c(c); return true;
    case 0x57c832: fn_0057c832(c); return true;
    case 0x57c834: fn_0057c834(c); return true;
    case 0x57c83b: fn_0057c83b(c); return true;
    case 0x57c83c: fn_0057c83c(c); return true;
    case 0x57c83e: fn_0057c83e(c); return true;
    case 0x57c850: fn_0057c850(c); return true;
    case 0x57c85f: fn_0057c85f(c); return true;
    case 0x57c86e: fn_0057c86e(c); return true;
    case 0x57c870: fn_0057c870(c); return true;
    case 0x57c877: fn_0057c877(c); return true;
    case 0x57c880: fn_0057c880(c); return true;
    case 0x57c893: fn_0057c893(c); return true;
    case 0x57c895: fn_0057c895(c); return true;
    case 0x57c899: fn_0057c899(c); return true;
    case 0x57c89b: fn_0057c89b(c); return true;
    case 0x57c8ad: fn_0057c8ad(c); return true;
    case 0x57c8b9: fn_0057c8b9(c); return true;
    case 0x57c8c3: fn_0057c8c3(c); return true;
    case 0x57c8ca: fn_0057c8ca(c); return true;
    case 0x57c8d0: fn_0057c8d0(c); return true;
    case 0x57c8e3: fn_0057c8e3(c); return true;
    case 0x57c8e5: fn_0057c8e5(c); return true;
    case 0x57c8e9: fn_0057c8e9(c); return true;
    case 0x57c8ef: fn_0057c8ef(c); return true;
    case 0x57c8f7: fn_0057c8f7(c); return true;
    case 0x57c902: fn_0057c902(c); return true;
    case 0x57c90a: fn_0057c90a(c); return true;
    case 0x57c910: fn_0057c910(c); return true;
    case 0x57c91a: fn_0057c91a(c); return true;
    case 0x57c921: fn_0057c921(c); return true;
    case 0x57c92e: fn_0057c92e(c); return true;
    case 0x57c935: fn_0057c935(c); return true;
    case 0x57c939: fn_0057c939(c); return true;
    case 0x57c940: fn_0057c940(c); return true;
    case 0x57c947: fn_0057c947(c); return true;
    case 0x57c94e: fn_0057c94e(c); return true;
    case 0x57c95f: fn_0057c95f(c); return true;
    case 0x57c963: fn_0057c963(c); return true;
    case 0x57c96a: fn_0057c96a(c); return true;
    case 0x57c96c: fn_0057c96c(c); return true;
    case 0x57c970: fn_0057c970(c); return true;
    case 0x57c97d: fn_0057c97d(c); return true;
    case 0x57c987: fn_0057c987(c); return true;
    case 0x57c98d: fn_0057c98d(c); return true;
    case 0x57c992: fn_0057c992(c); return true;
    case 0x57c99f: fn_0057c99f(c); return true;
    case 0x57c9a0: fn_0057c9a0(c); return true;
    case 0x57c9b0: fn_0057c9b0(c); return true;
    case 0x57c9b7: fn_0057c9b7(c); return true;
    case 0x57c9be: fn_0057c9be(c); return true;
    case 0x57c9c2: fn_0057c9c2(c); return true;
    case 0x57c9c8: fn_0057c9c8(c); return true;
    case 0x57c9cc: fn_0057c9cc(c); return true;
    case 0x57c9d7: fn_0057c9d7(c); return true;
    case 0x57c9da: fn_0057c9da(c); return true;
    case 0x57c9de: fn_0057c9de(c); return true;
    case 0x57c9e3: fn_0057c9e3(c); return true;
    case 0x57c9e7: fn_0057c9e7(c); return true;
    case 0x57c9f2: fn_0057c9f2(c); return true;
    case 0x57ca02: fn_0057ca02(c); return true;
    case 0x57ca0b: fn_0057ca0b(c); return true;
    case 0x57ca12: fn_0057ca12(c); return true;
    case 0x57ca1e: fn_0057ca1e(c); return true;
    case 0x57ca24: fn_0057ca24(c); return true;
    case 0x57ca2d: fn_0057ca2d(c); return true;
    case 0x57ca36: fn_0057ca36(c); return true;
    case 0x57ca40: fn_0057ca40(c); return true;
    case 0x57ca61: fn_0057ca61(c); return true;
    case 0x57ca65: fn_0057ca65(c); return true;
    case 0x57ca70: fn_0057ca70(c); return true;
    case 0x57ca80: fn_0057ca80(c); return true;
    case 0x57ca85: fn_0057ca85(c); return true;
    case 0x57ca95: fn_0057ca95(c); return true;
    case 0x57ca99: fn_0057ca99(c); return true;
    case 0x57ca9e: fn_0057ca9e(c); return true;
    case 0x57caa5: fn_0057caa5(c); return true;
    case 0x57caa9: fn_0057caa9(c); return true;
    case 0x57caaf: fn_0057caaf(c); return true;
    case 0x57cab3: fn_0057cab3(c); return true;
    case 0x57cabb: fn_0057cabb(c); return true;
    case 0x57cac5: fn_0057cac5(c); return true;
    case 0x57cad7: fn_0057cad7(c); return true;
    case 0x57cade: fn_0057cade(c); return true;
    case 0x57caee: fn_0057caee(c); return true;
    case 0x57cb00: fn_0057cb00(c); return true;
    case 0x57cb0d: fn_0057cb0d(c); return true;
    case 0x57cb35: fn_0057cb35(c); return true;
    case 0x57cb39: fn_0057cb39(c); return true;
    case 0x57cb41: fn_0057cb41(c); return true;
    case 0x57cb45: fn_0057cb45(c); return true;
    case 0x57cb50: fn_0057cb50(c); return true;
    case 0x57cb56: fn_0057cb56(c); return true;
    case 0x57cb61: fn_0057cb61(c); return true;
    case 0x57cb69: fn_0057cb69(c); return true;
    case 0x57cb6d: fn_0057cb6d(c); return true;
    case 0x57cb78: fn_0057cb78(c); return true;
    case 0x57cb7b: fn_0057cb7b(c); return true;
    case 0x57cb7d: fn_0057cb7d(c); return true;
    case 0x57cb90: fn_0057cb90(c); return true;
    case 0x57cb97: fn_0057cb97(c); return true;
    case 0x57cb9e: fn_0057cb9e(c); return true;
    case 0x57cba5: fn_0057cba5(c); return true;
    case 0x57cbab: fn_0057cbab(c); return true;
    case 0x57cbaf: fn_0057cbaf(c); return true;
    case 0x57cbb3: fn_0057cbb3(c); return true;
    case 0x57cbba: fn_0057cbba(c); return true;
    case 0x57cbc1: fn_0057cbc1(c); return true;
    case 0x57cbd0: fn_0057cbd0(c); return true;
    case 0x57cbda: fn_0057cbda(c); return true;
    case 0x57cbe0: fn_0057cbe0(c); return true;
    case 0x57cbf2: fn_0057cbf2(c); return true;
    case 0x57cbf9: fn_0057cbf9(c); return true;
    case 0x57cc01: fn_0057cc01(c); return true;
    case 0x57cc05: fn_0057cc05(c); return true;
    case 0x57cc09: fn_0057cc09(c); return true;
    case 0x57cc0b: fn_0057cc0b(c); return true;
    case 0x57cc11: fn_0057cc11(c); return true;
    case 0x57cc20: fn_0057cc20(c); return true;
    case 0x57cc2b: fn_0057cc2b(c); return true;
    case 0x57cc30: fn_0057cc30(c); return true;
    case 0x57cc3c: fn_0057cc3c(c); return true;
    case 0x57cc42: fn_0057cc42(c); return true;
    case 0x57cc46: fn_0057cc46(c); return true;
    case 0x57cc50: fn_0057cc50(c); return true;
    case 0x57cc58: fn_0057cc58(c); return true;
    case 0x57cc60: fn_0057cc60(c); return true;
    case 0x57cc6f: fn_0057cc6f(c); return true;
    case 0x57cc70: fn_0057cc70(c); return true;
    case 0x57cc83: fn_0057cc83(c); return true;
    case 0x57cc85: fn_0057cc85(c); return true;
    case 0x57cc89: fn_0057cc89(c); return true;
    case 0x57cc8e: fn_0057cc8e(c); return true;
    case 0x57cc92: fn_0057cc92(c); return true;
    case 0x57cc93: fn_0057cc93(c); return true;
    case 0x57cc95: fn_0057cc95(c); return true;
    case 0x57cca7: fn_0057cca7(c); return true;
    case 0x57ccb0: fn_0057ccb0(c); return true;
    case 0x57ccd6: fn_0057ccd6(c); return true;
    case 0x57ccdb: fn_0057ccdb(c); return true;
    case 0x57ccef: fn_0057ccef(c); return true;
    case 0x57ccfc: fn_0057ccfc(c); return true;
    case 0x57cd00: fn_0057cd00(c); return true;
    case 0x57cd04: fn_0057cd04(c); return true;
    case 0x57cd0d: fn_0057cd0d(c); return true;
    case 0x57cd11: fn_0057cd11(c); return true;
    case 0x57cd15: fn_0057cd15(c); return true;
    case 0x57cd19: fn_0057cd19(c); return true;
    case 0x57cd27: fn_0057cd27(c); return true;
    case 0x57cd2e: fn_0057cd2e(c); return true;
    case 0x57cd3f: fn_0057cd3f(c); return true;
    case 0x57cd46: fn_0057cd46(c); return true;
    case 0x57cd49: fn_0057cd49(c); return true;
    case 0x57cd4d: fn_0057cd4d(c); return true;
    case 0x57cd55: fn_0057cd55(c); return true;
    case 0x57cd62: fn_0057cd62(c); return true;
    case 0x57cd69: fn_0057cd69(c); return true;
    case 0x57cd7c: fn_0057cd7c(c); return true;
    case 0x57cd94: fn_0057cd94(c); return true;
    case 0x57cdb0: fn_0057cdb0(c); return true;
    case 0x57cdbb: fn_0057cdbb(c); return true;
    case 0x57cdc0: fn_0057cdc0(c); return true;
    case 0x57cdc5: fn_0057cdc5(c); return true;
    case 0x57cdcc: fn_0057cdcc(c); return true;
    case 0x57cdd5: fn_0057cdd5(c); return true;
    case 0x57cde0: fn_0057cde0(c); return true;
    case 0x57cdec: fn_0057cdec(c); return true;
    case 0x57cdf1: fn_0057cdf1(c); return true;
    case 0x57cdfb: fn_0057cdfb(c); return true;
    case 0x57ce02: fn_0057ce02(c); return true;
    case 0x57ce19: fn_0057ce19(c); return true;
    case 0x57ce21: fn_0057ce21(c); return true;
    case 0x57ce2d: fn_0057ce2d(c); return true;
    case 0x57ce31: fn_0057ce31(c); return true;
    case 0x57ce35: fn_0057ce35(c); return true;
    case 0x57ce3d: fn_0057ce3d(c); return true;
    case 0x57ce44: fn_0057ce44(c); return true;
    case 0x57ce47: fn_0057ce47(c); return true;
    case 0x57ce4e: fn_0057ce4e(c); return true;
    case 0x57ce60: fn_0057ce60(c); return true;
    case 0x57ce69: fn_0057ce69(c); return true;
    case 0x57ce6d: fn_0057ce6d(c); return true;
    case 0x57ce79: fn_0057ce79(c); return true;
    case 0x57ce80: fn_0057ce80(c); return true;
    case 0x57ce87: fn_0057ce87(c); return true;
    case 0x57ce8c: fn_0057ce8c(c); return true;
    case 0x57ce93: fn_0057ce93(c); return true;
    case 0x57cea1: fn_0057cea1(c); return true;
    case 0x57cea8: fn_0057cea8(c); return true;
    case 0x57ceac: fn_0057ceac(c); return true;
    case 0x57ceae: fn_0057ceae(c); return true;
    case 0x57cec0: fn_0057cec0(c); return true;
    case 0x57cec9: fn_0057cec9(c); return true;
    case 0x57ced5: fn_0057ced5(c); return true;
    case 0x57cee2: fn_0057cee2(c); return true;
    case 0x57cee6: fn_0057cee6(c); return true;
    case 0x57ceee: fn_0057ceee(c); return true;
    case 0x57cef2: fn_0057cef2(c); return true;
    case 0x57cf00: fn_0057cf00(c); return true;
    case 0x57cf07: fn_0057cf07(c); return true;
    case 0x57cf0b: fn_0057cf0b(c); return true;
    case 0x57cf0d: fn_0057cf0d(c); return true;
    case 0x57cf10: fn_0057cf10(c); return true;
    case 0x57cf1b: fn_0057cf1b(c); return true;
    case 0x57cf22: fn_0057cf22(c); return true;
    case 0x57cf33: fn_0057cf33(c); return true;
    case 0x57cf41: fn_0057cf41(c); return true;
    case 0x57cf50: fn_0057cf50(c); return true;
    case 0x57cf5a: fn_0057cf5a(c); return true;
    case 0x57cf65: fn_0057cf65(c); return true;
    case 0x57cf69: fn_0057cf69(c); return true;
    case 0x57cf71: fn_0057cf71(c); return true;
    case 0x57cf78: fn_0057cf78(c); return true;
    case 0x57cf7f: fn_0057cf7f(c); return true;
    case 0x57cf83: fn_0057cf83(c); return true;
    case 0x57cf8c: fn_0057cf8c(c); return true;
    case 0x57cf90: fn_0057cf90(c); return true;
    case 0x57cf99: fn_0057cf99(c); return true;
    case 0x57cf9d: fn_0057cf9d(c); return true;
    case 0x57cf9e: fn_0057cf9e(c); return true;
    case 0x57cfa5: fn_0057cfa5(c); return true;
    case 0x57cfb4: fn_0057cfb4(c); return true;
    case 0x57cfb8: fn_0057cfb8(c); return true;
    case 0x57cfc0: fn_0057cfc0(c); return true;
    case 0x57cff0: fn_0057cff0(c); return true;
    case 0x57d010: fn_0057d010(c); return true;
    case 0x57d040: fn_0057d040(c); return true;
    case 0x57d060: fn_0057d060(c); return true;
    case 0x57d068: fn_0057d068(c); return true;
    case 0x57d06f: fn_0057d06f(c); return true;
    case 0x57d075: fn_0057d075(c); return true;
    case 0x57d078: fn_0057d078(c); return true;
    case 0x57d080: fn_0057d080(c); return true;
    case 0x57d0a0: fn_0057d0a0(c); return true;
    case 0x57d0a8: fn_0057d0a8(c); return true;
    case 0x57d0af: fn_0057d0af(c); return true;
    case 0x57d0b5: fn_0057d0b5(c); return true;
    case 0x57d0b8: fn_0057d0b8(c); return true;
    case 0x57d0c0: fn_0057d0c0(c); return true;
    case 0x57d0d5: fn_0057d0d5(c); return true;
    case 0x57d0e1: fn_0057d0e1(c); return true;
    case 0x57d0ed: fn_0057d0ed(c); return true;
    case 0x57d0f2: fn_0057d0f2(c); return true;
    case 0x57d0f9: fn_0057d0f9(c); return true;
    case 0x57d101: fn_0057d101(c); return true;
    case 0x57d109: fn_0057d109(c); return true;
    case 0x57d111: fn_0057d111(c); return true;
    case 0x57d119: fn_0057d119(c); return true;
    case 0x57d121: fn_0057d121(c); return true;
    case 0x57d129: fn_0057d129(c); return true;
    case 0x57d135: fn_0057d135(c); return true;
    case 0x57d13d: fn_0057d13d(c); return true;
    case 0x57d145: fn_0057d145(c); return true;
    case 0x57d14d: fn_0057d14d(c); return true;
    case 0x57d155: fn_0057d155(c); return true;
    case 0x57d15c: fn_0057d15c(c); return true;
    case 0x57d167: fn_0057d167(c); return true;
    case 0x57d16e: fn_0057d16e(c); return true;
    case 0x57d179: fn_0057d179(c); return true;
    case 0x57d181: fn_0057d181(c); return true;
    case 0x57d188: fn_0057d188(c); return true;
    case 0x57d18f: fn_0057d18f(c); return true;
    case 0x57d196: fn_0057d196(c); return true;
    case 0x57d1a1: fn_0057d1a1(c); return true;
    case 0x57d1b0: fn_0057d1b0(c); return true;
    case 0x57d1b8: fn_0057d1b8(c); return true;
    case 0x57d1bf: fn_0057d1bf(c); return true;
    case 0x57d1c6: fn_0057d1c6(c); return true;
    case 0x57d1cd: fn_0057d1cd(c); return true;
    case 0x57d1d4: fn_0057d1d4(c); return true;
    case 0x57d1db: fn_0057d1db(c); return true;
    case 0x57d1e6: fn_0057d1e6(c); return true;
    case 0x57d1f5: fn_0057d1f5(c); return true;
    case 0x57d201: fn_0057d201(c); return true;
    case 0x57d20d: fn_0057d20d(c); return true;
    case 0x57d219: fn_0057d219(c); return true;
    case 0x57d225: fn_0057d225(c); return true;
    case 0x57d231: fn_0057d231(c); return true;
    case 0x57d23d: fn_0057d23d(c); return true;
    case 0x57d245: fn_0057d245(c); return true;
    case 0x57d24c: fn_0057d24c(c); return true;
    case 0x57d253: fn_0057d253(c); return true;
    case 0x57d25b: fn_0057d25b(c); return true;
    case 0x57d25f: fn_0057d25f(c); return true;
    case 0x57d26b: fn_0057d26b(c); return true;
    case 0x57d272: fn_0057d272(c); return true;
    case 0x57d279: fn_0057d279(c); return true;
    case 0x57d285: fn_0057d285(c); return true;
    case 0x57d289: fn_0057d289(c); return true;
    case 0x57d295: fn_0057d295(c); return true;
    case 0x57d29d: fn_0057d29d(c); return true;
    case 0x57d2a4: fn_0057d2a4(c); return true;
    case 0x57d2aa: fn_0057d2aa(c); return true;
    case 0x57d2b6: fn_0057d2b6(c); return true;
    case 0x57d2bc: fn_0057d2bc(c); return true;
    case 0x57d2c4: fn_0057d2c4(c); return true;
    case 0x57d2d0: fn_0057d2d0(c); return true;
    case 0x57d2dc: fn_0057d2dc(c); return true;
    case 0x57d2e8: fn_0057d2e8(c); return true;
    case 0x57d2f7: fn_0057d2f7(c); return true;
    case 0x57d2fe: fn_0057d2fe(c); return true;
    case 0x57d30a: fn_0057d30a(c); return true;
    case 0x57d316: fn_0057d316(c); return true;
    case 0x57d323: fn_0057d323(c); return true;
    case 0x57d325: fn_0057d325(c); return true;
    case 0x57d32c: fn_0057d32c(c); return true;
    case 0x57d335: fn_0057d335(c); return true;
    case 0x57d348: fn_0057d348(c); return true;
    case 0x57d34a: fn_0057d34a(c); return true;
    case 0x57d34e: fn_0057d34e(c); return true;
    case 0x57d350: fn_0057d350(c); return true;
    case 0x57d362: fn_0057d362(c); return true;
    case 0x57d368: fn_0057d368(c); return true;
    case 0x57d370: fn_0057d370(c); return true;
    case 0x57d383: fn_0057d383(c); return true;
    case 0x57d385: fn_0057d385(c); return true;
    case 0x57d389: fn_0057d389(c); return true;
    default: return false;
    }
}
