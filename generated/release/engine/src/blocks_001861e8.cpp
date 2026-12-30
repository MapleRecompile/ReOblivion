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
__attribute__((noinline)) void fn_005861e8(X86 *RECOMP_CTX c) {
    {   /* 005861e8 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5861edu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5861e8u; recomp_jump(c, 0x5861edu); return;
}
__attribute__((noinline)) void fn_005861ed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005861ed MOV ECX,EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005861ef MOV dword ptr [ESP + 0xc],EAX */
    {   /* 005861f3 CALL 0x57c850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5861f8u);
        recomp_call(c, 0x57c850u);
    }
    c->eip = 0x5861f3u; recomp_jump(c, 0x5861f8u); return;
}
__attribute__((noinline)) void fn_005861f8(X86 *RECOMP_CTX c) {
    {   /* 005861f8 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005861fc MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005861ff PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586204 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586209u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x586204u; recomp_jump(c, 0x586209u); return;
}
__attribute__((noinline)) void fn_00586209(X86 *RECOMP_CTX c) {
    {   /* 00586209 FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0058620d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 0058620e MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 00586211 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586214 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586219 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58621eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586219u; recomp_jump(c, 0x58621eu); return;
}
__attribute__((noinline)) void fn_0058621e(X86 *RECOMP_CTX c) {
    {   /* 0058621e PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586223 MOV ECX,EDI */
    {   /* 00586225 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58622au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x586225u; recomp_jump(c, 0x58622au); return;
}
__attribute__((noinline)) void fn_0058622a(X86 *RECOMP_CTX c) {
    {   /* 0058622a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 0058622b MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 0058622e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586231 PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586236 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58623bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586236u; recomp_jump(c, 0x58623bu); return;
}
__attribute__((noinline)) void fn_0058623b(X86 *RECOMP_CTX c) {
    {   /* 0058623b PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586240 MOV ECX,EDI */
    {   /* 00586242 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586247u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x586242u; recomp_jump(c, 0x586247u); return;
}
__attribute__((noinline)) void fn_00586247(X86 *RECOMP_CTX c) {
    {   /* 00586247 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 00586248 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 0058624b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058624e PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586253 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586258u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586253u; recomp_jump(c, 0x586258u); return;
}
__attribute__((noinline)) void fn_00586258(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00586258 FILD dword ptr [ESP + 0xc] */
    c->r[1] = c->r[7];  /* 0058625c MOV ECX,EDI */
    {   /* 0058625e FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586262 CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x586267u);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x586262u; recomp_jump(c, 0x586267u); return;
}
__attribute__((noinline)) void fn_00586267(X86 *RECOMP_CTX c) {
    {   /* 00586267 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0058626b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 0058626c MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 0058626f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586272 PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586277 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58627cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586277u; recomp_jump(c, 0x58627cu); return;
}
__attribute__((noinline)) void fn_0058627c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0058627c MOV ECX,EDI */
    {   /* 0058627e CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586283u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x58627eu; recomp_jump(c, 0x586283u); return;
}
__attribute__((noinline)) void fn_00586283(X86 *RECOMP_CTX c) {
    {   /* 00586283 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00586287 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 00586288 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 0058628b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058628e PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586293 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586298u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586293u; recomp_jump(c, 0x586298u); return;
}
__attribute__((noinline)) void fn_00586298(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 00586298 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 0058629b PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005862a0 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005862a5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5862aau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5862a5u; recomp_jump(c, 0x5862aau); return;
}
__attribute__((noinline)) void fn_005862aa(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[7]));  /* 005862aa MOV dword ptr [ESI + 0x90],EDI */
    c->eip = 0x5862aau; recomp_jump(c, 0x5862b0u); return;
}
__attribute__((noinline)) void fn_005862b0(X86 *RECOMP_CTX c) {
    {   /* 005862b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005862b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005862b2 RET 0x8 */
}
__attribute__((noinline)) void fn_005862b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005862b5 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005862b8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5862bau; recomp_jump(c, 0x5862b0u); return; }  /* 005862ba JE 0x5862b0 */
    c->eip = 0x5862bau; recomp_jump(c, 0x5862bcu); return;
}
__attribute__((noinline)) void fn_005862bc(X86 *RECOMP_CTX c) {
    {   /* 005862bc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005862bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 005862be MOV dword ptr [ESP + 0x8],0x3f800000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa1u));  /* 005862c6 MOV dword ptr [ESP + 0x4],0xfa1 */
    c->eip = 0x5862ceu; recomp_jump(c, 0x5800a0u); return;  /* 005862ce JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_005862e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x54u));  /* 005862e0 MOV ECX,dword ptr [ECX + 0x54] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 005862e3 MOV dword ptr [ESP + 0x8],0x3f800000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa1u));  /* 005862eb MOV dword ptr [ESP + 0x4],0xfa1 */
    c->eip = 0x5862f3u; recomp_jump(c, 0x5800a0u); return;  /* 005862f3 JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_00586300(X86 *RECOMP_CTX c) {
    {   /* 00586300 CMP dword ptr [ESP + 0x4],0xc */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586305 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00586306 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x586308u; recomp_jump(c, 0x5863b8u); return; }  /* 00586308 JNE 0x5863b8 */
    c->eip = 0x586308u; recomp_jump(c, 0x58630eu); return;
}
__attribute__((noinline)) void fn_0058630e(X86 *RECOMP_CTX c) {
    {   /* 0058630e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058630f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586311 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586313 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586318u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x586313u; recomp_jump(c, 0x586318u); return;
}
__attribute__((noinline)) void fn_00586318(X86 *RECOMP_CTX c) {
    {   /* 00586318 ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 0058631b MOV EDI,EAX */
    {   /* 0058631d CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x586322u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x58631du; recomp_jump(c, 0x586322u); return;
}
__attribute__((noinline)) void fn_00586322(X86 *RECOMP_CTX c) {
    {   /* 00586322 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586326 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x58632bu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x586326u; recomp_jump(c, 0x58632bu); return;
}
__attribute__((noinline)) void fn_0058632b(X86 *RECOMP_CTX c) {
    {   /* 0058632b FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00586331 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00586334 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00586338 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58633du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x586338u; recomp_jump(c, 0x58633du); return;
}
__attribute__((noinline)) void fn_0058633d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 0058633d MOV ECX,dword ptr [ESI + 0x64] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00586340 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00586344 FILD dword ptr [ESP + 0xc] */
    {   /* 00586348 FADD float ptr [ESI + 0x8c] */
        double v_ = (double)rdf32((c->r[6] + 0x8cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0058634e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586352 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586357u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x586352u; recomp_jump(c, 0x586357u); return;
}
__attribute__((noinline)) void fn_00586357(X86 *RECOMP_CTX c) {
    {   /* 00586357 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 0058635b MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 0058635e PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586363 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586367 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58636cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x586367u; recomp_jump(c, 0x58636cu); return;
}
__attribute__((noinline)) void fn_0058636c(X86 *RECOMP_CTX c) {
    {   /* 0058636c FDIVR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 00586370 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 00586373 PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586378 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058637d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586381 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586386u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586381u; recomp_jump(c, 0x586386u); return;
}
__attribute__((noinline)) void fn_00586386(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00586386 FLD float ptr [ESP + 0xc] */
    {   /* 0058638a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58638fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58638au; recomp_jump(c, 0x58638fu); return;
}
__attribute__((noinline)) void fn_0058638f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0058638f MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00586393 FILD dword ptr [ESP + 0xc] */
    {   /* 00586397 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 00586398 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 0058639b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058639e PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005863a3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5863a8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5863a3u; recomp_jump(c, 0x5863a8u); return;
}
__attribute__((noinline)) void fn_005863a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 005863a8 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 005863ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005863ad PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005863b2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5863b7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5863b2u; recomp_jump(c, 0x5863b7u); return;
}
__attribute__((noinline)) void fn_005863b7(X86 *RECOMP_CTX c) {
    {   /* 005863b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5863b7u; recomp_jump(c, 0x5863b8u); return;
}
__attribute__((noinline)) void fn_005863b8(X86 *RECOMP_CTX c) {
    {   /* 005863b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005863b9 RET 0x8 */
}
__attribute__((noinline)) void fn_005863c0(X86 *RECOMP_CTX c) {
    {   /* 005863c0 SUB ESP,0x8 */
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
    {   /* 005863c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005863c4 MOV EBX,ECX */
    {   /* 005863c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x60u));  /* 005863c7 MOV ESI,dword ptr [EBX + 0x60] */
    {   /* 005863ca TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005863cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x64u));  /* 005863cd MOV EDI,dword ptr [EBX + 0x64] */
    if (c->eflags_zf) { c->eip = 0x5863d0u; recomp_jump(c, 0x586480u); return; }  /* 005863d0 JE 0x586480 */
    c->eip = 0x5863d0u; recomp_jump(c, 0x5863d6u); return;
}
__attribute__((noinline)) void fn_005863d6(X86 *RECOMP_CTX c) {
    {   /* 005863d6 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005863db MOV ECX,ESI */
    {   /* 005863dd CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5863e2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5863ddu; recomp_jump(c, 0x5863e2u); return;
}
__attribute__((noinline)) void fn_005863e2(X86 *RECOMP_CTX c) {
    {   /* 005863e2 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5863e7u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5863e2u; recomp_jump(c, 0x5863e7u); return;
}
__attribute__((noinline)) void fn_005863e7(X86 *RECOMP_CTX c) {
    {   /* 005863e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005863e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005863eb MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005863ef CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5863f4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5863efu; recomp_jump(c, 0x5863f4u); return;
}
__attribute__((noinline)) void fn_005863f4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 005863f4 FLD float ptr [EAX + 0x38] */
    {   /* 005863f7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5863fcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5863f7u; recomp_jump(c, 0x5863fcu); return;
}
__attribute__((noinline)) void fn_005863fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005863fc MOV ECX,EAX */
    c->r[0] = 0x77777777u;  /* 005863fe MOV EAX,0x77777777 */
    imul32(c, (uint32_t)(c->r[1]));  /* 00586403 IMUL ECX */
    {   /* 00586405 SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x6u);  /* 00586407 SAR EDX,0x6 */
    c->r[0] = c->r[2];  /* 0058640a MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0058640c SHR EAX,0x1f */
    {   /* 0058640f ADD EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00586411 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 00586415 ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 00586418 MOV ECX,EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0058641a FILD dword ptr [ESP + 0x10] */
    {   /* 0058641e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586421 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586426 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58642bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586426u; recomp_jump(c, 0x58642bu); return;
}
__attribute__((noinline)) void fn_0058642b(X86 *RECOMP_CTX c) {
    {   /* 0058642b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058642d PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586432 MOV ECX,EDI */
    {   /* 00586434 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586439u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586434u; recomp_jump(c, 0x586439u); return;
}
__attribute__((noinline)) void fn_00586439(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 00586439 FILD dword ptr [ESP + 0x10] */
    {   /* 0058643d PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586442 MOV ECX,ESI */
    {   /* 00586444 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586448 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58644du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x586448u; recomp_jump(c, 0x58644du); return;
}
__attribute__((noinline)) void fn_0058644d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0058644d FLD float ptr [ESP + 0x10] */
    {   /* 00586451 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00586453 FNSTSW AX */
    {   /* 00586455 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x586458u; recomp_jump(c, 0x586480u); return; }  /* 00586458 JNP 0x586480 */
    c->eip = 0x586458u; recomp_jump(c, 0x58645au); return;
}
__attribute__((noinline)) void fn_0058645a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0058645a MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0058645e MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 00586462 MOV EDX,dword ptr [EBX] */
    {   /* 00586464 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586465 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00586466 MOV ECX,EBX */
    {   /* 00586468 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x58646bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x586468u; recomp_jump(c, 0x58646bu); return;
}
__attribute__((noinline)) void fn_0058646b(X86 *RECOMP_CTX c) {
    {   /* 0058646b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058646d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058646f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586471 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586476u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x586471u; recomp_jump(c, 0x586476u); return;
}
__attribute__((noinline)) void fn_00586476(X86 *RECOMP_CTX c) {
    {   /* 00586476 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 00586479 MOV ECX,EAX */
    {   /* 0058647b CALL 0x570ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586480u);
        recomp_call(c, 0x570ab0u);
    }
    c->eip = 0x58647bu; recomp_jump(c, 0x586480u); return;
}
__attribute__((noinline)) void fn_00586480(X86 *RECOMP_CTX c) {
    {   /* 00586480 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00586481 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00586482 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00586483 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00586486 RET 0x8 */
}
__attribute__((noinline)) void fn_00586490(X86 *RECOMP_CTX c) {
    {   /* 00586490 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00586491 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xa4u))) & 0xffu);  /* 00586493 MOV AL,byte ptr [ESI + 0xa4] */
    {   /* 00586499 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58649bu; recomp_jump(c, 0x5864afu); return; }  /* 0058649b JNE 0x5864af */
    c->eip = 0x58649bu; recomp_jump(c, 0x58649du); return;
}
__attribute__((noinline)) void fn_0058649d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058649d MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005864a0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864a5 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864aa CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864afu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5864aau; recomp_jump(c, 0x5864afu); return;
}
__attribute__((noinline)) void fn_005864af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005864af MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005864b2 PUSH 0xfd3 */
        uint32_t v_ = 0xfd3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864b7 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864bcu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5864b7u; recomp_jump(c, 0x5864bcu); return;
}
__attribute__((noinline)) void fn_005864bc(X86 *RECOMP_CTX c) {
    {   /* 005864bc CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864c1u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5864bcu; recomp_jump(c, 0x5864c1u); return;
}
__attribute__((noinline)) void fn_005864c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005864c1 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005864c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864c8 CALL 0x570f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864cdu);
        recomp_call(c, 0x570f70u);
    }
    c->eip = 0x5864c8u; recomp_jump(c, 0x5864cdu); return;
}
__attribute__((noinline)) void fn_005864cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005864cd MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005864d0 PUSH 0xfd4 */
        uint32_t v_ = 0xfd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864d5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864dau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5864d5u; recomp_jump(c, 0x5864dau); return;
}
__attribute__((noinline)) void fn_005864da(X86 *RECOMP_CTX c) {
    {   /* 005864da CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864dfu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5864dau; recomp_jump(c, 0x5864dfu); return;
}
__attribute__((noinline)) void fn_005864df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005864df MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005864e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864e6 CALL 0x577200 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864ebu);
        recomp_call(c, 0x577200u);
    }
    c->eip = 0x5864e6u; recomp_jump(c, 0x5864ebu); return;
}
__attribute__((noinline)) void fn_005864eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005864eb MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005864f1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005864f3 CALL 0x572600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5864f8u);
        recomp_call(c, 0x572600u);
    }
    c->eip = 0x5864f3u; recomp_jump(c, 0x5864f8u); return;
}
__attribute__((noinline)) void fn_005864f8(X86 *RECOMP_CTX c) {
    {   /* 005864f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005864f9 RET */
}
__attribute__((noinline)) void fn_00586500(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00586500 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00586504 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586506u; recomp_jump(c, 0x586558u); return; }  /* 00586506 JE 0x586558 */
    c->eip = 0x586506u; recomp_jump(c, 0x586508u); return;
}
__attribute__((noinline)) void fn_00586508(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xb0u));  /* 00586508 MOV EAX,dword ptr [ECX + 0xb0] */
    {   /* 0058650e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586510u; recomp_jump(c, 0x58651au); return; }  /* 00586510 JE 0x58651a */
    c->eip = 0x586510u; recomp_jump(c, 0x586512u); return;
}
__attribute__((noinline)) void fn_00586512(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00586512 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00586515 CMP EAX,dword ptr [EDX + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[2] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586518u; recomp_jump(c, 0x586550u); return; }  /* 00586518 JE 0x586550 */
    c->eip = 0x586518u; recomp_jump(c, 0x58651au); return;
}
__attribute__((noinline)) void fn_0058651a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xb4u));  /* 0058651a MOV EAX,dword ptr [ECX + 0xb4] */
    {   /* 00586520 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586522u; recomp_jump(c, 0x58652cu); return; }  /* 00586522 JE 0x58652c */
    c->eip = 0x586522u; recomp_jump(c, 0x586524u); return;
}
__attribute__((noinline)) void fn_00586524(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00586524 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00586527 CMP EAX,dword ptr [EDX + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[2] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58652au; recomp_jump(c, 0x586550u); return; }  /* 0058652a JE 0x586550 */
    c->eip = 0x58652au; recomp_jump(c, 0x58652cu); return;
}
__attribute__((noinline)) void fn_0058652c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xb8u));  /* 0058652c MOV EAX,dword ptr [ECX + 0xb8] */
    {   /* 00586532 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586534u; recomp_jump(c, 0x58653eu); return; }  /* 00586534 JE 0x58653e */
    c->eip = 0x586534u; recomp_jump(c, 0x586536u); return;
}
__attribute__((noinline)) void fn_00586536(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00586536 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00586539 CMP EAX,dword ptr [EDX + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[2] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58653cu; recomp_jump(c, 0x586550u); return; }  /* 0058653c JE 0x586550 */
    c->eip = 0x58653cu; recomp_jump(c, 0x58653eu); return;
}
__attribute__((noinline)) void fn_0058653e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xbcu));  /* 0058653e MOV ECX,dword ptr [ECX + 0xbc] */
    {   /* 00586544 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586546u; recomp_jump(c, 0x586558u); return; }  /* 00586546 JE 0x586558 */
    c->eip = 0x586546u; recomp_jump(c, 0x586548u); return;
}
__attribute__((noinline)) void fn_00586548(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00586548 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0058654b CMP ECX,dword ptr [EDX + 0x8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[2] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58654eu; recomp_jump(c, 0x586558u); return; }  /* 0058654e JNE 0x586558 */
    c->eip = 0x58654eu; recomp_jump(c, 0x586550u); return;
}
__attribute__((noinline)) void fn_00586550(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 00586550 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00586555 RET 0x4 */
}
__attribute__((noinline)) void fn_00586558(X86 *RECOMP_CTX c) {
    {   /* 00586558 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058655a RET 0x4 */
}
__attribute__((noinline)) void fn_00586560(X86 *RECOMP_CTX c) {
    {   /* 00586560 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586562 PUSH 0x9820be */
        uint32_t v_ = 0x9820beu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00586567 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0058656d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0058656e MOV dword ptr FS:[0x0],ESP */
    {   /* 00586575 SUB ESP,0x8 */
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
    {   /* 00586578 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586579 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058657a MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0058657c MOV dword ptr [ESP + 0x8],ESI */
    {   /* 00586580 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586585u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x586580u; recomp_jump(c, 0x586585u); return;
}
__attribute__((noinline)) void fn_00586585(X86 *RECOMP_CTX c) {
    {   /* 00586585 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa276f4u));  /* 00586587 MOV dword ptr [ESI],0xa276f4 */
    wr32((c->r[6] + 0xa8u), (uint32_t)(c->r[3]));  /* 0058658d MOV dword ptr [ESI + 0xa8],EBX */
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[3]));  /* 00586593 MOV dword ptr [ESI + 0xac],EBX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 00586599 MOV dword ptr [ESI + 0x28],EBX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 0058659c MOV dword ptr [ESI + 0x2c],EBX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0058659f MOV dword ptr [ESI + 0x30],EBX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[3]));  /* 005865a2 MOV dword ptr [ESI + 0x34],EBX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[3]));  /* 005865a5 MOV dword ptr [ESI + 0x38],EBX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 005865a8 MOV dword ptr [ESI + 0x3c],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[3]));  /* 005865ab MOV dword ptr [ESI + 0x40],EBX */
    wr32((c->r[6] + 0xb0u), (uint32_t)(c->r[3]));  /* 005865ae MOV dword ptr [ESI + 0xb0],EBX */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[3]));  /* 005865b4 MOV dword ptr [ESI + 0x68],EBX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 005865b7 MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0xb4u), (uint32_t)(c->r[3]));  /* 005865ba MOV dword ptr [ESI + 0xb4],EBX */
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[3]));  /* 005865c0 MOV dword ptr [ESI + 0x6c],EBX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[3]));  /* 005865c3 MOV dword ptr [ESI + 0x48],EBX */
    wr32((c->r[6] + 0xb8u), (uint32_t)(c->r[3]));  /* 005865c6 MOV dword ptr [ESI + 0xb8],EBX */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[3]));  /* 005865cc MOV dword ptr [ESI + 0x70],EBX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[3]));  /* 005865cf MOV dword ptr [ESI + 0x4c],EBX */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[3]));  /* 005865d2 MOV dword ptr [ESI + 0xbc],EBX */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[3]));  /* 005865d8 MOV dword ptr [ESI + 0x74],EBX */
    {   /* 005865db PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 005865e0 MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 005865e4 MOV dword ptr [ESI + 0x50],EBX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[3]));  /* 005865e7 MOV dword ptr [ESI + 0x54],EBX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 005865ea MOV dword ptr [ESI + 0x58],EBX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 005865ed MOV dword ptr [ESI + 0x5c],EBX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 005865f0 MOV dword ptr [ESI + 0x60],EBX */
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[3]));  /* 005865f3 MOV dword ptr [ESI + 0x64],EBX */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[3]));  /* 005865f6 MOV dword ptr [ESI + 0x78],EBX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[3]));  /* 005865f9 MOV dword ptr [ESI + 0x7c],EBX */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[3]));  /* 005865fc MOV dword ptr [ESI + 0x80],EBX */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[3]));  /* 00586602 MOV dword ptr [ESI + 0x84],EBX */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[3]));  /* 00586608 MOV dword ptr [ESI + 0x90],EBX */
    wr8((c->r[6] + 0xa6u), (uint8_t)(0xffu));  /* 0058660e MOV byte ptr [ESI + 0xa6],0xff */
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[3]));  /* 00586615 MOV dword ptr [ESI + 0x8c],EBX */
    {   /* 0058661b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586620u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58661bu; recomp_jump(c, 0x586620u); return;
}
__attribute__((noinline)) void fn_00586620(X86 *RECOMP_CTX c) {
    {   /* 00586620 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00586623 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00586627 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 00586629 MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x58662eu; recomp_jump(c, 0x586639u); return; }  /* 0058662e JE 0x586639 */
    c->eip = 0x58662eu; recomp_jump(c, 0x586630u); return;
}
__attribute__((noinline)) void fn_00586630(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00586630 MOV ECX,EAX */
    {   /* 00586632 CALL 0x412650 */
        c->r[4] -= 4; wr32(c->r[4], 0x586637u);
        recomp_call(c, 0x412650u);
    }
    c->eip = 0x586632u; recomp_jump(c, 0x586637u); return;
}
__attribute__((noinline)) void fn_00586637(X86 *RECOMP_CTX c) {
    c->eip = 0x586637u; recomp_jump(c, 0x58663bu); return;  /* 00586637 JMP 0x58663b */
}
__attribute__((noinline)) void fn_00586639(X86 *RECOMP_CTX c) {
    {   /* 00586639 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x586639u; recomp_jump(c, 0x58663bu); return;
}
__attribute__((noinline)) void fn_0058663b(X86 *RECOMP_CTX c) {
    {   /* 0058663b PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)((uint8_t)c->r[3]));  /* 0058663d MOV byte ptr [ESP + 0x1c],BL */
    wr32((c->r[6] + 0x94u), (uint32_t)(c->r[0]));  /* 00586641 MOV dword ptr [ESI + 0x94],EAX */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[3]));  /* 00586647 MOV dword ptr [ESI + 0x88],EBX */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[3]));  /* 0058664d MOV dword ptr [ESI + 0x98],EBX */
    wr32((c->r[6] + 0x9cu), (uint32_t)(c->r[3]));  /* 00586653 MOV dword ptr [ESI + 0x9c],EBX */
    wr8((c->r[6] + 0xa4u), (uint8_t)((uint8_t)c->r[3]));  /* 00586659 MOV byte ptr [ESI + 0xa4],BL */
    {   /* 0058665f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586664u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58665fu; recomp_jump(c, 0x586664u); return;
}
__attribute__((noinline)) void fn_00586664(X86 *RECOMP_CTX c) {
    {   /* 00586664 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00586667 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0058666b CMP EAX,EBX */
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
    wr8((c->r[4] + 0x18u), (uint8_t)(0x2u));  /* 0058666d MOV byte ptr [ESP + 0x18],0x2 */
    if (c->eflags_zf) { c->eip = 0x586672u; recomp_jump(c, 0x586694u); return; }  /* 00586672 JE 0x586694 */
    c->eip = 0x586672u; recomp_jump(c, 0x586674u); return;
}
__attribute__((noinline)) void fn_00586674(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00586674 MOV ECX,EAX */
    {   /* 00586676 CALL 0x575010 */
        c->r[4] -= 4; wr32(c->r[4], 0x58667bu);
        recomp_call(c, 0x575010u);
    }
    c->eip = 0x586676u; recomp_jump(c, 0x58667bu); return;
}
__attribute__((noinline)) void fn_0058667b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xa0u), (uint32_t)(c->r[0]));  /* 0058667b MOV dword ptr [ESI + 0xa0],EAX */
    c->r[0] = c->r[6];  /* 00586681 MOV EAX,ESI */
    {   /* 00586683 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00586684 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00586685 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00586689 MOV dword ptr FS:[0x0],ECX */
    {   /* 00586690 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586693 RET */
}
__attribute__((noinline)) void fn_00586694(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00586694 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0xa0u), (uint32_t)(c->r[3]));  /* 00586698 MOV dword ptr [ESI + 0xa0],EBX */
    c->r[0] = c->r[6];  /* 0058669e MOV EAX,ESI */
    {   /* 005866a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005866a1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005866a2 MOV dword ptr FS:[0x0],ECX */
    {   /* 005866a9 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005866ac RET */
}
__attribute__((noinline)) void fn_005866b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x410u;  /* 005866b0 MOV EAX,0x410 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005866b5 RET */
}
__attribute__((noinline)) void fn_005866c0(X86 *RECOMP_CTX c) {
    {   /* 005866c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005866c2 PUSH 0x9820d8 */
        uint32_t v_ = 0x9820d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005866c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005866cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005866ce MOV dword ptr FS:[0x0],ESP */
    {   /* 005866d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005866d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005866d7 MOV ESI,ECX */
    {   /* 005866d9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 005866da MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa276f4u));  /* 005866de MOV dword ptr [ESI],0xa276f4 */
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005866e4 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005866ea TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005866ec MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x5866f4u; recomp_jump(c, 0x5866fdu); return; }  /* 005866f4 JE 0x5866fd */
    c->eip = 0x5866f4u; recomp_jump(c, 0x5866f6u); return;
}
__attribute__((noinline)) void fn_005866f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005866f6 MOV EAX,dword ptr [ECX] */
    {   /* 005866f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005866fa CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5866fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5866fau; recomp_jump(c, 0x5866fdu); return;
}
__attribute__((noinline)) void fn_005866fd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xa0u));  /* 005866fd MOV EDI,dword ptr [ESI + 0xa0] */
    {   /* 00586703 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586705u; recomp_jump(c, 0x586717u); return; }  /* 00586705 JE 0x586717 */
    c->eip = 0x586705u; recomp_jump(c, 0x586707u); return;
}
__attribute__((noinline)) void fn_00586707(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00586707 MOV ECX,EDI */
    {   /* 00586709 CALL 0x575050 */
        c->r[4] -= 4; wr32(c->r[4], 0x58670eu);
        recomp_call(c, 0x575050u);
    }
    c->eip = 0x586709u; recomp_jump(c, 0x58670eu); return;
}
__attribute__((noinline)) void fn_0058670e(X86 *RECOMP_CTX c) {
    {   /* 0058670e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058670f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586714u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58670fu; recomp_jump(c, 0x586714u); return;
}
__attribute__((noinline)) void fn_00586714(X86 *RECOMP_CTX c) {
    {   /* 00586714 ADD ESP,0x4 */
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
    c->eip = 0x586714u; recomp_jump(c, 0x586717u); return;
}
__attribute__((noinline)) void fn_00586717(X86 *RECOMP_CTX c) {
    {   /* 00586717 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586718 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0xb0u);  /* 00586719 LEA EBX,dword ptr [ESI + 0xb0] */
    c->r[5] = 0x4u;  /* 0058671f MOV EBP,0x4 */
    c->eip = 0x58671fu; recomp_jump(c, 0x586724u); return;
}
__attribute__((noinline)) void fn_00586724(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 00586724 MOV EDI,dword ptr [EBX] */
    {   /* 00586726 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586728u; recomp_jump(c, 0x58673au); return; }  /* 00586728 JE 0x58673a */
    c->eip = 0x586728u; recomp_jump(c, 0x58672au); return;
}
__attribute__((noinline)) void fn_0058672a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0058672a MOV ECX,EDI */
    {   /* 0058672c CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586731u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x58672cu; recomp_jump(c, 0x586731u); return;
}
__attribute__((noinline)) void fn_00586731(X86 *RECOMP_CTX c) {
    {   /* 00586731 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586732 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586737u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x586732u; recomp_jump(c, 0x586737u); return;
}
__attribute__((noinline)) void fn_00586737(X86 *RECOMP_CTX c) {
    {   /* 00586737 ADD ESP,0x4 */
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
    c->eip = 0x586737u; recomp_jump(c, 0x58673au); return;
}
__attribute__((noinline)) void fn_0058673a(X86 *RECOMP_CTX c) {
    {   /* 0058673a ADD EBX,0x4 */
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
    {   /* 0058673d DEC EBP */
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
    if (!c->eflags_zf) { c->eip = 0x58673eu; recomp_jump(c, 0x586724u); return; }  /* 0058673e JNE 0x586724 */
    c->eip = 0x58673eu; recomp_jump(c, 0x586740u); return;
}
__attribute__((noinline)) void fn_00586740(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xacu));  /* 00586740 MOV EAX,dword ptr [ESI + 0xac] */
    {   /* 00586746 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586748 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00586749 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x58674au; recomp_jump(c, 0x58676eu); return; }  /* 0058674a JE 0x58676e */
    c->eip = 0x58674au; recomp_jump(c, 0x58674cu); return;
}
__attribute__((noinline)) void fn_0058674c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0058674c LEA ESP,dword ptr [ESP] */
    c->eip = 0x58674cu; recomp_jump(c, 0x586750u); return;
}
__attribute__((noinline)) void fn_00586750(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xacu));  /* 00586750 MOV EAX,dword ptr [ESI + 0xac] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 00586756 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 00586759 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058675a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58675fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58675au; recomp_jump(c, 0x58675fu); return;
}
__attribute__((noinline)) void fn_0058675f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0058675f MOV EAX,EDI */
    {   /* 00586761 ADD ESP,0x4 */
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
    {   /* 00586764 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[7]));  /* 00586766 MOV dword ptr [ESI + 0xac],EDI */
    if (!c->eflags_zf) { c->eip = 0x58676cu; recomp_jump(c, 0x586750u); return; }  /* 0058676c JNE 0x586750 */
    c->eip = 0x58676cu; recomp_jump(c, 0x58676eu); return;
}
__attribute__((noinline)) void fn_0058676e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0058676e MOV ECX,ESI */
    wr32((c->r[6] + 0xa8u), (uint32_t)(0x0u));  /* 00586770 MOV dword ptr [ESI + 0xa8],0x0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0058677a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 00586782 CALL 0x578930 */
        c->r[4] -= 4; wr32(c->r[4], 0x586787u);
        recomp_call(c, 0x578930u);
    }
    c->eip = 0x586782u; recomp_jump(c, 0x586787u); return;
}
__attribute__((noinline)) void fn_00586787(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00586787 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0058678b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058678c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0058678d MOV dword ptr FS:[0x0],ECX */
    {   /* 00586794 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586797 RET */
}
__attribute__((noinline)) void fn_005867a0(X86 *RECOMP_CTX c) {
    {   /* 005867a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005867a1 MOV ESI,ECX */
    {   /* 005867a3 CALL 0x5866c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5867a8u);
        recomp_call(c, 0x5866c0u);
    }
    c->eip = 0x5867a3u; recomp_jump(c, 0x5867a8u); return;
}
__attribute__((noinline)) void fn_005867a8(X86 *RECOMP_CTX c) {
    {   /* 005867a8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5867adu; recomp_jump(c, 0x5867b8u); return; }  /* 005867ad JE 0x5867b8 */
    c->eip = 0x5867adu; recomp_jump(c, 0x5867afu); return;
}
__attribute__((noinline)) void fn_005867af(X86 *RECOMP_CTX c) {
    {   /* 005867af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005867b0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5867b5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5867b0u; recomp_jump(c, 0x5867b5u); return;
}
__attribute__((noinline)) void fn_005867b5(X86 *RECOMP_CTX c) {
    {   /* 005867b5 ADD ESP,0x4 */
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
    c->eip = 0x5867b5u; recomp_jump(c, 0x5867b8u); return;
}
__attribute__((noinline)) void fn_005867b8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005867b8 MOV EAX,ESI */
    {   /* 005867ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005867bb RET 0x4 */
}
__attribute__((noinline)) void fn_005867c0(X86 *RECOMP_CTX c) {
    {   /* 005867c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005867c1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005867c3 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005867c9 CALL 0x5752d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5867ceu);
        recomp_call(c, 0x5752d0u);
    }
    c->eip = 0x5867c9u; recomp_jump(c, 0x5867ceu); return;
}
__attribute__((noinline)) void fn_005867ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005867ce MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005867d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005867d2 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005867d7 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5867dcu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5867d7u; recomp_jump(c, 0x5867dcu); return;
}
__attribute__((noinline)) void fn_005867dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005867dc MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005867e2 CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5867e7u);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x5867e2u; recomp_jump(c, 0x5867e7u); return;
}
__attribute__((noinline)) void fn_005867e7(X86 *RECOMP_CTX c) {
    {   /* 005867e7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5867e9u; recomp_jump(c, 0x5868bdu); return; }  /* 005867e9 JNE 0x5868bd */
    c->eip = 0x5867e9u; recomp_jump(c, 0x5867efu); return;
}
__attribute__((noinline)) void fn_005867ef(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xa4u))) & 0xffu);  /* 005867ef MOV AL,byte ptr [ESI + 0xa4] */
    {   /* 005867f5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5867f7u; recomp_jump(c, 0x5868bdu); return; }  /* 005867f7 JE 0x5868bd */
    c->eip = 0x5867f7u; recomp_jump(c, 0x5867fdu); return;
}
__attribute__((noinline)) void fn_005867fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005867fd MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586803 CALL 0x61bb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x586808u);
        recomp_call(c, 0x61bb20u);
    }
    c->eip = 0x586803u; recomp_jump(c, 0x586808u); return;
}
__attribute__((noinline)) void fn_00586808(X86 *RECOMP_CTX c) {
    {   /* 00586808 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58680au; recomp_jump(c, 0x58682au); return; }  /* 0058680a JE 0x58682a */
    c->eip = 0x58680au; recomp_jump(c, 0x58680cu); return;
}
__attribute__((noinline)) void fn_0058680c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 0058680c MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586812 CALL 0x61bb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x586817u);
        recomp_call(c, 0x61bb20u);
    }
    c->eip = 0x586812u; recomp_jump(c, 0x586817u); return;
}
__attribute__((noinline)) void fn_00586817(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 00586817 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 0058681d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058681f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586820 ADD ECX,0x28 */
        uint32_t a_ = c->r[1], b_ = 0x28u;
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
    {   /* 00586823 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x586828u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x586823u; recomp_jump(c, 0x586828u); return;
}
__attribute__((noinline)) void fn_00586828(X86 *RECOMP_CTX c) {
    {   /* 00586828 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586829 RET */
}
__attribute__((noinline)) void fn_0058682a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x94u));  /* 0058682a MOV EDX,dword ptr [ESI + 0x94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x2cu))) & 0xffffu);  /* 00586830 MOV AX,word ptr [EDX + 0x2c] */
    {   /* 00586834 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586838u; recomp_jump(c, 0x58684du); return; }  /* 00586838 JNE 0x58684d */
    c->eip = 0x586838u; recomp_jump(c, 0x58683au); return;
}
__attribute__((noinline)) void fn_0058683a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 0058683a MOV EAX,dword ptr [EDX + 0x28] */
    {   /* 0058683d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x1u);  /* 0058683e LEA EDI,dword ptr [EAX + 0x1] */
    c->eip = 0x58683eu; recomp_jump(c, 0x586841u); return;
}
__attribute__((noinline)) void fn_00586841(X86 *RECOMP_CTX c) {
L_00586841: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00586841 MOV CL,byte ptr [EAX] */
    {   /* 00586843 INC EAX */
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
    {   /* 00586844 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00586841u); }  /* 00586846 JNE 0x586841 */
    c->eip = 0x586846u; recomp_jump(c, 0x586848u); return;
}
__attribute__((noinline)) void fn_00586848(X86 *RECOMP_CTX c) {
    {   /* 00586848 SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 0058684a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x58684bu; recomp_jump(c, 0x586850u); return;  /* 0058684b JMP 0x586850 */
}
__attribute__((noinline)) void fn_0058684d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0058684d MOVZX EAX,AX */
    c->eip = 0x58684du; recomp_jump(c, 0x586850u); return;
}
__attribute__((noinline)) void fn_00586850(X86 *RECOMP_CTX c) {
    {   /* 00586850 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586852u; recomp_jump(c, 0x586891u); return; }  /* 00586852 JE 0x586891 */
    c->eip = 0x586852u; recomp_jump(c, 0x586854u); return;
}
__attribute__((noinline)) void fn_00586854(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 00586854 MOV EAX,dword ptr [EDX + 0x28] */
    {   /* 00586857 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586859u; recomp_jump(c, 0x586860u); return; }  /* 00586859 JNE 0x586860 */
    c->eip = 0x586859u; recomp_jump(c, 0x58685bu); return;
}
__attribute__((noinline)) void fn_0058685b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0058685b MOV EAX,0x9eb416 */
    c->eip = 0x58685bu; recomp_jump(c, 0x586860u); return;
}
__attribute__((noinline)) void fn_00586860(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586860 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586866 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586867 CALL 0x5750b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58686cu);
        recomp_call(c, 0x5750b0u);
    }
    c->eip = 0x586867u; recomp_jump(c, 0x58686cu); return;
}
__attribute__((noinline)) void fn_0058686c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x94u));  /* 0058686c MOV EAX,dword ptr [ESI + 0x94] */
    {   /* 00586872 ADD EAX,0x24 */
        uint32_t a_ = c->r[0], b_ = 0x24u;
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
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00586875 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00586878 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58687au; recomp_jump(c, 0x586881u); return; }  /* 0058687a JNE 0x586881 */
    c->eip = 0x58687au; recomp_jump(c, 0x58687cu); return;
}
__attribute__((noinline)) void fn_0058687c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0058687c MOV EAX,0x9eb416 */
    c->eip = 0x58687cu; recomp_jump(c, 0x586881u); return;
}
__attribute__((noinline)) void fn_00586881(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00586881 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 00586884 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586885 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058688a CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58688fu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x58688au; recomp_jump(c, 0x58688fu); return;
}
__attribute__((noinline)) void fn_0058688f(X86 *RECOMP_CTX c) {
    {   /* 0058688f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586890 RET */
}
__attribute__((noinline)) void fn_00586891(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf030u);  /* 00586891 MOV EAX,dword ptr [0xadf030] */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586896 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 0058689c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058689d CALL 0x5750b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5868a2u);
        recomp_call(c, 0x5750b0u);
    }
    c->eip = 0x58689du; recomp_jump(c, 0x5868a2u); return;
}
__attribute__((noinline)) void fn_005868a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf030u);  /* 005868a2 MOV ECX,dword ptr [0xadf030] */
    {   /* 005868a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005868a9 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005868ac PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005868b1 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5868b6u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5868b1u; recomp_jump(c, 0x5868b6u); return;
}
__attribute__((noinline)) void fn_005868b6(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0xa4u), (uint8_t)(0x0u));  /* 005868b6 MOV byte ptr [ESI + 0xa4],0x0 */
    c->eip = 0x5868b6u; recomp_jump(c, 0x5868bdu); return;
}
__attribute__((noinline)) void fn_005868bd(X86 *RECOMP_CTX c) {
    {   /* 005868bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005868be RET */
}
__attribute__((noinline)) void fn_005868c0(X86 *RECOMP_CTX c) {
    {   /* 005868c0 SUB ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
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
    c->r[0] = rd32(0xad3404u);  /* 005868c6 MOV EAX,dword ptr [0xad3404] */
    {   /* 005868cb PUSH 0x410 */
        uint32_t v_ = 0x410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[0]));  /* 005868d0 MOV dword ptr [ESP + 0x110],EAX */
    {   /* 005868d7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5868dcu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5868d7u; recomp_jump(c, 0x5868dcu); return;
}
__attribute__((noinline)) void fn_005868dc(X86 *RECOMP_CTX c) {
    {   /* 005868dc ADD ESP,0x4 */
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
    {   /* 005868df TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5868e1u; recomp_jump(c, 0x5868ebu); return; }  /* 005868e1 JE 0x5868eb */
    c->eip = 0x5868e1u; recomp_jump(c, 0x5868e3u); return;
}
__attribute__((noinline)) void fn_005868e3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005868e3 MOV EDX,dword ptr [EAX] */
    {   /* 005868e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005868e7 MOV ECX,EAX */
    {   /* 005868e9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5868ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5868e9u; recomp_jump(c, 0x5868ebu); return;
}
__attribute__((noinline)) void fn_005868eb(X86 *RECOMP_CTX c) {
    {   /* 005868eb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005868ec PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005868ed PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005868ee PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005868f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005868f2 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5868f7u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5868f2u; recomp_jump(c, 0x5868f7u); return;
}
__attribute__((noinline)) void fn_005868f7(X86 *RECOMP_CTX c) {
    {   /* 005868f7 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005868fa MOV ESI,EAX */
    {   /* 005868fc CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x586901u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5868fcu; recomp_jump(c, 0x586901u); return;
}
__attribute__((noinline)) void fn_00586901(X86 *RECOMP_CTX c) {
    {   /* 00586901 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 00586905 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 00586908 PUSH 0xa260d8 */
        uint32_t v_ = 0xa260d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058690d CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586912u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x58690du; recomp_jump(c, 0x586912u); return;
}
__attribute__((noinline)) void fn_00586912(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00586912 MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 00586914 MOV ECX,EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 00586916 MOV dword ptr [ESP + 0xc],EDI */
    {   /* 0058691a CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58691fu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x58691au; recomp_jump(c, 0x58691fu); return;
}
__attribute__((noinline)) void fn_0058691f(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0058691f MOV EBP,EAX */
    {   /* 00586921 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586923u; recomp_jump(c, 0x586b6du); return; }  /* 00586923 JE 0x586b6d */
    c->eip = 0x586923u; recomp_jump(c, 0x586929u); return;
}
__attribute__((noinline)) void fn_00586929(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00586929 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0058692c MOV ECX,EBP */
    {   /* 0058692e CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x586931u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58692eu; recomp_jump(c, 0x586931u); return;
}
__attribute__((noinline)) void fn_00586931(X86 *RECOMP_CTX c) {
    {   /* 00586931 CMP EAX,0x410 */
        uint32_t a_ = c->r[0], b_ = 0x410u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586936u; recomp_jump(c, 0x586b5du); return; }  /* 00586936 JNE 0x586b5d */
    c->eip = 0x586936u; recomp_jump(c, 0x58693cu); return;
}
__attribute__((noinline)) void fn_0058693c(X86 *RECOMP_CTX c) {
    {   /* 0058693c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058693e PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586943 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586948 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058694a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058694b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x586950u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58694bu; recomp_jump(c, 0x586950u); return;
}
__attribute__((noinline)) void fn_00586950(X86 *RECOMP_CTX c) {
    {   /* 00586950 ADD ESP,0x14 */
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
    {   /* 00586953 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00586954 MOV ECX,EBP */
    {   /* 00586956 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x58695bu);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x586956u; recomp_jump(c, 0x58695bu); return;
}
__attribute__((noinline)) void fn_0058695b(X86 *RECOMP_CTX c) {
    {   /* 0058695b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058695d PUSH 0xabf2f4 */
        uint32_t v_ = 0xabf2f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586962 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586967 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586969 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058696a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x58696fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58696au; recomp_jump(c, 0x58696fu); return;
}
__attribute__((noinline)) void fn_0058696f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0058696f MOV ESI,EAX */
    {   /* 00586971 ADD ESP,0x14 */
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
    {   /* 00586974 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586976u; recomp_jump(c, 0x586b6du); return; }  /* 00586976 JE 0x586b6d */
    c->eip = 0x586976u; recomp_jump(c, 0x58697cu); return;
}
__attribute__((noinline)) void fn_0058697c(X86 *RECOMP_CTX c) {
    {   /* 0058697c PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586981 MOV ECX,EDI */
    {   /* 00586983 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586988u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x586983u; recomp_jump(c, 0x586988u); return;
}
__attribute__((noinline)) void fn_00586988(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 00586988 FLD float ptr [0xa25b74] */
    {   /* 0058698e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00586990 FNSTSW AX */
    {   /* 00586992 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x586995u; recomp_jump(c, 0x5869b2u); return; }  /* 00586995 JNP 0x5869b2 */
    c->eip = 0x586995u; recomp_jump(c, 0x586997u); return;
}
__attribute__((noinline)) void fn_00586997(X86 *RECOMP_CTX c) {
    {   /* 00586997 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058699c MOV ECX,EDI */
    {   /* 0058699e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5869a3u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58699eu; recomp_jump(c, 0x5869a3u); return;
}
__attribute__((noinline)) void fn_005869a3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005869a3 FLD float ptr [0xa25b78] */
    {   /* 005869a9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005869ab FNSTSW AX */
    {   /* 005869ad TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5869b0u; recomp_jump(c, 0x5869c3u); return; }  /* 005869b0 JP 0x5869c3 */
    c->eip = 0x5869b0u; recomp_jump(c, 0x5869b2u); return;
}
__attribute__((noinline)) void fn_005869b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005869b2 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005869b6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005869b7 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005869bc MOV ECX,EDI */
    {   /* 005869be CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5869c3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5869beu; recomp_jump(c, 0x5869c3u); return;
}
__attribute__((noinline)) void fn_005869c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x120u));  /* 005869c3 MOV ECX,dword ptr [ESP + 0x120] */
    {   /* 005869ca TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x124u));  /* 005869cc MOV EDI,dword ptr [ESP + 0x124] */
    c->r[2] = rd32((c->r[4] + 0x12cu));  /* 005869d3 MOV EDX,dword ptr [ESP + 0x12c] */
    {   /* 005869da PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x12cu));  /* 005869db MOV EBX,dword ptr [ESP + 0x12c] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[1]));  /* 005869e2 MOV dword ptr [ESI + 0x78],ECX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[7]));  /* 005869e5 MOV dword ptr [ESI + 0x7c],EDI */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[3]));  /* 005869e8 MOV dword ptr [ESI + 0x80],EBX */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[2]));  /* 005869ee MOV dword ptr [ESI + 0x84],EDX */
    wr32(0xae37ecu, (uint32_t)(0x0u));  /* 005869f4 MOV dword ptr [0xae37ec],0x0 */
    if (c->eflags_zf) { c->eip = 0x5869feu; recomp_jump(c, 0x586a35u); return; }  /* 005869fe JE 0x586a35 */
    c->eip = 0x5869feu; recomp_jump(c, 0x586a00u); return;
}
__attribute__((noinline)) void fn_00586a00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00586a00 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00586a05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a06 CALL 0x47e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a0bu);
        recomp_call(c, 0x47e250u);
    }
    c->eip = 0x586a06u; recomp_jump(c, 0x586a0bu); return;
}
__attribute__((noinline)) void fn_00586a0b(X86 *RECOMP_CTX c) {
    {   /* 00586a0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a0c PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00586a11 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00586a15 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a1a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a1b CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a20u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x586a1bu; recomp_jump(c, 0x586a20u); return;
}
__attribute__((noinline)) void fn_00586a20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00586a20 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00586a23 ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x18u);  /* 00586a26 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00586a2a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a2b PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a30 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a35u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x586a30u; recomp_jump(c, 0x586a35u); return;
}
__attribute__((noinline)) void fn_00586a35(X86 *RECOMP_CTX c) {
    {   /* 00586a35 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586a37u; recomp_jump(c, 0x586a82u); return; }  /* 00586a37 JE 0x586a82 */
    c->eip = 0x586a37u; recomp_jump(c, 0x586a39u); return;
}
__attribute__((noinline)) void fn_00586a39(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00586a39 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00586a3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586a3f MOV ECX,EDI */
    {   /* 00586a41 CALL 0x47e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a46u);
        recomp_call(c, 0x47e250u);
    }
    c->eip = 0x586a41u; recomp_jump(c, 0x586a46u); return;
}
__attribute__((noinline)) void fn_00586a46(X86 *RECOMP_CTX c) {
    {   /* 00586a46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a47 PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00586a4c LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00586a50 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a56 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a5bu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x586a56u; recomp_jump(c, 0x586a5bu); return;
}
__attribute__((noinline)) void fn_00586a5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 00586a5b MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 00586a5e ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x18u);  /* 00586a61 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00586a65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a66 PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a6b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a70u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x586a6bu; recomp_jump(c, 0x586a70u); return;
}
__attribute__((noinline)) void fn_00586a70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 00586a70 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 00586a73 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a78 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a7d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a82u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586a7du; recomp_jump(c, 0x586a82u); return;
}
__attribute__((noinline)) void fn_00586a82(X86 *RECOMP_CTX c) {
    {   /* 00586a82 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586a84u; recomp_jump(c, 0x586acfu); return; }  /* 00586a84 JE 0x586acf */
    c->eip = 0x586a84u; recomp_jump(c, 0x586a86u); return;
}
__attribute__((noinline)) void fn_00586a86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00586a86 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00586a8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00586a8c MOV ECX,EBX */
    {   /* 00586a8e CALL 0x47e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x586a93u);
        recomp_call(c, 0x47e250u);
    }
    c->eip = 0x586a8eu; recomp_jump(c, 0x586a93u); return;
}
__attribute__((noinline)) void fn_00586a93(X86 *RECOMP_CTX c) {
    {   /* 00586a93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586a94 PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00586a99 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00586a9d PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586aa2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586aa3 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x586aa8u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x586aa3u; recomp_jump(c, 0x586aa8u); return;
}
__attribute__((noinline)) void fn_00586aa8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00586aa8 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00586aab ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x18u);  /* 00586aae LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00586ab2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ab3 PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ab8 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586abdu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x586ab8u; recomp_jump(c, 0x586abdu); return;
}
__attribute__((noinline)) void fn_00586abd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00586abd MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00586ac0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ac5 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586aca CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586acfu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586acau; recomp_jump(c, 0x586acfu); return;
}
__attribute__((noinline)) void fn_00586acf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x130u));  /* 00586acf MOV ECX,dword ptr [ESP + 0x130] */
    {   /* 00586ad6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586ad8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x586ad9u; recomp_jump(c, 0x586b22u); return; }  /* 00586ad9 JE 0x586b22 */
    c->eip = 0x586ad9u; recomp_jump(c, 0x586adbu); return;
}
__attribute__((noinline)) void fn_00586adb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00586adb MOV EAX,dword ptr [0xad51d4] */
    {   /* 00586ae0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ae1 CALL 0x47e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x586ae6u);
        recomp_call(c, 0x47e250u);
    }
    c->eip = 0x586ae1u; recomp_jump(c, 0x586ae6u); return;
}
__attribute__((noinline)) void fn_00586ae6(X86 *RECOMP_CTX c) {
    {   /* 00586ae6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ae7 PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00586aec LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00586af0 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586af5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586af6 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x586afbu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x586af6u; recomp_jump(c, 0x586afbu); return;
}
__attribute__((noinline)) void fn_00586afb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 00586afb MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 00586afe ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x14u);  /* 00586b01 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 00586b05 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586b06 PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586b0b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586b10u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x586b0bu; recomp_jump(c, 0x586b10u); return;
}
__attribute__((noinline)) void fn_00586b10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 00586b10 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 00586b13 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586b18 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586b1d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586b22u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586b1du; recomp_jump(c, 0x586b22u); return;
}
__attribute__((noinline)) void fn_00586b22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf030u);  /* 00586b22 MOV EAX,dword ptr [0xadf030] */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586b27 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586b2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586b2e CALL 0x5750b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586b33u);
        recomp_call(c, 0x5750b0u);
    }
    c->eip = 0x586b2eu; recomp_jump(c, 0x586b33u); return;
}
__attribute__((noinline)) void fn_00586b33(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00586b33 MOV ECX,ESI */
    {   /* 00586b35 CALL 0x5867c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586b3au);
        recomp_call(c, 0x5867c0u);
    }
    c->eip = 0x586b35u; recomp_jump(c, 0x586b3au); return;
}
__attribute__((noinline)) void fn_00586b3a(X86 *RECOMP_CTX c) {
    {   /* 00586b3a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00586b3c MOV ECX,EBP */
    {   /* 00586b3e CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x586b43u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x586b3eu; recomp_jump(c, 0x586b43u); return;
}
__attribute__((noinline)) void fn_00586b43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00586b43 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00586b47 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00586b48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00586b49 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 00586b4a MOV ECX,dword ptr [ESP + 0x10c] */
    {   /* 00586b51 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x586b56u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x586b51u; recomp_jump(c, 0x586b56u); return;
}
__attribute__((noinline)) void fn_00586b56(X86 *RECOMP_CTX c) {
    {   /* 00586b56 ADD ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586b5c RET */
}
__attribute__((noinline)) void fn_00586b5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00586b5d MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 00586b60 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586b62u; recomp_jump(c, 0x586b6du); return; }  /* 00586b62 JE 0x586b6d */
    c->eip = 0x586b62u; recomp_jump(c, 0x586b64u); return;
}
__attribute__((noinline)) void fn_00586b64(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00586b64 MOV EDX,dword ptr [EBP] */
    {   /* 00586b67 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00586b69 MOV ECX,EBP */
    {   /* 00586b6b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x586b6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x586b6bu; recomp_jump(c, 0x586b6du); return;
}
__attribute__((noinline)) void fn_00586b6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x118u));  /* 00586b6d MOV ECX,dword ptr [ESP + 0x118] */
    {   /* 00586b74 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00586b75 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00586b76 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586b78 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00586b79 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x586b7eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x586b79u; recomp_jump(c, 0x586b7eu); return;
}
__attribute__((noinline)) void fn_00586b7e(X86 *RECOMP_CTX c) {
    {   /* 00586b7e ADD ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586b84 RET */
}
__attribute__((noinline)) void fn_00586b90(X86 *RECOMP_CTX c) {
    {   /* 00586b90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00586b91 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586b93 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586b99 CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x586b9eu);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x586b99u; recomp_jump(c, 0x586b9eu); return;
}
__attribute__((noinline)) void fn_00586b9e(X86 *RECOMP_CTX c) {
    {   /* 00586b9e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586ba0u; recomp_jump(c, 0x586bb5u); return; }  /* 00586ba0 JE 0x586bb5 */
    c->eip = 0x586ba0u; recomp_jump(c, 0x586ba2u); return;
}
__attribute__((noinline)) void fn_00586ba2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586ba2 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586ba8 CALL 0x570fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586badu);
        recomp_call(c, 0x570fa0u);
    }
    c->eip = 0x586ba8u; recomp_jump(c, 0x586badu); return;
}
__attribute__((noinline)) void fn_00586bad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00586bad MOV ECX,ESI */
    {   /* 00586baf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x586bb0u; recomp_jump(c, 0x5867c0u); return;  /* 00586bb0 JMP 0x5867c0 */
}
__attribute__((noinline)) void fn_00586bb5(X86 *RECOMP_CTX c) {
    {   /* 00586bb5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00586bb6 RET */
}
__attribute__((noinline)) void fn_00586bc0(X86 *RECOMP_CTX c) {
    {   /* 00586bc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586bc2 PUSH 0x982106 */
        uint32_t v_ = 0x982106u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00586bc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00586bcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00586bce MOV dword ptr FS:[0x0],ESP */
    {   /* 00586bd5 SUB ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    c->r[0] = rd32(0xad3404u);  /* 00586bdb MOV EAX,dword ptr [0xad3404] */
    {   /* 00586be0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586be1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586be2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586be3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586be4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 00586be6 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x50u));  /* 00586be8 MOV ESI,dword ptr [EDI + 0x50] */
    {   /* 00586beb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586bec PUSH 0xa27730 */
        uint32_t v_ = 0xa27730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00586bf1 LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[0]));  /* 00586bf5 MOV dword ptr [ESP + 0x12c],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 00586bfc MOV dword ptr [ESP + 0x18],EBX */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[3]));  /* 00586c00 MOV word ptr [ESP + 0x1c],BX */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[3]));  /* 00586c05 MOV word ptr [ESP + 0x1e],BX */
    {   /* 00586c0a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x586c0fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x586c0au; recomp_jump(c, 0x586c0fu); return;
}
__attribute__((noinline)) void fn_00586c0f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 00586c0f MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 00586c13 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586c14 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586c15 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586c16 MOV ECX,EDI */
    wr32((c->r[4] + 0x13cu), (uint32_t)(c->r[3]));  /* 00586c18 MOV dword ptr [ESP + 0x13c],EBX */
    {   /* 00586c1f CALL 0x578a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x586c24u);
        recomp_call(c, 0x578a80u);
    }
    c->eip = 0x586c1fu; recomp_jump(c, 0x586c24u); return;
}
__attribute__((noinline)) void fn_00586c24(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00586c24 MOV ESI,EAX */
    {   /* 00586c26 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x586c28u; recomp_jump(c, 0x586ce5u); return; }  /* 00586c28 JE 0x586ce5 */
    c->eip = 0x586c28u; recomp_jump(c, 0x586c2eu); return;
}
__attribute__((noinline)) void fn_00586c2e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x13cu)));  /* 00586c2e FILD dword ptr [ESP + 0x13c] */
    {   /* 00586c35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586c36 MOV ECX,ESI */
    {   /* 00586c38 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00586c3b PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586c40 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586c45u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x586c40u; recomp_jump(c, 0x586c45u); return;
}
__attribute__((noinline)) void fn_00586c45(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x94u));  /* 00586c45 MOV EDI,dword ptr [EDI + 0x94] */
    {   /* 00586c4b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x586c4du; recomp_jump(c, 0x586c54u); return; }  /* 00586c4d JE 0x586c54 */
    c->eip = 0x586c4du; recomp_jump(c, 0x586c4fu); return;
}
__attribute__((noinline)) void fn_00586c4f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x24u);  /* 00586c4f LEA EAX,dword ptr [EDI + 0x24] */
    c->eip = 0x586c52u; recomp_jump(c, 0x586c56u); return;  /* 00586c52 JMP 0x586c56 */
}
__attribute__((noinline)) void fn_00586c54(X86 *RECOMP_CTX c) {
    {   /* 00586c54 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x586c54u; recomp_jump(c, 0x586c56u); return;
}
__attribute__((noinline)) void fn_00586c56(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x138u));  /* 00586c56 MOV EDI,dword ptr [ESP + 0x138] */
    {   /* 00586c5d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586c62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 00586c63 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 00586c67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586c68 MOV ECX,EDI */
    {   /* 00586c6a CALL 0x413ce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586c6fu);
        recomp_call(c, 0x413ce0u);
    }
    c->eip = 0x586c6au; recomp_jump(c, 0x586c6fu); return;
}
__attribute__((noinline)) void fn_00586c6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00586c6f MOV EAX,dword ptr [EAX] */
    {   /* 00586c71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586c72 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586c77 MOV ECX,ESI */
    wr8((c->r[4] + 0x138u), (uint8_t)(0x1u));  /* 00586c79 MOV byte ptr [ESP + 0x138],0x1 */
    {   /* 00586c81 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586c86u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x586c81u; recomp_jump(c, 0x586c86u); return;
}
__attribute__((noinline)) void fn_00586c86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00586c86 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00586c8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x134u), (uint8_t)((uint8_t)c->r[3]));  /* 00586c8b MOV byte ptr [ESP + 0x134],BL */
    {   /* 00586c92 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586c97u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x586c92u; recomp_jump(c, 0x586c97u); return;
}
__attribute__((noinline)) void fn_00586c97(X86 *RECOMP_CTX c) {
    {   /* 00586c97 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[4];  /* 00586c98 MOV EDX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 00586c9a MOV dword ptr [ESP + 0x20],ESP */
    {   /* 00586c9e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00586c9f MOV ECX,EDI */
    {   /* 00586ca1 CALL 0x413250 */
        c->r[4] -= 4; wr32(c->r[4], 0x586ca6u);
        recomp_call(c, 0x413250u);
    }
    c->eip = 0x586ca1u; recomp_jump(c, 0x586ca6u); return;
}
__attribute__((noinline)) void fn_00586ca6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00586ca6 MOV ECX,ESI */
    {   /* 00586ca8 CALL 0x57daf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586cadu);
        recomp_call(c, 0x57daf0u);
    }
    c->eip = 0x586ca8u; recomp_jump(c, 0x586cadu); return;
}
__attribute__((noinline)) void fn_00586cad(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x1cu));  /* 00586cad MOV EDI,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[7] + 0x48u));  /* 00586cb0 MOV EAX,dword ptr [EDI + 0x48] */
    {   /* 00586cb3 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x586cb5u; recomp_jump(c, 0x586cbcu); return; }  /* 00586cb5 JNE 0x586cbc */
    c->eip = 0x586cb5u; recomp_jump(c, 0x586cb7u); return;
}
__attribute__((noinline)) void fn_00586cb7(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 00586cb7 MOV EAX,0x9eb416 */
    c->eip = 0x586cb7u; recomp_jump(c, 0x586cbcu); return;
}
__attribute__((noinline)) void fn_00586cbc(X86 *RECOMP_CTX c) {
    {   /* 00586cbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586cbd PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 00586cc2 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 00586cc6 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ccb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ccc CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x586cd1u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x586cccu; recomp_jump(c, 0x586cd1u); return;
}
__attribute__((noinline)) void fn_00586cd1(X86 *RECOMP_CTX c) {
    {   /* 00586cd1 ADD ESP,0x10 */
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
    c->r[1] = (c->r[4] + 0x20u);  /* 00586cd4 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00586cd8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586cd9 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586cde MOV ECX,ESI */
    {   /* 00586ce0 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586ce5u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x586ce0u; recomp_jump(c, 0x586ce5u); return;
}
__attribute__((noinline)) void fn_00586ce5(X86 *RECOMP_CTX c) {
    {   /* 00586ce5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ce6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586cebu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x586ce6u; recomp_jump(c, 0x586cebu); return;
}
__attribute__((noinline)) void fn_00586ceb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x12cu));  /* 00586ceb MOV ECX,dword ptr [ESP + 0x12c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00586cf2 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x128u));  /* 00586cf9 MOV ECX,dword ptr [ESP + 0x128] */
    {   /* 00586d00 ADD ESP,0x4 */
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
    {   /* 00586d03 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x586d08u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x586d03u; recomp_jump(c, 0x586d08u); return;
}
__attribute__((noinline)) void fn_00586d08(X86 *RECOMP_CTX c) {
    {   /* 00586d08 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00586d09 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00586d0a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00586d0b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00586d0c ADD ESP,0x124 */
        uint32_t a_ = c->r[4], b_ = 0x124u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00586d12 RET 0x8 */
}
__attribute__((noinline)) void fn_00586d20(X86 *RECOMP_CTX c) {
    {   /* 00586d20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00586d21 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586d23 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586d29 CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x586d2eu);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x586d29u; recomp_jump(c, 0x586d2eu); return;
}
__attribute__((noinline)) void fn_00586d2e(X86 *RECOMP_CTX c) {
    {   /* 00586d2e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586d30u; recomp_jump(c, 0x586d56u); return; }  /* 00586d30 JE 0x586d56 */
    c->eip = 0x586d30u; recomp_jump(c, 0x586d32u); return;
}
__attribute__((noinline)) void fn_00586d32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00586d32 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00586d36 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00586d3c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586d3d CALL 0x5750e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586d42u);
        recomp_call(c, 0x5750e0u);
    }
    c->eip = 0x586d3du; recomp_jump(c, 0x586d42u); return;
}
__attribute__((noinline)) void fn_00586d42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00586d42 MOV ECX,ESI */
    {   /* 00586d44 CALL 0x5867c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586d49u);
        recomp_call(c, 0x5867c0u);
    }
    c->eip = 0x586d44u; recomp_jump(c, 0x586d49u); return;
}
__attribute__((noinline)) void fn_00586d49(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0xa4u), (uint8_t)(0x2u));  /* 00586d49 MOV byte ptr [ESI + 0xa4],0x2 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00586d50 MOV AL,0x1 */
    {   /* 00586d52 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00586d53 RET 0x4 */
}
__attribute__((noinline)) void fn_00586d56(X86 *RECOMP_CTX c) {
    {   /* 00586d56 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586d58 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00586d59 RET 0x4 */
}
__attribute__((noinline)) void fn_00586d60(X86 *RECOMP_CTX c) {
    {   /* 00586d60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586d62 PUSH 0x982189 */
        uint32_t v_ = 0x982189u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00586d67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00586d6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00586d6e MOV dword ptr FS:[0x0],ESP */
    {   /* 00586d75 SUB ESP,0x80 */
        uint32_t a_ = c->r[4], b_ = 0x80u;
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
    c->r[0] = rd32(0xad3404u);  /* 00586d7b MOV EAX,dword ptr [0xad3404] */
    {   /* 00586d80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00586d81 MOV EBX,ECX */
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00586d83 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00586d89 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[0]));  /* 00586d8a MOV dword ptr [ESP + 0x84],EAX */
    {   /* 00586d91 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586d93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586d94 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586d95 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00586d98 MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 00586d9c MOV dword ptr [ESP + 0x44],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00586da0 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00586da4 MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 00586da8 MOV dword ptr [ESP + 0x40],EAX */
    {   /* 00586dac CALL 0x414840 */
        c->r[4] -= 4; wr32(c->r[4], 0x586db1u);
        recomp_call(c, 0x414840u);
    }
    c->eip = 0x586dacu; recomp_jump(c, 0x586db1u); return;
}
__attribute__((noinline)) void fn_00586db1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 00586db1 MOV EAX,dword ptr [EBX + 0x50] */
    c->r[6] = rd32((c->r[0] + 0x34u));  /* 00586db4 MOV ESI,dword ptr [EAX + 0x34] */
    {   /* 00586db7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586db9u; recomp_jump(c, 0x586dd6u); return; }  /* 00586db9 JE 0x586dd6 */
    c->eip = 0x586db9u; recomp_jump(c, 0x586dbbu); return;
}
__attribute__((noinline)) void fn_00586dbb(X86 *RECOMP_CTX c) {
    c->eip = 0x586dbbu; recomp_jump(c, 0x586dc0u); return;  /* 00586dbb JMP 0x586dc0 */
}
__attribute__((noinline)) void fn_00586dc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00586dc0 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00586dc3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 00586dc5 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 00586dc8 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x586dcau; recomp_jump(c, 0x586dd2u); return; }  /* 00586dca JE 0x586dd2 */
    c->eip = 0x586dcau; recomp_jump(c, 0x586dccu); return;
}
__attribute__((noinline)) void fn_00586dcc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00586dcc MOV EDX,dword ptr [ECX] */
    {   /* 00586dce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586dd0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x586dd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x586dd0u; recomp_jump(c, 0x586dd2u); return;
}
__attribute__((noinline)) void fn_00586dd2(X86 *RECOMP_CTX c) {
    {   /* 00586dd2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586dd4u; recomp_jump(c, 0x586dc0u); return; }  /* 00586dd4 JNE 0x586dc0 */
    c->eip = 0x586dd4u; recomp_jump(c, 0x586dd6u); return;
}
__attribute__((noinline)) void fn_00586dd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xacu));  /* 00586dd6 MOV EAX,dword ptr [EBX + 0xac] */
    {   /* 00586ddc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[3] + 0xa8u);  /* 00586dde LEA EBP,dword ptr [EBX + 0xa8] */
    if (c->eflags_zf) { c->eip = 0x586de4u; recomp_jump(c, 0x586dfeu); return; }  /* 00586de4 JE 0x586dfe */
    c->eip = 0x586de4u; recomp_jump(c, 0x586de6u); return;
}
__attribute__((noinline)) void fn_00586de6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00586de6 MOV EAX,dword ptr [EBP + 0x4] */
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 00586de9 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 00586dec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586ded CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586df2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x586dedu; recomp_jump(c, 0x586df2u); return;
}
__attribute__((noinline)) void fn_00586df2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00586df2 MOV EAX,ESI */
    {   /* 00586df4 ADD ESP,0x4 */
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
    {   /* 00586df7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[6]));  /* 00586df9 MOV dword ptr [EBP + 0x4],ESI */
    if (!c->eflags_zf) { c->eip = 0x586dfcu; recomp_jump(c, 0x586de6u); return; }  /* 00586dfc JNE 0x586de6 */
    c->eip = 0x586dfcu; recomp_jump(c, 0x586dfeu); return;
}
__attribute__((noinline)) void fn_00586dfe(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(0x0u));  /* 00586dfe MOV dword ptr [EBP],0x0 */
    c->r[6] = rd32((c->r[3] + 0x50u));  /* 00586e05 MOV ESI,dword ptr [EBX + 0x50] */
    c->r[7] = rd32((c->r[6] + 0x34u));  /* 00586e08 MOV EDI,dword ptr [ESI + 0x34] */
    {   /* 00586e0b ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 00586e0e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586e10u; recomp_jump(c, 0x586e22u); return; }  /* 00586e10 JE 0x586e22 */
    c->eip = 0x586e10u; recomp_jump(c, 0x586e12u); return;
}
__attribute__((noinline)) void fn_00586e12(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00586e12 MOV EDX,dword ptr [ESI] */
    c->r[0] = c->r[7];  /* 00586e14 MOV EAX,EDI */
    c->r[7] = rd32(c->r[7]);  /* 00586e16 MOV EDI,dword ptr [EDI] */
    {   /* 00586e18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586e19 MOV ECX,ESI */
    {   /* 00586e1b CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x586e1eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x586e1bu; recomp_jump(c, 0x586e1eu); return;
}
__attribute__((noinline)) void fn_00586e1e(X86 *RECOMP_CTX c) {
    {   /* 00586e1e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586e20u; recomp_jump(c, 0x586e12u); return; }  /* 00586e20 JNE 0x586e12 */
    c->eip = 0x586e20u; recomp_jump(c, 0x586e22u); return;
}
__attribute__((noinline)) void fn_00586e22(X86 *RECOMP_CTX c) {
    {   /* 00586e22 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 00586e24 MOV dword ptr [ESI + 0xc],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 00586e27 MOV dword ptr [ESI + 0x4],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 00586e2a MOV dword ptr [ESI + 0x8],EDI */
    c->r[1] = rd32((c->r[3] + 0x50u));  /* 00586e2d MOV ECX,dword ptr [EBX + 0x50] */
    {   /* 00586e30 CALL 0x580c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x586e35u);
        recomp_call(c, 0x580c30u);
    }
    c->eip = 0x586e30u; recomp_jump(c, 0x586e35u); return;
}
__attribute__((noinline)) void fn_00586e35(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00586e35 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00586e3b PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 00586e3d MOV dword ptr [ESP + 0x34],EDI */
    {   /* 00586e41 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x586e46u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x586e41u; recomp_jump(c, 0x586e46u); return;
}
__attribute__((noinline)) void fn_00586e46(X86 *RECOMP_CTX c) {
    {   /* 00586e46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586e47 CALL 0x41a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586e4cu);
        recomp_call(c, 0x41a4d0u);
    }
    c->eip = 0x586e47u; recomp_jump(c, 0x586e4cu); return;
}
__attribute__((noinline)) void fn_00586e4c(X86 *RECOMP_CTX c) {
    {   /* 00586e4c ADD ESP,0x4 */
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
    {   /* 00586e4f ADD EBX,0xb0 */
        uint32_t a_ = c->r[3], b_ = 0xb0u;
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 00586e55 MOV dword ptr [ESP + 0x48],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00586e59 MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00586e5d MOV dword ptr [ESP + 0x2c],EBX */
    c->eip = 0x586e5du; recomp_jump(c, 0x586e61u); return;
}
__attribute__((noinline)) void fn_00586e61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00586e61 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32(c->r[0]);  /* 00586e65 MOV EAX,dword ptr [EAX] */
    {   /* 00586e67 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586e69u; recomp_jump(c, 0x586f42u); return; }  /* 00586e69 JE 0x586f42 */
    c->eip = 0x586e69u; recomp_jump(c, 0x586e6fu); return;
}
__attribute__((noinline)) void fn_00586e6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00586e6f MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00586e72 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586e74 PUSH 0xaaf850 */
        uint32_t v_ = 0xaaf850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586e79 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586e7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586e80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586e81 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x586e86u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x586e81u; recomp_jump(c, 0x586e86u); return;
}
__attribute__((noinline)) void fn_00586e86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00586e86 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 00586e8a MOV EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + c->r[1] * 4u + 0x4cu), (uint32_t)(c->r[0]));  /* 00586e8e MOV dword ptr [ESP + ECX*0x4 + 0x4c],EAX */
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 00586e92 MOV ECX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32(c->r[2]);  /* 00586e96 MOV EAX,dword ptr [EDX] */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 00586e98 MOV EBX,dword ptr [EAX + 0x8] */
    {   /* 00586e9b ADD ESP,0x14 */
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
    {   /* 00586e9e INC ECX */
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
    {   /* 00586e9f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586ea1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 00586ea3 MOV dword ptr [ESP + 0x30],ECX */
    if (c->eflags_zf) { c->eip = 0x586ea7u; recomp_jump(c, 0x586f42u); return; }  /* 00586ea7 JE 0x586f42 */
    c->eip = 0x586ea7u; recomp_jump(c, 0x586eadu); return;
}
__attribute__((noinline)) void fn_00586ead(X86 *RECOMP_CTX c) {
    {   /* 00586ead XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[3] + 0x34u);  /* 00586eaf LEA EAX,dword ptr [EBX + 0x34] */
    {   /* 00586eb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00586eb4 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x586eb8u; recomp_jump(c, 0x586ed1u); return; }  /* 00586eb8 JE 0x586ed1 */
    c->eip = 0x586eb8u; recomp_jump(c, 0x586ebau); return;
}
__attribute__((noinline)) void fn_00586eba(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 00586eba LEA EBX,dword ptr [EBX] */
    c->eip = 0x586ebau; recomp_jump(c, 0x586ec0u); return;
}
__attribute__((noinline)) void fn_00586ec0(X86 *RECOMP_CTX c) {
    {   /* 00586ec0 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x586ec3u; recomp_jump(c, 0x586ec6u); return; }  /* 00586ec3 JE 0x586ec6 */
    c->eip = 0x586ec3u; recomp_jump(c, 0x586ec5u); return;
}
__attribute__((noinline)) void fn_00586ec5(X86 *RECOMP_CTX c) {
    {   /* 00586ec5 INC ECX */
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
    c->eip = 0x586ec5u; recomp_jump(c, 0x586ec6u); return;
}
__attribute__((noinline)) void fn_00586ec6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00586ec6 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00586ec9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586ecbu; recomp_jump(c, 0x586ec0u); return; }  /* 00586ecb JNE 0x586ec0 */
    c->eip = 0x586ecbu; recomp_jump(c, 0x586ecdu); return;
}
__attribute__((noinline)) void fn_00586ecd(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00586ecd MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x586ecdu; recomp_jump(c, 0x586ed1u); return;
}
__attribute__((noinline)) void fn_00586ed1(X86 *RECOMP_CTX c) {
    {   /* 00586ed1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x586ed3u; recomp_jump(c, 0x586f42u); return; }  /* 00586ed3 JBE 0x586f42 */
    c->eip = 0x586ed3u; recomp_jump(c, 0x586ed5u); return;
}
__attribute__((noinline)) void fn_00586ed5(X86 *RECOMP_CTX c) {
    {   /* 00586ed5 CMP EDI,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x48u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x586ed9u; recomp_jump(c, 0x586f42u); return; }  /* 00586ed9 JGE 0x586f42 */
    c->eip = 0x586ed9u; recomp_jump(c, 0x586edbu); return;
}
__attribute__((noinline)) void fn_00586edb(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x30u);  /* 00586edb LEA ESI,dword ptr [EBX + 0x30] */
    {   /* 00586ede PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586edf MOV ECX,ESI */
    {   /* 00586ee1 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586ee6u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x586ee1u; recomp_jump(c, 0x586ee6u); return;
}
__attribute__((noinline)) void fn_00586ee6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00586ee6 MOV ECX,EBP */
    {   /* 00586ee8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586eeau; recomp_jump(c, 0x586efbu); return; }  /* 00586eea JE 0x586efb */
    c->eip = 0x586eeau; recomp_jump(c, 0x586eecu); return;
}
__attribute__((noinline)) void fn_00586eec(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00586eec LEA ESP,dword ptr [ESP] */
    c->eip = 0x586eecu; recomp_jump(c, 0x586ef0u); return;
}
__attribute__((noinline)) void fn_00586ef0(X86 *RECOMP_CTX c) {
    {   /* 00586ef0 CMP dword ptr [ECX],EAX */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x586ef2u; recomp_jump(c, 0x586f39u); return; }  /* 00586ef2 JE 0x586f39 */
    c->eip = 0x586ef2u; recomp_jump(c, 0x586ef4u); return;
}
__attribute__((noinline)) void fn_00586ef4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 00586ef4 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 00586ef7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x586ef9u; recomp_jump(c, 0x586ef0u); return; }  /* 00586ef9 JNE 0x586ef0 */
    c->eip = 0x586ef9u; recomp_jump(c, 0x586efbu); return;
}
__attribute__((noinline)) void fn_00586efb(X86 *RECOMP_CTX c) {
    {   /* 00586efb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00586efc MOV ECX,ESI */
    {   /* 00586efe CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586f03u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x586efeu; recomp_jump(c, 0x586f03u); return;
}
__attribute__((noinline)) void fn_00586f03(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00586f03 MOV ESI,EAX */
    {   /* 00586f05 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586f07u; recomp_jump(c, 0x586f39u); return; }  /* 00586f07 JE 0x586f39 */
    c->eip = 0x586f07u; recomp_jump(c, 0x586f09u); return;
}
__attribute__((noinline)) void fn_00586f09(X86 *RECOMP_CTX c) {
    {   /* 00586f09 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x586f0du; recomp_jump(c, 0x586f36u); return; }  /* 00586f0d JE 0x586f36 */
    c->eip = 0x586f0du; recomp_jump(c, 0x586f0fu); return;
}
__attribute__((noinline)) void fn_00586f0f(X86 *RECOMP_CTX c) {
    {   /* 00586f0f PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586f11 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586f16u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x586f11u; recomp_jump(c, 0x586f16u); return;
}
__attribute__((noinline)) void fn_00586f16(X86 *RECOMP_CTX c) {
    {   /* 00586f16 ADD ESP,0x4 */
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
    {   /* 00586f19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x586f1bu; recomp_jump(c, 0x586f2bu); return; }  /* 00586f1b JE 0x586f2b */
    c->eip = 0x586f1bu; recomp_jump(c, 0x586f1du); return;
}
__attribute__((noinline)) void fn_00586f1d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 00586f1d MOV ECX,dword ptr [EBP] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00586f20 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00586f22 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x586f29u; recomp_jump(c, 0x586f2du); return;  /* 00586f29 JMP 0x586f2d */
}
__attribute__((noinline)) void fn_00586f2b(X86 *RECOMP_CTX c) {
    {   /* 00586f2b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x586f2bu; recomp_jump(c, 0x586f2du); return;
}
__attribute__((noinline)) void fn_00586f2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x4u));  /* 00586f2d MOV EDX,dword ptr [EBP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00586f30 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 00586f33 MOV dword ptr [EBP + 0x4],EAX */
    c->eip = 0x586f33u; recomp_jump(c, 0x586f36u); return;
}
__attribute__((noinline)) void fn_00586f36(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(c->r[6]));  /* 00586f36 MOV dword ptr [EBP],ESI */
    c->eip = 0x586f36u; recomp_jump(c, 0x586f39u); return;
}
__attribute__((noinline)) void fn_00586f39(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00586f39 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00586f3d INC EDI */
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
    {   /* 00586f3e CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x586f40u; recomp_jump(c, 0x586ed5u); return; }  /* 00586f40 JB 0x586ed5 */
    c->eip = 0x586f40u; recomp_jump(c, 0x586f42u); return;
}
__attribute__((noinline)) void fn_00586f42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00586f42 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00586f46 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00586f4a INC EAX */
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
    {   /* 00586f4b ADD EDX,0x4 */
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
    {   /* 00586f4e CMP EAX,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00586f51 MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 00586f55 MOV dword ptr [ESP + 0x2c],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x586f59u; recomp_jump(c, 0x586e61u); return; }  /* 00586f59 JL 0x586e61 */
    c->eip = 0x586f59u; recomp_jump(c, 0x586f5fu); return;
}
__attribute__((noinline)) void fn_00586f5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00586f5f MOV ECX,dword ptr [0xad51d4] */
    {   /* 00586f65 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586f67 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x586f6cu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x586f67u; recomp_jump(c, 0x586f6cu); return;
}
__attribute__((noinline)) void fn_00586f6c(X86 *RECOMP_CTX c) {
    {   /* 00586f6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586f6d CALL 0x41a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586f72u);
        recomp_call(c, 0x41a4d0u);
    }
    c->eip = 0x586f6du; recomp_jump(c, 0x586f72u); return;
}
__attribute__((noinline)) void fn_00586f72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00586f72 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00586f78 ADD ESP,0x4 */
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
    c->r[6] = c->r[0];  /* 00586f7b MOV ESI,EAX */
    {   /* 00586f7d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586f7f PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 00586f81 MOV dword ptr [ESP + 0x1c],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 00586f85 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 00586f89 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x586f8eu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x586f89u; recomp_jump(c, 0x586f8eu); return;
}
__attribute__((noinline)) void fn_00586f8e(X86 *RECOMP_CTX c) {
    {   /* 00586f8e CMP EAX,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x586f91u; recomp_jump(c, 0x587019u); return; }  /* 00586f91 JL 0x587019 */
    c->eip = 0x586f91u; recomp_jump(c, 0x586f97u); return;
}
__attribute__((noinline)) void fn_00586f97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00586f97 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[3] = 0x1u;  /* 00586f9b MOV EBX,0x1 */
    {   /* 00586fa0 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x586fa2u; recomp_jump(c, 0x587019u); return; }  /* 00586fa2 JNE 0x587019 */
    c->eip = 0x586fa2u; recomp_jump(c, 0x586fa4u); return;
}
__attribute__((noinline)) void fn_00586fa4(X86 *RECOMP_CTX c) {
    {   /* 00586fa4 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00586fa6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x586fa6u; recomp_jump(c, 0x586fa8u); return;
}
__attribute__((noinline)) void fn_00586fa8(X86 *RECOMP_CTX c) {
    {   /* 00586fa8 CMP dword ptr [ESP + EAX*0x4 + 0x38],EDI */
        uint32_t ad_ = (c->r[4] + c->r[0] * 4u + 0x38u);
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
    if (!c->eflags_zf) { c->eip = 0x586facu; recomp_jump(c, 0x586fb6u); return; }  /* 00586fac JNE 0x586fb6 */
    c->eip = 0x586facu; recomp_jump(c, 0x586faeu); return;
}
__attribute__((noinline)) void fn_00586fae(X86 *RECOMP_CTX c) {
    {   /* 00586fae INC EAX */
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
    {   /* 00586faf CMP EAX,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x586fb2u; recomp_jump(c, 0x586fa8u); return; }  /* 00586fb2 JL 0x586fa8 */
    c->eip = 0x586fb2u; recomp_jump(c, 0x586fb4u); return;
}
__attribute__((noinline)) void fn_00586fb4(X86 *RECOMP_CTX c) {
    c->eip = 0x586fb4u; recomp_jump(c, 0x586fbau); return;  /* 00586fb4 JMP 0x586fba */
}
__attribute__((noinline)) void fn_00586fb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + c->r[0] * 4u + 0x38u));  /* 00586fb6 MOV ECX,dword ptr [ESP + EAX*0x4 + 0x38] */
    c->eip = 0x586fb6u; recomp_jump(c, 0x586fbau); return;
}
__attribute__((noinline)) void fn_00586fba(X86 *RECOMP_CTX c) {
    {   /* 00586fba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586fbb ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 00586fbe CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586fc3u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x586fbeu; recomp_jump(c, 0x586fc3u); return;
}
__attribute__((noinline)) void fn_00586fc3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00586fc3 MOV ESI,EAX */
    {   /* 00586fc5 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x586fc7u; recomp_jump(c, 0x58793eu); return; }  /* 00586fc7 JE 0x58793e */
    c->eip = 0x586fc7u; recomp_jump(c, 0x586fcdu); return;
}
__attribute__((noinline)) void fn_00586fcd(X86 *RECOMP_CTX c) {
    {   /* 00586fcd PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00586fcf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x586fd4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x586fcfu; recomp_jump(c, 0x586fd4u); return;
}
__attribute__((noinline)) void fn_00586fd4(X86 *RECOMP_CTX c) {
    {   /* 00586fd4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00586fd7 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 00586fdb CMP EAX,EDI */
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
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[7]));  /* 00586fdd MOV dword ptr [ESP + 0x98],EDI */
    if (c->eflags_zf) { c->eip = 0x586fe4u; recomp_jump(c, 0x586ff0u); return; }  /* 00586fe4 JE 0x586ff0 */
    c->eip = 0x586fe4u; recomp_jump(c, 0x586fe6u); return;
}
__attribute__((noinline)) void fn_00586fe6(X86 *RECOMP_CTX c) {
    {   /* 00586fe6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00586fe7 MOV ECX,EAX */
    {   /* 00586fe9 CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x586feeu);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x586fe9u; recomp_jump(c, 0x586feeu); return;
}
__attribute__((noinline)) void fn_00586fee(X86 *RECOMP_CTX c) {
    c->eip = 0x586feeu; recomp_jump(c, 0x586ff2u); return;  /* 00586fee JMP 0x586ff2 */
}
__attribute__((noinline)) void fn_00586ff0(X86 *RECOMP_CTX c) {
    {   /* 00586ff0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x586ff0u; recomp_jump(c, 0x586ff2u); return;
}
__attribute__((noinline)) void fn_00586ff2(X86 *RECOMP_CTX c) {
    {   /* 00586ff2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00586ff3 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x94u));  /* 00586ff7 MOV ECX,dword ptr [EAX + 0x94] */
    {   /* 00586ffd ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0x9cu), (uint32_t)(0xffffffffu));  /* 00587000 MOV dword ptr [ESP + 0x9c],0xffffffff */
    {   /* 0058700b CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x587010u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x58700bu; recomp_jump(c, 0x587010u); return;
}
__attribute__((noinline)) void fn_00587010(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 00587010 MOV dword ptr [ESP + 0x1c],EBX */
    c->eip = 0x587014u; recomp_jump(c, 0x58793eu); return;  /* 00587014 JMP 0x58793e */
}
__attribute__((noinline)) void fn_00587019(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00587019 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0058701d CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x58701fu; recomp_jump(c, 0x58757eu); return; }  /* 0058701f JE 0x58757e */
    c->eip = 0x58701fu; recomp_jump(c, 0x587025u); return;
}
__attribute__((noinline)) void fn_00587025(X86 *RECOMP_CTX c) {
    {   /* 00587025 CMP dword ptr [ESP + 0x3c],EDI */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    if (c->eflags_zf) { c->eip = 0x587029u; recomp_jump(c, 0x5872c0u); return; }  /* 00587029 JE 0x5872c0 */
    c->eip = 0x587029u; recomp_jump(c, 0x58702fu); return;
}
__attribute__((noinline)) void fn_0058702f(X86 *RECOMP_CTX c) {
    {   /* 0058702f CMP ESI,EDI */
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
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 00587031 MOV EBX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00587035 MOV dword ptr [ESP + 0x14],EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x587039u; recomp_jump(c, 0x5870fbu); return; }  /* 00587039 JLE 0x5870fb */
    c->eip = 0x587039u; recomp_jump(c, 0x58703fu); return;
}
__attribute__((noinline)) void fn_0058703f(X86 *RECOMP_CTX c) {
    {   /* 0058703f ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00587042 MOV dword ptr [ESP + 0x30],EAX */
    c->eip = 0x587042u; recomp_jump(c, 0x587046u); return;
}
__attribute__((noinline)) void fn_00587046(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00587046 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0058704a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0058704b MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0058704f CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587054u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x58704fu; recomp_jump(c, 0x587054u); return;
}
__attribute__((noinline)) void fn_00587054(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00587054 MOV EDI,EAX */
    {   /* 00587056 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587056u; recomp_jump(c, 0x587058u); return;
}
__attribute__((noinline)) void fn_00587058(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00587058 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0058705c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058705d ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 00587060 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587065u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587060u; recomp_jump(c, 0x587065u); return;
}
__attribute__((noinline)) void fn_00587065(X86 *RECOMP_CTX c) {
    {   /* 00587065 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587067u; recomp_jump(c, 0x5870dbu); return; }  /* 00587067 JE 0x5870db */
    c->eip = 0x587067u; recomp_jump(c, 0x587069u); return;
}
__attribute__((noinline)) void fn_00587069(X86 *RECOMP_CTX c) {
    {   /* 00587069 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58706bu; recomp_jump(c, 0x5870dbu); return; }  /* 0058706b JE 0x5870db */
    c->eip = 0x58706bu; recomp_jump(c, 0x58706du); return;
}
__attribute__((noinline)) void fn_0058706d(X86 *RECOMP_CTX c) {
    {   /* 0058706d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058706e MOV ECX,EDI */
    {   /* 00587070 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587075u);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x587070u; recomp_jump(c, 0x587075u); return;
}
__attribute__((noinline)) void fn_00587075(X86 *RECOMP_CTX c) {
    {   /* 00587075 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587077u; recomp_jump(c, 0x5870dbu); return; }  /* 00587077 JE 0x5870db */
    c->eip = 0x587077u; recomp_jump(c, 0x587079u); return;
}
__attribute__((noinline)) void fn_00587079(X86 *RECOMP_CTX c) {
    {   /* 00587079 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058707b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587080u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58707bu; recomp_jump(c, 0x587080u); return;
}
__attribute__((noinline)) void fn_00587080(X86 *RECOMP_CTX c) {
    {   /* 00587080 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00587083 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 00587087 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x1u));  /* 00587089 MOV dword ptr [ESP + 0x98],0x1 */
    if (c->eflags_zf) { c->eip = 0x587094u; recomp_jump(c, 0x5870a2u); return; }  /* 00587094 JE 0x5870a2 */
    c->eip = 0x587094u; recomp_jump(c, 0x587096u); return;
}
__attribute__((noinline)) void fn_00587096(X86 *RECOMP_CTX c) {
    {   /* 00587096 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00587097 MOV ECX,EAX */
    {   /* 00587099 CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x58709eu);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x587099u; recomp_jump(c, 0x58709eu); return;
}
__attribute__((noinline)) void fn_0058709e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0058709e MOV ESI,EAX */
    c->eip = 0x5870a0u; recomp_jump(c, 0x5870a4u); return;  /* 005870a0 JMP 0x5870a4 */
}
__attribute__((noinline)) void fn_005870a2(X86 *RECOMP_CTX c) {
    {   /* 005870a2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5870a2u; recomp_jump(c, 0x5870a4u); return;
}
__attribute__((noinline)) void fn_005870a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 005870a4 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 005870a7 MOV ECX,dword ptr [ESI] */
    {   /* 005870a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005870aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 005870ab MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 005870b1 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 005870b4 MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 005870bf CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x5870c4u);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x5870bfu; recomp_jump(c, 0x5870c4u); return;
}
__attribute__((noinline)) void fn_005870c4(X86 *RECOMP_CTX c) {
    {   /* 005870c4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5870c6u; recomp_jump(c, 0x5870dbu); return; }  /* 005870c6 JNE 0x5870db */
    c->eip = 0x5870c6u; recomp_jump(c, 0x5870c8u); return;
}
__attribute__((noinline)) void fn_005870c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 005870c8 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 005870ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005870cf ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 005870d2 CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5870d7u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x5870d2u; recomp_jump(c, 0x5870d7u); return;
}
__attribute__((noinline)) void fn_005870d7(X86 *RECOMP_CTX c) {
    {   /* 005870d7 INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x5870d7u; recomp_jump(c, 0x5870dbu); return;
}
__attribute__((noinline)) void fn_005870db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005870db MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005870df INC EBP */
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
    {   /* 005870e0 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5870e2u; recomp_jump(c, 0x587058u); return; }  /* 005870e2 JL 0x587058 */
    c->eip = 0x5870e2u; recomp_jump(c, 0x5870e8u); return;
}
__attribute__((noinline)) void fn_005870e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005870e8 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005870ec INC ECX */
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
    {   /* 005870ed CMP ECX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005870ef MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5870f3u; recomp_jump(c, 0x587046u); return; }  /* 005870f3 JL 0x587046 */
    c->eip = 0x5870f3u; recomp_jump(c, 0x5870f9u); return;
}
__attribute__((noinline)) void fn_005870f9(X86 *RECOMP_CTX c) {
    {   /* 005870f9 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5870f9u; recomp_jump(c, 0x5870fbu); return;
}
__attribute__((noinline)) void fn_005870fb(X86 *RECOMP_CTX c) {
    {   /* 005870fb CMP dword ptr [ESP + 0x40],EDI */
        uint32_t ad_ = (c->r[4] + 0x40u);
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
    if (c->eflags_zf) { c->eip = 0x5870ffu; recomp_jump(c, 0x5871d6u); return; }  /* 005870ff JE 0x5871d6 */
    c->eip = 0x5870ffu; recomp_jump(c, 0x587105u); return;
}
__attribute__((noinline)) void fn_00587105(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00587105 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00587109 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0058710b MOV dword ptr [ESP + 0x14],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x587113u; recomp_jump(c, 0x5871d6u); return; }  /* 00587113 JLE 0x5871d6 */
    c->eip = 0x587113u; recomp_jump(c, 0x587119u); return;
}
__attribute__((noinline)) void fn_00587119(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00587119 LEA ESP,dword ptr [ESP] */
    c->eip = 0x587119u; recomp_jump(c, 0x587120u); return;
}
__attribute__((noinline)) void fn_00587120(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00587120 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00587124 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 00587128 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587129 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0058712c CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587131u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x58712cu; recomp_jump(c, 0x587131u); return;
}
__attribute__((noinline)) void fn_00587131(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00587131 MOV EDI,EAX */
    {   /* 00587133 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587133u; recomp_jump(c, 0x587135u); return;
}
__attribute__((noinline)) void fn_00587135(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00587135 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 00587139 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058713a ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0058713d CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587142u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x58713du; recomp_jump(c, 0x587142u); return;
}
__attribute__((noinline)) void fn_00587142(X86 *RECOMP_CTX c) {
    {   /* 00587142 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587144u; recomp_jump(c, 0x5871b8u); return; }  /* 00587144 JE 0x5871b8 */
    c->eip = 0x587144u; recomp_jump(c, 0x587146u); return;
}
__attribute__((noinline)) void fn_00587146(X86 *RECOMP_CTX c) {
    {   /* 00587146 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587148u; recomp_jump(c, 0x5871b8u); return; }  /* 00587148 JE 0x5871b8 */
    c->eip = 0x587148u; recomp_jump(c, 0x58714au); return;
}
__attribute__((noinline)) void fn_0058714a(X86 *RECOMP_CTX c) {
    {   /* 0058714a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058714b MOV ECX,EDI */
    {   /* 0058714d CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587152u);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x58714du; recomp_jump(c, 0x587152u); return;
}
__attribute__((noinline)) void fn_00587152(X86 *RECOMP_CTX c) {
    {   /* 00587152 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587154u; recomp_jump(c, 0x5871b8u); return; }  /* 00587154 JE 0x5871b8 */
    c->eip = 0x587154u; recomp_jump(c, 0x587156u); return;
}
__attribute__((noinline)) void fn_00587156(X86 *RECOMP_CTX c) {
    {   /* 00587156 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587158 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58715du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x587158u; recomp_jump(c, 0x58715du); return;
}
__attribute__((noinline)) void fn_0058715d(X86 *RECOMP_CTX c) {
    {   /* 0058715d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00587160 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 00587164 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x2u));  /* 00587166 MOV dword ptr [ESP + 0x98],0x2 */
    if (c->eflags_zf) { c->eip = 0x587171u; recomp_jump(c, 0x58717fu); return; }  /* 00587171 JE 0x58717f */
    c->eip = 0x587171u; recomp_jump(c, 0x587173u); return;
}
__attribute__((noinline)) void fn_00587173(X86 *RECOMP_CTX c) {
    {   /* 00587173 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00587174 MOV ECX,EAX */
    {   /* 00587176 CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x58717bu);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x587176u; recomp_jump(c, 0x58717bu); return;
}
__attribute__((noinline)) void fn_0058717b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0058717b MOV ESI,EAX */
    c->eip = 0x58717du; recomp_jump(c, 0x587181u); return;  /* 0058717d JMP 0x587181 */
}
__attribute__((noinline)) void fn_0058717f(X86 *RECOMP_CTX c) {
    {   /* 0058717f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58717fu; recomp_jump(c, 0x587181u); return;
}
__attribute__((noinline)) void fn_00587181(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00587181 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 00587184 MOV ECX,dword ptr [ESI] */
    {   /* 00587186 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587187 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587188 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 0058718e ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 00587191 MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 0058719c CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x5871a1u);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x58719cu; recomp_jump(c, 0x5871a1u); return;
}
__attribute__((noinline)) void fn_005871a1(X86 *RECOMP_CTX c) {
    {   /* 005871a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5871a3u; recomp_jump(c, 0x5871b8u); return; }  /* 005871a3 JNE 0x5871b8 */
    c->eip = 0x5871a3u; recomp_jump(c, 0x5871a5u); return;
}
__attribute__((noinline)) void fn_005871a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 005871a5 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 005871ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005871ac ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 005871af CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5871b4u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x5871afu; recomp_jump(c, 0x5871b4u); return;
}
__attribute__((noinline)) void fn_005871b4(X86 *RECOMP_CTX c) {
    {   /* 005871b4 INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x5871b4u; recomp_jump(c, 0x5871b8u); return;
}
__attribute__((noinline)) void fn_005871b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005871b8 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005871bc INC EBP */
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
    {   /* 005871bd CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5871bfu; recomp_jump(c, 0x587135u); return; }  /* 005871bf JL 0x587135 */
    c->eip = 0x5871bfu; recomp_jump(c, 0x5871c5u); return;
}
__attribute__((noinline)) void fn_005871c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005871c5 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005871c9 INC ECX */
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
    {   /* 005871ca CMP ECX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005871cc MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5871d0u; recomp_jump(c, 0x587120u); return; }  /* 005871d0 JL 0x587120 */
    c->eip = 0x5871d0u; recomp_jump(c, 0x5871d6u); return;
}
__attribute__((noinline)) void fn_005871d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 005871d6 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 005871da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5871dcu; recomp_jump(c, 0x5872c0u); return; }  /* 005871dc JE 0x5872c0 */
    c->eip = 0x5871dcu; recomp_jump(c, 0x5871e2u); return;
}
__attribute__((noinline)) void fn_005871e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005871e2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005871e6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005871e8 MOV dword ptr [ESP + 0x14],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5871f0u; recomp_jump(c, 0x5872c0u); return; }  /* 005871f0 JLE 0x5872c0 */
    c->eip = 0x5871f0u; recomp_jump(c, 0x5871f6u); return;
}
__attribute__((noinline)) void fn_005871f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 005871f6 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 005871fa ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 005871fd ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 00587200 MOV dword ptr [ESP + 0x34],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00587204 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x587208u; recomp_jump(c, 0x587210u); return;  /* 00587208 JMP 0x587210 */
}
__attribute__((noinline)) void fn_00587210(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00587210 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00587214 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00587218 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587219 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58721eu);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587219u; recomp_jump(c, 0x58721eu); return;
}
__attribute__((noinline)) void fn_0058721e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058721e MOV EDI,EAX */
    {   /* 00587220 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587220u; recomp_jump(c, 0x587222u); return;
}
__attribute__((noinline)) void fn_00587222(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00587222 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00587226 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587227 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58722cu);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587227u; recomp_jump(c, 0x58722cu); return;
}
__attribute__((noinline)) void fn_0058722c(X86 *RECOMP_CTX c) {
    {   /* 0058722c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58722eu; recomp_jump(c, 0x5872a2u); return; }  /* 0058722e JE 0x5872a2 */
    c->eip = 0x58722eu; recomp_jump(c, 0x587230u); return;
}
__attribute__((noinline)) void fn_00587230(X86 *RECOMP_CTX c) {
    {   /* 00587230 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587232u; recomp_jump(c, 0x5872a2u); return; }  /* 00587232 JE 0x5872a2 */
    c->eip = 0x587232u; recomp_jump(c, 0x587234u); return;
}
__attribute__((noinline)) void fn_00587234(X86 *RECOMP_CTX c) {
    {   /* 00587234 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587235 MOV ECX,EDI */
    {   /* 00587237 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58723cu);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x587237u; recomp_jump(c, 0x58723cu); return;
}
__attribute__((noinline)) void fn_0058723c(X86 *RECOMP_CTX c) {
    {   /* 0058723c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58723eu; recomp_jump(c, 0x5872a2u); return; }  /* 0058723e JE 0x5872a2 */
    c->eip = 0x58723eu; recomp_jump(c, 0x587240u); return;
}
__attribute__((noinline)) void fn_00587240(X86 *RECOMP_CTX c) {
    {   /* 00587240 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587242 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587247u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x587242u; recomp_jump(c, 0x587247u); return;
}
__attribute__((noinline)) void fn_00587247(X86 *RECOMP_CTX c) {
    {   /* 00587247 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0058724a MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0058724e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x3u));  /* 00587250 MOV dword ptr [ESP + 0x98],0x3 */
    if (c->eflags_zf) { c->eip = 0x58725bu; recomp_jump(c, 0x587269u); return; }  /* 0058725b JE 0x587269 */
    c->eip = 0x58725bu; recomp_jump(c, 0x58725du); return;
}
__attribute__((noinline)) void fn_0058725d(X86 *RECOMP_CTX c) {
    {   /* 0058725d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058725e MOV ECX,EAX */
    {   /* 00587260 CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x587265u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x587260u; recomp_jump(c, 0x587265u); return;
}
__attribute__((noinline)) void fn_00587265(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00587265 MOV ESI,EAX */
    c->eip = 0x587267u; recomp_jump(c, 0x58726bu); return;  /* 00587267 JMP 0x58726b */
}
__attribute__((noinline)) void fn_00587269(X86 *RECOMP_CTX c) {
    {   /* 00587269 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587269u; recomp_jump(c, 0x58726bu); return;
}
__attribute__((noinline)) void fn_0058726b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0058726b MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 0058726e MOV ECX,dword ptr [ESI] */
    {   /* 00587270 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587271 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587272 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587278 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 0058727b MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587286 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x58728bu);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587286u; recomp_jump(c, 0x58728bu); return;
}
__attribute__((noinline)) void fn_0058728b(X86 *RECOMP_CTX c) {
    {   /* 0058728b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58728du; recomp_jump(c, 0x5872a2u); return; }  /* 0058728d JNE 0x5872a2 */
    c->eip = 0x58728du; recomp_jump(c, 0x58728fu); return;
}
__attribute__((noinline)) void fn_0058728f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 0058728f MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587295 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587296 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 00587299 CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x58729eu);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x587299u; recomp_jump(c, 0x58729eu); return;
}
__attribute__((noinline)) void fn_0058729e(X86 *RECOMP_CTX c) {
    {   /* 0058729e INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x58729eu; recomp_jump(c, 0x5872a2u); return;
}
__attribute__((noinline)) void fn_005872a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005872a2 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005872a6 INC EBP */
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
    {   /* 005872a7 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5872a9u; recomp_jump(c, 0x587222u); return; }  /* 005872a9 JL 0x587222 */
    c->eip = 0x5872a9u; recomp_jump(c, 0x5872afu); return;
}
__attribute__((noinline)) void fn_005872af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005872af MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005872b3 INC ECX */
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
    {   /* 005872b4 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005872b6 MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5872bau; recomp_jump(c, 0x587210u); return; }  /* 005872ba JL 0x587210 */
    c->eip = 0x5872bau; recomp_jump(c, 0x5872c0u); return;
}
__attribute__((noinline)) void fn_005872c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 005872c0 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 005872c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5872c6u; recomp_jump(c, 0x587496u); return; }  /* 005872c6 JE 0x587496 */
    c->eip = 0x5872c6u; recomp_jump(c, 0x5872ccu); return;
}
__attribute__((noinline)) void fn_005872cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005872cc MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005872d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005872d2 MOV dword ptr [ESP + 0x14],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5872dau; recomp_jump(c, 0x5873a4u); return; }  /* 005872da JLE 0x5873a4 */
    c->eip = 0x5872dau; recomp_jump(c, 0x5872e0u); return;
}
__attribute__((noinline)) void fn_005872e0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 005872e0 MOV EBX,dword ptr [ESP + 0x40] */
    {   /* 005872e4 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    c->eip = 0x5872e4u; recomp_jump(c, 0x5872e7u); return;
}
__attribute__((noinline)) void fn_005872e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005872e7 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 005872eb MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 005872ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005872f0 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 005872f3 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5872f8u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5872f3u; recomp_jump(c, 0x5872f8u); return;
}
__attribute__((noinline)) void fn_005872f8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005872f8 MOV EDI,EAX */
    {   /* 005872fa XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 005872fc LEA ESP,dword ptr [ESP] */
    c->eip = 0x5872fcu; recomp_jump(c, 0x587300u); return;
}
__attribute__((noinline)) void fn_00587300(X86 *RECOMP_CTX c) {
    {   /* 00587300 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00587301 MOV ECX,EBX */
    {   /* 00587303 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587308u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587303u; recomp_jump(c, 0x587308u); return;
}
__attribute__((noinline)) void fn_00587308(X86 *RECOMP_CTX c) {
    {   /* 00587308 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58730au; recomp_jump(c, 0x587386u); return; }  /* 0058730a JE 0x587386 */
    c->eip = 0x58730au; recomp_jump(c, 0x58730cu); return;
}
__attribute__((noinline)) void fn_0058730c(X86 *RECOMP_CTX c) {
    {   /* 0058730c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58730eu; recomp_jump(c, 0x587386u); return; }  /* 0058730e JE 0x587386 */
    c->eip = 0x58730eu; recomp_jump(c, 0x587310u); return;
}
__attribute__((noinline)) void fn_00587310(X86 *RECOMP_CTX c) {
    {   /* 00587310 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587311 MOV ECX,EDI */
    {   /* 00587313 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587318u);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x587313u; recomp_jump(c, 0x587318u); return;
}
__attribute__((noinline)) void fn_00587318(X86 *RECOMP_CTX c) {
    {   /* 00587318 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58731au; recomp_jump(c, 0x587386u); return; }  /* 0058731a JE 0x587386 */
    c->eip = 0x58731au; recomp_jump(c, 0x58731cu); return;
}
__attribute__((noinline)) void fn_0058731c(X86 *RECOMP_CTX c) {
    {   /* 0058731c PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058731e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587323u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58731eu; recomp_jump(c, 0x587323u); return;
}
__attribute__((noinline)) void fn_00587323(X86 *RECOMP_CTX c) {
    {   /* 00587323 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00587326 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0058732a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x4u));  /* 0058732c MOV dword ptr [ESP + 0x98],0x4 */
    if (c->eflags_zf) { c->eip = 0x587337u; recomp_jump(c, 0x587345u); return; }  /* 00587337 JE 0x587345 */
    c->eip = 0x587337u; recomp_jump(c, 0x587339u); return;
}
__attribute__((noinline)) void fn_00587339(X86 *RECOMP_CTX c) {
    {   /* 00587339 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058733a MOV ECX,EAX */
    {   /* 0058733c CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x587341u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x58733cu; recomp_jump(c, 0x587341u); return;
}
__attribute__((noinline)) void fn_00587341(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00587341 MOV ESI,EAX */
    c->eip = 0x587343u; recomp_jump(c, 0x587347u); return;  /* 00587343 JMP 0x587347 */
}
__attribute__((noinline)) void fn_00587345(X86 *RECOMP_CTX c) {
    {   /* 00587345 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587345u; recomp_jump(c, 0x587347u); return;
}
__attribute__((noinline)) void fn_00587347(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00587347 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 0058734a MOV ECX,dword ptr [ESI] */
    {   /* 0058734c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058734d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058734e MOV ECX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[1] + 0x94u));  /* 00587352 MOV ECX,dword ptr [ECX + 0x94] */
    {   /* 00587358 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 0058735b MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587366 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x58736bu);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587366u; recomp_jump(c, 0x58736bu); return;
}
__attribute__((noinline)) void fn_0058736b(X86 *RECOMP_CTX c) {
    {   /* 0058736b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58736du; recomp_jump(c, 0x587386u); return; }  /* 0058736d JNE 0x587386 */
    c->eip = 0x58736du; recomp_jump(c, 0x58736fu); return;
}
__attribute__((noinline)) void fn_0058736f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0058736f MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[2] + 0x94u));  /* 00587373 MOV ECX,dword ptr [EDX + 0x94] */
    {   /* 00587379 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058737a ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0058737d CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x587382u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x58737du; recomp_jump(c, 0x587382u); return;
}
__attribute__((noinline)) void fn_00587382(X86 *RECOMP_CTX c) {
    {   /* 00587382 INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x587382u; recomp_jump(c, 0x587386u); return;
}
__attribute__((noinline)) void fn_00587386(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00587386 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0058738a INC EBP */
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
    {   /* 0058738b CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x58738du; recomp_jump(c, 0x587300u); return; }  /* 0058738d JL 0x587300 */
    c->eip = 0x58738du; recomp_jump(c, 0x587393u); return;
}
__attribute__((noinline)) void fn_00587393(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00587393 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00587397 INC ECX */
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
    {   /* 00587398 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0058739a MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x58739eu; recomp_jump(c, 0x5872e7u); return; }  /* 0058739e JL 0x5872e7 */
    c->eip = 0x58739eu; recomp_jump(c, 0x5873a4u); return;
}
__attribute__((noinline)) void fn_005873a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 005873a4 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 005873a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5873aau; recomp_jump(c, 0x58757eu); return; }  /* 005873aa JE 0x58757e */
    c->eip = 0x5873aau; recomp_jump(c, 0x5873b0u); return;
}
__attribute__((noinline)) void fn_005873b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005873b0 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005873b4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005873b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005873b8 MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5873bcu; recomp_jump(c, 0x587496u); return; }  /* 005873bc JLE 0x587496 */
    c->eip = 0x5873bcu; recomp_jump(c, 0x5873c2u); return;
}
__attribute__((noinline)) void fn_005873c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 005873c2 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 005873c6 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 005873ca ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 005873cd ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 005873d0 MOV dword ptr [ESP + 0x2c],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 005873d4 MOV dword ptr [ESP + 0x28],EDX */
    c->eip = 0x5873d8u; recomp_jump(c, 0x5873e0u); return;  /* 005873d8 JMP 0x5873e0 */
}
__attribute__((noinline)) void fn_005873e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005873e0 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 005873e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005873e5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5873eau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5873e5u; recomp_jump(c, 0x5873eau); return;
}
__attribute__((noinline)) void fn_005873ea(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005873ea MOV EDI,EAX */
    {   /* 005873ec XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 005873ee MOV EDI,EDI */
    c->eip = 0x5873eeu; recomp_jump(c, 0x5873f0u); return;
}
__attribute__((noinline)) void fn_005873f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005873f0 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005873f4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005873f5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5873fau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5873f5u; recomp_jump(c, 0x5873fau); return;
}
__attribute__((noinline)) void fn_005873fa(X86 *RECOMP_CTX c) {
    {   /* 005873fa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5873fcu; recomp_jump(c, 0x587474u); return; }  /* 005873fc JE 0x587474 */
    c->eip = 0x5873fcu; recomp_jump(c, 0x5873feu); return;
}
__attribute__((noinline)) void fn_005873fe(X86 *RECOMP_CTX c) {
    {   /* 005873fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587400u; recomp_jump(c, 0x587474u); return; }  /* 00587400 JE 0x587474 */
    c->eip = 0x587400u; recomp_jump(c, 0x587402u); return;
}
__attribute__((noinline)) void fn_00587402(X86 *RECOMP_CTX c) {
    {   /* 00587402 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587403 MOV ECX,EDI */
    {   /* 00587405 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58740au);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x587405u; recomp_jump(c, 0x58740au); return;
}
__attribute__((noinline)) void fn_0058740a(X86 *RECOMP_CTX c) {
    {   /* 0058740a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58740cu; recomp_jump(c, 0x587474u); return; }  /* 0058740c JE 0x587474 */
    c->eip = 0x58740cu; recomp_jump(c, 0x58740eu); return;
}
__attribute__((noinline)) void fn_0058740e(X86 *RECOMP_CTX c) {
    {   /* 0058740e PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587410 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587415u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x587410u; recomp_jump(c, 0x587415u); return;
}
__attribute__((noinline)) void fn_00587415(X86 *RECOMP_CTX c) {
    {   /* 00587415 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00587418 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0058741c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x5u));  /* 0058741e MOV dword ptr [ESP + 0x98],0x5 */
    if (c->eflags_zf) { c->eip = 0x587429u; recomp_jump(c, 0x587437u); return; }  /* 00587429 JE 0x587437 */
    c->eip = 0x587429u; recomp_jump(c, 0x58742bu); return;
}
__attribute__((noinline)) void fn_0058742b(X86 *RECOMP_CTX c) {
    {   /* 0058742b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058742c MOV ECX,EAX */
    {   /* 0058742e CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x587433u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x58742eu; recomp_jump(c, 0x587433u); return;
}
__attribute__((noinline)) void fn_00587433(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00587433 MOV ESI,EAX */
    c->eip = 0x587435u; recomp_jump(c, 0x587439u); return;  /* 00587435 JMP 0x587439 */
}
__attribute__((noinline)) void fn_00587437(X86 *RECOMP_CTX c) {
    {   /* 00587437 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587437u; recomp_jump(c, 0x587439u); return;
}
__attribute__((noinline)) void fn_00587439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00587439 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 0058743c MOV ECX,dword ptr [ESI] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 0058743e MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 00587442 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587443 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587444 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 0058744a ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 0058744d MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587458 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x58745du);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587458u; recomp_jump(c, 0x58745du); return;
}
__attribute__((noinline)) void fn_0058745d(X86 *RECOMP_CTX c) {
    {   /* 0058745d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58745fu; recomp_jump(c, 0x587474u); return; }  /* 0058745f JNE 0x587474 */
    c->eip = 0x58745fu; recomp_jump(c, 0x587461u); return;
}
__attribute__((noinline)) void fn_00587461(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587461 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587467 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587468 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0058746b CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x587470u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x58746bu; recomp_jump(c, 0x587470u); return;
}
__attribute__((noinline)) void fn_00587470(X86 *RECOMP_CTX c) {
    {   /* 00587470 INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x587470u; recomp_jump(c, 0x587474u); return;
}
__attribute__((noinline)) void fn_00587474(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00587474 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00587478 INC EBP */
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
    {   /* 00587479 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x58747bu; recomp_jump(c, 0x5873f0u); return; }  /* 0058747b JL 0x5873f0 */
    c->eip = 0x58747bu; recomp_jump(c, 0x587481u); return;
}
__attribute__((noinline)) void fn_00587481(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00587481 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587485 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587489 INC EAX */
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
    {   /* 0058748a CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0058748c MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587490u; recomp_jump(c, 0x5873e0u); return; }  /* 00587490 JL 0x5873e0 */
    c->eip = 0x587490u; recomp_jump(c, 0x587496u); return;
}
__attribute__((noinline)) void fn_00587496(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00587496 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 0058749a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58749cu; recomp_jump(c, 0x58757eu); return; }  /* 0058749c JE 0x58757e */
    c->eip = 0x58749cu; recomp_jump(c, 0x5874a2u); return;
}
__attribute__((noinline)) void fn_005874a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005874a2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005874a6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005874a8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005874aa MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5874aeu; recomp_jump(c, 0x58757eu); return; }  /* 005874ae JLE 0x58757e */
    c->eip = 0x5874aeu; recomp_jump(c, 0x5874b4u); return;
}
__attribute__((noinline)) void fn_005874b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 005874b4 MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 005874b8 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 005874bc MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 005874c0 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 005874c3 ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 005874c6 MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 005874ca MOV dword ptr [ESP + 0x28],EDX */
    c->r[7] = c->r[7];  /* 005874ce MOV EDI,EDI */
    c->eip = 0x5874ceu; recomp_jump(c, 0x5874d0u); return;
}
__attribute__((noinline)) void fn_005874d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005874d0 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005874d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005874d5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5874dau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5874d5u; recomp_jump(c, 0x5874dau); return;
}
__attribute__((noinline)) void fn_005874da(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005874da MOV EDI,EAX */
    {   /* 005874dc XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 005874de MOV EDI,EDI */
    c->eip = 0x5874deu; recomp_jump(c, 0x5874e0u); return;
}
__attribute__((noinline)) void fn_005874e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005874e0 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005874e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005874e5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5874eau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5874e5u; recomp_jump(c, 0x5874eau); return;
}
__attribute__((noinline)) void fn_005874ea(X86 *RECOMP_CTX c) {
    {   /* 005874ea TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5874ecu; recomp_jump(c, 0x587560u); return; }  /* 005874ec JE 0x587560 */
    c->eip = 0x5874ecu; recomp_jump(c, 0x5874eeu); return;
}
__attribute__((noinline)) void fn_005874ee(X86 *RECOMP_CTX c) {
    {   /* 005874ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5874f0u; recomp_jump(c, 0x587560u); return; }  /* 005874f0 JE 0x587560 */
    c->eip = 0x5874f0u; recomp_jump(c, 0x5874f2u); return;
}
__attribute__((noinline)) void fn_005874f2(X86 *RECOMP_CTX c) {
    {   /* 005874f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005874f3 MOV ECX,EDI */
    {   /* 005874f5 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5874fau);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x5874f5u; recomp_jump(c, 0x5874fau); return;
}
__attribute__((noinline)) void fn_005874fa(X86 *RECOMP_CTX c) {
    {   /* 005874fa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5874fcu; recomp_jump(c, 0x587560u); return; }  /* 005874fc JE 0x587560 */
    c->eip = 0x5874fcu; recomp_jump(c, 0x5874feu); return;
}
__attribute__((noinline)) void fn_005874fe(X86 *RECOMP_CTX c) {
    {   /* 005874fe PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587500 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587505u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x587500u; recomp_jump(c, 0x587505u); return;
}
__attribute__((noinline)) void fn_00587505(X86 *RECOMP_CTX c) {
    {   /* 00587505 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00587508 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0058750c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x6u));  /* 0058750e MOV dword ptr [ESP + 0x98],0x6 */
    if (c->eflags_zf) { c->eip = 0x587519u; recomp_jump(c, 0x587527u); return; }  /* 00587519 JE 0x587527 */
    c->eip = 0x587519u; recomp_jump(c, 0x58751bu); return;
}
__attribute__((noinline)) void fn_0058751b(X86 *RECOMP_CTX c) {
    {   /* 0058751b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058751c MOV ECX,EAX */
    {   /* 0058751e CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x587523u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x58751eu; recomp_jump(c, 0x587523u); return;
}
__attribute__((noinline)) void fn_00587523(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00587523 MOV ESI,EAX */
    c->eip = 0x587525u; recomp_jump(c, 0x587529u); return;  /* 00587525 JMP 0x587529 */
}
__attribute__((noinline)) void fn_00587527(X86 *RECOMP_CTX c) {
    {   /* 00587527 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587527u; recomp_jump(c, 0x587529u); return;
}
__attribute__((noinline)) void fn_00587529(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00587529 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 0058752c MOV ECX,dword ptr [ESI] */
    {   /* 0058752e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058752f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587530 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587536 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 00587539 MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587544 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x587549u);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587544u; recomp_jump(c, 0x587549u); return;
}
__attribute__((noinline)) void fn_00587549(X86 *RECOMP_CTX c) {
    {   /* 00587549 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58754bu; recomp_jump(c, 0x587560u); return; }  /* 0058754b JNE 0x587560 */
    c->eip = 0x58754bu; recomp_jump(c, 0x58754du); return;
}
__attribute__((noinline)) void fn_0058754d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 0058754d MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587553 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587554 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 00587557 CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x58755cu);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x587557u; recomp_jump(c, 0x58755cu); return;
}
__attribute__((noinline)) void fn_0058755c(X86 *RECOMP_CTX c) {
    {   /* 0058755c INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x58755cu; recomp_jump(c, 0x587560u); return;
}
__attribute__((noinline)) void fn_00587560(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587560 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587564 INC EBP */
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
    {   /* 00587565 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587567u; recomp_jump(c, 0x5874e0u); return; }  /* 00587567 JL 0x5874e0 */
    c->eip = 0x587567u; recomp_jump(c, 0x58756du); return;
}
__attribute__((noinline)) void fn_0058756d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0058756d MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00587571 INC EAX */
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
    {   /* 00587572 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587574 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587578u; recomp_jump(c, 0x5874d0u); return; }  /* 00587578 JL 0x5874d0 */
    c->eip = 0x587578u; recomp_jump(c, 0x58757eu); return;
}
__attribute__((noinline)) void fn_0058757e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0058757e MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 00587582 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587584u; recomp_jump(c, 0x587846u); return; }  /* 00587584 JE 0x587846 */
    c->eip = 0x587584u; recomp_jump(c, 0x58758au); return;
}
__attribute__((noinline)) void fn_0058758a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0058758a MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0058758e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587590u; recomp_jump(c, 0x587754u); return; }  /* 00587590 JE 0x587754 */
    c->eip = 0x587590u; recomp_jump(c, 0x587596u); return;
}
__attribute__((noinline)) void fn_00587596(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587596 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0058759a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058759c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0058759e MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5875a2u; recomp_jump(c, 0x58766eu); return; }  /* 005875a2 JLE 0x58766e */
    c->eip = 0x5875a2u; recomp_jump(c, 0x5875a8u); return;
}
__attribute__((noinline)) void fn_005875a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 005875a8 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 005875ac MOV EDX,dword ptr [ESP + 0x40] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 005875b0 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 005875b4 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 005875b7 ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 005875ba MOV dword ptr [ESP + 0x34],ECX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 005875be MOV dword ptr [ESP + 0x2c],EDX */
    c->eip = 0x5875beu; recomp_jump(c, 0x5875c2u); return;
}
__attribute__((noinline)) void fn_005875c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005875c2 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 005875c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005875c7 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5875ccu);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5875c7u; recomp_jump(c, 0x5875ccu); return;
}
__attribute__((noinline)) void fn_005875cc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005875cc MOV EDI,EAX */
    {   /* 005875ce XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5875ceu; recomp_jump(c, 0x5875d0u); return;
}
__attribute__((noinline)) void fn_005875d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005875d0 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 005875d4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005875d5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5875dau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5875d5u; recomp_jump(c, 0x5875dau); return;
}
__attribute__((noinline)) void fn_005875da(X86 *RECOMP_CTX c) {
    {   /* 005875da TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5875dcu; recomp_jump(c, 0x587650u); return; }  /* 005875dc JE 0x587650 */
    c->eip = 0x5875dcu; recomp_jump(c, 0x5875deu); return;
}
__attribute__((noinline)) void fn_005875de(X86 *RECOMP_CTX c) {
    {   /* 005875de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5875e0u; recomp_jump(c, 0x587650u); return; }  /* 005875e0 JE 0x587650 */
    c->eip = 0x5875e0u; recomp_jump(c, 0x5875e2u); return;
}
__attribute__((noinline)) void fn_005875e2(X86 *RECOMP_CTX c) {
    {   /* 005875e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005875e3 MOV ECX,EDI */
    {   /* 005875e5 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5875eau);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x5875e5u; recomp_jump(c, 0x5875eau); return;
}
__attribute__((noinline)) void fn_005875ea(X86 *RECOMP_CTX c) {
    {   /* 005875ea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5875ecu; recomp_jump(c, 0x587650u); return; }  /* 005875ec JE 0x587650 */
    c->eip = 0x5875ecu; recomp_jump(c, 0x5875eeu); return;
}
__attribute__((noinline)) void fn_005875ee(X86 *RECOMP_CTX c) {
    {   /* 005875ee PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005875f0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5875f5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5875f0u; recomp_jump(c, 0x5875f5u); return;
}
__attribute__((noinline)) void fn_005875f5(X86 *RECOMP_CTX c) {
    {   /* 005875f5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005875f8 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005875fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x7u));  /* 005875fe MOV dword ptr [ESP + 0x98],0x7 */
    if (c->eflags_zf) { c->eip = 0x587609u; recomp_jump(c, 0x587617u); return; }  /* 00587609 JE 0x587617 */
    c->eip = 0x587609u; recomp_jump(c, 0x58760bu); return;
}
__attribute__((noinline)) void fn_0058760b(X86 *RECOMP_CTX c) {
    {   /* 0058760b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058760c MOV ECX,EAX */
    {   /* 0058760e CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x587613u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x58760eu; recomp_jump(c, 0x587613u); return;
}
__attribute__((noinline)) void fn_00587613(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00587613 MOV ESI,EAX */
    c->eip = 0x587615u; recomp_jump(c, 0x587619u); return;  /* 00587615 JMP 0x587619 */
}
__attribute__((noinline)) void fn_00587617(X86 *RECOMP_CTX c) {
    {   /* 00587617 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587617u; recomp_jump(c, 0x587619u); return;
}
__attribute__((noinline)) void fn_00587619(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00587619 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 0058761c MOV ECX,dword ptr [ESI] */
    {   /* 0058761e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058761f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587620 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587626 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 00587629 MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587634 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x587639u);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587634u; recomp_jump(c, 0x587639u); return;
}
__attribute__((noinline)) void fn_00587639(X86 *RECOMP_CTX c) {
    {   /* 00587639 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58763bu; recomp_jump(c, 0x587650u); return; }  /* 0058763b JNE 0x587650 */
    c->eip = 0x58763bu; recomp_jump(c, 0x58763du); return;
}
__attribute__((noinline)) void fn_0058763d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 0058763d MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587643 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587644 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 00587647 CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x58764cu);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x587647u; recomp_jump(c, 0x58764cu); return;
}
__attribute__((noinline)) void fn_0058764c(X86 *RECOMP_CTX c) {
    {   /* 0058764c INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x58764cu; recomp_jump(c, 0x587650u); return;
}
__attribute__((noinline)) void fn_00587650(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587650 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587654 INC EBP */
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
    {   /* 00587655 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587657u; recomp_jump(c, 0x5875d0u); return; }  /* 00587657 JL 0x5875d0 */
    c->eip = 0x587657u; recomp_jump(c, 0x58765du); return;
}
__attribute__((noinline)) void fn_0058765d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0058765d MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00587661 INC EAX */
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
    {   /* 00587662 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587664 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587668u; recomp_jump(c, 0x5875c2u); return; }  /* 00587668 JL 0x5875c2 */
    c->eip = 0x587668u; recomp_jump(c, 0x58766eu); return;
}
__attribute__((noinline)) void fn_0058766e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0058766e MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00587672 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587674u; recomp_jump(c, 0x587846u); return; }  /* 00587674 JE 0x587846 */
    c->eip = 0x587674u; recomp_jump(c, 0x58767au); return;
}
__attribute__((noinline)) void fn_0058767a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0058767a MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0058767e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00587680 MOV dword ptr [ESP + 0x14],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x587688u; recomp_jump(c, 0x587754u); return; }  /* 00587688 JLE 0x587754 */
    c->eip = 0x587688u; recomp_jump(c, 0x58768eu); return;
}
__attribute__((noinline)) void fn_0058768e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 0058768e MOV EBX,dword ptr [ESP + 0x44] */
    {   /* 00587692 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    c->eip = 0x587692u; recomp_jump(c, 0x587695u); return;
}
__attribute__((noinline)) void fn_00587695(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00587695 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00587699 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0058769d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058769e ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 005876a1 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5876a6u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5876a1u; recomp_jump(c, 0x5876a6u); return;
}
__attribute__((noinline)) void fn_005876a6(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005876a6 MOV EDI,EAX */
    {   /* 005876a8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[3];  /* 005876aa LEA EBX,dword ptr [EBX] */
    c->eip = 0x5876aau; recomp_jump(c, 0x5876b0u); return;
}
__attribute__((noinline)) void fn_005876b0(X86 *RECOMP_CTX c) {
    {   /* 005876b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005876b1 MOV ECX,EBX */
    {   /* 005876b3 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5876b8u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5876b3u; recomp_jump(c, 0x5876b8u); return;
}
__attribute__((noinline)) void fn_005876b8(X86 *RECOMP_CTX c) {
    {   /* 005876b8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5876bau; recomp_jump(c, 0x587736u); return; }  /* 005876ba JE 0x587736 */
    c->eip = 0x5876bau; recomp_jump(c, 0x5876bcu); return;
}
__attribute__((noinline)) void fn_005876bc(X86 *RECOMP_CTX c) {
    {   /* 005876bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5876beu; recomp_jump(c, 0x587736u); return; }  /* 005876be JE 0x587736 */
    c->eip = 0x5876beu; recomp_jump(c, 0x5876c0u); return;
}
__attribute__((noinline)) void fn_005876c0(X86 *RECOMP_CTX c) {
    {   /* 005876c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005876c1 MOV ECX,EDI */
    {   /* 005876c3 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5876c8u);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x5876c3u; recomp_jump(c, 0x5876c8u); return;
}
__attribute__((noinline)) void fn_005876c8(X86 *RECOMP_CTX c) {
    {   /* 005876c8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5876cau; recomp_jump(c, 0x587736u); return; }  /* 005876ca JE 0x587736 */
    c->eip = 0x5876cau; recomp_jump(c, 0x5876ccu); return;
}
__attribute__((noinline)) void fn_005876cc(X86 *RECOMP_CTX c) {
    {   /* 005876cc PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005876ce CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5876d3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5876ceu; recomp_jump(c, 0x5876d3u); return;
}
__attribute__((noinline)) void fn_005876d3(X86 *RECOMP_CTX c) {
    {   /* 005876d3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005876d6 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005876da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x8u));  /* 005876dc MOV dword ptr [ESP + 0x98],0x8 */
    if (c->eflags_zf) { c->eip = 0x5876e7u; recomp_jump(c, 0x5876f5u); return; }  /* 005876e7 JE 0x5876f5 */
    c->eip = 0x5876e7u; recomp_jump(c, 0x5876e9u); return;
}
__attribute__((noinline)) void fn_005876e9(X86 *RECOMP_CTX c) {
    {   /* 005876e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005876ea MOV ECX,EAX */
    {   /* 005876ec CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5876f1u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x5876ecu; recomp_jump(c, 0x5876f1u); return;
}
__attribute__((noinline)) void fn_005876f1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005876f1 MOV ESI,EAX */
    c->eip = 0x5876f3u; recomp_jump(c, 0x5876f7u); return;  /* 005876f3 JMP 0x5876f7 */
}
__attribute__((noinline)) void fn_005876f5(X86 *RECOMP_CTX c) {
    {   /* 005876f5 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5876f5u; recomp_jump(c, 0x5876f7u); return;
}
__attribute__((noinline)) void fn_005876f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 005876f7 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 005876fa MOV ECX,dword ptr [ESI] */
    {   /* 005876fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005876fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005876fe MOV ECX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[1] + 0x94u));  /* 00587702 MOV ECX,dword ptr [ECX + 0x94] */
    {   /* 00587708 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 0058770b MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587716 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x58771bu);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587716u; recomp_jump(c, 0x58771bu); return;
}
__attribute__((noinline)) void fn_0058771b(X86 *RECOMP_CTX c) {
    {   /* 0058771b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58771du; recomp_jump(c, 0x587736u); return; }  /* 0058771d JNE 0x587736 */
    c->eip = 0x58771du; recomp_jump(c, 0x58771fu); return;
}
__attribute__((noinline)) void fn_0058771f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0058771f MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[2] + 0x94u));  /* 00587723 MOV ECX,dword ptr [EDX + 0x94] */
    {   /* 00587729 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058772a ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0058772d CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x587732u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x58772du; recomp_jump(c, 0x587732u); return;
}
__attribute__((noinline)) void fn_00587732(X86 *RECOMP_CTX c) {
    {   /* 00587732 INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x587732u; recomp_jump(c, 0x587736u); return;
}
__attribute__((noinline)) void fn_00587736(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00587736 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0058773a INC EBP */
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
    {   /* 0058773b CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x58773du; recomp_jump(c, 0x5876b0u); return; }  /* 0058773d JL 0x5876b0 */
    c->eip = 0x58773du; recomp_jump(c, 0x587743u); return;
}
__attribute__((noinline)) void fn_00587743(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00587743 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00587747 INC ECX */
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
    {   /* 00587748 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0058774a MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x58774eu; recomp_jump(c, 0x587695u); return; }  /* 0058774e JL 0x587695 */
    c->eip = 0x58774eu; recomp_jump(c, 0x587754u); return;
}
__attribute__((noinline)) void fn_00587754(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00587754 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00587758 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58775au; recomp_jump(c, 0x587846u); return; }  /* 0058775a JE 0x587846 */
    c->eip = 0x58775au; recomp_jump(c, 0x587760u); return;
}
__attribute__((noinline)) void fn_00587760(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587760 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587764 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587766 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587768 MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x58776cu; recomp_jump(c, 0x587846u); return; }  /* 0058776c JLE 0x587846 */
    c->eip = 0x58776cu; recomp_jump(c, 0x587772u); return;
}
__attribute__((noinline)) void fn_00587772(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00587772 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 00587776 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 0058777a ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0058777d ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 00587780 MOV dword ptr [ESP + 0x34],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00587784 MOV dword ptr [ESP + 0x28],EDX */
    c->eip = 0x587788u; recomp_jump(c, 0x587790u); return;  /* 00587788 JMP 0x587790 */
}
__attribute__((noinline)) void fn_00587790(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00587790 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00587794 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587795 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58779au);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587795u; recomp_jump(c, 0x58779au); return;
}
__attribute__((noinline)) void fn_0058779a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058779a MOV EDI,EAX */
    {   /* 0058779c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0058779e MOV EDI,EDI */
    c->eip = 0x58779eu; recomp_jump(c, 0x5877a0u); return;
}
__attribute__((noinline)) void fn_005877a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005877a0 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005877a4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005877a5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5877aau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5877a5u; recomp_jump(c, 0x5877aau); return;
}
__attribute__((noinline)) void fn_005877aa(X86 *RECOMP_CTX c) {
    {   /* 005877aa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5877acu; recomp_jump(c, 0x587824u); return; }  /* 005877ac JE 0x587824 */
    c->eip = 0x5877acu; recomp_jump(c, 0x5877aeu); return;
}
__attribute__((noinline)) void fn_005877ae(X86 *RECOMP_CTX c) {
    {   /* 005877ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5877b0u; recomp_jump(c, 0x587824u); return; }  /* 005877b0 JE 0x587824 */
    c->eip = 0x5877b0u; recomp_jump(c, 0x5877b2u); return;
}
__attribute__((noinline)) void fn_005877b2(X86 *RECOMP_CTX c) {
    {   /* 005877b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005877b3 MOV ECX,EDI */
    {   /* 005877b5 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5877bau);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x5877b5u; recomp_jump(c, 0x5877bau); return;
}
__attribute__((noinline)) void fn_005877ba(X86 *RECOMP_CTX c) {
    {   /* 005877ba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5877bcu; recomp_jump(c, 0x587824u); return; }  /* 005877bc JE 0x587824 */
    c->eip = 0x5877bcu; recomp_jump(c, 0x5877beu); return;
}
__attribute__((noinline)) void fn_005877be(X86 *RECOMP_CTX c) {
    {   /* 005877be PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005877c0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5877c5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5877c0u; recomp_jump(c, 0x5877c5u); return;
}
__attribute__((noinline)) void fn_005877c5(X86 *RECOMP_CTX c) {
    {   /* 005877c5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005877c8 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005877cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0x9u));  /* 005877ce MOV dword ptr [ESP + 0x98],0x9 */
    if (c->eflags_zf) { c->eip = 0x5877d9u; recomp_jump(c, 0x5877e7u); return; }  /* 005877d9 JE 0x5877e7 */
    c->eip = 0x5877d9u; recomp_jump(c, 0x5877dbu); return;
}
__attribute__((noinline)) void fn_005877db(X86 *RECOMP_CTX c) {
    {   /* 005877db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005877dc MOV ECX,EAX */
    {   /* 005877de CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5877e3u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x5877deu; recomp_jump(c, 0x5877e3u); return;
}
__attribute__((noinline)) void fn_005877e3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005877e3 MOV ESI,EAX */
    c->eip = 0x5877e5u; recomp_jump(c, 0x5877e9u); return;  /* 005877e5 JMP 0x5877e9 */
}
__attribute__((noinline)) void fn_005877e7(X86 *RECOMP_CTX c) {
    {   /* 005877e7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5877e7u; recomp_jump(c, 0x5877e9u); return;
}
__attribute__((noinline)) void fn_005877e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 005877e9 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 005877ec MOV ECX,dword ptr [ESI] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 005877ee MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 005877f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005877f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 005877f4 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 005877fa ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 005877fd MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587808 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x58780du);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587808u; recomp_jump(c, 0x58780du); return;
}
__attribute__((noinline)) void fn_0058780d(X86 *RECOMP_CTX c) {
    {   /* 0058780d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58780fu; recomp_jump(c, 0x587824u); return; }  /* 0058780f JNE 0x587824 */
    c->eip = 0x58780fu; recomp_jump(c, 0x587811u); return;
}
__attribute__((noinline)) void fn_00587811(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587811 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587817 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587818 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0058781b CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x587820u);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x58781bu; recomp_jump(c, 0x587820u); return;
}
__attribute__((noinline)) void fn_00587820(X86 *RECOMP_CTX c) {
    {   /* 00587820 INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x587820u; recomp_jump(c, 0x587824u); return;
}
__attribute__((noinline)) void fn_00587824(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00587824 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00587828 INC EBP */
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
    {   /* 00587829 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x58782bu; recomp_jump(c, 0x5877a0u); return; }  /* 0058782b JL 0x5877a0 */
    c->eip = 0x58782bu; recomp_jump(c, 0x587831u); return;
}
__attribute__((noinline)) void fn_00587831(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00587831 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587835 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587839 INC EAX */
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
    {   /* 0058783a CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0058783c MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587840u; recomp_jump(c, 0x587790u); return; }  /* 00587840 JL 0x587790 */
    c->eip = 0x587840u; recomp_jump(c, 0x587846u); return;
}
__attribute__((noinline)) void fn_00587846(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 00587846 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0058784a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58784cu; recomp_jump(c, 0x58793eu); return; }  /* 0058784c JE 0x58793e */
    c->eip = 0x58784cu; recomp_jump(c, 0x587852u); return;
}
__attribute__((noinline)) void fn_00587852(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00587852 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00587856 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587858u; recomp_jump(c, 0x58793eu); return; }  /* 00587858 JE 0x58793e */
    c->eip = 0x587858u; recomp_jump(c, 0x58785eu); return;
}
__attribute__((noinline)) void fn_0058785e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0058785e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587862 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587864 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587866 MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x58786au; recomp_jump(c, 0x58793eu); return; }  /* 0058786a JLE 0x58793e */
    c->eip = 0x58786au; recomp_jump(c, 0x587870u); return;
}
__attribute__((noinline)) void fn_00587870(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00587870 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 00587874 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 00587878 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 0058787c ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0058787f ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 00587882 MOV dword ptr [ESP + 0x2c],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00587886 MOV dword ptr [ESP + 0x28],EDX */
    c->r[3] = c->r[3];  /* 0058788a LEA EBX,dword ptr [EBX] */
    c->eip = 0x58788au; recomp_jump(c, 0x587890u); return;
}
__attribute__((noinline)) void fn_00587890(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00587890 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 00587894 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587895 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58789au);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587895u; recomp_jump(c, 0x58789au); return;
}
__attribute__((noinline)) void fn_0058789a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058789a MOV EDI,EAX */
    {   /* 0058789c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0058789e MOV EDI,EDI */
    c->eip = 0x58789eu; recomp_jump(c, 0x5878a0u); return;
}
__attribute__((noinline)) void fn_005878a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005878a0 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005878a4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005878a5 CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5878aau);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x5878a5u; recomp_jump(c, 0x5878aau); return;
}
__attribute__((noinline)) void fn_005878aa(X86 *RECOMP_CTX c) {
    {   /* 005878aa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5878acu; recomp_jump(c, 0x587920u); return; }  /* 005878ac JE 0x587920 */
    c->eip = 0x5878acu; recomp_jump(c, 0x5878aeu); return;
}
__attribute__((noinline)) void fn_005878ae(X86 *RECOMP_CTX c) {
    {   /* 005878ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5878b0u; recomp_jump(c, 0x587920u); return; }  /* 005878b0 JE 0x587920 */
    c->eip = 0x5878b0u; recomp_jump(c, 0x5878b2u); return;
}
__attribute__((noinline)) void fn_005878b2(X86 *RECOMP_CTX c) {
    {   /* 005878b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005878b3 MOV ECX,EDI */
    {   /* 005878b5 CALL 0x4127d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5878bau);
        recomp_call(c, 0x4127d0u);
    }
    c->eip = 0x5878b5u; recomp_jump(c, 0x5878bau); return;
}
__attribute__((noinline)) void fn_005878ba(X86 *RECOMP_CTX c) {
    {   /* 005878ba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5878bcu; recomp_jump(c, 0x587920u); return; }  /* 005878bc JE 0x587920 */
    c->eip = 0x5878bcu; recomp_jump(c, 0x5878beu); return;
}
__attribute__((noinline)) void fn_005878be(X86 *RECOMP_CTX c) {
    {   /* 005878be PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005878c0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5878c5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5878c0u; recomp_jump(c, 0x5878c5u); return;
}
__attribute__((noinline)) void fn_005878c5(X86 *RECOMP_CTX c) {
    {   /* 005878c5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005878c8 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005878cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(0xau));  /* 005878ce MOV dword ptr [ESP + 0x98],0xa */
    if (c->eflags_zf) { c->eip = 0x5878d9u; recomp_jump(c, 0x5878e7u); return; }  /* 005878d9 JE 0x5878e7 */
    c->eip = 0x5878d9u; recomp_jump(c, 0x5878dbu); return;
}
__attribute__((noinline)) void fn_005878db(X86 *RECOMP_CTX c) {
    {   /* 005878db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005878dc MOV ECX,EAX */
    {   /* 005878de CALL 0x414270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5878e3u);
        recomp_call(c, 0x414270u);
    }
    c->eip = 0x5878deu; recomp_jump(c, 0x5878e3u); return;
}
__attribute__((noinline)) void fn_005878e3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005878e3 MOV ESI,EAX */
    c->eip = 0x5878e5u; recomp_jump(c, 0x5878e9u); return;  /* 005878e5 JMP 0x5878e9 */
}
__attribute__((noinline)) void fn_005878e7(X86 *RECOMP_CTX c) {
    {   /* 005878e7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5878e7u; recomp_jump(c, 0x5878e9u); return;
}
__attribute__((noinline)) void fn_005878e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 005878e9 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 005878ec MOV ECX,dword ptr [ESI] */
    {   /* 005878ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005878ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 005878f0 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 005878f6 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xffffffffu));  /* 005878f9 MOV dword ptr [ESP + 0xa0],0xffffffff */
    {   /* 00587904 CALL 0x414520 */
        c->r[4] -= 4; wr32(c->r[4], 0x587909u);
        recomp_call(c, 0x414520u);
    }
    c->eip = 0x587904u; recomp_jump(c, 0x587909u); return;
}
__attribute__((noinline)) void fn_00587909(X86 *RECOMP_CTX c) {
    {   /* 00587909 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58790bu; recomp_jump(c, 0x587920u); return; }  /* 0058790b JNE 0x587920 */
    c->eip = 0x58790bu; recomp_jump(c, 0x58790du); return;
}
__attribute__((noinline)) void fn_0058790d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 0058790d MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587913 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587914 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 00587917 CALL 0x414460 */
        c->r[4] -= 4; wr32(c->r[4], 0x58791cu);
        recomp_call(c, 0x414460u);
    }
    c->eip = 0x587917u; recomp_jump(c, 0x58791cu); return;
}
__attribute__((noinline)) void fn_0058791c(X86 *RECOMP_CTX c) {
    {   /* 0058791c INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x58791cu; recomp_jump(c, 0x587920u); return;
}
__attribute__((noinline)) void fn_00587920(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587920 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587924 INC EBP */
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
    {   /* 00587925 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587927u; recomp_jump(c, 0x5878a0u); return; }  /* 00587927 JL 0x5878a0 */
    c->eip = 0x587927u; recomp_jump(c, 0x58792du); return;
}
__attribute__((noinline)) void fn_0058792d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0058792d MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00587931 INC EAX */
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
    {   /* 00587932 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587934 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587938u; recomp_jump(c, 0x587890u); return; }  /* 00587938 JL 0x587890 */
    c->eip = 0x587938u; recomp_jump(c, 0x58793eu); return;
}
__attribute__((noinline)) void fn_0058793e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 0058793e MOV EBX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 00587942 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00587945 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00587948 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587949 CALL 0x467a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x58794eu);
        recomp_call(c, 0x467a70u);
    }
    c->eip = 0x587949u; recomp_jump(c, 0x58794eu); return;
}
__attribute__((noinline)) void fn_0058794e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0058794e MOVZX ECX,AL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 00587951 MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587955 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 0058795b ADD ESP,0x4 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0058795e FILD dword ptr [ESP + 0x10] */
    {   /* 00587962 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00587965 MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0058796d MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 00587975 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00587979 MOV dword ptr [ESP + 0x20],0x0 */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x0u));  /* 00587981 MOV byte ptr [ESP + 0x2c],0x0 */
    {   /* 00587986 CALL 0x4144d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58798bu);
        recomp_call(c, 0x4144d0u);
    }
    c->eip = 0x587986u; recomp_jump(c, 0x58798bu); return;
}
__attribute__((noinline)) void fn_0058798b(X86 *RECOMP_CTX c) {
    {   /* 0058798b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58798du; recomp_jump(c, 0x587994u); return; }  /* 0058798d JE 0x587994 */
    c->eip = 0x58798du; recomp_jump(c, 0x58798fu); return;
}
__attribute__((noinline)) void fn_0058798f(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x1u));  /* 0058798f MOV byte ptr [ESP + 0x2c],0x1 */
    c->eip = 0x58798fu; recomp_jump(c, 0x587994u); return;
}
__attribute__((noinline)) void fn_00587994(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 00587994 MOV EAX,dword ptr [EBX + 0x7c] */
    {   /* 00587997 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587999u; recomp_jump(c, 0x5879b6u); return; }  /* 00587999 JE 0x5879b6 */
    c->eip = 0x587999u; recomp_jump(c, 0x58799bu); return;
}
__attribute__((noinline)) void fn_0058799b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0058799b MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0058799e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058799f CALL 0x467a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5879a4u);
        recomp_call(c, 0x467a70u);
    }
    c->eip = 0x58799fu; recomp_jump(c, 0x5879a4u); return;
}
__attribute__((noinline)) void fn_005879a4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 005879a4 MOVZX EDX,AL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 005879a7 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 005879ab ADD ESP,0x4 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005879ae FILD dword ptr [ESP + 0x10] */
    {   /* 005879b2 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5879b2u; recomp_jump(c, 0x5879b6u); return;
}
__attribute__((noinline)) void fn_005879b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x84u));  /* 005879b6 MOV EAX,dword ptr [EBX + 0x84] */
    {   /* 005879bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5879beu; recomp_jump(c, 0x5879dbu); return; }  /* 005879be JE 0x5879db */
    c->eip = 0x5879beu; recomp_jump(c, 0x5879c0u); return;
}
__attribute__((noinline)) void fn_005879c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005879c0 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005879c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005879c4 CALL 0x467a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5879c9u);
        recomp_call(c, 0x467a70u);
    }
    c->eip = 0x5879c4u; recomp_jump(c, 0x5879c9u); return;
}
__attribute__((noinline)) void fn_005879c9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 005879c9 MOVZX EAX,AL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005879cc MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005879d0 ADD ESP,0x4 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005879d3 FILD dword ptr [ESP + 0x10] */
    {   /* 005879d7 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5879d7u; recomp_jump(c, 0x5879dbu); return;
}
__attribute__((noinline)) void fn_005879db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x80u));  /* 005879db MOV EAX,dword ptr [EBX + 0x80] */
    {   /* 005879e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5879e3u; recomp_jump(c, 0x587a00u); return; }  /* 005879e3 JE 0x587a00 */
    c->eip = 0x5879e3u; recomp_jump(c, 0x5879e5u); return;
}
__attribute__((noinline)) void fn_005879e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005879e5 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005879e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005879e9 CALL 0x467a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5879eeu);
        recomp_call(c, 0x467a70u);
    }
    c->eip = 0x5879e9u; recomp_jump(c, 0x5879eeu); return;
}
__attribute__((noinline)) void fn_005879ee(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 005879ee MOVZX ECX,AL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005879f1 MOV dword ptr [ESP + 0x14],ECX */
    {   /* 005879f5 ADD ESP,0x4 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005879f8 FILD dword ptr [ESP + 0x10] */
    {   /* 005879fc FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5879fcu; recomp_jump(c, 0x587a00u); return;
}
__attribute__((noinline)) void fn_00587a00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00587a00 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00587a06 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587a08 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a0a CALL 0x5d22b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587a0fu);
        recomp_call(c, 0x5d22b0u);
    }
    c->eip = 0x587a0au; recomp_jump(c, 0x587a0fu); return;
}
__attribute__((noinline)) void fn_00587a0f(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 00587a0f FST float ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00587a13 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00587a17 FSTP float ptr [EBX + 0x88] */
        wrf32((c->r[3] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 00587a1d MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 00587a21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587a22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587a23 CALL 0x53ca60 */
        c->r[4] -= 4; wr32(c->r[4], 0x587a28u);
        recomp_call(c, 0x53ca60u);
    }
    c->eip = 0x587a23u; recomp_jump(c, 0x587a28u); return;
}
__attribute__((noinline)) void fn_00587a28(X86 *RECOMP_CTX c) {
    {   /* 00587a28 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00587a2c ADD ESP,0x8 */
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
    {   /* 00587a2f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587a2fu; recomp_jump(c, 0x587a31u); return;
}
__attribute__((noinline)) void fn_00587a31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587a31 MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587a37 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587a38 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 00587a3b MOV dword ptr [ESP + 0x2c],0x3f800000 */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 00587a43 MOV dword ptr [ESP + 0x38],0x3f800000 */
    {   /* 00587a4b CALL 0x4143e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587a50u);
        recomp_call(c, 0x4143e0u);
    }
    c->eip = 0x587a4bu; recomp_jump(c, 0x587a50u); return;
}
__attribute__((noinline)) void fn_00587a50(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00587a50 MOV EDI,EAX */
    {   /* 00587a52 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587a54u; recomp_jump(c, 0x587ca0u); return; }  /* 00587a54 JE 0x587ca0 */
    c->eip = 0x587a54u; recomp_jump(c, 0x587a5au); return;
}
__attribute__((noinline)) void fn_00587a5a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00587a5a MOV ECX,EDI */
    {   /* 00587a5c CALL 0x412a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x587a61u);
        recomp_call(c, 0x412a60u);
    }
    c->eip = 0x587a5cu; recomp_jump(c, 0x587a61u); return;
}
__attribute__((noinline)) void fn_00587a61(X86 *RECOMP_CTX c) {
    {   /* 00587a61 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 00587a63 MOV ECX,dword ptr [EDI + 0x1c] */
    wr8((c->r[4] + 0x48u), (uint8_t)((uint8_t)c->r[0]));  /* 00587a66 MOV byte ptr [ESP + 0x48],AL */
    if (c->eflags_zf) { c->eip = 0x587a6au; recomp_jump(c, 0x587a85u); return; }  /* 00587a6a JE 0x587a85 */
    c->eip = 0x587a6au; recomp_jump(c, 0x587a6cu); return;
}
__attribute__((noinline)) void fn_00587a6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 00587a6c MOV EAX,dword ptr [EBX + 0x7c] */
    {   /* 00587a6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587a71u; recomp_jump(c, 0x587a9fu); return; }  /* 00587a71 JE 0x587a9f */
    c->eip = 0x587a71u; recomp_jump(c, 0x587a73u); return;
}
__attribute__((noinline)) void fn_00587a73(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x80u));  /* 00587a73 MOV ESI,dword ptr [EBX + 0x80] */
    {   /* 00587a79 NEG ESI */
        uint32_t b_ = c->r[6], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a7b SBB ESI,ESI */
        uint32_t a_ = c->r[6], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a7d AND ESI,0x3 */
        uint32_t r_ = (c->r[6] & 0x3u) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a80 ADD ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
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
    c->eip = 0x587a83u; recomp_jump(c, 0x587aaeu); return;  /* 00587a83 JMP 0x587aae */
}
__attribute__((noinline)) void fn_00587a85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x84u));  /* 00587a85 MOV EAX,dword ptr [EBX + 0x84] */
    {   /* 00587a8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587a8du; recomp_jump(c, 0x587a9fu); return; }  /* 00587a8d JE 0x587a9f */
    c->eip = 0x587a8du; recomp_jump(c, 0x587a8fu); return;
}
__attribute__((noinline)) void fn_00587a8f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x80u));  /* 00587a8f MOV ESI,dword ptr [EBX + 0x80] */
    {   /* 00587a95 NEG ESI */
        uint32_t b_ = c->r[6], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a97 SBB ESI,ESI */
        uint32_t a_ = c->r[6], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a99 AND ESI,0x3 */
        uint32_t r_ = (c->r[6] & 0x3u) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587a9c INC ESI */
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
    c->eip = 0x587a9du; recomp_jump(c, 0x587aaeu); return;  /* 00587a9d JMP 0x587aae */
}
__attribute__((noinline)) void fn_00587a9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x80u));  /* 00587a9f MOV EAX,dword ptr [EBX + 0x80] */
    {   /* 00587aa5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587aa7u; recomp_jump(c, 0x587aaeu); return; }  /* 00587aa7 JE 0x587aae */
    c->eip = 0x587aa7u; recomp_jump(c, 0x587aa9u); return;
}
__attribute__((noinline)) void fn_00587aa9(X86 *RECOMP_CTX c) {
    c->r[6] = 0x3u;  /* 00587aa9 MOV ESI,0x3 */
    c->eip = 0x587aa9u; recomp_jump(c, 0x587aaeu); return;
}
__attribute__((noinline)) void fn_00587aae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 00587aae MOV EDX,dword ptr [ECX + 0x5c] */
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 00587ab1 MOV EAX,dword ptr [ECX + 0x58] */
    c->r[1] = c->r[0];  /* 00587ab4 MOV ECX,EAX */
    {   /* 00587ab6 AND ECX,0x80 */
        uint32_t r_ = (c->r[1] & 0x80u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00587abc MOV dword ptr [ESP + 0x10],EDX */
    if (!c->eflags_zf) { c->eip = 0x587ac0u; recomp_jump(c, 0x587affu); return; }  /* 00587ac0 JNE 0x587aff */
    c->eip = 0x587ac0u; recomp_jump(c, 0x587ac2u); return;
}
__attribute__((noinline)) void fn_00587ac2(X86 *RECOMP_CTX c) {
    {   /* 00587ac2 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x587ac5u; recomp_jump(c, 0x587affu); return; }  /* 00587ac5 JNE 0x587aff */
    c->eip = 0x587ac5u; recomp_jump(c, 0x587ac7u); return;
}
__attribute__((noinline)) void fn_00587ac7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00587ac7 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00587acb MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00587acf MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00587ad3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00587ad4 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00587ad8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 00587ad9 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 00587add PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00587ade MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00587ae2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00587ae3 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00587ae7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ae8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ae9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587aea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 00587aeb LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 00587aef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 00587af0 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 00587af4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587af5 CALL 0x53ca70 */
        c->r[4] -= 4; wr32(c->r[4], 0x587afau);
        recomp_call(c, 0x53ca70u);
    }
    c->eip = 0x587af5u; recomp_jump(c, 0x587afau); return;
}
__attribute__((noinline)) void fn_00587afa(X86 *RECOMP_CTX c) {
    {   /* 00587afa ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->eip = 0x587afdu; recomp_jump(c, 0x587b72u); return;  /* 00587afd JMP 0x587b72 */
}
__attribute__((noinline)) void fn_00587aff(X86 *RECOMP_CTX c) {
    {   /* 00587aff TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x587b01u; recomp_jump(c, 0x587b3cu); return; }  /* 00587b01 JNE 0x587b3c */
    c->eip = 0x587b01u; recomp_jump(c, 0x587b03u); return;
}
__attribute__((noinline)) void fn_00587b03(X86 *RECOMP_CTX c) {
    {   /* 00587b03 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587b06u; recomp_jump(c, 0x587b38u); return; }  /* 00587b06 JE 0x587b38 */
    c->eip = 0x587b06u; recomp_jump(c, 0x587b08u); return;
}
__attribute__((noinline)) void fn_00587b08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00587b08 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00587b0c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00587b10 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00587b14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00587b15 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00587b19 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 00587b1a MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 00587b1e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00587b1f MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00587b23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00587b24 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00587b28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b2a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 00587b2c LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 00587b30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b31 CALL 0x53cc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x587b36u);
        recomp_call(c, 0x53cc40u);
    }
    c->eip = 0x587b31u; recomp_jump(c, 0x587b36u); return;
}
__attribute__((noinline)) void fn_00587b36(X86 *RECOMP_CTX c) {
    c->eip = 0x587b36u; recomp_jump(c, 0x587b6fu); return;  /* 00587b36 JMP 0x587b6f */
}
__attribute__((noinline)) void fn_00587b38(X86 *RECOMP_CTX c) {
    {   /* 00587b38 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587b3au; recomp_jump(c, 0x587b72u); return; }  /* 00587b3a JE 0x587b72 */
    c->eip = 0x587b3au; recomp_jump(c, 0x587b3cu); return;
}
__attribute__((noinline)) void fn_00587b3c(X86 *RECOMP_CTX c) {
    {   /* 00587b3c TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x587b3fu; recomp_jump(c, 0x587b72u); return; }  /* 00587b3f JNE 0x587b72 */
    c->eip = 0x587b3fu; recomp_jump(c, 0x587b41u); return;
}
__attribute__((noinline)) void fn_00587b41(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00587b41 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00587b45 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00587b49 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00587b4d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 00587b4e MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 00587b52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 00587b53 MOV EAX,dword ptr [ESP + 0x50] */
    {   /* 00587b57 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00587b58 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00587b5c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00587b5d MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00587b61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b62 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b64 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x54u);  /* 00587b65 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 00587b69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587b6a CALL 0x53cd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x587b6fu);
        recomp_call(c, 0x53cd60u);
    }
    c->eip = 0x587b6au; recomp_jump(c, 0x587b6fu); return;
}
__attribute__((noinline)) void fn_00587b6f(X86 *RECOMP_CTX c) {
    {   /* 00587b6f ADD ESP,0x24 */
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
    c->eip = 0x587b6fu; recomp_jump(c, 0x587b72u); return;
}
__attribute__((noinline)) void fn_00587b72(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00587b72 FLD float ptr [ESP + 0x28] */
    {   /* 00587b76 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x587b7bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x587b76u; recomp_jump(c, 0x587b7bu); return;
}
__attribute__((noinline)) void fn_00587b7b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00587b7b MOV ECX,EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00587b7d MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 00587b81 FILD dword ptr [ESP + 0x24] */
    {   /* 00587b85 FSUBR float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00587b89 FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00587b8f FNSTSW AX */
    {   /* 00587b91 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x587b94u; recomp_jump(c, 0x587b9au); return; }  /* 00587b94 JP 0x587b9a */
    c->eip = 0x587b94u; recomp_jump(c, 0x587b96u); return;
}
__attribute__((noinline)) void fn_00587b96(X86 *RECOMP_CTX c) {
    {   /* 00587b96 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587b98u; recomp_jump(c, 0x587b9fu); return;  /* 00587b98 JMP 0x587b9f */
}
__attribute__((noinline)) void fn_00587b9a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 00587b9a MOV EAX,0x1 */
    c->eip = 0x587b9au; recomp_jump(c, 0x587b9fu); return;
}
__attribute__((noinline)) void fn_00587b9f(X86 *RECOMP_CTX c) {
    {   /* 00587b9f ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00587ba1 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 00587ba5 FILD dword ptr [ESP + 0x24] */
    {   /* 00587ba9 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00587bad FLD float ptr [ESP + 0x34] */
    {   /* 00587bb1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x587bb6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x587bb1u; recomp_jump(c, 0x587bb6u); return;
}
__attribute__((noinline)) void fn_00587bb6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00587bb6 MOV ECX,EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00587bb8 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 00587bbc FILD dword ptr [ESP + 0x24] */
    {   /* 00587bc0 FSUBR float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00587bc4 FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00587bca FNSTSW AX */
    {   /* 00587bcc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x587bcfu; recomp_jump(c, 0x587bd5u); return; }  /* 00587bcf JP 0x587bd5 */
    c->eip = 0x587bcfu; recomp_jump(c, 0x587bd1u); return;
}
__attribute__((noinline)) void fn_00587bd1(X86 *RECOMP_CTX c) {
    {   /* 00587bd1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587bd3u; recomp_jump(c, 0x587bdau); return;  /* 00587bd3 JMP 0x587bda */
}
__attribute__((noinline)) void fn_00587bd5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 00587bd5 MOV EAX,0x1 */
    c->eip = 0x587bd5u; recomp_jump(c, 0x587bdau); return;
}
__attribute__((noinline)) void fn_00587bda(X86 *RECOMP_CTX c) {
    {   /* 00587bda ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00587bdc MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 00587be0 FILD dword ptr [ESP + 0x24] */
    {   /* 00587be4 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00587be8 FLD float ptr [ESP + 0x28] */
    {   /* 00587bec CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x587bf1u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x587becu; recomp_jump(c, 0x587bf1u); return;
}
__attribute__((noinline)) void fn_00587bf1(X86 *RECOMP_CTX c) {
    {   /* 00587bf1 CMP EAX,0x1 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x587bf4u; recomp_jump(c, 0x587bfbu); return; }  /* 00587bf4 JGE 0x587bfb */
    c->eip = 0x587bf4u; recomp_jump(c, 0x587bf6u); return;
}
__attribute__((noinline)) void fn_00587bf6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 00587bf6 MOV EAX,0x1 */
    c->eip = 0x587bf6u; recomp_jump(c, 0x587bfbu); return;
}
__attribute__((noinline)) void fn_00587bfb(X86 *RECOMP_CTX c) {
    {   /* 00587bfb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587bfc MOV ECX,EDI */
    {   /* 00587bfe CALL 0x4129e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c03u);
        recomp_call(c, 0x4129e0u);
    }
    c->eip = 0x587bfeu; recomp_jump(c, 0x587c03u); return;
}
__attribute__((noinline)) void fn_00587c03(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00587c03 FLD float ptr [ESP + 0x34] */
    {   /* 00587c07 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c0cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x587c07u; recomp_jump(c, 0x587c0cu); return;
}
__attribute__((noinline)) void fn_00587c0c(X86 *RECOMP_CTX c) {
    {   /* 00587c0c CMP EAX,0x1 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x587c0fu; recomp_jump(c, 0x587c16u); return; }  /* 00587c0f JGE 0x587c16 */
    c->eip = 0x587c0fu; recomp_jump(c, 0x587c11u); return;
}
__attribute__((noinline)) void fn_00587c11(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 00587c11 MOV EAX,0x1 */
    c->eip = 0x587c11u; recomp_jump(c, 0x587c16u); return;
}
__attribute__((noinline)) void fn_00587c16(X86 *RECOMP_CTX c) {
    {   /* 00587c16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587c17 MOV ECX,EDI */
    {   /* 00587c19 CALL 0x412940 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c1eu);
        recomp_call(c, 0x412940u);
    }
    c->eip = 0x587c19u; recomp_jump(c, 0x587c1eu); return;
}
__attribute__((noinline)) void fn_00587c1e(X86 *RECOMP_CTX c) {
    {   /* 00587c1e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587c20 MOV ECX,EDI */
    {   /* 00587c22 CALL 0x412990 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c27u);
        recomp_call(c, 0x412990u);
    }
    c->eip = 0x587c22u; recomp_jump(c, 0x587c27u); return;
}
__attribute__((noinline)) void fn_00587c27(X86 *RECOMP_CTX c) {
    {   /* 00587c27 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c28 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00587c29 MOV ECX,EBX */
    {   /* 00587c2b CALL 0x586bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c30u);
        recomp_call(c, 0x586bc0u);
    }
    c->eip = 0x587c2bu; recomp_jump(c, 0x587c30u); return;
}
__attribute__((noinline)) void fn_00587c30(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0xa4u))) & 0xffu);  /* 00587c30 MOV AL,byte ptr [EBX + 0xa4] */
    {   /* 00587c36 CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587c38u; recomp_jump(c, 0x587c6eu); return; }  /* 00587c38 JE 0x587c6e */
    c->eip = 0x587c38u; recomp_jump(c, 0x587c3au); return;
}
__attribute__((noinline)) void fn_00587c3a(X86 *RECOMP_CTX c) {
    {   /* 00587c3a CMP AL,0x3 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587c3cu; recomp_jump(c, 0x587c6eu); return; }  /* 00587c3c JE 0x587c6e */
    c->eip = 0x587c3cu; recomp_jump(c, 0x587c3eu); return;
}
__attribute__((noinline)) void fn_00587c3e(X86 *RECOMP_CTX c) {
    {   /* 00587c3e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x587c40u; recomp_jump(c, 0x587c8cu); return; }  /* 00587c40 JNE 0x587c8c */
    c->eip = 0x587c40u; recomp_jump(c, 0x587c42u); return;
}
__attribute__((noinline)) void fn_00587c42(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4cu);  /* 00587c42 LEA ECX,dword ptr [ESP + 0x4c] */
    {   /* 00587c46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00587c47 MOV ECX,EDI */
    {   /* 00587c49 CALL 0x4132f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c4eu);
        recomp_call(c, 0x4132f0u);
    }
    c->eip = 0x587c49u; recomp_jump(c, 0x587c4eu); return;
}
__attribute__((noinline)) void fn_00587c4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xa0u));  /* 00587c4e MOV ECX,dword ptr [EBX + 0xa0] */
    c->r[2] = (c->r[4] + 0x4cu);  /* 00587c54 LEA EDX,dword ptr [ESP + 0x4c] */
    {   /* 00587c58 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c59 CALL 0x5750b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c5eu);
        recomp_call(c, 0x5750b0u);
    }
    c->eip = 0x587c59u; recomp_jump(c, 0x587c5eu); return;
}
__attribute__((noinline)) void fn_00587c5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00587c5e MOV ECX,EBX */
    wr8((c->r[3] + 0xa4u), (uint8_t)(0x1u));  /* 00587c60 MOV byte ptr [EBX + 0xa4],0x1 */
    {   /* 00587c67 CALL 0x5867c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c6cu);
        recomp_call(c, 0x5867c0u);
    }
    c->eip = 0x587c67u; recomp_jump(c, 0x587c6cu); return;
}
__attribute__((noinline)) void fn_00587c6c(X86 *RECOMP_CTX c) {
    c->eip = 0x587c6cu; recomp_jump(c, 0x587c8cu); return;  /* 00587c6c JMP 0x587c8c */
}
__attribute__((noinline)) void fn_00587c6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x2cu));  /* 00587c6e MOV ECX,dword ptr [EBX + 0x2c] */
    {   /* 00587c71 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c76 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c7bu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x587c76u; recomp_jump(c, 0x587c7bu); return;
}
__attribute__((noinline)) void fn_00587c7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587c7b MOV ECX,dword ptr [EBX + 0x94] */
    {   /* 00587c81 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c84 ADD ECX,0x28 */
        uint32_t a_ = c->r[1], b_ = 0x28u;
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
    {   /* 00587c87 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c8cu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x587c87u; recomp_jump(c, 0x587c8cu); return;
}
__attribute__((noinline)) void fn_00587c8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 00587c8c MOV ECX,dword ptr [EBX + 0x58] */
    {   /* 00587c8f PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c94 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587c99 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587c9eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x587c99u; recomp_jump(c, 0x587c9eu); return;
}
__attribute__((noinline)) void fn_00587c9e(X86 *RECOMP_CTX c) {
    c->eip = 0x587c9eu; recomp_jump(c, 0x587ca4u); return;  /* 00587c9e JMP 0x587ca4 */
}
__attribute__((noinline)) void fn_00587ca0(X86 *RECOMP_CTX c) {
    {   /* 00587ca0 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587ca2u; recomp_jump(c, 0x587cd5u); return; }  /* 00587ca2 JE 0x587cd5 */
    c->eip = 0x587ca2u; recomp_jump(c, 0x587ca4u); return;
}
__attribute__((noinline)) void fn_00587ca4(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xaddf70u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00587cae CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x587cb3u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x587caeu; recomp_jump(c, 0x587cb3u); return;
}
__attribute__((noinline)) void fn_00587cb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x94u));  /* 00587cb3 MOV ECX,dword ptr [EBX + 0x94] */
    wr32((c->r[1] + 0x78u), (uint32_t)(c->r[0]));  /* 00587cb9 MOV dword ptr [ECX + 0x78],EAX */
    c->r[0] = rd32((c->r[3] + 0x94u));  /* 00587cbc MOV EAX,dword ptr [EBX + 0x94] */
    {   /* 00587cc2 OR byte ptr [EAX + 0x7c],0x1 */
        uint32_t ad_ = (c->r[0] + 0x7cu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00587cc6 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00587cca INC EBP */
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
    {   /* 00587ccb CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x587ccdu; recomp_jump(c, 0x587a31u); return; }  /* 00587ccd JL 0x587a31 */
    c->eip = 0x587ccdu; recomp_jump(c, 0x587cd3u); return;
}
__attribute__((noinline)) void fn_00587cd3(X86 *RECOMP_CTX c) {
    c->eip = 0x587cd3u; recomp_jump(c, 0x587d10u); return;  /* 00587cd3 JMP 0x587d10 */
}
__attribute__((noinline)) void fn_00587cd5(X86 *RECOMP_CTX c) {
    {   /* 00587cd5 CMP byte ptr [EBX + 0xa4],0x2 */
        uint32_t ad_ = (c->r[3] + 0xa4u);
        uint32_t a_ = rd8(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587cdcu; recomp_jump(c, 0x587cfeu); return; }  /* 00587cdc JE 0x587cfe */
    c->eip = 0x587cdcu; recomp_jump(c, 0x587cdeu); return;
}
__attribute__((noinline)) void fn_00587cde(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf030u);  /* 00587cde MOV EDX,dword ptr [0xadf030] */
    c->r[1] = rd32((c->r[3] + 0xa0u));  /* 00587ce4 MOV ECX,dword ptr [EBX + 0xa0] */
    {   /* 00587cea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ceb CALL 0x5750b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587cf0u);
        recomp_call(c, 0x5750b0u);
    }
    c->eip = 0x587cebu; recomp_jump(c, 0x587cf0u); return;
}
__attribute__((noinline)) void fn_00587cf0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00587cf0 MOV ECX,EBX */
    {   /* 00587cf2 CALL 0x5867c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587cf7u);
        recomp_call(c, 0x5867c0u);
    }
    c->eip = 0x587cf2u; recomp_jump(c, 0x587cf7u); return;
}
__attribute__((noinline)) void fn_00587cf7(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0xa4u), (uint8_t)(0x0u));  /* 00587cf7 MOV byte ptr [EBX + 0xa4],0x0 */
    c->eip = 0x587cf7u; recomp_jump(c, 0x587cfeu); return;
}
__attribute__((noinline)) void fn_00587cfe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 00587cfe MOV ECX,dword ptr [EBX + 0x58] */
    {   /* 00587d01 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d06 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d0b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587d10u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x587d0bu; recomp_jump(c, 0x587d10u); return;
}
__attribute__((noinline)) void fn_00587d10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00587d10 MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 00587d17 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00587d18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00587d19 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00587d1a MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 00587d21 MOV ECX,dword ptr [ESP + 0x80] */
    {   /* 00587d28 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00587d29 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x587d2eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x587d29u; recomp_jump(c, 0x587d2eu); return;
}
__attribute__((noinline)) void fn_00587d2e(X86 *RECOMP_CTX c) {
    {   /* 00587d2e ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00587d34 RET */
}
__attribute__((noinline)) void fn_00587d40(X86 *RECOMP_CTX c) {
    {   /* 00587d40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d42 PUSH 0x9821ab */
        uint32_t v_ = 0x9821abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00587d47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00587d4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00587d4e MOV dword ptr FS:[0x0],ESP */
    {   /* 00587d55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d56 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d57 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d58 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d5a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00587d5c MOV EDI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 00587d5e MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 00587d64 MOV EAX,dword ptr [ECX] */
    {   /* 00587d66 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d68 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d6a CALL dword ptr [EAX + 0x39c] */
        uint32_t t_ = rd32((c->r[0] + 0x39cu));
        c->r[4] -= 4; wr32(c->r[4], 0x587d70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x587d6au; recomp_jump(c, 0x587d70u); return;
}
__attribute__((noinline)) void fn_00587d70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00587d70 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00587d75 INC dword ptr [EAX + 0x688] */
        uint32_t ad_ = (c->r[0] + 0x688u);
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
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 00587d7b MOV ECX,dword ptr [EDI + 0x94] */
    {   /* 00587d81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 00587d82 MOV ECX,dword ptr [0xad76b4] */
    {   /* 00587d88 CALL 0x444030 */
        c->r[4] -= 4; wr32(c->r[4], 0x587d8du);
        recomp_call(c, 0x444030u);
    }
    c->eip = 0x587d88u; recomp_jump(c, 0x587d8du); return;
}
__attribute__((noinline)) void fn_00587d8d(X86 *RECOMP_CTX c) {
    {   /* 00587d8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587d8fu; recomp_jump(c, 0x587da6u); return; }  /* 00587d8f JE 0x587da6 */
    c->eip = 0x587d8fu; recomp_jump(c, 0x587d91u); return;
}
__attribute__((noinline)) void fn_00587d91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00587d91 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00587d97 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587d9c CALL 0x4ceaf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587da1u);
        recomp_call(c, 0x4ceaf0u);
    }
    c->eip = 0x587d9cu; recomp_jump(c, 0x587da1u); return;
}
__attribute__((noinline)) void fn_00587da1(X86 *RECOMP_CTX c) {
    c->eip = 0x587da1u; recomp_jump(c, 0x587e78u); return;  /* 00587da1 JMP 0x587e78 */
}
__attribute__((noinline)) void fn_00587da6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x94u));  /* 00587da6 MOV EDX,dword ptr [EDI + 0x94] */
    c->r[1] = rd32(0xad76b4u);  /* 00587dac MOV ECX,dword ptr [0xad76b4] */
    {   /* 00587db2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587db3 CALL 0x448cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587db8u);
        recomp_call(c, 0x448cb0u);
    }
    c->eip = 0x587db3u; recomp_jump(c, 0x587db8u); return;
}
__attribute__((noinline)) void fn_00587db8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x94u));  /* 00587db8 MOV EAX,dword ptr [EDI + 0x94] */
    c->r[1] = rd32(0xad7800u);  /* 00587dbe MOV ECX,dword ptr [0xad7800] */
    {   /* 00587dc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587dc5 CALL 0x455a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x587dcau);
        recomp_call(c, 0x455a90u);
    }
    c->eip = 0x587dc5u; recomp_jump(c, 0x587dcau); return;
}
__attribute__((noinline)) void fn_00587dca(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x98u)));  /* 00587dca FLD float ptr [EDI + 0x98] */
    c->r[0] = rd32((c->r[7] + 0x94u));  /* 00587dd0 MOV EAX,dword ptr [EDI + 0x94] */
    {   /* 00587dd6 FSTP float ptr [EAX + 0x74] */
        wrf32((c->r[0] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 00587dd9 MOV ECX,dword ptr [EDI + 0x94] */
    {   /* 00587ddf ADD EAX,0x70 */
        uint32_t a_ = c->r[0], b_ = 0x70u;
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
    {   /* 00587de2 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 00587de5 CALL 0x4144d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587deau);
        recomp_call(c, 0x4144d0u);
    }
    c->eip = 0x587de5u; recomp_jump(c, 0x587deau); return;
}
__attribute__((noinline)) void fn_00587dea(X86 *RECOMP_CTX c) {
    {   /* 00587dea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x94u));  /* 00587dec MOV EAX,dword ptr [EDI + 0x94] */
    c->r[1] = (c->r[0] + 0x40u);  /* 00587df2 LEA ECX,dword ptr [EAX + 0x40] */
    if (c->eflags_zf) { c->eip = 0x587df5u; recomp_jump(c, 0x587e0au); return; }  /* 00587df5 JE 0x587e0a */
    c->eip = 0x587df5u; recomp_jump(c, 0x587df7u); return;
}
__attribute__((noinline)) void fn_00587df7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00587df7 MOV EDX,dword ptr [ECX] */
    {   /* 00587df9 PUSH 0xa277ac */
        uint32_t v_ = 0xa277acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587dfe CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x587e01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x587dfeu; recomp_jump(c, 0x587e01u); return;
}
__attribute__((noinline)) void fn_00587e01(X86 *RECOMP_CTX c) {
    {   /* 00587e01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e03 PUSH 0xa27784 */
        uint32_t v_ = 0xa27784u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x587e08u; recomp_jump(c, 0x587e1bu); return;  /* 00587e08 JMP 0x587e1b */
}
__attribute__((noinline)) void fn_00587e0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00587e0a MOV EAX,dword ptr [ECX] */
    {   /* 00587e0c PUSH 0xa27764 */
        uint32_t v_ = 0xa27764u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e11 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x587e14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x587e11u; recomp_jump(c, 0x587e14u); return;
}
__attribute__((noinline)) void fn_00587e14(X86 *RECOMP_CTX c) {
    {   /* 00587e14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e16 PUSH 0xa27740 */
        uint32_t v_ = 0xa27740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x587e16u; recomp_jump(c, 0x587e1bu); return;
}
__attribute__((noinline)) void fn_00587e1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x94u));  /* 00587e1b MOV EAX,dword ptr [EDI + 0x94] */
    {   /* 00587e21 ADD EAX,0x58 */
        uint32_t a_ = c->r[0], b_ = 0x58u;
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
    c->r[1] = (c->r[0] + 0x4u);  /* 00587e24 LEA ECX,dword ptr [EAX + 0x4] */
    {   /* 00587e27 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x587e2cu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x587e27u; recomp_jump(c, 0x587e2cu); return;
}
__attribute__((noinline)) void fn_00587e2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 00587e2c MOV ECX,dword ptr [EDI + 0x94] */
    {   /* 00587e32 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e34 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e36 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 00587e37 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00587e3d CALL 0x4ceaf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587e42u);
        recomp_call(c, 0x4ceaf0u);
    }
    c->eip = 0x587e3du; recomp_jump(c, 0x587e42u); return;
}
__attribute__((noinline)) void fn_00587e42(X86 *RECOMP_CTX c) {
    {   /* 00587e42 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e47 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587e4cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x587e47u; recomp_jump(c, 0x587e4cu); return;
}
__attribute__((noinline)) void fn_00587e4c(X86 *RECOMP_CTX c) {
    {   /* 00587e4c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587e4f MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00587e53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00587e55 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x587e5du; recomp_jump(c, 0x587e68u); return; }  /* 00587e5d JE 0x587e68 */
    c->eip = 0x587e5du; recomp_jump(c, 0x587e5fu); return;
}
__attribute__((noinline)) void fn_00587e5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00587e5f MOV ECX,EAX */
    {   /* 00587e61 CALL 0x412650 */
        c->r[4] -= 4; wr32(c->r[4], 0x587e66u);
        recomp_call(c, 0x412650u);
    }
    c->eip = 0x587e61u; recomp_jump(c, 0x587e66u); return;
}
__attribute__((noinline)) void fn_00587e66(X86 *RECOMP_CTX c) {
    c->eip = 0x587e66u; recomp_jump(c, 0x587e6au); return;  /* 00587e66 JMP 0x587e6a */
}
__attribute__((noinline)) void fn_00587e68(X86 *RECOMP_CTX c) {
    {   /* 00587e68 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x587e68u; recomp_jump(c, 0x587e6au); return;
}
__attribute__((noinline)) void fn_00587e6a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00587e6a MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[7] + 0x94u), (uint32_t)(c->r[0]));  /* 00587e72 MOV dword ptr [EDI + 0x94],EAX */
    c->eip = 0x587e72u; recomp_jump(c, 0x587e78u); return;
}
__attribute__((noinline)) void fn_00587e78(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadec78u);  /* 00587e78 MOV EDX,dword ptr [0xadec78] */
    {   /* 00587e7e PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e87 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e88 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x587e8du);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x587e88u; recomp_jump(c, 0x587e8du); return;
}
__attribute__((noinline)) void fn_00587e8d(X86 *RECOMP_CTX c) {
    {   /* 00587e8d PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587e8f CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x587e94u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x587e8fu; recomp_jump(c, 0x587e94u); return;
}
__attribute__((noinline)) void fn_00587e94(X86 *RECOMP_CTX c) {
    {   /* 00587e94 ADD ESP,0x14 */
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
    wr8((c->r[7] + 0xa4u), (uint8_t)(0x3u));  /* 00587e97 MOV byte ptr [EDI + 0xa4],0x3 */
    c->r[6] = (c->r[7] + 0xb0u);  /* 00587e9e LEA ESI,dword ptr [EDI + 0xb0] */
    c->r[5] = 0x4u;  /* 00587ea4 MOV EBP,0x4 */
    c->r[4] = c->r[4];  /* 00587ea9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x587ea9u; recomp_jump(c, 0x587eb0u); return;
}
__attribute__((noinline)) void fn_00587eb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00587eb0 MOV EAX,dword ptr [ESI] */
    {   /* 00587eb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587eb4u; recomp_jump(c, 0x587f56u); return; }  /* 00587eb4 JE 0x587f56 */
    c->eip = 0x587eb4u; recomp_jump(c, 0x587ebau); return;
}
__attribute__((noinline)) void fn_00587eba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00587eba MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00587ec0 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 00587ec3 MOV EDX,dword ptr [ECX] */
    {   /* 00587ec5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ec7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ec9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ecb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ecd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ecf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ed1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ed3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ed5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ed7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ed8 CALL dword ptr [EDX + 0x100] */
        uint32_t t_ = rd32((c->r[2] + 0x100u));
        c->r[4] -= 4; wr32(c->r[4], 0x587edeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x587ed8u; recomp_jump(c, 0x587edeu); return;
}
__attribute__((noinline)) void fn_00587ede(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00587ede MOV ECX,dword ptr [ESI] */
    {   /* 00587ee0 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x587ee5u);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x587ee0u; recomp_jump(c, 0x587ee5u); return;
}
__attribute__((noinline)) void fn_00587ee5(X86 *RECOMP_CTX c) {
    {   /* 00587ee5 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x587ee8u; recomp_jump(c, 0x587f26u); return; }  /* 00587ee8 JNE 0x587f26 */
    c->eip = 0x587ee8u; recomp_jump(c, 0x587eeau); return;
}
__attribute__((noinline)) void fn_00587eea(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 00587eea MOV EBX,dword ptr [ESI] */
    {   /* 00587eec TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x587eeeu; recomp_jump(c, 0x587f00u); return; }  /* 00587eee JE 0x587f00 */
    c->eip = 0x587eeeu; recomp_jump(c, 0x587ef0u); return;
}
__attribute__((noinline)) void fn_00587ef0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00587ef0 MOV ECX,EBX */
    {   /* 00587ef2 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587ef7u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x587ef2u; recomp_jump(c, 0x587ef7u); return;
}
__attribute__((noinline)) void fn_00587ef7(X86 *RECOMP_CTX c) {
    {   /* 00587ef7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587ef8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587efdu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x587ef8u; recomp_jump(c, 0x587efdu); return;
}
__attribute__((noinline)) void fn_00587efd(X86 *RECOMP_CTX c) {
    {   /* 00587efd ADD ESP,0x4 */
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
    c->eip = 0x587efdu; recomp_jump(c, 0x587f00u); return;
}
__attribute__((noinline)) void fn_00587f00(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 00587f00 MOV dword ptr [ESI],0x0 */
    c->r[1] = rd32(0xadf6d8u);  /* 00587f06 MOV ECX,dword ptr [0xadf6d8] */
    {   /* 00587f0c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xffffff90u));  /* 00587f0d MOV ECX,dword ptr [ESI + -0x70] */
    {   /* 00587f10 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587f15 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587f1au);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x587f15u; recomp_jump(c, 0x587f1au); return;
}
__attribute__((noinline)) void fn_00587f1a(X86 *RECOMP_CTX c) {
    {   /* 00587f1a PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587f1f PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x587f24u; recomp_jump(c, 0x587f4eu); return;  /* 00587f24 JMP 0x587f4e */
}
__attribute__((noinline)) void fn_00587f26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00587f26 MOV ECX,dword ptr [ESI] */
    {   /* 00587f28 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x587f2du);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x587f28u; recomp_jump(c, 0x587f2du); return;
}
__attribute__((noinline)) void fn_00587f2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00587f2d MOV ECX,dword ptr [ESI] */
    {   /* 00587f2f DEC EAX */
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
    {   /* 00587f30 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587f31 CALL 0x668b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x587f36u);
        recomp_call(c, 0x668b20u);
    }
    c->eip = 0x587f31u; recomp_jump(c, 0x587f36u); return;
}
__attribute__((noinline)) void fn_00587f36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00587f36 MOV ECX,dword ptr [ESI] */
    {   /* 00587f38 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x587f3du);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x587f38u; recomp_jump(c, 0x587f3du); return;
}
__attribute__((noinline)) void fn_00587f3d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00587f3d MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 00587f41 FILD dword ptr [ESP + 0x10] */
    {   /* 00587f45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587f46 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00587f49 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x587f49u; recomp_jump(c, 0x587f4eu); return;
}
__attribute__((noinline)) void fn_00587f4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xffffffb8u));  /* 00587f4e MOV ECX,dword ptr [ESI + -0x48] */
    {   /* 00587f51 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587f56u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x587f51u; recomp_jump(c, 0x587f56u); return;
}
__attribute__((noinline)) void fn_00587f56(X86 *RECOMP_CTX c) {
    {   /* 00587f56 ADD ESI,0x4 */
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
    {   /* 00587f59 DEC EBP */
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
    if (!c->eflags_zf) { c->eip = 0x587f5au; recomp_jump(c, 0x587eb0u); return; }  /* 00587f5a JNE 0x587eb0 */
    c->eip = 0x587f5au; recomp_jump(c, 0x587f60u); return;
}
__attribute__((noinline)) void fn_00587f60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00587f60 MOV ECX,EDI */
    {   /* 00587f62 CALL 0x586d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x587f67u);
        recomp_call(c, 0x586d60u);
    }
    c->eip = 0x587f62u; recomp_jump(c, 0x587f67u); return;
}
__attribute__((noinline)) void fn_00587f67(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00587f67 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00587f6b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00587f6c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00587f6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00587f6e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00587f6f MOV dword ptr FS:[0x0],ECX */
    {   /* 00587f76 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00587f79 RET */
}
__attribute__((noinline)) void fn_00587f80(X86 *RECOMP_CTX c) {
    {   /* 00587f80 SUB ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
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
    c->r[0] = rd32(0xad3404u);  /* 00587f86 MOV EAX,dword ptr [0xad3404] */
    {   /* 00587f8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587f8c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587f8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00587f8e MOV ESI,ECX */
    {   /* 00587f90 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00587f92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x118u), (uint32_t)(c->r[0]));  /* 00587f93 MOV dword ptr [ESP + 0x118],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00587f9a MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[5]));  /* 00587fa2 MOV dword ptr [ESI + 0x98],EBP */
    wr32((c->r[6] + 0x9cu), (uint32_t)(c->r[5]));  /* 00587fa8 MOV dword ptr [ESI + 0x9c],EBP */
    c->r[7] = (c->r[6] + 0xb0u);  /* 00587fae LEA EDI,dword ptr [ESI + 0xb0] */
    c->r[3] = 0x4u;  /* 00587fb4 MOV EBX,0x4 */
    c->r[4] = c->r[4];  /* 00587fb9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x587fb9u; recomp_jump(c, 0x587fc0u); return;
}
__attribute__((noinline)) void fn_00587fc0(X86 *RECOMP_CTX c) {
    {   /* 00587fc0 CMP dword ptr [EDI],EBP */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x587fc2u; recomp_jump(c, 0x587fe2u); return; }  /* 00587fc2 JE 0x587fe2 */
    c->eip = 0x587fc2u; recomp_jump(c, 0x587fc4u); return;
}
__attribute__((noinline)) void fn_00587fc4(X86 *RECOMP_CTX c) {
    {   /* 00587fc4 INC dword ptr [ESI + 0x9c] */
        uint32_t ad_ = (c->r[6] + 0x9cu);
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
    c->r[0] = rd32(c->r[7]);  /* 00587fca MOV EAX,dword ptr [EDI] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00587fcc MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00587fcf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587fd0 CALL 0x469bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587fd5u);
        recomp_call(c, 0x469bb0u);
    }
    c->eip = 0x587fd0u; recomp_jump(c, 0x587fd5u); return;
}
__attribute__((noinline)) void fn_00587fd5(X86 *RECOMP_CTX c) {
    {   /* 00587fd5 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00587fd9 ADD ESP,0x4 */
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
    {   /* 00587fdc FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x587fe0u; recomp_jump(c, 0x587ff4u); return;  /* 00587fe0 JMP 0x587ff4 */
}
__attribute__((noinline)) void fn_00587fe2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xffffffb8u));  /* 00587fe2 MOV ECX,dword ptr [EDI + -0x48] */
    {   /* 00587fe5 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587fea PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00587fef CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x587ff4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x587fefu; recomp_jump(c, 0x587ff4u); return;
}
__attribute__((noinline)) void fn_00587ff4(X86 *RECOMP_CTX c) {
    {   /* 00587ff4 ADD EDI,0x4 */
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
    {   /* 00587ff7 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x587ff8u; recomp_jump(c, 0x587fc0u); return; }  /* 00587ff8 JNE 0x587fc0 */
    c->eip = 0x587ff8u; recomp_jump(c, 0x587ffau); return;
}
__attribute__((noinline)) void fn_00587ffa(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x9cu)));  /* 00587ffa FILD dword ptr [ESI + 0x9c] */
    {   /* 00588000 FDIVR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 00588004 FSTP float ptr [ESI + 0x98] */
        wrf32((c->r[6] + 0x98u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xae2540u);  /* 0058800a MOV EAX,dword ptr [0xae2540] */
    c->r[7] = rd32((c->r[6] + c->r[0] * 4u + 0xb0u));  /* 0058800f MOV EDI,dword ptr [ESI + EAX*0x4 + 0xb0] */
    {   /* 00588016 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[6] + c->r[0] * 4u + 0x40u));  /* 00588018 MOV EBX,dword ptr [ESI + EAX*0x4 + 0x40] */
    c->r[5] = rd32((c->r[6] + c->r[0] * 4u + 0x68u));  /* 0058801c MOV EBP,dword ptr [ESI + EAX*0x4 + 0x68] */
    if (c->eflags_zf) { c->eip = 0x588020u; recomp_jump(c, 0x588093u); return; }  /* 00588020 JE 0x588093 */
    c->eip = 0x588020u; recomp_jump(c, 0x588022u); return;
}
__attribute__((noinline)) void fn_00588022(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00588022 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00588028 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00588029 MOV ECX,EDI */
    {   /* 0058802b CALL 0x47e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x588030u);
        recomp_call(c, 0x47e250u);
    }
    c->eip = 0x58802bu; recomp_jump(c, 0x588030u); return;
}
__attribute__((noinline)) void fn_00588030(X86 *RECOMP_CTX c) {
    {   /* 00588030 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588031 PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 00588036 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0058803a PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058803f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588040 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x588045u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x588040u; recomp_jump(c, 0x588045u); return;
}
__attribute__((noinline)) void fn_00588045(X86 *RECOMP_CTX c) {
    {   /* 00588045 ADD ESP,0x10 */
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
    c->r[0] = (c->r[4] + 0x14u);  /* 00588048 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0058804c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058804d PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00588052 MOV ECX,EBP */
    {   /* 00588054 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588059u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x588054u; recomp_jump(c, 0x588059u); return;
}
__attribute__((noinline)) void fn_00588059(X86 *RECOMP_CTX c) {
    {   /* 00588059 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058805e PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00588063 MOV ECX,EBP */
    {   /* 00588065 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58806au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588065u; recomp_jump(c, 0x58806au); return;
}
__attribute__((noinline)) void fn_0058806a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0058806a MOV ECX,EDI */
    {   /* 0058806c CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x588071u);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x58806cu; recomp_jump(c, 0x588071u); return;
}
__attribute__((noinline)) void fn_00588071(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00588071 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 00588075 FILD dword ptr [ESP + 0x10] */
    {   /* 00588079 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0058807a MOV ECX,EBP */
    {   /* 0058807c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058807f PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588084 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588089u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588084u; recomp_jump(c, 0x588089u); return;
}
__attribute__((noinline)) void fn_00588089(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00588089 MOV ECX,EDI */
    {   /* 0058808b CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x588090u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x58808bu; recomp_jump(c, 0x588090u); return;
}
__attribute__((noinline)) void fn_00588090(X86 *RECOMP_CTX c) {
    {   /* 00588090 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588091u; recomp_jump(c, 0x58809au); return;  /* 00588091 JMP 0x58809a */
}
__attribute__((noinline)) void fn_00588093(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf6d8u);  /* 00588093 MOV ECX,dword ptr [0xadf6d8] */
    {   /* 00588099 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588099u; recomp_jump(c, 0x58809au); return;
}
__attribute__((noinline)) void fn_0058809a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0058809a MOV ECX,EBX */
    {   /* 0058809c PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005880a1 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5880a6u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5880a1u; recomp_jump(c, 0x5880a6u); return;
}
__attribute__((noinline)) void fn_005880a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x120u))) & 0xffu);  /* 005880a6 MOV AL,byte ptr [ESP + 0x120] */
    {   /* 005880ad TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5880afu; recomp_jump(c, 0x5880d9u); return; }  /* 005880af JE 0x5880d9 */
    c->eip = 0x5880afu; recomp_jump(c, 0x5880b1u); return;
}
__attribute__((noinline)) void fn_005880b1(X86 *RECOMP_CTX c) {
    {   /* 005880b1 CMP byte ptr [ESI + 0xa4],0x3 */
        uint32_t ad_ = (c->r[6] + 0xa4u);
        uint32_t a_ = rd8(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5880b8u; recomp_jump(c, 0x5880c1u); return; }  /* 005880b8 JNE 0x5880c1 */
    c->eip = 0x5880b8u; recomp_jump(c, 0x5880bau); return;
}
__attribute__((noinline)) void fn_005880ba(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0xa4u), (uint8_t)(0x1u));  /* 005880ba MOV byte ptr [ESI + 0xa4],0x1 */
    c->eip = 0x5880bau; recomp_jump(c, 0x5880c1u); return;
}
__attribute__((noinline)) void fn_005880c1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005880c1 MOV ECX,EBX */
    {   /* 005880c3 CALL 0x580c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5880c8u);
        recomp_call(c, 0x580c30u);
    }
    c->eip = 0x5880c3u; recomp_jump(c, 0x5880c8u); return;
}
__attribute__((noinline)) void fn_005880c8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005880c8 MOV ECX,ESI */
    {   /* 005880ca CALL 0x586d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5880cfu);
        recomp_call(c, 0x586d60u);
    }
    c->eip = 0x5880cau; recomp_jump(c, 0x5880cfu); return;
}
__attribute__((noinline)) void fn_005880cf(X86 *RECOMP_CTX c) {
    wr32(0xae2540u, (uint32_t)(0x0u));  /* 005880cf MOV dword ptr [0xae2540],0x0 */
    c->eip = 0x5880cfu; recomp_jump(c, 0x5880d9u); return;
}
__attribute__((noinline)) void fn_005880d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x118u));  /* 005880d9 MOV ECX,dword ptr [ESP + 0x118] */
    {   /* 005880e0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005880e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005880e2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005880e3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005880e4 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5880e9u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5880e4u; recomp_jump(c, 0x5880e9u); return;
}
__attribute__((noinline)) void fn_005880e9(X86 *RECOMP_CTX c) {
    {   /* 005880e9 ADD ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005880ef RET 0x4 */
}
__attribute__((noinline)) void fn_00588100(X86 *RECOMP_CTX c) {
    {   /* 00588100 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588101 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00588103 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 00588109 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058810a CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58810fu);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x58810au; recomp_jump(c, 0x58810fu); return;
}
__attribute__((noinline)) void fn_0058810f(X86 *RECOMP_CTX c) {
    {   /* 0058810f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00588111 MOV EDI,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x588115u; recomp_jump(c, 0x588126u); return; }  /* 00588115 JE 0x588126 */
    c->eip = 0x588115u; recomp_jump(c, 0x588117u); return;
}
__attribute__((noinline)) void fn_00588117(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 00588117 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 0058811d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058811f CALL 0x572600 */
        c->r[4] -= 4; wr32(c->r[4], 0x588124u);
        recomp_call(c, 0x572600u);
    }
    c->eip = 0x58811fu; recomp_jump(c, 0x588124u); return;
}
__attribute__((noinline)) void fn_00588124(X86 *RECOMP_CTX c) {
    c->eip = 0x588124u; recomp_jump(c, 0x588137u); return;  /* 00588124 JMP 0x588137 */
}
__attribute__((noinline)) void fn_00588126(X86 *RECOMP_CTX c) {
    {   /* 00588126 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588129u; recomp_jump(c, 0x588130u); return; }  /* 00588129 JE 0x588130 */
    c->eip = 0x588129u; recomp_jump(c, 0x58812bu); return;
}
__attribute__((noinline)) void fn_0058812b(X86 *RECOMP_CTX c) {
    {   /* 0058812b CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58812eu; recomp_jump(c, 0x58813eu); return; }  /* 0058812e JNE 0x58813e */
    c->eip = 0x58812eu; recomp_jump(c, 0x588130u); return;
}
__attribute__((noinline)) void fn_00588130(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00588130 MOV ECX,ESI */
    {   /* 00588132 CALL 0x586490 */
        c->r[4] -= 4; wr32(c->r[4], 0x588137u);
        recomp_call(c, 0x586490u);
    }
    c->eip = 0x588132u; recomp_jump(c, 0x588137u); return;
}
__attribute__((noinline)) void fn_00588137(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00588137 MOV ECX,ESI */
    {   /* 00588139 CALL 0x5867c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58813eu);
        recomp_call(c, 0x5867c0u);
    }
    c->eip = 0x588139u; recomp_jump(c, 0x58813eu); return;
}
__attribute__((noinline)) void fn_0058813e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xfffffff8u);  /* 0058813e LEA EAX,dword ptr [EDI + -0x8] */
    {   /* 00588141 CMP EAX,0x7 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x588144u; recomp_jump(c, 0x5881a1u); return; }  /* 00588144 JA 0x5881a1 */
    c->eip = 0x588144u; recomp_jump(c, 0x588146u); return;
}
__attribute__((noinline)) void fn_00588146(X86 *RECOMP_CTX c) {
    {   /* 00588146 JMP dword ptr [EAX*0x4 + 0x5881a8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5881a8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0058814d(X86 *RECOMP_CTX c) {
    {   /* 0058814d CALL 0x585fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588152u);
        recomp_call(c, 0x585fb0u);
    }
    c->eip = 0x58814du; recomp_jump(c, 0x588152u); return;
}
__attribute__((noinline)) void fn_00588152(X86 *RECOMP_CTX c) {
    {   /* 00588152 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588153 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588154 RET 0x8 */
}
__attribute__((noinline)) void fn_00588157(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00588157 MOV ECX,ESI */
    {   /* 00588159 CALL 0x587d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x58815eu);
        recomp_call(c, 0x587d40u);
    }
    c->eip = 0x588159u; recomp_jump(c, 0x58815eu); return;
}
__attribute__((noinline)) void fn_0058815e(X86 *RECOMP_CTX c) {
    {   /* 0058815e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058815f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588160 RET 0x8 */
}
__attribute__((noinline)) void fn_00588163(X86 *RECOMP_CTX c) {
    wr32(0xae2540u, (uint32_t)(0x0u));  /* 00588163 MOV dword ptr [0xae2540],0x0 */
    c->eip = 0x58816du; recomp_jump(c, 0x588191u); return;  /* 0058816d JMP 0x588191 */
}
__attribute__((noinline)) void fn_0058816f(X86 *RECOMP_CTX c) {
    wr32(0xae2540u, (uint32_t)(0x1u));  /* 0058816f MOV dword ptr [0xae2540],0x1 */
    c->eip = 0x588179u; recomp_jump(c, 0x588191u); return;  /* 00588179 JMP 0x588191 */
}
__attribute__((noinline)) void fn_0058817b(X86 *RECOMP_CTX c) {
    wr32(0xae2540u, (uint32_t)(0x2u));  /* 0058817b MOV dword ptr [0xae2540],0x2 */
    c->eip = 0x588185u; recomp_jump(c, 0x588191u); return;  /* 00588185 JMP 0x588191 */
}
__attribute__((noinline)) void fn_00588187(X86 *RECOMP_CTX c) {
    wr32(0xae2540u, (uint32_t)(0x3u));  /* 00588187 MOV dword ptr [0xae2540],0x3 */
    c->eip = 0x588187u; recomp_jump(c, 0x588191u); return;
}
__attribute__((noinline)) void fn_00588191(X86 *RECOMP_CTX c) {
    {   /* 00588191 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588193 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588195 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588197 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588199 CALL 0x5c2e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x58819eu);
        recomp_call(c, 0x5c2e20u);
    }
    c->eip = 0x588199u; recomp_jump(c, 0x58819eu); return;
}
__attribute__((noinline)) void fn_0058819e(X86 *RECOMP_CTX c) {
    {   /* 0058819e ADD ESP,0x10 */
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
    c->eip = 0x58819eu; recomp_jump(c, 0x5881a1u); return;
}
__attribute__((noinline)) void fn_005881a1(X86 *RECOMP_CTX c) {
    {   /* 005881a1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005881a2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005881a3 RET 0x8 */
}
__attribute__((noinline)) void fn_005881d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 005881d0 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 005881d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881d5u; recomp_jump(c, 0x588223u); return; }  /* 005881d5 JE 0x588223 */
    c->eip = 0x5881d5u; recomp_jump(c, 0x5881d7u); return;
}
__attribute__((noinline)) void fn_005881d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x2cu));  /* 005881d7 MOV EAX,dword ptr [ECX + 0x2c] */
    {   /* 005881da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881dcu; recomp_jump(c, 0x588223u); return; }  /* 005881dc JE 0x588223 */
    c->eip = 0x5881dcu; recomp_jump(c, 0x5881deu); return;
}
__attribute__((noinline)) void fn_005881de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 005881de MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 005881e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881e3u; recomp_jump(c, 0x588223u); return; }  /* 005881e3 JE 0x588223 */
    c->eip = 0x5881e3u; recomp_jump(c, 0x5881e5u); return;
}
__attribute__((noinline)) void fn_005881e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 005881e5 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 005881e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881eau; recomp_jump(c, 0x588223u); return; }  /* 005881ea JE 0x588223 */
    c->eip = 0x5881eau; recomp_jump(c, 0x5881ecu); return;
}
__attribute__((noinline)) void fn_005881ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 005881ec MOV EAX,dword ptr [ECX + 0x38] */
    {   /* 005881ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881f1u; recomp_jump(c, 0x588223u); return; }  /* 005881f1 JE 0x588223 */
    c->eip = 0x5881f1u; recomp_jump(c, 0x5881f3u); return;
}
__attribute__((noinline)) void fn_005881f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 005881f3 MOV EAX,dword ptr [ECX + 0x3c] */
    {   /* 005881f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881f8u; recomp_jump(c, 0x588223u); return; }  /* 005881f8 JE 0x588223 */
    c->eip = 0x5881f8u; recomp_jump(c, 0x5881fau); return;
}
__attribute__((noinline)) void fn_005881fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 005881fa MOV EAX,dword ptr [ECX + 0x40] */
    {   /* 005881fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5881ffu; recomp_jump(c, 0x588223u); return; }  /* 005881ff JE 0x588223 */
    c->eip = 0x5881ffu; recomp_jump(c, 0x588201u); return;
}
__attribute__((noinline)) void fn_00588201(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 00588201 MOV EAX,dword ptr [ECX + 0x44] */
    {   /* 00588204 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588206u; recomp_jump(c, 0x588223u); return; }  /* 00588206 JE 0x588223 */
    c->eip = 0x588206u; recomp_jump(c, 0x588208u); return;
}
__attribute__((noinline)) void fn_00588208(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 00588208 MOV EAX,dword ptr [ECX + 0x48] */
    {   /* 0058820b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58820du; recomp_jump(c, 0x588223u); return; }  /* 0058820d JE 0x588223 */
    c->eip = 0x58820du; recomp_jump(c, 0x58820fu); return;
}
__attribute__((noinline)) void fn_0058820f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4cu));  /* 0058820f MOV EAX,dword ptr [ECX + 0x4c] */
    {   /* 00588212 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588214u; recomp_jump(c, 0x588223u); return; }  /* 00588214 JE 0x588223 */
    c->eip = 0x588214u; recomp_jump(c, 0x588216u); return;
}
__attribute__((noinline)) void fn_00588216(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x50u));  /* 00588216 MOV EAX,dword ptr [ECX + 0x50] */
    {   /* 00588219 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58821bu; recomp_jump(c, 0x588223u); return; }  /* 0058821b JE 0x588223 */
    c->eip = 0x58821bu; recomp_jump(c, 0x58821du); return;
}
__attribute__((noinline)) void fn_0058821d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0058821d MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588222 RET */
}
__attribute__((noinline)) void fn_00588223(X86 *RECOMP_CTX c) {
    {   /* 00588223 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588225 RET */
}
__attribute__((noinline)) void fn_00588230(X86 *RECOMP_CTX c) {
    {   /* 00588230 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588231 MOV ESI,ECX */
    {   /* 00588233 CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x588238u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x588233u; recomp_jump(c, 0x588238u); return;
}
__attribute__((noinline)) void fn_00588238(X86 *RECOMP_CTX c) {
    {   /* 00588238 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0058823e FADD float ptr [ESI + 0x20] */
        double v_ = (double)rdf32((c->r[6] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00588241 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x588242u; recomp_jump(c, 0x9610c4u); return;  /* 00588242 JMP 0x9610c4 */
}
__attribute__((noinline)) void fn_00588250(X86 *RECOMP_CTX c) {
    {   /* 00588250 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588251 MOV ESI,ECX */
    {   /* 00588253 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588258u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x588253u; recomp_jump(c, 0x588258u); return;
}
__attribute__((noinline)) void fn_00588258(X86 *RECOMP_CTX c) {
    {   /* 00588258 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 0058825a MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0058825d MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00588260 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 00588263 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 00588266 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 00588269 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0058826c MOV dword ptr [ESI + 0x40],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 0058826f MOV dword ptr [ESI + 0x44],EAX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 00588272 MOV dword ptr [ESI + 0x48],EAX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 00588275 MOV dword ptr [ESI + 0x4c],EAX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 00588278 MOV dword ptr [ESI + 0x50],EAX */
    wr32(c->r[6], (uint32_t)(0xa277e4u));  /* 0058827b MOV dword ptr [ESI],0xa277e4 */
    c->r[0] = c->r[6];  /* 00588281 MOV EAX,ESI */
    {   /* 00588283 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588284 RET */
}
__attribute__((noinline)) void fn_00588290(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3f9u;  /* 00588290 MOV EAX,0x3f9 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588295 RET */
}
__attribute__((noinline)) void fn_005882a0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa277e4u));  /* 005882a0 MOV dword ptr [ECX],0xa277e4 */
    c->eip = 0x5882a6u; recomp_jump(c, 0x578930u); return;  /* 005882a6 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005882b0(X86 *RECOMP_CTX c) {
    {   /* 005882b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882b1 PUSH 0x3f9 */
        uint32_t v_ = 0x3f9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882b6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5882bbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5882b6u; recomp_jump(c, 0x5882bbu); return;
}
__attribute__((noinline)) void fn_005882bb(X86 *RECOMP_CTX c) {
    {   /* 005882bb ADD ESP,0x4 */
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
    {   /* 005882be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5882c0u; recomp_jump(c, 0x5882cau); return; }  /* 005882c0 JE 0x5882ca */
    c->eip = 0x5882c0u; recomp_jump(c, 0x5882c2u); return;
}
__attribute__((noinline)) void fn_005882c2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005882c2 MOV EDX,dword ptr [EAX] */
    {   /* 005882c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005882c6 MOV ECX,EAX */
    {   /* 005882c8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5882cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5882c8u; recomp_jump(c, 0x5882cau); return;
}
__attribute__((noinline)) void fn_005882ca(X86 *RECOMP_CTX c) {
    {   /* 005882ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882cd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882d1 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5882d6u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5882d1u; recomp_jump(c, 0x5882d6u); return;
}
__attribute__((noinline)) void fn_005882d6(X86 *RECOMP_CTX c) {
    {   /* 005882d6 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005882d9 MOV ESI,EAX */
    {   /* 005882db CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5882e0u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5882dbu; recomp_jump(c, 0x5882e0u); return;
}
__attribute__((noinline)) void fn_005882e0(X86 *RECOMP_CTX c) {
    {   /* 005882e0 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005882e4 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005882e7 PUSH 0xa25e64 */
        uint32_t v_ = 0xa25e64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005882ec CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5882f1u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5882ecu; recomp_jump(c, 0x5882f1u); return;
}
__attribute__((noinline)) void fn_005882f1(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005882f1 MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 005882f3 MOV ECX,EDI */
    {   /* 005882f5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5882fau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5882f5u; recomp_jump(c, 0x5882fau); return;
}
__attribute__((noinline)) void fn_005882fa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005882fa MOV EBX,EAX */
    {   /* 005882fc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5882feu; recomp_jump(c, 0x588602u); return; }  /* 005882fe JE 0x588602 */
    c->eip = 0x5882feu; recomp_jump(c, 0x588304u); return;
}
__attribute__((noinline)) void fn_00588304(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00588304 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 00588306 MOV ECX,EBX */
    {   /* 00588308 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x58830bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x588308u; recomp_jump(c, 0x58830bu); return;
}
__attribute__((noinline)) void fn_0058830b(X86 *RECOMP_CTX c) {
    {   /* 0058830b CMP EAX,0x3f9 */
        uint32_t a_ = c->r[0], b_ = 0x3f9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x588310u; recomp_jump(c, 0x5885f3u); return; }  /* 00588310 JNE 0x5885f3 */
    c->eip = 0x588310u; recomp_jump(c, 0x588316u); return;
}
__attribute__((noinline)) void fn_00588316(X86 *RECOMP_CTX c) {
    {   /* 00588316 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00588318 MOV ECX,EDI */
    {   /* 0058831a CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58831fu);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x58831au; recomp_jump(c, 0x58831fu); return;
}
__attribute__((noinline)) void fn_0058831f(X86 *RECOMP_CTX c) {
    {   /* 0058831f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588321 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588326 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058832b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058832d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058832e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x588333u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58832eu; recomp_jump(c, 0x588333u); return;
}
__attribute__((noinline)) void fn_00588333(X86 *RECOMP_CTX c) {
    {   /* 00588333 ADD ESP,0x14 */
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
    {   /* 00588336 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00588337 MOV ECX,EBX */
    {   /* 00588339 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x58833eu);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x588339u; recomp_jump(c, 0x58833eu); return;
}
__attribute__((noinline)) void fn_0058833e(X86 *RECOMP_CTX c) {
    {   /* 0058833e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588340 PUSH 0xabf310 */
        uint32_t v_ = 0xabf310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588345 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058834a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058834c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058834d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x588352u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58834du; recomp_jump(c, 0x588352u); return;
}
__attribute__((noinline)) void fn_00588352(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00588352 MOV ESI,EAX */
    {   /* 00588354 ADD ESP,0x14 */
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
    c->r[1] = c->r[6];  /* 00588357 MOV ECX,ESI */
    {   /* 00588359 CALL 0x5881d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58835eu);
        recomp_call(c, 0x5881d0u);
    }
    c->eip = 0x588359u; recomp_jump(c, 0x58835eu); return;
}
__attribute__((noinline)) void fn_0058835e(X86 *RECOMP_CTX c) {
    {   /* 0058835e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x588360u; recomp_jump(c, 0x588376u); return; }  /* 00588360 JNE 0x588376 */
    c->eip = 0x588360u; recomp_jump(c, 0x588362u); return;
}
__attribute__((noinline)) void fn_00588362(X86 *RECOMP_CTX c) {
    {   /* 00588362 PUSH 0xa27820 */
        uint32_t v_ = 0xa27820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588367 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58836cu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x588367u; recomp_jump(c, 0x58836cu); return;
}
__attribute__((noinline)) void fn_0058836c(X86 *RECOMP_CTX c) {
    {   /* 0058836c ADD ESP,0x4 */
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
    {   /* 0058836f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588370 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00588371 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00588373 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00588374 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588375 RET */
}
__attribute__((noinline)) void fn_00588376(X86 *RECOMP_CTX c) {
    {   /* 00588376 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058837b MOV ECX,EDI */
    {   /* 0058837d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588382u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58837du; recomp_jump(c, 0x588382u); return;
}
__attribute__((noinline)) void fn_00588382(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 00588382 FLD float ptr [0xa25b74] */
    {   /* 00588388 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0058838a FNSTSW AX */
    {   /* 0058838c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x58838fu; recomp_jump(c, 0x5883acu); return; }  /* 0058838f JNP 0x5883ac */
    c->eip = 0x58838fu; recomp_jump(c, 0x588391u); return;
}
__attribute__((noinline)) void fn_00588391(X86 *RECOMP_CTX c) {
    {   /* 00588391 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00588396 MOV ECX,EDI */
    {   /* 00588398 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58839du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588398u; recomp_jump(c, 0x58839du); return;
}
__attribute__((noinline)) void fn_0058839d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 0058839d FLD float ptr [0xa25b78] */
    {   /* 005883a3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005883a5 FNSTSW AX */
    {   /* 005883a7 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5883aau; recomp_jump(c, 0x5883bdu); return; }  /* 005883aa JP 0x5883bd */
    c->eip = 0x5883aau; recomp_jump(c, 0x5883acu); return;
}
__attribute__((noinline)) void fn_005883ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005883ac MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005883b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005883b1 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005883b6 MOV ECX,EDI */
    {   /* 005883b8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5883bdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5883b8u; recomp_jump(c, 0x5883bdu); return;
}
__attribute__((noinline)) void fn_005883bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 005883bd MOV EDX,dword ptr [0xad51a8] */
    c->r[7] = rd32((c->r[2] + 0x20u));  /* 005883c3 MOV EDI,dword ptr [EDX + 0x20] */
    { const uint32_t left_ = rd32((c->r[7] + 0xacu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005883d2 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5883d7u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5883d2u; recomp_jump(c, 0x5883d7u); return;
}
__attribute__((noinline)) void fn_005883d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005883d7 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005883da PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005883dc PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005883e1 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005883e5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5883eau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5883e5u; recomp_jump(c, 0x5883eau); return;
}
__attribute__((noinline)) void fn_005883ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005883ea MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005883ed PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005883f2 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005883f7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5883fcu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5883f7u; recomp_jump(c, 0x5883fcu); return;
}
__attribute__((noinline)) void fn_005883fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005883fc MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005883ff PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588404 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588409 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58840eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588409u; recomp_jump(c, 0x58840eu); return;
}
__attribute__((noinline)) void fn_0058840e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0058840e FILD dword ptr [ESP + 0xc] */
    {   /* 00588412 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588413 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588416 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588419 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058841e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588423u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58841eu; recomp_jump(c, 0x588423u); return;
}
__attribute__((noinline)) void fn_00588423(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588423 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588426 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588428 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058842d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588432u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58842du; recomp_jump(c, 0x588432u); return;
}
__attribute__((noinline)) void fn_00588432(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00588432 MOV ECX,EDI */
    {   /* 00588434 CALL 0x6907d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588439u);
        recomp_call(c, 0x6907d0u);
    }
    c->eip = 0x588434u; recomp_jump(c, 0x588439u); return;
}
__attribute__((noinline)) void fn_00588439(X86 *RECOMP_CTX c) {
    {   /* 00588439 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0058843f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588444u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58843fu; recomp_jump(c, 0x588444u); return;
}
__attribute__((noinline)) void fn_00588444(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588444 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588447 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588449 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0058844e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 00588452 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588457u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588452u; recomp_jump(c, 0x588457u); return;
}
__attribute__((noinline)) void fn_00588457(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588457 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0058845a PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058845f PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588464 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588469u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588464u; recomp_jump(c, 0x588469u); return;
}
__attribute__((noinline)) void fn_00588469(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588469 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0058846c PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588471 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588476 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58847bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588476u; recomp_jump(c, 0x58847bu); return;
}
__attribute__((noinline)) void fn_0058847b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0058847b FILD dword ptr [ESP + 0xc] */
    {   /* 0058847f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588480 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588483 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588486 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058848b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588490u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58848bu; recomp_jump(c, 0x588490u); return;
}
__attribute__((noinline)) void fn_00588490(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588490 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588493 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588495 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058849a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58849fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58849au; recomp_jump(c, 0x58849fu); return;
}
__attribute__((noinline)) void fn_0058849f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[7] + 0xb0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005884ab CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5884b0u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5884abu; recomp_jump(c, 0x5884b0u); return;
}
__attribute__((noinline)) void fn_005884b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005884b0 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005884b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005884b5 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005884ba MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005884be CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5884c3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5884beu; recomp_jump(c, 0x5884c3u); return;
}
__attribute__((noinline)) void fn_005884c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005884c3 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005884c6 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005884cb PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005884d0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5884d5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5884d0u; recomp_jump(c, 0x5884d5u); return;
}
__attribute__((noinline)) void fn_005884d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005884d5 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005884d8 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005884dd PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005884e2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5884e7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5884e2u; recomp_jump(c, 0x5884e7u); return;
}
__attribute__((noinline)) void fn_005884e7(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005884e7 FILD dword ptr [ESP + 0xc] */
    {   /* 005884eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005884ec MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005884ef FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005884f2 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005884f7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5884fcu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5884f7u; recomp_jump(c, 0x5884fcu); return;
}
__attribute__((noinline)) void fn_005884fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005884fc MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005884ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588501 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588506 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58850bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588506u; recomp_jump(c, 0x58850bu); return;
}
__attribute__((noinline)) void fn_0058850b(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[7] + 0xb4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00588517 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58851cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588517u; recomp_jump(c, 0x58851cu); return;
}
__attribute__((noinline)) void fn_0058851c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0058851c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0058851f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588521 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00588526 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0058852a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58852fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58852au; recomp_jump(c, 0x58852fu); return;
}
__attribute__((noinline)) void fn_0058852f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0058852f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00588532 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588537 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058853c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588541u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58853cu; recomp_jump(c, 0x588541u); return;
}
__attribute__((noinline)) void fn_00588541(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588541 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00588544 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588549 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058854e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588553u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58854eu; recomp_jump(c, 0x588553u); return;
}
__attribute__((noinline)) void fn_00588553(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00588553 FILD dword ptr [ESP + 0xc] */
    {   /* 00588557 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588558 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0058855b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058855e PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588563 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588568u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588563u; recomp_jump(c, 0x588568u); return;
}
__attribute__((noinline)) void fn_00588568(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588568 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0058856b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058856d PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588572 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588577u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588572u; recomp_jump(c, 0x588577u); return;
}
__attribute__((noinline)) void fn_00588577(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[7] + 0xb8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00588583 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588588u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588583u; recomp_jump(c, 0x588588u); return;
}
__attribute__((noinline)) void fn_00588588(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00588588 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0058858b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058858d PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00588592 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 00588596 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58859bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588596u; recomp_jump(c, 0x58859bu); return;
}
__attribute__((noinline)) void fn_0058859b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0058859b MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0058859e PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885a3 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885a8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5885adu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5885a8u; recomp_jump(c, 0x5885adu); return;
}
__attribute__((noinline)) void fn_005885ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005885ad MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005885b0 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885b5 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885ba CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5885bfu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5885bau; recomp_jump(c, 0x5885bfu); return;
}
__attribute__((noinline)) void fn_005885bf(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005885bf FILD dword ptr [ESP + 0xc] */
    {   /* 005885c3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005885c4 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005885c7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005885ca PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885cf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5885d4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5885cfu; recomp_jump(c, 0x5885d4u); return;
}
__attribute__((noinline)) void fn_005885d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005885d4 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005885d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885d9 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005885de CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5885e3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5885deu; recomp_jump(c, 0x5885e3u); return;
}
__attribute__((noinline)) void fn_005885e3(X86 *RECOMP_CTX c) {
    {   /* 005885e3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005885e5 MOV ECX,EBX */
    {   /* 005885e7 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5885ecu);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5885e7u; recomp_jump(c, 0x5885ecu); return;
}
__attribute__((noinline)) void fn_005885ec(X86 *RECOMP_CTX c) {
    {   /* 005885ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005885ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005885ee MOV AL,0x1 */
    {   /* 005885f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005885f1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005885f2 RET */
}
__attribute__((noinline)) void fn_005885f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 005885f3 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 005885f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5885f8u; recomp_jump(c, 0x588602u); return; }  /* 005885f8 JE 0x588602 */
    c->eip = 0x5885f8u; recomp_jump(c, 0x5885fau); return;
}
__attribute__((noinline)) void fn_005885fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005885fa MOV EAX,dword ptr [EBX] */
    {   /* 005885fc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005885fe MOV ECX,EBX */
    {   /* 00588600 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x588602u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x588600u; recomp_jump(c, 0x588602u); return;
}
__attribute__((noinline)) void fn_00588602(X86 *RECOMP_CTX c) {
    {   /* 00588602 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588603 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00588604 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00588606 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00588607 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588608 RET */
}
__attribute__((noinline)) void fn_00588610(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00588610 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00588614 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x588617u; recomp_jump(c, 0x588623u); return; }  /* 00588617 JNE 0x588623 */
    c->eip = 0x588617u; recomp_jump(c, 0x588619u); return;
}
__attribute__((noinline)) void fn_00588619(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00588619 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[0]));  /* 0058861d MOV dword ptr [ECX + 0x50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588620 RET 0x8 */
}
__attribute__((noinline)) void fn_00588623(X86 *RECOMP_CTX c) {
    {   /* 00588623 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x588626u; recomp_jump(c, 0x588632u); return; }  /* 00588626 JNE 0x588632 */
    c->eip = 0x588626u; recomp_jump(c, 0x588628u); return;
}
__attribute__((noinline)) void fn_00588628(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00588628 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[2]));  /* 0058862c MOV dword ptr [ECX + 0x28],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058862f RET 0x8 */
}
__attribute__((noinline)) void fn_00588632(X86 *RECOMP_CTX c) {
    {   /* 00588632 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x588635u; recomp_jump(c, 0x588641u); return; }  /* 00588635 JNE 0x588641 */
    c->eip = 0x588635u; recomp_jump(c, 0x588637u); return;
}
__attribute__((noinline)) void fn_00588637(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00588637 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 0058863b MOV dword ptr [ECX + 0x2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058863e RET 0x8 */
}
__attribute__((noinline)) void fn_00588641(X86 *RECOMP_CTX c) {
    {   /* 00588641 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x588644u; recomp_jump(c, 0x588650u); return; }  /* 00588644 JNE 0x588650 */
    c->eip = 0x588644u; recomp_jump(c, 0x588646u); return;
}
__attribute__((noinline)) void fn_00588646(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00588646 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[2]));  /* 0058864a MOV dword ptr [ECX + 0x30],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058864d RET 0x8 */
}
__attribute__((noinline)) void fn_00588650(X86 *RECOMP_CTX c) {
    {   /* 00588650 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x588653u; recomp_jump(c, 0x58865fu); return; }  /* 00588653 JNE 0x58865f */
    c->eip = 0x588653u; recomp_jump(c, 0x588655u); return;
}
__attribute__((noinline)) void fn_00588655(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00588655 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[0]));  /* 00588659 MOV dword ptr [ECX + 0x34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058865c RET 0x8 */
}
__attribute__((noinline)) void fn_0058865f(X86 *RECOMP_CTX c) {
    {   /* 0058865f CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x588662u; recomp_jump(c, 0x58866eu); return; }  /* 00588662 JNE 0x58866e */
    c->eip = 0x588662u; recomp_jump(c, 0x588664u); return;
}
__attribute__((noinline)) void fn_00588664(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00588664 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[2]));  /* 00588668 MOV dword ptr [ECX + 0x38],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058866b RET 0x8 */
}
__attribute__((noinline)) void fn_0058866e(X86 *RECOMP_CTX c) {
    {   /* 0058866e CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x588671u; recomp_jump(c, 0x58867du); return; }  /* 00588671 JNE 0x58867d */
    c->eip = 0x588671u; recomp_jump(c, 0x588673u); return;
}
__attribute__((noinline)) void fn_00588673(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00588673 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[0]));  /* 00588677 MOV dword ptr [ECX + 0x3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058867a RET 0x8 */
}
__attribute__((noinline)) void fn_0058867d(X86 *RECOMP_CTX c) {
    {   /* 0058867d CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x588680u; recomp_jump(c, 0x58868cu); return; }  /* 00588680 JNE 0x58868c */
    c->eip = 0x588680u; recomp_jump(c, 0x588682u); return;
}
__attribute__((noinline)) void fn_00588682(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00588682 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[2]));  /* 00588686 MOV dword ptr [ECX + 0x40],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588689 RET 0x8 */
}
__attribute__((noinline)) void fn_0058868c(X86 *RECOMP_CTX c) {
    {   /* 0058868c CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x58868fu; recomp_jump(c, 0x58869bu); return; }  /* 0058868f JNE 0x58869b */
    c->eip = 0x58868fu; recomp_jump(c, 0x588691u); return;
}
__attribute__((noinline)) void fn_00588691(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00588691 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[0]));  /* 00588695 MOV dword ptr [ECX + 0x44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588698 RET 0x8 */
}
__attribute__((noinline)) void fn_0058869b(X86 *RECOMP_CTX c) {
    {   /* 0058869b CMP EAX,0x9 */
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
    if (!c->eflags_zf) { c->eip = 0x58869eu; recomp_jump(c, 0x5886aau); return; }  /* 0058869e JNE 0x5886aa */
    c->eip = 0x58869eu; recomp_jump(c, 0x5886a0u); return;
}
__attribute__((noinline)) void fn_005886a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005886a0 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x48u), (uint32_t)(c->r[2]));  /* 005886a4 MOV dword ptr [ECX + 0x48],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005886a7 RET 0x8 */
}
__attribute__((noinline)) void fn_005886aa(X86 *RECOMP_CTX c) {
    {   /* 005886aa CMP EAX,0xa */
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
    if (!c->eflags_zf) { c->eip = 0x5886adu; recomp_jump(c, 0x5886b6u); return; }  /* 005886ad JNE 0x5886b6 */
    c->eip = 0x5886adu; recomp_jump(c, 0x5886afu); return;
}
__attribute__((noinline)) void fn_005886af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005886af MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4cu), (uint32_t)(c->r[0]));  /* 005886b3 MOV dword ptr [ECX + 0x4c],EAX */
    c->eip = 0x5886b3u; recomp_jump(c, 0x5886b6u); return;
}
__attribute__((noinline)) void fn_005886b6(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005886b6 RET 0x8 */
}
__attribute__((noinline)) void fn_005886c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005886c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005886c4 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5886c7u; recomp_jump(c, 0x5886cfu); return; }  /* 005886c7 JNE 0x5886cf */
    c->eip = 0x5886c7u; recomp_jump(c, 0x5886c9u); return;
}
__attribute__((noinline)) void fn_005886c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x50u));  /* 005886c9 MOV EAX,dword ptr [ECX + 0x50] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005886cc RET 0x4 */
}
__attribute__((noinline)) void fn_005886cf(X86 *RECOMP_CTX c) {
    {   /* 005886cf CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5886d2u; recomp_jump(c, 0x5886dau); return; }  /* 005886d2 JNE 0x5886da */
    c->eip = 0x5886d2u; recomp_jump(c, 0x5886d4u); return;
}
__attribute__((noinline)) void fn_005886d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 005886d4 MOV EAX,dword ptr [ECX + 0x28] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005886d7 RET 0x4 */
}
__attribute__((noinline)) void fn_005886da(X86 *RECOMP_CTX c) {
    {   /* 005886da CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5886ddu; recomp_jump(c, 0x5886e5u); return; }  /* 005886dd JNE 0x5886e5 */
    c->eip = 0x5886ddu; recomp_jump(c, 0x5886dfu); return;
}
__attribute__((noinline)) void fn_005886df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x2cu));  /* 005886df MOV EAX,dword ptr [ECX + 0x2c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005886e2 RET 0x4 */
}
__attribute__((noinline)) void fn_005886e5(X86 *RECOMP_CTX c) {
    {   /* 005886e5 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5886e8u; recomp_jump(c, 0x5886f0u); return; }  /* 005886e8 JNE 0x5886f0 */
    c->eip = 0x5886e8u; recomp_jump(c, 0x5886eau); return;
}
__attribute__((noinline)) void fn_005886ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 005886ea MOV EAX,dword ptr [ECX + 0x30] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005886ed RET 0x4 */
}
__attribute__((noinline)) void fn_005886f0(X86 *RECOMP_CTX c) {
    {   /* 005886f0 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5886f3u; recomp_jump(c, 0x5886fbu); return; }  /* 005886f3 JNE 0x5886fb */
    c->eip = 0x5886f3u; recomp_jump(c, 0x5886f5u); return;
}
__attribute__((noinline)) void fn_005886f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 005886f5 MOV EAX,dword ptr [ECX + 0x34] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005886f8 RET 0x4 */
}
__attribute__((noinline)) void fn_005886fb(X86 *RECOMP_CTX c) {
    {   /* 005886fb CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x5886feu; recomp_jump(c, 0x588706u); return; }  /* 005886fe JNE 0x588706 */
    c->eip = 0x5886feu; recomp_jump(c, 0x588700u); return;
}
__attribute__((noinline)) void fn_00588700(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 00588700 MOV EAX,dword ptr [ECX + 0x38] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00588703 RET 0x4 */
}
__attribute__((noinline)) void fn_00588706(X86 *RECOMP_CTX c) {
    {   /* 00588706 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x588709u; recomp_jump(c, 0x588711u); return; }  /* 00588709 JNE 0x588711 */
    c->eip = 0x588709u; recomp_jump(c, 0x58870bu); return;
}
__attribute__((noinline)) void fn_0058870b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 0058870b MOV EAX,dword ptr [ECX + 0x3c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058870e RET 0x4 */
}
__attribute__((noinline)) void fn_00588711(X86 *RECOMP_CTX c) {
    {   /* 00588711 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x588714u; recomp_jump(c, 0x58871cu); return; }  /* 00588714 JNE 0x58871c */
    c->eip = 0x588714u; recomp_jump(c, 0x588716u); return;
}
__attribute__((noinline)) void fn_00588716(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 00588716 MOV EAX,dword ptr [ECX + 0x40] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00588719 RET 0x4 */
}
__attribute__((noinline)) void fn_0058871c(X86 *RECOMP_CTX c) {
    {   /* 0058871c CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x58871fu; recomp_jump(c, 0x588727u); return; }  /* 0058871f JNE 0x588727 */
    c->eip = 0x58871fu; recomp_jump(c, 0x588721u); return;
}
__attribute__((noinline)) void fn_00588721(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 00588721 MOV EAX,dword ptr [ECX + 0x44] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00588724 RET 0x4 */
}
__attribute__((noinline)) void fn_00588727(X86 *RECOMP_CTX c) {
    {   /* 00588727 CMP EAX,0x9 */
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
    if (!c->eflags_zf) { c->eip = 0x58872au; recomp_jump(c, 0x588732u); return; }  /* 0058872a JNE 0x588732 */
    c->eip = 0x58872au; recomp_jump(c, 0x58872cu); return;
}
__attribute__((noinline)) void fn_0058872c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 0058872c MOV EAX,dword ptr [ECX + 0x48] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058872f RET 0x4 */
}
__attribute__((noinline)) void fn_00588732(X86 *RECOMP_CTX c) {
    {   /* 00588732 CMP EAX,0xa */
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
    if (!c->eflags_zf) { c->eip = 0x588735u; recomp_jump(c, 0x58873du); return; }  /* 00588735 JNE 0x58873d */
    c->eip = 0x588735u; recomp_jump(c, 0x588737u); return;
}
__attribute__((noinline)) void fn_00588737(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4cu));  /* 00588737 MOV EAX,dword ptr [ECX + 0x4c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058873a RET 0x4 */
}
__attribute__((noinline)) void fn_0058873d(X86 *RECOMP_CTX c) {
    {   /* 0058873d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058873f RET 0x4 */
}
__attribute__((noinline)) void fn_00588750(X86 *RECOMP_CTX c) {
    {   /* 00588750 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588751 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00588752 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00588756 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 00588759 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x58875bu; recomp_jump(c, 0x588775u); return; }  /* 0058875b JE 0x588775 */
    c->eip = 0x58875bu; recomp_jump(c, 0x58875du); return;
}
__attribute__((noinline)) void fn_0058875d(X86 *RECOMP_CTX c) {
    {   /* 0058875d CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588760u; recomp_jump(c, 0x588775u); return; }  /* 00588760 JE 0x588775 */
    c->eip = 0x588760u; recomp_jump(c, 0x588762u); return;
}
__attribute__((noinline)) void fn_00588762(X86 *RECOMP_CTX c) {
    {   /* 00588762 CMP EDI,0x6 */
        uint32_t a_ = c->r[7], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588765u; recomp_jump(c, 0x588775u); return; }  /* 00588765 JE 0x588775 */
    c->eip = 0x588765u; recomp_jump(c, 0x588767u); return;
}
__attribute__((noinline)) void fn_00588767(X86 *RECOMP_CTX c) {
    {   /* 00588767 CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58876au; recomp_jump(c, 0x588775u); return; }  /* 0058876a JE 0x588775 */
    c->eip = 0x58876au; recomp_jump(c, 0x58876cu); return;
}
__attribute__((noinline)) void fn_0058876c(X86 *RECOMP_CTX c) {
    {   /* 0058876c CMP EDI,0xa */
        uint32_t a_ = c->r[7], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58876fu; recomp_jump(c, 0x588816u); return; }  /* 0058876f JNE 0x588816 */
    c->eip = 0x58876fu; recomp_jump(c, 0x588775u); return;
}
__attribute__((noinline)) void fn_00588775(X86 *RECOMP_CTX c) {
    {   /* 00588775 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588776 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588778 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058877a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58877fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x58877au; recomp_jump(c, 0x58877fu); return;
}
__attribute__((noinline)) void fn_0058877f(X86 *RECOMP_CTX c) {
    {   /* 0058877f ADD ESP,0x8 */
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
    {   /* 00588782 DEC EDI */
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
    {   /* 00588783 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00588784 MOV ECX,EBX */
    c->r[6] = c->r[0];  /* 00588786 MOV ESI,EAX */
    {   /* 00588788 CALL 0x5886c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58878du);
        recomp_call(c, 0x5886c0u);
    }
    c->eip = 0x588788u; recomp_jump(c, 0x58878du); return;
}
__attribute__((noinline)) void fn_0058878d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058878d MOV EDI,EAX */
    {   /* 0058878f CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x588794u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x58878fu; recomp_jump(c, 0x588794u); return;
}
__attribute__((noinline)) void fn_00588794(X86 *RECOMP_CTX c) {
    {   /* 00588794 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0058879a FADD float ptr [ESI + 0x20] */
        double v_ = (double)rdf32((c->r[6] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0058879d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5887a2u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58879du; recomp_jump(c, 0x5887a2u); return;
}
__attribute__((noinline)) void fn_005887a2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005887a2 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005887a6 FILD dword ptr [ESP + 0x10] */
    c->r[1] = c->r[7];  /* 005887aa MOV ECX,EDI */
    {   /* 005887ac FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005887b0 CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x5887b5u);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x5887b0u; recomp_jump(c, 0x5887b5u); return;
}
__attribute__((noinline)) void fn_005887b5(X86 *RECOMP_CTX c) {
    {   /* 005887b5 FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005887b9 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 005887bd PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005887c2 MOV ECX,ESI */
    {   /* 005887c4 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005887c8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5887cdu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5887c8u; recomp_jump(c, 0x5887cdu); return;
}
__attribute__((noinline)) void fn_005887cd(X86 *RECOMP_CTX c) {
    {   /* 005887cd FDIVR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005887d1 PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005887d6 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005887db MOV ECX,ESI */
    {   /* 005887dd FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005887e1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5887e6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5887e1u; recomp_jump(c, 0x5887e6u); return;
}
__attribute__((noinline)) void fn_005887e6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005887e6 FLD float ptr [ESP + 0x10] */
    {   /* 005887ea CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5887efu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5887eau; recomp_jump(c, 0x5887efu); return;
}
__attribute__((noinline)) void fn_005887ef(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005887ef MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005887f3 FILD dword ptr [ESP + 0x10] */
    {   /* 005887f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005887f8 MOV ECX,ESI */
    {   /* 005887fa FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005887fd PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588802 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588807u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588802u; recomp_jump(c, 0x588807u); return;
}
__attribute__((noinline)) void fn_00588807(X86 *RECOMP_CTX c) {
    {   /* 00588807 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588809 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058880e MOV ECX,ESI */
    {   /* 00588810 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588815u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588810u; recomp_jump(c, 0x588815u); return;
}
__attribute__((noinline)) void fn_00588815(X86 *RECOMP_CTX c) {
    {   /* 00588815 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x588815u; recomp_jump(c, 0x588816u); return;
}
__attribute__((noinline)) void fn_00588816(X86 *RECOMP_CTX c) {
    {   /* 00588816 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588817 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588818 RET 0x8 */
}
__attribute__((noinline)) void fn_00588820(X86 *RECOMP_CTX c) {
    {   /* 00588820 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    c->r[0] = rd32(0xad51a8u);  /* 00588823 MOV EAX,dword ptr [0xad51a8] */
    {   /* 00588828 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588829 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058882a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x20u));  /* 0058882b MOV EDI,dword ptr [EAX + 0x20] */
    c->r[6] = c->r[1];  /* 0058882e MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588830 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588833 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588838 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58883du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588838u; recomp_jump(c, 0x58883du); return;
}
__attribute__((noinline)) void fn_0058883d(X86 *RECOMP_CTX c) {
    {   /* 0058883d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588842u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58883du; recomp_jump(c, 0x588842u); return;
}
__attribute__((noinline)) void fn_00588842(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 00588842 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 00588845 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0058884a MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0058884e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588853u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58884eu; recomp_jump(c, 0x588853u); return;
}
__attribute__((noinline)) void fn_00588853(X86 *RECOMP_CTX c) {
    {   /* 00588853 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588858u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588853u; recomp_jump(c, 0x588858u); return;
}
__attribute__((noinline)) void fn_00588858(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588858 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0058885b PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00588860 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 00588864 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588869u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588864u; recomp_jump(c, 0x588869u); return;
}
__attribute__((noinline)) void fn_00588869(X86 *RECOMP_CTX c) {
    {   /* 00588869 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58886eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588869u; recomp_jump(c, 0x58886eu); return;
}
__attribute__((noinline)) void fn_0058886e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0058886e MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00588871 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00588876 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0058887a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58887fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58887au; recomp_jump(c, 0x58887fu); return;
}
__attribute__((noinline)) void fn_0058887f(X86 *RECOMP_CTX c) {
    {   /* 0058887f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588884u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58887fu; recomp_jump(c, 0x588884u); return;
}
__attribute__((noinline)) void fn_00588884(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588884 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588887 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0058888c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00588890 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588895u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588890u; recomp_jump(c, 0x588895u); return;
}
__attribute__((noinline)) void fn_00588895(X86 *RECOMP_CTX c) {
    {   /* 00588895 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58889au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588895u; recomp_jump(c, 0x58889au); return;
}
__attribute__((noinline)) void fn_0058889a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0058889a FILD dword ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[7] + 0xacu)));  /* 0058889e FLD float ptr [EDI + 0xac] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005888a4 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 005888a8 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005888ae XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush_st(c, 1);  /* 005888b0 FLD ST1 */
    {   /* 005888b2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005888b4 FNSTSW AX */
    {   /* 005888b6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5888b9u; recomp_jump(c, 0x5888cbu); return; }  /* 005888b9 JNP 0x5888cb */
    c->eip = 0x5888b9u; recomp_jump(c, 0x5888bbu); return;
}
__attribute__((noinline)) void fn_005888bb(X86 *RECOMP_CTX c) {
    {   /* 005888bb FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005888c1 MOV BL,0x1 */
    {   /* 005888c3 FSTP float ptr [EDI + 0xac] */
        wrf32((c->r[7] + 0xacu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5888c9u; recomp_jump(c, 0x5888cdu); return;  /* 005888c9 JMP 0x5888cd */
}
__attribute__((noinline)) void fn_005888cb(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005888cb FSTP ST0 */
    c->eip = 0x5888cbu; recomp_jump(c, 0x5888cdu); return;
}
__attribute__((noinline)) void fn_005888cd(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005888cd FILD dword ptr [ESP + 0x10] */
    c->r[1] = c->r[7];  /* 005888d1 MOV ECX,EDI */
    {   /* 005888d3 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005888d7 CALL 0x6907d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5888dcu);
        recomp_call(c, 0x6907d0u);
    }
    c->eip = 0x5888d7u; recomp_jump(c, 0x5888dcu); return;
}
__attribute__((noinline)) void fn_005888dc(X86 *RECOMP_CTX c) {
    {   /* 005888dc FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005888e2 FLD float ptr [ESP + 0xc] */
    {   /* 005888e6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005888e8 FNSTSW AX */
    {   /* 005888ea TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5888edu; recomp_jump(c, 0x588908u); return; }  /* 005888ed JNP 0x588908 */
    c->eip = 0x5888edu; recomp_jump(c, 0x5888efu); return;
}
__attribute__((noinline)) void fn_005888ef(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005888ef FLD float ptr [ESP + 0xc] */
    {   /* 005888f3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005888f5 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005888fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005888fc MOV ECX,EDI */
    {   /* 005888fe FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588901 CALL 0x6907e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588906u);
        recomp_call(c, 0x6907e0u);
    }
    c->eip = 0x588901u; recomp_jump(c, 0x588906u); return;
}
__attribute__((noinline)) void fn_00588906(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00588906 MOV BL,0x1 */
    c->eip = 0x588906u; recomp_jump(c, 0x588908u); return;
}
__attribute__((noinline)) void fn_00588908(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 00588908 FILD dword ptr [ESP + 0x14] */
    { const uint32_t left_ = rd32((c->r[7] + 0xb8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 1);  /* 00588918 FLD ST1 */
    {   /* 0058891a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0058891c FNSTSW AX */
    {   /* 0058891e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x588921u; recomp_jump(c, 0x588933u); return; }  /* 00588921 JNP 0x588933 */
    c->eip = 0x588921u; recomp_jump(c, 0x588923u); return;
}
__attribute__((noinline)) void fn_00588923(X86 *RECOMP_CTX c) {
    {   /* 00588923 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00588929 MOV BL,0x1 */
    {   /* 0058892b FSTP float ptr [EDI + 0xb8] */
        wrf32((c->r[7] + 0xb8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x588931u; recomp_jump(c, 0x588935u); return;  /* 00588931 JMP 0x588935 */
}
__attribute__((noinline)) void fn_00588933(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00588933 FSTP ST0 */
    c->eip = 0x588933u; recomp_jump(c, 0x588935u); return;
}
__attribute__((noinline)) void fn_00588935(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00588935 FILD dword ptr [ESP + 0x18] */
    { const uint32_t left_ = rd32((c->r[7] + 0xb0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 1);  /* 00588945 FLD ST1 */
    {   /* 00588947 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00588949 FNSTSW AX */
    {   /* 0058894b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x58894eu; recomp_jump(c, 0x588960u); return; }  /* 0058894e JNP 0x588960 */
    c->eip = 0x58894eu; recomp_jump(c, 0x588950u); return;
}
__attribute__((noinline)) void fn_00588950(X86 *RECOMP_CTX c) {
    {   /* 00588950 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00588956 MOV BL,0x1 */
    {   /* 00588958 FSTP float ptr [EDI + 0xb0] */
        wrf32((c->r[7] + 0xb0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x58895eu; recomp_jump(c, 0x588962u); return;  /* 0058895e JMP 0x588962 */
}
__attribute__((noinline)) void fn_00588960(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00588960 FSTP ST0 */
    c->eip = 0x588960u; recomp_jump(c, 0x588962u); return;
}
__attribute__((noinline)) void fn_00588962(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 00588962 FILD dword ptr [ESP + 0x1c] */
    { const uint32_t left_ = rd32((c->r[7] + 0xb4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 1);  /* 00588972 FLD ST1 */
    {   /* 00588974 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00588976 FNSTSW AX */
    {   /* 00588978 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x58897bu; recomp_jump(c, 0x588996u); return; }  /* 0058897b JNP 0x588996 */
    c->eip = 0x58897bu; recomp_jump(c, 0x58897du); return;
}
__attribute__((noinline)) void fn_0058897d(X86 *RECOMP_CTX c) {
    {   /* 0058897d FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = c->r[7];  /* 00588983 MOV ECX,EDI */
    {   /* 00588985 FSTP float ptr [EDI + 0xb4] */
        wrf32((c->r[7] + 0xb4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058898b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058898c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0058898d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0058898e ADD ESP,0x14 */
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
    c->eip = 0x588991u; recomp_jump(c, 0x692440u); return;  /* 00588991 JMP 0x692440 */
}
__attribute__((noinline)) void fn_00588996(X86 *RECOMP_CTX c) {
    {   /* 00588996 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 00588998 FSTP ST0 */
    if (c->eflags_zf) { c->eip = 0x58899au; recomp_jump(c, 0x5889a9u); return; }  /* 0058899a JE 0x5889a9 */
    c->eip = 0x58899au; recomp_jump(c, 0x58899cu); return;
}
__attribute__((noinline)) void fn_0058899c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0058899c MOV ECX,EDI */
    {   /* 0058899e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058899f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005889a0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005889a1 ADD ESP,0x14 */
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
    c->eip = 0x5889a4u; recomp_jump(c, 0x692440u); return;  /* 005889a4 JMP 0x692440 */
}
__attribute__((noinline)) void fn_005889a9(X86 *RECOMP_CTX c) {
    {   /* 005889a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005889aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005889ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005889ac ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005889af RET */
}
__attribute__((noinline)) void fn_005889b0(X86 *RECOMP_CTX c) {
    {   /* 005889b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005889b1 MOV ESI,ECX */
    {   /* 005889b3 CALL 0x5882a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5889b8u);
        recomp_call(c, 0x5882a0u);
    }
    c->eip = 0x5889b3u; recomp_jump(c, 0x5889b8u); return;
}
__attribute__((noinline)) void fn_005889b8(X86 *RECOMP_CTX c) {
    {   /* 005889b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5889bdu; recomp_jump(c, 0x5889c8u); return; }  /* 005889bd JE 0x5889c8 */
    c->eip = 0x5889bdu; recomp_jump(c, 0x5889bfu); return;
}
__attribute__((noinline)) void fn_005889bf(X86 *RECOMP_CTX c) {
    {   /* 005889bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005889c0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5889c5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5889c0u; recomp_jump(c, 0x5889c5u); return;
}
__attribute__((noinline)) void fn_005889c5(X86 *RECOMP_CTX c) {
    {   /* 005889c5 ADD ESP,0x4 */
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
    c->eip = 0x5889c5u; recomp_jump(c, 0x5889c8u); return;
}
__attribute__((noinline)) void fn_005889c8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005889c8 MOV EAX,ESI */
    {   /* 005889ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005889cb RET 0x4 */
}
__attribute__((noinline)) void fn_005889d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005889d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005889d4 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005889d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005889d8 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5889dau; recomp_jump(c, 0x588a64u); return; }  /* 005889da JNE 0x588a64 */
    c->eip = 0x5889dau; recomp_jump(c, 0x5889e0u); return;
}
__attribute__((noinline)) void fn_005889e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 005889e0 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 005889e5 MOV ECX,dword ptr [EAX + 0x20] */
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 005889e8 MOV EDX,dword ptr [ECX + 0xac] */
    wr32(0xae63fcu, (uint32_t)(c->r[2]));  /* 005889ee MOV dword ptr [0xae63fc],EDX */
    c->r[0] = rd32((c->r[1] + 0xb0u));  /* 005889f4 MOV EAX,dword ptr [ECX + 0xb0] */
    wr32(0xae63ecu, (uint32_t)(c->r[0]));  /* 005889fa MOV dword ptr [0xae63ec],EAX */
    c->r[2] = rd32((c->r[1] + 0xb4u));  /* 005889ff MOV EDX,dword ptr [ECX + 0xb4] */
    wr32(0xae646cu, (uint32_t)(c->r[2]));  /* 00588a05 MOV dword ptr [0xae646c],EDX */
    c->r[0] = rd32((c->r[1] + 0xb8u));  /* 00588a0b MOV EAX,dword ptr [ECX + 0xb8] */
    wr32(0xae6440u, (uint32_t)(c->r[0]));  /* 00588a11 MOV dword ptr [0xae6440],EAX */
    {   /* 00588a16 CALL 0x6907d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a1bu);
        recomp_call(c, 0x6907d0u);
    }
    c->eip = 0x588a16u; recomp_jump(c, 0x588a1bu); return;
}
__attribute__((noinline)) void fn_00588a1b(X86 *RECOMP_CTX c) {
    {   /* 00588a1b FSTP float ptr [0xae647c] */
        wrf32(0xae647cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588a21 PUSH 0x3f9 */
        uint32_t v_ = 0x3f9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a26 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a2bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x588a26u; recomp_jump(c, 0x588a2bu); return;
}
__attribute__((noinline)) void fn_00588a2b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00588a2b MOV ESI,EAX */
    {   /* 00588a2d ADD ESP,0x4 */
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
    {   /* 00588a30 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588a32u; recomp_jump(c, 0x588a5bu); return; }  /* 00588a32 JE 0x588a5b */
    c->eip = 0x588a32u; recomp_jump(c, 0x588a34u); return;
}
__attribute__((noinline)) void fn_00588a34(X86 *RECOMP_CTX c) {
    {   /* 00588a34 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00588a35 MOV ECX,ESI */
    {   /* 00588a37 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a3cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x588a37u; recomp_jump(c, 0x588a3cu); return;
}
__attribute__((noinline)) void fn_00588a3c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00588a3c MOV EDI,EAX */
    {   /* 00588a3e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588a40u; recomp_jump(c, 0x588a5au); return; }  /* 00588a40 JE 0x588a5a */
    c->eip = 0x588a40u; recomp_jump(c, 0x588a42u); return;
}
__attribute__((noinline)) void fn_00588a42(X86 *RECOMP_CTX c) {
    {   /* 00588a42 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a47 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00588a4c MOV ECX,ESI */
    {   /* 00588a4e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a53u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588a4eu; recomp_jump(c, 0x588a53u); return;
}
__attribute__((noinline)) void fn_00588a53(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00588a53 MOV ECX,EDI */
    {   /* 00588a55 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a5au);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x588a55u; recomp_jump(c, 0x588a5au); return;
}
__attribute__((noinline)) void fn_00588a5a(X86 *RECOMP_CTX c) {
    {   /* 00588a5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x588a5au; recomp_jump(c, 0x588a5bu); return;
}
__attribute__((noinline)) void fn_00588a5b(X86 *RECOMP_CTX c) {
    {   /* 00588a5b CALL 0x5aedb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a60u);
        recomp_call(c, 0x5aedb0u);
    }
    c->eip = 0x588a5bu; recomp_jump(c, 0x588a60u); return;
}
__attribute__((noinline)) void fn_00588a60(X86 *RECOMP_CTX c) {
    {   /* 00588a60 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588a61 RET 0x8 */
}
__attribute__((noinline)) void fn_00588a64(X86 *RECOMP_CTX c) {
    {   /* 00588a64 CMP EAX,0xb */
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
    if (!c->eflags_zf) { c->eip = 0x588a67u; recomp_jump(c, 0x588b6cu); return; }  /* 00588a67 JNE 0x588b6c */
    c->eip = 0x588a67u; recomp_jump(c, 0x588a6du); return;
}
__attribute__((noinline)) void fn_00588a6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588a6d MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588a70 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a75 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a7a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a7fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588a7au; recomp_jump(c, 0x588a7fu); return;
}
__attribute__((noinline)) void fn_00588a7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588a7f MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588a82 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a87 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a8c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588a91u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588a8cu; recomp_jump(c, 0x588a91u); return;
}
__attribute__((noinline)) void fn_00588a91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588a91 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588a94 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a96 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588a9b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588aa0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588a9bu; recomp_jump(c, 0x588aa0u); return;
}
__attribute__((noinline)) void fn_00588aa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588aa0 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588aa3 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588aa8 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588aad CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ab2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588aadu; recomp_jump(c, 0x588ab2u); return;
}
__attribute__((noinline)) void fn_00588ab2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588ab2 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588ab5 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588aba PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588abf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ac4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588abfu; recomp_jump(c, 0x588ac4u); return;
}
__attribute__((noinline)) void fn_00588ac4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 00588ac4 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 00588ac7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ac9 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ace CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ad3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588aceu; recomp_jump(c, 0x588ad3u); return;
}
__attribute__((noinline)) void fn_00588ad3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 00588ad3 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 00588ad6 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588adb PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ae0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ae5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588ae0u; recomp_jump(c, 0x588ae5u); return;
}
__attribute__((noinline)) void fn_00588ae5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 00588ae5 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 00588ae8 PUSH 0x42a00000 */
        uint32_t v_ = 0x42a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588aed PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588af2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588af7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588af2u; recomp_jump(c, 0x588af7u); return;
}
__attribute__((noinline)) void fn_00588af7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 00588af7 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 00588afa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588afc PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b01 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b06u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b01u; recomp_jump(c, 0x588b06u); return;
}
__attribute__((noinline)) void fn_00588b06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588b06 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00588b09 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b0e PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b13 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b18u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b13u; recomp_jump(c, 0x588b18u); return;
}
__attribute__((noinline)) void fn_00588b18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588b18 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00588b1b PUSH 0x42a00000 */
        uint32_t v_ = 0x42a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b20 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b25 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b2au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b25u; recomp_jump(c, 0x588b2au); return;
}
__attribute__((noinline)) void fn_00588b2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588b2a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00588b2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b2f PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b34 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b39u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b34u; recomp_jump(c, 0x588b39u); return;
}
__attribute__((noinline)) void fn_00588b39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00588b39 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00588b3c PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b41 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b46 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b4bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b46u; recomp_jump(c, 0x588b4bu); return;
}
__attribute__((noinline)) void fn_00588b4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00588b4b MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00588b4e PUSH 0x42a00000 */
        uint32_t v_ = 0x42a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b53 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b58 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b5du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b58u; recomp_jump(c, 0x588b5du); return;
}
__attribute__((noinline)) void fn_00588b5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00588b5d MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00588b60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b62 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588b67 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b6cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588b67u; recomp_jump(c, 0x588b6cu); return;
}
__attribute__((noinline)) void fn_00588b6c(X86 *RECOMP_CTX c) {
    {   /* 00588b6c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588b6d RET 0x8 */
}
__attribute__((noinline)) void fn_00588b70(X86 *RECOMP_CTX c) {
    {   /* 00588b70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588b71 MOV ESI,ECX */
    {   /* 00588b73 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588b78u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x588b73u; recomp_jump(c, 0x588b78u); return;
}
__attribute__((noinline)) void fn_00588b78(X86 *RECOMP_CTX c) {
    {   /* 00588b78 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 00588b7a MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 00588b7d MOV dword ptr [ESI + 0x2c],EAX */
    wr32(c->r[6], (uint32_t)(0xa2787cu));  /* 00588b80 MOV dword ptr [ESI],0xa2787c */
    c->r[0] = c->r[6];  /* 00588b86 MOV EAX,ESI */
    {   /* 00588b88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588b89 RET */
}
__attribute__((noinline)) void fn_00588b90(X86 *RECOMP_CTX c) {
    c->r[0] = 0x402u;  /* 00588b90 MOV EAX,0x402 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588b95 RET */
}
__attribute__((noinline)) void fn_00588ba0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2787cu));  /* 00588ba0 MOV dword ptr [ECX],0xa2787c */
    c->eip = 0x588ba6u; recomp_jump(c, 0x578930u); return;  /* 00588ba6 JMP 0x578930 */
}
__attribute__((noinline)) void fn_00588bb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00588bb0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00588bb4 SUB EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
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
    if (c->eflags_zf) { c->eip = 0x588bb7u; recomp_jump(c, 0x588bc6u); return; }  /* 00588bb7 JE 0x588bc6 */
    c->eip = 0x588bb7u; recomp_jump(c, 0x588bb9u); return;
}
__attribute__((noinline)) void fn_00588bb9(X86 *RECOMP_CTX c) {
    {   /* 00588bb9 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x588bbau; recomp_jump(c, 0x588bcdu); return; }  /* 00588bba JNE 0x588bcd */
    c->eip = 0x588bbau; recomp_jump(c, 0x588bbcu); return;
}
__attribute__((noinline)) void fn_00588bbc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00588bbc MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 00588bc0 MOV dword ptr [ECX + 0x2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588bc3 RET 0x8 */
}
__attribute__((noinline)) void fn_00588bc6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00588bc6 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[2]));  /* 00588bca MOV dword ptr [ECX + 0x28],EDX */
    c->eip = 0x588bcau; recomp_jump(c, 0x588bcdu); return;
}
__attribute__((noinline)) void fn_00588bcd(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588bcd RET 0x8 */
}
__attribute__((noinline)) void fn_00588bd0(X86 *RECOMP_CTX c) {
    {   /* 00588bd0 CMP dword ptr [ESP + 0x4],0xc */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00588bd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588bd6 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x588bd8u; recomp_jump(c, 0x588c1du); return; }  /* 00588bd8 JNE 0x588c1d */
    c->eip = 0x588bd8u; recomp_jump(c, 0x588bdau); return;
}
__attribute__((noinline)) void fn_00588bda(X86 *RECOMP_CTX c) {
    {   /* 00588bda PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588bdb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588bdd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588bdf CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588be4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x588bdfu; recomp_jump(c, 0x588be4u); return;
}
__attribute__((noinline)) void fn_00588be4(X86 *RECOMP_CTX c) {
    {   /* 00588be4 ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 00588be7 MOV EDI,EAX */
    {   /* 00588be9 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x588beeu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x588be9u; recomp_jump(c, 0x588beeu); return;
}
__attribute__((noinline)) void fn_00588bee(X86 *RECOMP_CTX c) {
    {   /* 00588bee FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588bf2 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x588bf7u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x588bf2u; recomp_jump(c, 0x588bf7u); return;
}
__attribute__((noinline)) void fn_00588bf7(X86 *RECOMP_CTX c) {
    {   /* 00588bf7 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00588bfd FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00588c00 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00588c04 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c09u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588c04u; recomp_jump(c, 0x588c09u); return;
}
__attribute__((noinline)) void fn_00588c09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00588c09 MOV ECX,dword ptr [ESI + 0x2c] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00588c0c MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00588c10 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c15u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x588c10u; recomp_jump(c, 0x588c15u); return;
}
__attribute__((noinline)) void fn_00588c15(X86 *RECOMP_CTX c) {
    {   /* 00588c15 FISUB dword ptr [ESP + 0xc] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00588c19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588c1a FSTP float ptr [ESI + 0x38] */
        wrf32((c->r[6] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x588c1au; recomp_jump(c, 0x588c1du); return;
}
__attribute__((noinline)) void fn_00588c1d(X86 *RECOMP_CTX c) {
    {   /* 00588c1d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588c1e RET 0x8 */
}
__attribute__((noinline)) void fn_00588c30(X86 *RECOMP_CTX c) {
    {   /* 00588c30 CMP dword ptr [ESP + 0x4],0xc */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00588c35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588c36 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x588c38u; recomp_jump(c, 0x588ce5u); return; }  /* 00588c38 JNE 0x588ce5 */
    c->eip = 0x588c38u; recomp_jump(c, 0x588c3eu); return;
}
__attribute__((noinline)) void fn_00588c3e(X86 *RECOMP_CTX c) {
    {   /* 00588c3e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588c3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588c41 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588c43 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c48u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x588c43u; recomp_jump(c, 0x588c48u); return;
}
__attribute__((noinline)) void fn_00588c48(X86 *RECOMP_CTX c) {
    {   /* 00588c48 ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 00588c4b MOV EDI,EAX */
    {   /* 00588c4d CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c52u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x588c4du; recomp_jump(c, 0x588c52u); return;
}
__attribute__((noinline)) void fn_00588c52(X86 *RECOMP_CTX c) {
    {   /* 00588c52 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588c56 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c5bu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x588c56u; recomp_jump(c, 0x588c5bu); return;
}
__attribute__((noinline)) void fn_00588c5b(X86 *RECOMP_CTX c) {
    {   /* 00588c5b FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00588c61 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00588c64 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00588c68 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c6du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588c68u; recomp_jump(c, 0x588c6du); return;
}
__attribute__((noinline)) void fn_00588c6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588c6d MOV ECX,dword ptr [ESI + 0x28] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00588c70 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00588c74 FILD dword ptr [ESP + 0xc] */
    {   /* 00588c78 FADD float ptr [ESI + 0x38] */
        double v_ = (double)rdf32((c->r[6] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00588c7b FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588c7f CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c84u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x588c7fu; recomp_jump(c, 0x588c84u); return;
}
__attribute__((noinline)) void fn_00588c84(X86 *RECOMP_CTX c) {
    {   /* 00588c84 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00588c88 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 00588c8b PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588c90 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588c94 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588c99u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588c94u; recomp_jump(c, 0x588c99u); return;
}
__attribute__((noinline)) void fn_00588c99(X86 *RECOMP_CTX c) {
    {   /* 00588c99 FDIVR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588c9d MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588ca0 PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ca5 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588caa FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588cae CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588cb3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588caeu; recomp_jump(c, 0x588cb3u); return;
}
__attribute__((noinline)) void fn_00588cb3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00588cb3 FLD float ptr [ESP + 0xc] */
    {   /* 00588cb7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588cbcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588cb7u; recomp_jump(c, 0x588cbcu); return;
}
__attribute__((noinline)) void fn_00588cbc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00588cbc MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00588cc0 FILD dword ptr [ESP + 0xc] */
    {   /* 00588cc4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588cc5 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588cc8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588ccb PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588cd0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588cd5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588cd0u; recomp_jump(c, 0x588cd5u); return;
}
__attribute__((noinline)) void fn_00588cd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588cd5 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588cd8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588cda PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588cdf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ce4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588cdfu; recomp_jump(c, 0x588ce4u); return;
}
__attribute__((noinline)) void fn_00588ce4(X86 *RECOMP_CTX c) {
    {   /* 00588ce4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x588ce4u; recomp_jump(c, 0x588ce5u); return;
}
__attribute__((noinline)) void fn_00588ce5(X86 *RECOMP_CTX c) {
    {   /* 00588ce5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588ce6 RET 0x8 */
}
__attribute__((noinline)) void fn_00588cf0(X86 *RECOMP_CTX c) {
    {   /* 00588cf0 SUB ESP,0x8 */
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
    {   /* 00588cf3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588cf4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588cf5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588cf7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588cf9 MOV ESI,ECX */
    {   /* 00588cfb CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d00u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x588cfbu; recomp_jump(c, 0x588d00u); return;
}
__attribute__((noinline)) void fn_00588d00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588d00 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00588d03 ADD ESP,0x8 */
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
    {   /* 00588d06 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 00588d0b MOV EDI,EAX */
    {   /* 00588d0d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d12u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588d0du; recomp_jump(c, 0x588d12u); return;
}
__attribute__((noinline)) void fn_00588d12(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00588d12 FLD float ptr [0x9eb4e0] */
    {   /* 00588d18 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00588d1a FNSTSW AX */
    {   /* 00588d1c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x588d1fu; recomp_jump(c, 0x588dd4u); return; }  /* 00588d1f JP 0x588dd4 */
    c->eip = 0x588d1fu; recomp_jump(c, 0x588d25u); return;
}
__attribute__((noinline)) void fn_00588d25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588d25 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588d28 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588d2d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d32u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588d2du; recomp_jump(c, 0x588d32u); return;
}
__attribute__((noinline)) void fn_00588d32(X86 *RECOMP_CTX c) {
    {   /* 00588d32 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d37u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588d32u; recomp_jump(c, 0x588d37u); return;
}
__attribute__((noinline)) void fn_00588d37(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x38u)));  /* 00588d37 FLD float ptr [EDI + 0x38] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00588d3a MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00588d3e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d43u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588d3eu; recomp_jump(c, 0x588d43u); return;
}
__attribute__((noinline)) void fn_00588d43(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00588d43 MOV ECX,EAX */
    c->r[0] = 0x77777777u;  /* 00588d45 MOV EAX,0x77777777 */
    imul32(c, (uint32_t)(c->r[1]));  /* 00588d4a IMUL ECX */
    {   /* 00588d4c SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x6u);  /* 00588d4e SAR EDX,0x6 */
    c->r[0] = c->r[2];  /* 00588d51 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 00588d53 SHR EAX,0x1f */
    {   /* 00588d56 ADD EAX,EDX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00588d58 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 00588d5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00588d5d MOV ECX,dword ptr [ESI + 0x2c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00588d60 FILD dword ptr [ESP + 0xc] */
    {   /* 00588d64 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588d67 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588d6c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d71u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588d6cu; recomp_jump(c, 0x588d71u); return;
}
__attribute__((noinline)) void fn_00588d71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00588d71 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 00588d74 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588d76 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588d7b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d80u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588d7bu; recomp_jump(c, 0x588d80u); return;
}
__attribute__((noinline)) void fn_00588d80(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00588d80 FILD dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00588d84 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00588d87 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588d8c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00588d90 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588d95u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588d90u; recomp_jump(c, 0x588d95u); return;
}
__attribute__((noinline)) void fn_00588d95(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00588d95 FLD float ptr [ESP + 0xc] */
    {   /* 00588d99 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00588d9b FNSTSW AX */
    {   /* 00588d9d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x588da0u; recomp_jump(c, 0x588e62u); return; }  /* 00588da0 JNP 0x588e62 */
    c->eip = 0x588da0u; recomp_jump(c, 0x588da6u); return;
}
__attribute__((noinline)) void fn_00588da6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00588da6 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00588daa MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32(c->r[6]);  /* 00588dae MOV EDX,dword ptr [ESI] */
    {   /* 00588db0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588db1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00588db2 MOV ECX,ESI */
    {   /* 00588db4 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x588db7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x588db4u; recomp_jump(c, 0x588db7u); return;
}
__attribute__((noinline)) void fn_00588db7(X86 *RECOMP_CTX c) {
    {   /* 00588db7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588db9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588dbb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588dbd CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588dc2u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x588dbdu; recomp_jump(c, 0x588dc2u); return;
}
__attribute__((noinline)) void fn_00588dc2(X86 *RECOMP_CTX c) {
    {   /* 00588dc2 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 00588dc5 MOV ECX,EAX */
    {   /* 00588dc7 CALL 0x570ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588dccu);
        recomp_call(c, 0x570ab0u);
    }
    c->eip = 0x588dc7u; recomp_jump(c, 0x588dccu); return;
}
__attribute__((noinline)) void fn_00588dcc(X86 *RECOMP_CTX c) {
    {   /* 00588dcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588dcd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00588dce ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588dd1 RET 0x8 */
}
__attribute__((noinline)) void fn_00588dd4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588dd4 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00588dd7 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ddc CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588de1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588ddcu; recomp_jump(c, 0x588de1u); return;
}
__attribute__((noinline)) void fn_00588de1(X86 *RECOMP_CTX c) {
    {   /* 00588de1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588de6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588de1u; recomp_jump(c, 0x588de6u); return;
}
__attribute__((noinline)) void fn_00588de6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x38u)));  /* 00588de6 FLD float ptr [EDI + 0x38] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00588de9 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00588ded CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588df2u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588dedu; recomp_jump(c, 0x588df2u); return;
}
__attribute__((noinline)) void fn_00588df2(X86 *RECOMP_CTX c) {
    {   /* 00588df2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588df4 MOV ECX,dword ptr [ESI + 0x4] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x588df7u; recomp_jump(c, 0x588e00u); return; }  /* 00588df7 JLE 0x588e00 */
    c->eip = 0x588df7u; recomp_jump(c, 0x588df9u); return;
}
__attribute__((noinline)) void fn_00588df9(X86 *RECOMP_CTX c) {
    {   /* 00588df9 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588dfeu; recomp_jump(c, 0x588e05u); return;  /* 00588dfe JMP 0x588e05 */
}
__attribute__((noinline)) void fn_00588e00(X86 *RECOMP_CTX c) {
    {   /* 00588e00 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588e00u; recomp_jump(c, 0x588e05u); return;
}
__attribute__((noinline)) void fn_00588e05(X86 *RECOMP_CTX c) {
    {   /* 00588e05 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e0a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e0fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588e0au; recomp_jump(c, 0x588e0fu); return;
}
__attribute__((noinline)) void fn_00588e0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588e0f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00588e12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e14 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e19 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e1eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588e19u; recomp_jump(c, 0x588e1eu); return;
}
__attribute__((noinline)) void fn_00588e1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588e1e MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00588e21 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e26 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e2bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588e26u; recomp_jump(c, 0x588e2bu); return;
}
__attribute__((noinline)) void fn_00588e2b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00588e2b FILD dword ptr [ESP + 0x18] */
    {   /* 00588e2f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00588e31 FNSTSW AX */
    {   /* 00588e33 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x588e36u; recomp_jump(c, 0x588e62u); return; }  /* 00588e36 JNP 0x588e62 */
    c->eip = 0x588e36u; recomp_jump(c, 0x588e38u); return;
}
__attribute__((noinline)) void fn_00588e38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588e38 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00588e3b PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e40 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e45u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x588e40u; recomp_jump(c, 0x588e45u); return;
}
__attribute__((noinline)) void fn_00588e45(X86 *RECOMP_CTX c) {
    {   /* 00588e45 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e4au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x588e45u; recomp_jump(c, 0x588e4au); return;
}
__attribute__((noinline)) void fn_00588e4a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00588e4a MOV ESI,EAX */
    {   /* 00588e4c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588e4eu; recomp_jump(c, 0x588e62u); return; }  /* 00588e4e JE 0x588e62 */
    c->eip = 0x588e4eu; recomp_jump(c, 0x588e50u); return;
}
__attribute__((noinline)) void fn_00588e50(X86 *RECOMP_CTX c) {
    {   /* 00588e50 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e52 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e54 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e59u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x588e54u; recomp_jump(c, 0x588e59u); return;
}
__attribute__((noinline)) void fn_00588e59(X86 *RECOMP_CTX c) {
    {   /* 00588e59 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e5a CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e5fu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x588e5au; recomp_jump(c, 0x588e5fu); return;
}
__attribute__((noinline)) void fn_00588e5f(X86 *RECOMP_CTX c) {
    {   /* 00588e5f ADD ESP,0xc */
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
    c->eip = 0x588e5fu; recomp_jump(c, 0x588e62u); return;
}
__attribute__((noinline)) void fn_00588e62(X86 *RECOMP_CTX c) {
    {   /* 00588e62 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588e63 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00588e64 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588e67 RET 0x8 */
}
__attribute__((noinline)) void fn_00588e70(X86 *RECOMP_CTX c) {
    {   /* 00588e70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e72 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00588e77 MOV EDI,ECX */
    {   /* 00588e79 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e7eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x588e79u; recomp_jump(c, 0x588e7eu); return;
}
__attribute__((noinline)) void fn_00588e7e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00588e7e MOV ESI,EAX */
    {   /* 00588e80 ADD ESP,0x4 */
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
    {   /* 00588e83 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588e85u; recomp_jump(c, 0x588ed4u); return; }  /* 00588e85 JE 0x588ed4 */
    c->eip = 0x588e85u; recomp_jump(c, 0x588e87u); return;
}
__attribute__((noinline)) void fn_00588e87(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00588e87 MOV ECX,ESI */
    {   /* 00588e89 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x588e8eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x588e89u; recomp_jump(c, 0x588e8eu); return;
}
__attribute__((noinline)) void fn_00588e8e(X86 *RECOMP_CTX c) {
    {   /* 00588e8e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588e90u; recomp_jump(c, 0x588ed4u); return; }  /* 00588e90 JE 0x588ed4 */
    c->eip = 0x588e90u; recomp_jump(c, 0x588e92u); return;
}
__attribute__((noinline)) void fn_00588e92(X86 *RECOMP_CTX c) {
    {   /* 00588e92 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588e97 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00588e9c MOV ECX,ESI */
    {   /* 00588e9e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ea3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588e9eu; recomp_jump(c, 0x588ea3u); return;
}
__attribute__((noinline)) void fn_00588ea3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00588ea3 MOV ECX,ESI */
    {   /* 00588ea5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x588eaau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x588ea5u; recomp_jump(c, 0x588eaau); return;
}
__attribute__((noinline)) void fn_00588eaa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00588eaa MOV ECX,EAX */
    {   /* 00588eac CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588eb1u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x588eacu; recomp_jump(c, 0x588eb1u); return;
}
__attribute__((noinline)) void fn_00588eb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x34u));  /* 00588eb1 MOV EAX,dword ptr [EDI + 0x34] */
    {   /* 00588eb4 TEST byte ptr [EAX + 0x88],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x88u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588ebbu; recomp_jump(c, 0x588ecau); return; }  /* 00588ebb JE 0x588eca */
    c->eip = 0x588ebbu; recomp_jump(c, 0x588ebdu); return;
}
__attribute__((noinline)) void fn_00588ebd(X86 *RECOMP_CTX c) {
    {   /* 00588ebd PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ebf CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ec4u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x588ebfu; recomp_jump(c, 0x588ec4u); return;
}
__attribute__((noinline)) void fn_00588ec4(X86 *RECOMP_CTX c) {
    {   /* 00588ec4 ADD ESP,0x4 */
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
    {   /* 00588ec7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588ec8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588ec9 RET */
}
__attribute__((noinline)) void fn_00588eca(X86 *RECOMP_CTX c) {
    {   /* 00588eca PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588ecc CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x588ed1u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x588eccu; recomp_jump(c, 0x588ed1u); return;
}
__attribute__((noinline)) void fn_00588ed1(X86 *RECOMP_CTX c) {
    {   /* 00588ed1 ADD ESP,0x4 */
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
    c->eip = 0x588ed1u; recomp_jump(c, 0x588ed4u); return;
}
__attribute__((noinline)) void fn_00588ed4(X86 *RECOMP_CTX c) {
    {   /* 00588ed4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00588ed5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00588ed6 RET */
}
__attribute__((noinline)) void fn_00588ee0(X86 *RECOMP_CTX c) {
    {   /* 00588ee0 CMP dword ptr [ESP + 0x4],0x20 */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x588ee5u; recomp_jump(c, 0x588ef1u); return; }  /* 00588ee5 JNE 0x588ef1 */
    c->eip = 0x588ee5u; recomp_jump(c, 0x588ee7u); return;
}
__attribute__((noinline)) void fn_00588ee7(X86 *RECOMP_CTX c) {
    {   /* 00588ee7 CALL 0x588e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x588eecu);
        recomp_call(c, 0x588e70u);
    }
    c->eip = 0x588ee7u; recomp_jump(c, 0x588eecu); return;
}
__attribute__((noinline)) void fn_00588eec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00588eec MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00588eee RET 0x4 */
}
__attribute__((noinline)) void fn_00588ef1(X86 *RECOMP_CTX c) {
    {   /* 00588ef1 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00588ef3 RET 0x4 */
}
__attribute__((noinline)) void fn_00588f00(X86 *RECOMP_CTX c) {
    {   /* 00588f00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588f01 MOV ESI,ECX */
    {   /* 00588f03 CALL 0x588ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588f08u);
        recomp_call(c, 0x588ba0u);
    }
    c->eip = 0x588f03u; recomp_jump(c, 0x588f08u); return;
}
__attribute__((noinline)) void fn_00588f08(X86 *RECOMP_CTX c) {
    {   /* 00588f08 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x588f0du; recomp_jump(c, 0x588f18u); return; }  /* 00588f0d JE 0x588f18 */
    c->eip = 0x588f0du; recomp_jump(c, 0x588f0fu); return;
}
__attribute__((noinline)) void fn_00588f0f(X86 *RECOMP_CTX c) {
    {   /* 00588f0f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f10 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588f15u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x588f10u; recomp_jump(c, 0x588f15u); return;
}
__attribute__((noinline)) void fn_00588f15(X86 *RECOMP_CTX c) {
    {   /* 00588f15 ADD ESP,0x4 */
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
    c->eip = 0x588f15u; recomp_jump(c, 0x588f18u); return;
}
__attribute__((noinline)) void fn_00588f18(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00588f18 MOV EAX,ESI */
    {   /* 00588f1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00588f1b RET 0x4 */
}
__attribute__((noinline)) void fn_00588f20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00588f20 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00588f24 CMP EAX,0x1f */
        uint32_t a_ = c->r[0], b_ = 0x1fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00588f27 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00588f28 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x588f2au; recomp_jump(c, 0x588f35u); return; }  /* 00588f2a JNE 0x588f35 */
    c->eip = 0x588f2au; recomp_jump(c, 0x588f2cu); return;
}
__attribute__((noinline)) void fn_00588f2c(X86 *RECOMP_CTX c) {
    {   /* 00588f2c CALL 0x588e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x588f31u);
        recomp_call(c, 0x588e70u);
    }
    c->eip = 0x588f2cu; recomp_jump(c, 0x588f31u); return;
}
__attribute__((noinline)) void fn_00588f31(X86 *RECOMP_CTX c) {
    {   /* 00588f31 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588f32 RET 0x8 */
}
__attribute__((noinline)) void fn_00588f35(X86 *RECOMP_CTX c) {
    {   /* 00588f35 CMP EAX,0x20 */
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
    if (!c->eflags_zf) { c->eip = 0x588f38u; recomp_jump(c, 0x588f6bu); return; }  /* 00588f38 JNE 0x588f6b */
    c->eip = 0x588f38u; recomp_jump(c, 0x588f3au); return;
}
__attribute__((noinline)) void fn_00588f3a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00588f3a MOV ECX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32(0xad51d4u);  /* 00588f3d MOV EAX,dword ptr [0xad51d4] */
    {   /* 00588f42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 00588f43 MOV EDI,dword ptr [EAX] */
    {   /* 00588f45 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f47 ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 00588f4a CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x588f4fu);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x588f4au; recomp_jump(c, 0x588f4fu); return;
}
__attribute__((noinline)) void fn_00588f4f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 00588f4f MOV EDX,dword ptr [ESI + 0x30] */
    c->r[1] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 00588f52 MOVSX ECX,AX */
    {   /* 00588f55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 00588f56 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00588f5c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f5d CALL dword ptr [EDI + 0x2cc] */
        uint32_t t_ = rd32((c->r[7] + 0x2ccu));
        c->r[4] -= 4; wr32(c->r[4], 0x588f63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x588f5du; recomp_jump(c, 0x588f63u); return;
}
__attribute__((noinline)) void fn_00588f63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00588f63 MOV ECX,ESI */
    {   /* 00588f65 CALL 0x588e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x588f6au);
        recomp_call(c, 0x588e70u);
    }
    c->eip = 0x588f65u; recomp_jump(c, 0x588f6au); return;
}
__attribute__((noinline)) void fn_00588f6a(X86 *RECOMP_CTX c) {
    {   /* 00588f6a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x588f6au; recomp_jump(c, 0x588f6bu); return;
}
__attribute__((noinline)) void fn_00588f6b(X86 *RECOMP_CTX c) {
    {   /* 00588f6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00588f6c RET 0x8 */
}
__attribute__((noinline)) void fn_00588f70(X86 *RECOMP_CTX c) {
    {   /* 00588f70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00588f72 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00588f78 PUSH 0x9821c8 */
        uint32_t v_ = 0x9821c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00588f7e MOV dword ptr FS:[0x0],ESP */
    {   /* 00588f85 SUB ESP,0x8 */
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
    {   /* 00588f88 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f89 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f8a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588f8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00588f8c MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 00588f90 TEST byte ptr [EDI + 0x88],0x1 */
        uint32_t r_ = (rd8((c->r[7] + 0x88u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 00588f97 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00588f99 MOV ECX,dword ptr [ESI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x588f9cu; recomp_jump(c, 0x588fa5u); return; }  /* 00588f9c JE 0x588fa5 */
    c->eip = 0x588f9cu; recomp_jump(c, 0x588f9eu); return;
}
__attribute__((noinline)) void fn_00588f9e(X86 *RECOMP_CTX c) {
    {   /* 00588f9e PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588fa3u; recomp_jump(c, 0x588faau); return;  /* 00588fa3 JMP 0x588faa */
}
__attribute__((noinline)) void fn_00588fa5(X86 *RECOMP_CTX c) {
    {   /* 00588fa5 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588fa5u; recomp_jump(c, 0x588faau); return;
}
__attribute__((noinline)) void fn_00588faa(X86 *RECOMP_CTX c) {
    {   /* 00588faa PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588faf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588fb4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x588fafu; recomp_jump(c, 0x588fb4u); return;
}
__attribute__((noinline)) void fn_00588fb4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x80u));  /* 00588fb4 MOV EAX,dword ptr [EDI + 0x80] */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 00588fba MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 00588fbd ADD EDI,0x80 */
        uint32_t a_ = c->r[7], b_ = 0x80u;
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
    {   /* 00588fc3 PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588fc8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00588fca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00588fcb MOV ECX,EDI */
    {   /* 00588fcd CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x588fd0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x588fcdu; recomp_jump(c, 0x588fd0u); return;
}
__attribute__((noinline)) void fn_00588fd0(X86 *RECOMP_CTX c) {
    {   /* 00588fd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00588fd1 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00588fd6 MOV ECX,EBX */
    {   /* 00588fd8 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x588fddu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x588fd8u; recomp_jump(c, 0x588fddu); return;
}
__attribute__((noinline)) void fn_00588fdd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00588fdd MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00588fe1 CMP EAX,EBP */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00588fe3 MOV dword ptr [ESI + 0x30],EAX */
    if (c->eflags_zf) { c->eip = 0x588fe6u; recomp_jump(c, 0x588ffcu); return; }  /* 00588fe6 JE 0x588ffc */
    c->eip = 0x588fe6u; recomp_jump(c, 0x588fe8u); return;
}
__attribute__((noinline)) void fn_00588fe8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00588fe8 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00588fec TEST byte ptr [ECX + 0x88],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x88u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x588ff3u; recomp_jump(c, 0x588ffcu); return; }  /* 00588ff3 JNE 0x588ffc */
    c->eip = 0x588ff3u; recomp_jump(c, 0x588ff5u); return;
}
__attribute__((noinline)) void fn_00588ff5(X86 *RECOMP_CTX c) {
    {   /* 00588ff5 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588ffau; recomp_jump(c, 0x589001u); return;  /* 00588ffa JMP 0x589001 */
}
__attribute__((noinline)) void fn_00588ffc(X86 *RECOMP_CTX c) {
    {   /* 00588ffc PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x588ffcu; recomp_jump(c, 0x589001u); return;
}
__attribute__((noinline)) void fn_00589001(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00589001 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00589004 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589009 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58900eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x589009u; recomp_jump(c, 0x58900eu); return;
}
__attribute__((noinline)) void fn_0058900e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0058900e MOV EDX,dword ptr [EDI] */
    {   /* 00589010 PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589015 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00589016 MOV ECX,EDI */
    {   /* 00589018 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x58901bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x589018u; recomp_jump(c, 0x58901bu); return;
}
__attribute__((noinline)) void fn_0058901b(X86 *RECOMP_CTX c) {
    {   /* 0058901b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058901c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0058901d LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 00589021 MOV dword ptr [ESP + 0x18],EBP */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[5]));  /* 00589025 MOV word ptr [ESP + 0x1c],BP */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[5]));  /* 0058902a MOV word ptr [ESP + 0x1e],BP */
    {   /* 0058902f CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x589034u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x58902fu; recomp_jump(c, 0x589034u); return;
}
__attribute__((noinline)) void fn_00589034(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00589034 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00589037 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058903c PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 00589041 MOV dword ptr [ESP + 0x28],EBP */
    {   /* 00589045 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58904au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x589045u; recomp_jump(c, 0x58904au); return;
}
__attribute__((noinline)) void fn_0058904a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0058904a MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0058904d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058904e PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589053 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x589058u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x589053u; recomp_jump(c, 0x589058u); return;
}
__attribute__((noinline)) void fn_00589058(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00589058 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0058905c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058905d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x589062u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58905du; recomp_jump(c, 0x589062u); return;
}
__attribute__((noinline)) void fn_00589062(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00589062 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00589066 ADD ESP,0x4 */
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
    {   /* 00589069 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058906a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0058906b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0058906c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0058906d MOV dword ptr FS:[0x0],ECX */
    {   /* 00589074 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00589077 RET 0x8 */
}
__attribute__((noinline)) void fn_00589080(X86 *RECOMP_CTX c) {
    {   /* 00589080 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589082 PUSH 0x982201 */
        uint32_t v_ = 0x982201u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00589087 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0058908d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0058908e MOV dword ptr FS:[0x0],ESP */
    {   /* 00589095 SUB ESP,0x168 */
        uint32_t a_ = c->r[4], b_ = 0x168u;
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
    c->r[0] = rd32(0xad3404u);  /* 0058909b MOV EAX,dword ptr [0xad3404] */
    {   /* 005890a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890a2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005890a4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005890a6 MOV ESI,ECX */
    {   /* 005890a8 PUSH 0xa278dc */
        uint32_t v_ = 0xa278dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 005890ad LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x178u), (uint32_t)(c->r[0]));  /* 005890b1 MOV dword ptr [ESP + 0x178],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 005890b8 MOV dword ptr [ESP + 0x1c],EBX */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[3]));  /* 005890bc MOV word ptr [ESP + 0x20],BX */
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[3]));  /* 005890c1 MOV word ptr [ESP + 0x22],BX */
    {   /* 005890c6 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5890cbu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5890c6u; recomp_jump(c, 0x5890cbu); return;
}
__attribute__((noinline)) void fn_005890cb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 005890cb MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 005890cf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890d0 PUSH 0x2800 */
        uint32_t v_ = 0x2800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 005890d7 LEA ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x18cu), (uint32_t)(c->r[3]));  /* 005890db MOV dword ptr [ESP + 0x18c],EBX */
    {   /* 005890e2 CALL 0x42f170 */
        c->r[4] -= 4; wr32(c->r[4], 0x5890e7u);
        recomp_call(c, 0x42f170u);
    }
    c->eip = 0x5890e2u; recomp_jump(c, 0x5890e7u); return;
}
__attribute__((noinline)) void fn_005890e7(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 005890e7 MOV dword ptr [ESP + 0xc],EBX */
    wr16((c->r[4] + 0x10u), (uint16_t)((uint16_t)c->r[3]));  /* 005890eb MOV word ptr [ESP + 0x10],BX */
    wr16((c->r[4] + 0x12u), (uint16_t)((uint16_t)c->r[3]));  /* 005890f0 MOV word ptr [ESP + 0x12],BX */
    {   /* 005890f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005890f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 005890f7 LEA ECX,dword ptr [ESP + 0x24] */
    wr8((c->r[4] + 0x184u), (uint8_t)(0x2u));  /* 005890fb MOV byte ptr [ESP + 0x184],0x2 */
    {   /* 00589103 CALL 0x42e910 */
        c->r[4] -= 4; wr32(c->r[4], 0x589108u);
        recomp_call(c, 0x42e910u);
    }
    c->eip = 0x589103u; recomp_jump(c, 0x589108u); return;
}
__attribute__((noinline)) void fn_00589108(X86 *RECOMP_CTX c) {
    {   /* 00589108 CMP byte ptr [ESP + 0x40],BL */
        uint32_t ad_ = (c->r[4] + 0x40u);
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
    if (!c->eflags_zf) { c->eip = 0x58910cu; recomp_jump(c, 0x58912du); return; }  /* 0058910c JNE 0x58912d */
    c->eip = 0x58910cu; recomp_jump(c, 0x58910eu); return;
}
__attribute__((noinline)) void fn_0058910e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0058910e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00589112 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589113 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589114 PUSH 0xa278b8 */
        uint32_t v_ = 0xa278b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589119 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x58911eu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x589119u; recomp_jump(c, 0x58911eu); return;
}
__attribute__((noinline)) void fn_0058911e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0058911e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00589122 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589123 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x589128u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x589123u; recomp_jump(c, 0x589128u); return;
}
__attribute__((noinline)) void fn_00589128(X86 *RECOMP_CTX c) {
    {   /* 00589128 ADD ESP,0x10 */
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
    c->eip = 0x58912bu; recomp_jump(c, 0x58917cu); return;  /* 0058912b JMP 0x58917c */
}
__attribute__((noinline)) void fn_0058912d(X86 *RECOMP_CTX c) {
    {   /* 0058912d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 0058912f LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00589133 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00589134 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00589138 CALL 0x42f290 */
        c->r[4] -= 4; wr32(c->r[4], 0x58913du);
        recomp_call(c, 0x42f290u);
    }
    c->eip = 0x589138u; recomp_jump(c, 0x58913du); return;
}
__attribute__((noinline)) void fn_0058913d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0058913d MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00589141 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00589144 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589145 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058914a CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58914fu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x58914au; recomp_jump(c, 0x58914fu); return;
}
__attribute__((noinline)) void fn_0058914f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0058914f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00589152 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589157 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058915c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x589161u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58915cu; recomp_jump(c, 0x589161u); return;
}
__attribute__((noinline)) void fn_00589161(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00589161 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00589164 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589165 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058916a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58916fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58916au; recomp_jump(c, 0x58916fu); return;
}
__attribute__((noinline)) void fn_0058916f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0058916f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00589173 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589174 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x589179u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x589174u; recomp_jump(c, 0x589179u); return;
}
__attribute__((noinline)) void fn_00589179(X86 *RECOMP_CTX c) {
    {   /* 00589179 ADD ESP,0x4 */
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
    c->eip = 0x589179u; recomp_jump(c, 0x58917cu); return;
}
__attribute__((noinline)) void fn_0058917c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0058917c LEA ECX,dword ptr [ESP + 0x1c] */
    wr8((c->r[4] + 0x17cu), (uint8_t)((uint8_t)c->r[3]));  /* 00589180 MOV byte ptr [ESP + 0x17c],BL */
    wr16((c->r[4] + 0x10u), (uint16_t)((uint16_t)c->r[3]));  /* 00589187 MOV word ptr [ESP + 0x10],BX */
    wr16((c->r[4] + 0x12u), (uint16_t)((uint16_t)c->r[3]));  /* 0058918c MOV word ptr [ESP + 0x12],BX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 00589191 MOV dword ptr [ESP + 0xc],EBX */
    {   /* 00589195 CALL 0x42ed30 */
        c->r[4] -= 4; wr32(c->r[4], 0x58919au);
        recomp_call(c, 0x42ed30u);
    }
    c->eip = 0x589195u; recomp_jump(c, 0x58919au); return;
}
__attribute__((noinline)) void fn_0058919a(X86 *RECOMP_CTX c) {
    {   /* 0058919a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058919b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5891a0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58919bu; recomp_jump(c, 0x5891a0u); return;
}
__attribute__((noinline)) void fn_005891a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x178u));  /* 005891a0 MOV ECX,dword ptr [ESP + 0x178] */
    {   /* 005891a7 ADD ESP,0x4 */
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
    {   /* 005891aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005891ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005891ac MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x168u));  /* 005891b3 MOV ECX,dword ptr [ESP + 0x168] */
    {   /* 005891ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005891bb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5891c0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5891bbu; recomp_jump(c, 0x5891c0u); return;
}
__attribute__((noinline)) void fn_005891c0(X86 *RECOMP_CTX c) {
    {   /* 005891c0 ADD ESP,0x174 */
        uint32_t a_ = c->r[4], b_ = 0x174u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005891c6 RET */
}
__attribute__((noinline)) void fn_005891d0(X86 *RECOMP_CTX c) {
    {   /* 005891d0 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005891d5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5891dau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5891d5u; recomp_jump(c, 0x5891dau); return;
}
__attribute__((noinline)) void fn_005891da(X86 *RECOMP_CTX c) {
    {   /* 005891da ADD ESP,0x4 */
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
    {   /* 005891dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5891dfu; recomp_jump(c, 0x5891e9u); return; }  /* 005891df JE 0x5891e9 */
    c->eip = 0x5891dfu; recomp_jump(c, 0x5891e1u); return;
}
__attribute__((noinline)) void fn_005891e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005891e1 MOV EDX,dword ptr [EAX] */
    {   /* 005891e3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005891e5 MOV ECX,EAX */
    {   /* 005891e7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5891e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5891e7u; recomp_jump(c, 0x5891e9u); return;
}
__attribute__((noinline)) void fn_005891e9(X86 *RECOMP_CTX c) {
    {   /* 005891e9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 005891ea MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 005891ee TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5891f0u; recomp_jump(c, 0x5891f6u); return; }  /* 005891f0 JNE 0x5891f6 */
    c->eip = 0x5891f0u; recomp_jump(c, 0x5891f2u); return;
}
__attribute__((noinline)) void fn_005891f2(X86 *RECOMP_CTX c) {
    {   /* 005891f2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005891f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005891f5 RET */
}
__attribute__((noinline)) void fn_005891f6(X86 *RECOMP_CTX c) {
    {   /* 005891f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005891f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005891f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005891fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005891fc CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x589201u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5891fcu; recomp_jump(c, 0x589201u); return;
}
__attribute__((noinline)) void fn_00589201(X86 *RECOMP_CTX c) {
    {   /* 00589201 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 00589204 MOV ESI,EAX */
    {   /* 00589206 CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x58920bu);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x589206u; recomp_jump(c, 0x58920bu); return;
}
__attribute__((noinline)) void fn_0058920b(X86 *RECOMP_CTX c) {
    {   /* 0058920b FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0058920f MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 00589212 PUSH 0xa260bc */
        uint32_t v_ = 0xa260bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589217 CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58921cu);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x589217u; recomp_jump(c, 0x58921cu); return;
}
__attribute__((noinline)) void fn_0058921c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058921c MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 0058921e MOV ECX,EDI */
    {   /* 00589220 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x589225u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x589220u; recomp_jump(c, 0x589225u); return;
}
__attribute__((noinline)) void fn_00589225(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00589225 MOV ESI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 00589227 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00589229 MOV ECX,ESI */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[5]));  /* 0058922b MOV dword ptr [ESI + 0x34],EBP */
    {   /* 0058922e CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x589231u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58922eu; recomp_jump(c, 0x589231u); return;
}
__attribute__((noinline)) void fn_00589231(X86 *RECOMP_CTX c) {
    {   /* 00589231 CMP EAX,0x402 */
        uint32_t a_ = c->r[0], b_ = 0x402u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x589236u; recomp_jump(c, 0x589315u); return; }  /* 00589236 JNE 0x589315 */
    c->eip = 0x589236u; recomp_jump(c, 0x58923cu); return;
}
__attribute__((noinline)) void fn_0058923c(X86 *RECOMP_CTX c) {
    {   /* 0058923c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058923d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058923f PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589244 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589249 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058924b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058924c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x589251u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58924cu; recomp_jump(c, 0x589251u); return;
}
__attribute__((noinline)) void fn_00589251(X86 *RECOMP_CTX c) {
    {   /* 00589251 ADD ESP,0x14 */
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
    {   /* 00589254 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00589255 MOV ECX,ESI */
    {   /* 00589257 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x58925cu);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x589257u; recomp_jump(c, 0x58925cu); return;
}
__attribute__((noinline)) void fn_0058925c(X86 *RECOMP_CTX c) {
    {   /* 0058925c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058925e PUSH 0xabe8e0 */
        uint32_t v_ = 0xabe8e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589263 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589268 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058926a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058926b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x589270u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58926bu; recomp_jump(c, 0x589270u); return;
}
__attribute__((noinline)) void fn_00589270(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00589270 MOV EBX,EAX */
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 00589272 MOV EAX,dword ptr [EBX + 0x28] */
    {   /* 00589275 ADD ESP,0x14 */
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
    {   /* 00589278 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58927au; recomp_jump(c, 0x589283u); return; }  /* 0058927a JE 0x589283 */
    c->eip = 0x58927au; recomp_jump(c, 0x58927cu); return;
}
__attribute__((noinline)) void fn_0058927c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0058927c MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0058927f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x589281u; recomp_jump(c, 0x589297u); return; }  /* 00589281 JNE 0x589297 */
    c->eip = 0x589281u; recomp_jump(c, 0x589283u); return;
}
__attribute__((noinline)) void fn_00589283(X86 *RECOMP_CTX c) {
    {   /* 00589283 PUSH 0xa278f8 */
        uint32_t v_ = 0xa278f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00589288 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58928du);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x589288u; recomp_jump(c, 0x58928du); return;
}
__attribute__((noinline)) void fn_0058928d(X86 *RECOMP_CTX c) {
    {   /* 0058928d ADD ESP,0x4 */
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
    {   /* 00589290 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00589291 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00589292 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00589293 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00589295 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00589296 RET */
}
__attribute__((noinline)) void fn_00589297(X86 *RECOMP_CTX c) {
    {   /* 00589297 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058929c MOV ECX,EDI */
    {   /* 0058929e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5892a3u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58929eu; recomp_jump(c, 0x5892a3u); return;
}
__attribute__((noinline)) void fn_005892a3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005892a3 FLD float ptr [0xa25b74] */
    {   /* 005892a9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005892ab FNSTSW AX */
    {   /* 005892ad TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5892b0u; recomp_jump(c, 0x5892cdu); return; }  /* 005892b0 JNP 0x5892cd */
    c->eip = 0x5892b0u; recomp_jump(c, 0x5892b2u); return;
}
__attribute__((noinline)) void fn_005892b2(X86 *RECOMP_CTX c) {
    {   /* 005892b2 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005892b7 MOV ECX,EDI */
    {   /* 005892b9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5892beu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5892b9u; recomp_jump(c, 0x5892beu); return;
}
__attribute__((noinline)) void fn_005892be(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005892be FLD float ptr [0xa25b78] */
    {   /* 005892c4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005892c6 FNSTSW AX */
    {   /* 005892c8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5892cbu; recomp_jump(c, 0x5892deu); return; }  /* 005892cb JP 0x5892de */
    c->eip = 0x5892cbu; recomp_jump(c, 0x5892cdu); return;
}
__attribute__((noinline)) void fn_005892cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005892cd MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005892d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005892d2 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005892d7 MOV ECX,EDI */
    {   /* 005892d9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5892deu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5892d9u; recomp_jump(c, 0x5892deu); return;
}
__attribute__((noinline)) void fn_005892de(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005892de MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005892e2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005892e3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005892e4 MOV ECX,EBX */
    {   /* 005892e6 CALL 0x588f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5892ebu);
        recomp_call(c, 0x588f70u);
    }
    c->eip = 0x5892e6u; recomp_jump(c, 0x5892ebu); return;
}
__attribute__((noinline)) void fn_005892eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x34u));  /* 005892eb MOV EAX,dword ptr [EBX + 0x34] */
    {   /* 005892ee TEST byte ptr [EAX + 0x88],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x88u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5892f5u; recomp_jump(c, 0x5892fbu); return; }  /* 005892f5 JE 0x5892fb */
    c->eip = 0x5892f5u; recomp_jump(c, 0x5892f7u); return;
}
__attribute__((noinline)) void fn_005892f7(X86 *RECOMP_CTX c) {
    {   /* 005892f7 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5892f9u; recomp_jump(c, 0x5892fdu); return;  /* 005892f9 JMP 0x5892fd */
}
__attribute__((noinline)) void fn_005892fb(X86 *RECOMP_CTX c) {
    {   /* 005892fb PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5892fbu; recomp_jump(c, 0x5892fdu); return;
}
__attribute__((noinline)) void fn_005892fd(X86 *RECOMP_CTX c) {
    {   /* 005892fd CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x589302u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5892fdu; recomp_jump(c, 0x589302u); return;
}
bool unit_005861e8(X86* c, uint32_t va) {
    switch (va) {
    case 0x5861e8: fn_005861e8(c); return true;
    case 0x5861ed: fn_005861ed(c); return true;
    case 0x5861f8: fn_005861f8(c); return true;
    case 0x586209: fn_00586209(c); return true;
    case 0x58621e: fn_0058621e(c); return true;
    case 0x58622a: fn_0058622a(c); return true;
    case 0x58623b: fn_0058623b(c); return true;
    case 0x586247: fn_00586247(c); return true;
    case 0x586258: fn_00586258(c); return true;
    case 0x586267: fn_00586267(c); return true;
    case 0x58627c: fn_0058627c(c); return true;
    case 0x586283: fn_00586283(c); return true;
    case 0x586298: fn_00586298(c); return true;
    case 0x5862aa: fn_005862aa(c); return true;
    case 0x5862b0: fn_005862b0(c); return true;
    case 0x5862b5: fn_005862b5(c); return true;
    case 0x5862bc: fn_005862bc(c); return true;
    case 0x5862e0: fn_005862e0(c); return true;
    case 0x586300: fn_00586300(c); return true;
    case 0x58630e: fn_0058630e(c); return true;
    case 0x586318: fn_00586318(c); return true;
    case 0x586322: fn_00586322(c); return true;
    case 0x58632b: fn_0058632b(c); return true;
    case 0x58633d: fn_0058633d(c); return true;
    case 0x586357: fn_00586357(c); return true;
    case 0x58636c: fn_0058636c(c); return true;
    case 0x586386: fn_00586386(c); return true;
    case 0x58638f: fn_0058638f(c); return true;
    case 0x5863a8: fn_005863a8(c); return true;
    case 0x5863b7: fn_005863b7(c); return true;
    case 0x5863b8: fn_005863b8(c); return true;
    case 0x5863c0: fn_005863c0(c); return true;
    case 0x5863d6: fn_005863d6(c); return true;
    case 0x5863e2: fn_005863e2(c); return true;
    case 0x5863e7: fn_005863e7(c); return true;
    case 0x5863f4: fn_005863f4(c); return true;
    case 0x5863fc: fn_005863fc(c); return true;
    case 0x58642b: fn_0058642b(c); return true;
    case 0x586439: fn_00586439(c); return true;
    case 0x58644d: fn_0058644d(c); return true;
    case 0x58645a: fn_0058645a(c); return true;
    case 0x58646b: fn_0058646b(c); return true;
    case 0x586476: fn_00586476(c); return true;
    case 0x586480: fn_00586480(c); return true;
    case 0x586490: fn_00586490(c); return true;
    case 0x58649d: fn_0058649d(c); return true;
    case 0x5864af: fn_005864af(c); return true;
    case 0x5864bc: fn_005864bc(c); return true;
    case 0x5864c1: fn_005864c1(c); return true;
    case 0x5864cd: fn_005864cd(c); return true;
    case 0x5864da: fn_005864da(c); return true;
    case 0x5864df: fn_005864df(c); return true;
    case 0x5864eb: fn_005864eb(c); return true;
    case 0x5864f8: fn_005864f8(c); return true;
    case 0x586500: fn_00586500(c); return true;
    case 0x586508: fn_00586508(c); return true;
    case 0x586512: fn_00586512(c); return true;
    case 0x58651a: fn_0058651a(c); return true;
    case 0x586524: fn_00586524(c); return true;
    case 0x58652c: fn_0058652c(c); return true;
    case 0x586536: fn_00586536(c); return true;
    case 0x58653e: fn_0058653e(c); return true;
    case 0x586548: fn_00586548(c); return true;
    case 0x586550: fn_00586550(c); return true;
    case 0x586558: fn_00586558(c); return true;
    case 0x586560: fn_00586560(c); return true;
    case 0x586585: fn_00586585(c); return true;
    case 0x586620: fn_00586620(c); return true;
    case 0x586630: fn_00586630(c); return true;
    case 0x586637: fn_00586637(c); return true;
    case 0x586639: fn_00586639(c); return true;
    case 0x58663b: fn_0058663b(c); return true;
    case 0x586664: fn_00586664(c); return true;
    case 0x586674: fn_00586674(c); return true;
    case 0x58667b: fn_0058667b(c); return true;
    case 0x586694: fn_00586694(c); return true;
    case 0x5866b0: fn_005866b0(c); return true;
    case 0x5866c0: fn_005866c0(c); return true;
    case 0x5866f6: fn_005866f6(c); return true;
    case 0x5866fd: fn_005866fd(c); return true;
    case 0x586707: fn_00586707(c); return true;
    case 0x58670e: fn_0058670e(c); return true;
    case 0x586714: fn_00586714(c); return true;
    case 0x586717: fn_00586717(c); return true;
    case 0x586724: fn_00586724(c); return true;
    case 0x58672a: fn_0058672a(c); return true;
    case 0x586731: fn_00586731(c); return true;
    case 0x586737: fn_00586737(c); return true;
    case 0x58673a: fn_0058673a(c); return true;
    case 0x586740: fn_00586740(c); return true;
    case 0x58674c: fn_0058674c(c); return true;
    case 0x586750: fn_00586750(c); return true;
    case 0x58675f: fn_0058675f(c); return true;
    case 0x58676e: fn_0058676e(c); return true;
    case 0x586787: fn_00586787(c); return true;
    case 0x5867a0: fn_005867a0(c); return true;
    case 0x5867a8: fn_005867a8(c); return true;
    case 0x5867af: fn_005867af(c); return true;
    case 0x5867b5: fn_005867b5(c); return true;
    case 0x5867b8: fn_005867b8(c); return true;
    case 0x5867c0: fn_005867c0(c); return true;
    case 0x5867ce: fn_005867ce(c); return true;
    case 0x5867dc: fn_005867dc(c); return true;
    case 0x5867e7: fn_005867e7(c); return true;
    case 0x5867ef: fn_005867ef(c); return true;
    case 0x5867fd: fn_005867fd(c); return true;
    case 0x586808: fn_00586808(c); return true;
    case 0x58680c: fn_0058680c(c); return true;
    case 0x586817: fn_00586817(c); return true;
    case 0x586828: fn_00586828(c); return true;
    case 0x58682a: fn_0058682a(c); return true;
    case 0x58683a: fn_0058683a(c); return true;
    case 0x586841: fn_00586841(c); return true;
    case 0x586848: fn_00586848(c); return true;
    case 0x58684d: fn_0058684d(c); return true;
    case 0x586850: fn_00586850(c); return true;
    case 0x586854: fn_00586854(c); return true;
    case 0x58685b: fn_0058685b(c); return true;
    case 0x586860: fn_00586860(c); return true;
    case 0x58686c: fn_0058686c(c); return true;
    case 0x58687c: fn_0058687c(c); return true;
    case 0x586881: fn_00586881(c); return true;
    case 0x58688f: fn_0058688f(c); return true;
    case 0x586891: fn_00586891(c); return true;
    case 0x5868a2: fn_005868a2(c); return true;
    case 0x5868b6: fn_005868b6(c); return true;
    case 0x5868bd: fn_005868bd(c); return true;
    case 0x5868c0: fn_005868c0(c); return true;
    case 0x5868dc: fn_005868dc(c); return true;
    case 0x5868e3: fn_005868e3(c); return true;
    case 0x5868eb: fn_005868eb(c); return true;
    case 0x5868f7: fn_005868f7(c); return true;
    case 0x586901: fn_00586901(c); return true;
    case 0x586912: fn_00586912(c); return true;
    case 0x58691f: fn_0058691f(c); return true;
    case 0x586929: fn_00586929(c); return true;
    case 0x586931: fn_00586931(c); return true;
    case 0x58693c: fn_0058693c(c); return true;
    case 0x586950: fn_00586950(c); return true;
    case 0x58695b: fn_0058695b(c); return true;
    case 0x58696f: fn_0058696f(c); return true;
    case 0x58697c: fn_0058697c(c); return true;
    case 0x586988: fn_00586988(c); return true;
    case 0x586997: fn_00586997(c); return true;
    case 0x5869a3: fn_005869a3(c); return true;
    case 0x5869b2: fn_005869b2(c); return true;
    case 0x5869c3: fn_005869c3(c); return true;
    case 0x586a00: fn_00586a00(c); return true;
    case 0x586a0b: fn_00586a0b(c); return true;
    case 0x586a20: fn_00586a20(c); return true;
    case 0x586a35: fn_00586a35(c); return true;
    case 0x586a39: fn_00586a39(c); return true;
    case 0x586a46: fn_00586a46(c); return true;
    case 0x586a5b: fn_00586a5b(c); return true;
    case 0x586a70: fn_00586a70(c); return true;
    case 0x586a82: fn_00586a82(c); return true;
    case 0x586a86: fn_00586a86(c); return true;
    case 0x586a93: fn_00586a93(c); return true;
    case 0x586aa8: fn_00586aa8(c); return true;
    case 0x586abd: fn_00586abd(c); return true;
    case 0x586acf: fn_00586acf(c); return true;
    case 0x586adb: fn_00586adb(c); return true;
    case 0x586ae6: fn_00586ae6(c); return true;
    case 0x586afb: fn_00586afb(c); return true;
    case 0x586b10: fn_00586b10(c); return true;
    case 0x586b22: fn_00586b22(c); return true;
    case 0x586b33: fn_00586b33(c); return true;
    case 0x586b3a: fn_00586b3a(c); return true;
    case 0x586b43: fn_00586b43(c); return true;
    case 0x586b56: fn_00586b56(c); return true;
    case 0x586b5d: fn_00586b5d(c); return true;
    case 0x586b64: fn_00586b64(c); return true;
    case 0x586b6d: fn_00586b6d(c); return true;
    case 0x586b7e: fn_00586b7e(c); return true;
    case 0x586b90: fn_00586b90(c); return true;
    case 0x586b9e: fn_00586b9e(c); return true;
    case 0x586ba2: fn_00586ba2(c); return true;
    case 0x586bad: fn_00586bad(c); return true;
    case 0x586bb5: fn_00586bb5(c); return true;
    case 0x586bc0: fn_00586bc0(c); return true;
    case 0x586c0f: fn_00586c0f(c); return true;
    case 0x586c24: fn_00586c24(c); return true;
    case 0x586c2e: fn_00586c2e(c); return true;
    case 0x586c45: fn_00586c45(c); return true;
    case 0x586c4f: fn_00586c4f(c); return true;
    case 0x586c54: fn_00586c54(c); return true;
    case 0x586c56: fn_00586c56(c); return true;
    case 0x586c6f: fn_00586c6f(c); return true;
    case 0x586c86: fn_00586c86(c); return true;
    case 0x586c97: fn_00586c97(c); return true;
    case 0x586ca6: fn_00586ca6(c); return true;
    case 0x586cad: fn_00586cad(c); return true;
    case 0x586cb7: fn_00586cb7(c); return true;
    case 0x586cbc: fn_00586cbc(c); return true;
    case 0x586cd1: fn_00586cd1(c); return true;
    case 0x586ce5: fn_00586ce5(c); return true;
    case 0x586ceb: fn_00586ceb(c); return true;
    case 0x586d08: fn_00586d08(c); return true;
    case 0x586d20: fn_00586d20(c); return true;
    case 0x586d2e: fn_00586d2e(c); return true;
    case 0x586d32: fn_00586d32(c); return true;
    case 0x586d42: fn_00586d42(c); return true;
    case 0x586d49: fn_00586d49(c); return true;
    case 0x586d56: fn_00586d56(c); return true;
    case 0x586d60: fn_00586d60(c); return true;
    case 0x586db1: fn_00586db1(c); return true;
    case 0x586dbb: fn_00586dbb(c); return true;
    case 0x586dc0: fn_00586dc0(c); return true;
    case 0x586dcc: fn_00586dcc(c); return true;
    case 0x586dd2: fn_00586dd2(c); return true;
    case 0x586dd6: fn_00586dd6(c); return true;
    case 0x586de6: fn_00586de6(c); return true;
    case 0x586df2: fn_00586df2(c); return true;
    case 0x586dfe: fn_00586dfe(c); return true;
    case 0x586e12: fn_00586e12(c); return true;
    case 0x586e1e: fn_00586e1e(c); return true;
    case 0x586e22: fn_00586e22(c); return true;
    case 0x586e35: fn_00586e35(c); return true;
    case 0x586e46: fn_00586e46(c); return true;
    case 0x586e4c: fn_00586e4c(c); return true;
    case 0x586e61: fn_00586e61(c); return true;
    case 0x586e6f: fn_00586e6f(c); return true;
    case 0x586e86: fn_00586e86(c); return true;
    case 0x586ead: fn_00586ead(c); return true;
    case 0x586eba: fn_00586eba(c); return true;
    case 0x586ec0: fn_00586ec0(c); return true;
    case 0x586ec5: fn_00586ec5(c); return true;
    case 0x586ec6: fn_00586ec6(c); return true;
    case 0x586ecd: fn_00586ecd(c); return true;
    case 0x586ed1: fn_00586ed1(c); return true;
    case 0x586ed5: fn_00586ed5(c); return true;
    case 0x586edb: fn_00586edb(c); return true;
    case 0x586ee6: fn_00586ee6(c); return true;
    case 0x586eec: fn_00586eec(c); return true;
    case 0x586ef0: fn_00586ef0(c); return true;
    case 0x586ef4: fn_00586ef4(c); return true;
    case 0x586efb: fn_00586efb(c); return true;
    case 0x586f03: fn_00586f03(c); return true;
    case 0x586f09: fn_00586f09(c); return true;
    case 0x586f0f: fn_00586f0f(c); return true;
    case 0x586f16: fn_00586f16(c); return true;
    case 0x586f1d: fn_00586f1d(c); return true;
    case 0x586f2b: fn_00586f2b(c); return true;
    case 0x586f2d: fn_00586f2d(c); return true;
    case 0x586f36: fn_00586f36(c); return true;
    case 0x586f39: fn_00586f39(c); return true;
    case 0x586f42: fn_00586f42(c); return true;
    case 0x586f5f: fn_00586f5f(c); return true;
    case 0x586f6c: fn_00586f6c(c); return true;
    case 0x586f72: fn_00586f72(c); return true;
    case 0x586f8e: fn_00586f8e(c); return true;
    case 0x586f97: fn_00586f97(c); return true;
    case 0x586fa4: fn_00586fa4(c); return true;
    case 0x586fa8: fn_00586fa8(c); return true;
    case 0x586fae: fn_00586fae(c); return true;
    case 0x586fb4: fn_00586fb4(c); return true;
    case 0x586fb6: fn_00586fb6(c); return true;
    case 0x586fba: fn_00586fba(c); return true;
    case 0x586fc3: fn_00586fc3(c); return true;
    case 0x586fcd: fn_00586fcd(c); return true;
    case 0x586fd4: fn_00586fd4(c); return true;
    case 0x586fe6: fn_00586fe6(c); return true;
    case 0x586fee: fn_00586fee(c); return true;
    case 0x586ff0: fn_00586ff0(c); return true;
    case 0x586ff2: fn_00586ff2(c); return true;
    case 0x587010: fn_00587010(c); return true;
    case 0x587019: fn_00587019(c); return true;
    case 0x587025: fn_00587025(c); return true;
    case 0x58702f: fn_0058702f(c); return true;
    case 0x58703f: fn_0058703f(c); return true;
    case 0x587046: fn_00587046(c); return true;
    case 0x587054: fn_00587054(c); return true;
    case 0x587058: fn_00587058(c); return true;
    case 0x587065: fn_00587065(c); return true;
    case 0x587069: fn_00587069(c); return true;
    case 0x58706d: fn_0058706d(c); return true;
    case 0x587075: fn_00587075(c); return true;
    case 0x587079: fn_00587079(c); return true;
    case 0x587080: fn_00587080(c); return true;
    case 0x587096: fn_00587096(c); return true;
    case 0x58709e: fn_0058709e(c); return true;
    case 0x5870a2: fn_005870a2(c); return true;
    case 0x5870a4: fn_005870a4(c); return true;
    case 0x5870c4: fn_005870c4(c); return true;
    case 0x5870c8: fn_005870c8(c); return true;
    case 0x5870d7: fn_005870d7(c); return true;
    case 0x5870db: fn_005870db(c); return true;
    case 0x5870e8: fn_005870e8(c); return true;
    case 0x5870f9: fn_005870f9(c); return true;
    case 0x5870fb: fn_005870fb(c); return true;
    case 0x587105: fn_00587105(c); return true;
    case 0x587119: fn_00587119(c); return true;
    case 0x587120: fn_00587120(c); return true;
    case 0x587131: fn_00587131(c); return true;
    case 0x587135: fn_00587135(c); return true;
    case 0x587142: fn_00587142(c); return true;
    case 0x587146: fn_00587146(c); return true;
    case 0x58714a: fn_0058714a(c); return true;
    case 0x587152: fn_00587152(c); return true;
    case 0x587156: fn_00587156(c); return true;
    case 0x58715d: fn_0058715d(c); return true;
    case 0x587173: fn_00587173(c); return true;
    case 0x58717b: fn_0058717b(c); return true;
    case 0x58717f: fn_0058717f(c); return true;
    case 0x587181: fn_00587181(c); return true;
    case 0x5871a1: fn_005871a1(c); return true;
    case 0x5871a5: fn_005871a5(c); return true;
    case 0x5871b4: fn_005871b4(c); return true;
    case 0x5871b8: fn_005871b8(c); return true;
    case 0x5871c5: fn_005871c5(c); return true;
    case 0x5871d6: fn_005871d6(c); return true;
    case 0x5871e2: fn_005871e2(c); return true;
    case 0x5871f6: fn_005871f6(c); return true;
    case 0x587210: fn_00587210(c); return true;
    case 0x58721e: fn_0058721e(c); return true;
    case 0x587222: fn_00587222(c); return true;
    case 0x58722c: fn_0058722c(c); return true;
    case 0x587230: fn_00587230(c); return true;
    case 0x587234: fn_00587234(c); return true;
    case 0x58723c: fn_0058723c(c); return true;
    case 0x587240: fn_00587240(c); return true;
    case 0x587247: fn_00587247(c); return true;
    case 0x58725d: fn_0058725d(c); return true;
    case 0x587265: fn_00587265(c); return true;
    case 0x587269: fn_00587269(c); return true;
    case 0x58726b: fn_0058726b(c); return true;
    case 0x58728b: fn_0058728b(c); return true;
    case 0x58728f: fn_0058728f(c); return true;
    case 0x58729e: fn_0058729e(c); return true;
    case 0x5872a2: fn_005872a2(c); return true;
    case 0x5872af: fn_005872af(c); return true;
    case 0x5872c0: fn_005872c0(c); return true;
    case 0x5872cc: fn_005872cc(c); return true;
    case 0x5872e0: fn_005872e0(c); return true;
    case 0x5872e7: fn_005872e7(c); return true;
    case 0x5872f8: fn_005872f8(c); return true;
    case 0x587300: fn_00587300(c); return true;
    case 0x587308: fn_00587308(c); return true;
    case 0x58730c: fn_0058730c(c); return true;
    case 0x587310: fn_00587310(c); return true;
    case 0x587318: fn_00587318(c); return true;
    case 0x58731c: fn_0058731c(c); return true;
    case 0x587323: fn_00587323(c); return true;
    case 0x587339: fn_00587339(c); return true;
    case 0x587341: fn_00587341(c); return true;
    case 0x587345: fn_00587345(c); return true;
    case 0x587347: fn_00587347(c); return true;
    case 0x58736b: fn_0058736b(c); return true;
    case 0x58736f: fn_0058736f(c); return true;
    case 0x587382: fn_00587382(c); return true;
    case 0x587386: fn_00587386(c); return true;
    case 0x587393: fn_00587393(c); return true;
    case 0x5873a4: fn_005873a4(c); return true;
    case 0x5873b0: fn_005873b0(c); return true;
    case 0x5873c2: fn_005873c2(c); return true;
    case 0x5873e0: fn_005873e0(c); return true;
    case 0x5873ea: fn_005873ea(c); return true;
    case 0x5873f0: fn_005873f0(c); return true;
    case 0x5873fa: fn_005873fa(c); return true;
    case 0x5873fe: fn_005873fe(c); return true;
    case 0x587402: fn_00587402(c); return true;
    case 0x58740a: fn_0058740a(c); return true;
    case 0x58740e: fn_0058740e(c); return true;
    case 0x587415: fn_00587415(c); return true;
    case 0x58742b: fn_0058742b(c); return true;
    case 0x587433: fn_00587433(c); return true;
    case 0x587437: fn_00587437(c); return true;
    case 0x587439: fn_00587439(c); return true;
    case 0x58745d: fn_0058745d(c); return true;
    case 0x587461: fn_00587461(c); return true;
    case 0x587470: fn_00587470(c); return true;
    case 0x587474: fn_00587474(c); return true;
    case 0x587481: fn_00587481(c); return true;
    case 0x587496: fn_00587496(c); return true;
    case 0x5874a2: fn_005874a2(c); return true;
    case 0x5874b4: fn_005874b4(c); return true;
    case 0x5874d0: fn_005874d0(c); return true;
    case 0x5874da: fn_005874da(c); return true;
    case 0x5874e0: fn_005874e0(c); return true;
    case 0x5874ea: fn_005874ea(c); return true;
    case 0x5874ee: fn_005874ee(c); return true;
    case 0x5874f2: fn_005874f2(c); return true;
    case 0x5874fa: fn_005874fa(c); return true;
    case 0x5874fe: fn_005874fe(c); return true;
    case 0x587505: fn_00587505(c); return true;
    case 0x58751b: fn_0058751b(c); return true;
    case 0x587523: fn_00587523(c); return true;
    case 0x587527: fn_00587527(c); return true;
    case 0x587529: fn_00587529(c); return true;
    case 0x587549: fn_00587549(c); return true;
    case 0x58754d: fn_0058754d(c); return true;
    case 0x58755c: fn_0058755c(c); return true;
    case 0x587560: fn_00587560(c); return true;
    case 0x58756d: fn_0058756d(c); return true;
    case 0x58757e: fn_0058757e(c); return true;
    case 0x58758a: fn_0058758a(c); return true;
    case 0x587596: fn_00587596(c); return true;
    case 0x5875a8: fn_005875a8(c); return true;
    case 0x5875c2: fn_005875c2(c); return true;
    case 0x5875cc: fn_005875cc(c); return true;
    case 0x5875d0: fn_005875d0(c); return true;
    case 0x5875da: fn_005875da(c); return true;
    case 0x5875de: fn_005875de(c); return true;
    case 0x5875e2: fn_005875e2(c); return true;
    case 0x5875ea: fn_005875ea(c); return true;
    case 0x5875ee: fn_005875ee(c); return true;
    case 0x5875f5: fn_005875f5(c); return true;
    case 0x58760b: fn_0058760b(c); return true;
    case 0x587613: fn_00587613(c); return true;
    case 0x587617: fn_00587617(c); return true;
    case 0x587619: fn_00587619(c); return true;
    case 0x587639: fn_00587639(c); return true;
    case 0x58763d: fn_0058763d(c); return true;
    case 0x58764c: fn_0058764c(c); return true;
    case 0x587650: fn_00587650(c); return true;
    case 0x58765d: fn_0058765d(c); return true;
    case 0x58766e: fn_0058766e(c); return true;
    case 0x58767a: fn_0058767a(c); return true;
    case 0x58768e: fn_0058768e(c); return true;
    case 0x587695: fn_00587695(c); return true;
    case 0x5876a6: fn_005876a6(c); return true;
    case 0x5876b0: fn_005876b0(c); return true;
    case 0x5876b8: fn_005876b8(c); return true;
    case 0x5876bc: fn_005876bc(c); return true;
    case 0x5876c0: fn_005876c0(c); return true;
    case 0x5876c8: fn_005876c8(c); return true;
    case 0x5876cc: fn_005876cc(c); return true;
    case 0x5876d3: fn_005876d3(c); return true;
    case 0x5876e9: fn_005876e9(c); return true;
    case 0x5876f1: fn_005876f1(c); return true;
    case 0x5876f5: fn_005876f5(c); return true;
    case 0x5876f7: fn_005876f7(c); return true;
    case 0x58771b: fn_0058771b(c); return true;
    case 0x58771f: fn_0058771f(c); return true;
    case 0x587732: fn_00587732(c); return true;
    case 0x587736: fn_00587736(c); return true;
    case 0x587743: fn_00587743(c); return true;
    case 0x587754: fn_00587754(c); return true;
    case 0x587760: fn_00587760(c); return true;
    case 0x587772: fn_00587772(c); return true;
    case 0x587790: fn_00587790(c); return true;
    case 0x58779a: fn_0058779a(c); return true;
    case 0x5877a0: fn_005877a0(c); return true;
    case 0x5877aa: fn_005877aa(c); return true;
    case 0x5877ae: fn_005877ae(c); return true;
    case 0x5877b2: fn_005877b2(c); return true;
    case 0x5877ba: fn_005877ba(c); return true;
    case 0x5877be: fn_005877be(c); return true;
    case 0x5877c5: fn_005877c5(c); return true;
    case 0x5877db: fn_005877db(c); return true;
    case 0x5877e3: fn_005877e3(c); return true;
    case 0x5877e7: fn_005877e7(c); return true;
    case 0x5877e9: fn_005877e9(c); return true;
    case 0x58780d: fn_0058780d(c); return true;
    case 0x587811: fn_00587811(c); return true;
    case 0x587820: fn_00587820(c); return true;
    case 0x587824: fn_00587824(c); return true;
    case 0x587831: fn_00587831(c); return true;
    case 0x587846: fn_00587846(c); return true;
    case 0x587852: fn_00587852(c); return true;
    case 0x58785e: fn_0058785e(c); return true;
    case 0x587870: fn_00587870(c); return true;
    case 0x587890: fn_00587890(c); return true;
    case 0x58789a: fn_0058789a(c); return true;
    case 0x5878a0: fn_005878a0(c); return true;
    case 0x5878aa: fn_005878aa(c); return true;
    case 0x5878ae: fn_005878ae(c); return true;
    case 0x5878b2: fn_005878b2(c); return true;
    case 0x5878ba: fn_005878ba(c); return true;
    case 0x5878be: fn_005878be(c); return true;
    case 0x5878c5: fn_005878c5(c); return true;
    case 0x5878db: fn_005878db(c); return true;
    case 0x5878e3: fn_005878e3(c); return true;
    case 0x5878e7: fn_005878e7(c); return true;
    case 0x5878e9: fn_005878e9(c); return true;
    case 0x587909: fn_00587909(c); return true;
    case 0x58790d: fn_0058790d(c); return true;
    case 0x58791c: fn_0058791c(c); return true;
    case 0x587920: fn_00587920(c); return true;
    case 0x58792d: fn_0058792d(c); return true;
    case 0x58793e: fn_0058793e(c); return true;
    case 0x58794e: fn_0058794e(c); return true;
    case 0x58798b: fn_0058798b(c); return true;
    case 0x58798f: fn_0058798f(c); return true;
    case 0x587994: fn_00587994(c); return true;
    case 0x58799b: fn_0058799b(c); return true;
    case 0x5879a4: fn_005879a4(c); return true;
    case 0x5879b6: fn_005879b6(c); return true;
    case 0x5879c0: fn_005879c0(c); return true;
    case 0x5879c9: fn_005879c9(c); return true;
    case 0x5879db: fn_005879db(c); return true;
    case 0x5879e5: fn_005879e5(c); return true;
    case 0x5879ee: fn_005879ee(c); return true;
    case 0x587a00: fn_00587a00(c); return true;
    case 0x587a0f: fn_00587a0f(c); return true;
    case 0x587a28: fn_00587a28(c); return true;
    case 0x587a31: fn_00587a31(c); return true;
    case 0x587a50: fn_00587a50(c); return true;
    case 0x587a5a: fn_00587a5a(c); return true;
    case 0x587a61: fn_00587a61(c); return true;
    case 0x587a6c: fn_00587a6c(c); return true;
    case 0x587a73: fn_00587a73(c); return true;
    case 0x587a85: fn_00587a85(c); return true;
    case 0x587a8f: fn_00587a8f(c); return true;
    case 0x587a9f: fn_00587a9f(c); return true;
    case 0x587aa9: fn_00587aa9(c); return true;
    case 0x587aae: fn_00587aae(c); return true;
    case 0x587ac2: fn_00587ac2(c); return true;
    case 0x587ac7: fn_00587ac7(c); return true;
    case 0x587afa: fn_00587afa(c); return true;
    case 0x587aff: fn_00587aff(c); return true;
    case 0x587b03: fn_00587b03(c); return true;
    case 0x587b08: fn_00587b08(c); return true;
    case 0x587b36: fn_00587b36(c); return true;
    case 0x587b38: fn_00587b38(c); return true;
    case 0x587b3c: fn_00587b3c(c); return true;
    case 0x587b41: fn_00587b41(c); return true;
    case 0x587b6f: fn_00587b6f(c); return true;
    case 0x587b72: fn_00587b72(c); return true;
    case 0x587b7b: fn_00587b7b(c); return true;
    case 0x587b96: fn_00587b96(c); return true;
    case 0x587b9a: fn_00587b9a(c); return true;
    case 0x587b9f: fn_00587b9f(c); return true;
    case 0x587bb6: fn_00587bb6(c); return true;
    case 0x587bd1: fn_00587bd1(c); return true;
    case 0x587bd5: fn_00587bd5(c); return true;
    case 0x587bda: fn_00587bda(c); return true;
    case 0x587bf1: fn_00587bf1(c); return true;
    case 0x587bf6: fn_00587bf6(c); return true;
    case 0x587bfb: fn_00587bfb(c); return true;
    case 0x587c03: fn_00587c03(c); return true;
    case 0x587c0c: fn_00587c0c(c); return true;
    case 0x587c11: fn_00587c11(c); return true;
    case 0x587c16: fn_00587c16(c); return true;
    case 0x587c1e: fn_00587c1e(c); return true;
    case 0x587c27: fn_00587c27(c); return true;
    case 0x587c30: fn_00587c30(c); return true;
    case 0x587c3a: fn_00587c3a(c); return true;
    case 0x587c3e: fn_00587c3e(c); return true;
    case 0x587c42: fn_00587c42(c); return true;
    case 0x587c4e: fn_00587c4e(c); return true;
    case 0x587c5e: fn_00587c5e(c); return true;
    case 0x587c6c: fn_00587c6c(c); return true;
    case 0x587c6e: fn_00587c6e(c); return true;
    case 0x587c7b: fn_00587c7b(c); return true;
    case 0x587c8c: fn_00587c8c(c); return true;
    case 0x587c9e: fn_00587c9e(c); return true;
    case 0x587ca0: fn_00587ca0(c); return true;
    case 0x587ca4: fn_00587ca4(c); return true;
    case 0x587cb3: fn_00587cb3(c); return true;
    case 0x587cd3: fn_00587cd3(c); return true;
    case 0x587cd5: fn_00587cd5(c); return true;
    case 0x587cde: fn_00587cde(c); return true;
    case 0x587cf0: fn_00587cf0(c); return true;
    case 0x587cf7: fn_00587cf7(c); return true;
    case 0x587cfe: fn_00587cfe(c); return true;
    case 0x587d10: fn_00587d10(c); return true;
    case 0x587d2e: fn_00587d2e(c); return true;
    case 0x587d40: fn_00587d40(c); return true;
    case 0x587d70: fn_00587d70(c); return true;
    case 0x587d8d: fn_00587d8d(c); return true;
    case 0x587d91: fn_00587d91(c); return true;
    case 0x587da1: fn_00587da1(c); return true;
    case 0x587da6: fn_00587da6(c); return true;
    case 0x587db8: fn_00587db8(c); return true;
    case 0x587dca: fn_00587dca(c); return true;
    case 0x587dea: fn_00587dea(c); return true;
    case 0x587df7: fn_00587df7(c); return true;
    case 0x587e01: fn_00587e01(c); return true;
    case 0x587e0a: fn_00587e0a(c); return true;
    case 0x587e14: fn_00587e14(c); return true;
    case 0x587e1b: fn_00587e1b(c); return true;
    case 0x587e2c: fn_00587e2c(c); return true;
    case 0x587e42: fn_00587e42(c); return true;
    case 0x587e4c: fn_00587e4c(c); return true;
    case 0x587e5f: fn_00587e5f(c); return true;
    case 0x587e66: fn_00587e66(c); return true;
    case 0x587e68: fn_00587e68(c); return true;
    case 0x587e6a: fn_00587e6a(c); return true;
    case 0x587e78: fn_00587e78(c); return true;
    case 0x587e8d: fn_00587e8d(c); return true;
    case 0x587e94: fn_00587e94(c); return true;
    case 0x587eb0: fn_00587eb0(c); return true;
    case 0x587eba: fn_00587eba(c); return true;
    case 0x587ede: fn_00587ede(c); return true;
    case 0x587ee5: fn_00587ee5(c); return true;
    case 0x587eea: fn_00587eea(c); return true;
    case 0x587ef0: fn_00587ef0(c); return true;
    case 0x587ef7: fn_00587ef7(c); return true;
    case 0x587efd: fn_00587efd(c); return true;
    case 0x587f00: fn_00587f00(c); return true;
    case 0x587f1a: fn_00587f1a(c); return true;
    case 0x587f26: fn_00587f26(c); return true;
    case 0x587f2d: fn_00587f2d(c); return true;
    case 0x587f36: fn_00587f36(c); return true;
    case 0x587f3d: fn_00587f3d(c); return true;
    case 0x587f4e: fn_00587f4e(c); return true;
    case 0x587f56: fn_00587f56(c); return true;
    case 0x587f60: fn_00587f60(c); return true;
    case 0x587f67: fn_00587f67(c); return true;
    case 0x587f80: fn_00587f80(c); return true;
    case 0x587fc0: fn_00587fc0(c); return true;
    case 0x587fc4: fn_00587fc4(c); return true;
    case 0x587fd5: fn_00587fd5(c); return true;
    case 0x587fe2: fn_00587fe2(c); return true;
    case 0x587ff4: fn_00587ff4(c); return true;
    case 0x587ffa: fn_00587ffa(c); return true;
    case 0x588022: fn_00588022(c); return true;
    case 0x588030: fn_00588030(c); return true;
    case 0x588045: fn_00588045(c); return true;
    case 0x588059: fn_00588059(c); return true;
    case 0x58806a: fn_0058806a(c); return true;
    case 0x588071: fn_00588071(c); return true;
    case 0x588089: fn_00588089(c); return true;
    case 0x588090: fn_00588090(c); return true;
    case 0x588093: fn_00588093(c); return true;
    case 0x58809a: fn_0058809a(c); return true;
    case 0x5880a6: fn_005880a6(c); return true;
    case 0x5880b1: fn_005880b1(c); return true;
    case 0x5880ba: fn_005880ba(c); return true;
    case 0x5880c1: fn_005880c1(c); return true;
    case 0x5880c8: fn_005880c8(c); return true;
    case 0x5880cf: fn_005880cf(c); return true;
    case 0x5880d9: fn_005880d9(c); return true;
    case 0x5880e9: fn_005880e9(c); return true;
    case 0x588100: fn_00588100(c); return true;
    case 0x58810f: fn_0058810f(c); return true;
    case 0x588117: fn_00588117(c); return true;
    case 0x588124: fn_00588124(c); return true;
    case 0x588126: fn_00588126(c); return true;
    case 0x58812b: fn_0058812b(c); return true;
    case 0x588130: fn_00588130(c); return true;
    case 0x588137: fn_00588137(c); return true;
    case 0x58813e: fn_0058813e(c); return true;
    case 0x588146: fn_00588146(c); return true;
    case 0x58814d: fn_0058814d(c); return true;
    case 0x588152: fn_00588152(c); return true;
    case 0x588157: fn_00588157(c); return true;
    case 0x58815e: fn_0058815e(c); return true;
    case 0x588163: fn_00588163(c); return true;
    case 0x58816f: fn_0058816f(c); return true;
    case 0x58817b: fn_0058817b(c); return true;
    case 0x588187: fn_00588187(c); return true;
    case 0x588191: fn_00588191(c); return true;
    case 0x58819e: fn_0058819e(c); return true;
    case 0x5881a1: fn_005881a1(c); return true;
    case 0x5881d0: fn_005881d0(c); return true;
    case 0x5881d7: fn_005881d7(c); return true;
    case 0x5881de: fn_005881de(c); return true;
    case 0x5881e5: fn_005881e5(c); return true;
    case 0x5881ec: fn_005881ec(c); return true;
    case 0x5881f3: fn_005881f3(c); return true;
    case 0x5881fa: fn_005881fa(c); return true;
    case 0x588201: fn_00588201(c); return true;
    case 0x588208: fn_00588208(c); return true;
    case 0x58820f: fn_0058820f(c); return true;
    case 0x588216: fn_00588216(c); return true;
    case 0x58821d: fn_0058821d(c); return true;
    case 0x588223: fn_00588223(c); return true;
    case 0x588230: fn_00588230(c); return true;
    case 0x588238: fn_00588238(c); return true;
    case 0x588250: fn_00588250(c); return true;
    case 0x588258: fn_00588258(c); return true;
    case 0x588290: fn_00588290(c); return true;
    case 0x5882a0: fn_005882a0(c); return true;
    case 0x5882b0: fn_005882b0(c); return true;
    case 0x5882bb: fn_005882bb(c); return true;
    case 0x5882c2: fn_005882c2(c); return true;
    case 0x5882ca: fn_005882ca(c); return true;
    case 0x5882d6: fn_005882d6(c); return true;
    case 0x5882e0: fn_005882e0(c); return true;
    case 0x5882f1: fn_005882f1(c); return true;
    case 0x5882fa: fn_005882fa(c); return true;
    case 0x588304: fn_00588304(c); return true;
    case 0x58830b: fn_0058830b(c); return true;
    case 0x588316: fn_00588316(c); return true;
    case 0x58831f: fn_0058831f(c); return true;
    case 0x588333: fn_00588333(c); return true;
    case 0x58833e: fn_0058833e(c); return true;
    case 0x588352: fn_00588352(c); return true;
    case 0x58835e: fn_0058835e(c); return true;
    case 0x588362: fn_00588362(c); return true;
    case 0x58836c: fn_0058836c(c); return true;
    case 0x588376: fn_00588376(c); return true;
    case 0x588382: fn_00588382(c); return true;
    case 0x588391: fn_00588391(c); return true;
    case 0x58839d: fn_0058839d(c); return true;
    case 0x5883ac: fn_005883ac(c); return true;
    case 0x5883bd: fn_005883bd(c); return true;
    case 0x5883d7: fn_005883d7(c); return true;
    case 0x5883ea: fn_005883ea(c); return true;
    case 0x5883fc: fn_005883fc(c); return true;
    case 0x58840e: fn_0058840e(c); return true;
    case 0x588423: fn_00588423(c); return true;
    case 0x588432: fn_00588432(c); return true;
    case 0x588439: fn_00588439(c); return true;
    case 0x588444: fn_00588444(c); return true;
    case 0x588457: fn_00588457(c); return true;
    case 0x588469: fn_00588469(c); return true;
    case 0x58847b: fn_0058847b(c); return true;
    case 0x588490: fn_00588490(c); return true;
    case 0x58849f: fn_0058849f(c); return true;
    case 0x5884b0: fn_005884b0(c); return true;
    case 0x5884c3: fn_005884c3(c); return true;
    case 0x5884d5: fn_005884d5(c); return true;
    case 0x5884e7: fn_005884e7(c); return true;
    case 0x5884fc: fn_005884fc(c); return true;
    case 0x58850b: fn_0058850b(c); return true;
    case 0x58851c: fn_0058851c(c); return true;
    case 0x58852f: fn_0058852f(c); return true;
    case 0x588541: fn_00588541(c); return true;
    case 0x588553: fn_00588553(c); return true;
    case 0x588568: fn_00588568(c); return true;
    case 0x588577: fn_00588577(c); return true;
    case 0x588588: fn_00588588(c); return true;
    case 0x58859b: fn_0058859b(c); return true;
    case 0x5885ad: fn_005885ad(c); return true;
    case 0x5885bf: fn_005885bf(c); return true;
    case 0x5885d4: fn_005885d4(c); return true;
    case 0x5885e3: fn_005885e3(c); return true;
    case 0x5885ec: fn_005885ec(c); return true;
    case 0x5885f3: fn_005885f3(c); return true;
    case 0x5885fa: fn_005885fa(c); return true;
    case 0x588602: fn_00588602(c); return true;
    case 0x588610: fn_00588610(c); return true;
    case 0x588619: fn_00588619(c); return true;
    case 0x588623: fn_00588623(c); return true;
    case 0x588628: fn_00588628(c); return true;
    case 0x588632: fn_00588632(c); return true;
    case 0x588637: fn_00588637(c); return true;
    case 0x588641: fn_00588641(c); return true;
    case 0x588646: fn_00588646(c); return true;
    case 0x588650: fn_00588650(c); return true;
    case 0x588655: fn_00588655(c); return true;
    case 0x58865f: fn_0058865f(c); return true;
    case 0x588664: fn_00588664(c); return true;
    case 0x58866e: fn_0058866e(c); return true;
    case 0x588673: fn_00588673(c); return true;
    case 0x58867d: fn_0058867d(c); return true;
    case 0x588682: fn_00588682(c); return true;
    case 0x58868c: fn_0058868c(c); return true;
    case 0x588691: fn_00588691(c); return true;
    case 0x58869b: fn_0058869b(c); return true;
    case 0x5886a0: fn_005886a0(c); return true;
    case 0x5886aa: fn_005886aa(c); return true;
    case 0x5886af: fn_005886af(c); return true;
    case 0x5886b6: fn_005886b6(c); return true;
    case 0x5886c0: fn_005886c0(c); return true;
    case 0x5886c9: fn_005886c9(c); return true;
    case 0x5886cf: fn_005886cf(c); return true;
    case 0x5886d4: fn_005886d4(c); return true;
    case 0x5886da: fn_005886da(c); return true;
    case 0x5886df: fn_005886df(c); return true;
    case 0x5886e5: fn_005886e5(c); return true;
    case 0x5886ea: fn_005886ea(c); return true;
    case 0x5886f0: fn_005886f0(c); return true;
    case 0x5886f5: fn_005886f5(c); return true;
    case 0x5886fb: fn_005886fb(c); return true;
    case 0x588700: fn_00588700(c); return true;
    case 0x588706: fn_00588706(c); return true;
    case 0x58870b: fn_0058870b(c); return true;
    case 0x588711: fn_00588711(c); return true;
    case 0x588716: fn_00588716(c); return true;
    case 0x58871c: fn_0058871c(c); return true;
    case 0x588721: fn_00588721(c); return true;
    case 0x588727: fn_00588727(c); return true;
    case 0x58872c: fn_0058872c(c); return true;
    case 0x588732: fn_00588732(c); return true;
    case 0x588737: fn_00588737(c); return true;
    case 0x58873d: fn_0058873d(c); return true;
    case 0x588750: fn_00588750(c); return true;
    case 0x58875d: fn_0058875d(c); return true;
    case 0x588762: fn_00588762(c); return true;
    case 0x588767: fn_00588767(c); return true;
    case 0x58876c: fn_0058876c(c); return true;
    case 0x588775: fn_00588775(c); return true;
    case 0x58877f: fn_0058877f(c); return true;
    case 0x58878d: fn_0058878d(c); return true;
    case 0x588794: fn_00588794(c); return true;
    case 0x5887a2: fn_005887a2(c); return true;
    case 0x5887b5: fn_005887b5(c); return true;
    case 0x5887cd: fn_005887cd(c); return true;
    case 0x5887e6: fn_005887e6(c); return true;
    case 0x5887ef: fn_005887ef(c); return true;
    case 0x588807: fn_00588807(c); return true;
    case 0x588815: fn_00588815(c); return true;
    case 0x588816: fn_00588816(c); return true;
    case 0x588820: fn_00588820(c); return true;
    case 0x58883d: fn_0058883d(c); return true;
    case 0x588842: fn_00588842(c); return true;
    case 0x588853: fn_00588853(c); return true;
    case 0x588858: fn_00588858(c); return true;
    case 0x588869: fn_00588869(c); return true;
    case 0x58886e: fn_0058886e(c); return true;
    case 0x58887f: fn_0058887f(c); return true;
    case 0x588884: fn_00588884(c); return true;
    case 0x588895: fn_00588895(c); return true;
    case 0x58889a: fn_0058889a(c); return true;
    case 0x5888bb: fn_005888bb(c); return true;
    case 0x5888cb: fn_005888cb(c); return true;
    case 0x5888cd: fn_005888cd(c); return true;
    case 0x5888dc: fn_005888dc(c); return true;
    case 0x5888ef: fn_005888ef(c); return true;
    case 0x588906: fn_00588906(c); return true;
    case 0x588908: fn_00588908(c); return true;
    case 0x588923: fn_00588923(c); return true;
    case 0x588933: fn_00588933(c); return true;
    case 0x588935: fn_00588935(c); return true;
    case 0x588950: fn_00588950(c); return true;
    case 0x588960: fn_00588960(c); return true;
    case 0x588962: fn_00588962(c); return true;
    case 0x58897d: fn_0058897d(c); return true;
    case 0x588996: fn_00588996(c); return true;
    case 0x58899c: fn_0058899c(c); return true;
    case 0x5889a9: fn_005889a9(c); return true;
    case 0x5889b0: fn_005889b0(c); return true;
    case 0x5889b8: fn_005889b8(c); return true;
    case 0x5889bf: fn_005889bf(c); return true;
    case 0x5889c5: fn_005889c5(c); return true;
    case 0x5889c8: fn_005889c8(c); return true;
    case 0x5889d0: fn_005889d0(c); return true;
    case 0x5889e0: fn_005889e0(c); return true;
    case 0x588a1b: fn_00588a1b(c); return true;
    case 0x588a2b: fn_00588a2b(c); return true;
    case 0x588a34: fn_00588a34(c); return true;
    case 0x588a3c: fn_00588a3c(c); return true;
    case 0x588a42: fn_00588a42(c); return true;
    case 0x588a53: fn_00588a53(c); return true;
    case 0x588a5a: fn_00588a5a(c); return true;
    case 0x588a5b: fn_00588a5b(c); return true;
    case 0x588a60: fn_00588a60(c); return true;
    case 0x588a64: fn_00588a64(c); return true;
    case 0x588a6d: fn_00588a6d(c); return true;
    case 0x588a7f: fn_00588a7f(c); return true;
    case 0x588a91: fn_00588a91(c); return true;
    case 0x588aa0: fn_00588aa0(c); return true;
    case 0x588ab2: fn_00588ab2(c); return true;
    case 0x588ac4: fn_00588ac4(c); return true;
    case 0x588ad3: fn_00588ad3(c); return true;
    case 0x588ae5: fn_00588ae5(c); return true;
    case 0x588af7: fn_00588af7(c); return true;
    case 0x588b06: fn_00588b06(c); return true;
    case 0x588b18: fn_00588b18(c); return true;
    case 0x588b2a: fn_00588b2a(c); return true;
    case 0x588b39: fn_00588b39(c); return true;
    case 0x588b4b: fn_00588b4b(c); return true;
    case 0x588b5d: fn_00588b5d(c); return true;
    case 0x588b6c: fn_00588b6c(c); return true;
    case 0x588b70: fn_00588b70(c); return true;
    case 0x588b78: fn_00588b78(c); return true;
    case 0x588b90: fn_00588b90(c); return true;
    case 0x588ba0: fn_00588ba0(c); return true;
    case 0x588bb0: fn_00588bb0(c); return true;
    case 0x588bb9: fn_00588bb9(c); return true;
    case 0x588bbc: fn_00588bbc(c); return true;
    case 0x588bc6: fn_00588bc6(c); return true;
    case 0x588bcd: fn_00588bcd(c); return true;
    case 0x588bd0: fn_00588bd0(c); return true;
    case 0x588bda: fn_00588bda(c); return true;
    case 0x588be4: fn_00588be4(c); return true;
    case 0x588bee: fn_00588bee(c); return true;
    case 0x588bf7: fn_00588bf7(c); return true;
    case 0x588c09: fn_00588c09(c); return true;
    case 0x588c15: fn_00588c15(c); return true;
    case 0x588c1d: fn_00588c1d(c); return true;
    case 0x588c30: fn_00588c30(c); return true;
    case 0x588c3e: fn_00588c3e(c); return true;
    case 0x588c48: fn_00588c48(c); return true;
    case 0x588c52: fn_00588c52(c); return true;
    case 0x588c5b: fn_00588c5b(c); return true;
    case 0x588c6d: fn_00588c6d(c); return true;
    case 0x588c84: fn_00588c84(c); return true;
    case 0x588c99: fn_00588c99(c); return true;
    case 0x588cb3: fn_00588cb3(c); return true;
    case 0x588cbc: fn_00588cbc(c); return true;
    case 0x588cd5: fn_00588cd5(c); return true;
    case 0x588ce4: fn_00588ce4(c); return true;
    case 0x588ce5: fn_00588ce5(c); return true;
    case 0x588cf0: fn_00588cf0(c); return true;
    case 0x588d00: fn_00588d00(c); return true;
    case 0x588d12: fn_00588d12(c); return true;
    case 0x588d25: fn_00588d25(c); return true;
    case 0x588d32: fn_00588d32(c); return true;
    case 0x588d37: fn_00588d37(c); return true;
    case 0x588d43: fn_00588d43(c); return true;
    case 0x588d71: fn_00588d71(c); return true;
    case 0x588d80: fn_00588d80(c); return true;
    case 0x588d95: fn_00588d95(c); return true;
    case 0x588da6: fn_00588da6(c); return true;
    case 0x588db7: fn_00588db7(c); return true;
    case 0x588dc2: fn_00588dc2(c); return true;
    case 0x588dcc: fn_00588dcc(c); return true;
    case 0x588dd4: fn_00588dd4(c); return true;
    case 0x588de1: fn_00588de1(c); return true;
    case 0x588de6: fn_00588de6(c); return true;
    case 0x588df2: fn_00588df2(c); return true;
    case 0x588df9: fn_00588df9(c); return true;
    case 0x588e00: fn_00588e00(c); return true;
    case 0x588e05: fn_00588e05(c); return true;
    case 0x588e0f: fn_00588e0f(c); return true;
    case 0x588e1e: fn_00588e1e(c); return true;
    case 0x588e2b: fn_00588e2b(c); return true;
    case 0x588e38: fn_00588e38(c); return true;
    case 0x588e45: fn_00588e45(c); return true;
    case 0x588e4a: fn_00588e4a(c); return true;
    case 0x588e50: fn_00588e50(c); return true;
    case 0x588e59: fn_00588e59(c); return true;
    case 0x588e5f: fn_00588e5f(c); return true;
    case 0x588e62: fn_00588e62(c); return true;
    case 0x588e70: fn_00588e70(c); return true;
    case 0x588e7e: fn_00588e7e(c); return true;
    case 0x588e87: fn_00588e87(c); return true;
    case 0x588e8e: fn_00588e8e(c); return true;
    case 0x588e92: fn_00588e92(c); return true;
    case 0x588ea3: fn_00588ea3(c); return true;
    case 0x588eaa: fn_00588eaa(c); return true;
    case 0x588eb1: fn_00588eb1(c); return true;
    case 0x588ebd: fn_00588ebd(c); return true;
    case 0x588ec4: fn_00588ec4(c); return true;
    case 0x588eca: fn_00588eca(c); return true;
    case 0x588ed1: fn_00588ed1(c); return true;
    case 0x588ed4: fn_00588ed4(c); return true;
    case 0x588ee0: fn_00588ee0(c); return true;
    case 0x588ee7: fn_00588ee7(c); return true;
    case 0x588eec: fn_00588eec(c); return true;
    case 0x588ef1: fn_00588ef1(c); return true;
    case 0x588f00: fn_00588f00(c); return true;
    case 0x588f08: fn_00588f08(c); return true;
    case 0x588f0f: fn_00588f0f(c); return true;
    case 0x588f15: fn_00588f15(c); return true;
    case 0x588f18: fn_00588f18(c); return true;
    case 0x588f20: fn_00588f20(c); return true;
    case 0x588f2c: fn_00588f2c(c); return true;
    case 0x588f31: fn_00588f31(c); return true;
    case 0x588f35: fn_00588f35(c); return true;
    case 0x588f3a: fn_00588f3a(c); return true;
    case 0x588f4f: fn_00588f4f(c); return true;
    case 0x588f63: fn_00588f63(c); return true;
    case 0x588f6a: fn_00588f6a(c); return true;
    case 0x588f6b: fn_00588f6b(c); return true;
    case 0x588f70: fn_00588f70(c); return true;
    case 0x588f9e: fn_00588f9e(c); return true;
    case 0x588fa5: fn_00588fa5(c); return true;
    case 0x588faa: fn_00588faa(c); return true;
    case 0x588fb4: fn_00588fb4(c); return true;
    case 0x588fd0: fn_00588fd0(c); return true;
    case 0x588fdd: fn_00588fdd(c); return true;
    case 0x588fe8: fn_00588fe8(c); return true;
    case 0x588ff5: fn_00588ff5(c); return true;
    case 0x588ffc: fn_00588ffc(c); return true;
    case 0x589001: fn_00589001(c); return true;
    case 0x58900e: fn_0058900e(c); return true;
    case 0x58901b: fn_0058901b(c); return true;
    case 0x589034: fn_00589034(c); return true;
    case 0x58904a: fn_0058904a(c); return true;
    case 0x589058: fn_00589058(c); return true;
    case 0x589062: fn_00589062(c); return true;
    case 0x589080: fn_00589080(c); return true;
    case 0x5890cb: fn_005890cb(c); return true;
    case 0x5890e7: fn_005890e7(c); return true;
    case 0x589108: fn_00589108(c); return true;
    case 0x58910e: fn_0058910e(c); return true;
    case 0x58911e: fn_0058911e(c); return true;
    case 0x589128: fn_00589128(c); return true;
    case 0x58912d: fn_0058912d(c); return true;
    case 0x58913d: fn_0058913d(c); return true;
    case 0x58914f: fn_0058914f(c); return true;
    case 0x589161: fn_00589161(c); return true;
    case 0x58916f: fn_0058916f(c); return true;
    case 0x589179: fn_00589179(c); return true;
    case 0x58917c: fn_0058917c(c); return true;
    case 0x58919a: fn_0058919a(c); return true;
    case 0x5891a0: fn_005891a0(c); return true;
    case 0x5891c0: fn_005891c0(c); return true;
    case 0x5891d0: fn_005891d0(c); return true;
    case 0x5891da: fn_005891da(c); return true;
    case 0x5891e1: fn_005891e1(c); return true;
    case 0x5891e9: fn_005891e9(c); return true;
    case 0x5891f2: fn_005891f2(c); return true;
    case 0x5891f6: fn_005891f6(c); return true;
    case 0x589201: fn_00589201(c); return true;
    case 0x58920b: fn_0058920b(c); return true;
    case 0x58921c: fn_0058921c(c); return true;
    case 0x589225: fn_00589225(c); return true;
    case 0x589231: fn_00589231(c); return true;
    case 0x58923c: fn_0058923c(c); return true;
    case 0x589251: fn_00589251(c); return true;
    case 0x58925c: fn_0058925c(c); return true;
    case 0x589270: fn_00589270(c); return true;
    case 0x58927c: fn_0058927c(c); return true;
    case 0x589283: fn_00589283(c); return true;
    case 0x58928d: fn_0058928d(c); return true;
    case 0x589297: fn_00589297(c); return true;
    case 0x5892a3: fn_005892a3(c); return true;
    case 0x5892b2: fn_005892b2(c); return true;
    case 0x5892be: fn_005892be(c); return true;
    case 0x5892cd: fn_005892cd(c); return true;
    case 0x5892de: fn_005892de(c); return true;
    case 0x5892eb: fn_005892eb(c); return true;
    case 0x5892f7: fn_005892f7(c); return true;
    case 0x5892fb: fn_005892fb(c); return true;
    case 0x5892fd: fn_005892fd(c); return true;
    default: return false;
    }
}
