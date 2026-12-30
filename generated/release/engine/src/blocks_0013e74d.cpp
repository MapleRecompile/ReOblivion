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
__attribute__((noinline)) void fn_0053e74d(X86 *RECOMP_CTX c) {
    {   /* 0053e74d PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e74f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0053e751 MOV ECX,EAX */
    {   /* 0053e753 CALL 0x542c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x53e758u);
        recomp_call(c, 0x542c50u);
    }
    c->eip = 0x53e753u; recomp_jump(c, 0x53e758u); return;
}
__attribute__((noinline)) void fn_0053e758(X86 *RECOMP_CTX c) {
    c->eip = 0x53e758u; recomp_jump(c, 0x53e75cu); return;  /* 0053e758 JMP 0x53e75c */
}
__attribute__((noinline)) void fn_0053e75a(X86 *RECOMP_CTX c) {
    {   /* 0053e75a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x53e75au; recomp_jump(c, 0x53e75cu); return;
}
__attribute__((noinline)) void fn_0053e75c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0053e75c MOV dword ptr [ESI + 0xc],EAX */
    c->r[2] = rd32(c->r[0]);  /* 0053e75f MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0053e761 MOV ECX,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0053e763 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0053e76b CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e76eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e76bu; recomp_jump(c, 0x53e76eu); return;
}
__attribute__((noinline)) void fn_0053e76e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1dau))) & 0xffu);  /* 0053e76e MOV AL,byte ptr [ESI + 0x1da] */
    {   /* 0053e774 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e776u; recomp_jump(c, 0x53eb9cu); return; }  /* 0053e776 JNE 0x53eb9c */
    c->eip = 0x53e776u; recomp_jump(c, 0x53e77cu); return;
}
__attribute__((noinline)) void fn_0053e77c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0053e77c MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0053e780 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53e782u; recomp_jump(c, 0x53e7e7u); return; }  /* 0053e782 JE 0x53e7e7 */
    c->eip = 0x53e782u; recomp_jump(c, 0x53e784u); return;
}
__attribute__((noinline)) void fn_0053e784(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e784 FLD float ptr [ESP + 0x4] */
    {   /* 0053e788 FCOMP float ptr [0x9fb0fc] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fb0fcu));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e78e FLD float ptr [ESP + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e792 FNSTSW AX */
    {   /* 0053e794 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e797u; recomp_jump(c, 0x53e7b3u); return; }  /* 0053e797 JP 0x53e7b3 */
    c->eip = 0x53e797u; recomp_jump(c, 0x53e799u); return;
}
__attribute__((noinline)) void fn_0053e799(X86 *RECOMP_CTX c) {
    {   /* 0053e799 FMUL float ptr [0xa2028c] */
        double v_ = (double)rdf32(0xa2028cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e79f MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e7a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e7a3 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053e7a9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e7ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e7aeu; recomp_jump(c, 0x53eb7cu); return;  /* 0053e7ae JMP 0x53eb7c */
}
__attribute__((noinline)) void fn_0053e7b3(X86 *RECOMP_CTX c) {
    {   /* 0053e7b3 FCOMP float ptr [0x9fb0fc] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fb0fcu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e7b9 FNSTSW AX */
    {   /* 0053e7bb TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53e7beu; recomp_jump(c, 0x53eb81u); return; }  /* 0053e7be JNE 0x53eb81 */
    c->eip = 0x53e7beu; recomp_jump(c, 0x53e7c4u); return;
}
__attribute__((noinline)) void fn_0053e7c4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e7c4 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e7c8 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e7cb FSUB float ptr [0x9fb0fc] */
        double v_ = (double)rdf32(0x9fb0fcu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053e7d1 MOV EDX,dword ptr [ECX] */
    {   /* 0053e7d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e7d4 FMUL float ptr [0x9f2a90] */
        double v_ = (double)rdf32(0x9f2a90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053e7da FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e7dd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e7df CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e7e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e7dfu; recomp_jump(c, 0x53e7e2u); return;
}
__attribute__((noinline)) void fn_0053e7e2(X86 *RECOMP_CTX c) {
    c->eip = 0x53e7e2u; recomp_jump(c, 0x53eb81u); return;  /* 0053e7e2 JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053e7e7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0053e7e7 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e7ed FLD float ptr [ESP + 0x4] */
    {   /* 0053e7f1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e7f3 FNSTSW AX */
    {   /* 0053e7f5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e7f8u; recomp_jump(c, 0x53e806u); return; }  /* 0053e7f8 JP 0x53e806 */
    c->eip = 0x53e7f8u; recomp_jump(c, 0x53e7fau); return;
}
__attribute__((noinline)) void fn_0053e7fa(X86 *RECOMP_CTX c) {
    {   /* 0053e7fa PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e7ff PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e801u; recomp_jump(c, 0x53eb79u); return;  /* 0053e801 JMP 0x53eb79 */
}
__attribute__((noinline)) void fn_0053e806(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e806 FLD float ptr [ESP + 0x4] */
    {   /* 0053e80a FCOMP float ptr [0xa20288] */
        fcom(c, ST(c, 0), (double)rdf32(0xa20288u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e810 FNSTSW AX */
    {   /* 0053e812 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e815u; recomp_jump(c, 0x53e84du); return; }  /* 0053e815 JP 0x53e84d */
    c->eip = 0x53e815u; recomp_jump(c, 0x53e817u); return;
}
__attribute__((noinline)) void fn_0053e817(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e817 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e81b MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e81e FMUL float ptr [0xa20284] */
        double v_ = (double)rdf32(0xa20284u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053e824 MOV EDX,dword ptr [ECX] */
    {   /* 0053e826 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e827 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053e82d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e830 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e832 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e835u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e832u; recomp_jump(c, 0x53e835u); return;
}
__attribute__((noinline)) void fn_0053e835(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e835 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e839 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e83c FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053e842 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e843 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e846 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e848u; recomp_jump(c, 0x53eb7cu); return;  /* 0053e848 JMP 0x53eb7c */
}
__attribute__((noinline)) void fn_0053e84d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa20288u));  /* 0053e84d FLD float ptr [0xa20288] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e853 FLD float ptr [ESP + 0x4] */
    {   /* 0053e857 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e859 FNSTSW AX */
    {   /* 0053e85b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e85eu; recomp_jump(c, 0x53e874u); return; }  /* 0053e85e JP 0x53e874 */
    c->eip = 0x53e85eu; recomp_jump(c, 0x53e860u); return;
}
__attribute__((noinline)) void fn_0053e860(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e860 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053e863 MOV EDX,dword ptr [ECX] */
    {   /* 0053e865 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e86a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e86c CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e86fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e86cu; recomp_jump(c, 0x53e86fu); return;
}
__attribute__((noinline)) void fn_0053e86f(X86 *RECOMP_CTX c) {
    c->eip = 0x53e86fu; recomp_jump(c, 0x53eb81u); return;  /* 0053e86f JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053e874(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e874 FLD float ptr [ESP + 0x4] */
    {   /* 0053e878 FCOMP float ptr [0xa0f95c] */
        fcom(c, ST(c, 0), (double)rdf32(0xa0f95cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e87e FNSTSW AX */
    {   /* 0053e880 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e883u; recomp_jump(c, 0x53e8ceu); return; }  /* 0053e883 JP 0x53e8ce */
    c->eip = 0x53e883u; recomp_jump(c, 0x53e885u); return;
}
__attribute__((noinline)) void fn_0053e885(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e885 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e889 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e88c FSUB float ptr [0xa20288] */
        double v_ = (double)rdf32(0xa20288u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32(c->r[1]);  /* 0053e892 MOV EAX,dword ptr [ECX] */
    {   /* 0053e894 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e895 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa20284u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053e8a3 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053e8a9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e8ac PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e8ae CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e8b1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e8aeu; recomp_jump(c, 0x53e8b1u); return;
}
__attribute__((noinline)) void fn_0053e8b1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053e8b1 FLD float ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e8b5 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e8b8 FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053e8be MOV EDX,dword ptr [ECX] */
    {   /* 0053e8c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e8c1 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e8c4 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e8c6 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e8c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e8c6u; recomp_jump(c, 0x53e8c9u); return;
}
__attribute__((noinline)) void fn_0053e8c9(X86 *RECOMP_CTX c) {
    c->eip = 0x53e8c9u; recomp_jump(c, 0x53eb81u); return;  /* 0053e8c9 JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053e8ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa0f95cu));  /* 0053e8ce FLD float ptr [0xa0f95c] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e8d4 FLD float ptr [ESP + 0x4] */
    {   /* 0053e8d8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e8da FNSTSW AX */
    {   /* 0053e8dc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e8dfu; recomp_jump(c, 0x53e8edu); return; }  /* 0053e8df JP 0x53e8ed */
    c->eip = 0x53e8dfu; recomp_jump(c, 0x53e8e1u); return;
}
__attribute__((noinline)) void fn_0053e8e1(X86 *RECOMP_CTX c) {
    {   /* 0053e8e1 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e8e6 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e8e8u; recomp_jump(c, 0x53eb79u); return;  /* 0053e8e8 JMP 0x53eb79 */
}
__attribute__((noinline)) void fn_0053e8ed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e8ed FLD float ptr [ESP + 0x4] */
    {   /* 0053e8f1 FCOMP float ptr [0xa2027c] */
        fcom(c, ST(c, 0), (double)rdf32(0xa2027cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e8f7 FNSTSW AX */
    {   /* 0053e8f9 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e8fcu; recomp_jump(c, 0x53e942u); return; }  /* 0053e8fc JP 0x53e942 */
    c->eip = 0x53e8fcu; recomp_jump(c, 0x53e8feu); return;
}
__attribute__((noinline)) void fn_0053e8fe(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e8fe FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e902 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e905 FSUB float ptr [0xa0f95c] */
        double v_ = (double)rdf32(0xa0f95cu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053e90b MOV EDX,dword ptr [ECX] */
    {   /* 0053e90d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e90e FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa20284u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053e91c FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053e922 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e925 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e927 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e92au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e927u; recomp_jump(c, 0x53e92au); return;
}
__attribute__((noinline)) void fn_0053e92a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053e92a FLD float ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e92e MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e931 FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053e937 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e938 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e93b PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e93du; recomp_jump(c, 0x53eb7cu); return;  /* 0053e93d JMP 0x53eb7c */
}
__attribute__((noinline)) void fn_0053e942(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa2027cu));  /* 0053e942 FLD float ptr [0xa2027c] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e948 FLD float ptr [ESP + 0x4] */
    {   /* 0053e94c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e94e FNSTSW AX */
    {   /* 0053e950 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e953u; recomp_jump(c, 0x53e969u); return; }  /* 0053e953 JP 0x53e969 */
    c->eip = 0x53e953u; recomp_jump(c, 0x53e955u); return;
}
__attribute__((noinline)) void fn_0053e955(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e955 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053e958 MOV EDX,dword ptr [ECX] */
    {   /* 0053e95a PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e95f PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e961 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53e964u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e961u; recomp_jump(c, 0x53e964u); return;
}
__attribute__((noinline)) void fn_0053e964(X86 *RECOMP_CTX c) {
    c->eip = 0x53e964u; recomp_jump(c, 0x53eb81u); return;  /* 0053e964 JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053e969(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e969 FLD float ptr [ESP + 0x4] */
    {   /* 0053e96d FCOMP float ptr [0x9fb0fc] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fb0fcu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e973 FNSTSW AX */
    {   /* 0053e975 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e978u; recomp_jump(c, 0x53e99eu); return; }  /* 0053e978 JP 0x53e99e */
    c->eip = 0x53e978u; recomp_jump(c, 0x53e97au); return;
}
__attribute__((noinline)) void fn_0053e97a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e97a FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e97e MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e981 FSUB float ptr [0xa2027c] */
        double v_ = (double)rdf32(0xa2027cu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0053e987 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e988 FMUL float ptr [0xa20284] */
        double v_ = (double)rdf32(0xa20284u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053e98e FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053e994 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e997 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e999u; recomp_jump(c, 0x53eb7cu); return;  /* 0053e999 JMP 0x53eb7c */
}
__attribute__((noinline)) void fn_0053e99e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb0fcu));  /* 0053e99e FLD float ptr [0x9fb0fc] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e9a4 FLD float ptr [ESP + 0x4] */
    {   /* 0053e9a8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e9aa FNSTSW AX */
    {   /* 0053e9ac TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e9afu; recomp_jump(c, 0x53e9c0u); return; }  /* 0053e9af JP 0x53e9c0 */
    c->eip = 0x53e9afu; recomp_jump(c, 0x53e9b1u); return;
}
__attribute__((noinline)) void fn_0053e9b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e9b1 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053e9b4 MOV EDX,dword ptr [ECX] */
    {   /* 0053e9b6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e9b8 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x53e9bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53e9b8u; recomp_jump(c, 0x53e9bbu); return;
}
__attribute__((noinline)) void fn_0053e9bb(X86 *RECOMP_CTX c) {
    c->eip = 0x53e9bbu; recomp_jump(c, 0x53eb81u); return;  /* 0053e9bb JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053e9c0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e9c0 FLD float ptr [ESP + 0x4] */
    {   /* 0053e9c4 FCOMP float ptr [0xa20278] */
        fcom(c, ST(c, 0), (double)rdf32(0xa20278u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e9ca FNSTSW AX */
    {   /* 0053e9cc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53e9cfu; recomp_jump(c, 0x53e9efu); return; }  /* 0053e9cf JP 0x53e9ef */
    c->eip = 0x53e9cfu; recomp_jump(c, 0x53e9d1u); return;
}
__attribute__((noinline)) void fn_0053e9d1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e9d1 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053e9d5 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053e9d8 FSUB float ptr [0x9fb0fc] */
        double v_ = (double)rdf32(0x9fb0fcu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0053e9de PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053e9df FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053e9e5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053e9e8 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53e9eau; recomp_jump(c, 0x53eb7cu); return;  /* 0053e9ea JMP 0x53eb7c */
}
__attribute__((noinline)) void fn_0053e9ef(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa20278u));  /* 0053e9ef FLD float ptr [0xa20278] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053e9f5 FLD float ptr [ESP + 0x4] */
    {   /* 0053e9f9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053e9fb FNSTSW AX */
    {   /* 0053e9fd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53ea00u; recomp_jump(c, 0x53ea16u); return; }  /* 0053ea00 JP 0x53ea16 */
    c->eip = 0x53ea00u; recomp_jump(c, 0x53ea02u); return;
}
__attribute__((noinline)) void fn_0053ea02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053ea02 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053ea05 MOV EDX,dword ptr [ECX] */
    {   /* 0053ea07 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea0c PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea0e CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53ea11u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53ea0eu; recomp_jump(c, 0x53ea11u); return;
}
__attribute__((noinline)) void fn_0053ea11(X86 *RECOMP_CTX c) {
    c->eip = 0x53ea11u; recomp_jump(c, 0x53eb81u); return;  /* 0053ea11 JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053ea16(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053ea16 FLD float ptr [ESP + 0x4] */
    {   /* 0053ea1a FCOMP float ptr [0xa20274] */
        fcom(c, ST(c, 0), (double)rdf32(0xa20274u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ea20 FNSTSW AX */
    {   /* 0053ea22 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53ea25u; recomp_jump(c, 0x53ea70u); return; }  /* 0053ea25 JP 0x53ea70 */
    c->eip = 0x53ea25u; recomp_jump(c, 0x53ea27u); return;
}
__attribute__((noinline)) void fn_0053ea27(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053ea27 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053ea2b MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053ea2e FSUB float ptr [0xa20278] */
        double v_ = (double)rdf32(0xa20278u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32(c->r[1]);  /* 0053ea34 MOV EAX,dword ptr [ECX] */
    {   /* 0053ea36 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea37 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa20284u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053ea45 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053ea4b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053ea4e PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea50 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53ea53u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53ea50u; recomp_jump(c, 0x53ea53u); return;
}
__attribute__((noinline)) void fn_0053ea53(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053ea53 FLD float ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053ea57 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053ea5a FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053ea60 MOV EDX,dword ptr [ECX] */
    {   /* 0053ea62 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea63 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053ea66 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea68 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53ea6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53ea68u; recomp_jump(c, 0x53ea6bu); return;
}
__attribute__((noinline)) void fn_0053ea6b(X86 *RECOMP_CTX c) {
    c->eip = 0x53ea6bu; recomp_jump(c, 0x53eb81u); return;  /* 0053ea6b JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053ea70(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa20274u));  /* 0053ea70 FLD float ptr [0xa20274] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053ea76 FLD float ptr [ESP + 0x4] */
    {   /* 0053ea7a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ea7c FNSTSW AX */
    {   /* 0053ea7e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53ea81u; recomp_jump(c, 0x53ea8fu); return; }  /* 0053ea81 JP 0x53ea8f */
    c->eip = 0x53ea81u; recomp_jump(c, 0x53ea83u); return;
}
__attribute__((noinline)) void fn_0053ea83(X86 *RECOMP_CTX c) {
    {   /* 0053ea83 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ea88 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53ea8au; recomp_jump(c, 0x53eb79u); return;  /* 0053ea8a JMP 0x53eb79 */
}
__attribute__((noinline)) void fn_0053ea8f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053ea8f FLD float ptr [ESP + 0x4] */
    {   /* 0053ea93 FCOMP float ptr [0xa20270] */
        fcom(c, ST(c, 0), (double)rdf32(0xa20270u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ea99 FNSTSW AX */
    {   /* 0053ea9b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53ea9eu; recomp_jump(c, 0x53eae4u); return; }  /* 0053ea9e JP 0x53eae4 */
    c->eip = 0x53ea9eu; recomp_jump(c, 0x53eaa0u); return;
}
__attribute__((noinline)) void fn_0053eaa0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053eaa0 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053eaa4 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053eaa7 FSUB float ptr [0xa2026c] */
        double v_ = (double)rdf32(0xa2026cu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053eaad MOV EDX,dword ptr [ECX] */
    {   /* 0053eaaf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eab0 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa20284u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053eabe FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053eac4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053eac7 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eac9 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53eaccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eac9u; recomp_jump(c, 0x53eaccu); return;
}
__attribute__((noinline)) void fn_0053eacc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053eacc FLD float ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053ead0 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053ead3 FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053ead9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eada FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053eadd PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53eadfu; recomp_jump(c, 0x53eb7cu); return;  /* 0053eadf JMP 0x53eb7c */
}
__attribute__((noinline)) void fn_0053eae4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa20270u));  /* 0053eae4 FLD float ptr [0xa20270] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053eaea FLD float ptr [ESP + 0x4] */
    {   /* 0053eaee FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053eaf0 FNSTSW AX */
    {   /* 0053eaf2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53eaf5u; recomp_jump(c, 0x53eb08u); return; }  /* 0053eaf5 JP 0x53eb08 */
    c->eip = 0x53eaf5u; recomp_jump(c, 0x53eaf7u); return;
}
__attribute__((noinline)) void fn_0053eaf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053eaf7 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053eafa MOV EDX,dword ptr [ECX] */
    {   /* 0053eafc PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb01 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb03 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53eb06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eb03u; recomp_jump(c, 0x53eb06u); return;
}
__attribute__((noinline)) void fn_0053eb06(X86 *RECOMP_CTX c) {
    c->eip = 0x53eb06u; recomp_jump(c, 0x53eb81u); return;  /* 0053eb06 JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053eb08(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053eb08 FLD float ptr [ESP + 0x4] */
    {   /* 0053eb0c FCOMP float ptr [0x9ec940] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ec940u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053eb12 FNSTSW AX */
    {   /* 0053eb14 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53eb17u; recomp_jump(c, 0x53eb5fu); return; }  /* 0053eb17 JP 0x53eb5f */
    c->eip = 0x53eb17u; recomp_jump(c, 0x53eb19u); return;
}
__attribute__((noinline)) void fn_0053eb19(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053eb19 FLD float ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053eb1d MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053eb20 FSUB float ptr [0xa20270] */
        double v_ = (double)rdf32(0xa20270u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32(c->r[1]);  /* 0053eb26 MOV EAX,dword ptr [ECX] */
    {   /* 0053eb28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb29 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa20284u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053eb37 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053eb3d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053eb40 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb42 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53eb45u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eb42u; recomp_jump(c, 0x53eb45u); return;
}
__attribute__((noinline)) void fn_0053eb45(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053eb45 FLD float ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053eb49 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053eb4c FMUL float ptr [0xa20280] */
        double v_ = (double)rdf32(0xa20280u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0053eb52 MOV EDX,dword ptr [ECX] */
    {   /* 0053eb54 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb55 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053eb58 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb5a CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53eb5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eb5au; recomp_jump(c, 0x53eb5du); return;
}
__attribute__((noinline)) void fn_0053eb5d(X86 *RECOMP_CTX c) {
    c->eip = 0x53eb5du; recomp_jump(c, 0x53eb81u); return;  /* 0053eb5d JMP 0x53eb81 */
}
__attribute__((noinline)) void fn_0053eb5f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9ec940u));  /* 0053eb5f FLD float ptr [0x9ec940] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053eb65 FLD float ptr [ESP + 0x4] */
    {   /* 0053eb69 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053eb6b FNSTSW AX */
    {   /* 0053eb6d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53eb70u; recomp_jump(c, 0x53eb81u); return; }  /* 0053eb70 JP 0x53eb81 */
    c->eip = 0x53eb70u; recomp_jump(c, 0x53eb72u); return;
}
__attribute__((noinline)) void fn_0053eb72(X86 *RECOMP_CTX c) {
    {   /* 0053eb72 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb77 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53eb77u; recomp_jump(c, 0x53eb79u); return;
}
__attribute__((noinline)) void fn_0053eb79(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053eb79 MOV ECX,dword ptr [ESI + 0xc] */
    c->eip = 0x53eb79u; recomp_jump(c, 0x53eb7cu); return;
}
__attribute__((noinline)) void fn_0053eb7c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053eb7c MOV EAX,dword ptr [ECX] */
    {   /* 0053eb7e CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53eb81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eb7eu; recomp_jump(c, 0x53eb81u); return;
}
__attribute__((noinline)) void fn_0053eb81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0053eb81 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0053eb84 MOV EDX,dword ptr [ESI + 0x10] */
    c->r[1] = (c->r[6] + 0x10u);  /* 0053eb87 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0053eb8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eb8b CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53eb8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eb8bu; recomp_jump(c, 0x53eb8eu); return;
}
__attribute__((noinline)) void fn_0053eb8e(X86 *RECOMP_CTX c) {
    {   /* 0053eb8e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53eb90u; recomp_jump(c, 0x53eb9cu); return; }  /* 0053eb90 JNE 0x53eb9c */
    c->eip = 0x53eb90u; recomp_jump(c, 0x53eb92u); return;
}
__attribute__((noinline)) void fn_0053eb92(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053eb92 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0053eb94 MOV ECX,ESI */
    {   /* 0053eb96 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53eb9cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53eb96u; recomp_jump(c, 0x53eb9cu); return;
}
__attribute__((noinline)) void fn_0053eb9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0053eb9c MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0053eba0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053eba1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0053eba8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0053ebab RET 0x8 */
}
__attribute__((noinline)) void fn_0053ebb0(X86 *RECOMP_CTX c) {
    {   /* 0053ebb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053ebb1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0053ebb3 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0053ebb6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53ebb8u; recomp_jump(c, 0x53ebc0u); return; }  /* 0053ebb8 JE 0x53ebc0 */
    c->eip = 0x53ebb8u; recomp_jump(c, 0x53ebbau); return;
}
__attribute__((noinline)) void fn_0053ebba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053ebba MOV EAX,dword ptr [ECX] */
    {   /* 0053ebbc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ebbe CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x53ebc0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53ebbeu; recomp_jump(c, 0x53ebc0u); return;
}
__attribute__((noinline)) void fn_0053ebc0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0053ebc0 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 0053ebc7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053ebc8 RET */
}
__attribute__((noinline)) void fn_0053ebd0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0053ebd0 MOV AL,byte ptr [ESP + 0x4] */
    wr8((c->r[1] + 0x198u), (uint8_t)((uint8_t)c->r[0]));  /* 0053ebd4 MOV byte ptr [ECX + 0x198],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053ebda RET 0x4 */
}
__attribute__((noinline)) void fn_0053ebe0(X86 *RECOMP_CTX c) {
    {   /* 0053ebe0 SUB ESP,0x13c */
        uint32_t a_ = c->r[4], b_ = 0x13cu;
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
    {   /* 0053ebe6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ebe7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053ebe8 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1dau))) & 0xffu);  /* 0053ebea MOV AL,byte ptr [ESI + 0x1da] */
    {   /* 0053ebf0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053ebf2 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53ebf4u; recomp_jump(c, 0x53ec03u); return; }  /* 0053ebf4 JE 0x53ec03 */
    c->eip = 0x53ebf4u; recomp_jump(c, 0x53ebf6u); return;
}
__attribute__((noinline)) void fn_0053ebf6(X86 *RECOMP_CTX c) {
    {   /* 0053ebf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053ebf7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053ebf9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053ebfa ADD ESP,0x13c */
        uint32_t a_ = c->r[4], b_ = 0x13cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0053ec00 RET 0xc */
}
__attribute__((noinline)) void fn_0053ec03(X86 *RECOMP_CTX c) {
    {   /* 0053ec03 CMP byte ptr [ESI + 0x1d5],BL */
        uint32_t ad_ = (c->r[6] + 0x1d5u);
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
    {   /* 0053ec09 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0053ec0a MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0053ec12 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x53ec1au; recomp_jump(c, 0x53ecccu); return; }  /* 0053ec1a JE 0x53eccc */
    c->eip = 0x53ec1au; recomp_jump(c, 0x53ec20u); return;
}
__attribute__((noinline)) void fn_0053ec20(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x178u)));  /* 0053ec20 FLD float ptr [ESI + 0x178] */
    c->r[7] = (c->r[6] + 0x170u);  /* 0053ec26 LEA EDI,dword ptr [ESI + 0x170] */
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 0053ec2c FLD float ptr [EDI + 0x4] */
    fpush(c, (double)rdf32(c->r[7]));  /* 0053ec2f FLD float ptr [EDI] */
    fpush_st(c, 0);  /* 0053ec31 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0053ec33 FMUL ST1 */
    fpush_st(c, 2);  /* 0053ec35 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0053ec37 FMUL ST3 */
    {   /* 0053ec39 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0053ec3b FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0053ec3d FMUL ST4 */
    {   /* 0053ec3f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0053ec41 FSQRT */
    {   /* 0053ec43 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0053ec45 FSTP ST0 */
    fdrop(c);  /* 0053ec47 FSTP ST0 */
    {   /* 0053ec49 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ec4f FNSTSW AX */
    {   /* 0053ec51 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53ec54u; recomp_jump(c, 0x53ecccu); return; }  /* 0053ec54 JNE 0x53eccc */
    c->eip = 0x53ec54u; recomp_jump(c, 0x53ec56u); return;
}
__attribute__((noinline)) void fn_0053ec56(X86 *RECOMP_CTX c) {
    {   /* 0053ec56 PUSH 0xbfb6e28b */
        uint32_t v_ = 0xbfb6e28bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ec5b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ec5c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0053ec5d LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0053ec61 CALL 0x718120 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ec66u);
        recomp_call(c, 0x718120u);
    }
    c->eip = 0x53ec61u; recomp_jump(c, 0x53ec66u); return;
}
__attribute__((noinline)) void fn_0053ec66(X86 *RECOMP_CTX c) {
    {   /* 0053ec66 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0053ec67 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0053ec6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0053ec6c LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0053ec70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x160u));  /* 0053ec71 MOV ECX,dword ptr [ESP + 0x160] */
    c->r[2] = (c->r[4] + 0x7cu);  /* 0053ec78 LEA EDX,dword ptr [ESP + 0x7c] */
    {   /* 0053ec7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5cu);  /* 0053ec7d LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 0053ec81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ec82 ADD ECX,0x14c */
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
    {   /* 0053ec88 CALL 0x717280 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ec8du);
        recomp_call(c, 0x717280u);
    }
    c->eip = 0x53ec88u; recomp_jump(c, 0x53ec8du); return;
}
__attribute__((noinline)) void fn_0053ec8d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ec8d MOV ECX,EAX */
    {   /* 0053ec8f CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ec94u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ec8fu; recomp_jump(c, 0x53ec94u); return;
}
__attribute__((noinline)) void fn_0053ec94(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ec94 MOV ECX,EAX */
    {   /* 0053ec96 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ec9bu);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x53ec96u; recomp_jump(c, 0x53ec9bu); return;
}
__attribute__((noinline)) void fn_0053ec9b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053ec9b FLD float ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0053ec9f FLD float ptr [ESP + 0x18] */
    {   /* 0053eca3 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0053eca5 FLD float ptr [ESP + 0x1c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053ecb9 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0053ecbb FSQRT */
    fxch(c, 1);  /* 0053ecbd FXCH ST0,ST1 */
    fxch(c, 1);  /* 0053ecbf FXCH ST0,ST1 */
    {   /* 0053ecc1 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0053ecc3 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53ecc7u; recomp_jump(c, 0x53ede5u); return;  /* 0053ecc7 JMP 0x53ede5 */
}
__attribute__((noinline)) void fn_0053eccc(X86 *RECOMP_CTX c) {
    {   /* 0053eccc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053eccd PUSH 0x3fc8e2cc */
        uint32_t v_ = 0x3fc8e2ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ecd2 PUSH 0x3e0a86c3 */
        uint32_t v_ = 0x3e0a86c3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ecd7 PUSH 0x3fc6b721 */
        uint32_t v_ = 0x3fc6b721u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 0053ecdc LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0053ece0 CALL 0x718120 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ece5u);
        recomp_call(c, 0x718120u);
    }
    c->eip = 0x53ece0u; recomp_jump(c, 0x53ece5u); return;
}
__attribute__((noinline)) void fn_0053ece5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x154u));  /* 0053ece5 MOV ECX,dword ptr [ESP + 0x154] */
    c->r[0] = rd32((c->r[1] + 0x104u));  /* 0053ecec MOV EAX,dword ptr [ECX + 0x104] */
    c->r[1] = rd32((c->r[0] + 0x104u));  /* 0053ecf2 MOV ECX,dword ptr [EAX + 0x104] */
    c->r[2] = rd32((c->r[1] + 0x104u));  /* 0053ecf8 MOV EDX,dword ptr [ECX + 0x104] */
    c->r[7] = rd32((c->r[2] + 0x104u));  /* 0053ecfe MOV EDI,dword ptr [EDX + 0x104] */
    c->r[5] = rd32((c->r[7] + 0x104u));  /* 0053ed04 MOV EBP,dword ptr [EDI + 0x104] */
    c->r[3] = rd32((c->r[5] + 0x104u));  /* 0053ed0a MOV EBX,dword ptr [EBP + 0x104] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0053ed10 MOV dword ptr [ESP + 0x24],EBX */
    c->r[3] = rd32((c->r[4] + 0x154u));  /* 0053ed14 MOV EBX,dword ptr [ESP + 0x154] */
    {   /* 0053ed1b ADD EBX,0x118 */
        uint32_t a_ = c->r[3], b_ = 0x118u;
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
    {   /* 0053ed21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ed22 ADD ECX,0x118 */
        uint32_t a_ = c->r[1], b_ = 0x118u;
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
    c->r[3] = (c->r[4] + 0x54u);  /* 0053ed28 LEA EBX,dword ptr [ESP + 0x54] */
    {   /* 0053ed2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ed2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x134u);  /* 0053ed2e LEA ECX,dword ptr [ESP + 0x134] */
    {   /* 0053ed35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ed36 ADD EAX,0x118 */
        uint32_t a_ = c->r[0], b_ = 0x118u;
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
    {   /* 0053ed3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xd0u);  /* 0053ed3c LEA EAX,dword ptr [ESP + 0xd0] */
    {   /* 0053ed43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ed44 ADD EDX,0x118 */
        uint32_t a_ = c->r[2], b_ = 0x118u;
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
    {   /* 0053ed4a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x120u);  /* 0053ed4b LEA ECX,dword ptr [ESP + 0x120] */
    {   /* 0053ed52 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0053ed53 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0053ed57 ADD EDI,0x118 */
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
    {   /* 0053ed5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x104u);  /* 0053ed5e LEA EDX,dword ptr [ESP + 0x104] */
    {   /* 0053ed65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ed66 ADD EBP,0x118 */
        uint32_t a_ = c->r[5], b_ = 0x118u;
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
    {   /* 0053ed6c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xc4u);  /* 0053ed6d LEA EAX,dword ptr [ESP + 0xc4] */
    {   /* 0053ed74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ed75 ADD ECX,0x118 */
        uint32_t a_ = c->r[1], b_ = 0x118u;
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
    {   /* 0053ed7b CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ed80u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ed7bu; recomp_jump(c, 0x53ed80u); return;
}
__attribute__((noinline)) void fn_0053ed80(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ed80 MOV ECX,EAX */
    {   /* 0053ed82 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ed87u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ed82u; recomp_jump(c, 0x53ed87u); return;
}
__attribute__((noinline)) void fn_0053ed87(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ed87 MOV ECX,EAX */
    {   /* 0053ed89 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ed8eu);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ed89u; recomp_jump(c, 0x53ed8eu); return;
}
__attribute__((noinline)) void fn_0053ed8e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ed8e MOV ECX,EAX */
    {   /* 0053ed90 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ed95u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ed90u; recomp_jump(c, 0x53ed95u); return;
}
__attribute__((noinline)) void fn_0053ed95(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ed95 MOV ECX,EAX */
    {   /* 0053ed97 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ed9cu);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ed97u; recomp_jump(c, 0x53ed9cu); return;
}
__attribute__((noinline)) void fn_0053ed9c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053ed9c MOV ECX,EAX */
    {   /* 0053ed9e CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53eda3u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53ed9eu; recomp_jump(c, 0x53eda3u); return;
}
__attribute__((noinline)) void fn_0053eda3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x98u);  /* 0053eda3 LEA ECX,dword ptr [ESP + 0x98] */
    {   /* 0053edaa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0053edab LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0053edaf CALL 0x717280 */
        c->r[4] -= 4; wr32(c->r[4], 0x53edb4u);
        recomp_call(c, 0x717280u);
    }
    c->eip = 0x53edafu; recomp_jump(c, 0x53edb4u); return;
}
__attribute__((noinline)) void fn_0053edb4(X86 *RECOMP_CTX c) {
    {   /* 0053edb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x78u);  /* 0053edb5 LEA EDX,dword ptr [ESP + 0x78] */
    {   /* 0053edb9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 0053edba LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 0053edbe CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53edc3u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53edbeu; recomp_jump(c, 0x53edc3u); return;
}
__attribute__((noinline)) void fn_0053edc3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0053edc3 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0053edc7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0053edc8 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0053edcc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0053edcd LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0053edd1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 0053edd2 LEA ECX,dword ptr [ESP + 0x80] */
    {   /* 0053edd9 CALL 0x718010 */
        c->r[4] -= 4; wr32(c->r[4], 0x53eddeu);
        recomp_call(c, 0x718010u);
    }
    c->eip = 0x53edd9u; recomp_jump(c, 0x53eddeu); return;
}
__attribute__((noinline)) void fn_0053edde(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053edde FLD float ptr [ESP + 0x14] */
    {   /* 0053ede2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053ede4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x53ede4u; recomp_jump(c, 0x53ede5u); return;
}
__attribute__((noinline)) void fn_0053ede5(X86 *RECOMP_CTX c) {
    wrf32((c->r[6] + 0x19cu), fto_float(c, ST(c, 0)));  /* 0053ede5 FST float ptr [ESI + 0x19c] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0053edeb MOV EAX,dword ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[6] + 0x184u)));  /* 0053edef FLD float ptr [ESI + 0x184] */
    wr32((c->r[6] + 0x1a0u), (uint32_t)(c->r[0]));  /* 0053edf5 MOV dword ptr [ESI + 0x1a0],EAX */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0053edfb FSUB ST1 */
    {   /* 0053edfd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0053edfe FABS */
    fpush(c, (double)rdf32((c->r[6] + 0x188u)));  /* 0053ee00 FLD float ptr [ESI + 0x188] */
    {   /* 0053ee06 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0053ee0a FABS */
    fpush_st(c, 1);  /* 0053ee0c FLD ST1 */
    {   /* 0053ee0e FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ee10 FNSTSW AX */
    {   /* 0053ee12 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53ee15u; recomp_jump(c, 0x53ee35u); return; }  /* 0053ee15 JNE 0x53ee35 */
    c->eip = 0x53ee15u; recomp_jump(c, 0x53ee17u); return;
}
__attribute__((noinline)) void fn_0053ee17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadffc8u);  /* 0053ee17 MOV ECX,dword ptr [0xadffc8] */
    fxch(c, 1);  /* 0053ee1d FXCH ST0,ST1 */
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 0053ee1f MOV dword ptr [ESI + 0x1a4],ECX */
    {   /* 0053ee25 FDIV float ptr [ESI + 0x1a4] */
        double v_ = (double)rdf32((c->r[6] + 0x1a4u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fset(c, 0, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));  /* 0053ee2b FDIVR ST1 */
    {   /* 0053ee2d FSTP float ptr [ESI + 0x1a8] */
        wrf32((c->r[6] + 0x1a8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53ee33u; recomp_jump(c, 0x53ee4fu); return;  /* 0053ee33 JMP 0x53ee4f */
}
__attribute__((noinline)) void fn_0053ee35(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadffc8u);  /* 0053ee35 MOV EDX,dword ptr [0xadffc8] */
    wr32((c->r[6] + 0x1a8u), (uint32_t)(c->r[2]));  /* 0053ee3b MOV dword ptr [ESI + 0x1a8],EDX */
    {   /* 0053ee41 FDIV float ptr [ESI + 0x1a8] */
        double v_ = (double)rdf32((c->r[6] + 0x1a8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fset(c, 0, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));  /* 0053ee47 FDIVR ST1 */
    {   /* 0053ee49 FSTP float ptr [ESI + 0x1a4] */
        wrf32((c->r[6] + 0x1a4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53ee49u; recomp_jump(c, 0x53ee4fu); return;
}
__attribute__((noinline)) void fn_0053ee4f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053ee4f FSTP ST0 */
    { const uint32_t left_ = rd32(0xadffe8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0053ee5d FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ee63 FNSTSW AX */
    {   /* 0053ee65 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53ee68u; recomp_jump(c, 0x53ee72u); return; }  /* 0053ee68 JP 0x53ee72 */
    c->eip = 0x53ee68u; recomp_jump(c, 0x53ee6au); return;
}
__attribute__((noinline)) void fn_0053ee6a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053ee6a FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0053ee6c FLD float ptr [0xa60f94] */
    c->eip = 0x53ee6cu; recomp_jump(c, 0x53ee72u); return;
}
__attribute__((noinline)) void fn_0053ee72(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), rdf64(0xa20258u));  /* 0053ee72 FCOM double ptr [0xa20258] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ee78 FNSTSW AX */
    {   /* 0053ee7a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53ee7du; recomp_jump(c, 0x53ee87u); return; }  /* 0053ee7d JNE 0x53ee87 */
    c->eip = 0x53ee7du; recomp_jump(c, 0x53ee7fu); return;
}
__attribute__((noinline)) void fn_0053ee7f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053ee7f FSTP ST0 */
    fpush(c, (double)rdf32(0xa20268u));  /* 0053ee81 FLD float ptr [0xa20268] */
    c->eip = 0x53ee81u; recomp_jump(c, 0x53ee87u); return;
}
__attribute__((noinline)) void fn_0053ee87(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x184u)));  /* 0053ee87 FLD float ptr [ESI + 0x184] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x198u))) & 0xffu);  /* 0053ee8d MOV AL,byte ptr [ESI + 0x198] */
    {   /* 0053ee93 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0053ee95 FABS */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0053ee97 FSUBR ST1 */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 0053ee99 FDIV ST1 */
    {   /* 0053ee9b FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0053eea1 FMUL float ptr [0xa12fc8] */
        double v_ = (double)rdf32(0xa12fc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053eea7 FADD float ptr [0x9ff030] */
        double v_ = (double)rdf32(0x9ff030u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053eead FMUL float ptr [0xadffc8] */
        double v_ = (double)rdf32(0xadffc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053eeb3 FSTP float ptr [ESI + 0x1ac] */
        wrf32((c->r[6] + 0x1acu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0053eeb9 FSTP ST0 */
    if (c->eflags_zf) { c->eip = 0x53eebbu; recomp_jump(c, 0x53eedeu); return; }  /* 0053eebb JE 0x53eede */
    c->eip = 0x53eebbu; recomp_jump(c, 0x53eebdu); return;
}
__attribute__((noinline)) void fn_0053eebd(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0053eebd FLD ST0 */
    fset(c, 0, fabs(ST(c, 0)));  /* 0053eebf FABS */
    {   /* 0053eec1 FCOMP float ptr [0xa094e0] */
        fcom(c, ST(c, 0), (double)rdf32(0xa094e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053eec7 FNSTSW AX */
    {   /* 0053eec9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53eeccu; recomp_jump(c, 0x53eedeu); return; }  /* 0053eecc JNE 0x53eede */
    c->eip = 0x53eeccu; recomp_jump(c, 0x53eeceu); return;
}
__attribute__((noinline)) void fn_0053eece(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9edbf8u));  /* 0053eece FLD float ptr [0x9edbf8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0053eed4 FMUL ST1 */
    {   /* 0053eed6 FSTP float ptr [ESI + 0x1b0] */
        wrf32((c->r[6] + 0x1b0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53eedcu; recomp_jump(c, 0x53eee4u); return;  /* 0053eedc JMP 0x53eee4 */
}
__attribute__((noinline)) void fn_0053eede(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1b0u), (uint32_t)(c->r[3]));  /* 0053eede MOV dword ptr [ESI + 0x1b0],EBX */
    c->eip = 0x53eedeu; recomp_jump(c, 0x53eee4u); return;
}
__attribute__((noinline)) void fn_0053eee4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0053eee4 MOV EAX,dword ptr [ESP + 0x8] */
    wrf32((c->r[6] + 0x1b8u), fto_float(c, ST(c, 0)));  /* 0053eee8 FST float ptr [ESI + 0x1b8] */
    wr32((c->r[6] + 0x1bcu), (uint32_t)(c->r[0]));  /* 0053eeee MOV dword ptr [ESI + 0x1bc],EAX */
    {   /* 0053eef4 CMP byte ptr [ESI + 0x1d4],BL */
        uint32_t ad_ = (c->r[6] + 0x1d4u);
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
    wr32((c->r[6] + 0x1b4u), (uint32_t)(c->r[3]));  /* 0053eefa MOV dword ptr [ESI + 0x1b4],EBX */
    if (c->eflags_zf) { c->eip = 0x53ef00u; recomp_jump(c, 0x53ef45u); return; }  /* 0053ef00 JE 0x53ef45 */
    c->eip = 0x53ef00u; recomp_jump(c, 0x53ef02u); return;
}
__attribute__((noinline)) void fn_0053ef02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0053ef02 MOV ECX,dword ptr [ESP + 0x8] */
    wrf32((c->r[6] + 0x184u), fto_float(c, ST(c, 0)));  /* 0053ef06 FST float ptr [ESI + 0x184] */
    c->r[2] = rd32((c->r[6] + 0x1b0u));  /* 0053ef0c MOV EDX,dword ptr [ESI + 0x1b0] */
    {   /* 0053ef12 FSTP float ptr [ESI + 0x18c] */
        wrf32((c->r[6] + 0x18cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = c->r[1];  /* 0053ef18 MOV EAX,ECX */
    wr32((c->r[6] + 0x180u), (uint32_t)(c->r[3]));  /* 0053ef1a MOV dword ptr [ESI + 0x180],EBX */
    wr32((c->r[6] + 0x190u), (uint32_t)(c->r[0]));  /* 0053ef20 MOV dword ptr [ESI + 0x190],EAX */
    wr8((c->r[6] + 0x1d4u), (uint8_t)((uint8_t)c->r[3]));  /* 0053ef26 MOV byte ptr [ESI + 0x1d4],BL */
    wr32((c->r[6] + 0x188u), (uint32_t)(c->r[1]));  /* 0053ef2c MOV dword ptr [ESI + 0x188],ECX */
    wr32((c->r[6] + 0x17cu), (uint32_t)(c->r[2]));  /* 0053ef32 MOV dword ptr [ESI + 0x17c],EDX */
    {   /* 0053ef38 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0053ef39 MOV AL,0x1 */
    {   /* 0053ef3b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053ef3c ADD ESP,0x13c */
        uint32_t a_ = c->r[4], b_ = 0x13cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0053ef42 RET 0xc */
}
__attribute__((noinline)) void fn_0053ef45(X86 *RECOMP_CTX c) {
    {   /* 0053ef45 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fdrop(c);  /* 0053ef46 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0053ef48 MOV AL,0x1 */
    {   /* 0053ef4a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053ef4b ADD ESP,0x13c */
        uint32_t a_ = c->r[4], b_ = 0x13cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0053ef51 RET 0xc */
}
__attribute__((noinline)) void fn_0053ef60(X86 *RECOMP_CTX c) {
    {   /* 0053ef60 SUB ESP,0x8 */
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
    {   /* 0053ef63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ef64 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ef65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053ef66 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 0053ef69 MOV EDI,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0053ef6b MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0053ef73 OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x53ef73u; recomp_jump(c, 0x53ef76u); return;
}
__attribute__((noinline)) void fn_0053ef76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0053ef76 MOV EAX,dword ptr [EDI] */
    {   /* 0053ef78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0053ef79 MOV ECX,EDI */
    {   /* 0053ef7b CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x53ef7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53ef7bu; recomp_jump(c, 0x53ef7eu); return;
}
__attribute__((noinline)) void fn_0053ef7e(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0053ef7e FST float ptr [ESP + 0xc] */
    {   /* 0053ef82 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ef88 FNSTSW AX */
    {   /* 0053ef8a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53ef8du; recomp_jump(c, 0x53efb9u); return; }  /* 0053ef8d JNE 0x53efb9 */
    c->eip = 0x53ef8du; recomp_jump(c, 0x53ef8fu); return;
}
__attribute__((noinline)) void fn_0053ef8f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0053ef8f FLD float ptr [ESP + 0xc] */
    {   /* 0053ef93 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053ef99 FNSTSW AX */
    {   /* 0053ef9b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53ef9eu; recomp_jump(c, 0x53efb9u); return; }  /* 0053ef9e JP 0x53efb9 */
    c->eip = 0x53ef9eu; recomp_jump(c, 0x53efa0u); return;
}
__attribute__((noinline)) void fn_0053efa0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0053efa0 FLD float ptr [ESP + 0xc] */
    {   /* 0053efa4 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053efa8 FNSTSW AX */
    {   /* 0053efaa TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53efadu; recomp_jump(c, 0x53efb9u); return; }  /* 0053efad JNE 0x53efb9 */
    c->eip = 0x53efadu; recomp_jump(c, 0x53efafu); return;
}
__attribute__((noinline)) void fn_0053efaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0053efaf MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0053efb3 MOV dword ptr [ESP + 0x10],ECX */
    c->r[3] = c->r[6];  /* 0053efb7 MOV EBX,ESI */
    c->eip = 0x53efb7u; recomp_jump(c, 0x53efb9u); return;
}
__attribute__((noinline)) void fn_0053efb9(X86 *RECOMP_CTX c) {
    {   /* 0053efb9 INC ESI */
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
    {   /* 0053efba CMP ESI,0xd */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x53efbdu; recomp_jump(c, 0x53ef76u); return; }  /* 0053efbd JL 0x53ef76 */
    c->eip = 0x53efbdu; recomp_jump(c, 0x53efbfu); return;
}
__attribute__((noinline)) void fn_0053efbf(X86 *RECOMP_CTX c) {
    {   /* 0053efbf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053efc0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0053efc1 MOV EAX,EBX */
    {   /* 0053efc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053efc4 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053efc7 RET */
}
__attribute__((noinline)) void fn_0053efd0(X86 *RECOMP_CTX c) {
    {   /* 0053efd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0053efd1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0053efd5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53efd7u; recomp_jump(c, 0x53efffu); return; }  /* 0053efd7 JE 0x53efff */
    c->eip = 0x53efd7u; recomp_jump(c, 0x53efd9u); return;
}
__attribute__((noinline)) void fn_0053efd9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0053efd9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x53efd9u; recomp_jump(c, 0x53efe0u); return;
}
__attribute__((noinline)) void fn_0053efe0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0053efe0 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0053efe3 PUSH 0xa20290 */
        uint32_t v_ = 0xa20290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053efe8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053efe9 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x53efeeu);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x53efe9u; recomp_jump(c, 0x53efeeu); return;
}
__attribute__((noinline)) void fn_0053efee(X86 *RECOMP_CTX c) {
    {   /* 0053efee ADD ESP,0x8 */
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
    {   /* 0053eff1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53eff3u; recomp_jump(c, 0x53efffu); return; }  /* 0053eff3 JE 0x53efff */
    c->eip = 0x53eff3u; recomp_jump(c, 0x53eff5u); return;
}
__attribute__((noinline)) void fn_0053eff5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x104u));  /* 0053eff5 MOV ESI,dword ptr [ESI + 0x104] */
    {   /* 0053effb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53effdu; recomp_jump(c, 0x53efe0u); return; }  /* 0053effd JNE 0x53efe0 */
    c->eip = 0x53effdu; recomp_jump(c, 0x53efffu); return;
}
__attribute__((noinline)) void fn_0053efff(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0053efff MOV EAX,ESI */
    {   /* 0053f001 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f002 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f010(X86 *RECOMP_CTX c) {
    {   /* 0053f010 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053f011 MOV ESI,ECX */
    fpush(c, (double)rdf32((c->r[6] + 0x1c8u)));  /* 0053f013 FLD float ptr [ESI + 0x1c8] */
    {   /* 0053f019 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[6] + 0x1c8u), fto_float(c, ST(c, 0)));  /* 0053f01d FST float ptr [ESI + 0x1c8] */
    {   /* 0053f023 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f029 FNSTSW AX */
    {   /* 0053f02b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f02eu; recomp_jump(c, 0x53f1ceu); return; }  /* 0053f02e JP 0x53f1ce */
    c->eip = 0x53f02eu; recomp_jump(c, 0x53f034u); return;
}
__attribute__((noinline)) void fn_0053f034(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0053f034 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0053f038 INC EAX */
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
    {   /* 0053f039 CMP EAX,0xd */
        uint32_t a_ = c->r[0], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x53f03cu; recomp_jump(c, 0x53f1ceu); return; }  /* 0053f03c JA 0x53f1ce */
    c->eip = 0x53f03cu; recomp_jump(c, 0x53f042u); return;
}
__attribute__((noinline)) void fn_0053f042(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x53f200u)));  /* 0053f042 MOVZX EAX,byte ptr [EAX + 0x53f200] */
    {   /* 0053f049 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f04a JMP dword ptr [EAX*0x4 + 0x53f1f0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x53f1f0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0053f051(X86 *RECOMP_CTX c) {
    {   /* 0053f051 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f056 CALL 0x4787d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f05bu);
        recomp_call(c, 0x4787d0u);
    }
    c->eip = 0x53f056u; recomp_jump(c, 0x53f05bu); return;
}
__attribute__((noinline)) void fn_0053f05b(X86 *RECOMP_CTX c) {
    {   /* 0053f05b ADD ESP,0x4 */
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
    {   /* 0053f05e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53f060u; recomp_jump(c, 0x53f08du); return; }  /* 0053f060 JE 0x53f08d */
    c->eip = 0x53f060u; recomp_jump(c, 0x53f062u); return;
}
__attribute__((noinline)) void fn_0053f062(X86 *RECOMP_CTX c) {
    {   /* 0053f062 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f067 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53f067u; recomp_jump(c, 0x53f06cu); return;
}
__attribute__((noinline)) void fn_0053f06c(X86 *RECOMP_CTX c) {
    {   /* 0053f06c CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f071u);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f06cu; recomp_jump(c, 0x53f071u); return;
}
__attribute__((noinline)) void fn_0053f071(X86 *RECOMP_CTX c) {
    {   /* 0053f071 FSTP float ptr [ESI + 0x1c8] */
        wrf32((c->r[6] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f077 ADD ESP,0x8 */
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
    c->eip = 0x53f077u; recomp_jump(c, 0x53f07au); return;
}
__attribute__((noinline)) void fn_0053f07a(X86 *RECOMP_CTX c) {
    {   /* 0053f07a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x1ccu), (uint32_t)(c->r[7]));  /* 0053f07c MOV dword ptr [ESI + 0x1cc],EDI */
    wr32((c->r[6] + 0x1d0u), (uint32_t)(c->r[7]));  /* 0053f082 MOV dword ptr [ESI + 0x1d0],EDI */
    c->eip = 0x53f088u; recomp_jump(c, 0x53f1cdu); return;  /* 0053f088 JMP 0x53f1cd */
}
__attribute__((noinline)) void fn_0053f08d(X86 *RECOMP_CTX c) {
    {   /* 0053f08d PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f092 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f097 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f09cu);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f097u; recomp_jump(c, 0x53f09cu); return;
}
__attribute__((noinline)) void fn_0053f09c(X86 *RECOMP_CTX c) {
    {   /* 0053f09c FSTP float ptr [ESI + 0x1c8] */
        wrf32((c->r[6] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f0a2 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0a7 PUSH 0xbd4ccccd */
        uint32_t v_ = 0xbd4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0ac CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f0b1u);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f0acu; recomp_jump(c, 0x53f0b1u); return;
}
__attribute__((noinline)) void fn_0053f0b1(X86 *RECOMP_CTX c) {
    {   /* 0053f0b1 FSTP float ptr [ESI + 0x1d0] */
        wrf32((c->r[6] + 0x1d0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f0b7 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0bc PUSH 0xbdcccccd */
        uint32_t v_ = 0xbdcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0c1 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f0c6u);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f0c1u; recomp_jump(c, 0x53f0c6u); return;
}
__attribute__((noinline)) void fn_0053f0c6(X86 *RECOMP_CTX c) {
    {   /* 0053f0c6 ADD ESP,0x18 */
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
    c->eip = 0x53f0c9u; recomp_jump(c, 0x53f1c7u); return;  /* 0053f0c9 JMP 0x53f1c7 */
}
__attribute__((noinline)) void fn_0053f0ce(X86 *RECOMP_CTX c) {
    {   /* 0053f0ce PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0d3 CALL 0x4787d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f0d8u);
        recomp_call(c, 0x4787d0u);
    }
    c->eip = 0x53f0d3u; recomp_jump(c, 0x53f0d8u); return;
}
__attribute__((noinline)) void fn_0053f0d8(X86 *RECOMP_CTX c) {
    {   /* 0053f0d8 ADD ESP,0x4 */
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
    {   /* 0053f0db TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53f0ddu; recomp_jump(c, 0x53f0ebu); return; }  /* 0053f0dd JE 0x53f0eb */
    c->eip = 0x53f0ddu; recomp_jump(c, 0x53f0dfu); return;
}
__attribute__((noinline)) void fn_0053f0df(X86 *RECOMP_CTX c) {
    {   /* 0053f0df PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0e4 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53f0e9u; recomp_jump(c, 0x53f06cu); return;  /* 0053f0e9 JMP 0x53f06c */
}
__attribute__((noinline)) void fn_0053f0eb(X86 *RECOMP_CTX c) {
    {   /* 0053f0eb PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0f0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f0f5 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f0fau);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f0f5u; recomp_jump(c, 0x53f0fau); return;
}
__attribute__((noinline)) void fn_0053f0fa(X86 *RECOMP_CTX c) {
    {   /* 0053f0fa FSTP float ptr [ESI + 0x1c8] */
        wrf32((c->r[6] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f100 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f105 PUSH 0xbd4ccccd */
        uint32_t v_ = 0xbd4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f10a CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f10fu);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f10au; recomp_jump(c, 0x53f10fu); return;
}
__attribute__((noinline)) void fn_0053f10f(X86 *RECOMP_CTX c) {
    {   /* 0053f10f FSTP float ptr [ESI + 0x1d0] */
        wrf32((c->r[6] + 0x1d0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f115 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f11a PUSH 0xbe4ccccd */
        uint32_t v_ = 0xbe4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f11f CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f124u);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f11fu; recomp_jump(c, 0x53f124u); return;
}
__attribute__((noinline)) void fn_0053f124(X86 *RECOMP_CTX c) {
    {   /* 0053f124 ADD ESP,0x18 */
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
    c->eip = 0x53f127u; recomp_jump(c, 0x53f1c7u); return;  /* 0053f127 JMP 0x53f1c7 */
}
__attribute__((noinline)) void fn_0053f12c(X86 *RECOMP_CTX c) {
    {   /* 0053f12c PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f131 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f136 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f13bu);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f136u; recomp_jump(c, 0x53f13bu); return;
}
__attribute__((noinline)) void fn_0053f13b(X86 *RECOMP_CTX c) {
    {   /* 0053f13b FSTP float ptr [ESI + 0x1c8] */
        wrf32((c->r[6] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f141 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f146 CALL 0x4787d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f14bu);
        recomp_call(c, 0x4787d0u);
    }
    c->eip = 0x53f146u; recomp_jump(c, 0x53f14bu); return;
}
__attribute__((noinline)) void fn_0053f14b(X86 *RECOMP_CTX c) {
    {   /* 0053f14b ADD ESP,0xc */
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
    {   /* 0053f14e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f150u; recomp_jump(c, 0x53f07au); return; }  /* 0053f150 JNE 0x53f07a */
    c->eip = 0x53f150u; recomp_jump(c, 0x53f156u); return;
}
__attribute__((noinline)) void fn_0053f156(X86 *RECOMP_CTX c) {
    {   /* 0053f156 PUSH 0xbd4ccccd */
        uint32_t v_ = 0xbd4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f15b PUSH 0xbe19999a */
        uint32_t v_ = 0xbe19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f160 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f165u);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f160u; recomp_jump(c, 0x53f165u); return;
}
__attribute__((noinline)) void fn_0053f165(X86 *RECOMP_CTX c) {
    {   /* 0053f165 FSTP float ptr [ESI + 0x1d0] */
        wrf32((c->r[6] + 0x1d0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f16b PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f170 PUSH 0xbecccccd */
        uint32_t v_ = 0xbecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f175 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f17au);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f175u; recomp_jump(c, 0x53f17au); return;
}
__attribute__((noinline)) void fn_0053f17a(X86 *RECOMP_CTX c) {
    {   /* 0053f17a ADD ESP,0x10 */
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
    c->eip = 0x53f17du; recomp_jump(c, 0x53f1c7u); return;  /* 0053f17d JMP 0x53f1c7 */
}
__attribute__((noinline)) void fn_0053f17f(X86 *RECOMP_CTX c) {
    {   /* 0053f17f PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f184 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f189 CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f18eu);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f189u; recomp_jump(c, 0x53f18eu); return;
}
__attribute__((noinline)) void fn_0053f18e(X86 *RECOMP_CTX c) {
    {   /* 0053f18e FSTP float ptr [ESI + 0x1c8] */
        wrf32((c->r[6] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f194 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f196 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x1d0u), (uint32_t)(c->r[7]));  /* 0053f19b MOV dword ptr [ESI + 0x1d0],EDI */
    {   /* 0053f1a1 CALL 0x4787d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f1a6u);
        recomp_call(c, 0x4787d0u);
    }
    c->eip = 0x53f1a1u; recomp_jump(c, 0x53f1a6u); return;
}
__attribute__((noinline)) void fn_0053f1a6(X86 *RECOMP_CTX c) {
    {   /* 0053f1a6 ADD ESP,0xc */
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
    {   /* 0053f1a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53f1abu; recomp_jump(c, 0x53f1b5u); return; }  /* 0053f1ab JE 0x53f1b5 */
    c->eip = 0x53f1abu; recomp_jump(c, 0x53f1adu); return;
}
__attribute__((noinline)) void fn_0053f1ad(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1ccu), (uint32_t)(c->r[7]));  /* 0053f1ad MOV dword ptr [ESI + 0x1cc],EDI */
    c->eip = 0x53f1b3u; recomp_jump(c, 0x53f1cdu); return;  /* 0053f1b3 JMP 0x53f1cd */
}
__attribute__((noinline)) void fn_0053f1b5(X86 *RECOMP_CTX c) {
    {   /* 0053f1b5 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f1ba PUSH 0xbf000000 */
        uint32_t v_ = 0xbf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f1bf CALL 0x4768d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f1c4u);
        recomp_call(c, 0x4768d0u);
    }
    c->eip = 0x53f1bfu; recomp_jump(c, 0x53f1c4u); return;
}
__attribute__((noinline)) void fn_0053f1c4(X86 *RECOMP_CTX c) {
    {   /* 0053f1c4 ADD ESP,0x8 */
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
    c->eip = 0x53f1c4u; recomp_jump(c, 0x53f1c7u); return;
}
__attribute__((noinline)) void fn_0053f1c7(X86 *RECOMP_CTX c) {
    {   /* 0053f1c7 FSTP float ptr [ESI + 0x1cc] */
        wrf32((c->r[6] + 0x1ccu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53f1c7u; recomp_jump(c, 0x53f1cdu); return;
}
__attribute__((noinline)) void fn_0053f1cd(X86 *RECOMP_CTX c) {
    {   /* 0053f1cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x53f1cdu; recomp_jump(c, 0x53f1ceu); return;
}
__attribute__((noinline)) void fn_0053f1ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x1ccu)));  /* 0053f1ce FLD float ptr [ESI + 0x1cc] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0053f1d4 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0053f1d8 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f1da FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0053f1dc MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[6] + 0x1d0u)));  /* 0053f1e0 FLD float ptr [ESI + 0x1d0] */
    {   /* 0053f1e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053f1e7 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f1e9 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053f1eb RET 0x10 */
}
__attribute__((noinline)) void fn_0053f220(X86 *RECOMP_CTX c) {
    {   /* 0053f220 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f225 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053f226 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa202a4u));  /* 0053f228 MOV dword ptr [ESI],0xa202a4 */
    if (c->eflags_zf) { c->eip = 0x53f22eu; recomp_jump(c, 0x53f239u); return; }  /* 0053f22e JE 0x53f239 */
    c->eip = 0x53f22eu; recomp_jump(c, 0x53f230u); return;
}
__attribute__((noinline)) void fn_0053f230(X86 *RECOMP_CTX c) {
    {   /* 0053f230 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f231 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f236u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x53f231u; recomp_jump(c, 0x53f236u); return;
}
__attribute__((noinline)) void fn_0053f236(X86 *RECOMP_CTX c) {
    {   /* 0053f236 ADD ESP,0x4 */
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
    c->eip = 0x53f236u; recomp_jump(c, 0x53f239u); return;
}
__attribute__((noinline)) void fn_0053f239(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0053f239 MOV EAX,ESI */
    {   /* 0053f23b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f23c RET 0x4 */
}
__attribute__((noinline)) void fn_0053f240(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0053f240 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0053f244 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f245 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f246 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f248 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f24a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0053f24b MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x53f24du; recomp_jump(c, 0x53f257u); return; }  /* 0053f24d JE 0x53f257 */
    c->eip = 0x53f24du; recomp_jump(c, 0x53f24fu); return;
}
__attribute__((noinline)) void fn_0053f24f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0053f24f MOV EAX,dword ptr [EDI] */
    {   /* 0053f251 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f257u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f251u; recomp_jump(c, 0x53f257u); return;
}
__attribute__((noinline)) void fn_0053f257(X86 *RECOMP_CTX c) {
    {   /* 0053f257 CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x53f25bu; recomp_jump(c, 0x53f2a4u); return; }  /* 0053f25b JE 0x53f2a4 */
    c->eip = 0x53f25bu; recomp_jump(c, 0x53f25du); return;
}
__attribute__((noinline)) void fn_0053f25d(X86 *RECOMP_CTX c) {
    {   /* 0053f25d CMP dword ptr [EDI + 0x68],EBX */
        uint32_t ad_ = (c->r[7] + 0x68u);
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
    if (c->eflags_zf) { c->eip = 0x53f260u; recomp_jump(c, 0x53f2a4u); return; }  /* 0053f260 JE 0x53f2a4 */
    c->eip = 0x53f260u; recomp_jump(c, 0x53f262u); return;
}
__attribute__((noinline)) void fn_0053f262(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x60u));  /* 0053f262 MOV ECX,dword ptr [EDI + 0x60] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f265 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f268 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f26au; recomp_jump(c, 0x53f2a4u); return; }  /* 0053f26a JE 0x53f2a4 */
    c->eip = 0x53f26au; recomp_jump(c, 0x53f26cu); return;
}
__attribute__((noinline)) void fn_0053f26c(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x5cu);  /* 0053f26c LEA ESI,dword ptr [EDI + 0x5c] */
    ;  /* 0053f26f NOP */
    c->eip = 0x53f26fu; recomp_jump(c, 0x53f270u); return;
}
__attribute__((noinline)) void fn_0053f270(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0053f270 MOV EDX,dword ptr [ECX] */
    {   /* 0053f272 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f274 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f276u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f274u; recomp_jump(c, 0x53f276u); return;
}
__attribute__((noinline)) void fn_0053f276(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f276 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f279 MOV EAX,dword ptr [ECX] */
    {   /* 0053f27b CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f27d MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f280u; recomp_jump(c, 0x53f287u); return; }  /* 0053f280 JE 0x53f287 */
    c->eip = 0x53f280u; recomp_jump(c, 0x53f282u); return;
}
__attribute__((noinline)) void fn_0053f282(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f282 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f285u; recomp_jump(c, 0x53f28au); return;  /* 0053f285 JMP 0x53f28a */
}
__attribute__((noinline)) void fn_0053f287(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f287 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f287u; recomp_jump(c, 0x53f28au); return;
}
__attribute__((noinline)) void fn_0053f28a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053f28a MOV EAX,dword ptr [ESI] */
    {   /* 0053f28c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f28d MOV ECX,ESI */
    {   /* 0053f28f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f292u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f28fu; recomp_jump(c, 0x53f292u); return;
}
__attribute__((noinline)) void fn_0053f292(X86 *RECOMP_CTX c) {
    {   /* 0053f292 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f295 CMP dword ptr [EDI + 0x68],EBX */
        uint32_t ad_ = (c->r[7] + 0x68u);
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
    if (c->eflags_zf) { c->eip = 0x53f298u; recomp_jump(c, 0x53f2a4u); return; }  /* 0053f298 JE 0x53f2a4 */
    c->eip = 0x53f298u; recomp_jump(c, 0x53f29au); return;
}
__attribute__((noinline)) void fn_0053f29a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x60u));  /* 0053f29a MOV ECX,dword ptr [EDI + 0x60] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f29d MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f2a0 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f2a2u; recomp_jump(c, 0x53f270u); return; }  /* 0053f2a2 JNE 0x53f270 */
    c->eip = 0x53f2a2u; recomp_jump(c, 0x53f2a4u); return;
}
__attribute__((noinline)) void fn_0053f2a4(X86 *RECOMP_CTX c) {
    {   /* 0053f2a4 CMP byte ptr [ESP + 0x14],BL */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x53f2a8u; recomp_jump(c, 0x53f2ffu); return; }  /* 0053f2a8 JE 0x53f2ff */
    c->eip = 0x53f2a8u; recomp_jump(c, 0x53f2aau); return;
}
__attribute__((noinline)) void fn_0053f2aa(X86 *RECOMP_CTX c) {
    {   /* 0053f2aa CMP dword ptr [EDI + 0xc4],EBX */
        uint32_t ad_ = (c->r[7] + 0xc4u);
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
    if (c->eflags_zf) { c->eip = 0x53f2b0u; recomp_jump(c, 0x53f2ffu); return; }  /* 0053f2b0 JE 0x53f2ff */
    c->eip = 0x53f2b0u; recomp_jump(c, 0x53f2b2u); return;
}
__attribute__((noinline)) void fn_0053f2b2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xbcu));  /* 0053f2b2 MOV EDX,dword ptr [EDI + 0xbc] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0053f2b8 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0053f2bb CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f2bdu; recomp_jump(c, 0x53f2ffu); return; }  /* 0053f2bd JE 0x53f2ff */
    c->eip = 0x53f2bdu; recomp_jump(c, 0x53f2bfu); return;
}
__attribute__((noinline)) void fn_0053f2bf(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0xb8u);  /* 0053f2bf LEA ESI,dword ptr [EDI + 0xb8] */
    c->eip = 0x53f2bfu; recomp_jump(c, 0x53f2c5u); return;
}
__attribute__((noinline)) void fn_0053f2c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053f2c5 MOV EAX,dword ptr [ECX] */
    {   /* 0053f2c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f2c9 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f2cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f2c9u; recomp_jump(c, 0x53f2cbu); return;
}
__attribute__((noinline)) void fn_0053f2cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f2cb MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f2ce MOV EAX,dword ptr [ECX] */
    {   /* 0053f2d0 CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f2d2 MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f2d5u; recomp_jump(c, 0x53f2dcu); return; }  /* 0053f2d5 JE 0x53f2dc */
    c->eip = 0x53f2d5u; recomp_jump(c, 0x53f2d7u); return;
}
__attribute__((noinline)) void fn_0053f2d7(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f2d7 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f2dau; recomp_jump(c, 0x53f2dfu); return;  /* 0053f2da JMP 0x53f2df */
}
__attribute__((noinline)) void fn_0053f2dc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f2dc MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f2dcu; recomp_jump(c, 0x53f2dfu); return;
}
__attribute__((noinline)) void fn_0053f2df(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053f2df MOV EDX,dword ptr [ESI] */
    {   /* 0053f2e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f2e2 MOV ECX,ESI */
    {   /* 0053f2e4 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f2e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f2e4u; recomp_jump(c, 0x53f2e7u); return;
}
__attribute__((noinline)) void fn_0053f2e7(X86 *RECOMP_CTX c) {
    {   /* 0053f2e7 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f2ea CMP dword ptr [EDI + 0xc4],EBX */
        uint32_t ad_ = (c->r[7] + 0xc4u);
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
    if (c->eflags_zf) { c->eip = 0x53f2f0u; recomp_jump(c, 0x53f2ffu); return; }  /* 0053f2f0 JE 0x53f2ff */
    c->eip = 0x53f2f0u; recomp_jump(c, 0x53f2f2u); return;
}
__attribute__((noinline)) void fn_0053f2f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xbcu));  /* 0053f2f2 MOV EAX,dword ptr [EDI + 0xbc] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0053f2f8 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0053f2fb CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f2fdu; recomp_jump(c, 0x53f2c5u); return; }  /* 0053f2fd JNE 0x53f2c5 */
    c->eip = 0x53f2fdu; recomp_jump(c, 0x53f2ffu); return;
}
__attribute__((noinline)) void fn_0053f2ff(X86 *RECOMP_CTX c) {
    {   /* 0053f2ff CMP byte ptr [ESP + 0x1c],BL */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    if (c->eflags_zf) { c->eip = 0x53f303u; recomp_jump(c, 0x53f35au); return; }  /* 0053f303 JE 0x53f35a */
    c->eip = 0x53f303u; recomp_jump(c, 0x53f305u); return;
}
__attribute__((noinline)) void fn_0053f305(X86 *RECOMP_CTX c) {
    {   /* 0053f305 CMP dword ptr [EDI + 0x120],EBX */
        uint32_t ad_ = (c->r[7] + 0x120u);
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
    if (c->eflags_zf) { c->eip = 0x53f30bu; recomp_jump(c, 0x53f35au); return; }  /* 0053f30b JE 0x53f35a */
    c->eip = 0x53f30bu; recomp_jump(c, 0x53f30du); return;
}
__attribute__((noinline)) void fn_0053f30d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x118u));  /* 0053f30d MOV ECX,dword ptr [EDI + 0x118] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f313 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f316 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f318u; recomp_jump(c, 0x53f35au); return; }  /* 0053f318 JE 0x53f35a */
    c->eip = 0x53f318u; recomp_jump(c, 0x53f31au); return;
}
__attribute__((noinline)) void fn_0053f31a(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x114u);  /* 0053f31a LEA ESI,dword ptr [EDI + 0x114] */
    c->eip = 0x53f31au; recomp_jump(c, 0x53f320u); return;
}
__attribute__((noinline)) void fn_0053f320(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0053f320 MOV EDX,dword ptr [ECX] */
    {   /* 0053f322 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f324 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f326u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f324u; recomp_jump(c, 0x53f326u); return;
}
__attribute__((noinline)) void fn_0053f326(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f326 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f329 MOV EAX,dword ptr [ECX] */
    {   /* 0053f32b CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f32d MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f330u; recomp_jump(c, 0x53f337u); return; }  /* 0053f330 JE 0x53f337 */
    c->eip = 0x53f330u; recomp_jump(c, 0x53f332u); return;
}
__attribute__((noinline)) void fn_0053f332(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f332 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f335u; recomp_jump(c, 0x53f33au); return;  /* 0053f335 JMP 0x53f33a */
}
__attribute__((noinline)) void fn_0053f337(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f337 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f337u; recomp_jump(c, 0x53f33au); return;
}
__attribute__((noinline)) void fn_0053f33a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053f33a MOV EAX,dword ptr [ESI] */
    {   /* 0053f33c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f33d MOV ECX,ESI */
    {   /* 0053f33f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f342u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f33fu; recomp_jump(c, 0x53f342u); return;
}
__attribute__((noinline)) void fn_0053f342(X86 *RECOMP_CTX c) {
    {   /* 0053f342 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f345 CMP dword ptr [EDI + 0x120],EBX */
        uint32_t ad_ = (c->r[7] + 0x120u);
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
    if (c->eflags_zf) { c->eip = 0x53f34bu; recomp_jump(c, 0x53f35au); return; }  /* 0053f34b JE 0x53f35a */
    c->eip = 0x53f34bu; recomp_jump(c, 0x53f34du); return;
}
__attribute__((noinline)) void fn_0053f34d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x118u));  /* 0053f34d MOV ECX,dword ptr [EDI + 0x118] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f353 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f356 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f358u; recomp_jump(c, 0x53f320u); return; }  /* 0053f358 JNE 0x53f320 */
    c->eip = 0x53f358u; recomp_jump(c, 0x53f35au); return;
}
__attribute__((noinline)) void fn_0053f35a(X86 *RECOMP_CTX c) {
    {   /* 0053f35a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053f35b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053f35c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053f35d RET 0x10 */
}
__attribute__((noinline)) void fn_0053f360(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0053f360 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0053f364 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f365 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f366 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f368 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f36a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0053f36b MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x53f36du; recomp_jump(c, 0x53f3b5u); return; }  /* 0053f36d JE 0x53f3b5 */
    c->eip = 0x53f36du; recomp_jump(c, 0x53f36fu); return;
}
__attribute__((noinline)) void fn_0053f36f(X86 *RECOMP_CTX c) {
    {   /* 0053f36f CMP dword ptr [EDI + 0x30],EBX */
        uint32_t ad_ = (c->r[7] + 0x30u);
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
    if (c->eflags_zf) { c->eip = 0x53f372u; recomp_jump(c, 0x53f3b5u); return; }  /* 0053f372 JE 0x53f3b5 */
    c->eip = 0x53f372u; recomp_jump(c, 0x53f374u); return;
}
__attribute__((noinline)) void fn_0053f374(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0053f374 MOV EAX,dword ptr [EDI + 0x28] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0053f377 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0053f37a CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f37cu; recomp_jump(c, 0x53f3b5u); return; }  /* 0053f37c JE 0x53f3b5 */
    c->eip = 0x53f37cu; recomp_jump(c, 0x53f37eu); return;
}
__attribute__((noinline)) void fn_0053f37e(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x24u);  /* 0053f37e LEA ESI,dword ptr [EDI + 0x24] */
    c->eip = 0x53f37eu; recomp_jump(c, 0x53f381u); return;
}
__attribute__((noinline)) void fn_0053f381(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0053f381 MOV EDX,dword ptr [ECX] */
    {   /* 0053f383 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f385 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f387u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f385u; recomp_jump(c, 0x53f387u); return;
}
__attribute__((noinline)) void fn_0053f387(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f387 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f38a MOV EAX,dword ptr [ECX] */
    {   /* 0053f38c CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f38e MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f391u; recomp_jump(c, 0x53f398u); return; }  /* 0053f391 JE 0x53f398 */
    c->eip = 0x53f391u; recomp_jump(c, 0x53f393u); return;
}
__attribute__((noinline)) void fn_0053f393(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f393 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f396u; recomp_jump(c, 0x53f39bu); return;  /* 0053f396 JMP 0x53f39b */
}
__attribute__((noinline)) void fn_0053f398(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f398 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f398u; recomp_jump(c, 0x53f39bu); return;
}
__attribute__((noinline)) void fn_0053f39b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053f39b MOV EAX,dword ptr [ESI] */
    {   /* 0053f39d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f39e MOV ECX,ESI */
    {   /* 0053f3a0 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f3a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f3a0u; recomp_jump(c, 0x53f3a3u); return;
}
__attribute__((noinline)) void fn_0053f3a3(X86 *RECOMP_CTX c) {
    {   /* 0053f3a3 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f3a6 CMP dword ptr [EDI + 0x30],EBX */
        uint32_t ad_ = (c->r[7] + 0x30u);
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
    if (c->eflags_zf) { c->eip = 0x53f3a9u; recomp_jump(c, 0x53f3b5u); return; }  /* 0053f3a9 JE 0x53f3b5 */
    c->eip = 0x53f3a9u; recomp_jump(c, 0x53f3abu); return;
}
__attribute__((noinline)) void fn_0053f3ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 0053f3ab MOV ECX,dword ptr [EDI + 0x28] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f3ae MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f3b1 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f3b3u; recomp_jump(c, 0x53f381u); return; }  /* 0053f3b3 JNE 0x53f381 */
    c->eip = 0x53f3b3u; recomp_jump(c, 0x53f3b5u); return;
}
__attribute__((noinline)) void fn_0053f3b5(X86 *RECOMP_CTX c) {
    {   /* 0053f3b5 CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x53f3b9u; recomp_jump(c, 0x53f410u); return; }  /* 0053f3b9 JE 0x53f410 */
    c->eip = 0x53f3b9u; recomp_jump(c, 0x53f3bbu); return;
}
__attribute__((noinline)) void fn_0053f3bb(X86 *RECOMP_CTX c) {
    {   /* 0053f3bb CMP dword ptr [EDI + 0x8c],EBX */
        uint32_t ad_ = (c->r[7] + 0x8cu);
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
    if (c->eflags_zf) { c->eip = 0x53f3c1u; recomp_jump(c, 0x53f410u); return; }  /* 0053f3c1 JE 0x53f410 */
    c->eip = 0x53f3c1u; recomp_jump(c, 0x53f3c3u); return;
}
__attribute__((noinline)) void fn_0053f3c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x84u));  /* 0053f3c3 MOV EDX,dword ptr [EDI + 0x84] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0053f3c9 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0053f3cc CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f3ceu; recomp_jump(c, 0x53f410u); return; }  /* 0053f3ce JE 0x53f410 */
    c->eip = 0x53f3ceu; recomp_jump(c, 0x53f3d0u); return;
}
__attribute__((noinline)) void fn_0053f3d0(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x80u);  /* 0053f3d0 LEA ESI,dword ptr [EDI + 0x80] */
    c->eip = 0x53f3d0u; recomp_jump(c, 0x53f3d6u); return;
}
__attribute__((noinline)) void fn_0053f3d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053f3d6 MOV EAX,dword ptr [ECX] */
    {   /* 0053f3d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f3da CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f3dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f3dau; recomp_jump(c, 0x53f3dcu); return;
}
__attribute__((noinline)) void fn_0053f3dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f3dc MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f3df MOV EAX,dword ptr [ECX] */
    {   /* 0053f3e1 CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f3e3 MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f3e6u; recomp_jump(c, 0x53f3edu); return; }  /* 0053f3e6 JE 0x53f3ed */
    c->eip = 0x53f3e6u; recomp_jump(c, 0x53f3e8u); return;
}
__attribute__((noinline)) void fn_0053f3e8(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f3e8 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f3ebu; recomp_jump(c, 0x53f3f0u); return;  /* 0053f3eb JMP 0x53f3f0 */
}
__attribute__((noinline)) void fn_0053f3ed(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f3ed MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f3edu; recomp_jump(c, 0x53f3f0u); return;
}
__attribute__((noinline)) void fn_0053f3f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053f3f0 MOV EDX,dword ptr [ESI] */
    {   /* 0053f3f2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f3f3 MOV ECX,ESI */
    {   /* 0053f3f5 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f3f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f3f5u; recomp_jump(c, 0x53f3f8u); return;
}
__attribute__((noinline)) void fn_0053f3f8(X86 *RECOMP_CTX c) {
    {   /* 0053f3f8 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f3fb CMP dword ptr [EDI + 0x8c],EBX */
        uint32_t ad_ = (c->r[7] + 0x8cu);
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
    if (c->eflags_zf) { c->eip = 0x53f401u; recomp_jump(c, 0x53f410u); return; }  /* 0053f401 JE 0x53f410 */
    c->eip = 0x53f401u; recomp_jump(c, 0x53f403u); return;
}
__attribute__((noinline)) void fn_0053f403(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x84u));  /* 0053f403 MOV EAX,dword ptr [EDI + 0x84] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0053f409 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0053f40c CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f40eu; recomp_jump(c, 0x53f3d6u); return; }  /* 0053f40e JNE 0x53f3d6 */
    c->eip = 0x53f40eu; recomp_jump(c, 0x53f410u); return;
}
__attribute__((noinline)) void fn_0053f410(X86 *RECOMP_CTX c) {
    {   /* 0053f410 CMP byte ptr [ESP + 0x14],BL */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x53f414u; recomp_jump(c, 0x53f46bu); return; }  /* 0053f414 JE 0x53f46b */
    c->eip = 0x53f414u; recomp_jump(c, 0x53f416u); return;
}
__attribute__((noinline)) void fn_0053f416(X86 *RECOMP_CTX c) {
    {   /* 0053f416 CMP dword ptr [EDI + 0xe8],EBX */
        uint32_t ad_ = (c->r[7] + 0xe8u);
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
    if (c->eflags_zf) { c->eip = 0x53f41cu; recomp_jump(c, 0x53f46bu); return; }  /* 0053f41c JE 0x53f46b */
    c->eip = 0x53f41cu; recomp_jump(c, 0x53f41eu); return;
}
__attribute__((noinline)) void fn_0053f41e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xe0u));  /* 0053f41e MOV ECX,dword ptr [EDI + 0xe0] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f424 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f427 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f429u; recomp_jump(c, 0x53f46bu); return; }  /* 0053f429 JE 0x53f46b */
    c->eip = 0x53f429u; recomp_jump(c, 0x53f42bu); return;
}
__attribute__((noinline)) void fn_0053f42b(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0xdcu);  /* 0053f42b LEA ESI,dword ptr [EDI + 0xdc] */
    c->eip = 0x53f42bu; recomp_jump(c, 0x53f431u); return;
}
__attribute__((noinline)) void fn_0053f431(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0053f431 MOV EDX,dword ptr [ECX] */
    {   /* 0053f433 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f435 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f437u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f435u; recomp_jump(c, 0x53f437u); return;
}
__attribute__((noinline)) void fn_0053f437(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f437 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f43a MOV EAX,dword ptr [ECX] */
    {   /* 0053f43c CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f43e MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f441u; recomp_jump(c, 0x53f448u); return; }  /* 0053f441 JE 0x53f448 */
    c->eip = 0x53f441u; recomp_jump(c, 0x53f443u); return;
}
__attribute__((noinline)) void fn_0053f443(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f443 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f446u; recomp_jump(c, 0x53f44bu); return;  /* 0053f446 JMP 0x53f44b */
}
__attribute__((noinline)) void fn_0053f448(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f448 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f448u; recomp_jump(c, 0x53f44bu); return;
}
__attribute__((noinline)) void fn_0053f44b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053f44b MOV EAX,dword ptr [ESI] */
    {   /* 0053f44d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f44e MOV ECX,ESI */
    {   /* 0053f450 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f453u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f450u; recomp_jump(c, 0x53f453u); return;
}
__attribute__((noinline)) void fn_0053f453(X86 *RECOMP_CTX c) {
    {   /* 0053f453 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f456 CMP dword ptr [EDI + 0xe8],EBX */
        uint32_t ad_ = (c->r[7] + 0xe8u);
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
    if (c->eflags_zf) { c->eip = 0x53f45cu; recomp_jump(c, 0x53f46bu); return; }  /* 0053f45c JE 0x53f46b */
    c->eip = 0x53f45cu; recomp_jump(c, 0x53f45eu); return;
}
__attribute__((noinline)) void fn_0053f45e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xe0u));  /* 0053f45e MOV ECX,dword ptr [EDI + 0xe0] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0053f464 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0053f467 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f469u; recomp_jump(c, 0x53f431u); return; }  /* 0053f469 JNE 0x53f431 */
    c->eip = 0x53f469u; recomp_jump(c, 0x53f46bu); return;
}
__attribute__((noinline)) void fn_0053f46b(X86 *RECOMP_CTX c) {
    {   /* 0053f46b CMP byte ptr [ESP + 0x1c],BL */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    if (c->eflags_zf) { c->eip = 0x53f46fu; recomp_jump(c, 0x53f4cau); return; }  /* 0053f46f JE 0x53f4ca */
    c->eip = 0x53f46fu; recomp_jump(c, 0x53f471u); return;
}
__attribute__((noinline)) void fn_0053f471(X86 *RECOMP_CTX c) {
    {   /* 0053f471 CMP dword ptr [EDI + 0x144],EBX */
        uint32_t ad_ = (c->r[7] + 0x144u);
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
    if (c->eflags_zf) { c->eip = 0x53f477u; recomp_jump(c, 0x53f4cau); return; }  /* 0053f477 JE 0x53f4ca */
    c->eip = 0x53f477u; recomp_jump(c, 0x53f479u); return;
}
__attribute__((noinline)) void fn_0053f479(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x13cu));  /* 0053f479 MOV EDX,dword ptr [EDI + 0x13c] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0053f47f MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0053f482 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x53f484u; recomp_jump(c, 0x53f4cau); return; }  /* 0053f484 JE 0x53f4ca */
    c->eip = 0x53f484u; recomp_jump(c, 0x53f486u); return;
}
__attribute__((noinline)) void fn_0053f486(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x138u);  /* 0053f486 LEA ESI,dword ptr [EDI + 0x138] */
    c->r[4] = c->r[4];  /* 0053f48c LEA ESP,dword ptr [ESP] */
    c->eip = 0x53f48cu; recomp_jump(c, 0x53f490u); return;
}
__attribute__((noinline)) void fn_0053f490(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0053f490 MOV EAX,dword ptr [ECX] */
    {   /* 0053f492 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f494 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x53f496u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f494u; recomp_jump(c, 0x53f496u); return;
}
__attribute__((noinline)) void fn_0053f496(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0053f496 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053f499 MOV EAX,dword ptr [ECX] */
    {   /* 0053f49b CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053f49d MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53f4a0u; recomp_jump(c, 0x53f4a7u); return; }  /* 0053f4a0 JE 0x53f4a7 */
    c->eip = 0x53f4a0u; recomp_jump(c, 0x53f4a2u); return;
}
__attribute__((noinline)) void fn_0053f4a2(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053f4a2 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53f4a5u; recomp_jump(c, 0x53f4aau); return;  /* 0053f4a5 JMP 0x53f4aa */
}
__attribute__((noinline)) void fn_0053f4a7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0053f4a7 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x53f4a7u; recomp_jump(c, 0x53f4aau); return;
}
__attribute__((noinline)) void fn_0053f4aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053f4aa MOV EDX,dword ptr [ESI] */
    {   /* 0053f4ac PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053f4ad MOV ECX,ESI */
    {   /* 0053f4af CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53f4b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53f4afu; recomp_jump(c, 0x53f4b2u); return;
}
__attribute__((noinline)) void fn_0053f4b2(X86 *RECOMP_CTX c) {
    {   /* 0053f4b2 DEC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053f4b5 CMP dword ptr [EDI + 0x144],EBX */
        uint32_t ad_ = (c->r[7] + 0x144u);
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
    if (c->eflags_zf) { c->eip = 0x53f4bbu; recomp_jump(c, 0x53f4cau); return; }  /* 0053f4bb JE 0x53f4ca */
    c->eip = 0x53f4bbu; recomp_jump(c, 0x53f4bdu); return;
}
__attribute__((noinline)) void fn_0053f4bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x13cu));  /* 0053f4bd MOV EAX,dword ptr [EDI + 0x13c] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0053f4c3 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0053f4c6 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53f4c8u; recomp_jump(c, 0x53f490u); return; }  /* 0053f4c8 JNE 0x53f490 */
    c->eip = 0x53f4c8u; recomp_jump(c, 0x53f4cau); return;
}
__attribute__((noinline)) void fn_0053f4ca(X86 *RECOMP_CTX c) {
    {   /* 0053f4ca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053f4cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053f4cc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053f4cd RET 0x10 */
}
__attribute__((noinline)) void fn_0053f4d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0053f4d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0053f4d4 SUB EAX,0x0 */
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
    if (c->eflags_zf) { c->eip = 0x53f4d7u; recomp_jump(c, 0x53f4ffu); return; }  /* 0053f4d7 JE 0x53f4ff */
    c->eip = 0x53f4d7u; recomp_jump(c, 0x53f4d9u); return;
}
__attribute__((noinline)) void fn_0053f4d9(X86 *RECOMP_CTX c) {
    {   /* 0053f4d9 SUB EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x53f4dcu; recomp_jump(c, 0x53f4f4u); return; }  /* 0053f4dc JE 0x53f4f4 */
    c->eip = 0x53f4dcu; recomp_jump(c, 0x53f4deu); return;
}
__attribute__((noinline)) void fn_0053f4de(X86 *RECOMP_CTX c) {
    {   /* 0053f4de DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x53f4dfu; recomp_jump(c, 0x53f4e6u); return; }  /* 0053f4df JE 0x53f4e6 */
    c->eip = 0x53f4dfu; recomp_jump(c, 0x53f4e1u); return;
}
__attribute__((noinline)) void fn_0053f4e1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0053f4e1 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f4e3 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f4e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x120u));  /* 0053f4e6 MOV EAX,dword ptr [ECX + 0x120] */
    {   /* 0053f4ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f4ee SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f4f1 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f4f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x68u));  /* 0053f4f4 MOV EAX,dword ptr [ECX + 0x68] */
    {   /* 0053f4f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f4f9 SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f4fc RET 0x4 */
}
__attribute__((noinline)) void fn_0053f4ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xc4u));  /* 0053f4ff MOV EAX,dword ptr [ECX + 0xc4] */
    {   /* 0053f505 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f507 SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f50a RET 0x4 */
}
__attribute__((noinline)) void fn_0053f510(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0053f510 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0053f514 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x53f517u; recomp_jump(c, 0x53f555u); return; }  /* 0053f517 JA 0x53f555 */
    c->eip = 0x53f517u; recomp_jump(c, 0x53f519u); return;
}
__attribute__((noinline)) void fn_0053f519(X86 *RECOMP_CTX c) {
    {   /* 0053f519 JMP dword ptr [EAX*0x4 + 0x53f55c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x53f55cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0053f520(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 0053f520 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 0053f523 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f525 SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f528 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f52b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xe8u));  /* 0053f52b MOV EAX,dword ptr [ECX + 0xe8] */
    {   /* 0053f531 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f533 SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f536 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f539(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8cu));  /* 0053f539 MOV EAX,dword ptr [ECX + 0x8c] */
    {   /* 0053f53f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f541 SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f544 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f547(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x144u));  /* 0053f547 MOV EAX,dword ptr [ECX + 0x144] */
    {   /* 0053f54d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0053f54f SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f552 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f555(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0053f555 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053f557 RET 0x4 */
}
__attribute__((noinline)) void fn_0053f570(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482d0u));  /* 0053f570 FLD float ptr [0xb482d0] */
    {   /* 0053f576 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053f577 MOV ESI,ECX */
    fpush(c, (double)rdf32((c->r[6] + 0x170u)));  /* 0053f579 FLD float ptr [ESI + 0x170] */
    {   /* 0053f57f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f581 FNSTSW AX */
    {   /* 0053f583 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f586u; recomp_jump(c, 0x53f5d8u); return; }  /* 0053f586 JP 0x53f5d8 */
    c->eip = 0x53f586u; recomp_jump(c, 0x53f588u); return;
}
__attribute__((noinline)) void fn_0053f588(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482d4u));  /* 0053f588 FLD float ptr [0xb482d4] */
    fpush(c, (double)rdf32((c->r[6] + 0x174u)));  /* 0053f58e FLD float ptr [ESI + 0x174] */
    {   /* 0053f594 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f596 FNSTSW AX */
    {   /* 0053f598 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f59bu; recomp_jump(c, 0x53f5d8u); return; }  /* 0053f59b JP 0x53f5d8 */
    c->eip = 0x53f59bu; recomp_jump(c, 0x53f59du); return;
}
__attribute__((noinline)) void fn_0053f59d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482d8u));  /* 0053f59d FLD float ptr [0xb482d8] */
    fpush(c, (double)rdf32((c->r[6] + 0x178u)));  /* 0053f5a3 FLD float ptr [ESI + 0x178] */
    {   /* 0053f5a9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f5ab FNSTSW AX */
    {   /* 0053f5ad TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f5b0u; recomp_jump(c, 0x53f5d8u); return; }  /* 0053f5b0 JP 0x53f5d8 */
    c->eip = 0x53f5b0u; recomp_jump(c, 0x53f5b2u); return;
}
__attribute__((noinline)) void fn_0053f5b2(X86 *RECOMP_CTX c) {
    {   /* 0053f5b2 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0053f5b7 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0053f5bb CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f5c0u);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x53f5bbu; recomp_jump(c, 0x53f5c0u); return;
}
__attribute__((noinline)) void fn_0053f5c0(X86 *RECOMP_CTX c) {
    {   /* 0053f5c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53f5c2u; recomp_jump(c, 0x53f5d8u); return; }  /* 0053f5c2 JE 0x53f5d8 */
    c->eip = 0x53f5c2u; recomp_jump(c, 0x53f5c4u); return;
}
__attribute__((noinline)) void fn_0053f5c4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1c0u), (uint32_t)(0x1u));  /* 0053f5c4 MOV dword ptr [ESI + 0x1c0],0x1 */
    wr32((c->r[6] + 0x1c4u), (uint32_t)(0x0u));  /* 0053f5ce MOV dword ptr [ESI + 0x1c4],0x0 */
    c->eip = 0x53f5ceu; recomp_jump(c, 0x53f5d8u); return;
}
__attribute__((noinline)) void fn_0053f5d8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482d0u));  /* 0053f5d8 FLD float ptr [0xb482d0] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f5de FLD float ptr [ESP + 0x8] */
    {   /* 0053f5e2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f5e4 FNSTSW AX */
    {   /* 0053f5e6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f5e9u; recomp_jump(c, 0x53f61bu); return; }  /* 0053f5e9 JP 0x53f61b */
    c->eip = 0x53f5e9u; recomp_jump(c, 0x53f5ebu); return;
}
__attribute__((noinline)) void fn_0053f5eb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482d4u));  /* 0053f5eb FLD float ptr [0xb482d4] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0053f5f1 FLD float ptr [ESP + 0xc] */
    {   /* 0053f5f5 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f5f7 FNSTSW AX */
    {   /* 0053f5f9 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f5fcu; recomp_jump(c, 0x53f61bu); return; }  /* 0053f5fc JP 0x53f61b */
    c->eip = 0x53f5fcu; recomp_jump(c, 0x53f5feu); return;
}
__attribute__((noinline)) void fn_0053f5fe(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482d8u));  /* 0053f5fe FLD float ptr [0xb482d8] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0053f604 FLD float ptr [ESP + 0x10] */
    {   /* 0053f608 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f60a FNSTSW AX */
    {   /* 0053f60c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f60fu; recomp_jump(c, 0x53f61bu); return; }  /* 0053f60f JP 0x53f61b */
    c->eip = 0x53f60fu; recomp_jump(c, 0x53f611u); return;
}
__attribute__((noinline)) void fn_0053f611(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1c0u), (uint32_t)(0x0u));  /* 0053f611 MOV dword ptr [ESI + 0x1c0],0x0 */
    c->eip = 0x53f611u; recomp_jump(c, 0x53f61bu); return;
}
__attribute__((noinline)) void fn_0053f61b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0053f61b MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0053f61f MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0053f623 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x170u), (uint32_t)(c->r[0]));  /* 0053f627 MOV dword ptr [ESI + 0x170],EAX */
    wr32((c->r[6] + 0x174u), (uint32_t)(c->r[1]));  /* 0053f62d MOV dword ptr [ESI + 0x174],ECX */
    wr32((c->r[6] + 0x178u), (uint32_t)(c->r[2]));  /* 0053f633 MOV dword ptr [ESI + 0x178],EDX */
    wr8((c->r[6] + 0x1d5u), (uint8_t)(0x1u));  /* 0053f639 MOV byte ptr [ESI + 0x1d5],0x1 */
    {   /* 0053f640 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053f641 RET 0x10 */
}
__attribute__((noinline)) void fn_0053f650(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x1dau))) & 0xffu);  /* 0053f650 MOV AL,byte ptr [ECX + 0x1da] */
    {   /* 0053f656 SUB ESP,0x8 */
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
    {   /* 0053f659 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53f65bu; recomp_jump(c, 0x53f679u); return; }  /* 0053f65b JE 0x53f679 */
    c->eip = 0x53f65bu; recomp_jump(c, 0x53f65du); return;
}
__attribute__((noinline)) void fn_0053f65d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0053f65d MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0053f661 MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0053f665 MOV dword ptr [EAX],0x0 */
    wr32(c->r[1], (uint32_t)(0x0u));  /* 0053f66b MOV dword ptr [ECX],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0053f671 MOV AL,0x1 */
    {   /* 0053f673 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053f676 RET 0x10 */
}
__attribute__((noinline)) void fn_0053f679(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x1b0u)));  /* 0053f679 FLD float ptr [ECX + 0x1b0] */
    {   /* 0053f67f FSUB float ptr [ECX + 0x17c] */
        double v_ = (double)rdf32((c->r[1] + 0x17cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0053f685 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x1b4u)));  /* 0053f688 FLD float ptr [ECX + 0x1b4] */
    {   /* 0053f68e FSUB float ptr [ECX + 0x180] */
        double v_ = (double)rdf32((c->r[1] + 0x180u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x1acu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f69e FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0053f6a4 FST float ptr [ESP + 0xc] */
    fset(c, 0, -(ST(c, 0)));  /* 0053f6a8 FCHS */
    fpush_st(c, 0);  /* 0053f6aa FLD ST0 */
    fpush(c, (double)rdf32(c->r[4]));  /* 0053f6ac FLD float ptr [ESP] */
    {   /* 0053f6af FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f6b3 FNSTSW AX */
    {   /* 0053f6b5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f6b8u; recomp_jump(c, 0x53f6dau); return; }  /* 0053f6b8 JNE 0x53f6da */
    c->eip = 0x53f6b8u; recomp_jump(c, 0x53f6bau); return;
}
__attribute__((noinline)) void fn_0053f6ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0053f6ba MOV EDX,dword ptr [ESP + 0xc] */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 0053f6be MOV dword ptr [ESP],EDX */
    c->eip = 0x53f6beu; recomp_jump(c, 0x53f6c1u); return;
}
__attribute__((noinline)) void fn_0053f6c1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f6c1 FSTP ST0 */
    c->eip = 0x53f6c1u; recomp_jump(c, 0x53f6c3u); return;
}
__attribute__((noinline)) void fn_0053f6c3(X86 *RECOMP_CTX c) {
    {   /* 0053f6c3 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));  /* 0053f6c7 FCOM float ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f6cb FNSTSW AX */
    {   /* 0053f6cd TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f6d0u; recomp_jump(c, 0x53f6ebu); return; }  /* 0053f6d0 JNE 0x53f6eb */
    c->eip = 0x53f6d0u; recomp_jump(c, 0x53f6d2u); return;
}
__attribute__((noinline)) void fn_0053f6d2(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f6d2 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0053f6d4 FLD float ptr [ESP + 0xc] */
    c->eip = 0x53f6d8u; recomp_jump(c, 0x53f6fcu); return;  /* 0053f6d8 JMP 0x53f6fc */
}
__attribute__((noinline)) void fn_0053f6da(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 0053f6da FLD float ptr [ESP] */
    {   /* 0053f6dd FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f6df FNSTSW AX */
    {   /* 0053f6e1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f6e4u; recomp_jump(c, 0x53f6c1u); return; }  /* 0053f6e4 JP 0x53f6c1 */
    c->eip = 0x53f6e4u; recomp_jump(c, 0x53f6e6u); return;
}
__attribute__((noinline)) void fn_0053f6e6(X86 *RECOMP_CTX c) {
    {   /* 0053f6e6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53f6e9u; recomp_jump(c, 0x53f6c3u); return;  /* 0053f6e9 JMP 0x53f6c3 */
}
__attribute__((noinline)) void fn_0053f6eb(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));  /* 0053f6eb FCOM float ptr [ESP + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f6ef FNSTSW AX */
    {   /* 0053f6f1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f6f4u; recomp_jump(c, 0x53f6fcu); return; }  /* 0053f6f4 JP 0x53f6fc */
    c->eip = 0x53f6f4u; recomp_jump(c, 0x53f6f6u); return;
}
__attribute__((noinline)) void fn_0053f6f6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f6f6 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0053f6f8 FLD float ptr [ESP + 0x4] */
    c->eip = 0x53f6f8u; recomp_jump(c, 0x53f6fcu); return;
}
__attribute__((noinline)) void fn_0053f6fc(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x17cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0053f705 FSTP float ptr [ECX + 0x17c] */
        wrf32((c->r[1] + 0x17cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f70b FADD float ptr [ECX + 0x180] */
        double v_ = (double)rdf32((c->r[1] + 0x180u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f711 FSTP float ptr [ECX + 0x180] */
        wrf32((c->r[1] + 0x180u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x17cu)));  /* 0053f717 FLD float ptr [ECX + 0x17c] */
    {   /* 0053f71d FCOMP float ptr [0xa094e0] */
        fcom(c, ST(c, 0), (double)rdf32(0xa094e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f723 FNSTSW AX */
    {   /* 0053f725 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f728u; recomp_jump(c, 0x53f736u); return; }  /* 0053f728 JNE 0x53f736 */
    c->eip = 0x53f728u; recomp_jump(c, 0x53f72au); return;
}
__attribute__((noinline)) void fn_0053f72a(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x17cu), (uint32_t)(0x3f490fdbu));  /* 0053f72a MOV dword ptr [ECX + 0x17c],0x3f490fdb */
    c->eip = 0x53f734u; recomp_jump(c, 0x53f753u); return;  /* 0053f734 JMP 0x53f753 */
}
__attribute__((noinline)) void fn_0053f736(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x17cu)));  /* 0053f736 FLD float ptr [ECX + 0x17c] */
    {   /* 0053f73c FCOMP float ptr [0xa202c8] */
        fcom(c, ST(c, 0), (double)rdf32(0xa202c8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f742 FNSTSW AX */
    {   /* 0053f744 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f747u; recomp_jump(c, 0x53f753u); return; }  /* 0053f747 JP 0x53f753 */
    c->eip = 0x53f747u; recomp_jump(c, 0x53f749u); return;
}
__attribute__((noinline)) void fn_0053f749(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x17cu), (uint32_t)(0xbf490fdbu));  /* 0053f749 MOV dword ptr [ECX + 0x17c],0xbf490fdb */
    c->eip = 0x53f749u; recomp_jump(c, 0x53f753u); return;
}
__attribute__((noinline)) void fn_0053f753(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x180u)));  /* 0053f753 FLD float ptr [ECX + 0x180] */
    {   /* 0053f759 FCOMP float ptr [0xa202c4] */
        fcom(c, ST(c, 0), (double)rdf32(0xa202c4u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f75f FNSTSW AX */
    {   /* 0053f761 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f764u; recomp_jump(c, 0x53f772u); return; }  /* 0053f764 JNE 0x53f772 */
    c->eip = 0x53f764u; recomp_jump(c, 0x53f766u); return;
}
__attribute__((noinline)) void fn_0053f766(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x180u), (uint32_t)(0x3ec90fdbu));  /* 0053f766 MOV dword ptr [ECX + 0x180],0x3ec90fdb */
    c->eip = 0x53f770u; recomp_jump(c, 0x53f78fu); return;  /* 0053f770 JMP 0x53f78f */
}
__attribute__((noinline)) void fn_0053f772(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x180u)));  /* 0053f772 FLD float ptr [ECX + 0x180] */
    {   /* 0053f778 FCOMP float ptr [0xa202c0] */
        fcom(c, ST(c, 0), (double)rdf32(0xa202c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f77e FNSTSW AX */
    {   /* 0053f780 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f783u; recomp_jump(c, 0x53f78fu); return; }  /* 0053f783 JP 0x53f78f */
    c->eip = 0x53f783u; recomp_jump(c, 0x53f785u); return;
}
__attribute__((noinline)) void fn_0053f785(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x180u), (uint32_t)(0xbec90fdbu));  /* 0053f785 MOV dword ptr [ECX + 0x180],0xbec90fdb */
    c->eip = 0x53f785u; recomp_jump(c, 0x53f78fu); return;
}
__attribute__((noinline)) void fn_0053f78f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x17cu));  /* 0053f78f MOV EAX,dword ptr [ECX + 0x17c] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0053f795 MOV EDX,dword ptr [ESP + 0x14] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0053f799 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x180u));  /* 0053f79b MOV EAX,dword ptr [ECX + 0x180] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0053f7a1 MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0053f7a5 MOV dword ptr [ECX],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0053f7a7 MOV AL,0x1 */
    {   /* 0053f7a9 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053f7ac RET 0x10 */
}
__attribute__((noinline)) void fn_0053f7b0(X86 *RECOMP_CTX c) {
    {   /* 0053f7b0 SUB ESP,0xe8 */
        uint32_t a_ = c->r[4], b_ = 0xe8u;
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
    {   /* 0053f7b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053f7b7 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1dau))) & 0xffu);  /* 0053f7b9 MOV AL,byte ptr [ESI + 0x1da] */
    {   /* 0053f7bf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053f7c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x53f7c2u; recomp_jump(c, 0x53f7ceu); return; }  /* 0053f7c2 JE 0x53f7ce */
    c->eip = 0x53f7c2u; recomp_jump(c, 0x53f7c4u); return;
}
__attribute__((noinline)) void fn_0053f7c4(X86 *RECOMP_CTX c) {
    c->r[6] = 0xad0b10u;  /* 0053f7c4 MOV ESI,0xad0b10 */
    c->eip = 0x53f7c9u; recomp_jump(c, 0x53fa95u); return;  /* 0053f7c9 JMP 0x53fa95 */
}
__attribute__((noinline)) void fn_0053f7ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x1b8u)));  /* 0053f7ce FLD float ptr [ESI + 0x1b8] */
    {   /* 0053f7d4 FSUB float ptr [ESI + 0x184] */
        double v_ = (double)rdf32((c->r[6] + 0x184u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x1bcu)));  /* 0053f7da FLD float ptr [ESI + 0x1bc] */
    {   /* 0053f7e0 FSUB float ptr [ESI + 0x188] */
        double v_ = (double)rdf32((c->r[6] + 0x188u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0053f7e6 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0x9f9200u));  /* 0053f7ea FCOM float ptr [0x9f9200] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f7f0 FNSTSW AX */
    {   /* 0053f7f2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f7f5u; recomp_jump(c, 0x53f7fdu); return; }  /* 0053f7f5 JNE 0x53f7fd */
    c->eip = 0x53f7f5u; recomp_jump(c, 0x53f7f7u); return;
}
__attribute__((noinline)) void fn_0053f7f7(X86 *RECOMP_CTX c) {
    {   /* 0053f7f7 FSUB float ptr [0x9ff034] */
        double v_ = (double)rdf32(0x9ff034u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x53f7f7u; recomp_jump(c, 0x53f7fdu); return;
}
__attribute__((noinline)) void fn_0053f7fd(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa202ccu));  /* 0053f7fd FCOM float ptr [0xa202cc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f803 FNSTSW AX */
    {   /* 0053f805 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f808u; recomp_jump(c, 0x53f810u); return; }  /* 0053f808 JP 0x53f810 */
    c->eip = 0x53f808u; recomp_jump(c, 0x53f80au); return;
}
__attribute__((noinline)) void fn_0053f80a(X86 *RECOMP_CTX c) {
    {   /* 0053f80a FADD float ptr [0x9ff034] */
        double v_ = (double)rdf32(0x9ff034u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x53f80au; recomp_jump(c, 0x53f810u); return;
}
__attribute__((noinline)) void fn_0053f810(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f810 FLD float ptr [ESP + 0x8] */
    {   /* 0053f814 FCOMP float ptr [0x9f9200] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f9200u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f81a FNSTSW AX */
    {   /* 0053f81c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f81fu; recomp_jump(c, 0x53f82fu); return; }  /* 0053f81f JNE 0x53f82f */
    c->eip = 0x53f81fu; recomp_jump(c, 0x53f821u); return;
}
__attribute__((noinline)) void fn_0053f821(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f821 FLD float ptr [ESP + 0x8] */
    {   /* 0053f825 FSUB float ptr [0x9ff034] */
        double v_ = (double)rdf32(0x9ff034u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0053f82b FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53f82bu; recomp_jump(c, 0x53f82fu); return;
}
__attribute__((noinline)) void fn_0053f82f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f82f FLD float ptr [ESP + 0x8] */
    {   /* 0053f833 FCOMP float ptr [0xa202cc] */
        fcom(c, ST(c, 0), (double)rdf32(0xa202ccu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f839 FNSTSW AX */
    {   /* 0053f83b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f83eu; recomp_jump(c, 0x53f84eu); return; }  /* 0053f83e JP 0x53f84e */
    c->eip = 0x53f83eu; recomp_jump(c, 0x53f840u); return;
}
__attribute__((noinline)) void fn_0053f840(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ff034u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0053f84a FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53f84au; recomp_jump(c, 0x53f84eu); return;
}
__attribute__((noinline)) void fn_0053f84e(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xf8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x1a4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f85b FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xf8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x1a8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f86c FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0053f870 FLD float ptr [ESP + 0x10] */
    fset(c, 0, -(ST(c, 0)));  /* 0053f874 FCHS */
    {   /* 0053f876 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));  /* 0053f87a FCOM float ptr [ESP + 0x10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f87e FNSTSW AX */
    {   /* 0053f880 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f883u; recomp_jump(c, 0x53f88du); return; }  /* 0053f883 JNE 0x53f88d */
    c->eip = 0x53f883u; recomp_jump(c, 0x53f885u); return;
}
__attribute__((noinline)) void fn_0053f885(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f885 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0053f887 FLD float ptr [ESP + 0x10] */
    c->eip = 0x53f88bu; recomp_jump(c, 0x53f89eu); return;  /* 0053f88b JMP 0x53f89e */
}
__attribute__((noinline)) void fn_0053f88d(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));  /* 0053f88d FCOM float ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f891 FNSTSW AX */
    {   /* 0053f893 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f896u; recomp_jump(c, 0x53f89eu); return; }  /* 0053f896 JP 0x53f89e */
    c->eip = 0x53f896u; recomp_jump(c, 0x53f898u); return;
}
__attribute__((noinline)) void fn_0053f898(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f898 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0053f89a FLD float ptr [ESP + 0xc] */
    c->eip = 0x53f89au; recomp_jump(c, 0x53f89eu); return;
}
__attribute__((noinline)) void fn_0053f89e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053f89e FLD float ptr [ESP + 0x14] */
    fset(c, 0, -(ST(c, 0)));  /* 0053f8a2 FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f8a4 FLD float ptr [ESP + 0x8] */
    {   /* 0053f8a8 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f8ac FNSTSW AX */
    {   /* 0053f8ae TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f8b1u; recomp_jump(c, 0x53f8bbu); return; }  /* 0053f8b1 JNE 0x53f8bb */
    c->eip = 0x53f8b1u; recomp_jump(c, 0x53f8b3u); return;
}
__attribute__((noinline)) void fn_0053f8b3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f8b3 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053f8b5 FLD float ptr [ESP + 0x14] */
    c->eip = 0x53f8b9u; recomp_jump(c, 0x53f8ceu); return;  /* 0053f8b9 JMP 0x53f8ce */
}
__attribute__((noinline)) void fn_0053f8bb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f8bb FLD float ptr [ESP + 0x8] */
    {   /* 0053f8bf FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f8c1 FNSTSW AX */
    {   /* 0053f8c3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x53f8c6u; recomp_jump(c, 0x53f8ceu); return; }  /* 0053f8c6 JNP 0x53f8ce */
    c->eip = 0x53f8c6u; recomp_jump(c, 0x53f8c8u); return;
}
__attribute__((noinline)) void fn_0053f8c8(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f8c8 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f8ca FLD float ptr [ESP + 0x8] */
    c->eip = 0x53f8cau; recomp_jump(c, 0x53f8ceu); return;
}
__attribute__((noinline)) void fn_0053f8ce(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 0053f8ce FXCH ST0,ST1 */
    {   /* 0053f8d0 FADD float ptr [ESI + 0x184] */
        double v_ = (double)rdf32((c->r[6] + 0x184u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f8d6 FSTP float ptr [ESI + 0x184] */
        wrf32((c->r[6] + 0x184u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053f8dc FADD float ptr [ESI + 0x188] */
        double v_ = (double)rdf32((c->r[6] + 0x188u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f8e2 FSTP float ptr [ESI + 0x188] */
        wrf32((c->r[6] + 0x188u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(0xadffe8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));  /* 0053f8f4 FST float ptr [ESP + 0x8] */
    {   /* 0053f8f8 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f8fe FNSTSW AX */
    {   /* 0053f900 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f903u; recomp_jump(c, 0x53f90du); return; }  /* 0053f903 JP 0x53f90d */
    c->eip = 0x53f903u; recomp_jump(c, 0x53f905u); return;
}
__attribute__((noinline)) void fn_0053f905(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0053f905 MOV dword ptr [ESP + 0x8],0x0 */
    c->eip = 0x53f905u; recomp_jump(c, 0x53f90du); return;
}
__attribute__((noinline)) void fn_0053f90d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0053f90d FLD float ptr [ESP + 0x8] */
    {   /* 0053f911 FCOMP double ptr [0xa20258] */
        fcom(c, ST(c, 0), rdf64(0xa20258u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f917 FNSTSW AX */
    {   /* 0053f919 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53f91cu; recomp_jump(c, 0x53f926u); return; }  /* 0053f91c JNE 0x53f926 */
    c->eip = 0x53f91cu; recomp_jump(c, 0x53f91eu); return;
}
__attribute__((noinline)) void fn_0053f91e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3fc90fdbu));  /* 0053f91e MOV dword ptr [ESP + 0x8],0x3fc90fdb */
    c->eip = 0x53f91eu; recomp_jump(c, 0x53f926u); return;
}
__attribute__((noinline)) void fn_0053f926(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0053f926 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0053f92a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0053f92b LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0053f92f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f930 CALL 0x53d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x53f935u);
        recomp_call(c, 0x53d580u);
    }
    c->eip = 0x53f930u; recomp_jump(c, 0x53f935u); return;
}
__attribute__((noinline)) void fn_0053f935(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9edbf8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f93f ADD ESP,0x8 */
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
    {   /* 0053f942 FADD float ptr [ESI + 0x17c] */
        double v_ = (double)rdf32((c->r[6] + 0x17cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f0cd8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f952 FMUL float ptr [0x9edbf8] */
        double v_ = (double)rdf32(0x9edbf8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0053f958 FADD float ptr [ESI + 0x17c] */
        double v_ = (double)rdf32((c->r[6] + 0x17cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f95e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x184u)));  /* 0053f962 FCOM float ptr [ESI + 0x184] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f968 FNSTSW AX */
    {   /* 0053f96a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f96du; recomp_jump(c, 0x53f977u); return; }  /* 0053f96d JP 0x53f977 */
    c->eip = 0x53f96du; recomp_jump(c, 0x53f96fu); return;
}
__attribute__((noinline)) void fn_0053f96f(X86 *RECOMP_CTX c) {
    {   /* 0053f96f FSTP float ptr [ESI + 0x184] */
        wrf32((c->r[6] + 0x184u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53f975u; recomp_jump(c, 0x53f994u); return;  /* 0053f975 JMP 0x53f994 */
}
__attribute__((noinline)) void fn_0053f977(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f977 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[6] + 0x184u)));  /* 0053f979 FLD float ptr [ESI + 0x184] */
    {   /* 0053f97f FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f983 FNSTSW AX */
    {   /* 0053f985 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f988u; recomp_jump(c, 0x53f994u); return; }  /* 0053f988 JP 0x53f994 */
    c->eip = 0x53f988u; recomp_jump(c, 0x53f98au); return;
}
__attribute__((noinline)) void fn_0053f98a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0053f98a MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x184u), (uint32_t)(c->r[2]));  /* 0053f98e MOV dword ptr [ESI + 0x184],EDX */
    c->eip = 0x53f98eu; recomp_jump(c, 0x53f994u); return;
}
__attribute__((noinline)) void fn_0053f994(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f99e FADD float ptr [ESI + 0x180] */
        double v_ = (double)rdf32((c->r[6] + 0x180u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053f9ae FADD float ptr [ESI + 0x180] */
        double v_ = (double)rdf32((c->r[6] + 0x180u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053f9b4 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x188u)));  /* 0053f9b8 FCOM float ptr [ESI + 0x188] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f9be FNSTSW AX */
    {   /* 0053f9c0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f9c3u; recomp_jump(c, 0x53f9cdu); return; }  /* 0053f9c3 JP 0x53f9cd */
    c->eip = 0x53f9c3u; recomp_jump(c, 0x53f9c5u); return;
}
__attribute__((noinline)) void fn_0053f9c5(X86 *RECOMP_CTX c) {
    {   /* 0053f9c5 FSTP float ptr [ESI + 0x188] */
        wrf32((c->r[6] + 0x188u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53f9cbu; recomp_jump(c, 0x53f9eau); return;  /* 0053f9cb JMP 0x53f9ea */
}
__attribute__((noinline)) void fn_0053f9cd(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053f9cd FSTP ST0 */
    fpush(c, (double)rdf32((c->r[6] + 0x188u)));  /* 0053f9cf FLD float ptr [ESI + 0x188] */
    {   /* 0053f9d5 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053f9d9 FNSTSW AX */
    {   /* 0053f9db TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53f9deu; recomp_jump(c, 0x53f9eau); return; }  /* 0053f9de JP 0x53f9ea */
    c->eip = 0x53f9deu; recomp_jump(c, 0x53f9e0u); return;
}
__attribute__((noinline)) void fn_0053f9e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0053f9e0 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x188u), (uint32_t)(c->r[0]));  /* 0053f9e4 MOV dword ptr [ESI + 0x188],EAX */
    c->eip = 0x53f9e4u; recomp_jump(c, 0x53f9eau); return;
}
__attribute__((noinline)) void fn_0053f9ea(X86 *RECOMP_CTX c) {
    {   /* 0053f9ea PUSH 0x3fc8e2cc */
        uint32_t v_ = 0x3fc8e2ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f9ef PUSH 0x3e0a86c3 */
        uint32_t v_ = 0x3e0a86c3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053f9f4 PUSH 0x3fc6b721 */
        uint32_t v_ = 0x3fc6b721u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0053f9f9 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0053f9fd CALL 0x718120 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa02u);
        recomp_call(c, 0x718120u);
    }
    c->eip = 0x53f9fdu; recomp_jump(c, 0x53fa02u); return;
}
__attribute__((noinline)) void fn_0053fa02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x188u));  /* 0053fa02 MOV ECX,dword ptr [ESI + 0x188] */
    c->r[2] = rd32((c->r[6] + 0x184u));  /* 0053fa08 MOV EDX,dword ptr [ESI + 0x184] */
    {   /* 0053fa0e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fa0f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fa11 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x6cu);  /* 0053fa12 LEA ECX,dword ptr [ESP + 0x6c] */
    {   /* 0053fa16 CALL 0x7183c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa1bu);
        recomp_call(c, 0x7183c0u);
    }
    c->eip = 0x53fa16u; recomp_jump(c, 0x53fa1bu); return;
}
__attribute__((noinline)) void fn_0053fa1b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0053fa1b LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0053fa1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xacu);  /* 0053fa20 LEA ECX,dword ptr [ESP + 0xac] */
    {   /* 0053fa27 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x68u);  /* 0053fa28 LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 0053fa2c CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa31u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53fa2cu; recomp_jump(c, 0x53fa31u); return;
}
__attribute__((noinline)) void fn_0053fa31(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xfcu));  /* 0053fa31 MOV EDI,dword ptr [ESP + 0xfc] */
    {   /* 0053fa38 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fa39 MOV ECX,ESI */
    {   /* 0053fa3b CALL 0x53efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa40u);
        recomp_call(c, 0x53efd0u);
    }
    c->eip = 0x53fa3bu; recomp_jump(c, 0x53fa40u); return;
}
__attribute__((noinline)) void fn_0053fa40(X86 *RECOMP_CTX c) {
    {   /* 0053fa40 ADD EDI,0x14c */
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
    {   /* 0053fa46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 0053fa47 LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 0053fa4b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd4u);  /* 0053fa4c LEA ECX,dword ptr [ESP + 0xd4] */
    {   /* 0053fa53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x14cu);  /* 0053fa54 LEA ECX,dword ptr [EAX + 0x14c] */
    {   /* 0053fa5a CALL 0x717280 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa5fu);
        recomp_call(c, 0x717280u);
    }
    c->eip = 0x53fa5au; recomp_jump(c, 0x53fa5fu); return;
}
__attribute__((noinline)) void fn_0053fa5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053fa5f MOV ECX,EAX */
    {   /* 0053fa61 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa66u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53fa61u; recomp_jump(c, 0x53fa66u); return;
}
__attribute__((noinline)) void fn_0053fa66(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xa8u);  /* 0053fa66 LEA EDX,dword ptr [ESP + 0xa8] */
    {   /* 0053fa6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x88u);  /* 0053fa6e LEA EAX,dword ptr [ESP + 0x88] */
    {   /* 0053fa75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd4u);  /* 0053fa76 LEA ECX,dword ptr [ESP + 0xd4] */
    {   /* 0053fa7d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 0053fa7e LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 0053fa82 CALL 0x717280 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa87u);
        recomp_call(c, 0x717280u);
    }
    c->eip = 0x53fa82u; recomp_jump(c, 0x53fa87u); return;
}
__attribute__((noinline)) void fn_0053fa87(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0053fa87 MOV ECX,EAX */
    {   /* 0053fa89 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fa8eu);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x53fa89u; recomp_jump(c, 0x53fa8eu); return;
}
__attribute__((noinline)) void fn_0053fa8e(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[4] + 0x84u);  /* 0053fa8e LEA ESI,dword ptr [ESP + 0x84] */
    c->eip = 0x53fa8eu; recomp_jump(c, 0x53fa95u); return;
}
__attribute__((noinline)) void fn_0053fa95(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xf4u));  /* 0053fa95 MOV EAX,dword ptr [ESP + 0xf4] */
    c->r[7] = c->r[0];  /* 0053fa9c MOV EDI,EAX */
    c->r[1] = 0x9u;  /* 0053fa9e MOV ECX,0x9 */
    rep_movsd(c);  /* 0053faa3 MOVSD.REP */
    {   /* 0053faa5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053faa6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053faa7 ADD ESP,0xe8 */
        uint32_t a_ = c->r[4], b_ = 0xe8u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0053faad RET 0xc */
}
__attribute__((noinline)) void fn_0053fab0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadff94u));  /* 0053fab0 FLD float ptr [0xadff94] */
    {   /* 0053fab6 SUB ESP,0xc */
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
    {   /* 0053fab9 FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0053fabf FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fac5 FNSTSW AX */
    {   /* 0053fac7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53facau; recomp_jump(c, 0x53fad4u); return; }  /* 0053faca JP 0x53fad4 */
    c->eip = 0x53facau; recomp_jump(c, 0x53faccu); return;
}
__attribute__((noinline)) void fn_0053facc(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053facc FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0053face FLD float ptr [0xa60f94] */
    c->eip = 0x53faceu; recomp_jump(c, 0x53fad4u); return;
}
__attribute__((noinline)) void fn_0053fad4(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), rdf64(0xa20258u));  /* 0053fad4 FCOM double ptr [0xa20258] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fada FNSTSW AX */
    {   /* 0053fadc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fadfu; recomp_jump(c, 0x53fae9u); return; }  /* 0053fadf JNE 0x53fae9 */
    c->eip = 0x53fadfu; recomp_jump(c, 0x53fae1u); return;
}
__attribute__((noinline)) void fn_0053fae1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0053fae1 FSTP ST0 */
    fpush(c, (double)rdf32(0xa20268u));  /* 0053fae3 FLD float ptr [0xa20268] */
    c->eip = 0x53fae3u; recomp_jump(c, 0x53fae9u); return;
}
__attribute__((noinline)) void fn_0053fae9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0053fae9 FLD float ptr [0x9f0cd8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0053faef FMUL ST1 */
    {   /* 0053faf1 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(0xae000cu);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32(c->r[4], fto_float(c, ST(c, 0)));  /* 0053fb01 FST float ptr [ESP] */
    {   /* 0053fb04 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fb0a FNSTSW AX */
    {   /* 0053fb0c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53fb0fu; recomp_jump(c, 0x53fb18u); return; }  /* 0053fb0f JP 0x53fb18 */
    c->eip = 0x53fb0fu; recomp_jump(c, 0x53fb11u); return;
}
__attribute__((noinline)) void fn_0053fb11(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x0u));  /* 0053fb11 MOV dword ptr [ESP],0x0 */
    c->eip = 0x53fb11u; recomp_jump(c, 0x53fb18u); return;
}
__attribute__((noinline)) void fn_0053fb18(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 0053fb18 FLD float ptr [ESP] */
    {   /* 0053fb1b FCOMP double ptr [0xa20258] */
        fcom(c, ST(c, 0), rdf64(0xa20258u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fb21 FNSTSW AX */
    {   /* 0053fb23 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fb26u; recomp_jump(c, 0x53fb2fu); return; }  /* 0053fb26 JNE 0x53fb2f */
    c->eip = 0x53fb26u; recomp_jump(c, 0x53fb28u); return;
}
__attribute__((noinline)) void fn_0053fb28(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3fc90fdbu));  /* 0053fb28 MOV dword ptr [ESP],0x3fc90fdb */
    c->eip = 0x53fb28u; recomp_jump(c, 0x53fb2fu); return;
}
__attribute__((noinline)) void fn_0053fb2f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f0cd8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0053fb38 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0053fb3c FLD float ptr [ESP + 0x10] */
    {   /* 0053fb40 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fb42 FNSTSW AX */
    {   /* 0053fb44 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fb47u; recomp_jump(c, 0x53fb4fu); return; }  /* 0053fb47 JNE 0x53fb4f */
    c->eip = 0x53fb47u; recomp_jump(c, 0x53fb49u); return;
}
__attribute__((noinline)) void fn_0053fb49(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0053fb49 FST float ptr [ESP + 0x10] */
    c->eip = 0x53fb4du; recomp_jump(c, 0x53fb66u); return;  /* 0053fb4d JMP 0x53fb66 */
}
__attribute__((noinline)) void fn_0053fb4f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0053fb4f FLD float ptr [ESP + 0x10] */
    {   /* 0053fb53 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fb57 FNSTSW AX */
    {   /* 0053fb59 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53fb5cu; recomp_jump(c, 0x53fb66u); return; }  /* 0053fb5c JP 0x53fb66 */
    c->eip = 0x53fb5cu; recomp_jump(c, 0x53fb5eu); return;
}
__attribute__((noinline)) void fn_0053fb5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0053fb5e MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0053fb62 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x53fb62u; recomp_jump(c, 0x53fb66u); return;
}
__attribute__((noinline)) void fn_0053fb66(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053fb66 FLD float ptr [ESP + 0x14] */
    {   /* 0053fb6a FCOMP float ptr [ESP] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[4]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fb6d FNSTSW AX */
    {   /* 0053fb6f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fb72u; recomp_jump(c, 0x53fb7du); return; }  /* 0053fb72 JNE 0x53fb7d */
    c->eip = 0x53fb72u; recomp_jump(c, 0x53fb74u); return;
}
__attribute__((noinline)) void fn_0053fb74(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 0053fb74 MOV EDX,dword ptr [ESP] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0053fb77 MOV dword ptr [ESP + 0x14],EDX */
    c->eip = 0x53fb7bu; recomp_jump(c, 0x53fb94u); return;  /* 0053fb7b JMP 0x53fb94 */
}
__attribute__((noinline)) void fn_0053fb7d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053fb7d FLD float ptr [ESP + 0x14] */
    {   /* 0053fb81 FCOMP float ptr [ESP + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fb85 FNSTSW AX */
    {   /* 0053fb87 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53fb8au; recomp_jump(c, 0x53fb94u); return; }  /* 0053fb8a JP 0x53fb94 */
    c->eip = 0x53fb8au; recomp_jump(c, 0x53fb8cu); return;
}
__attribute__((noinline)) void fn_0053fb8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0053fb8c MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0053fb90 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x53fb90u; recomp_jump(c, 0x53fb94u); return;
}
__attribute__((noinline)) void fn_0053fb94(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0053fb94 FLD float ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[1] + 0xa4u));  /* 0053fb98 MOV EDX,dword ptr [ECX + 0xa4] */
    {   /* 0053fb9e FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    {   /* 0053fba4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0xa4u);  /* 0053fba5 LEA ESI,dword ptr [ECX + 0xa4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fbab FNSTSW AX */
    {   /* 0053fbad TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fbb0u; recomp_jump(c, 0x53fbc9u); return; }  /* 0053fbb0 JNE 0x53fbc9 */
    c->eip = 0x53fbb0u; recomp_jump(c, 0x53fbb2u); return;
}
__attribute__((noinline)) void fn_0053fbb2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053fbb2 FLD float ptr [ESP + 0x14] */
    {   /* 0053fbb6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 0053fbb7 FDIV ST1 */
    c->r[1] = c->r[6];  /* 0053fbb9 MOV ECX,ESI */
    {   /* 0053fbbb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053fbbe PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0053fbc0 FSTP ST0 */
    {   /* 0053fbc2 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fbc5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fbc2u; recomp_jump(c, 0x53fbc5u); return;
}
__attribute__((noinline)) void fn_0053fbc5(X86 *RECOMP_CTX c) {
    {   /* 0053fbc5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x53fbc7u; recomp_jump(c, 0x53fbe0u); return;  /* 0053fbc7 JMP 0x53fbe0 */
}
__attribute__((noinline)) void fn_0053fbc9(X86 *RECOMP_CTX c) {
    {   /* 0053fbc9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0053fbcb FSTP ST0 */
    {   /* 0053fbcd PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fbcf MOV ECX,ESI */
    {   /* 0053fbd1 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fbd4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fbd1u; recomp_jump(c, 0x53fbd4u); return;
}
__attribute__((noinline)) void fn_0053fbd4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0053fbd4 FLD float ptr [ESP + 0x14] */
    {   /* 0053fbd8 FDIV float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0053fbdc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fbdd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x53fbddu; recomp_jump(c, 0x53fbe0u); return;
}
__attribute__((noinline)) void fn_0053fbe0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053fbe0 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0053fbe2 MOV ECX,ESI */
    {   /* 0053fbe4 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fbe6 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fbe9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fbe6u; recomp_jump(c, 0x53fbe9u); return;
}
__attribute__((noinline)) void fn_0053fbe9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0053fbe9 FLD float ptr [ESP + 0x18] */
    {   /* 0053fbed FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[6]);  /* 0053fbf3 MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fbf5 FNSTSW AX */
    {   /* 0053fbf7 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fbfau; recomp_jump(c, 0x53fc21u); return; }  /* 0053fbfa JNE 0x53fc21 */
    c->eip = 0x53fbfau; recomp_jump(c, 0x53fbfcu); return;
}
__attribute__((noinline)) void fn_0053fbfc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0053fbfc FLD float ptr [ESP + 0x18] */
    {   /* 0053fc00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc01 FDIV float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[1] = c->r[6];  /* 0053fc05 MOV ECX,ESI */
    {   /* 0053fc07 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053fc0a PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc0c CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fc0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fc0cu; recomp_jump(c, 0x53fc0fu); return;
}
__attribute__((noinline)) void fn_0053fc0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053fc0f MOV EAX,dword ptr [ESI] */
    {   /* 0053fc11 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fc13 MOV ECX,ESI */
    {   /* 0053fc15 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc17 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fc1au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fc17u; recomp_jump(c, 0x53fc1au); return;
}
__attribute__((noinline)) void fn_0053fc1a(X86 *RECOMP_CTX c) {
    {   /* 0053fc1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053fc1b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0053fc1e RET 0x8 */
}
__attribute__((noinline)) void fn_0053fc21(X86 *RECOMP_CTX c) {
    {   /* 0053fc21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc23 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fc25 MOV ECX,ESI */
    {   /* 0053fc27 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fc2au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fc27u; recomp_jump(c, 0x53fc2au); return;
}
__attribute__((noinline)) void fn_0053fc2a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0053fc2a FLD float ptr [ESP + 0x18] */
    {   /* 0053fc2e FDIV float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[0] = rd32(c->r[6]);  /* 0053fc32 MOV EAX,dword ptr [ESI] */
    {   /* 0053fc34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fc35 MOV ECX,ESI */
    {   /* 0053fc37 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053fc3a PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc3c CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fc3fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fc3cu; recomp_jump(c, 0x53fc3fu); return;
}
__attribute__((noinline)) void fn_0053fc3f(X86 *RECOMP_CTX c) {
    {   /* 0053fc3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053fc40 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0053fc43 RET 0x8 */
}
__attribute__((noinline)) void fn_0053fc50(X86 *RECOMP_CTX c) {
    {   /* 0053fc50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc51 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc52 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0053fc53 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 0053fc57 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x0u));  /* 0053fc59 MOV byte ptr [ESP + 0xb],0x0 */
    if (c->eflags_zf) { c->eip = 0x53fc5eu; recomp_jump(c, 0x53fdb8u); return; }  /* 0053fc5e JE 0x53fdb8 */
    c->eip = 0x53fc5eu; recomp_jump(c, 0x53fc64u); return;
}
__attribute__((noinline)) void fn_0053fc64(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0053fc64 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0053fc68 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53fc6au; recomp_jump(c, 0x53fdb8u); return; }  /* 0053fc6a JE 0x53fdb8 */
    c->eip = 0x53fc6au; recomp_jump(c, 0x53fc70u); return;
}
__attribute__((noinline)) void fn_0053fc70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0053fc70 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0053fc73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053fc75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fc76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x53fc77u; recomp_jump(c, 0x53fc9eu); return; }  /* 0053fc77 JE 0x53fc9e */
    c->eip = 0x53fc77u; recomp_jump(c, 0x53fc79u); return;
}
__attribute__((noinline)) void fn_0053fc79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0053fc79 MOV EAX,dword ptr [EBP + 0x4] */
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0053fc7c MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 0053fc7f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53fc81u; recomp_jump(c, 0x53fc97u); return; }  /* 0053fc81 JE 0x53fc97 */
    c->eip = 0x53fc81u; recomp_jump(c, 0x53fc83u); return;
}
__attribute__((noinline)) void fn_0053fc83(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053fc83 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0053fc85 MOV ECX,ESI */
    {   /* 0053fc87 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fc8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fc87u; recomp_jump(c, 0x53fc8au); return;
}
__attribute__((noinline)) void fn_0053fc8a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0053fc8a MOV EBX,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0053fc8c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0053fc8e MOV ECX,EDI */
    {   /* 0053fc90 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fc93u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fc90u; recomp_jump(c, 0x53fc93u); return;
}
__attribute__((noinline)) void fn_0053fc93(X86 *RECOMP_CTX c) {
    {   /* 0053fc93 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x53fc95u; recomp_jump(c, 0x53fca7u); return; }  /* 0053fc95 JNE 0x53fca7 */
    c->eip = 0x53fc95u; recomp_jump(c, 0x53fc97u); return;
}
__attribute__((noinline)) void fn_0053fc97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0053fc97 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0053fc9a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x53fc9cu; recomp_jump(c, 0x53fcafu); return; }  /* 0053fc9c JA 0x53fcaf */
    c->eip = 0x53fc9cu; recomp_jump(c, 0x53fc9eu); return;
}
__attribute__((noinline)) void fn_0053fc9e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053fc9e MOV EDX,dword ptr [ESI] */
    {   /* 0053fca0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fca2 MOV ECX,ESI */
    {   /* 0053fca4 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fca7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fca4u; recomp_jump(c, 0x53fca7u); return;
}
__attribute__((noinline)) void fn_0053fca7(X86 *RECOMP_CTX c) {
    {   /* 0053fca7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053fca8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053fca9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053fcaa XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053fcac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053fcad POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053fcae RET */
}
__attribute__((noinline)) void fn_0053fcaf(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0053fcaf MOV EDI,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0053fcb1 MOV ECX,ESI */
    {   /* 0053fcb3 CALL dword ptr [EDI + 0xc] */
        uint32_t t_ = rd32((c->r[7] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fcb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fcb3u; recomp_jump(c, 0x53fcb6u); return;
}
__attribute__((noinline)) void fn_0053fcb6(X86 *RECOMP_CTX c) {
    {   /* 0053fcb6 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0053fcba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fcbb MOV ECX,ESI */
    {   /* 0053fcbd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053fcc0 CALL dword ptr [EDI + 0x10] */
        uint32_t t_ = rd32((c->r[7] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fcc3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fcc0u; recomp_jump(c, 0x53fcc3u); return;
}
__attribute__((noinline)) void fn_0053fcc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0053fcc3 MOV EAX,dword ptr [EBP + 0x4] */
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0053fcc6 MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 0053fcc9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53fccbu; recomp_jump(c, 0x53fd6cu); return; }  /* 0053fccb JE 0x53fd6c */
    c->eip = 0x53fccbu; recomp_jump(c, 0x53fcd1u); return;
}
__attribute__((noinline)) void fn_0053fcd1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0053fcd1 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0053fcd3 MOV ECX,ESI */
    {   /* 0053fcd5 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fcd8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fcd5u; recomp_jump(c, 0x53fcd8u); return;
}
__attribute__((noinline)) void fn_0053fcd8(X86 *RECOMP_CTX c) {
    {   /* 0053fcd8 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[7]);  /* 0053fcdc MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0053fcde MOV ECX,EDI */
    {   /* 0053fce0 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fce3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fce0u; recomp_jump(c, 0x53fce3u); return;
}
__attribute__((noinline)) void fn_0053fce3(X86 *RECOMP_CTX c) {
    {   /* 0053fce3 FCOMP float ptr [ESP + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x20u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0053fce7 FNSTSW AX */
    {   /* 0053fce9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x53fcecu; recomp_jump(c, 0x53fd7fu); return; }  /* 0053fcec JP 0x53fd7f */
    c->eip = 0x53fcecu; recomp_jump(c, 0x53fcf2u); return;
}
__attribute__((noinline)) void fn_0053fcf2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0053fcf2 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32(c->r[6]);  /* 0053fcf6 MOV EDX,dword ptr [ESI] */
    {   /* 0053fcf8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fcf9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fcfb PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fd00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fd01 MOV ECX,ESI */
    {   /* 0053fd03 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd03u; recomp_jump(c, 0x53fd06u); return;
}
__attribute__((noinline)) void fn_0053fd06(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0053fd06 MOV CL,byte ptr [ESP + 0x13] */
    c->r[3] = rd32(c->r[6]);  /* 0053fd0a MOV EBX,dword ptr [ESI] */
    {   /* 0053fd0c OR CL,AL */
        uint32_t r_ = ((uint8_t)c->r[1] | (uint8_t)c->r[0]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[1]));  /* 0053fd0e MOV byte ptr [ESP + 0x13],CL */
    c->r[1] = c->r[6];  /* 0053fd12 MOV ECX,ESI */
    {   /* 0053fd14 CALL dword ptr [EBX + 0xc] */
        uint32_t t_ = rd32((c->r[3] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd14u; recomp_jump(c, 0x53fd17u); return;
}
__attribute__((noinline)) void fn_0053fd17(X86 *RECOMP_CTX c) {
    {   /* 0053fd17 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[7]);  /* 0053fd1b MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0053fd1d MOV ECX,EDI */
    {   /* 0053fd1f CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd1fu; recomp_jump(c, 0x53fd22u); return;
}
__attribute__((noinline)) void fn_0053fd22(X86 *RECOMP_CTX c) {
    {   /* 0053fd22 FSUBR float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0053fd26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fd27 MOV ECX,ESI */
    {   /* 0053fd29 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053fd2c CALL dword ptr [EBX + 0x10] */
        uint32_t t_ = rd32((c->r[3] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd2cu; recomp_jump(c, 0x53fd2fu); return;
}
__attribute__((noinline)) void fn_0053fd2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0053fd2f MOV ECX,dword ptr [EBP + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0053fd32 MOV EAX,dword ptr [ECX] */
    {   /* 0053fd34 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053fd36 CMP EAX,EBX */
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
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 0053fd38 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x53fd3bu; recomp_jump(c, 0x53fd42u); return; }  /* 0053fd3b JE 0x53fd42 */
    c->eip = 0x53fd3bu; recomp_jump(c, 0x53fd3du); return;
}
__attribute__((noinline)) void fn_0053fd3d(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0053fd3d MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x53fd40u; recomp_jump(c, 0x53fd45u); return;  /* 0053fd40 JMP 0x53fd45 */
}
__attribute__((noinline)) void fn_0053fd42(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0053fd42 MOV dword ptr [EBP + 0x8],EBX */
    c->eip = 0x53fd42u; recomp_jump(c, 0x53fd45u); return;
}
__attribute__((noinline)) void fn_0053fd45(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0053fd45 MOV EAX,dword ptr [EBP] */
    {   /* 0053fd48 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0053fd49 MOV ECX,EBP */
    {   /* 0053fd4b CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd4bu; recomp_jump(c, 0x53fd4eu); return;
}
__attribute__((noinline)) void fn_0053fd4e(X86 *RECOMP_CTX c) {
    {   /* 0053fd4e DEC dword ptr [EBP + 0xc] */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    c->r[2] = rd32(c->r[7]);  /* 0053fd51 MOV EDX,dword ptr [EDI] */
    {   /* 0053fd53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0053fd55 MOV ECX,EDI */
    {   /* 0053fd57 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x53fd59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd57u; recomp_jump(c, 0x53fd59u); return;
}
__attribute__((noinline)) void fn_0053fd59(X86 *RECOMP_CTX c) {
    {   /* 0053fd59 CMP dword ptr [EBP + 0xc],EBX */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x53fd5cu; recomp_jump(c, 0x53fd6cu); return; }  /* 0053fd5c JBE 0x53fd6c */
    c->eip = 0x53fd5cu; recomp_jump(c, 0x53fd5eu); return;
}
__attribute__((noinline)) void fn_0053fd5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0053fd5e MOV EAX,dword ptr [EBP + 0x4] */
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0053fd61 MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 0053fd64 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53fd66u; recomp_jump(c, 0x53fcd1u); return; }  /* 0053fd66 JNE 0x53fcd1 */
    c->eip = 0x53fd66u; recomp_jump(c, 0x53fd6cu); return;
}
__attribute__((noinline)) void fn_0053fd6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053fd6c MOV EAX,dword ptr [ESI] */
    {   /* 0053fd6e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fd70 MOV ECX,ESI */
    {   /* 0053fd72 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd72u; recomp_jump(c, 0x53fd75u); return;
}
__attribute__((noinline)) void fn_0053fd75(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0053fd75 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0053fd79 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053fd7a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053fd7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053fd7c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053fd7d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053fd7e RET */
}
__attribute__((noinline)) void fn_0053fd7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0053fd7f MOV ECX,dword ptr [ESP + 0x24] */
    c->r[3] = rd32(c->r[6]);  /* 0053fd83 MOV EBX,dword ptr [ESI] */
    {   /* 0053fd85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fd86 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fd88 MOV ECX,ESI */
    {   /* 0053fd8a CALL dword ptr [EBX + 0xc] */
        uint32_t t_ = rd32((c->r[3] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd8au; recomp_jump(c, 0x53fd8du); return;
}
__attribute__((noinline)) void fn_0053fd8d(X86 *RECOMP_CTX c) {
    {   /* 0053fd8d FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[7]);  /* 0053fd91 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0053fd93 MOV ECX,EDI */
    {   /* 0053fd95 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fd98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fd95u; recomp_jump(c, 0x53fd98u); return;
}
__attribute__((noinline)) void fn_0053fd98(X86 *RECOMP_CTX c) {
    {   /* 0053fd98 FDIVR float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0053fd9c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053fd9d MOV ECX,ESI */
    {   /* 0053fd9f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0053fda2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fda3 CALL dword ptr [EBX + 0x1c] */
        uint32_t t_ = rd32((c->r[3] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x53fda6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fda3u; recomp_jump(c, 0x53fda6u); return;
}
__attribute__((noinline)) void fn_0053fda6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0053fda6 MOV CL,byte ptr [ESP + 0x13] */
    {   /* 0053fdaa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053fdab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0053fdac OR CL,AL */
        uint32_t r_ = ((uint8_t)c->r[1] | (uint8_t)c->r[0]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053fdae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0x7u), (uint8_t)((uint8_t)c->r[1]));  /* 0053fdaf MOV byte ptr [ESP + 0x7],CL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 0053fdb3 MOV AL,CL */
    {   /* 0053fdb5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053fdb6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053fdb7 RET */
}
__attribute__((noinline)) void fn_0053fdb8(X86 *RECOMP_CTX c) {
    {   /* 0053fdb8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053fdb9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053fdbb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053fdbc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053fdbd RET */
}
__attribute__((noinline)) void fn_0053fdc0(X86 *RECOMP_CTX c) {
    {   /* 0053fdc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fdc2 PUSH 0x97f028 */
        uint32_t v_ = 0x97f028u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0053fdc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0053fdcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0053fdce MOV dword ptr FS:[0x0],ESP */
    {   /* 0053fdd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fdd6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053fdd7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0053fdd9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa202b4u));  /* 0053fddd MOV dword ptr [ESI],0xa202b4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0053fde3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0053fdeb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fdf0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x53fdebu; recomp_jump(c, 0x53fdf0u); return;
}
__attribute__((noinline)) void fn_0053fdf0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0053fdf0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa202a4u));  /* 0053fdf4 MOV dword ptr [ESI],0xa202a4 */
    {   /* 0053fdfa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0053fdfb MOV dword ptr FS:[0x0],ECX */
    {   /* 0053fe02 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0053fe05 RET */
}
__attribute__((noinline)) void fn_0053fe10(X86 *RECOMP_CTX c) {
    {   /* 0053fe10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053fe11 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0053fe13 MOV EAX,dword ptr [ESI] */
    {   /* 0053fe15 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x53fe18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fe15u; recomp_jump(c, 0x53fe18u); return;
}
__attribute__((noinline)) void fn_0053fe18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0053fe18 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0053fe1c MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0053fe1e MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0053fe22 MOV dword ptr [EAX + 0x8],EDX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0053fe25 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0053fe27 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0053fe2a MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0053fe2d MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0053fe30 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53fe32u; recomp_jump(c, 0x53fe40u); return; }  /* 0053fe32 JE 0x53fe40 */
    c->eip = 0x53fe32u; recomp_jump(c, 0x53fe34u); return;
}
__attribute__((noinline)) void fn_0053fe34(X86 *RECOMP_CTX c) {
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0053fe34 MOV dword ptr [EDX],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0053fe36 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 0053fe39 INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053fe3c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0053fe3d RET 0x8 */
}
__attribute__((noinline)) void fn_0053fe40(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0053fe40 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0053fe43 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 0053fe46 INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0053fe49 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0053fe4a RET 0x8 */
}
__attribute__((noinline)) void fn_0053fe50(X86 *RECOMP_CTX c) {
    {   /* 0053fe50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053fe51 MOV ESI,ECX */
    {   /* 0053fe53 CALL 0x53fdc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fe58u);
        recomp_call(c, 0x53fdc0u);
    }
    c->eip = 0x53fe53u; recomp_jump(c, 0x53fe58u); return;
}
__attribute__((noinline)) void fn_0053fe58(X86 *RECOMP_CTX c) {
    {   /* 0053fe58 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53fe5du; recomp_jump(c, 0x53fe68u); return; }  /* 0053fe5d JE 0x53fe68 */
    c->eip = 0x53fe5du; recomp_jump(c, 0x53fe5fu); return;
}
__attribute__((noinline)) void fn_0053fe5f(X86 *RECOMP_CTX c) {
    {   /* 0053fe5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fe60 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fe65u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x53fe60u; recomp_jump(c, 0x53fe65u); return;
}
__attribute__((noinline)) void fn_0053fe65(X86 *RECOMP_CTX c) {
    {   /* 0053fe65 ADD ESP,0x4 */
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
    c->eip = 0x53fe65u; recomp_jump(c, 0x53fe68u); return;
}
__attribute__((noinline)) void fn_0053fe68(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0053fe68 MOV EAX,ESI */
    {   /* 0053fe6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0053fe6b RET 0x4 */
}
__attribute__((noinline)) void fn_0053fe70(X86 *RECOMP_CTX c) {
    {   /* 0053fe70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fe72 PUSH 0x97f178 */
        uint32_t v_ = 0x97f178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0053fe77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0053fe7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0053fe7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0053fe85 SUB ESP,0x8 */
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
    {   /* 0053fe88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0053fe89 MOV ESI,ECX */
    {   /* 0053fe8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0053fe8c MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa202e4u));  /* 0053fe90 MOV dword ptr [ESI],0xa202e4 */
    {   /* 0053fe96 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fe98 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fe9a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053fe9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x13u));  /* 0053fe9e MOV dword ptr [ESP + 0x28],0x13 */
    {   /* 0053fea6 CALL dword ptr [0xa20398] */
        uint32_t t_ = rd32(0xa20398u);
        c->r[4] -= 4; wr32(c->r[4], 0x53feacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53fea6u; recomp_jump(c, 0x53feacu); return;
}
__attribute__((noinline)) void fn_0053feac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0053feac MOV EAX,dword ptr [ESI] */
    {   /* 0053feae PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053feb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053feb2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053feb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0053feb6 MOV ECX,ESI */
    {   /* 0053feb8 CALL dword ptr [EAX + 0xb8] */
        uint32_t t_ = rd32((c->r[0] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x53febeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x53feb8u; recomp_jump(c, 0x53febeu); return;
}
__attribute__((noinline)) void fn_0053febe(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x15cu);  /* 0053febe LEA ECX,dword ptr [ESI + 0x15c] */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x12u));  /* 0053fec4 MOV byte ptr [ESP + 0x18],0x12 */
    {   /* 0053fec9 CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53feceu);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53fec9u; recomp_jump(c, 0x53feceu); return;
}
__attribute__((noinline)) void fn_0053fece(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x148u);  /* 0053fece LEA ECX,dword ptr [ESI + 0x148] */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x11u));  /* 0053fed4 MOV byte ptr [ESP + 0x18],0x11 */
    {   /* 0053fed9 CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fedeu);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53fed9u; recomp_jump(c, 0x53fedeu); return;
}
__attribute__((noinline)) void fn_0053fede(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x138u);  /* 0053fede LEA EDI,dword ptr [ESI + 0x138] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0053fee4 MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa202b4u));  /* 0053fee8 MOV dword ptr [EDI],0xa202b4 */
    c->r[1] = c->r[7];  /* 0053feee MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x14u));  /* 0053fef0 MOV byte ptr [ESP + 0x18],0x14 */
    {   /* 0053fef5 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fefau);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x53fef5u; recomp_jump(c, 0x53fefau); return;
}
__attribute__((noinline)) void fn_0053fefa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x124u);  /* 0053fefa LEA ECX,dword ptr [ESI + 0x124] */
    wr32(c->r[7], (uint32_t)(0xa202a4u));  /* 0053ff00 MOV dword ptr [EDI],0xa202a4 */
    wr8((c->r[4] + 0x18u), (uint8_t)(0xfu));  /* 0053ff06 MOV byte ptr [ESP + 0x18],0xf */
    {   /* 0053ff0b CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ff10u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53ff0bu; recomp_jump(c, 0x53ff10u); return;
}
__attribute__((noinline)) void fn_0053ff10(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x114u);  /* 0053ff10 LEA EDI,dword ptr [ESI + 0x114] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0053ff16 MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa202b4u));  /* 0053ff1a MOV dword ptr [EDI],0xa202b4 */
    c->r[1] = c->r[7];  /* 0053ff20 MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x15u));  /* 0053ff22 MOV byte ptr [ESP + 0x18],0x15 */
    {   /* 0053ff27 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ff2cu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x53ff27u; recomp_jump(c, 0x53ff2cu); return;
}
__attribute__((noinline)) void fn_0053ff2c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x100u);  /* 0053ff2c LEA ECX,dword ptr [ESI + 0x100] */
    wr32(c->r[7], (uint32_t)(0xa202a4u));  /* 0053ff32 MOV dword ptr [EDI],0xa202a4 */
    wr8((c->r[4] + 0x18u), (uint8_t)(0xdu));  /* 0053ff38 MOV byte ptr [ESP + 0x18],0xd */
    {   /* 0053ff3d CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ff42u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53ff3du; recomp_jump(c, 0x53ff42u); return;
}
__attribute__((noinline)) void fn_0053ff42(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xecu);  /* 0053ff42 LEA ECX,dword ptr [ESI + 0xec] */
    wr8((c->r[4] + 0x18u), (uint8_t)(0xcu));  /* 0053ff48 MOV byte ptr [ESP + 0x18],0xc */
    {   /* 0053ff4d CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ff52u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53ff4du; recomp_jump(c, 0x53ff52u); return;
}
__attribute__((noinline)) void fn_0053ff52(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0xdcu);  /* 0053ff52 LEA EDI,dword ptr [ESI + 0xdc] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0053ff58 MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa202b4u));  /* 0053ff5c MOV dword ptr [EDI],0xa202b4 */
    c->r[1] = c->r[7];  /* 0053ff62 MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x16u));  /* 0053ff64 MOV byte ptr [ESP + 0x18],0x16 */
    {   /* 0053ff69 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ff6eu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x53ff69u; recomp_jump(c, 0x53ff6eu); return;
}
__attribute__((noinline)) void fn_0053ff6e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xc8u);  /* 0053ff6e LEA ECX,dword ptr [ESI + 0xc8] */
    wr32(c->r[7], (uint32_t)(0xa202a4u));  /* 0053ff74 MOV dword ptr [EDI],0xa202a4 */
    wr8((c->r[4] + 0x18u), (uint8_t)(0xau));  /* 0053ff7a MOV byte ptr [ESP + 0x18],0xa */
    {   /* 0053ff7f CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ff84u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53ff7fu; recomp_jump(c, 0x53ff84u); return;
}
__attribute__((noinline)) void fn_0053ff84(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0xb8u);  /* 0053ff84 LEA EDI,dword ptr [ESI + 0xb8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0053ff8a MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa202b4u));  /* 0053ff8e MOV dword ptr [EDI],0xa202b4 */
    c->r[1] = c->r[7];  /* 0053ff94 MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x17u));  /* 0053ff96 MOV byte ptr [ESP + 0x18],0x17 */
    {   /* 0053ff9b CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ffa0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x53ff9bu; recomp_jump(c, 0x53ffa0u); return;
}
__attribute__((noinline)) void fn_0053ffa0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xa4u);  /* 0053ffa0 LEA ECX,dword ptr [ESI + 0xa4] */
    wr32(c->r[7], (uint32_t)(0xa202a4u));  /* 0053ffa6 MOV dword ptr [EDI],0xa202a4 */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x8u));  /* 0053ffac MOV byte ptr [ESP + 0x18],0x8 */
    {   /* 0053ffb1 CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ffb6u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53ffb1u; recomp_jump(c, 0x53ffb6u); return;
}
__attribute__((noinline)) void fn_0053ffb6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x90u);  /* 0053ffb6 LEA ECX,dword ptr [ESI + 0x90] */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x7u));  /* 0053ffbc MOV byte ptr [ESP + 0x18],0x7 */
    {   /* 0053ffc1 CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ffc6u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53ffc1u; recomp_jump(c, 0x53ffc6u); return;
}
__attribute__((noinline)) void fn_0053ffc6(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x80u);  /* 0053ffc6 LEA EDI,dword ptr [ESI + 0x80] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0053ffcc MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa202b4u));  /* 0053ffd0 MOV dword ptr [EDI],0xa202b4 */
    c->r[1] = c->r[7];  /* 0053ffd6 MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x18u));  /* 0053ffd8 MOV byte ptr [ESP + 0x18],0x18 */
    {   /* 0053ffdd CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x53ffe2u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x53ffddu; recomp_jump(c, 0x53ffe2u); return;
}
__attribute__((noinline)) void fn_0053ffe2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x6cu);  /* 0053ffe2 LEA ECX,dword ptr [ESI + 0x6c] */
    wr32(c->r[7], (uint32_t)(0xa202a4u));  /* 0053ffe5 MOV dword ptr [EDI],0xa202a4 */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x5u));  /* 0053ffeb MOV byte ptr [ESP + 0x18],0x5 */
    {   /* 0053fff0 CALL 0x542da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x53fff5u);
        recomp_call(c, 0x542da0u);
    }
    c->eip = 0x53fff0u; recomp_jump(c, 0x53fff5u); return;
}
__attribute__((noinline)) void fn_0053fff5(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x5cu);  /* 0053fff5 LEA EDI,dword ptr [ESI + 0x5c] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0053fff8 MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa202b4u));  /* 0053fffc MOV dword ptr [EDI],0xa202b4 */
    c->r[1] = c->r[7];  /* 00540002 MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x19u));  /* 00540004 MOV byte ptr [ESP + 0x18],0x19 */
    {   /* 00540009 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x54000eu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x540009u; recomp_jump(c, 0x54000eu); return;
}
bool unit_0053e74d(X86* c, uint32_t va) {
    switch (va) {
    case 0x53e74d: fn_0053e74d(c); return true;
    case 0x53e758: fn_0053e758(c); return true;
    case 0x53e75a: fn_0053e75a(c); return true;
    case 0x53e75c: fn_0053e75c(c); return true;
    case 0x53e76e: fn_0053e76e(c); return true;
    case 0x53e77c: fn_0053e77c(c); return true;
    case 0x53e784: fn_0053e784(c); return true;
    case 0x53e799: fn_0053e799(c); return true;
    case 0x53e7b3: fn_0053e7b3(c); return true;
    case 0x53e7c4: fn_0053e7c4(c); return true;
    case 0x53e7e2: fn_0053e7e2(c); return true;
    case 0x53e7e7: fn_0053e7e7(c); return true;
    case 0x53e7fa: fn_0053e7fa(c); return true;
    case 0x53e806: fn_0053e806(c); return true;
    case 0x53e817: fn_0053e817(c); return true;
    case 0x53e835: fn_0053e835(c); return true;
    case 0x53e84d: fn_0053e84d(c); return true;
    case 0x53e860: fn_0053e860(c); return true;
    case 0x53e86f: fn_0053e86f(c); return true;
    case 0x53e874: fn_0053e874(c); return true;
    case 0x53e885: fn_0053e885(c); return true;
    case 0x53e8b1: fn_0053e8b1(c); return true;
    case 0x53e8c9: fn_0053e8c9(c); return true;
    case 0x53e8ce: fn_0053e8ce(c); return true;
    case 0x53e8e1: fn_0053e8e1(c); return true;
    case 0x53e8ed: fn_0053e8ed(c); return true;
    case 0x53e8fe: fn_0053e8fe(c); return true;
    case 0x53e92a: fn_0053e92a(c); return true;
    case 0x53e942: fn_0053e942(c); return true;
    case 0x53e955: fn_0053e955(c); return true;
    case 0x53e964: fn_0053e964(c); return true;
    case 0x53e969: fn_0053e969(c); return true;
    case 0x53e97a: fn_0053e97a(c); return true;
    case 0x53e99e: fn_0053e99e(c); return true;
    case 0x53e9b1: fn_0053e9b1(c); return true;
    case 0x53e9bb: fn_0053e9bb(c); return true;
    case 0x53e9c0: fn_0053e9c0(c); return true;
    case 0x53e9d1: fn_0053e9d1(c); return true;
    case 0x53e9ef: fn_0053e9ef(c); return true;
    case 0x53ea02: fn_0053ea02(c); return true;
    case 0x53ea11: fn_0053ea11(c); return true;
    case 0x53ea16: fn_0053ea16(c); return true;
    case 0x53ea27: fn_0053ea27(c); return true;
    case 0x53ea53: fn_0053ea53(c); return true;
    case 0x53ea6b: fn_0053ea6b(c); return true;
    case 0x53ea70: fn_0053ea70(c); return true;
    case 0x53ea83: fn_0053ea83(c); return true;
    case 0x53ea8f: fn_0053ea8f(c); return true;
    case 0x53eaa0: fn_0053eaa0(c); return true;
    case 0x53eacc: fn_0053eacc(c); return true;
    case 0x53eae4: fn_0053eae4(c); return true;
    case 0x53eaf7: fn_0053eaf7(c); return true;
    case 0x53eb06: fn_0053eb06(c); return true;
    case 0x53eb08: fn_0053eb08(c); return true;
    case 0x53eb19: fn_0053eb19(c); return true;
    case 0x53eb45: fn_0053eb45(c); return true;
    case 0x53eb5d: fn_0053eb5d(c); return true;
    case 0x53eb5f: fn_0053eb5f(c); return true;
    case 0x53eb72: fn_0053eb72(c); return true;
    case 0x53eb79: fn_0053eb79(c); return true;
    case 0x53eb7c: fn_0053eb7c(c); return true;
    case 0x53eb81: fn_0053eb81(c); return true;
    case 0x53eb8e: fn_0053eb8e(c); return true;
    case 0x53eb92: fn_0053eb92(c); return true;
    case 0x53eb9c: fn_0053eb9c(c); return true;
    case 0x53ebb0: fn_0053ebb0(c); return true;
    case 0x53ebba: fn_0053ebba(c); return true;
    case 0x53ebc0: fn_0053ebc0(c); return true;
    case 0x53ebd0: fn_0053ebd0(c); return true;
    case 0x53ebe0: fn_0053ebe0(c); return true;
    case 0x53ebf6: fn_0053ebf6(c); return true;
    case 0x53ec03: fn_0053ec03(c); return true;
    case 0x53ec20: fn_0053ec20(c); return true;
    case 0x53ec56: fn_0053ec56(c); return true;
    case 0x53ec66: fn_0053ec66(c); return true;
    case 0x53ec8d: fn_0053ec8d(c); return true;
    case 0x53ec94: fn_0053ec94(c); return true;
    case 0x53ec9b: fn_0053ec9b(c); return true;
    case 0x53eccc: fn_0053eccc(c); return true;
    case 0x53ece5: fn_0053ece5(c); return true;
    case 0x53ed80: fn_0053ed80(c); return true;
    case 0x53ed87: fn_0053ed87(c); return true;
    case 0x53ed8e: fn_0053ed8e(c); return true;
    case 0x53ed95: fn_0053ed95(c); return true;
    case 0x53ed9c: fn_0053ed9c(c); return true;
    case 0x53eda3: fn_0053eda3(c); return true;
    case 0x53edb4: fn_0053edb4(c); return true;
    case 0x53edc3: fn_0053edc3(c); return true;
    case 0x53edde: fn_0053edde(c); return true;
    case 0x53ede5: fn_0053ede5(c); return true;
    case 0x53ee17: fn_0053ee17(c); return true;
    case 0x53ee35: fn_0053ee35(c); return true;
    case 0x53ee4f: fn_0053ee4f(c); return true;
    case 0x53ee6a: fn_0053ee6a(c); return true;
    case 0x53ee72: fn_0053ee72(c); return true;
    case 0x53ee7f: fn_0053ee7f(c); return true;
    case 0x53ee87: fn_0053ee87(c); return true;
    case 0x53eebd: fn_0053eebd(c); return true;
    case 0x53eece: fn_0053eece(c); return true;
    case 0x53eede: fn_0053eede(c); return true;
    case 0x53eee4: fn_0053eee4(c); return true;
    case 0x53ef02: fn_0053ef02(c); return true;
    case 0x53ef45: fn_0053ef45(c); return true;
    case 0x53ef60: fn_0053ef60(c); return true;
    case 0x53ef76: fn_0053ef76(c); return true;
    case 0x53ef7e: fn_0053ef7e(c); return true;
    case 0x53ef8f: fn_0053ef8f(c); return true;
    case 0x53efa0: fn_0053efa0(c); return true;
    case 0x53efaf: fn_0053efaf(c); return true;
    case 0x53efb9: fn_0053efb9(c); return true;
    case 0x53efbf: fn_0053efbf(c); return true;
    case 0x53efd0: fn_0053efd0(c); return true;
    case 0x53efd9: fn_0053efd9(c); return true;
    case 0x53efe0: fn_0053efe0(c); return true;
    case 0x53efee: fn_0053efee(c); return true;
    case 0x53eff5: fn_0053eff5(c); return true;
    case 0x53efff: fn_0053efff(c); return true;
    case 0x53f010: fn_0053f010(c); return true;
    case 0x53f034: fn_0053f034(c); return true;
    case 0x53f042: fn_0053f042(c); return true;
    case 0x53f051: fn_0053f051(c); return true;
    case 0x53f05b: fn_0053f05b(c); return true;
    case 0x53f062: fn_0053f062(c); return true;
    case 0x53f06c: fn_0053f06c(c); return true;
    case 0x53f071: fn_0053f071(c); return true;
    case 0x53f07a: fn_0053f07a(c); return true;
    case 0x53f08d: fn_0053f08d(c); return true;
    case 0x53f09c: fn_0053f09c(c); return true;
    case 0x53f0b1: fn_0053f0b1(c); return true;
    case 0x53f0c6: fn_0053f0c6(c); return true;
    case 0x53f0ce: fn_0053f0ce(c); return true;
    case 0x53f0d8: fn_0053f0d8(c); return true;
    case 0x53f0df: fn_0053f0df(c); return true;
    case 0x53f0eb: fn_0053f0eb(c); return true;
    case 0x53f0fa: fn_0053f0fa(c); return true;
    case 0x53f10f: fn_0053f10f(c); return true;
    case 0x53f124: fn_0053f124(c); return true;
    case 0x53f12c: fn_0053f12c(c); return true;
    case 0x53f13b: fn_0053f13b(c); return true;
    case 0x53f14b: fn_0053f14b(c); return true;
    case 0x53f156: fn_0053f156(c); return true;
    case 0x53f165: fn_0053f165(c); return true;
    case 0x53f17a: fn_0053f17a(c); return true;
    case 0x53f17f: fn_0053f17f(c); return true;
    case 0x53f18e: fn_0053f18e(c); return true;
    case 0x53f1a6: fn_0053f1a6(c); return true;
    case 0x53f1ad: fn_0053f1ad(c); return true;
    case 0x53f1b5: fn_0053f1b5(c); return true;
    case 0x53f1c4: fn_0053f1c4(c); return true;
    case 0x53f1c7: fn_0053f1c7(c); return true;
    case 0x53f1cd: fn_0053f1cd(c); return true;
    case 0x53f1ce: fn_0053f1ce(c); return true;
    case 0x53f220: fn_0053f220(c); return true;
    case 0x53f230: fn_0053f230(c); return true;
    case 0x53f236: fn_0053f236(c); return true;
    case 0x53f239: fn_0053f239(c); return true;
    case 0x53f240: fn_0053f240(c); return true;
    case 0x53f24f: fn_0053f24f(c); return true;
    case 0x53f257: fn_0053f257(c); return true;
    case 0x53f25d: fn_0053f25d(c); return true;
    case 0x53f262: fn_0053f262(c); return true;
    case 0x53f26c: fn_0053f26c(c); return true;
    case 0x53f270: fn_0053f270(c); return true;
    case 0x53f276: fn_0053f276(c); return true;
    case 0x53f282: fn_0053f282(c); return true;
    case 0x53f287: fn_0053f287(c); return true;
    case 0x53f28a: fn_0053f28a(c); return true;
    case 0x53f292: fn_0053f292(c); return true;
    case 0x53f29a: fn_0053f29a(c); return true;
    case 0x53f2a4: fn_0053f2a4(c); return true;
    case 0x53f2aa: fn_0053f2aa(c); return true;
    case 0x53f2b2: fn_0053f2b2(c); return true;
    case 0x53f2bf: fn_0053f2bf(c); return true;
    case 0x53f2c5: fn_0053f2c5(c); return true;
    case 0x53f2cb: fn_0053f2cb(c); return true;
    case 0x53f2d7: fn_0053f2d7(c); return true;
    case 0x53f2dc: fn_0053f2dc(c); return true;
    case 0x53f2df: fn_0053f2df(c); return true;
    case 0x53f2e7: fn_0053f2e7(c); return true;
    case 0x53f2f2: fn_0053f2f2(c); return true;
    case 0x53f2ff: fn_0053f2ff(c); return true;
    case 0x53f305: fn_0053f305(c); return true;
    case 0x53f30d: fn_0053f30d(c); return true;
    case 0x53f31a: fn_0053f31a(c); return true;
    case 0x53f320: fn_0053f320(c); return true;
    case 0x53f326: fn_0053f326(c); return true;
    case 0x53f332: fn_0053f332(c); return true;
    case 0x53f337: fn_0053f337(c); return true;
    case 0x53f33a: fn_0053f33a(c); return true;
    case 0x53f342: fn_0053f342(c); return true;
    case 0x53f34d: fn_0053f34d(c); return true;
    case 0x53f35a: fn_0053f35a(c); return true;
    case 0x53f360: fn_0053f360(c); return true;
    case 0x53f36f: fn_0053f36f(c); return true;
    case 0x53f374: fn_0053f374(c); return true;
    case 0x53f37e: fn_0053f37e(c); return true;
    case 0x53f381: fn_0053f381(c); return true;
    case 0x53f387: fn_0053f387(c); return true;
    case 0x53f393: fn_0053f393(c); return true;
    case 0x53f398: fn_0053f398(c); return true;
    case 0x53f39b: fn_0053f39b(c); return true;
    case 0x53f3a3: fn_0053f3a3(c); return true;
    case 0x53f3ab: fn_0053f3ab(c); return true;
    case 0x53f3b5: fn_0053f3b5(c); return true;
    case 0x53f3bb: fn_0053f3bb(c); return true;
    case 0x53f3c3: fn_0053f3c3(c); return true;
    case 0x53f3d0: fn_0053f3d0(c); return true;
    case 0x53f3d6: fn_0053f3d6(c); return true;
    case 0x53f3dc: fn_0053f3dc(c); return true;
    case 0x53f3e8: fn_0053f3e8(c); return true;
    case 0x53f3ed: fn_0053f3ed(c); return true;
    case 0x53f3f0: fn_0053f3f0(c); return true;
    case 0x53f3f8: fn_0053f3f8(c); return true;
    case 0x53f403: fn_0053f403(c); return true;
    case 0x53f410: fn_0053f410(c); return true;
    case 0x53f416: fn_0053f416(c); return true;
    case 0x53f41e: fn_0053f41e(c); return true;
    case 0x53f42b: fn_0053f42b(c); return true;
    case 0x53f431: fn_0053f431(c); return true;
    case 0x53f437: fn_0053f437(c); return true;
    case 0x53f443: fn_0053f443(c); return true;
    case 0x53f448: fn_0053f448(c); return true;
    case 0x53f44b: fn_0053f44b(c); return true;
    case 0x53f453: fn_0053f453(c); return true;
    case 0x53f45e: fn_0053f45e(c); return true;
    case 0x53f46b: fn_0053f46b(c); return true;
    case 0x53f471: fn_0053f471(c); return true;
    case 0x53f479: fn_0053f479(c); return true;
    case 0x53f486: fn_0053f486(c); return true;
    case 0x53f490: fn_0053f490(c); return true;
    case 0x53f496: fn_0053f496(c); return true;
    case 0x53f4a2: fn_0053f4a2(c); return true;
    case 0x53f4a7: fn_0053f4a7(c); return true;
    case 0x53f4aa: fn_0053f4aa(c); return true;
    case 0x53f4b2: fn_0053f4b2(c); return true;
    case 0x53f4bd: fn_0053f4bd(c); return true;
    case 0x53f4ca: fn_0053f4ca(c); return true;
    case 0x53f4d0: fn_0053f4d0(c); return true;
    case 0x53f4d9: fn_0053f4d9(c); return true;
    case 0x53f4de: fn_0053f4de(c); return true;
    case 0x53f4e1: fn_0053f4e1(c); return true;
    case 0x53f4e6: fn_0053f4e6(c); return true;
    case 0x53f4f4: fn_0053f4f4(c); return true;
    case 0x53f4ff: fn_0053f4ff(c); return true;
    case 0x53f510: fn_0053f510(c); return true;
    case 0x53f519: fn_0053f519(c); return true;
    case 0x53f520: fn_0053f520(c); return true;
    case 0x53f52b: fn_0053f52b(c); return true;
    case 0x53f539: fn_0053f539(c); return true;
    case 0x53f547: fn_0053f547(c); return true;
    case 0x53f555: fn_0053f555(c); return true;
    case 0x53f570: fn_0053f570(c); return true;
    case 0x53f588: fn_0053f588(c); return true;
    case 0x53f59d: fn_0053f59d(c); return true;
    case 0x53f5b2: fn_0053f5b2(c); return true;
    case 0x53f5c0: fn_0053f5c0(c); return true;
    case 0x53f5c4: fn_0053f5c4(c); return true;
    case 0x53f5d8: fn_0053f5d8(c); return true;
    case 0x53f5eb: fn_0053f5eb(c); return true;
    case 0x53f5fe: fn_0053f5fe(c); return true;
    case 0x53f611: fn_0053f611(c); return true;
    case 0x53f61b: fn_0053f61b(c); return true;
    case 0x53f650: fn_0053f650(c); return true;
    case 0x53f65d: fn_0053f65d(c); return true;
    case 0x53f679: fn_0053f679(c); return true;
    case 0x53f6ba: fn_0053f6ba(c); return true;
    case 0x53f6c1: fn_0053f6c1(c); return true;
    case 0x53f6c3: fn_0053f6c3(c); return true;
    case 0x53f6d2: fn_0053f6d2(c); return true;
    case 0x53f6da: fn_0053f6da(c); return true;
    case 0x53f6e6: fn_0053f6e6(c); return true;
    case 0x53f6eb: fn_0053f6eb(c); return true;
    case 0x53f6f6: fn_0053f6f6(c); return true;
    case 0x53f6fc: fn_0053f6fc(c); return true;
    case 0x53f72a: fn_0053f72a(c); return true;
    case 0x53f736: fn_0053f736(c); return true;
    case 0x53f749: fn_0053f749(c); return true;
    case 0x53f753: fn_0053f753(c); return true;
    case 0x53f766: fn_0053f766(c); return true;
    case 0x53f772: fn_0053f772(c); return true;
    case 0x53f785: fn_0053f785(c); return true;
    case 0x53f78f: fn_0053f78f(c); return true;
    case 0x53f7b0: fn_0053f7b0(c); return true;
    case 0x53f7c4: fn_0053f7c4(c); return true;
    case 0x53f7ce: fn_0053f7ce(c); return true;
    case 0x53f7f7: fn_0053f7f7(c); return true;
    case 0x53f7fd: fn_0053f7fd(c); return true;
    case 0x53f80a: fn_0053f80a(c); return true;
    case 0x53f810: fn_0053f810(c); return true;
    case 0x53f821: fn_0053f821(c); return true;
    case 0x53f82f: fn_0053f82f(c); return true;
    case 0x53f840: fn_0053f840(c); return true;
    case 0x53f84e: fn_0053f84e(c); return true;
    case 0x53f885: fn_0053f885(c); return true;
    case 0x53f88d: fn_0053f88d(c); return true;
    case 0x53f898: fn_0053f898(c); return true;
    case 0x53f89e: fn_0053f89e(c); return true;
    case 0x53f8b3: fn_0053f8b3(c); return true;
    case 0x53f8bb: fn_0053f8bb(c); return true;
    case 0x53f8c8: fn_0053f8c8(c); return true;
    case 0x53f8ce: fn_0053f8ce(c); return true;
    case 0x53f905: fn_0053f905(c); return true;
    case 0x53f90d: fn_0053f90d(c); return true;
    case 0x53f91e: fn_0053f91e(c); return true;
    case 0x53f926: fn_0053f926(c); return true;
    case 0x53f935: fn_0053f935(c); return true;
    case 0x53f96f: fn_0053f96f(c); return true;
    case 0x53f977: fn_0053f977(c); return true;
    case 0x53f98a: fn_0053f98a(c); return true;
    case 0x53f994: fn_0053f994(c); return true;
    case 0x53f9c5: fn_0053f9c5(c); return true;
    case 0x53f9cd: fn_0053f9cd(c); return true;
    case 0x53f9e0: fn_0053f9e0(c); return true;
    case 0x53f9ea: fn_0053f9ea(c); return true;
    case 0x53fa02: fn_0053fa02(c); return true;
    case 0x53fa1b: fn_0053fa1b(c); return true;
    case 0x53fa31: fn_0053fa31(c); return true;
    case 0x53fa40: fn_0053fa40(c); return true;
    case 0x53fa5f: fn_0053fa5f(c); return true;
    case 0x53fa66: fn_0053fa66(c); return true;
    case 0x53fa87: fn_0053fa87(c); return true;
    case 0x53fa8e: fn_0053fa8e(c); return true;
    case 0x53fa95: fn_0053fa95(c); return true;
    case 0x53fab0: fn_0053fab0(c); return true;
    case 0x53facc: fn_0053facc(c); return true;
    case 0x53fad4: fn_0053fad4(c); return true;
    case 0x53fae1: fn_0053fae1(c); return true;
    case 0x53fae9: fn_0053fae9(c); return true;
    case 0x53fb11: fn_0053fb11(c); return true;
    case 0x53fb18: fn_0053fb18(c); return true;
    case 0x53fb28: fn_0053fb28(c); return true;
    case 0x53fb2f: fn_0053fb2f(c); return true;
    case 0x53fb49: fn_0053fb49(c); return true;
    case 0x53fb4f: fn_0053fb4f(c); return true;
    case 0x53fb5e: fn_0053fb5e(c); return true;
    case 0x53fb66: fn_0053fb66(c); return true;
    case 0x53fb74: fn_0053fb74(c); return true;
    case 0x53fb7d: fn_0053fb7d(c); return true;
    case 0x53fb8c: fn_0053fb8c(c); return true;
    case 0x53fb94: fn_0053fb94(c); return true;
    case 0x53fbb2: fn_0053fbb2(c); return true;
    case 0x53fbc5: fn_0053fbc5(c); return true;
    case 0x53fbc9: fn_0053fbc9(c); return true;
    case 0x53fbd4: fn_0053fbd4(c); return true;
    case 0x53fbe0: fn_0053fbe0(c); return true;
    case 0x53fbe9: fn_0053fbe9(c); return true;
    case 0x53fbfc: fn_0053fbfc(c); return true;
    case 0x53fc0f: fn_0053fc0f(c); return true;
    case 0x53fc1a: fn_0053fc1a(c); return true;
    case 0x53fc21: fn_0053fc21(c); return true;
    case 0x53fc2a: fn_0053fc2a(c); return true;
    case 0x53fc3f: fn_0053fc3f(c); return true;
    case 0x53fc50: fn_0053fc50(c); return true;
    case 0x53fc64: fn_0053fc64(c); return true;
    case 0x53fc70: fn_0053fc70(c); return true;
    case 0x53fc79: fn_0053fc79(c); return true;
    case 0x53fc83: fn_0053fc83(c); return true;
    case 0x53fc8a: fn_0053fc8a(c); return true;
    case 0x53fc93: fn_0053fc93(c); return true;
    case 0x53fc97: fn_0053fc97(c); return true;
    case 0x53fc9e: fn_0053fc9e(c); return true;
    case 0x53fca7: fn_0053fca7(c); return true;
    case 0x53fcaf: fn_0053fcaf(c); return true;
    case 0x53fcb6: fn_0053fcb6(c); return true;
    case 0x53fcc3: fn_0053fcc3(c); return true;
    case 0x53fcd1: fn_0053fcd1(c); return true;
    case 0x53fcd8: fn_0053fcd8(c); return true;
    case 0x53fce3: fn_0053fce3(c); return true;
    case 0x53fcf2: fn_0053fcf2(c); return true;
    case 0x53fd06: fn_0053fd06(c); return true;
    case 0x53fd17: fn_0053fd17(c); return true;
    case 0x53fd22: fn_0053fd22(c); return true;
    case 0x53fd2f: fn_0053fd2f(c); return true;
    case 0x53fd3d: fn_0053fd3d(c); return true;
    case 0x53fd42: fn_0053fd42(c); return true;
    case 0x53fd45: fn_0053fd45(c); return true;
    case 0x53fd4e: fn_0053fd4e(c); return true;
    case 0x53fd59: fn_0053fd59(c); return true;
    case 0x53fd5e: fn_0053fd5e(c); return true;
    case 0x53fd6c: fn_0053fd6c(c); return true;
    case 0x53fd75: fn_0053fd75(c); return true;
    case 0x53fd7f: fn_0053fd7f(c); return true;
    case 0x53fd8d: fn_0053fd8d(c); return true;
    case 0x53fd98: fn_0053fd98(c); return true;
    case 0x53fda6: fn_0053fda6(c); return true;
    case 0x53fdb8: fn_0053fdb8(c); return true;
    case 0x53fdc0: fn_0053fdc0(c); return true;
    case 0x53fdf0: fn_0053fdf0(c); return true;
    case 0x53fe10: fn_0053fe10(c); return true;
    case 0x53fe18: fn_0053fe18(c); return true;
    case 0x53fe34: fn_0053fe34(c); return true;
    case 0x53fe40: fn_0053fe40(c); return true;
    case 0x53fe50: fn_0053fe50(c); return true;
    case 0x53fe58: fn_0053fe58(c); return true;
    case 0x53fe5f: fn_0053fe5f(c); return true;
    case 0x53fe65: fn_0053fe65(c); return true;
    case 0x53fe68: fn_0053fe68(c); return true;
    case 0x53fe70: fn_0053fe70(c); return true;
    case 0x53feac: fn_0053feac(c); return true;
    case 0x53febe: fn_0053febe(c); return true;
    case 0x53fece: fn_0053fece(c); return true;
    case 0x53fede: fn_0053fede(c); return true;
    case 0x53fefa: fn_0053fefa(c); return true;
    case 0x53ff10: fn_0053ff10(c); return true;
    case 0x53ff2c: fn_0053ff2c(c); return true;
    case 0x53ff42: fn_0053ff42(c); return true;
    case 0x53ff52: fn_0053ff52(c); return true;
    case 0x53ff6e: fn_0053ff6e(c); return true;
    case 0x53ff84: fn_0053ff84(c); return true;
    case 0x53ffa0: fn_0053ffa0(c); return true;
    case 0x53ffb6: fn_0053ffb6(c); return true;
    case 0x53ffc6: fn_0053ffc6(c); return true;
    case 0x53ffe2: fn_0053ffe2(c); return true;
    case 0x53fff5: fn_0053fff5(c); return true;
    default: return false;
    }
}
