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
__attribute__((noinline)) void fn_008a0002(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008a0002 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 008a0006 FILD dword ptr [ESP + 0x14] */
    c->eip = 0x8a000au; recomp_jump(c, 0x8a005eu); return;  /* 008a000a JMP 0x8a005e */
}
__attribute__((noinline)) void fn_008a000c(X86 *RECOMP_CTX c) {
    {   /* 008a000c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008a000e MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 008a0012 FILD dword ptr [ESP + 0x14] */
    c->eip = 0x8a0016u; recomp_jump(c, 0x8a005eu); return;  /* 008a0016 JMP 0x8a005e */
}
__attribute__((noinline)) void fn_008a0018(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008a0018 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32(c->r[1]);  /* 008a001e MOV EAX,dword ptr [ECX] */
    {   /* 008a0020 CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8a0023u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a0020u; recomp_jump(c, 0x8a0023u); return;
}
__attribute__((noinline)) void fn_008a0023(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 008a0023 MOV EDX,dword ptr [EAX] */
    {   /* 008a0025 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 008a0027 MOV ECX,EAX */
    {   /* 008a0029 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8a002cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a0029u; recomp_jump(c, 0x8a002cu); return;
}
__attribute__((noinline)) void fn_008a002c(X86 *RECOMP_CTX c) {
    {   /* 008a002c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 008a002e MOV dword ptr [ESP + 0x34],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 008a0032 FILD dword ptr [ESP + 0x34] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8a0036u; recomp_jump(c, 0x8a003eu); return; }  /* 008a0036 JGE 0x8a003e */
    c->eip = 0x8a0036u; recomp_jump(c, 0x8a0038u); return;
}
__attribute__((noinline)) void fn_008a0038(X86 *RECOMP_CTX c) {
    {   /* 008a0038 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x8a0038u; recomp_jump(c, 0x8a003eu); return;
}
__attribute__((noinline)) void fn_008a003e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008a003e MOV ECX,dword ptr [0xae8000] */
    {   /* 008a0044 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[1]);  /* 008a0048 MOV EAX,dword ptr [ECX] */
    {   /* 008a004a CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8a004du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a004au; recomp_jump(c, 0x8a004du); return;
}
__attribute__((noinline)) void fn_008a004d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 008a004d MOV EDX,dword ptr [EAX] */
    {   /* 008a004f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 008a0051 MOV ECX,EAX */
    {   /* 008a0053 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x8a0056u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a0053u; recomp_jump(c, 0x8a0056u); return;
}
__attribute__((noinline)) void fn_008a0056(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008a0056 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 008a005a FILD dword ptr [ESP + 0x14] */
    c->eip = 0x8a005au; recomp_jump(c, 0x8a005eu); return;
}
__attribute__((noinline)) void fn_008a005e(X86 *RECOMP_CTX c) {
    {   /* 008a005e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8a0060u; recomp_jump(c, 0x8a0068u); return; }  /* 008a0060 JGE 0x8a0068 */
    c->eip = 0x8a0060u; recomp_jump(c, 0x8a0062u); return;
}
__attribute__((noinline)) void fn_008a0062(X86 *RECOMP_CTX c) {
    {   /* 008a0062 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x8a0062u; recomp_jump(c, 0x8a0068u); return;
}
__attribute__((noinline)) void fn_008a0068(X86 *RECOMP_CTX c) {
    {   /* 008a0068 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 008a006c FLD float ptr [ESP + 0x34] */
    {   /* 008a0070 FDIV float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 008a0074 FLD float ptr [ESP + 0x14] */
    {   /* 008a0078 FDIV float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->eip = 0x8a0078u; recomp_jump(c, 0x8a007cu); return;
}
__attribute__((noinline)) void fn_008a007c(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 008a007c FST float ptr [ESP + 0x34] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 008a0080 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 008a0084 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush_st(c, 1);  /* 008a0086 FLD ST1 */
    {   /* 008a0088 FSTP float ptr [ESI + 0xa8] */
        wrf32((c->r[6] + 0xa8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008a008e MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 008a0096 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 008a009e FSTP float ptr [ESI + 0xac] */
        wrf32((c->r[6] + 0xacu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb534u));  /* 008a00a4 FLD float ptr [0x9eb534] */
    {   /* 008a00aa FDIV float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 008a00ae FSTP float ptr [ESI + 0xb0] */
        wrf32((c->r[6] + 0xb0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb534u));  /* 008a00b4 FLD float ptr [0x9eb534] */
    {   /* 008a00ba FDIV float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 008a00be FSTP float ptr [ESI + 0xb4] */
        wrf32((c->r[6] + 0xb4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x8a00c4u; recomp_jump(c, 0x8a00dau); return; }  /* 008a00c4 JE 0x8a00da */
    c->eip = 0x8a00c4u; recomp_jump(c, 0x8a00c6u); return;
}
__attribute__((noinline)) void fn_008a00c6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008a00c6 FSTP ST0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f800000u));  /* 008a00c8 MOV dword ptr [ESP + 0x1c],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 008a00d0 MOV dword ptr [ESP + 0x20],0x3f800000 */
    c->eip = 0x8a00d8u; recomp_jump(c, 0x8a00e6u); return;  /* 008a00d8 JMP 0x8a00e6 */
}
__attribute__((noinline)) void fn_008a00da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008a00da MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008a00de FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 008a00e2 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x8a00e2u; recomp_jump(c, 0x8a00e6u); return;
}
__attribute__((noinline)) void fn_008a00e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8000u);  /* 008a00e6 MOV EAX,dword ptr [0xae8000] */
    c->r[1] = rd32((c->r[0] + 0x200u));  /* 008a00eb MOV ECX,dword ptr [EAX + 0x200] */
    {   /* 008a00f1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x38u), (uint8_t)(0x0u));  /* 008a00f3 MOV byte ptr [ESP + 0x38],0x0 */
    c->r[3] = 0x1u;  /* 008a00f8 MOV EBX,0x1 */
    if (!c->eflags_zf) { c->eip = 0x8a00fdu; recomp_jump(c, 0x8a012cu); return; }  /* 008a00fd JNE 0x8a012c */
    c->eip = 0x8a00fdu; recomp_jump(c, 0x8a00ffu); return;
}
__attribute__((noinline)) void fn_008a00ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x204u));  /* 008a00ff MOV ECX,dword ptr [EAX + 0x204] */
    {   /* 008a0105 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0107u; recomp_jump(c, 0x8a012cu); return; }  /* 008a0107 JNE 0x8a012c */
    c->eip = 0x8a0107u; recomp_jump(c, 0x8a0109u); return;
}
__attribute__((noinline)) void fn_008a0109(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 008a0109 MOV ECX,dword ptr [EDI] */
    {   /* 008a010b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x38u), (uint8_t)((uint8_t)c->r[3]));  /* 008a010d MOV byte ptr [ESP + 0x38],BL */
    if (c->eflags_zf) { c->eip = 0x8a0111u; recomp_jump(c, 0x8a0121u); return; }  /* 008a0111 JE 0x8a0121 */
    c->eip = 0x8a0111u; recomp_jump(c, 0x8a0113u); return;
}
__attribute__((noinline)) void fn_008a0113(X86 *RECOMP_CTX c) {
    {   /* 008a0113 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0118u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x8a0113u; recomp_jump(c, 0x8a0118u); return;
}
__attribute__((noinline)) void fn_008a0118(X86 *RECOMP_CTX c) {
    {   /* 008a0118 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0119 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a011a CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a011fu);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x8a011au; recomp_jump(c, 0x8a011fu); return;
}
__attribute__((noinline)) void fn_008a011f(X86 *RECOMP_CTX c) {
    c->eip = 0x8a011fu; recomp_jump(c, 0x8a0129u); return;  /* 008a011f JMP 0x8a0129 */
}
__attribute__((noinline)) void fn_008a0121(X86 *RECOMP_CTX c) {
    {   /* 008a0121 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0123 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0124 CALL 0x87b130 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0129u);
        recomp_call(c, 0x87b130u);
    }
    c->eip = 0x8a0124u; recomp_jump(c, 0x8a0129u); return;
}
__attribute__((noinline)) void fn_008a0129(X86 *RECOMP_CTX c) {
    {   /* 008a0129 ADD ESP,0x8 */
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
    c->eip = 0x8a0129u; recomp_jump(c, 0x8a012cu); return;
}
__attribute__((noinline)) void fn_008a012c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb537f0u);  /* 008a012c MOV EAX,dword ptr [0xb537f0] */
    {   /* 008a0131 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a0133u; recomp_jump(c, 0x8a0141u); return; }  /* 008a0133 JE 0x8a0141 */
    c->eip = 0x8a0133u; recomp_jump(c, 0x8a0135u); return;
}
__attribute__((noinline)) void fn_008a0135(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xa4u), (uint32_t)(0x2u));  /* 008a0135 MOV dword ptr [ESI + 0xa4],0x2 */
    c->eip = 0x8a013fu; recomp_jump(c, 0x8a0167u); return;  /* 008a013f JMP 0x8a0167 */
}
__attribute__((noinline)) void fn_008a0141(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb537f4u);  /* 008a0141 MOV EAX,dword ptr [0xb537f4] */
    {   /* 008a0146 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a0148u; recomp_jump(c, 0x8a0152u); return; }  /* 008a0148 JE 0x8a0152 */
    c->eip = 0x8a0148u; recomp_jump(c, 0x8a014au); return;
}
__attribute__((noinline)) void fn_008a014a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xa4u), (uint32_t)(c->r[3]));  /* 008a014a MOV dword ptr [ESI + 0xa4],EBX */
    c->eip = 0x8a0150u; recomp_jump(c, 0x8a0167u); return;  /* 008a0150 JMP 0x8a0167 */
}
__attribute__((noinline)) void fn_008a0152(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xa4u), (uint32_t)(0x0u));  /* 008a0152 MOV dword ptr [ESI + 0xa4],0x0 */
    c->r[1] = rd32(c->r[5]);  /* 008a015c MOV ECX,dword ptr [EBP] */
    {   /* 008a015f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008a0160 MOV ECX,ESI */
    {   /* 008a0162 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0167u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x8a0162u; recomp_jump(c, 0x8a0167u); return;
}
__attribute__((noinline)) void fn_008a0167(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008a0167 MOV ECX,dword ptr [0xae8000] */
    {   /* 008a016d CMP dword ptr [ECX + 0x200],EBX */
        uint32_t ad_ = (c->r[1] + 0x200u);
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
    if (c->eflags_zf) { c->eip = 0x8a0173u; recomp_jump(c, 0x8a017du); return; }  /* 008a0173 JE 0x8a017d */
    c->eip = 0x8a0173u; recomp_jump(c, 0x8a0175u); return;
}
__attribute__((noinline)) void fn_008a0175(X86 *RECOMP_CTX c) {
    {   /* 008a0175 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x8a017bu; recomp_jump(c, 0x8a0198u); return; }  /* 008a017b JNE 0x8a0198 */
    c->eip = 0x8a017bu; recomp_jump(c, 0x8a017du); return;
}
__attribute__((noinline)) void fn_008a017d(X86 *RECOMP_CTX c) {
    {   /* 008a017d CMP byte ptr [ECX + 0x20c],BL */
        uint32_t ad_ = (c->r[1] + 0x20cu);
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
    if (!c->eflags_zf) { c->eip = 0x8a0183u; recomp_jump(c, 0x8a0198u); return; }  /* 008a0183 JNE 0x8a0198 */
    c->eip = 0x8a0183u; recomp_jump(c, 0x8a0185u); return;
}
__attribute__((noinline)) void fn_008a0185(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 008a0185 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x18u);  /* 008a0187 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008a018b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a018c CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x8a0192u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a018cu; recomp_jump(c, 0x8a0192u); return;
}
__attribute__((noinline)) void fn_008a0192(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008a0192 MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x8a0192u; recomp_jump(c, 0x8a0198u); return;
}
__attribute__((noinline)) void fn_008a0198(X86 *RECOMP_CTX c) {
    {   /* 008a0198 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008a0199 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008a019d CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a01a2u);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x8a019du; recomp_jump(c, 0x8a01a2u); return;
}
__attribute__((noinline)) void fn_008a01a2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 008a01a2 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 008a01a6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a01a8u; recomp_jump(c, 0x8a01b4u); return; }  /* 008a01a8 JE 0x8a01b4 */
    c->eip = 0x8a01a8u; recomp_jump(c, 0x8a01aau); return;
}
__attribute__((noinline)) void fn_008a01aa(X86 *RECOMP_CTX c) {
    {   /* 008a01aa CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a01adu; recomp_jump(c, 0x8a01b4u); return; }  /* 008a01ad JE 0x8a01b4 */
    c->eip = 0x8a01adu; recomp_jump(c, 0x8a01afu); return;
}
__attribute__((noinline)) void fn_008a01af(X86 *RECOMP_CTX c) {
    {   /* 008a01af CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a01b4u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x8a01afu; recomp_jump(c, 0x8a01b4u); return;
}
__attribute__((noinline)) void fn_008a01b4(X86 *RECOMP_CTX c) {
    {   /* 008a01b4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008a01b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008a01b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008a01b7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008a01b8 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008a01bb RET 0x10 */
}
__attribute__((noinline)) void fn_008a01c0(X86 *RECOMP_CTX c) {
    {   /* 008a01c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008a01c1 MOV EBP,ESP */
    {   /* 008a01c3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008a01c6 SUB ESP,0x3a4 */
        uint32_t a_ = c->r[4], b_ = 0x3a4u;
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
    c->r[0] = rd32(0xad3404u);  /* 008a01cc MOV EAX,dword ptr [0xad3404] */
    {   /* 008a01d1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 008a01d2 MOV dword ptr [ESP + 0xc],ECX */
    {   /* 008a01d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a01d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a01d8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3acu), (uint32_t)(c->r[0]));  /* 008a01da MOV dword ptr [ESP + 0x3ac],EAX */
    {   /* 008a01e1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0xa5c9bcu;  /* 008a01e3 MOV EDX,0xa5c9bc */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 008a01e8 MOV dword ptr [ESP + 0x18],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 008a01ec MOV dword ptr [ESP + 0x1c],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 008a01f0 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 008a01f4 MOV dword ptr [ESP + 0x24],ESI */
    c->r[1] = 0xfu;  /* 008a01f8 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x28u);  /* 008a01fd LEA EDI,dword ptr [ESP + 0x28] */
    rep_stosd(c);  /* 008a0201 STOSD.REP */
    c->r[1] = 0xfu;  /* 008a0203 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x74u);  /* 008a0208 LEA EDI,dword ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 008a020c MOV dword ptr [ESP + 0x64],EDX */
    wr32((c->r[4] + 0x68u), (uint32_t)(0xa5c9b4u));  /* 008a0210 MOV dword ptr [ESP + 0x68],0xa5c9b4 */
    wr32((c->r[4] + 0x6cu), (uint32_t)(0x9eb416u));  /* 008a0218 MOV dword ptr [ESP + 0x6c],0x9eb416 */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 008a0220 MOV dword ptr [ESP + 0x70],ESI */
    rep_stosd(c);  /* 008a0224 STOSD.REP */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008a0226 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008a022a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[4] + 0x18u);  /* 008a022c LEA EDI,dword ptr [ESP + 0x18] */
    {   /* 008a0230 ADD EAX,0x90 */
        uint32_t a_ = c->r[0], b_ = 0x90u;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 008a0235 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 008a0239 MOV dword ptr [ESP + 0xc],EAX */
    c->r[1] = c->r[1];  /* 008a023d LEA ECX,dword ptr [ECX] */
    c->eip = 0x8a023du; recomp_jump(c, 0x8a0240u); return;
}
__attribute__((noinline)) void fn_008a0240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008a0240 MOV EAX,dword ptr [EDI] */
    {   /* 008a0242 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x8a0244u; recomp_jump(c, 0x8a02d3u); return; }  /* 008a0244 JE 0x8a02d3 */
    c->eip = 0x8a0244u; recomp_jump(c, 0x8a024au); return;
}
__attribute__((noinline)) void fn_008a024a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2a0u);  /* 008a024a LEA ECX,dword ptr [ESP + 0x2a0] */
    {   /* 008a0251 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0252 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0253 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0258u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8a0253u; recomp_jump(c, 0x8a0258u); return;
}
__attribute__((noinline)) void fn_008a0258(X86 *RECOMP_CTX c) {
    {   /* 008a0258 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1a4u);  /* 008a0259 LEA EDX,dword ptr [ESP + 0x1a4] */
    {   /* 008a0260 PUSH 0xa5c9a4 */
        uint32_t v_ = 0xa5c9a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0265 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0266 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a026bu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8a0266u; recomp_jump(c, 0x8a026bu); return;
}
__attribute__((noinline)) void fn_008a026b(X86 *RECOMP_CTX c) {
    {   /* 008a026b ADD ESP,0x14 */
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
    {   /* 008a026e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x19cu);  /* 008a026f LEA EAX,dword ptr [ESP + 0x19c] */
    {   /* 008a0276 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0277 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0278 CALL 0x84d0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a027du);
        recomp_call(c, 0x84d0d0u);
    }
    c->eip = 0x8a0278u; recomp_jump(c, 0x8a027du); return;
}
__attribute__((noinline)) void fn_008a027d(X86 *RECOMP_CTX c) {
    {   /* 008a027d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a027e ADD EDI,0x4 */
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
    {   /* 008a0281 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2b4u);  /* 008a0282 LEA ECX,dword ptr [ESP + 0x2b4] */
    {   /* 008a0289 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008a028a MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 008a028e CALL 0x8b09f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0293u);
        recomp_call(c, 0x8b09f0u);
    }
    c->eip = 0x8a028eu; recomp_jump(c, 0x8a0293u); return;
}
__attribute__((noinline)) void fn_008a0293(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 008a0293 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32(c->r[2]);  /* 008a0297 MOV ESI,dword ptr [EDX] */
    c->r[7] = c->r[0];  /* 008a0299 MOV EDI,EAX */
    {   /* 008a029b CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8a029du; recomp_jump(c, 0x8a02d1u); return; }  /* 008a029d JE 0x8a02d1 */
    c->eip = 0x8a029du; recomp_jump(c, 0x8a029fu); return;
}
__attribute__((noinline)) void fn_008a029f(X86 *RECOMP_CTX c) {
    {   /* 008a029f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a02a1u; recomp_jump(c, 0x8a02bdu); return; }  /* 008a02a1 JE 0x8a02bd */
    c->eip = 0x8a02a1u; recomp_jump(c, 0x8a02a3u); return;
}
__attribute__((noinline)) void fn_008a02a3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 008a02a3 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 008a02a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a02a7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8a02adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a02a7u; recomp_jump(c, 0x8a02adu); return;
}
__attribute__((noinline)) void fn_008a02ad(X86 *RECOMP_CTX c) {
    {   /* 008a02ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a02afu; recomp_jump(c, 0x8a02bdu); return; }  /* 008a02af JNE 0x8a02bd */
    c->eip = 0x8a02afu; recomp_jump(c, 0x8a02b1u); return;
}
__attribute__((noinline)) void fn_008a02b1(X86 *RECOMP_CTX c) {
    {   /* 008a02b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a02b3u; recomp_jump(c, 0x8a02bdu); return; }  /* 008a02b3 JE 0x8a02bd */
    c->eip = 0x8a02b3u; recomp_jump(c, 0x8a02b5u); return;
}
__attribute__((noinline)) void fn_008a02b5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008a02b5 MOV EDX,dword ptr [ESI] */
    {   /* 008a02b7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008a02b9 MOV ECX,ESI */
    {   /* 008a02bb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8a02bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a02bbu; recomp_jump(c, 0x8a02bdu); return;
}
__attribute__((noinline)) void fn_008a02bd(X86 *RECOMP_CTX c) {
    {   /* 008a02bd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008a02bf MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008a02c3 MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x8a02c5u; recomp_jump(c, 0x8a02d1u); return; }  /* 008a02c5 JE 0x8a02d1 */
    c->eip = 0x8a02c5u; recomp_jump(c, 0x8a02c7u); return;
}
__attribute__((noinline)) void fn_008a02c7(X86 *RECOMP_CTX c) {
    {   /* 008a02c7 ADD EDI,0x4 */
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
    {   /* 008a02ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a02cb CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8a02d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a02cbu; recomp_jump(c, 0x8a02d1u); return;
}
__attribute__((noinline)) void fn_008a02d1(X86 *RECOMP_CTX c) {
    {   /* 008a02d1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8a02d1u; recomp_jump(c, 0x8a02d3u); return;
}
__attribute__((noinline)) void fn_008a02d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 008a02d3 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008a02d7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008a02db INC EBX */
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
    {   /* 008a02dc ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 008a02df ADD EDI,0x4c */
        uint32_t a_ = c->r[7], b_ = 0x4cu;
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
    {   /* 008a02e2 CMP EBX,0x2 */
        uint32_t a_ = c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 008a02e5 MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 008a02e9 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8a02edu; recomp_jump(c, 0x8a0240u); return; }  /* 008a02ed JL 0x8a0240 */
    c->eip = 0x8a02edu; recomp_jump(c, 0x8a02f3u); return;
}
__attribute__((noinline)) void fn_008a02f3(X86 *RECOMP_CTX c) {
    {   /* 008a02f3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0xa58900u;  /* 008a02f5 MOV EDX,0xa58900 */
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[2]));  /* 008a02fa MOV dword ptr [ESP + 0xb0],EDX */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[6]));  /* 008a0301 MOV dword ptr [ESP + 0xb4],ESI */
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[6]));  /* 008a0308 MOV dword ptr [ESP + 0xb8],ESI */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[6]));  /* 008a030f MOV dword ptr [ESP + 0xbc],ESI */
    c->r[1] = 0xfu;  /* 008a0316 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0xc0u);  /* 008a031b LEA EDI,dword ptr [ESP + 0xc0] */
    rep_stosd(c);  /* 008a0322 STOSD.REP */
    wr32((c->r[4] + 0xfcu), (uint32_t)(c->r[2]));  /* 008a0324 MOV dword ptr [ESP + 0xfc],EDX */
    wr32((c->r[4] + 0x100u), (uint32_t)(0xa5c9b4u));  /* 008a032b MOV dword ptr [ESP + 0x100],0xa5c9b4 */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[6]));  /* 008a0336 MOV dword ptr [ESP + 0x104],ESI */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[6]));  /* 008a033d MOV dword ptr [ESP + 0x108],ESI */
    c->r[1] = 0xfu;  /* 008a0344 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x10cu);  /* 008a0349 LEA EDI,dword ptr [ESP + 0x10c] */
    rep_stosd(c);  /* 008a0350 STOSD.REP */
    c->r[1] = 0x12u;  /* 008a0352 MOV ECX,0x12 */
    c->r[7] = (c->r[4] + 0x14cu);  /* 008a0357 LEA EDI,dword ptr [ESP + 0x14c] */
    wr32((c->r[4] + 0x148u), (uint32_t)(c->r[6]));  /* 008a035e MOV dword ptr [ESP + 0x148],ESI */
    rep_stosd(c);  /* 008a0365 STOSD.REP */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008a0367 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(0xb4f240u);  /* 008a036b MOV EAX,dword ptr [0xb4f240] */
    {   /* 008a0370 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008a0372 ADD ECX,0x98 */
        uint32_t a_ = c->r[1], b_ = 0x98u;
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
    {   /* 008a0378 CMP EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8a037bu; recomp_jump(c, 0x8a045bu); return; }  /* 008a037b JGE 0x8a045b */
    c->eip = 0x8a037bu; recomp_jump(c, 0x8a0381u); return;
}
__attribute__((noinline)) void fn_008a0381(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[4] + 0xb0u);  /* 008a0381 LEA ESI,dword ptr [ESP + 0xb0] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008a0388 MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 008a038c MOV dword ptr [ESP + 0xc],ECX */
    c->eip = 0x8a038cu; recomp_jump(c, 0x8a0390u); return;
}
__attribute__((noinline)) void fn_008a0390(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008a0390 MOV EAX,dword ptr [ESI] */
    {   /* 008a0392 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a0394u; recomp_jump(c, 0x8a0428u); return; }  /* 008a0394 JE 0x8a0428 */
    c->eip = 0x8a0394u; recomp_jump(c, 0x8a039au); return;
}
__attribute__((noinline)) void fn_008a039a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2a0u);  /* 008a039a LEA EDX,dword ptr [ESP + 0x2a0] */
    {   /* 008a03a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03a3 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a03a8u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8a03a3u; recomp_jump(c, 0x8a03a8u); return;
}
__attribute__((noinline)) void fn_008a03a8(X86 *RECOMP_CTX c) {
    {   /* 008a03a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1a4u);  /* 008a03a9 LEA EAX,dword ptr [ESP + 0x1a4] */
    {   /* 008a03b0 PUSH 0xa5c994 */
        uint32_t v_ = 0xa5c994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03b6 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a03bbu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8a03b6u; recomp_jump(c, 0x8a03bbu); return;
}
__attribute__((noinline)) void fn_008a03bb(X86 *RECOMP_CTX c) {
    {   /* 008a03bb ADD ESP,0x14 */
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
    {   /* 008a03be PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1a0u);  /* 008a03c2 LEA ECX,dword ptr [ESP + 0x1a0] */
    {   /* 008a03c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03cc CALL 0x84d070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a03d1u);
        recomp_call(c, 0x84d070u);
    }
    c->eip = 0x8a03ccu; recomp_jump(c, 0x8a03d1u); return;
}
__attribute__((noinline)) void fn_008a03d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008a03d1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008a03d5 ADD ESP,0x4 */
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
    {   /* 008a03d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03d9 ADD ESI,0x4 */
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
    {   /* 008a03dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2b4u);  /* 008a03dd LEA EDX,dword ptr [ESP + 0x2b4] */
    {   /* 008a03e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03e5 CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a03eau);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x8a03e5u; recomp_jump(c, 0x8a03eau); return;
}
__attribute__((noinline)) void fn_008a03ea(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008a03ea MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008a03ec MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32(c->r[0]);  /* 008a03f0 MOV ESI,dword ptr [EAX] */
    {   /* 008a03f2 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8a03f4u; recomp_jump(c, 0x8a0428u); return; }  /* 008a03f4 JE 0x8a0428 */
    c->eip = 0x8a03f4u; recomp_jump(c, 0x8a03f6u); return;
}
__attribute__((noinline)) void fn_008a03f6(X86 *RECOMP_CTX c) {
    {   /* 008a03f6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a03f8u; recomp_jump(c, 0x8a0414u); return; }  /* 008a03f8 JE 0x8a0414 */
    c->eip = 0x8a03f8u; recomp_jump(c, 0x8a03fau); return;
}
__attribute__((noinline)) void fn_008a03fa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008a03fa LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008a03fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a03fe CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8a0404u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a03feu; recomp_jump(c, 0x8a0404u); return;
}
__attribute__((noinline)) void fn_008a0404(X86 *RECOMP_CTX c) {
    {   /* 008a0404 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0406u; recomp_jump(c, 0x8a0414u); return; }  /* 008a0406 JNE 0x8a0414 */
    c->eip = 0x8a0406u; recomp_jump(c, 0x8a0408u); return;
}
__attribute__((noinline)) void fn_008a0408(X86 *RECOMP_CTX c) {
    {   /* 008a0408 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a040au; recomp_jump(c, 0x8a0414u); return; }  /* 008a040a JE 0x8a0414 */
    c->eip = 0x8a040au; recomp_jump(c, 0x8a040cu); return;
}
__attribute__((noinline)) void fn_008a040c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008a040c MOV EDX,dword ptr [ESI] */
    {   /* 008a040e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008a0410 MOV ECX,ESI */
    {   /* 008a0412 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8a0414u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a0412u; recomp_jump(c, 0x8a0414u); return;
}
__attribute__((noinline)) void fn_008a0414(X86 *RECOMP_CTX c) {
    {   /* 008a0414 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008a0416 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008a041a MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x8a041cu; recomp_jump(c, 0x8a0428u); return; }  /* 008a041c JE 0x8a0428 */
    c->eip = 0x8a041cu; recomp_jump(c, 0x8a041eu); return;
}
__attribute__((noinline)) void fn_008a041e(X86 *RECOMP_CTX c) {
    {   /* 008a041e ADD EDI,0x4 */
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
    {   /* 008a0421 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0422 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8a0428u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a0422u; recomp_jump(c, 0x8a0428u); return;
}
__attribute__((noinline)) void fn_008a0428(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 008a0428 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 008a042c MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 008a0430 INC EBX */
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
    {   /* 008a0431 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 008a0434 ADD ESI,0x4c */
        uint32_t a_ = c->r[6], b_ = 0x4cu;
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
    {   /* 008a0437 CMP EBX,0x2 */
        uint32_t a_ = c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 008a043a MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008a043e MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8a0442u; recomp_jump(c, 0x8a0390u); return; }  /* 008a0442 JL 0x8a0390 */
    c->eip = 0x8a0442u; recomp_jump(c, 0x8a0448u); return;
}
__attribute__((noinline)) void fn_008a0448(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3acu));  /* 008a0448 MOV ECX,dword ptr [ESP + 0x3ac] */
    {   /* 008a044f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0454u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x8a044fu; recomp_jump(c, 0x8a0454u); return;
}
__attribute__((noinline)) void fn_008a0454(X86 *RECOMP_CTX c) {
    {   /* 008a0454 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008a0455 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008a0456 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 008a0457 MOV ESP,EBP */
    {   /* 008a0459 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a045a RET */
}
__attribute__((noinline)) void fn_008a045b(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xb0u);  /* 008a045b LEA EDI,dword ptr [ESP + 0xb0] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 008a0462 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 008a0466 MOV dword ptr [ESP + 0xc],ECX */
    c->r[3] = c->r[3];  /* 008a046a LEA EBX,dword ptr [EBX] */
    c->eip = 0x8a046au; recomp_jump(c, 0x8a0470u); return;
}
__attribute__((noinline)) void fn_008a0470(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008a0470 MOV EAX,dword ptr [EDI] */
    {   /* 008a0472 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x8a0474u; recomp_jump(c, 0x8a0507u); return; }  /* 008a0474 JE 0x8a0507 */
    c->eip = 0x8a0474u; recomp_jump(c, 0x8a047au); return;
}
__attribute__((noinline)) void fn_008a047a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2a0u);  /* 008a047a LEA EDX,dword ptr [ESP + 0x2a0] */
    {   /* 008a0481 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0482 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0483 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0488u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8a0483u; recomp_jump(c, 0x8a0488u); return;
}
__attribute__((noinline)) void fn_008a0488(X86 *RECOMP_CTX c) {
    {   /* 008a0488 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1a4u);  /* 008a0489 LEA EAX,dword ptr [ESP + 0x1a4] */
    {   /* 008a0490 PUSH 0xa5c994 */
        uint32_t v_ = 0xa5c994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0495 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0496 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a049bu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8a0496u; recomp_jump(c, 0x8a049bu); return;
}
__attribute__((noinline)) void fn_008a049b(X86 *RECOMP_CTX c) {
    {   /* 008a049b ADD ESP,0x14 */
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
    {   /* 008a049e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a049f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1a0u);  /* 008a04a0 LEA ECX,dword ptr [ESP + 0x1a0] */
    {   /* 008a04a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a04a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a04a9 CALL 0x84d070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a04aeu);
        recomp_call(c, 0x84d070u);
    }
    c->eip = 0x8a04a9u; recomp_jump(c, 0x8a04aeu); return;
}
__attribute__((noinline)) void fn_008a04ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008a04ae MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008a04b2 ADD ESP,0x4 */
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
    {   /* 008a04b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a04b6 ADD EDI,0x4 */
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
    {   /* 008a04b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2b4u);  /* 008a04ba LEA EDX,dword ptr [ESP + 0x2b4] */
    {   /* 008a04c1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a04c2 CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a04c7u);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x8a04c2u; recomp_jump(c, 0x8a04c7u); return;
}
__attribute__((noinline)) void fn_008a04c7(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008a04c7 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008a04c9 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32(c->r[0]);  /* 008a04cd MOV ESI,dword ptr [EAX] */
    {   /* 008a04cf CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8a04d1u; recomp_jump(c, 0x8a0505u); return; }  /* 008a04d1 JE 0x8a0505 */
    c->eip = 0x8a04d1u; recomp_jump(c, 0x8a04d3u); return;
}
__attribute__((noinline)) void fn_008a04d3(X86 *RECOMP_CTX c) {
    {   /* 008a04d3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a04d5u; recomp_jump(c, 0x8a04f1u); return; }  /* 008a04d5 JE 0x8a04f1 */
    c->eip = 0x8a04d5u; recomp_jump(c, 0x8a04d7u); return;
}
__attribute__((noinline)) void fn_008a04d7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008a04d7 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008a04da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a04db CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8a04e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a04dbu; recomp_jump(c, 0x8a04e1u); return;
}
__attribute__((noinline)) void fn_008a04e1(X86 *RECOMP_CTX c) {
    {   /* 008a04e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a04e3u; recomp_jump(c, 0x8a04f1u); return; }  /* 008a04e3 JNE 0x8a04f1 */
    c->eip = 0x8a04e3u; recomp_jump(c, 0x8a04e5u); return;
}
__attribute__((noinline)) void fn_008a04e5(X86 *RECOMP_CTX c) {
    {   /* 008a04e5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a04e7u; recomp_jump(c, 0x8a04f1u); return; }  /* 008a04e7 JE 0x8a04f1 */
    c->eip = 0x8a04e7u; recomp_jump(c, 0x8a04e9u); return;
}
__attribute__((noinline)) void fn_008a04e9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008a04e9 MOV EDX,dword ptr [ESI] */
    {   /* 008a04eb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008a04ed MOV ECX,ESI */
    {   /* 008a04ef CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8a04f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a04efu; recomp_jump(c, 0x8a04f1u); return;
}
__attribute__((noinline)) void fn_008a04f1(X86 *RECOMP_CTX c) {
    {   /* 008a04f1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008a04f3 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008a04f7 MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x8a04f9u; recomp_jump(c, 0x8a0505u); return; }  /* 008a04f9 JE 0x8a0505 */
    c->eip = 0x8a04f9u; recomp_jump(c, 0x8a04fbu); return;
}
__attribute__((noinline)) void fn_008a04fb(X86 *RECOMP_CTX c) {
    {   /* 008a04fb ADD EDI,0x4 */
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
    {   /* 008a04fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a04ff CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8a0505u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a04ffu; recomp_jump(c, 0x8a0505u); return;
}
__attribute__((noinline)) void fn_008a0505(X86 *RECOMP_CTX c) {
    {   /* 008a0505 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8a0505u; recomp_jump(c, 0x8a0507u); return;
}
__attribute__((noinline)) void fn_008a0507(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 008a0507 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008a050b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008a050f INC EBX */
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
    {   /* 008a0510 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 008a0513 ADD EDI,0x4c */
        uint32_t a_ = c->r[7], b_ = 0x4cu;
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
    {   /* 008a0516 CMP EBX,0x3 */
        uint32_t a_ = c->r[3], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 008a0519 MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 008a051d MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8a0521u; recomp_jump(c, 0x8a0470u); return; }  /* 008a0521 JL 0x8a0470 */
    c->eip = 0x8a0521u; recomp_jump(c, 0x8a0527u); return;
}
__attribute__((noinline)) void fn_008a0527(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3acu));  /* 008a0527 MOV ECX,dword ptr [ESP + 0x3ac] */
    {   /* 008a052e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0533u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x8a052eu; recomp_jump(c, 0x8a0533u); return;
}
__attribute__((noinline)) void fn_008a0533(X86 *RECOMP_CTX c) {
    {   /* 008a0533 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008a0534 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008a0535 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 008a0536 MOV ESP,EBP */
    {   /* 008a0538 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a0539 RET */
}
__attribute__((noinline)) void fn_008a0540(X86 *RECOMP_CTX c) {
    {   /* 008a0540 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0542 PUSH 0x990980 */
        uint32_t v_ = 0x990980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008a0547 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008a054d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008a054e MOV dword ptr FS:[0x0],ESP */
    {   /* 008a0555 SUB ESP,0x8 */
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
    {   /* 008a0558 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 008a0559 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008a055d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a055e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008a055f MOV ESI,ECX */
    {   /* 008a0561 CALL 0x6c4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0566u);
        recomp_call(c, 0x6c4f50u);
    }
    c->eip = 0x8a0561u; recomp_jump(c, 0x8a0566u); return;
}
__attribute__((noinline)) void fn_008a0566(X86 *RECOMP_CTX c) {
    {   /* 008a0566 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008a0569 MOV EDI,EAX */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a056b MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a056e CMP ECX,dword ptr [EDI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008a0570 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x8a0578u; recomp_jump(c, 0x8a0594u); return; }  /* 008a0578 JE 0x8a0594 */
    c->eip = 0x8a0578u; recomp_jump(c, 0x8a057au); return;
}
__attribute__((noinline)) void fn_008a057a(X86 *RECOMP_CTX c) {
    {   /* 008a057a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8a057cu; recomp_jump(c, 0x8a0588u); return; }  /* 008a057c JE 0x8a0588 */
    c->eip = 0x8a057cu; recomp_jump(c, 0x8a057eu); return;
}
__attribute__((noinline)) void fn_008a057e(X86 *RECOMP_CTX c) {
    {   /* 008a057e DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8a0581u; recomp_jump(c, 0x8a0588u); return; }  /* 008a0581 JNE 0x8a0588 */
    c->eip = 0x8a0581u; recomp_jump(c, 0x8a0583u); return;
}
__attribute__((noinline)) void fn_008a0583(X86 *RECOMP_CTX c) {
    {   /* 008a0583 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0588u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8a0583u; recomp_jump(c, 0x8a0588u); return;
}
__attribute__((noinline)) void fn_008a0588(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008a0588 MOV EAX,dword ptr [EDI] */
    {   /* 008a058a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 008a058c MOV dword ptr [ESI + 0x70],EAX */
    if (c->eflags_zf) { c->eip = 0x8a058fu; recomp_jump(c, 0x8a0594u); return; }  /* 008a058f JE 0x8a0594 */
    c->eip = 0x8a058fu; recomp_jump(c, 0x8a0591u); return;
}
__attribute__((noinline)) void fn_008a0591(X86 *RECOMP_CTX c) {
    {   /* 008a0591 INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x8a0591u; recomp_jump(c, 0x8a0594u); return;
}
__attribute__((noinline)) void fn_008a0594(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008a0594 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 008a0598 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 008a059a MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8a05a2u; recomp_jump(c, 0x8a05bau); return; }  /* 008a05a2 JE 0x8a05ba */
    c->eip = 0x8a05a2u; recomp_jump(c, 0x8a05a4u); return;
}
__attribute__((noinline)) void fn_008a05a4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x60u));  /* 008a05a4 MOV EDI,dword ptr [EAX + 0x60] */
    c->r[1] = c->r[0];  /* 008a05a7 MOV ECX,EAX */
    {   /* 008a05a9 ADD EAX,0x60 */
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
    {   /* 008a05ac DEC EDI */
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
    c->r[2] = c->r[7];  /* 008a05ad MOV EDX,EDI */
    {   /* 008a05af TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008a05b1 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8a05b3u; recomp_jump(c, 0x8a05bau); return; }  /* 008a05b3 JNE 0x8a05ba */
    c->eip = 0x8a05b3u; recomp_jump(c, 0x8a05b5u); return;
}
__attribute__((noinline)) void fn_008a05b5(X86 *RECOMP_CTX c) {
    {   /* 008a05b5 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a05bau);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8a05b5u; recomp_jump(c, 0x8a05bau); return;
}
__attribute__((noinline)) void fn_008a05ba(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 008a05ba LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 008a05be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05bf CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a05c4u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8a05bfu; recomp_jump(c, 0x8a05c4u); return;
}
__attribute__((noinline)) void fn_008a05c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 008a05c4 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 008a05c8 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05ca PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05cc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 008a05cf MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 008a05d7 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a05dcu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8a05d7u; recomp_jump(c, 0x8a05dcu); return;
}
__attribute__((noinline)) void fn_008a05dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008a05dc MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 008a05e0 ADD ESP,0x14 */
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
    {   /* 008a05e3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05e5 CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a05eau);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x8a05e5u; recomp_jump(c, 0x8a05eau); return;
}
__attribute__((noinline)) void fn_008a05ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a05ea MOV ECX,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 008a05ed MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 008a05f1 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 008a05f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a05f6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a05fbu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8a05f6u; recomp_jump(c, 0x8a05fbu); return;
}
__attribute__((noinline)) void fn_008a05fb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008a05fb MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008a05fe MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008a0601 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0603u; recomp_jump(c, 0x8a060du); return; }  /* 008a0603 JNE 0x8a060d */
    c->eip = 0x8a0603u; recomp_jump(c, 0x8a0605u); return;
}
__attribute__((noinline)) void fn_008a0605(X86 *RECOMP_CTX c) {
    {   /* 008a0605 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a060au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8a0605u; recomp_jump(c, 0x8a060au); return;
}
__attribute__((noinline)) void fn_008a060a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008a060a MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8a060au; recomp_jump(c, 0x8a060du); return;
}
__attribute__((noinline)) void fn_008a060d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008a060d MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008a0610 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0612 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0614 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0616 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a061bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8a0616u; recomp_jump(c, 0x8a061bu); return;
}
__attribute__((noinline)) void fn_008a061b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008a061b MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008a061e MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008a0621 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0623u; recomp_jump(c, 0x8a062du); return; }  /* 008a0623 JNE 0x8a062d */
    c->eip = 0x8a0623u; recomp_jump(c, 0x8a0625u); return;
}
__attribute__((noinline)) void fn_008a0625(X86 *RECOMP_CTX c) {
    {   /* 008a0625 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a062au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8a0625u; recomp_jump(c, 0x8a062au); return;
}
__attribute__((noinline)) void fn_008a062a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008a062a MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8a062au; recomp_jump(c, 0x8a062du); return;
}
__attribute__((noinline)) void fn_008a062d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008a062d MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008a0630 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0632 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0634 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0636 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a063bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8a0636u; recomp_jump(c, 0x8a063bu); return;
}
__attribute__((noinline)) void fn_008a063b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008a063b MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008a063e MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008a0641 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0643u; recomp_jump(c, 0x8a064du); return; }  /* 008a0643 JNE 0x8a064d */
    c->eip = 0x8a0643u; recomp_jump(c, 0x8a0645u); return;
}
__attribute__((noinline)) void fn_008a0645(X86 *RECOMP_CTX c) {
    {   /* 008a0645 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a064au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8a0645u; recomp_jump(c, 0x8a064au); return;
}
__attribute__((noinline)) void fn_008a064a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008a064a MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8a064au; recomp_jump(c, 0x8a064du); return;
}
__attribute__((noinline)) void fn_008a064d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008a064d MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008a0650 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0652 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0654 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0656 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a065bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8a0656u; recomp_jump(c, 0x8a065bu); return;
}
__attribute__((noinline)) void fn_008a065b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008a065b MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008a065e MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008a0661 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0663u; recomp_jump(c, 0x8a066du); return; }  /* 008a0663 JNE 0x8a066d */
    c->eip = 0x8a0663u; recomp_jump(c, 0x8a0665u); return;
}
__attribute__((noinline)) void fn_008a0665(X86 *RECOMP_CTX c) {
    {   /* 008a0665 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a066au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8a0665u; recomp_jump(c, 0x8a066au); return;
}
__attribute__((noinline)) void fn_008a066a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008a066a MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8a066au; recomp_jump(c, 0x8a066du); return;
}
__attribute__((noinline)) void fn_008a066d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008a066d MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008a0670 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0672 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0674 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0676 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a067bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8a0676u; recomp_jump(c, 0x8a067bu); return;
}
__attribute__((noinline)) void fn_008a067b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008a067b MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008a067e MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008a0681 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8a0683u; recomp_jump(c, 0x8a068du); return; }  /* 008a0683 JNE 0x8a068d */
    c->eip = 0x8a0683u; recomp_jump(c, 0x8a0685u); return;
}
__attribute__((noinline)) void fn_008a0685(X86 *RECOMP_CTX c) {
    {   /* 008a0685 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a068au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8a0685u; recomp_jump(c, 0x8a068au); return;
}
__attribute__((noinline)) void fn_008a068a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008a068a MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8a068au; recomp_jump(c, 0x8a068du); return;
}
__attribute__((noinline)) void fn_008a068d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008a068d MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008a0690 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0692 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0694 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0699 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a069eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8a0699u; recomp_jump(c, 0x8a069eu); return;
}
__attribute__((noinline)) void fn_008a069e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008a069e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008a06a0 MOV ECX,ESI */
    {   /* 008a06a2 CALL dword ptr [EAX + 0xb8] */
        uint32_t t_ = rd32((c->r[0] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x8a06a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8a06a2u; recomp_jump(c, 0x8a06a8u); return;
}
__attribute__((noinline)) void fn_008a06a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 008a06a8 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 008a06ac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 008a06ae MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8a06b6u; recomp_jump(c, 0x8a06ceu); return; }  /* 008a06b6 JE 0x8a06ce */
    c->eip = 0x8a06b6u; recomp_jump(c, 0x8a06b8u); return;
}
__attribute__((noinline)) void fn_008a06b8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 008a06b8 MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008a06bb MOV ECX,EAX */
    {   /* 008a06bd ADD EAX,0x5c */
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
    {   /* 008a06c0 DEC ESI */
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
    c->r[2] = c->r[6];  /* 008a06c1 MOV EDX,ESI */
    {   /* 008a06c3 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 008a06c5 MOV dword ptr [EAX],ESI */
    if (!c->eflags_zf) { c->eip = 0x8a06c7u; recomp_jump(c, 0x8a06ceu); return; }  /* 008a06c7 JNE 0x8a06ce */
    c->eip = 0x8a06c7u; recomp_jump(c, 0x8a06c9u); return;
}
__attribute__((noinline)) void fn_008a06c9(X86 *RECOMP_CTX c) {
    {   /* 008a06c9 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a06ceu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8a06c9u; recomp_jump(c, 0x8a06ceu); return;
}
__attribute__((noinline)) void fn_008a06ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008a06ce MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008a06d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 008a06d3 MOV AL,0x1 */
    {   /* 008a06d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008a06d6 MOV dword ptr FS:[0x0],ECX */
    {   /* 008a06dd ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a06e0 RET */
}
__attribute__((noinline)) void fn_008a06f0(X86 *RECOMP_CTX c) {
    {   /* 008a06f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008a06f1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xa4u));  /* 008a06f3 MOV EAX,dword ptr [ESI + 0xa4] */
    {   /* 008a06f9 CMP EAX,0x4 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x8a06fcu; recomp_jump(c, 0x8a07a7u); return; }  /* 008a06fc JA 0x8a07a7 */
    c->eip = 0x8a06fcu; recomp_jump(c, 0x8a0702u); return;
}
__attribute__((noinline)) void fn_008a0702(X86 *RECOMP_CTX c) {
    {   /* 008a0702 JMP dword ptr [EAX*0x4 + 0x8a07ac] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x8a07acu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_008a0709(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 008a0709 MOV EAX,dword ptr [ESI + 0x90] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a070f MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0712 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0713 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0718u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8a0713u; recomp_jump(c, 0x8a0718u); return;
}
__attribute__((noinline)) void fn_008a0718(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 008a0718 MOV ECX,dword ptr [ESI + 0x98] */
    {   /* 008a071e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a071f MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0722 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0727u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8a0722u; recomp_jump(c, 0x8a0727u); return;
}
__attribute__((noinline)) void fn_008a0727(X86 *RECOMP_CTX c) {
    {   /* 008a0727 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a0728 RET */
}
__attribute__((noinline)) void fn_008a0729(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x90u));  /* 008a0729 MOV EDX,dword ptr [ESI + 0x90] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a072f MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0732 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0733 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0738u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8a0733u; recomp_jump(c, 0x8a0738u); return;
}
__attribute__((noinline)) void fn_008a0738(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x98u));  /* 008a0738 MOV EAX,dword ptr [ESI + 0x98] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a073e MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0741 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0742 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0747u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8a0742u; recomp_jump(c, 0x8a0747u); return;
}
__attribute__((noinline)) void fn_008a0747(X86 *RECOMP_CTX c) {
    {   /* 008a0747 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a0748 RET */
}
__attribute__((noinline)) void fn_008a0749(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 008a0749 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 008a074f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a0750 MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0753 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0758u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8a0753u; recomp_jump(c, 0x8a0758u); return;
}
__attribute__((noinline)) void fn_008a0758(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x9cu));  /* 008a0758 MOV EDX,dword ptr [ESI + 0x9c] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a075e MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0761 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0762 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0767u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8a0762u; recomp_jump(c, 0x8a0767u); return;
}
__attribute__((noinline)) void fn_008a0767(X86 *RECOMP_CTX c) {
    {   /* 008a0767 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a0768 RET */
}
__attribute__((noinline)) void fn_008a0769(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 008a0769 MOV EAX,dword ptr [ESI + 0x90] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a076f MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0772 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0773 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0778u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8a0773u; recomp_jump(c, 0x8a0778u); return;
}
__attribute__((noinline)) void fn_008a0778(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 008a0778 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 008a077e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a077f MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0782 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0787u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8a0782u; recomp_jump(c, 0x8a0787u); return;
}
__attribute__((noinline)) void fn_008a0787(X86 *RECOMP_CTX c) {
    {   /* 008a0787 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a0788 RET */
}
__attribute__((noinline)) void fn_008a0789(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x90u));  /* 008a0789 MOV EDX,dword ptr [ESI + 0x90] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a078f MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a0792 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a0793 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a0798u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8a0793u; recomp_jump(c, 0x8a0798u); return;
}
__attribute__((noinline)) void fn_008a0798(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xa0u));  /* 008a0798 MOV EAX,dword ptr [ESI + 0xa0] */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008a079e MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008a07a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008a07a2 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8a07a7u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8a07a2u; recomp_jump(c, 0x8a07a7u); return;
}
__attribute__((noinline)) void fn_008a07a7(X86 *RECOMP_CTX c) {
    {   /* 008a07a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008a07a8 RET */
}
bool unit_008a0002(X86* c, uint32_t va) {
    switch (va) {
    case 0x8a0002: fn_008a0002(c); return true;
    case 0x8a000c: fn_008a000c(c); return true;
    case 0x8a0018: fn_008a0018(c); return true;
    case 0x8a0023: fn_008a0023(c); return true;
    case 0x8a002c: fn_008a002c(c); return true;
    case 0x8a0038: fn_008a0038(c); return true;
    case 0x8a003e: fn_008a003e(c); return true;
    case 0x8a004d: fn_008a004d(c); return true;
    case 0x8a0056: fn_008a0056(c); return true;
    case 0x8a005e: fn_008a005e(c); return true;
    case 0x8a0062: fn_008a0062(c); return true;
    case 0x8a0068: fn_008a0068(c); return true;
    case 0x8a007c: fn_008a007c(c); return true;
    case 0x8a00c6: fn_008a00c6(c); return true;
    case 0x8a00da: fn_008a00da(c); return true;
    case 0x8a00e6: fn_008a00e6(c); return true;
    case 0x8a00ff: fn_008a00ff(c); return true;
    case 0x8a0109: fn_008a0109(c); return true;
    case 0x8a0113: fn_008a0113(c); return true;
    case 0x8a0118: fn_008a0118(c); return true;
    case 0x8a011f: fn_008a011f(c); return true;
    case 0x8a0121: fn_008a0121(c); return true;
    case 0x8a0129: fn_008a0129(c); return true;
    case 0x8a012c: fn_008a012c(c); return true;
    case 0x8a0135: fn_008a0135(c); return true;
    case 0x8a0141: fn_008a0141(c); return true;
    case 0x8a014a: fn_008a014a(c); return true;
    case 0x8a0152: fn_008a0152(c); return true;
    case 0x8a0167: fn_008a0167(c); return true;
    case 0x8a0175: fn_008a0175(c); return true;
    case 0x8a017d: fn_008a017d(c); return true;
    case 0x8a0185: fn_008a0185(c); return true;
    case 0x8a0192: fn_008a0192(c); return true;
    case 0x8a0198: fn_008a0198(c); return true;
    case 0x8a01a2: fn_008a01a2(c); return true;
    case 0x8a01aa: fn_008a01aa(c); return true;
    case 0x8a01af: fn_008a01af(c); return true;
    case 0x8a01b4: fn_008a01b4(c); return true;
    case 0x8a01c0: fn_008a01c0(c); return true;
    case 0x8a0240: fn_008a0240(c); return true;
    case 0x8a024a: fn_008a024a(c); return true;
    case 0x8a0258: fn_008a0258(c); return true;
    case 0x8a026b: fn_008a026b(c); return true;
    case 0x8a027d: fn_008a027d(c); return true;
    case 0x8a0293: fn_008a0293(c); return true;
    case 0x8a029f: fn_008a029f(c); return true;
    case 0x8a02a3: fn_008a02a3(c); return true;
    case 0x8a02ad: fn_008a02ad(c); return true;
    case 0x8a02b1: fn_008a02b1(c); return true;
    case 0x8a02b5: fn_008a02b5(c); return true;
    case 0x8a02bd: fn_008a02bd(c); return true;
    case 0x8a02c7: fn_008a02c7(c); return true;
    case 0x8a02d1: fn_008a02d1(c); return true;
    case 0x8a02d3: fn_008a02d3(c); return true;
    case 0x8a02f3: fn_008a02f3(c); return true;
    case 0x8a0381: fn_008a0381(c); return true;
    case 0x8a0390: fn_008a0390(c); return true;
    case 0x8a039a: fn_008a039a(c); return true;
    case 0x8a03a8: fn_008a03a8(c); return true;
    case 0x8a03bb: fn_008a03bb(c); return true;
    case 0x8a03d1: fn_008a03d1(c); return true;
    case 0x8a03ea: fn_008a03ea(c); return true;
    case 0x8a03f6: fn_008a03f6(c); return true;
    case 0x8a03fa: fn_008a03fa(c); return true;
    case 0x8a0404: fn_008a0404(c); return true;
    case 0x8a0408: fn_008a0408(c); return true;
    case 0x8a040c: fn_008a040c(c); return true;
    case 0x8a0414: fn_008a0414(c); return true;
    case 0x8a041e: fn_008a041e(c); return true;
    case 0x8a0428: fn_008a0428(c); return true;
    case 0x8a0448: fn_008a0448(c); return true;
    case 0x8a0454: fn_008a0454(c); return true;
    case 0x8a045b: fn_008a045b(c); return true;
    case 0x8a0470: fn_008a0470(c); return true;
    case 0x8a047a: fn_008a047a(c); return true;
    case 0x8a0488: fn_008a0488(c); return true;
    case 0x8a049b: fn_008a049b(c); return true;
    case 0x8a04ae: fn_008a04ae(c); return true;
    case 0x8a04c7: fn_008a04c7(c); return true;
    case 0x8a04d3: fn_008a04d3(c); return true;
    case 0x8a04d7: fn_008a04d7(c); return true;
    case 0x8a04e1: fn_008a04e1(c); return true;
    case 0x8a04e5: fn_008a04e5(c); return true;
    case 0x8a04e9: fn_008a04e9(c); return true;
    case 0x8a04f1: fn_008a04f1(c); return true;
    case 0x8a04fb: fn_008a04fb(c); return true;
    case 0x8a0505: fn_008a0505(c); return true;
    case 0x8a0507: fn_008a0507(c); return true;
    case 0x8a0527: fn_008a0527(c); return true;
    case 0x8a0533: fn_008a0533(c); return true;
    case 0x8a0540: fn_008a0540(c); return true;
    case 0x8a0566: fn_008a0566(c); return true;
    case 0x8a057a: fn_008a057a(c); return true;
    case 0x8a057e: fn_008a057e(c); return true;
    case 0x8a0583: fn_008a0583(c); return true;
    case 0x8a0588: fn_008a0588(c); return true;
    case 0x8a0591: fn_008a0591(c); return true;
    case 0x8a0594: fn_008a0594(c); return true;
    case 0x8a05a4: fn_008a05a4(c); return true;
    case 0x8a05b5: fn_008a05b5(c); return true;
    case 0x8a05ba: fn_008a05ba(c); return true;
    case 0x8a05c4: fn_008a05c4(c); return true;
    case 0x8a05dc: fn_008a05dc(c); return true;
    case 0x8a05ea: fn_008a05ea(c); return true;
    case 0x8a05fb: fn_008a05fb(c); return true;
    case 0x8a0605: fn_008a0605(c); return true;
    case 0x8a060a: fn_008a060a(c); return true;
    case 0x8a060d: fn_008a060d(c); return true;
    case 0x8a061b: fn_008a061b(c); return true;
    case 0x8a0625: fn_008a0625(c); return true;
    case 0x8a062a: fn_008a062a(c); return true;
    case 0x8a062d: fn_008a062d(c); return true;
    case 0x8a063b: fn_008a063b(c); return true;
    case 0x8a0645: fn_008a0645(c); return true;
    case 0x8a064a: fn_008a064a(c); return true;
    case 0x8a064d: fn_008a064d(c); return true;
    case 0x8a065b: fn_008a065b(c); return true;
    case 0x8a0665: fn_008a0665(c); return true;
    case 0x8a066a: fn_008a066a(c); return true;
    case 0x8a066d: fn_008a066d(c); return true;
    case 0x8a067b: fn_008a067b(c); return true;
    case 0x8a0685: fn_008a0685(c); return true;
    case 0x8a068a: fn_008a068a(c); return true;
    case 0x8a068d: fn_008a068d(c); return true;
    case 0x8a069e: fn_008a069e(c); return true;
    case 0x8a06a8: fn_008a06a8(c); return true;
    case 0x8a06b8: fn_008a06b8(c); return true;
    case 0x8a06c9: fn_008a06c9(c); return true;
    case 0x8a06ce: fn_008a06ce(c); return true;
    case 0x8a06f0: fn_008a06f0(c); return true;
    case 0x8a0702: fn_008a0702(c); return true;
    case 0x8a0709: fn_008a0709(c); return true;
    case 0x8a0718: fn_008a0718(c); return true;
    case 0x8a0727: fn_008a0727(c); return true;
    case 0x8a0729: fn_008a0729(c); return true;
    case 0x8a0738: fn_008a0738(c); return true;
    case 0x8a0747: fn_008a0747(c); return true;
    case 0x8a0749: fn_008a0749(c); return true;
    case 0x8a0758: fn_008a0758(c); return true;
    case 0x8a0767: fn_008a0767(c); return true;
    case 0x8a0769: fn_008a0769(c); return true;
    case 0x8a0778: fn_008a0778(c); return true;
    case 0x8a0787: fn_008a0787(c); return true;
    case 0x8a0789: fn_008a0789(c); return true;
    case 0x8a0798: fn_008a0798(c); return true;
    case 0x8a07a7: fn_008a07a7(c); return true;
    default: return false;
    }
}
