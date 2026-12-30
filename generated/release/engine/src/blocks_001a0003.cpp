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
__attribute__((noinline)) void fn_005a0003(X86 *RECOMP_CTX c) {
    {   /* 005a0003 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005a0006 MOV ECX,EAX */
    {   /* 005a0008 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a000du);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5a0008u; recomp_jump(c, 0x5a000du); return;
}
__attribute__((noinline)) void fn_005a000d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005a000d MOV ESI,EAX */
    {   /* 005a000f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5a0011u; recomp_jump(c, 0x5a006fu); return; }  /* 005a0011 JE 0x5a006f */
    c->eip = 0x5a0011u; recomp_jump(c, 0x5a0013u); return;
}
__attribute__((noinline)) void fn_005a0013(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4cu));  /* 005a0013 MOV EAX,dword ptr [ESI + 0x4c] */
    {   /* 005a0016 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5a0018u; recomp_jump(c, 0x5a0036u); return; }  /* 005a0018 JNE 0x5a0036 */
    c->eip = 0x5a0018u; recomp_jump(c, 0x5a001au); return;
}
__attribute__((noinline)) void fn_005a001a(X86 *RECOMP_CTX c) {
    {   /* 005a001a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a001b PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0020 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0021 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0x64u), (uint8_t)((uint8_t)c->r[0]));  /* 005a0022 MOV byte ptr [ESI + 0x64],AL */
    c->r[0] = rd32(0xadf190u);  /* 005a0025 MOV EAX,dword ptr [0xadf190] */
    {   /* 005a002a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a002b CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0030u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5a002bu; recomp_jump(c, 0x5a0030u); return;
}
__attribute__((noinline)) void fn_005a0030(X86 *RECOMP_CTX c) {
    {   /* 005a0030 ADD ESP,0x14 */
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
    {   /* 005a0033 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005a0034 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005a0035 RET */
}
__attribute__((noinline)) void fn_005a0036(X86 *RECOMP_CTX c) {
    {   /* 005a0036 CMP BL,0x2 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5a0039u; recomp_jump(c, 0x5a005au); return; }  /* 005a0039 JE 0x5a005a */
    c->eip = 0x5a0039u; recomp_jump(c, 0x5a003bu); return;
}
__attribute__((noinline)) void fn_005a003b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005a003b MOV ECX,dword ptr [0xad7800] */
    {   /* 005a0041 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0043 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0045 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0046 CALL 0x45ea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a004bu);
        recomp_call(c, 0x45ea00u);
    }
    c->eip = 0x5a0046u; recomp_jump(c, 0x5a004bu); return;
}
__attribute__((noinline)) void fn_005a004b(X86 *RECOMP_CTX c) {
    {   /* 005a004b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5a004du; recomp_jump(c, 0x5a005au); return; }  /* 005a004d JE 0x5a005a */
    c->eip = 0x5a004du; recomp_jump(c, 0x5a004fu); return;
}
__attribute__((noinline)) void fn_005a004f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005a004f MOV ECX,dword ptr [0xad7800] */
    {   /* 005a0055 CALL 0x455400 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a005au);
        recomp_call(c, 0x455400u);
    }
    c->eip = 0x5a0055u; recomp_jump(c, 0x5a005au); return;
}
__attribute__((noinline)) void fn_005a005a(X86 *RECOMP_CTX c) {
    {   /* 005a005a PUSH 0x40e */
        uint32_t v_ = 0x40eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a005f CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0064u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5a005fu; recomp_jump(c, 0x5a0064u); return;
}
__attribute__((noinline)) void fn_005a0064(X86 *RECOMP_CTX c) {
    {   /* 005a0064 ADD ESP,0x4 */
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
    {   /* 005a0067 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5a0069u; recomp_jump(c, 0x5a006fu); return; }  /* 005a0069 JE 0x5a006f */
    c->eip = 0x5a0069u; recomp_jump(c, 0x5a006bu); return;
}
__attribute__((noinline)) void fn_005a006b(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x64u), (uint8_t)(0x0u));  /* 005a006b MOV byte ptr [ESI + 0x64],0x0 */
    c->eip = 0x5a006bu; recomp_jump(c, 0x5a006fu); return;
}
__attribute__((noinline)) void fn_005a006f(X86 *RECOMP_CTX c) {
    {   /* 005a006f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005a0070 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005a0071 RET */
}
__attribute__((noinline)) void fn_005a0080(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x2cu));  /* 005a0080 MOV ECX,dword ptr [ECX + 0x2c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 005a0083 MOV dword ptr [ESP + 0x8],0x3f800000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa1u));  /* 005a008b MOV dword ptr [ESP + 0x4],0xfa1 */
    c->eip = 0x5a0093u; recomp_jump(c, 0x5800a0u); return;  /* 005a0093 JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_005a00a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005a00a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005a00a4 SUB ESP,0x8 */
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
    {   /* 005a00a7 CMP EAX,0x4 */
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
    {   /* 005a00aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005a00ab MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5a00adu; recomp_jump(c, 0x5a02b1u); return; }  /* 005a00ad JNE 0x5a02b1 */
    c->eip = 0x5a00adu; recomp_jump(c, 0x5a00b3u); return;
}
__attribute__((noinline)) void fn_005a00b3(X86 *RECOMP_CTX c) {
    {   /* 005a00b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a00b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a00b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a00b8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a00bdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5a00b8u; recomp_jump(c, 0x5a00bdu); return;
}
__attribute__((noinline)) void fn_005a00bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a00bd MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a00c0 ADD ESP,0x8 */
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
    {   /* 005a00c3 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005a00c8 MOV EDI,EAX */
    {   /* 005a00ca CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a00cfu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5a00cau; recomp_jump(c, 0x5a00cfu); return;
}
__attribute__((noinline)) void fn_005a00cf(X86 *RECOMP_CTX c) {
    {   /* 005a00cf FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a00d3 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a00d6 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a00db CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a00e0u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5a00dbu; recomp_jump(c, 0x5a00e0u); return;
}
__attribute__((noinline)) void fn_005a00e0(X86 *RECOMP_CTX c) {
    {   /* 005a00e0 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a00e4 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a00e9u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a00e4u; recomp_jump(c, 0x5a00e9u); return;
}
__attribute__((noinline)) void fn_005a00e9(X86 *RECOMP_CTX c) {
    {   /* 005a00e9 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a00ed CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a00f2u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a00edu; recomp_jump(c, 0x5a00f2u); return;
}
__attribute__((noinline)) void fn_005a00f2(X86 *RECOMP_CTX c) {
    {   /* 005a00f2 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005a00f8 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005a00fb FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005a00ff CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0104u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5a00ffu; recomp_jump(c, 0x5a0104u); return;
}
__attribute__((noinline)) void fn_005a0104(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a0104 MOV ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005a0107 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005a010b FILD dword ptr [ESP + 0x14] */
    {   /* 005a010f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0113 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0118u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5a0113u; recomp_jump(c, 0x5a0118u); return;
}
__attribute__((noinline)) void fn_005a0118(X86 *RECOMP_CTX c) {
    {   /* 005a0118 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a011c MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a011f PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0124 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0128 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a012du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5a0128u; recomp_jump(c, 0x5a012du); return;
}
__attribute__((noinline)) void fn_005a012d(X86 *RECOMP_CTX c) {
    {   /* 005a012d FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005a0131 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005a0137 FNSTSW AX */
    {   /* 005a0139 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5a013cu; recomp_jump(c, 0x5a019cu); return; }  /* 005a013c JNP 0x5a019c */
    c->eip = 0x5a013cu; recomp_jump(c, 0x5a013eu); return;
}
__attribute__((noinline)) void fn_005a013e(X86 *RECOMP_CTX c) {
    {   /* 005a013e CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0143u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a013eu; recomp_jump(c, 0x5a0143u); return;
}
__attribute__((noinline)) void fn_005a0143(X86 *RECOMP_CTX c) {
    {   /* 005a0143 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0147 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a014cu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a0147u; recomp_jump(c, 0x5a014cu); return;
}
__attribute__((noinline)) void fn_005a014c(X86 *RECOMP_CTX c) {
    {   /* 005a014c FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005a0152 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005a0155 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005a0159 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a015eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5a0159u; recomp_jump(c, 0x5a015eu); return;
}
__attribute__((noinline)) void fn_005a015e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a015e MOV ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005a0161 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005a0165 FILD dword ptr [ESP + 0x14] */
    {   /* 005a0169 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a016d CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0172u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5a016du; recomp_jump(c, 0x5a0172u); return;
}
__attribute__((noinline)) void fn_005a0172(X86 *RECOMP_CTX c) {
    {   /* 005a0172 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a0176 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a0179 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a017e FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0182 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0187u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5a0182u; recomp_jump(c, 0x5a0187u); return;
}
__attribute__((noinline)) void fn_005a0187(X86 *RECOMP_CTX c) {
    {   /* 005a0187 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005a018b FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005a0191 FNSTSW AX */
    {   /* 005a0193 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5a0196u; recomp_jump(c, 0x5a0253u); return; }  /* 005a0196 JP 0x5a0253 */
    c->eip = 0x5a0196u; recomp_jump(c, 0x5a019cu); return;
}
__attribute__((noinline)) void fn_005a019c(X86 *RECOMP_CTX c) {
    {   /* 005a019c CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a01a1u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a019cu; recomp_jump(c, 0x5a01a1u); return;
}
__attribute__((noinline)) void fn_005a01a1(X86 *RECOMP_CTX c) {
    {   /* 005a01a1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a01a5 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a01aau);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a01a5u; recomp_jump(c, 0x5a01aau); return;
}
__attribute__((noinline)) void fn_005a01aa(X86 *RECOMP_CTX c) {
    {   /* 005a01aa FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005a01b0 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005a01b3 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005a01b7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a01bcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5a01b7u; recomp_jump(c, 0x5a01bcu); return;
}
__attribute__((noinline)) void fn_005a01bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a01bc MOV ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005a01bf MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005a01c3 FILD dword ptr [ESP + 0x14] */
    {   /* 005a01c7 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a01cb CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a01d0u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5a01cbu; recomp_jump(c, 0x5a01d0u); return;
}
__attribute__((noinline)) void fn_005a01d0(X86 *RECOMP_CTX c) {
    {   /* 005a01d0 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a01d4 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a01d7 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a01dc FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a01e0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a01e5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5a01e0u; recomp_jump(c, 0x5a01e5u); return;
}
__attribute__((noinline)) void fn_005a01e5(X86 *RECOMP_CTX c) {
    {   /* 005a01e5 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005a01e9 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005a01ef FNSTSW AX */
    {   /* 005a01f1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5a01f4u; recomp_jump(c, 0x5a0200u); return; }  /* 005a01f4 JP 0x5a0200 */
    c->eip = 0x5a01f4u; recomp_jump(c, 0x5a01f6u); return;
}
__attribute__((noinline)) void fn_005a01f6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005a01f6 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5a01feu; recomp_jump(c, 0x5a025bu); return;  /* 005a01fe JMP 0x5a025b */
}
__attribute__((noinline)) void fn_005a0200(X86 *RECOMP_CTX c) {
    {   /* 005a0200 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0205u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a0200u; recomp_jump(c, 0x5a0205u); return;
}
__attribute__((noinline)) void fn_005a0205(X86 *RECOMP_CTX c) {
    {   /* 005a0205 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0209 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a020eu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5a0209u; recomp_jump(c, 0x5a020eu); return;
}
__attribute__((noinline)) void fn_005a020e(X86 *RECOMP_CTX c) {
    {   /* 005a020e FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005a0214 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005a0217 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005a021b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0220u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5a021bu; recomp_jump(c, 0x5a0220u); return;
}
__attribute__((noinline)) void fn_005a0220(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a0220 MOV ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005a0223 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005a0227 FILD dword ptr [ESP + 0x14] */
    {   /* 005a022b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a022f CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0234u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5a022fu; recomp_jump(c, 0x5a0234u); return;
}
__attribute__((noinline)) void fn_005a0234(X86 *RECOMP_CTX c) {
    {   /* 005a0234 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a0238 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a023b PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0240 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0244 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0249u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5a0244u; recomp_jump(c, 0x5a0249u); return;
}
__attribute__((noinline)) void fn_005a0249(X86 *RECOMP_CTX c) {
    {   /* 005a0249 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005a024d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5a0251u; recomp_jump(c, 0x5a025bu); return;  /* 005a0251 JMP 0x5a025b */
}
__attribute__((noinline)) void fn_005a0253(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 005a0253 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->eip = 0x5a0253u; recomp_jump(c, 0x5a025bu); return;
}
__attribute__((noinline)) void fn_005a025b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a025b MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a025e PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0263 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a0268 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a026du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5a0268u; recomp_jump(c, 0x5a026du); return;
}
__attribute__((noinline)) void fn_005a026d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005a026d FLD float ptr [ESP + 0xc] */
    {   /* 005a0271 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005a0275 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005a0279 FADD float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005a027d FADD float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005a0283 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0288u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5a0283u; recomp_jump(c, 0x5a0288u); return;
}
__attribute__((noinline)) void fn_005a0288(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005a0288 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005a028c FILD dword ptr [ESP + 0x14] */
    {   /* 005a0290 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a0291 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a0294 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005a0297 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a029c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a02a1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5a029cu; recomp_jump(c, 0x5a02a1u); return;
}
__attribute__((noinline)) void fn_005a02a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005a02a1 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005a02a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a02a6 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005a02ab CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a02b0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5a02abu; recomp_jump(c, 0x5a02b0u); return;
}
__attribute__((noinline)) void fn_005a02b0(X86 *RECOMP_CTX c) {
    {   /* 005a02b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5a02b0u; recomp_jump(c, 0x5a02b1u); return;
}
__attribute__((noinline)) void fn_005a02b1(X86 *RECOMP_CTX c) {
    {   /* 005a02b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005a02b2 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005a02b5 RET 0x8 */
}
bool unit_005a0003(X86* c, uint32_t va) {
    switch (va) {
    case 0x5a0003: fn_005a0003(c); return true;
    case 0x5a000d: fn_005a000d(c); return true;
    case 0x5a0013: fn_005a0013(c); return true;
    case 0x5a001a: fn_005a001a(c); return true;
    case 0x5a0030: fn_005a0030(c); return true;
    case 0x5a0036: fn_005a0036(c); return true;
    case 0x5a003b: fn_005a003b(c); return true;
    case 0x5a004b: fn_005a004b(c); return true;
    case 0x5a004f: fn_005a004f(c); return true;
    case 0x5a005a: fn_005a005a(c); return true;
    case 0x5a0064: fn_005a0064(c); return true;
    case 0x5a006b: fn_005a006b(c); return true;
    case 0x5a006f: fn_005a006f(c); return true;
    case 0x5a0080: fn_005a0080(c); return true;
    case 0x5a00a0: fn_005a00a0(c); return true;
    case 0x5a00b3: fn_005a00b3(c); return true;
    case 0x5a00bd: fn_005a00bd(c); return true;
    case 0x5a00cf: fn_005a00cf(c); return true;
    case 0x5a00e0: fn_005a00e0(c); return true;
    case 0x5a00e9: fn_005a00e9(c); return true;
    case 0x5a00f2: fn_005a00f2(c); return true;
    case 0x5a0104: fn_005a0104(c); return true;
    case 0x5a0118: fn_005a0118(c); return true;
    case 0x5a012d: fn_005a012d(c); return true;
    case 0x5a013e: fn_005a013e(c); return true;
    case 0x5a0143: fn_005a0143(c); return true;
    case 0x5a014c: fn_005a014c(c); return true;
    case 0x5a015e: fn_005a015e(c); return true;
    case 0x5a0172: fn_005a0172(c); return true;
    case 0x5a0187: fn_005a0187(c); return true;
    case 0x5a019c: fn_005a019c(c); return true;
    case 0x5a01a1: fn_005a01a1(c); return true;
    case 0x5a01aa: fn_005a01aa(c); return true;
    case 0x5a01bc: fn_005a01bc(c); return true;
    case 0x5a01d0: fn_005a01d0(c); return true;
    case 0x5a01e5: fn_005a01e5(c); return true;
    case 0x5a01f6: fn_005a01f6(c); return true;
    case 0x5a0200: fn_005a0200(c); return true;
    case 0x5a0205: fn_005a0205(c); return true;
    case 0x5a020e: fn_005a020e(c); return true;
    case 0x5a0220: fn_005a0220(c); return true;
    case 0x5a0234: fn_005a0234(c); return true;
    case 0x5a0249: fn_005a0249(c); return true;
    case 0x5a0253: fn_005a0253(c); return true;
    case 0x5a025b: fn_005a025b(c); return true;
    case 0x5a026d: fn_005a026d(c); return true;
    case 0x5a0288: fn_005a0288(c); return true;
    case 0x5a02a1: fn_005a02a1(c); return true;
    case 0x5a02b0: fn_005a02b0(c); return true;
    case 0x5a02b1: fn_005a02b1(c); return true;
    default: return false;
    }
}
