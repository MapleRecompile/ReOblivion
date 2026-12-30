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
__attribute__((noinline)) void fn_0048934b(X86 *RECOMP_CTX c) {
    {   /* 0048934b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0048934d MOV dword ptr [EAX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00489350 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00489352 MOV dword ptr [EAX + 0x4],ECX */
    c->r[6] = c->r[0];  /* 00489355 MOV ESI,EAX */
    c->eip = 0x489357u; recomp_jump(c, 0x48935bu); return;  /* 00489357 JMP 0x48935b */
}
__attribute__((noinline)) void fn_00489359(X86 *RECOMP_CTX c) {
    {   /* 00489359 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x489359u; recomp_jump(c, 0x48935bu); return;
}
__attribute__((noinline)) void fn_0048935b(X86 *RECOMP_CTX c) {
    {   /* 0048935b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0048935d MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 00489361 MOV dword ptr [ESI + 0x8],EBX */
    {   /* 00489364 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489369u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x489364u; recomp_jump(c, 0x489369u); return;
}
__attribute__((noinline)) void fn_00489369(X86 *RECOMP_CTX c) {
    {   /* 00489369 ADD ESP,0x4 */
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
    {   /* 0048936c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48936eu; recomp_jump(c, 0x48938du); return; }  /* 0048936e JE 0x48938d */
    c->eip = 0x48936eu; recomp_jump(c, 0x489370u); return;
}
__attribute__((noinline)) void fn_00489370(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 00489370 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00489376 MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 0048937d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0048937e MOV ECX,EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00489380 MOV dword ptr [ESI],EAX */
    {   /* 00489382 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x489387u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x489382u; recomp_jump(c, 0x489387u); return;
}
__attribute__((noinline)) void fn_00489387(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 00489387 MOV ESI,dword ptr [ESP + 0x2c] */
    c->eip = 0x48938bu; recomp_jump(c, 0x4893a1u); return;  /* 0048938b JMP 0x4893a1 */
}
__attribute__((noinline)) void fn_0048938d(X86 *RECOMP_CTX c) {
    {   /* 0048938d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048938f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00489390 MOV ECX,EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00489392 MOV dword ptr [ESI],EAX */
    {   /* 00489394 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x489399u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x489394u; recomp_jump(c, 0x489399u); return;
}
__attribute__((noinline)) void fn_00489399(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 00489399 MOV ESI,dword ptr [ESP + 0x2c] */
    c->eip = 0x48939du; recomp_jump(c, 0x4893a1u); return;  /* 0048939d JMP 0x4893a1 */
}
__attribute__((noinline)) void fn_0048939f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0048939f FSTP ST0 */
    c->eip = 0x48939fu; recomp_jump(c, 0x4893a1u); return;
}
__attribute__((noinline)) void fn_004893a1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 004893a1 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 004893a4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4893a6u; recomp_jump(c, 0x489233u); return; }  /* 004893a6 JNE 0x489233 */
    c->eip = 0x4893a6u; recomp_jump(c, 0x4893acu); return;
}
__attribute__((noinline)) void fn_004893ac(X86 *RECOMP_CTX c) {
    c->eip = 0x4893acu; recomp_jump(c, 0x48948bu); return;  /* 004893ac JMP 0x48948b */
}
__attribute__((noinline)) void fn_004893b1(X86 *RECOMP_CTX c) {
    {   /* 004893b1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004893b2 CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x4893b7u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x4893b2u; recomp_jump(c, 0x4893b7u); return;
}
__attribute__((noinline)) void fn_004893b7(X86 *RECOMP_CTX c) {
    {   /* 004893b7 ADD ESP,0x4 */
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
    {   /* 004893ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004893bc MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 004893c0 FILD dword ptr [ESP + 0x24] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4893c4u; recomp_jump(c, 0x4893ccu); return; }  /* 004893c4 JGE 0x4893cc */
    c->eip = 0x4893c4u; recomp_jump(c, 0x4893c6u); return;
}
__attribute__((noinline)) void fn_004893c6(X86 *RECOMP_CTX c) {
    {   /* 004893c6 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4893c6u; recomp_jump(c, 0x4893ccu); return;
}
__attribute__((noinline)) void fn_004893cc(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[3] + 0xe4u)));  /* 004893cc MOVZX ECX,word ptr [EBX + 0xe4] */
    {   /* 004893d3 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 004893d7 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 004893db MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32(c->r[6]);  /* 004893df MOV EAX,dword ptr [ESI] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 004893e1 MOV dword ptr [ESP + 0x24],ECX */
    {   /* 004893e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004893e6 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 004893e8 FILD dword ptr [ESP + 0x2c] */
    c->r[1] = c->r[6];  /* 004893ec MOV ECX,ESI */
    {   /* 004893ee FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004893f4 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004893f8 CALL dword ptr [EAX + 0x12c] */
        uint32_t t_ = rd32((c->r[0] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4893feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4893f8u; recomp_jump(c, 0x4893feu); return;
}
__attribute__((noinline)) void fn_004893fe(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 004893fe MOV EDI,dword ptr [ESI] */
    {   /* 00489400 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00489401 MOV ECX,EBX */
    {   /* 00489403 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00489406 CALL 0x4ac380 */
        c->r[4] -= 4; wr32(c->r[4], 0x48940bu);
        recomp_call(c, 0x4ac380u);
    }
    c->eip = 0x489406u; recomp_jump(c, 0x48940bu); return;
}
__attribute__((noinline)) void fn_0048940b(X86 *RECOMP_CTX c) {
    {   /* 0048940b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048940c MOV ECX,ESI */
    {   /* 0048940e CALL dword ptr [EDI + 0x12c] */
        uint32_t t_ = rd32((c->r[7] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x489414u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48940eu; recomp_jump(c, 0x489414u); return;
}
__attribute__((noinline)) void fn_00489414(X86 *RECOMP_CTX c) {
    {   /* 00489414 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489415 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 00489418 FLD float ptr [ESP + 0x30] */
    {   /* 0048941c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x489421u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x48941cu; recomp_jump(c, 0x489421u); return;
}
__attribute__((noinline)) void fn_00489421(X86 *RECOMP_CTX c) {
    {   /* 00489421 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489422 CALL 0x53bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489427u);
        recomp_call(c, 0x53bbc0u);
    }
    c->eip = 0x489422u; recomp_jump(c, 0x489427u); return;
}
__attribute__((noinline)) void fn_00489427(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));  /* 00489427 FCOM float ptr [ESP + 0x24] */
    {   /* 0048942b ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0048942e FNSTSW AX */
    {   /* 00489430 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x489433u; recomp_jump(c, 0x489489u); return; }  /* 00489433 JNE 0x489489 */
    c->eip = 0x489433u; recomp_jump(c, 0x489435u); return;
}
__attribute__((noinline)) void fn_00489435(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00489435 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 00489439 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0048943d CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x48943fu; recomp_jump(c, 0x48945fu); return; }  /* 0048943f JE 0x48945f */
    c->eip = 0x48943fu; recomp_jump(c, 0x489441u); return;
}
__attribute__((noinline)) void fn_00489441(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00489441 MOV ECX,dword ptr [ESI] */
    {   /* 00489443 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x489445u; recomp_jump(c, 0x48944cu); return; }  /* 00489445 JE 0x48944c */
    c->eip = 0x489445u; recomp_jump(c, 0x489447u); return;
}
__attribute__((noinline)) void fn_00489447(X86 *RECOMP_CTX c) {
    {   /* 00489447 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x48944cu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x489447u; recomp_jump(c, 0x48944cu); return;
}
__attribute__((noinline)) void fn_0048944c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0048944c MOV ECX,dword ptr [ESI] */
    {   /* 0048944e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048944f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489454u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48944fu; recomp_jump(c, 0x489454u); return;
}
__attribute__((noinline)) void fn_00489454(X86 *RECOMP_CTX c) {
    {   /* 00489454 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 00489455 MOV dword ptr [ESI],EBP */
    {   /* 00489457 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48945cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x489457u; recomp_jump(c, 0x48945cu); return;
}
__attribute__((noinline)) void fn_0048945c(X86 *RECOMP_CTX c) {
    {   /* 0048945c ADD ESP,0x8 */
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
    c->eip = 0x48945cu; recomp_jump(c, 0x48945fu); return;
}
__attribute__((noinline)) void fn_0048945f(X86 *RECOMP_CTX c) {
    {   /* 0048945f PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489461 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489466u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x489461u; recomp_jump(c, 0x489466u); return;
}
__attribute__((noinline)) void fn_00489466(X86 *RECOMP_CTX c) {
    {   /* 00489466 ADD ESP,0x4 */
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
    {   /* 00489469 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x48946bu; recomp_jump(c, 0x48947eu); return; }  /* 0048946b JE 0x48947e */
    c->eip = 0x48946bu; recomp_jump(c, 0x48946du); return;
}
__attribute__((noinline)) void fn_0048946d(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 0048946d MOV dword ptr [EAX + 0x8],EBP */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 00489470 MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 00489472 MOV dword ptr [EAX + 0x4],EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00489475 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 00489479 MOV dword ptr [EAX + 0x8],EBX */
    c->eip = 0x48947cu; recomp_jump(c, 0x48948bu); return;  /* 0048947c JMP 0x48948b */
}
__attribute__((noinline)) void fn_0048947e(X86 *RECOMP_CTX c) {
    {   /* 0048947e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00489480 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 00489484 MOV dword ptr [EAX + 0x8],EBX */
    c->eip = 0x489487u; recomp_jump(c, 0x48948bu); return;  /* 00489487 JMP 0x48948b */
}
__attribute__((noinline)) void fn_00489489(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00489489 FSTP ST0 */
    c->eip = 0x489489u; recomp_jump(c, 0x48948bu); return;
}
__attribute__((noinline)) void fn_0048948b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0048948b MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0048948f MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 00489492 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00489494 MOV EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 00489498 MOV dword ptr [ESP + 0x34],EAX */
    if (!c->eflags_zf) { c->eip = 0x48949cu; recomp_jump(c, 0x4890dfu); return; }  /* 0048949c JNE 0x4890df */
    c->eip = 0x48949cu; recomp_jump(c, 0x4894a2u); return;
}
__attribute__((noinline)) void fn_004894a2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 004894a2 MOV ESI,dword ptr [EDI] */
    {   /* 004894a4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 004894a6 MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x4894aau; recomp_jump(c, 0x489804u); return; }  /* 004894aa JE 0x489804 */
    c->eip = 0x4894aau; recomp_jump(c, 0x4894b0u); return;
}
__attribute__((noinline)) void fn_004894b0(X86 *RECOMP_CTX c) {
    {   /* 004894b0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4894b0u; recomp_jump(c, 0x4894b2u); return;
}
__attribute__((noinline)) void fn_004894b2(X86 *RECOMP_CTX c) {
    {   /* 004894b2 CMP dword ptr [ESI + 0x4],EBX */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x4894b5u; recomp_jump(c, 0x4894bfu); return; }  /* 004894b5 JNE 0x4894bf */
    c->eip = 0x4894b5u; recomp_jump(c, 0x4894b7u); return;
}
__attribute__((noinline)) void fn_004894b7(X86 *RECOMP_CTX c) {
    {   /* 004894b7 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4894b9u; recomp_jump(c, 0x489804u); return; }  /* 004894b9 JE 0x489804 */
    c->eip = 0x4894b9u; recomp_jump(c, 0x4894bfu); return;
}
__attribute__((noinline)) void fn_004894bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004894bf MOV EAX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004894c1 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 004894c4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004894c5 PUSH 0xaafd90 */
        uint32_t v_ = 0xaafd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004894ca PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004894cf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004894d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004894d1 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4894d6u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4894d1u; recomp_jump(c, 0x4894d6u); return;
}
__attribute__((noinline)) void fn_004894d6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 004894d6 MOV EDI,dword ptr [ESI] */
    c->r[5] = c->r[0];  /* 004894d8 MOV EBP,EAX */
    {   /* 004894da ADD ESP,0x14 */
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
    {   /* 004894dd CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4894dfu; recomp_jump(c, 0x4897efu); return; }  /* 004894df JE 0x4897ef */
    c->eip = 0x4894dfu; recomp_jump(c, 0x4894e5u); return;
}
__attribute__((noinline)) void fn_004894e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004894e5 MOV EAX,dword ptr [EDI] */
    {   /* 004894e7 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4894e9u; recomp_jump(c, 0x489533u); return; }  /* 004894e9 JE 0x489533 */
    c->eip = 0x4894e9u; recomp_jump(c, 0x4894ebu); return;
}
__attribute__((noinline)) void fn_004894eb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 004894eb MOV ESI,dword ptr [EAX] */
    {   /* 004894ed CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4894efu; recomp_jump(c, 0x489533u); return; }  /* 004894ef JE 0x489533 */
    c->eip = 0x4894efu; recomp_jump(c, 0x4894f1u); return;
}
__attribute__((noinline)) void fn_004894f1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004894f1 MOV ECX,ESI */
    {   /* 004894f3 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4894f8u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x4894f3u; recomp_jump(c, 0x4894f8u); return;
}
__attribute__((noinline)) void fn_004894f8(X86 *RECOMP_CTX c) {
    {   /* 004894f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4894fau; recomp_jump(c, 0x489533u); return; }  /* 004894fa JE 0x489533 */
    c->eip = 0x4894fau; recomp_jump(c, 0x4894fcu); return;
}
__attribute__((noinline)) void fn_004894fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004894fc MOV ECX,ESI */
    {   /* 004894fe CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489503u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x4894feu; recomp_jump(c, 0x489503u); return;
}
__attribute__((noinline)) void fn_00489503(X86 *RECOMP_CTX c) {
    {   /* 00489503 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x489505u; recomp_jump(c, 0x489533u); return; }  /* 00489505 JE 0x489533 */
    c->eip = 0x489505u; recomp_jump(c, 0x489507u); return;
}
__attribute__((noinline)) void fn_00489507(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00489507 MOV EAX,dword ptr [EDI] */
    {   /* 00489509 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x48950bu; recomp_jump(c, 0x489527u); return; }  /* 0048950b JE 0x489527 */
    c->eip = 0x48950bu; recomp_jump(c, 0x48950du); return;
}
__attribute__((noinline)) void fn_0048950d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0048950d MOV ESI,dword ptr [EAX] */
    {   /* 0048950f CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x489511u; recomp_jump(c, 0x489527u); return; }  /* 00489511 JE 0x489527 */
    c->eip = 0x489511u; recomp_jump(c, 0x489513u); return;
}
__attribute__((noinline)) void fn_00489513(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00489513 MOV ECX,ESI */
    {   /* 00489515 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48951au);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x489515u; recomp_jump(c, 0x48951au); return;
}
__attribute__((noinline)) void fn_0048951a(X86 *RECOMP_CTX c) {
    {   /* 0048951a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48951cu; recomp_jump(c, 0x489527u); return; }  /* 0048951c JE 0x489527 */
    c->eip = 0x48951cu; recomp_jump(c, 0x48951eu); return;
}
__attribute__((noinline)) void fn_0048951e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0048951e MOV ECX,ESI */
    {   /* 00489520 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489525u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x489520u; recomp_jump(c, 0x489525u); return;
}
__attribute__((noinline)) void fn_00489525(X86 *RECOMP_CTX c) {
    c->eip = 0x489525u; recomp_jump(c, 0x489529u); return;  /* 00489525 JMP 0x489529 */
}
__attribute__((noinline)) void fn_00489527(X86 *RECOMP_CTX c) {
    {   /* 00489527 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x489527u; recomp_jump(c, 0x489529u); return;
}
__attribute__((noinline)) void fn_00489529(X86 *RECOMP_CTX c) {
    {   /* 00489529 CMP EAX,dword ptr [ESP + 0x2c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x2cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48952du; recomp_jump(c, 0x4897efu); return; }  /* 0048952d JNE 0x4897ef */
    c->eip = 0x48952du; recomp_jump(c, 0x489533u); return;
}
__attribute__((noinline)) void fn_00489533(X86 *RECOMP_CTX c) {
    {   /* 00489533 CMP dword ptr [EDI + 0x4],EBX */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x489536u; recomp_jump(c, 0x4897efu); return; }  /* 00489536 JE 0x4897ef */
    c->eip = 0x489536u; recomp_jump(c, 0x48953cu); return;
}
__attribute__((noinline)) void fn_0048953c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0048953c MOV ECX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 00489540 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 00489543 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x489545u; recomp_jump(c, 0x48954eu); return; }  /* 00489545 JE 0x48954e */
    c->eip = 0x489545u; recomp_jump(c, 0x489547u); return;
}
__attribute__((noinline)) void fn_00489547(X86 *RECOMP_CTX c) {
    {   /* 00489547 CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48954cu);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x489547u; recomp_jump(c, 0x48954cu); return;
}
__attribute__((noinline)) void fn_0048954c(X86 *RECOMP_CTX c) {
    c->eip = 0x48954cu; recomp_jump(c, 0x489550u); return;  /* 0048954c JMP 0x489550 */
}
__attribute__((noinline)) void fn_0048954e(X86 *RECOMP_CTX c) {
    {   /* 0048954e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48954eu; recomp_jump(c, 0x489550u); return;
}
__attribute__((noinline)) void fn_00489550(X86 *RECOMP_CTX c) {
    {   /* 00489550 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00489551 MOV ECX,EAX */
    {   /* 00489553 CALL 0x463770 */
        c->r[4] -= 4; wr32(c->r[4], 0x489558u);
        recomp_call(c, 0x463770u);
    }
    c->eip = 0x489553u; recomp_jump(c, 0x489558u); return;
}
__attribute__((noinline)) void fn_00489558(X86 *RECOMP_CTX c) {
    {   /* 00489558 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48955au; recomp_jump(c, 0x4897efu); return; }  /* 0048955a JNE 0x4897ef */
    c->eip = 0x48955au; recomp_jump(c, 0x489560u); return;
}
__attribute__((noinline)) void fn_00489560(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00489560 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 00489564 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x489567u; recomp_jump(c, 0x4897efu); return; }  /* 00489567 JE 0x4897ef */
    c->eip = 0x489567u; recomp_jump(c, 0x48956du); return;
}
__attribute__((noinline)) void fn_0048956d(X86 *RECOMP_CTX c) {
    {   /* 0048956d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048956e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x64u);  /* 0048956f LEA ECX,dword ptr [EBP + 0x64] */
    {   /* 00489572 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489577u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x489572u; recomp_jump(c, 0x489577u); return;
}
__attribute__((noinline)) void fn_00489577(X86 *RECOMP_CTX c) {
    {   /* 00489577 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x489579u; recomp_jump(c, 0x4897efu); return; }  /* 00489579 JE 0x4897ef */
    c->eip = 0x489579u; recomp_jump(c, 0x48957fu); return;
}
__attribute__((noinline)) void fn_0048957f(X86 *RECOMP_CTX c) {
    {   /* 0048957f CMP dword ptr [EDI + 0x4],EBX */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x489582u; recomp_jump(c, 0x4897efu); return; }  /* 00489582 JL 0x4897ef */
    c->eip = 0x489582u; recomp_jump(c, 0x489588u); return;
}
__attribute__((noinline)) void fn_00489588(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00489588 MOV EAX,dword ptr [EDI] */
    {   /* 0048958a CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x48958cu; recomp_jump(c, 0x489715u); return; }  /* 0048958c JE 0x489715 */
    c->eip = 0x48958cu; recomp_jump(c, 0x489592u); return;
}
__attribute__((noinline)) void fn_00489592(X86 *RECOMP_CTX c) {
    {   /* 00489592 CMP dword ptr [EAX],EBX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x489594u; recomp_jump(c, 0x489715u); return; }  /* 00489594 JE 0x489715 */
    c->eip = 0x489594u; recomp_jump(c, 0x48959au); return;
}
__attribute__((noinline)) void fn_0048959a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0048959a MOV EBX,EAX */
    c->r[4] = c->r[4];  /* 0048959c LEA ESP,dword ptr [ESP] */
    c->eip = 0x48959cu; recomp_jump(c, 0x4895a0u); return;
}
__attribute__((noinline)) void fn_004895a0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 004895a0 MOV EDI,dword ptr [EBX] */
    {   /* 004895a2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4895a4u; recomp_jump(c, 0x4897efu); return; }  /* 004895a4 JE 0x4897ef */
    c->eip = 0x4895a4u; recomp_jump(c, 0x4895aau); return;
}
__attribute__((noinline)) void fn_004895aa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004895aa MOV ECX,EDI */
    {   /* 004895ac CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4895b1u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x4895acu; recomp_jump(c, 0x4895b1u); return;
}
__attribute__((noinline)) void fn_004895b1(X86 *RECOMP_CTX c) {
    {   /* 004895b1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4895b3u; recomp_jump(c, 0x4895cau); return; }  /* 004895b3 JE 0x4895ca */
    c->eip = 0x4895b3u; recomp_jump(c, 0x4895b5u); return;
}
__attribute__((noinline)) void fn_004895b5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004895b5 MOV ECX,EDI */
    {   /* 004895b7 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4895bcu);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x4895b7u; recomp_jump(c, 0x4895bcu); return;
}
__attribute__((noinline)) void fn_004895bc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 004895bc MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 004895c0 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x4895c2u; recomp_jump(c, 0x489705u); return; }  /* 004895c2 JNE 0x489705 */
    c->eip = 0x4895c2u; recomp_jump(c, 0x4895c8u); return;
}
__attribute__((noinline)) void fn_004895c8(X86 *RECOMP_CTX c) {
    c->eip = 0x4895c8u; recomp_jump(c, 0x4895ceu); return;  /* 004895c8 JMP 0x4895ce */
}
__attribute__((noinline)) void fn_004895ca(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 004895ca MOV ESI,dword ptr [ESP + 0x2c] */
    c->eip = 0x4895cau; recomp_jump(c, 0x4895ceu); return;
}
__attribute__((noinline)) void fn_004895ce(X86 *RECOMP_CTX c) {
    {   /* 004895ce PUSH 0x2b */
        uint32_t v_ = 0x2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004895d0 MOV ECX,EDI */
    {   /* 004895d2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4895d7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x4895d2u; recomp_jump(c, 0x4895d7u); return;
}
__attribute__((noinline)) void fn_004895d7(X86 *RECOMP_CTX c) {
    {   /* 004895d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4895d9u; recomp_jump(c, 0x4895e4u); return; }  /* 004895d9 JE 0x4895e4 */
    c->eip = 0x4895d9u; recomp_jump(c, 0x4895dbu); return;
}
__attribute__((noinline)) void fn_004895db(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004895db MOV ECX,EDI */
    {   /* 004895dd CALL 0x41d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x4895e2u);
        recomp_call(c, 0x41d310u);
    }
    c->eip = 0x4895ddu; recomp_jump(c, 0x4895e2u); return;
}
__attribute__((noinline)) void fn_004895e2(X86 *RECOMP_CTX c) {
    c->eip = 0x4895e2u; recomp_jump(c, 0x4895ffu); return;  /* 004895e2 JMP 0x4895ff */
}
__attribute__((noinline)) void fn_004895e4(X86 *RECOMP_CTX c) {
    {   /* 004895e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004895e5 CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x4895eau);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x4895e5u; recomp_jump(c, 0x4895eau); return;
}
__attribute__((noinline)) void fn_004895ea(X86 *RECOMP_CTX c) {
    {   /* 004895ea ADD ESP,0x4 */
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
    {   /* 004895ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004895ef MOV dword ptr [ESP + 0x34],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 004895f3 FILD dword ptr [ESP + 0x34] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4895f7u; recomp_jump(c, 0x4895ffu); return; }  /* 004895f7 JGE 0x4895ff */
    c->eip = 0x4895f7u; recomp_jump(c, 0x4895f9u); return;
}
__attribute__((noinline)) void fn_004895f9(X86 *RECOMP_CTX c) {
    {   /* 004895f9 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4895f9u; recomp_jump(c, 0x4895ffu); return;
}
__attribute__((noinline)) void fn_004895ff(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 004895ff FST float ptr [ESP + 0x34] */
    {   /* 00489603 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00489609 FNSTSW AX */
    {   /* 0048960b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48960eu; recomp_jump(c, 0x489705u); return; }  /* 0048960e JNE 0x489705 */
    c->eip = 0x48960eu; recomp_jump(c, 0x489614u); return;
}
__attribute__((noinline)) void fn_00489614(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[5] + 0xe4u)));  /* 00489614 MOVZX EDX,word ptr [EBP + 0xe4] */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0048961b MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0048961f MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32(c->r[6]);  /* 00489623 MOV EDX,dword ptr [ESI] */
    {   /* 00489625 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 00489626 FILD dword ptr [ESP + 0x28] */
    {   /* 0048962a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048962c MOV ECX,ESI */
    {   /* 0048962e FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00489634 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00489638 CALL dword ptr [EDX + 0x12c] */
        uint32_t t_ = rd32((c->r[2] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x48963eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x489638u; recomp_jump(c, 0x48963eu); return;
}
__attribute__((noinline)) void fn_0048963e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0048963e MOV ESI,dword ptr [ESI] */
    {   /* 00489640 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00489641 MOV ECX,EBP */
    {   /* 00489643 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00489646 CALL 0x4ac380 */
        c->r[4] -= 4; wr32(c->r[4], 0x48964bu);
        recomp_call(c, 0x4ac380u);
    }
    c->eip = 0x489646u; recomp_jump(c, 0x48964bu); return;
}
__attribute__((noinline)) void fn_0048964b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0048964b MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0048964f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489650 CALL dword ptr [ESI + 0x12c] */
        uint32_t t_ = rd32((c->r[6] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x489656u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x489650u; recomp_jump(c, 0x489656u); return;
}
__attribute__((noinline)) void fn_00489656(X86 *RECOMP_CTX c) {
    {   /* 00489656 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489657 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0048965a FLD float ptr [ESP + 0x30] */
    {   /* 0048965e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x489663u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x48965eu; recomp_jump(c, 0x489663u); return;
}
__attribute__((noinline)) void fn_00489663(X86 *RECOMP_CTX c) {
    {   /* 00489663 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489664 CALL 0x53bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x489669u);
        recomp_call(c, 0x53bbc0u);
    }
    c->eip = 0x489664u; recomp_jump(c, 0x489669u); return;
}
__attribute__((noinline)) void fn_00489669(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));  /* 00489669 FCOM float ptr [ESP + 0x24] */
    {   /* 0048966d ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00489670 FNSTSW AX */
    {   /* 00489672 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x489675u; recomp_jump(c, 0x489703u); return; }  /* 00489675 JNE 0x489703 */
    c->eip = 0x489675u; recomp_jump(c, 0x48967bu); return;
}
__attribute__((noinline)) void fn_0048967b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0048967b MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0048967f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00489683 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x489685u; recomp_jump(c, 0x4896a9u); return; }  /* 00489685 JE 0x4896a9 */
    c->eip = 0x489685u; recomp_jump(c, 0x489687u); return;
}
__attribute__((noinline)) void fn_00489687(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00489687 MOV ECX,dword ptr [ESI] */
    {   /* 00489689 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48968bu; recomp_jump(c, 0x489692u); return; }  /* 0048968b JE 0x489692 */
    c->eip = 0x48968bu; recomp_jump(c, 0x48968du); return;
}
__attribute__((noinline)) void fn_0048968d(X86 *RECOMP_CTX c) {
    {   /* 0048968d CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x489692u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x48968du; recomp_jump(c, 0x489692u); return;
}
__attribute__((noinline)) void fn_00489692(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00489692 MOV EAX,dword ptr [ESI] */
    {   /* 00489694 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489695 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48969au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x489695u; recomp_jump(c, 0x48969au); return;
}
__attribute__((noinline)) void fn_0048969a(X86 *RECOMP_CTX c) {
    {   /* 0048969a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0048969b MOV dword ptr [ESI],0x0 */
    {   /* 004896a1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4896a6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4896a1u; recomp_jump(c, 0x4896a6u); return;
}
__attribute__((noinline)) void fn_004896a6(X86 *RECOMP_CTX c) {
    {   /* 004896a6 ADD ESP,0x8 */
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
    c->eip = 0x4896a6u; recomp_jump(c, 0x4896a9u); return;
}
__attribute__((noinline)) void fn_004896a9(X86 *RECOMP_CTX c) {
    {   /* 004896a9 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004896ab CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4896b0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4896abu; recomp_jump(c, 0x4896b0u); return;
}
__attribute__((noinline)) void fn_004896b0(X86 *RECOMP_CTX c) {
    {   /* 004896b0 ADD ESP,0x4 */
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
    {   /* 004896b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4896b5u; recomp_jump(c, 0x4896c5u); return; }  /* 004896b5 JE 0x4896c5 */
    c->eip = 0x4896b5u; recomp_jump(c, 0x4896b7u); return;
}
__attribute__((noinline)) void fn_004896b7(X86 *RECOMP_CTX c) {
    {   /* 004896b7 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 004896b9 MOV dword ptr [EAX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 004896bc MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 004896be MOV dword ptr [EAX + 0x4],ECX */
    c->r[6] = c->r[0];  /* 004896c1 MOV ESI,EAX */
    c->eip = 0x4896c3u; recomp_jump(c, 0x4896c7u); return;  /* 004896c3 JMP 0x4896c7 */
}
__attribute__((noinline)) void fn_004896c5(X86 *RECOMP_CTX c) {
    {   /* 004896c5 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4896c5u; recomp_jump(c, 0x4896c7u); return;
}
__attribute__((noinline)) void fn_004896c7(X86 *RECOMP_CTX c) {
    {   /* 004896c7 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 004896c9 MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 004896cd MOV dword ptr [ESI + 0x8],EBP */
    {   /* 004896d0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4896d5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4896d0u; recomp_jump(c, 0x4896d5u); return;
}
__attribute__((noinline)) void fn_004896d5(X86 *RECOMP_CTX c) {
    {   /* 004896d5 ADD ESP,0x4 */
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
    {   /* 004896d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4896dau; recomp_jump(c, 0x4896f5u); return; }  /* 004896da JE 0x4896f5 */
    c->eip = 0x4896dau; recomp_jump(c, 0x4896dcu); return;
}
__attribute__((noinline)) void fn_004896dc(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 004896dc MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004896e2 MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 004896e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004896ea MOV ECX,EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 004896ec MOV dword ptr [ESI],EAX */
    {   /* 004896ee CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4896f3u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x4896eeu; recomp_jump(c, 0x4896f3u); return;
}
__attribute__((noinline)) void fn_004896f3(X86 *RECOMP_CTX c) {
    c->eip = 0x4896f3u; recomp_jump(c, 0x489705u); return;  /* 004896f3 JMP 0x489705 */
}
__attribute__((noinline)) void fn_004896f5(X86 *RECOMP_CTX c) {
    {   /* 004896f5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004896f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004896f8 MOV ECX,EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 004896fa MOV dword ptr [ESI],EAX */
    {   /* 004896fc CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x489701u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x4896fcu; recomp_jump(c, 0x489701u); return;
}
__attribute__((noinline)) void fn_00489701(X86 *RECOMP_CTX c) {
    c->eip = 0x489701u; recomp_jump(c, 0x489705u); return;  /* 00489701 JMP 0x489705 */
}
__attribute__((noinline)) void fn_00489703(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00489703 FSTP ST0 */
    c->eip = 0x489703u; recomp_jump(c, 0x489705u); return;
}
__attribute__((noinline)) void fn_00489705(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00489705 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 00489708 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48970au; recomp_jump(c, 0x4895a0u); return; }  /* 0048970a JNE 0x4895a0 */
    c->eip = 0x48970au; recomp_jump(c, 0x489710u); return;
}
__attribute__((noinline)) void fn_00489710(X86 *RECOMP_CTX c) {
    c->eip = 0x489710u; recomp_jump(c, 0x4897efu); return;  /* 00489710 JMP 0x4897ef */
}
__attribute__((noinline)) void fn_00489715(X86 *RECOMP_CTX c) {
    {   /* 00489715 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489716 CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x48971bu);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x489716u; recomp_jump(c, 0x48971bu); return;
}
__attribute__((noinline)) void fn_0048971b(X86 *RECOMP_CTX c) {
    {   /* 0048971b ADD ESP,0x4 */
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
    {   /* 0048971e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 00489720 MOV dword ptr [ESP + 0x34],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 00489724 FILD dword ptr [ESP + 0x34] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x489728u; recomp_jump(c, 0x489730u); return; }  /* 00489728 JGE 0x489730 */
    c->eip = 0x489728u; recomp_jump(c, 0x48972au); return;
}
__attribute__((noinline)) void fn_0048972a(X86 *RECOMP_CTX c) {
    {   /* 0048972a FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x48972au; recomp_jump(c, 0x489730u); return;
}
__attribute__((noinline)) void fn_00489730(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[5] + 0xe4u)));  /* 00489730 MOVZX ECX,word ptr [EBP + 0xe4] */
    {   /* 00489737 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0048973b MOV EDX,dword ptr [ESP + 0x24] */
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0048973f MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32(c->r[6]);  /* 00489743 MOV EAX,dword ptr [ESI] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 00489745 MOV dword ptr [ESP + 0x34],ECX */
    {   /* 00489749 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048974a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x3cu)));  /* 0048974c FILD dword ptr [ESP + 0x3c] */
    c->r[1] = c->r[6];  /* 00489750 MOV ECX,ESI */
    {   /* 00489752 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00489758 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0048975c CALL dword ptr [EAX + 0x12c] */
        uint32_t t_ = rd32((c->r[0] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x489762u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48975cu; recomp_jump(c, 0x489762u); return;
}
__attribute__((noinline)) void fn_00489762(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 00489762 MOV EDI,dword ptr [ESI] */
    {   /* 00489764 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00489765 MOV ECX,EBP */
    {   /* 00489767 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0048976a CALL 0x4ac380 */
        c->r[4] -= 4; wr32(c->r[4], 0x48976fu);
        recomp_call(c, 0x4ac380u);
    }
    c->eip = 0x48976au; recomp_jump(c, 0x48976fu); return;
}
__attribute__((noinline)) void fn_0048976f(X86 *RECOMP_CTX c) {
    {   /* 0048976f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00489770 MOV ECX,ESI */
    {   /* 00489772 CALL dword ptr [EDI + 0x12c] */
        uint32_t t_ = rd32((c->r[7] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x489778u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x489772u; recomp_jump(c, 0x489778u); return;
}
__attribute__((noinline)) void fn_00489778(X86 *RECOMP_CTX c) {
    {   /* 00489778 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489779 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0048977c FLD float ptr [ESP + 0x40] */
    {   /* 00489780 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x489785u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x489780u; recomp_jump(c, 0x489785u); return;
}
__attribute__((noinline)) void fn_00489785(X86 *RECOMP_CTX c) {
    {   /* 00489785 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489786 CALL 0x53bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48978bu);
        recomp_call(c, 0x53bbc0u);
    }
    c->eip = 0x489786u; recomp_jump(c, 0x48978bu); return;
}
__attribute__((noinline)) void fn_0048978b(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));  /* 0048978b FCOM float ptr [ESP + 0x24] */
    {   /* 0048978f ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00489792 FNSTSW AX */
    {   /* 00489794 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x489797u; recomp_jump(c, 0x4897edu); return; }  /* 00489797 JNE 0x4897ed */
    c->eip = 0x489797u; recomp_jump(c, 0x489799u); return;
}
__attribute__((noinline)) void fn_00489799(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00489799 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0048979d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004897a1 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4897a3u; recomp_jump(c, 0x4897c3u); return; }  /* 004897a3 JE 0x4897c3 */
    c->eip = 0x4897a3u; recomp_jump(c, 0x4897a5u); return;
}
__attribute__((noinline)) void fn_004897a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004897a5 MOV ECX,dword ptr [ESI] */
    {   /* 004897a7 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4897a9u; recomp_jump(c, 0x4897b0u); return; }  /* 004897a9 JE 0x4897b0 */
    c->eip = 0x4897a9u; recomp_jump(c, 0x4897abu); return;
}
__attribute__((noinline)) void fn_004897ab(X86 *RECOMP_CTX c) {
    {   /* 004897ab CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4897b0u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4897abu; recomp_jump(c, 0x4897b0u); return;
}
__attribute__((noinline)) void fn_004897b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004897b0 MOV ECX,dword ptr [ESI] */
    {   /* 004897b2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004897b3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4897b8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4897b3u; recomp_jump(c, 0x4897b8u); return;
}
__attribute__((noinline)) void fn_004897b8(X86 *RECOMP_CTX c) {
    {   /* 004897b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 004897b9 MOV dword ptr [ESI],EBX */
    {   /* 004897bb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4897c0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4897bbu; recomp_jump(c, 0x4897c0u); return;
}
__attribute__((noinline)) void fn_004897c0(X86 *RECOMP_CTX c) {
    {   /* 004897c0 ADD ESP,0x8 */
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
    c->eip = 0x4897c0u; recomp_jump(c, 0x4897c3u); return;
}
__attribute__((noinline)) void fn_004897c3(X86 *RECOMP_CTX c) {
    {   /* 004897c3 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004897c5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4897cau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4897c5u; recomp_jump(c, 0x4897cau); return;
}
__attribute__((noinline)) void fn_004897ca(X86 *RECOMP_CTX c) {
    {   /* 004897ca ADD ESP,0x4 */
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
    {   /* 004897cd CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4897cfu; recomp_jump(c, 0x4897e2u); return; }  /* 004897cf JE 0x4897e2 */
    c->eip = 0x4897cfu; recomp_jump(c, 0x4897d1u); return;
}
__attribute__((noinline)) void fn_004897d1(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 004897d1 MOV dword ptr [EAX + 0x8],EBX */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 004897d4 MOV dword ptr [EAX],EBX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 004897d6 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004897d9 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 004897dd MOV dword ptr [EAX + 0x8],EBP */
    c->eip = 0x4897e0u; recomp_jump(c, 0x4897efu); return;  /* 004897e0 JMP 0x4897ef */
}
__attribute__((noinline)) void fn_004897e2(X86 *RECOMP_CTX c) {
    {   /* 004897e2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004897e4 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 004897e8 MOV dword ptr [EAX + 0x8],EBP */
    c->eip = 0x4897ebu; recomp_jump(c, 0x4897efu); return;  /* 004897eb JMP 0x4897ef */
}
__attribute__((noinline)) void fn_004897ed(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004897ed FSTP ST0 */
    c->eip = 0x4897edu; recomp_jump(c, 0x4897efu); return;
}
__attribute__((noinline)) void fn_004897ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004897ef MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 004897f3 MOV ESI,dword ptr [EDX + 0x4] */
    {   /* 004897f6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004897f8 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 004897fa MOV dword ptr [ESP + 0x1c],ESI */
    if (!c->eflags_zf) { c->eip = 0x4897feu; recomp_jump(c, 0x4894b2u); return; }  /* 004897fe JNE 0x4894b2 */
    c->eip = 0x4897feu; recomp_jump(c, 0x489804u); return;
}
__attribute__((noinline)) void fn_00489804(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00489804 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00489808 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00489809 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048980a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048980b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048980c ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0048980f RET 0xc */
}
__attribute__((noinline)) void fn_00489820(X86 *RECOMP_CTX c) {
    {   /* 00489820 SUB ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 00489823 MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 00489827 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489828 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489829 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048982b CMP AL,BL */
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
    c->r[5] = c->r[1];  /* 0048982d MOV EBP,ECX */
    {   /* 0048982f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 00489830 MOV dword ptr [ESP + 0x18],EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xff7fffffu));  /* 00489834 MOV dword ptr [ESP + 0x10],0xff7fffff */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0048983c MOV dword ptr [ESP + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x489840u; recomp_jump(c, 0x489889u); return; }  /* 00489840 JE 0x489889 */
    c->eip = 0x489840u; recomp_jump(c, 0x489842u); return;
}
__attribute__((noinline)) void fn_00489842(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00489842 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 00489846 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489847 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00489848 CALL 0x481770 */
        c->r[4] -= 4; wr32(c->r[4], 0x48984du);
        recomp_call(c, 0x481770u);
    }
    c->eip = 0x489848u; recomp_jump(c, 0x48984du); return;
}
__attribute__((noinline)) void fn_0048984d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0048984d MOV ESI,EAX */
    {   /* 0048984f CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x489851u; recomp_jump(c, 0x489889u); return; }  /* 00489851 JE 0x489889 */
    c->eip = 0x489851u; recomp_jump(c, 0x489853u); return;
}
__attribute__((noinline)) void fn_00489853(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00489853 MOV ECX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[1]);  /* 00489855 MOV ECX,dword ptr [ECX] */
    {   /* 00489857 CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48985cu);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x489857u; recomp_jump(c, 0x48985cu); return;
}
bool unit_0048934b(X86* c, uint32_t va) {
    switch (va) {
    case 0x48934b: fn_0048934b(c); return true;
    case 0x489359: fn_00489359(c); return true;
    case 0x48935b: fn_0048935b(c); return true;
    case 0x489369: fn_00489369(c); return true;
    case 0x489370: fn_00489370(c); return true;
    case 0x489387: fn_00489387(c); return true;
    case 0x48938d: fn_0048938d(c); return true;
    case 0x489399: fn_00489399(c); return true;
    case 0x48939f: fn_0048939f(c); return true;
    case 0x4893a1: fn_004893a1(c); return true;
    case 0x4893ac: fn_004893ac(c); return true;
    case 0x4893b1: fn_004893b1(c); return true;
    case 0x4893b7: fn_004893b7(c); return true;
    case 0x4893c6: fn_004893c6(c); return true;
    case 0x4893cc: fn_004893cc(c); return true;
    case 0x4893fe: fn_004893fe(c); return true;
    case 0x48940b: fn_0048940b(c); return true;
    case 0x489414: fn_00489414(c); return true;
    case 0x489421: fn_00489421(c); return true;
    case 0x489427: fn_00489427(c); return true;
    case 0x489435: fn_00489435(c); return true;
    case 0x489441: fn_00489441(c); return true;
    case 0x489447: fn_00489447(c); return true;
    case 0x48944c: fn_0048944c(c); return true;
    case 0x489454: fn_00489454(c); return true;
    case 0x48945c: fn_0048945c(c); return true;
    case 0x48945f: fn_0048945f(c); return true;
    case 0x489466: fn_00489466(c); return true;
    case 0x48946d: fn_0048946d(c); return true;
    case 0x48947e: fn_0048947e(c); return true;
    case 0x489489: fn_00489489(c); return true;
    case 0x48948b: fn_0048948b(c); return true;
    case 0x4894a2: fn_004894a2(c); return true;
    case 0x4894b0: fn_004894b0(c); return true;
    case 0x4894b2: fn_004894b2(c); return true;
    case 0x4894b7: fn_004894b7(c); return true;
    case 0x4894bf: fn_004894bf(c); return true;
    case 0x4894d6: fn_004894d6(c); return true;
    case 0x4894e5: fn_004894e5(c); return true;
    case 0x4894eb: fn_004894eb(c); return true;
    case 0x4894f1: fn_004894f1(c); return true;
    case 0x4894f8: fn_004894f8(c); return true;
    case 0x4894fc: fn_004894fc(c); return true;
    case 0x489503: fn_00489503(c); return true;
    case 0x489507: fn_00489507(c); return true;
    case 0x48950d: fn_0048950d(c); return true;
    case 0x489513: fn_00489513(c); return true;
    case 0x48951a: fn_0048951a(c); return true;
    case 0x48951e: fn_0048951e(c); return true;
    case 0x489525: fn_00489525(c); return true;
    case 0x489527: fn_00489527(c); return true;
    case 0x489529: fn_00489529(c); return true;
    case 0x489533: fn_00489533(c); return true;
    case 0x48953c: fn_0048953c(c); return true;
    case 0x489547: fn_00489547(c); return true;
    case 0x48954c: fn_0048954c(c); return true;
    case 0x48954e: fn_0048954e(c); return true;
    case 0x489550: fn_00489550(c); return true;
    case 0x489558: fn_00489558(c); return true;
    case 0x489560: fn_00489560(c); return true;
    case 0x48956d: fn_0048956d(c); return true;
    case 0x489577: fn_00489577(c); return true;
    case 0x48957f: fn_0048957f(c); return true;
    case 0x489588: fn_00489588(c); return true;
    case 0x489592: fn_00489592(c); return true;
    case 0x48959a: fn_0048959a(c); return true;
    case 0x4895a0: fn_004895a0(c); return true;
    case 0x4895aa: fn_004895aa(c); return true;
    case 0x4895b1: fn_004895b1(c); return true;
    case 0x4895b5: fn_004895b5(c); return true;
    case 0x4895bc: fn_004895bc(c); return true;
    case 0x4895c8: fn_004895c8(c); return true;
    case 0x4895ca: fn_004895ca(c); return true;
    case 0x4895ce: fn_004895ce(c); return true;
    case 0x4895d7: fn_004895d7(c); return true;
    case 0x4895db: fn_004895db(c); return true;
    case 0x4895e2: fn_004895e2(c); return true;
    case 0x4895e4: fn_004895e4(c); return true;
    case 0x4895ea: fn_004895ea(c); return true;
    case 0x4895f9: fn_004895f9(c); return true;
    case 0x4895ff: fn_004895ff(c); return true;
    case 0x489614: fn_00489614(c); return true;
    case 0x48963e: fn_0048963e(c); return true;
    case 0x48964b: fn_0048964b(c); return true;
    case 0x489656: fn_00489656(c); return true;
    case 0x489663: fn_00489663(c); return true;
    case 0x489669: fn_00489669(c); return true;
    case 0x48967b: fn_0048967b(c); return true;
    case 0x489687: fn_00489687(c); return true;
    case 0x48968d: fn_0048968d(c); return true;
    case 0x489692: fn_00489692(c); return true;
    case 0x48969a: fn_0048969a(c); return true;
    case 0x4896a6: fn_004896a6(c); return true;
    case 0x4896a9: fn_004896a9(c); return true;
    case 0x4896b0: fn_004896b0(c); return true;
    case 0x4896b7: fn_004896b7(c); return true;
    case 0x4896c5: fn_004896c5(c); return true;
    case 0x4896c7: fn_004896c7(c); return true;
    case 0x4896d5: fn_004896d5(c); return true;
    case 0x4896dc: fn_004896dc(c); return true;
    case 0x4896f3: fn_004896f3(c); return true;
    case 0x4896f5: fn_004896f5(c); return true;
    case 0x489701: fn_00489701(c); return true;
    case 0x489703: fn_00489703(c); return true;
    case 0x489705: fn_00489705(c); return true;
    case 0x489710: fn_00489710(c); return true;
    case 0x489715: fn_00489715(c); return true;
    case 0x48971b: fn_0048971b(c); return true;
    case 0x48972a: fn_0048972a(c); return true;
    case 0x489730: fn_00489730(c); return true;
    case 0x489762: fn_00489762(c); return true;
    case 0x48976f: fn_0048976f(c); return true;
    case 0x489778: fn_00489778(c); return true;
    case 0x489785: fn_00489785(c); return true;
    case 0x48978b: fn_0048978b(c); return true;
    case 0x489799: fn_00489799(c); return true;
    case 0x4897a5: fn_004897a5(c); return true;
    case 0x4897ab: fn_004897ab(c); return true;
    case 0x4897b0: fn_004897b0(c); return true;
    case 0x4897b8: fn_004897b8(c); return true;
    case 0x4897c0: fn_004897c0(c); return true;
    case 0x4897c3: fn_004897c3(c); return true;
    case 0x4897ca: fn_004897ca(c); return true;
    case 0x4897d1: fn_004897d1(c); return true;
    case 0x4897e2: fn_004897e2(c); return true;
    case 0x4897ed: fn_004897ed(c); return true;
    case 0x4897ef: fn_004897ef(c); return true;
    case 0x489804: fn_00489804(c); return true;
    case 0x489820: fn_00489820(c); return true;
    case 0x489842: fn_00489842(c); return true;
    case 0x48984d: fn_0048984d(c); return true;
    case 0x489853: fn_00489853(c); return true;
    default: return false;
    }
}
