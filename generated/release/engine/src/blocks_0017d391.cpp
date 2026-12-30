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
__attribute__((noinline)) void fn_0057d391(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0057d391 MOV EAX,EBX */
    c->r[3] = rd32((c->r[0] + 0x10u));  /* 0057d393 MOV EBX,dword ptr [EAX + 0x10] */
    {   /* 0057d396 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d398u; recomp_jump(c, 0x57d325u); return; }  /* 0057d398 JNE 0x57d325 */
    c->eip = 0x57d398u; recomp_jump(c, 0x57d39au); return;
}
__attribute__((noinline)) void fn_0057d39a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0057d39a MOV ECX,EDI */
    {   /* 0057d39c CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d3a1u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x57d39cu; recomp_jump(c, 0x57d3a1u); return;
}
__attribute__((noinline)) void fn_0057d3a1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057d3a1 MOV ESI,EAX */
    c->r[0] = c->r[7];  /* 0057d3a3 MOV EAX,EDI */
    c->eip = 0x57d3a3u; recomp_jump(c, 0x57d3a5u); return;
}
__attribute__((noinline)) void fn_0057d3a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0057d3a5 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0057d3a8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d3aau; recomp_jump(c, 0x57d3b9u); return; }  /* 0057d3aa JE 0x57d3b9 */
    c->eip = 0x57d3aau; recomp_jump(c, 0x57d3acu); return;
}
__attribute__((noinline)) void fn_0057d3ac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0057d3ac MOV EDX,dword ptr [ECX + 0x10] */
    {   /* 0057d3af TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d3b1u; recomp_jump(c, 0x57d3b9u); return; }  /* 0057d3b1 JE 0x57d3b9 */
    c->eip = 0x57d3b1u; recomp_jump(c, 0x57d3b3u); return;
}
__attribute__((noinline)) void fn_0057d3b3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0057d3b3 MOV EAX,ECX */
    {   /* 0057d3b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d3b7u; recomp_jump(c, 0x57d3a5u); return; }  /* 0057d3b7 JNE 0x57d3a5 */
    c->eip = 0x57d3b7u; recomp_jump(c, 0x57d3b9u); return;
}
__attribute__((noinline)) void fn_0057d3b9(X86 *RECOMP_CTX c) {
    {   /* 0057d3b9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d3bbu; recomp_jump(c, 0x57d3e2u); return; }  /* 0057d3bb JE 0x57d3e2 */
    c->eip = 0x57d3bbu; recomp_jump(c, 0x57d3bdu); return;
}
__attribute__((noinline)) void fn_0057d3bd(X86 *RECOMP_CTX c) {
    {   /* 0057d3bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d3bfu; recomp_jump(c, 0x57d3e2u); return; }  /* 0057d3bf JE 0x57d3e2 */
    c->eip = 0x57d3bfu; recomp_jump(c, 0x57d3c1u); return;
}
__attribute__((noinline)) void fn_0057d3c1(X86 *RECOMP_CTX c) {
    {   /* 0057d3c1 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57d3c3u; recomp_jump(c, 0x57d3e2u); return; }  /* 0057d3c3 JE 0x57d3e2 */
    c->eip = 0x57d3c3u; recomp_jump(c, 0x57d3c5u); return;
}
__attribute__((noinline)) void fn_0057d3c5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x18u)));  /* 0057d3c5 FILD dword ptr [ESI + 0x18] */
    fpush_st(c, 1);  /* 0057d3c8 FLD ST1 */
    {   /* 0057d3ca FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057d3cc FNSTSW AX */
    {   /* 0057d3ce TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d3d1u; recomp_jump(c, 0x57d3e2u); return; }  /* 0057d3d1 JNE 0x57d3e2 */
    c->eip = 0x57d3d1u; recomp_jump(c, 0x57d3d3u); return;
}
__attribute__((noinline)) void fn_0057d3d3(X86 *RECOMP_CTX c) {
    {   /* 0057d3d3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d3d8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57d3d3u; recomp_jump(c, 0x57d3d8u); return;
}
__attribute__((noinline)) void fn_0057d3d8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0057d3d8 MOV dword ptr [ESI + 0x18],EAX */
    c->eip = 0x57d3dbu; recomp_jump(c, 0x57d3e4u); return;  /* 0057d3db JMP 0x57d3e4 */
}
__attribute__((noinline)) void fn_0057d3dd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057d3dd FLD float ptr [EDX + 0x4] */
    c->eip = 0x57d3e0u; recomp_jump(c, 0x57d38fu); return;  /* 0057d3e0 JMP 0x57d38f */
}
__attribute__((noinline)) void fn_0057d3e2(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0057d3e2 FSTP ST0 */
    c->eip = 0x57d3e2u; recomp_jump(c, 0x57d3e4u); return;
}
__attribute__((noinline)) void fn_0057d3e4(X86 *RECOMP_CTX c) {
    {   /* 0057d3e4 PUSH 0xfa4 */
        uint32_t v_ = 0xfa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057d3e9 MOV ECX,EDI */
    {   /* 0057d3eb CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d3f0u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57d3ebu; recomp_jump(c, 0x57d3f0u); return;
}
__attribute__((noinline)) void fn_0057d3f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057d3f0 FLD float ptr [0x9f5b50] */
    {   /* 0057d3f6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057d3f8 FNSTSW AX */
    {   /* 0057d3fa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57d3fdu; recomp_jump(c, 0x57d406u); return; }  /* 0057d3fd JP 0x57d406 */
    c->eip = 0x57d3fdu; recomp_jump(c, 0x57d3ffu); return;
}
__attribute__((noinline)) void fn_0057d3ff(X86 *RECOMP_CTX c) {
    {   /* 0057d3ff OR dword ptr [EDI + 0x2c],0x100 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x100u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57d3ffu; recomp_jump(c, 0x57d406u); return;
}
__attribute__((noinline)) void fn_0057d406(X86 *RECOMP_CTX c) {
    {   /* 0057d406 OR dword ptr [EDI + 0x2c],0x1 */
        uint32_t ad_ = (c->r[7] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0057d40a MOV EAX,EDI */
    {   /* 0057d40c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d40d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d40e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057d40f RET 0xc */
}
__attribute__((noinline)) void fn_0057d420(X86 *RECOMP_CTX c) {
    {   /* 0057d420 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[1] + 0x34u));  /* 0057d421 MOV EBP,dword ptr [ECX + 0x34] */
    {   /* 0057d424 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d426u; recomp_jump(c, 0x57d555u); return; }  /* 0057d426 JE 0x57d555 */
    c->eip = 0x57d426u; recomp_jump(c, 0x57d42cu); return;
}
__attribute__((noinline)) void fn_0057d42c(X86 *RECOMP_CTX c) {
    {   /* 0057d42c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d42d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d42e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 0057d42f NOP */
    c->eip = 0x57d42fu; recomp_jump(c, 0x57d430u); return;
}
__attribute__((noinline)) void fn_0057d430(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0057d430 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[5] + 0x8u);  /* 0057d433 LEA EAX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 0057d436 MOV EAX,dword ptr [EBX + 0x18] */
    {   /* 0057d439 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(c->r[5]);  /* 0057d43b MOV EBP,dword ptr [EBP] */
    if (c->eflags_zf) { c->eip = 0x57d43eu; recomp_jump(c, 0x57d52fu); return; }  /* 0057d43e JE 0x57d52f */
    c->eip = 0x57d43eu; recomp_jump(c, 0x57d444u); return;
}
__attribute__((noinline)) void fn_0057d444(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057d444 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057d447 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[2] + 0x18u))) & 0xffffu);  /* 0057d44a MOV CX,word ptr [EDX + 0x18] */
    {   /* 0057d44e CMP CX,0xfc8 */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xfc8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 0057d453 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57d455u; recomp_jump(c, 0x57d466u); return; }  /* 0057d455 JE 0x57d466 */
    c->eip = 0x57d455u; recomp_jump(c, 0x57d457u); return;
}
__attribute__((noinline)) void fn_0057d457(X86 *RECOMP_CTX c) {
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57d457u; recomp_jump(c, 0x57d52fu); return; }  /* 0057d457 JA 0x57d52f */
    c->eip = 0x57d457u; recomp_jump(c, 0x57d45du); return;
}
__attribute__((noinline)) void fn_0057d45d(X86 *RECOMP_CTX c) {
    {   /* 0057d45d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d45fu; recomp_jump(c, 0x57d444u); return; }  /* 0057d45f JNE 0x57d444 */
    c->eip = 0x57d45fu; recomp_jump(c, 0x57d461u); return;
}
__attribute__((noinline)) void fn_0057d461(X86 *RECOMP_CTX c) {
    c->eip = 0x57d461u; recomp_jump(c, 0x57d52fu); return;  /* 0057d461 JMP 0x57d52f */
}
__attribute__((noinline)) void fn_0057d466(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057d466 FLD float ptr [0x9f5b50] */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0057d46c FLD float ptr [EDX + 0x4] */
    {   /* 0057d46f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057d471 FNSTSW AX */
    {   /* 0057d473 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57d476u; recomp_jump(c, 0x57d52fu); return; }  /* 0057d476 JP 0x57d52f */
    c->eip = 0x57d476u; recomp_jump(c, 0x57d47cu); return;
}
__attribute__((noinline)) void fn_0057d47c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0057d47c MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 0057d47f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d481u; recomp_jump(c, 0x57d52fu); return; }  /* 0057d481 JE 0x57d52f */
    c->eip = 0x57d481u; recomp_jump(c, 0x57d487u); return;
}
__attribute__((noinline)) void fn_0057d487(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[0] + 0x200u);  /* 0057d487 LEA ESI,dword ptr [EAX + 0x200] */
    c->r[1] = c->r[6];  /* 0057d48d MOV ECX,ESI */
    {   /* 0057d48f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d491 CALL 0x4712f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d496u);
        recomp_call(c, 0x4712f0u);
    }
    c->eip = 0x57d491u; recomp_jump(c, 0x57d496u); return;
}
__attribute__((noinline)) void fn_0057d496(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0057d496 MOV ECX,ESI */
    {   /* 0057d498 CALL 0x471470 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d49du);
        recomp_call(c, 0x471470u);
    }
    c->eip = 0x57d498u; recomp_jump(c, 0x57d49du); return;
}
__attribute__((noinline)) void fn_0057d49d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0057d49d MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 0057d4a0 CMP word ptr [EAX + 0x20c],DI */
        uint32_t ad_ = (c->r[0] + 0x20cu);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x57d4a7u; recomp_jump(c, 0x57d52fu); return; }  /* 0057d4a7 JBE 0x57d52f */
    c->eip = 0x57d4a7u; recomp_jump(c, 0x57d4adu); return;
}
__attribute__((noinline)) void fn_0057d4ad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0057d4ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x57d4adu; recomp_jump(c, 0x57d4b0u); return;
}
__attribute__((noinline)) void fn_0057d4b0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 0057d4b0 MOVZX ECX,word ptr [EAX + 0x20a] */
    {   /* 0057d4b7 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x57d4b9u; recomp_jump(c, 0x57d520u); return; }  /* 0057d4b9 JBE 0x57d520 */
    c->eip = 0x57d4b9u; recomp_jump(c, 0x57d4bbu); return;
}
__attribute__((noinline)) void fn_0057d4bb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x204u));  /* 0057d4bb MOV EDX,dword ptr [EAX + 0x204] */
    c->r[6] = rd32((c->r[2] + c->r[7] * 4u));  /* 0057d4c1 MOV ESI,dword ptr [EDX + EDI*0x4] */
    {   /* 0057d4c4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d4c6u; recomp_jump(c, 0x57d520u); return; }  /* 0057d4c6 JE 0x57d520 */
    c->eip = 0x57d4c6u; recomp_jump(c, 0x57d4c8u); return;
}
__attribute__((noinline)) void fn_0057d4c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057d4c8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0057d4ca MOV ECX,ESI */
    {   /* 0057d4cc CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x57d4cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57d4ccu; recomp_jump(c, 0x57d4cfu); return;
}
__attribute__((noinline)) void fn_0057d4cf(X86 *RECOMP_CTX c) {
    {   /* 0057d4cf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d4d1u; recomp_jump(c, 0x57d4e5u); return; }  /* 0057d4d1 JE 0x57d4e5 */
    c->eip = 0x57d4d1u; recomp_jump(c, 0x57d4d3u); return;
}
__attribute__((noinline)) void fn_0057d4d3(X86 *RECOMP_CTX c) {
    {   /* 0057d4d3 CMP EAX,0xad9a20 */
        uint32_t a_ = c->r[0], b_ = 0xad9a20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d4d8u; recomp_jump(c, 0x57d559u); return; }  /* 0057d4d8 JE 0x57d559 */
    c->eip = 0x57d4d8u; recomp_jump(c, 0x57d4deu); return;
}
__attribute__((noinline)) void fn_0057d4de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0057d4de MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0057d4e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d4e3u; recomp_jump(c, 0x57d4d3u); return; }  /* 0057d4e3 JNE 0x57d4d3 */
    c->eip = 0x57d4e3u; recomp_jump(c, 0x57d4e5u); return;
}
__attribute__((noinline)) void fn_0057d4e5(X86 *RECOMP_CTX c) {
    {   /* 0057d4e5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57d4e5u; recomp_jump(c, 0x57d4e7u); return;
}
__attribute__((noinline)) void fn_0057d4e7(X86 *RECOMP_CTX c) {
    {   /* 0057d4e7 NEG AL */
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
    {   /* 0057d4e9 SBB EAX,EAX */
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
    {   /* 0057d4eb AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0057d4ed MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x57d4efu; recomp_jump(c, 0x57d520u); return; }  /* 0057d4ef JE 0x57d520 */
    c->eip = 0x57d4efu; recomp_jump(c, 0x57d4f1u); return;
}
__attribute__((noinline)) void fn_0057d4f1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0057d4f1 FLD float ptr [ESP + 0x20] */
    {   /* 0057d4f5 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d4fau);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57d4f5u; recomp_jump(c, 0x57d4fau); return;
}
__attribute__((noinline)) void fn_0057d4fa(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0057d4fa FLD float ptr [ESP + 0x1c] */
    {   /* 0057d4fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d4ff CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d504u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57d4ffu; recomp_jump(c, 0x57d504u); return;
}
__attribute__((noinline)) void fn_0057d504(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0057d504 FLD float ptr [ESP + 0x1c] */
    {   /* 0057d508 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d509 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d50eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57d509u; recomp_jump(c, 0x57d50eu); return;
}
__attribute__((noinline)) void fn_0057d50e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0057d50e FLD float ptr [ESP + 0x1c] */
    {   /* 0057d512 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d513 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d518u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57d513u; recomp_jump(c, 0x57d518u); return;
}
__attribute__((noinline)) void fn_0057d518(X86 *RECOMP_CTX c) {
    {   /* 0057d518 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057d519 MOV ECX,ESI */
    {   /* 0057d51b CALL 0x499c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d520u);
        recomp_call(c, 0x499c50u);
    }
    c->eip = 0x57d51bu; recomp_jump(c, 0x57d520u); return;
}
__attribute__((noinline)) void fn_0057d520(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0057d520 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x20cu)));  /* 0057d523 MOVZX ECX,word ptr [EAX + 0x20c] */
    {   /* 0057d52a INC EDI */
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
    {   /* 0057d52b CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x57d52du; recomp_jump(c, 0x57d4b0u); return; }  /* 0057d52d JB 0x57d4b0 */
    c->eip = 0x57d52du; recomp_jump(c, 0x57d52fu); return;
}
__attribute__((noinline)) void fn_0057d52f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0057d52f MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0057d533 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0057d537 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0057d53b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0057d53c MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0057d540 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d541 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d542 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0057d543 MOV ECX,EBX */
    {   /* 0057d545 CALL 0x57d420 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d54au);
        recomp_call(c, 0x57d420u);
    }
    c->eip = 0x57d545u; recomp_jump(c, 0x57d54au); return;
}
__attribute__((noinline)) void fn_0057d54a(X86 *RECOMP_CTX c) {
    {   /* 0057d54a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d54cu; recomp_jump(c, 0x57d430u); return; }  /* 0057d54c JNE 0x57d430 */
    c->eip = 0x57d54cu; recomp_jump(c, 0x57d552u); return;
}
__attribute__((noinline)) void fn_0057d552(X86 *RECOMP_CTX c) {
    {   /* 0057d552 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d553 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d554 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x57d554u; recomp_jump(c, 0x57d555u); return;
}
__attribute__((noinline)) void fn_0057d555(X86 *RECOMP_CTX c) {
    {   /* 0057d555 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0057d556 RET 0x10 */
}
__attribute__((noinline)) void fn_0057d559(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0057d559 MOV AL,0x1 */
    c->eip = 0x57d55bu; recomp_jump(c, 0x57d4e7u); return;  /* 0057d55b JMP 0x57d4e7 */
}
__attribute__((noinline)) void fn_0057d560(X86 *RECOMP_CTX c) {
    {   /* 0057d560 SUB ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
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
    c->r[0] = rd32(0xad3404u);  /* 0057d566 MOV EAX,dword ptr [0xad3404] */
    {   /* 0057d56b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x804u), (uint32_t)(c->r[0]));  /* 0057d56c MOV dword ptr [ESP + 0x804],EAX */
    {   /* 0057d573 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x814u));  /* 0057d574 MOV ESI,dword ptr [ESP + 0x814] */
    c->r[0] = (c->r[4] + 0x8u);  /* 0057d57b LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0057d57f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d580 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d582 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[3]));  /* 0057d583 MOV byte ptr [ESP + 0x10],BL */
    {   /* 0057d587 CALL 0x57ca40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d58cu);
        recomp_call(c, 0x57ca40u);
    }
    c->eip = 0x57d587u; recomp_jump(c, 0x57d58cu); return;
}
__attribute__((noinline)) void fn_0057d58c(X86 *RECOMP_CTX c) {
    {   /* 0057d58c ADD ESP,0x8 */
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
    {   /* 0057d58f CMP EAX,0x138c */
        uint32_t a_ = c->r[0], b_ = 0x138cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57d594u; recomp_jump(c, 0x57d6f5u); return; }  /* 0057d594 JG 0x57d6f5 */
    c->eip = 0x57d594u; recomp_jump(c, 0x57d59au); return;
}
__attribute__((noinline)) void fn_0057d59a(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x57d59au; recomp_jump(c, 0x57d60eu); return; }  /* 0057d59a JE 0x57d60e */
    c->eip = 0x57d59au; recomp_jump(c, 0x57d59cu); return;
}
__attribute__((noinline)) void fn_0057d59c(X86 *RECOMP_CTX c) {
    {   /* 0057d59c SUB EAX,0x6b */
        uint32_t a_ = c->r[0], b_ = 0x6bu;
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
    if (c->eflags_zf) { c->eip = 0x57d59fu; recomp_jump(c, 0x57d5eau); return; }  /* 0057d59f JE 0x57d5ea */
    c->eip = 0x57d59fu; recomp_jump(c, 0x57d5a1u); return;
}
__attribute__((noinline)) void fn_0057d5a1(X86 *RECOMP_CTX c) {
    {   /* 0057d5a1 SUB EAX,0x131e */
        uint32_t a_ = c->r[0], b_ = 0x131eu;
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
    if (c->eflags_zf) { c->eip = 0x57d5a6u; recomp_jump(c, 0x57d5cbu); return; }  /* 0057d5a6 JE 0x57d5cb */
    c->eip = 0x57d5a6u; recomp_jump(c, 0x57d5a8u); return;
}
__attribute__((noinline)) void fn_0057d5a8(X86 *RECOMP_CTX c) {
    {   /* 0057d5a8 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x57d5a9u; recomp_jump(c, 0x57d70au); return; }  /* 0057d5a9 JNE 0x57d70a */
    c->eip = 0x57d5a9u; recomp_jump(c, 0x57d5afu); return;
}
__attribute__((noinline)) void fn_0057d5af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x810u));  /* 0057d5af MOV EAX,dword ptr [ESP + 0x810] */
    {   /* 0057d5b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d5b7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d5b8 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d5bf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d5c4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d5bfu; recomp_jump(c, 0x57d5c4u); return;
}
__attribute__((noinline)) void fn_0057d5c4(X86 *RECOMP_CTX c) {
    {   /* 0057d5c4 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d5ca RET */
}
__attribute__((noinline)) void fn_0057d5cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x810u));  /* 0057d5cb MOV ECX,dword ptr [ESP + 0x810] */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0057d5d2 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 0057d5d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d5d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d5d7 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d5de CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d5e3u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d5deu; recomp_jump(c, 0x57d5e3u); return;
}
__attribute__((noinline)) void fn_0057d5e3(X86 *RECOMP_CTX c) {
    {   /* 0057d5e3 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d5e9 RET */
}
__attribute__((noinline)) void fn_0057d5ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x810u));  /* 0057d5ea MOV ECX,dword ptr [ESP + 0x810] */
    {   /* 0057d5f1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d5f6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x57d5f1u; recomp_jump(c, 0x57d5f6u); return;
}
__attribute__((noinline)) void fn_0057d5f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0057d5f6 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 0057d5f9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d5fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d5fb MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d602 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d607u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d602u; recomp_jump(c, 0x57d607u); return;
}
__attribute__((noinline)) void fn_0057d607(X86 *RECOMP_CTX c) {
    {   /* 0057d607 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d60d RET */
}
__attribute__((noinline)) void fn_0057d60e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 0057d60e MOV AL,byte ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x810u));  /* 0057d612 MOV EDX,dword ptr [ESP + 0x810] */
    {   /* 0057d619 CMP AL,BL */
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
    c->r[0] = rd32((c->r[2] + 0x10u));  /* 0057d61b MOV EAX,dword ptr [EDX + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 0057d61e MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 0057d621 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d622u; recomp_jump(c, 0x57d67bu); return; }  /* 0057d622 JNE 0x57d67b */
    c->eip = 0x57d622u; recomp_jump(c, 0x57d624u); return;
}
__attribute__((noinline)) void fn_0057d624(X86 *RECOMP_CTX c) {
    {   /* 0057d624 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d626u; recomp_jump(c, 0x57d6ddu); return; }  /* 0057d626 JE 0x57d6dd */
    c->eip = 0x57d626u; recomp_jump(c, 0x57d62cu); return;
}
__attribute__((noinline)) void fn_0057d62c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x34u));  /* 0057d62c MOV ESI,dword ptr [EAX + 0x34] */
    c->r[0] = c->r[6];  /* 0057d62f MOV EAX,ESI */
    {   /* 0057d631 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d633u; recomp_jump(c, 0x57d645u); return; }  /* 0057d633 JE 0x57d645 */
    c->eip = 0x57d633u; recomp_jump(c, 0x57d635u); return;
}
__attribute__((noinline)) void fn_0057d635(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0057d635 MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 0057d638 CMP EDI,EDX */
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
    c->r[1] = (c->r[0] + 0x8u);  /* 0057d63a LEA ECX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0057d63d MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57d63fu; recomp_jump(c, 0x57d65eu); return; }  /* 0057d63f JE 0x57d65e */
    c->eip = 0x57d63fu; recomp_jump(c, 0x57d641u); return;
}
__attribute__((noinline)) void fn_0057d641(X86 *RECOMP_CTX c) {
    {   /* 0057d641 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x57d643u; recomp_jump(c, 0x57d635u); return; }  /* 0057d643 JNE 0x57d635 */
    c->eip = 0x57d643u; recomp_jump(c, 0x57d645u); return;
}
__attribute__((noinline)) void fn_0057d645(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057d645 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0057d648 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d649 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d64a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d64b MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d652 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d657u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d652u; recomp_jump(c, 0x57d657u); return;
}
__attribute__((noinline)) void fn_0057d657(X86 *RECOMP_CTX c) {
    {   /* 0057d657 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d65d RET */
}
__attribute__((noinline)) void fn_0057d65e(X86 *RECOMP_CTX c) {
    {   /* 0057d65e CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d660u; recomp_jump(c, 0x57d645u); return; }  /* 0057d660 JE 0x57d645 */
    c->eip = 0x57d660u; recomp_jump(c, 0x57d662u); return;
}
__attribute__((noinline)) void fn_0057d662(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0057d662 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0057d665 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d666 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d667 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d668 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d66f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d674u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d66fu; recomp_jump(c, 0x57d674u); return;
}
__attribute__((noinline)) void fn_0057d674(X86 *RECOMP_CTX c) {
    {   /* 0057d674 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d67a RET */
}
__attribute__((noinline)) void fn_0057d67b(X86 *RECOMP_CTX c) {
    {   /* 0057d67b CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d67du; recomp_jump(c, 0x57d6ddu); return; }  /* 0057d67d JE 0x57d6dd */
    c->eip = 0x57d67du; recomp_jump(c, 0x57d67fu); return;
}
__attribute__((noinline)) void fn_0057d67f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x34u));  /* 0057d67f MOV ESI,dword ptr [EAX + 0x34] */
    {   /* 0057d682 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d684u; recomp_jump(c, 0x57d6c5u); return; }  /* 0057d684 JE 0x57d6c5 */
    c->eip = 0x57d684u; recomp_jump(c, 0x57d686u); return;
}
__attribute__((noinline)) void fn_0057d686(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0057d686 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0057d689 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0057d68c MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0057d68f CMP EAX,EBX */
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
    c->r[6] = rd32(c->r[6]);  /* 0057d691 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x57d693u; recomp_jump(c, 0x57d6a7u); return; }  /* 0057d693 JE 0x57d6a7 */
    c->eip = 0x57d693u; recomp_jump(c, 0x57d695u); return;
}
__attribute__((noinline)) void fn_0057d695(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0057d695 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0057d699 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d69a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d69b CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x57d6a0u);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x57d69bu; recomp_jump(c, 0x57d6a0u); return;
}
__attribute__((noinline)) void fn_0057d6a0(X86 *RECOMP_CTX c) {
    {   /* 0057d6a0 ADD ESP,0x8 */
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
    {   /* 0057d6a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d6a5u; recomp_jump(c, 0x57d6c3u); return; }  /* 0057d6a5 JE 0x57d6c3 */
    c->eip = 0x57d6a5u; recomp_jump(c, 0x57d6a7u); return;
}
__attribute__((noinline)) void fn_0057d6a7(X86 *RECOMP_CTX c) {
    {   /* 0057d6a7 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x57d6a9u; recomp_jump(c, 0x57d686u); return; }  /* 0057d6a9 JNE 0x57d686 */
    c->eip = 0x57d6a9u; recomp_jump(c, 0x57d6abu); return;
}
__attribute__((noinline)) void fn_0057d6ab(X86 *RECOMP_CTX c) {
    {   /* 0057d6ab POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d6ac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0057d6ad MOV EAX,EBX */
    {   /* 0057d6af POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d6b0 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d6b7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d6bcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d6b7u; recomp_jump(c, 0x57d6bcu); return;
}
__attribute__((noinline)) void fn_0057d6bc(X86 *RECOMP_CTX c) {
    {   /* 0057d6bc ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d6c2 RET */
}
__attribute__((noinline)) void fn_0057d6c3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 0057d6c3 MOV EBX,EDI */
    c->eip = 0x57d6c3u; recomp_jump(c, 0x57d6c5u); return;
}
__attribute__((noinline)) void fn_0057d6c5(X86 *RECOMP_CTX c) {
    {   /* 0057d6c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d6c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0057d6c7 MOV EAX,EBX */
    {   /* 0057d6c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d6ca MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d6d1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d6d6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d6d1u; recomp_jump(c, 0x57d6d6u); return;
}
__attribute__((noinline)) void fn_0057d6d6(X86 *RECOMP_CTX c) {
    {   /* 0057d6d6 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d6dc RET */
}
__attribute__((noinline)) void fn_0057d6dd(X86 *RECOMP_CTX c) {
    {   /* 0057d6dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d6de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d6df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d6e1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d6e2 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d6e9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d6eeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d6e9u; recomp_jump(c, 0x57d6eeu); return;
}
__attribute__((noinline)) void fn_0057d6ee(X86 *RECOMP_CTX c) {
    {   /* 0057d6ee ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d6f4 RET */
}
__attribute__((noinline)) void fn_0057d6f5(X86 *RECOMP_CTX c) {
    {   /* 0057d6f5 SUB EAX,0x138d */
        uint32_t a_ = c->r[0], b_ = 0x138du;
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
    if (c->eflags_zf) { c->eip = 0x57d6fau; recomp_jump(c, 0x57d7a9u); return; }  /* 0057d6fa JE 0x57d7a9 */
    c->eip = 0x57d6fau; recomp_jump(c, 0x57d700u); return;
}
__attribute__((noinline)) void fn_0057d700(X86 *RECOMP_CTX c) {
    {   /* 0057d700 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x57d701u; recomp_jump(c, 0x57d786u); return; }  /* 0057d701 JE 0x57d786 */
    c->eip = 0x57d701u; recomp_jump(c, 0x57d707u); return;
}
__attribute__((noinline)) void fn_0057d707(X86 *RECOMP_CTX c) {
    {   /* 0057d707 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x57d708u; recomp_jump(c, 0x57d763u); return; }  /* 0057d708 JE 0x57d763 */
    c->eip = 0x57d708u; recomp_jump(c, 0x57d70au); return;
}
__attribute__((noinline)) void fn_0057d70a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x810u));  /* 0057d70a MOV ECX,dword ptr [ESP + 0x810] */
    {   /* 0057d711 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d713u; recomp_jump(c, 0x57d739u); return; }  /* 0057d713 JE 0x57d739 */
    c->eip = 0x57d713u; recomp_jump(c, 0x57d715u); return;
}
__attribute__((noinline)) void fn_0057d715(X86 *RECOMP_CTX c) {
    {   /* 0057d715 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d716 CALL 0x57c190 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d71bu);
        recomp_call(c, 0x57c190u);
    }
    c->eip = 0x57d716u; recomp_jump(c, 0x57d71bu); return;
}
__attribute__((noinline)) void fn_0057d71b(X86 *RECOMP_CTX c) {
    {   /* 0057d71b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d71c CALL 0x57ce60 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d721u);
        recomp_call(c, 0x57ce60u);
    }
    c->eip = 0x57d71cu; recomp_jump(c, 0x57d721u); return;
}
__attribute__((noinline)) void fn_0057d721(X86 *RECOMP_CTX c) {
    {   /* 0057d721 ADD ESP,0x8 */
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
    {   /* 0057d724 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d725 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d726 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d72d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d732u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d72du; recomp_jump(c, 0x57d732u); return;
}
__attribute__((noinline)) void fn_0057d732(X86 *RECOMP_CTX c) {
    {   /* 0057d732 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d738 RET */
}
__attribute__((noinline)) void fn_0057d739(X86 *RECOMP_CTX c) {
    {   /* 0057d739 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d73b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d73c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d741u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x57d73cu; recomp_jump(c, 0x57d741u); return;
}
__attribute__((noinline)) void fn_0057d741(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0057d741 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0057d744 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d745 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d746 CALL 0x57ce60 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d74bu);
        recomp_call(c, 0x57ce60u);
    }
    c->eip = 0x57d746u; recomp_jump(c, 0x57d74bu); return;
}
__attribute__((noinline)) void fn_0057d74b(X86 *RECOMP_CTX c) {
    {   /* 0057d74b ADD ESP,0x10 */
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
    {   /* 0057d74e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d74f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d750 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d757 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d75cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d757u; recomp_jump(c, 0x57d75cu); return;
}
__attribute__((noinline)) void fn_0057d75c(X86 *RECOMP_CTX c) {
    {   /* 0057d75c ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d762 RET */
}
__attribute__((noinline)) void fn_0057d763(X86 *RECOMP_CTX c) {
    {   /* 0057d763 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d765 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d766 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d76bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x57d766u; recomp_jump(c, 0x57d76bu); return;
}
__attribute__((noinline)) void fn_0057d76b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x6cu));  /* 0057d76b MOV EAX,dword ptr [EAX + 0x6c] */
    {   /* 0057d76e ADD ESP,0x8 */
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
    {   /* 0057d771 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d772 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d773 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d77a CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d77fu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d77au; recomp_jump(c, 0x57d77fu); return;
}
__attribute__((noinline)) void fn_0057d77f(X86 *RECOMP_CTX c) {
    {   /* 0057d77f ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d785 RET */
}
__attribute__((noinline)) void fn_0057d786(X86 *RECOMP_CTX c) {
    {   /* 0057d786 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d788 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d789 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d78eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x57d789u; recomp_jump(c, 0x57d78eu); return;
}
__attribute__((noinline)) void fn_0057d78e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0057d78e MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0057d791 ADD ESP,0x8 */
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
    {   /* 0057d794 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d795 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d796 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d79d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d7a2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d79du; recomp_jump(c, 0x57d7a2u); return;
}
__attribute__((noinline)) void fn_0057d7a2(X86 *RECOMP_CTX c) {
    {   /* 0057d7a2 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d7a8 RET */
}
__attribute__((noinline)) void fn_0057d7a9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 0057d7a9 MOV AL,byte ptr [ESP + 0x8] */
    {   /* 0057d7ad CMP AL,BL */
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
    c->r[1] = rd32((c->r[4] + 0x810u));  /* 0057d7af MOV ECX,dword ptr [ESP + 0x810] */
    if (!c->eflags_zf) { c->eip = 0x57d7b6u; recomp_jump(c, 0x57d7d8u); return; }  /* 0057d7b6 JNE 0x57d7d8 */
    c->eip = 0x57d7b6u; recomp_jump(c, 0x57d7b8u); return;
}
__attribute__((noinline)) void fn_0057d7b8(X86 *RECOMP_CTX c) {
    {   /* 0057d7b8 CMP dword ptr [ECX + 0x3c],EBX */
        uint32_t ad_ = (c->r[1] + 0x3cu);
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
    if (c->eflags_zf) { c->eip = 0x57d7bbu; recomp_jump(c, 0x57d7d8u); return; }  /* 0057d7bb JE 0x57d7d8 */
    c->eip = 0x57d7bbu; recomp_jump(c, 0x57d7bdu); return;
}
__attribute__((noinline)) void fn_0057d7bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x34u));  /* 0057d7bd MOV EDX,dword ptr [ECX + 0x34] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0057d7c0 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0057d7c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d7c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d7c5 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d7cc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d7d1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d7ccu; recomp_jump(c, 0x57d7d1u); return;
}
__attribute__((noinline)) void fn_0057d7d1(X86 *RECOMP_CTX c) {
    {   /* 0057d7d1 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d7d7 RET */
}
__attribute__((noinline)) void fn_0057d7d8(X86 *RECOMP_CTX c) {
    {   /* 0057d7d8 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57d7dau; recomp_jump(c, 0x57d804u); return; }  /* 0057d7da JE 0x57d804 */
    c->eip = 0x57d7dau; recomp_jump(c, 0x57d7dcu); return;
}
__attribute__((noinline)) void fn_0057d7dc(X86 *RECOMP_CTX c) {
    {   /* 0057d7dc CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x57d7deu; recomp_jump(c, 0x57d804u); return; }  /* 0057d7de JE 0x57d804 */
    c->eip = 0x57d7deu; recomp_jump(c, 0x57d7e0u); return;
}
__attribute__((noinline)) void fn_0057d7e0(X86 *RECOMP_CTX c) {
    {   /* 0057d7e0 CMP dword ptr [ECX + 0x3c],EBX */
        uint32_t ad_ = (c->r[1] + 0x3cu);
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
    if (c->eflags_zf) { c->eip = 0x57d7e3u; recomp_jump(c, 0x57d804u); return; }  /* 0057d7e3 JE 0x57d804 */
    c->eip = 0x57d7e3u; recomp_jump(c, 0x57d7e5u); return;
}
__attribute__((noinline)) void fn_0057d7e5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 0057d7e5 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0057d7e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d7ea CALL 0x57cbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d7efu);
        recomp_call(c, 0x57cbd0u);
    }
    c->eip = 0x57d7eau; recomp_jump(c, 0x57d7efu); return;
}
__attribute__((noinline)) void fn_0057d7ef(X86 *RECOMP_CTX c) {
    {   /* 0057d7ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d7f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x800u));  /* 0057d7f1 MOV ECX,dword ptr [ESP + 0x800] */
    {   /* 0057d7f8 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d7fdu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d7f8u; recomp_jump(c, 0x57d7fdu); return;
}
__attribute__((noinline)) void fn_0057d7fd(X86 *RECOMP_CTX c) {
    {   /* 0057d7fd ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d803 RET */
}
__attribute__((noinline)) void fn_0057d804(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x808u));  /* 0057d804 MOV ECX,dword ptr [ESP + 0x808] */
    {   /* 0057d80b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057d80c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d80e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057d80f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57d814u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57d80fu; recomp_jump(c, 0x57d814u); return;
}
__attribute__((noinline)) void fn_0057d814(X86 *RECOMP_CTX c) {
    {   /* 0057d814 ADD ESP,0x804 */
        uint32_t a_ = c->r[4], b_ = 0x804u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057d81a RET */
}
__attribute__((noinline)) void fn_0057d820(X86 *RECOMP_CTX c) {
    {   /* 0057d820 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d821 MOV ESI,ECX */
    {   /* 0057d823 CALL 0x57d010 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d828u);
        recomp_call(c, 0x57d010u);
    }
    c->eip = 0x57d823u; recomp_jump(c, 0x57d828u); return;
}
__attribute__((noinline)) void fn_0057d828(X86 *RECOMP_CTX c) {
    {   /* 0057d828 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d82du; recomp_jump(c, 0x57d838u); return; }  /* 0057d82d JE 0x57d838 */
    c->eip = 0x57d82du; recomp_jump(c, 0x57d82fu); return;
}
__attribute__((noinline)) void fn_0057d82f(X86 *RECOMP_CTX c) {
    {   /* 0057d82f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d830 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d835u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57d830u; recomp_jump(c, 0x57d835u); return;
}
__attribute__((noinline)) void fn_0057d835(X86 *RECOMP_CTX c) {
    {   /* 0057d835 ADD ESP,0x4 */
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
    c->eip = 0x57d835u; recomp_jump(c, 0x57d838u); return;
}
__attribute__((noinline)) void fn_0057d838(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057d838 MOV EAX,ESI */
    {   /* 0057d83a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057d83b RET 0x4 */
}
__attribute__((noinline)) void fn_0057d840(X86 *RECOMP_CTX c) {
    {   /* 0057d840 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x4u);  /* 0057d841 LEA ESI,dword ptr [ECX + 0x4] */
    {   /* 0057d844 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d846 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x57d847u; recomp_jump(c, 0x57d882u); return; }  /* 0057d847 JE 0x57d882 */
    c->eip = 0x57d847u; recomp_jump(c, 0x57d849u); return;
}
__attribute__((noinline)) void fn_0057d849(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0057d849 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[1] = c->r[1];  /* 0057d84d LEA ECX,dword ptr [ECX] */
    c->eip = 0x57d84du; recomp_jump(c, 0x57d850u); return;
}
__attribute__((noinline)) void fn_0057d850(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057d850 MOV EAX,dword ptr [ESI] */
    {   /* 0057d852 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d854u; recomp_jump(c, 0x57d882u); return; }  /* 0057d854 JE 0x57d882 */
    c->eip = 0x57d854u; recomp_jump(c, 0x57d856u); return;
}
__attribute__((noinline)) void fn_0057d856(X86 *RECOMP_CTX c) {
    {   /* 0057d856 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d858u; recomp_jump(c, 0x57d86cu); return; }  /* 0057d858 JE 0x57d86c */
    c->eip = 0x57d858u; recomp_jump(c, 0x57d85au); return;
}
__attribute__((noinline)) void fn_0057d85a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0057d85a MOV EAX,dword ptr [EAX] */
    {   /* 0057d85c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d85eu; recomp_jump(c, 0x57d86cu); return; }  /* 0057d85e JE 0x57d86c */
    c->eip = 0x57d85eu; recomp_jump(c, 0x57d860u); return;
}
__attribute__((noinline)) void fn_0057d860(X86 *RECOMP_CTX c) {
    {   /* 0057d860 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d861 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d862 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x57d867u);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x57d862u; recomp_jump(c, 0x57d867u); return;
}
__attribute__((noinline)) void fn_0057d867(X86 *RECOMP_CTX c) {
    {   /* 0057d867 ADD ESP,0x8 */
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
    c->eip = 0x57d86au; recomp_jump(c, 0x57d877u); return;  /* 0057d86a JMP 0x57d877 */
}
__attribute__((noinline)) void fn_0057d86c(X86 *RECOMP_CTX c) {
    {   /* 0057d86c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d86e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0057d870 SETE AL */
    c->r[0] = (c->r[0] + c->r[0] + 0xffffffffu);  /* 0057d873 LEA EAX,dword ptr [EAX + EAX*0x1 + -0x1] */
    c->eip = 0x57d873u; recomp_jump(c, 0x57d877u); return;
}
__attribute__((noinline)) void fn_0057d877(X86 *RECOMP_CTX c) {
    {   /* 0057d877 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57d879u; recomp_jump(c, 0x57d889u); return; }  /* 0057d879 JE 0x57d889 */
    c->eip = 0x57d879u; recomp_jump(c, 0x57d87bu); return;
}
__attribute__((noinline)) void fn_0057d87b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0057d87b MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0057d87e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57d880u; recomp_jump(c, 0x57d850u); return; }  /* 0057d880 JNE 0x57d850 */
    c->eip = 0x57d880u; recomp_jump(c, 0x57d882u); return;
}
__attribute__((noinline)) void fn_0057d882(X86 *RECOMP_CTX c) {
    {   /* 0057d882 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d883 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057d885 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057d886 RET 0x4 */
}
__attribute__((noinline)) void fn_0057d889(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057d889 MOV EAX,dword ptr [ESI] */
    {   /* 0057d88b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057d88c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057d88d RET 0x4 */
}
__attribute__((noinline)) void fn_0057d890(X86 *RECOMP_CTX c) {
    {   /* 0057d890 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d892 PUSH 0x981ccb */
        uint32_t v_ = 0x981ccbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057d897 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057d89d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057d89e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057d8a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d8a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d8a7 MOV ESI,ECX */
    {   /* 0057d8a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d8aa XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0057d8ac MOV dword ptr [ESP + 0x8],ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0057d8b0 MOV dword ptr [ESI + 0x8],EDI */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[7]));  /* 0057d8b3 MOV word ptr [ESI + 0xc],DI */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[7]));  /* 0057d8b7 MOV word ptr [ESI + 0xe],DI */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x1cu))) & 0xffffu);  /* 0057d8bb MOV AX,word ptr [ESP + 0x1c] */
    {   /* 0057d8c0 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0057d8c2 MOV dword ptr [ESP + 0x18],EDI */
    wr16((c->r[6] + 0x18u), (uint16_t)((uint16_t)c->r[0]));  /* 0057d8c6 MOV word ptr [ESI + 0x18],AX */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0057d8ca MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0057d8cc MOV dword ptr [ESI + 0x4],EDI */
    {   /* 0057d8cf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d8d4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57d8cfu; recomp_jump(c, 0x57d8d4u); return;
}
__attribute__((noinline)) void fn_0057d8d4(X86 *RECOMP_CTX c) {
    {   /* 0057d8d4 ADD ESP,0x4 */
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
    {   /* 0057d8d7 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57d8d9u; recomp_jump(c, 0x57d8f2u); return; }  /* 0057d8d9 JE 0x57d8f2 */
    c->eip = 0x57d8d9u; recomp_jump(c, 0x57d8dbu); return;
}
__attribute__((noinline)) void fn_0057d8db(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0057d8db MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0057d8dd MOV dword ptr [EAX + 0x4],EDI */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0057d8e0 MOV dword ptr [EAX + 0x8],ESI */
    wr32((c->r[0] + 0xcu), (uint32_t)(0x65u));  /* 0057d8e3 MOV dword ptr [EAX + 0xc],0x65 */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[7]));  /* 0057d8ea MOV dword ptr [EAX + 0x10],EDI */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[7]));  /* 0057d8ed MOV dword ptr [EAX + 0x14],EDI */
    c->eip = 0x57d8f0u; recomp_jump(c, 0x57d8f4u); return;  /* 0057d8f0 JMP 0x57d8f4 */
}
__attribute__((noinline)) void fn_0057d8f2(X86 *RECOMP_CTX c) {
    {   /* 0057d8f2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57d8f2u; recomp_jump(c, 0x57d8f4u); return;
}
__attribute__((noinline)) void fn_0057d8f4(X86 *RECOMP_CTX c) {
    {   /* 0057d8f4 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0057d8f6 MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0057d8f9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d8feu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57d8f9u; recomp_jump(c, 0x57d8feu); return;
}
__attribute__((noinline)) void fn_0057d8fe(X86 *RECOMP_CTX c) {
    {   /* 0057d8fe ADD ESP,0x4 */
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
    {   /* 0057d901 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57d903u; recomp_jump(c, 0x57d91cu); return; }  /* 0057d903 JE 0x57d91c */
    c->eip = 0x57d903u; recomp_jump(c, 0x57d905u); return;
}
__attribute__((noinline)) void fn_0057d905(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0057d905 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0057d907 MOV dword ptr [EAX + 0x4],EDI */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0057d90a MOV dword ptr [EAX + 0x8],ESI */
    wr32((c->r[0] + 0xcu), (uint32_t)(0x65u));  /* 0057d90d MOV dword ptr [EAX + 0xc],0x65 */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[7]));  /* 0057d914 MOV dword ptr [EAX + 0x10],EDI */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[7]));  /* 0057d917 MOV dword ptr [EAX + 0x14],EDI */
    c->eip = 0x57d91au; recomp_jump(c, 0x57d91eu); return;  /* 0057d91a JMP 0x57d91e */
}
__attribute__((noinline)) void fn_0057d91c(X86 *RECOMP_CTX c) {
    {   /* 0057d91c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57d91cu; recomp_jump(c, 0x57d91eu); return;
}
__attribute__((noinline)) void fn_0057d91e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0057d91e MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0057d922 MOV dword ptr [ESI + 0x14],EAX */
    wr8((c->r[6] + 0x1au), (uint8_t)(0x1u));  /* 0057d925 MOV byte ptr [ESI + 0x1a],0x1 */
    {   /* 0057d929 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0057d92a MOV EAX,ESI */
    {   /* 0057d92c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057d92d MOV dword ptr FS:[0x0],ECX */
    {   /* 0057d934 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057d937 RET 0x4 */
}
__attribute__((noinline)) void fn_0057d940(X86 *RECOMP_CTX c) {
    {   /* 0057d940 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d942 PUSH 0x981ccb */
        uint32_t v_ = 0x981ccbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057d947 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057d94d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057d94e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057d955 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d956 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d957 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x8u);  /* 0057d959 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057d95c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0057d95e MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0057d962 MOV dword ptr [ECX],EAX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0057d964 MOV word ptr [ECX + 0x4],AX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0057d968 MOV word ptr [ECX + 0x6],AX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0057d96c MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0057d970 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0057d971 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0057d975 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0057d979 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0057d97a MOV dword ptr [ESI],EDX */
    {   /* 0057d97c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d981u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57d97cu; recomp_jump(c, 0x57d981u); return;
}
__attribute__((noinline)) void fn_0057d981(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057d981 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0057d985 MOV EAX,ESI */
    {   /* 0057d987 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057d988 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057d98f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057d992 RET 0x8 */
}
__attribute__((noinline)) void fn_0057d9a0(X86 *RECOMP_CTX c) {
    {   /* 0057d9a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d9a2 PUSH 0x981c13 */
        uint32_t v_ = 0x981c13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057d9a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057d9ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057d9ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0057d9b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d9b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057d9b7 MOV ESI,ECX */
    {   /* 0057d9b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0057d9ba MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0057d9be XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0057d9c0 LEA ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0057d9c3 MOV dword ptr [ESP + 0x14],EAX */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0057d9c7 MOV dword ptr [ECX],EAX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0057d9c9 MOV word ptr [ECX + 0x4],AX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0057d9cd MOV word ptr [ECX + 0x6],AX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0057d9d1 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0057d9d5 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0057d9d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d9da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 0057d9db MOV byte ptr [ESP + 0x1c],0x1 */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0057d9e0 MOV dword ptr [ESI],EDX */
    {   /* 0057d9e2 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d9e7u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57d9e2u; recomp_jump(c, 0x57d9e7u); return;
}
__attribute__((noinline)) void fn_0057d9e7(X86 *RECOMP_CTX c) {
    {   /* 0057d9e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057d9e8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57d9edu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57d9e8u; recomp_jump(c, 0x57d9edu); return;
}
__attribute__((noinline)) void fn_0057d9ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057d9ed MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0057d9f1 ADD ESP,0x4 */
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
    {   /* 0057d9f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0057d9f5 MOV EAX,ESI */
    {   /* 0057d9f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057d9f8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057d9ff ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057da02 RET 0xc */
}
__attribute__((noinline)) void fn_0057da10(X86 *RECOMP_CTX c) {
    {   /* 0057da10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057da12 PUSH 0x981ccb */
        uint32_t v_ = 0x981ccbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057da17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057da1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057da1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057da25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057da26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057da27 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x8u);  /* 0057da29 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057da2c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0057da2e MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0057da32 MOV dword ptr [ECX],EAX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0057da34 MOV word ptr [ECX + 0x4],AX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0057da38 MOV word ptr [ECX + 0x6],AX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0057da3c MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0057da40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0057da41 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0057da45 MOV EAX,dword ptr [ESP + 0x24] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0057da49 MOV dword ptr [ESI],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0057da4b MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0057da4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0057da50 MOV dword ptr [ESI + 0x4],EDX */
    {   /* 0057da53 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57da58u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57da53u; recomp_jump(c, 0x57da58u); return;
}
__attribute__((noinline)) void fn_0057da58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0057da58 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0057da5c MOV EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0057da60 MOV dword ptr [ESI + 0x10],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057da63 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 0057da67 MOV dword ptr [ESI + 0x14],EDX */
    c->r[0] = c->r[6];  /* 0057da6a MOV EAX,ESI */
    {   /* 0057da6c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057da6d MOV dword ptr FS:[0x0],ECX */
    {   /* 0057da74 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0057da77 RET 0x14 */
}
__attribute__((noinline)) void fn_0057da80(X86 *RECOMP_CTX c) {
    {   /* 0057da80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057da82 PUSH 0x981c33 */
        uint32_t v_ = 0x981c33u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057da87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057da8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057da8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057da95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057da96 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057da98 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057da99 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0057da9b MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0057da9f MOV dword ptr [ESI],EAX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0057daa1 MOV word ptr [ESI + 0x4],AX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0057daa5 MOV word ptr [ESI + 0x6],AX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0057daa9 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0057daad MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0057dab0 MOV dword ptr [ESI + 0x10],EAX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0057dab3 MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(0xa266b4u));  /* 0057dab6 MOV dword ptr [ESI + 0xc],0xa266b4 */
    {   /* 0057dabd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0057dabe MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0057dac2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0057dac3 MOV byte ptr [ESP + 0x18],0x1 */
    {   /* 0057dac8 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dacdu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57dac8u; recomp_jump(c, 0x57dacdu); return;
}
__attribute__((noinline)) void fn_0057dacd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057dacd MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0057dad1 MOV dword ptr [ESI + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057dad4 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0057dad8 MOV EAX,ESI */
    {   /* 0057dada POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057dadb MOV dword ptr FS:[0x0],ECX */
    {   /* 0057dae2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057dae5 RET 0x8 */
}
__attribute__((noinline)) void fn_0057daf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0057daf0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057daf6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057daf8 PUSH 0x981c48 */
        uint32_t v_ = 0x981c48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dafd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057dafe MOV dword ptr FS:[0x0],ESP */
    {   /* 0057db05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0057db06 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0057db0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db0c ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 0057db0f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0057db10 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0057db18 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57db1du);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57db18u; recomp_jump(c, 0x57db1du); return;
}
__attribute__((noinline)) void fn_0057db1d(X86 *RECOMP_CTX c) {
    {   /* 0057db1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db1e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57db23u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57db1eu; recomp_jump(c, 0x57db23u); return;
}
__attribute__((noinline)) void fn_0057db23(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057db23 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0057db27 ADD ESP,0x4 */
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
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057db2a MOV dword ptr FS:[0x0],ECX */
    {   /* 0057db31 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057db32 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057db35 RET 0x8 */
}
__attribute__((noinline)) void fn_0057db40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0057db40 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057db46 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db48 PUSH 0x981c76 */
        uint32_t v_ = 0x981c76u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057db4e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057db55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0057db57 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0057db5b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57db5du; recomp_jump(c, 0x57dc3eu); return; }  /* 0057db5d JE 0x57dc3e */
    c->eip = 0x57db5du; recomp_jump(c, 0x57db63u); return;
}
__attribute__((noinline)) void fn_0057db63(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0057db63 MOV AL,byte ptr [EDI] */
    {   /* 0057db65 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57db67u; recomp_jump(c, 0x57dc3eu); return; }  /* 0057db67 JE 0x57dc3e */
    c->eip = 0x57db67u; recomp_jump(c, 0x57db6du); return;
}
__attribute__((noinline)) void fn_0057db6d(X86 *RECOMP_CTX c) {
    {   /* 0057db6d CMP AL,0x26 */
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
    if (!c->eflags_zf) { c->eip = 0x57db6fu; recomp_jump(c, 0x57dba3u); return; }  /* 0057db6f JNE 0x57dba3 */
    c->eip = 0x57db6fu; recomp_jump(c, 0x57db71u); return;
}
__attribute__((noinline)) void fn_0057db71(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1bu;  /* 0057db71 MOV ESI,0x1b */
    c->eip = 0x57db71u; recomp_jump(c, 0x57db76u); return;
}
__attribute__((noinline)) void fn_0057db76(X86 *RECOMP_CTX c) {
    {   /* 0057db76 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db78 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57db7du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57db78u; recomp_jump(c, 0x57db7du); return;
}
__attribute__((noinline)) void fn_0057db7d(X86 *RECOMP_CTX c) {
    {   /* 0057db7d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0057db80 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0057db84 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 0057db86 MOV dword ptr [ESP + 0x10],0x1 */
    if (c->eflags_zf) { c->eip = 0x57db8eu; recomp_jump(c, 0x57dc1bu); return; }  /* 0057db8e JE 0x57dc1b */
    c->eip = 0x57db8eu; recomp_jump(c, 0x57db94u); return;
}
__attribute__((noinline)) void fn_0057db94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057db94 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0057db98 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057db99 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057db9a MOV ECX,EAX */
    {   /* 0057db9c CALL 0x57d940 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dba1u);
        recomp_call(c, 0x57d940u);
    }
    c->eip = 0x57db9cu; recomp_jump(c, 0x57dba1u); return;
}
__attribute__((noinline)) void fn_0057dba1(X86 *RECOMP_CTX c) {
    c->eip = 0x57dba1u; recomp_jump(c, 0x57dc1du); return;  /* 0057dba1 JMP 0x57dc1d */
}
__attribute__((noinline)) void fn_0057dba3(X86 *RECOMP_CTX c) {
    {   /* 0057dba3 CMP AL,0x5f */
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
    if (c->eflags_zf) { c->eip = 0x57dba5u; recomp_jump(c, 0x57dbc2u); return; }  /* 0057dba5 JE 0x57dbc2 */
    c->eip = 0x57dba5u; recomp_jump(c, 0x57dba7u); return;
}
__attribute__((noinline)) void fn_0057dba7(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0057dba7 MOVSX ESI,AL */
    {   /* 0057dbaa SUB ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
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
    {   /* 0057dbad CMP ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x57dbb0u; recomp_jump(c, 0x57dbb5u); return; }  /* 0057dbb0 JLE 0x57dbb5 */
    c->eip = 0x57dbb0u; recomp_jump(c, 0x57dbb2u); return;
}
__attribute__((noinline)) void fn_0057dbb2(X86 *RECOMP_CTX c) {
    {   /* 0057dbb2 SUB ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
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
    c->eip = 0x57dbb2u; recomp_jump(c, 0x57dbb5u); return;
}
__attribute__((noinline)) void fn_0057dbb5(X86 *RECOMP_CTX c) {
    {   /* 0057dbb5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57dbb7u; recomp_jump(c, 0x57dbbeu); return; }  /* 0057dbb7 JL 0x57dbbe */
    c->eip = 0x57dbb7u; recomp_jump(c, 0x57dbb9u); return;
}
__attribute__((noinline)) void fn_0057dbb9(X86 *RECOMP_CTX c) {
    {   /* 0057dbb9 CMP ESI,0x1a */
        uint32_t a_ = c->r[6], b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x57dbbcu; recomp_jump(c, 0x57db76u); return; }  /* 0057dbbc JLE 0x57db76 */
    c->eip = 0x57dbbcu; recomp_jump(c, 0x57dbbeu); return;
}
__attribute__((noinline)) void fn_0057dbbe(X86 *RECOMP_CTX c) {
    {   /* 0057dbbe XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57dbc0u; recomp_jump(c, 0x57db76u); return;  /* 0057dbc0 JMP 0x57db76 */
}
__attribute__((noinline)) void fn_0057dbc2(X86 *RECOMP_CTX c) {
    {   /* 0057dbc2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dbc4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dbc9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57dbc4u; recomp_jump(c, 0x57dbc9u); return;
}
__attribute__((noinline)) void fn_0057dbc9(X86 *RECOMP_CTX c) {
    {   /* 0057dbc9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0057dbcc MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0057dbd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0057dbd2 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x57dbdau; recomp_jump(c, 0x57dbebu); return; }  /* 0057dbda JE 0x57dbeb */
    c->eip = 0x57dbdau; recomp_jump(c, 0x57dbdcu); return;
}
__attribute__((noinline)) void fn_0057dbdc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057dbdc MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0057dbe0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dbe1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057dbe2 MOV ECX,EAX */
    {   /* 0057dbe4 CALL 0x57d940 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dbe9u);
        recomp_call(c, 0x57d940u);
    }
    c->eip = 0x57dbe4u; recomp_jump(c, 0x57dbe9u); return;
}
__attribute__((noinline)) void fn_0057dbe9(X86 *RECOMP_CTX c) {
    c->eip = 0x57dbe9u; recomp_jump(c, 0x57dbedu); return;  /* 0057dbe9 JMP 0x57dbed */
}
__attribute__((noinline)) void fn_0057dbeb(X86 *RECOMP_CTX c) {
    {   /* 0057dbeb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57dbebu; recomp_jump(c, 0x57dbedu); return;
}
__attribute__((noinline)) void fn_0057dbed(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0057dbed LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0057dbf1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xabf094u;  /* 0057dbf2 MOV ECX,0xabf094 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0057dbf7 MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0057dbff MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0057dc03 CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dc08u);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x57dc03u; recomp_jump(c, 0x57dc08u); return;
}
__attribute__((noinline)) void fn_0057dc08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057dc08 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057dc0c MOV dword ptr FS:[0x0],ECX */
    {   /* 0057dc13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057dc14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057dc15 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057dc18 RET 0x8 */
}
__attribute__((noinline)) void fn_0057dc1b(X86 *RECOMP_CTX c) {
    {   /* 0057dc1b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57dc1bu; recomp_jump(c, 0x57dc1du); return;
}
__attribute__((noinline)) void fn_0057dc1d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0057dc1d MOV ECX,ESI */
    c->r[2] = (c->r[4] + 0x1cu);  /* 0057dc1f LEA EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0057dc23 SHL ECX,0x4 */
    {   /* 0057dc26 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc27 ADD ECX,0xae2160 */
        uint32_t a_ = c->r[1], b_ = 0xae2160u;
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0057dc2d MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0057dc35 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0057dc39 CALL 0x567b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dc3eu);
        recomp_call(c, 0x567b50u);
    }
    c->eip = 0x57dc39u; recomp_jump(c, 0x57dc3eu); return;
}
__attribute__((noinline)) void fn_0057dc3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057dc3e MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0057dc42 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057dc43 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057dc4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057dc4b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057dc4e RET 0x8 */
}
__attribute__((noinline)) void fn_0057dc60(X86 *RECOMP_CTX c) {
    {   /* 0057dc60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc61 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc63 PUSH 0xa26fd8 */
        uint32_t v_ = 0xa26fd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057dc68 MOV ESI,ECX */
    {   /* 0057dc6a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dc6fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dc6au; recomp_jump(c, 0x57dc6fu); return;
}
__attribute__((noinline)) void fn_0057dc6f(X86 *RECOMP_CTX c) {
    {   /* 0057dc6f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc71 PUSH 0xa26fd0 */
        uint32_t v_ = 0xa26fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dc76 MOV ECX,ESI */
    {   /* 0057dc78 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dc7du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dc78u; recomp_jump(c, 0x57dc7du); return;
}
__attribute__((noinline)) void fn_0057dc7d(X86 *RECOMP_CTX c) {
    {   /* 0057dc7d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc7f PUSH 0xa26fc8 */
        uint32_t v_ = 0xa26fc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dc84 MOV ECX,ESI */
    {   /* 0057dc86 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dc8bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dc86u; recomp_jump(c, 0x57dc8bu); return;
}
__attribute__((noinline)) void fn_0057dc8b(X86 *RECOMP_CTX c) {
    {   /* 0057dc8b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc8d PUSH 0xa26fc0 */
        uint32_t v_ = 0xa26fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dc92 MOV ECX,ESI */
    {   /* 0057dc94 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dc99u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dc94u; recomp_jump(c, 0x57dc99u); return;
}
__attribute__((noinline)) void fn_0057dc99(X86 *RECOMP_CTX c) {
    {   /* 0057dc99 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dc9b PUSH 0xa26fb4 */
        uint32_t v_ = 0xa26fb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dca0 MOV ECX,ESI */
    {   /* 0057dca2 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dca7u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dca2u; recomp_jump(c, 0x57dca7u); return;
}
__attribute__((noinline)) void fn_0057dca7(X86 *RECOMP_CTX c) {
    {   /* 0057dca7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dca9 PUSH 0xa26fac */
        uint32_t v_ = 0xa26facu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dcae MOV ECX,ESI */
    {   /* 0057dcb0 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dcb5u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dcb0u; recomp_jump(c, 0x57dcb5u); return;
}
__attribute__((noinline)) void fn_0057dcb5(X86 *RECOMP_CTX c) {
    {   /* 0057dcb5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dcb7 PUSH 0xa26fa4 */
        uint32_t v_ = 0xa26fa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dcbc MOV ECX,ESI */
    {   /* 0057dcbe CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dcc3u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dcbeu; recomp_jump(c, 0x57dcc3u); return;
}
__attribute__((noinline)) void fn_0057dcc3(X86 *RECOMP_CTX c) {
    {   /* 0057dcc3 PUSH 0x65 */
        uint32_t v_ = 0x65u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dcc5 PUSH 0xa26f94 */
        uint32_t v_ = 0xa26f94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dcca MOV ECX,ESI */
    {   /* 0057dccc CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dcd1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dcccu; recomp_jump(c, 0x57dcd1u); return;
}
__attribute__((noinline)) void fn_0057dcd1(X86 *RECOMP_CTX c) {
    {   /* 0057dcd1 PUSH 0x66 */
        uint32_t v_ = 0x66u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dcd3 PUSH 0xa26f84 */
        uint32_t v_ = 0xa26f84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dcd8 MOV ECX,ESI */
    {   /* 0057dcda CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dcdfu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dcdau; recomp_jump(c, 0x57dcdfu); return;
}
__attribute__((noinline)) void fn_0057dcdf(X86 *RECOMP_CTX c) {
    {   /* 0057dcdf PUSH 0x1778 */
        uint32_t v_ = 0x1778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dce4 PUSH 0xa26f70 */
        uint32_t v_ = 0xa26f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dce9 MOV ECX,ESI */
    {   /* 0057dceb CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dcf0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dcebu; recomp_jump(c, 0x57dcf0u); return;
}
__attribute__((noinline)) void fn_0057dcf0(X86 *RECOMP_CTX c) {
    {   /* 0057dcf0 PUSH 0x67 */
        uint32_t v_ = 0x67u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dcf2 PUSH 0xa26f60 */
        uint32_t v_ = 0xa26f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dcf7 MOV ECX,ESI */
    {   /* 0057dcf9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dcfeu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dcf9u; recomp_jump(c, 0x57dcfeu); return;
}
__attribute__((noinline)) void fn_0057dcfe(X86 *RECOMP_CTX c) {
    {   /* 0057dcfe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd00 PUSH 0xa26f58 */
        uint32_t v_ = 0xa26f58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd05 MOV ECX,ESI */
    {   /* 0057dd07 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd0cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd07u; recomp_jump(c, 0x57dd0cu); return;
}
__attribute__((noinline)) void fn_0057dd0c(X86 *RECOMP_CTX c) {
    {   /* 0057dd0c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd0e PUSH 0xa26f50 */
        uint32_t v_ = 0xa26f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd13 MOV ECX,ESI */
    {   /* 0057dd15 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd1au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd15u; recomp_jump(c, 0x57dd1au); return;
}
__attribute__((noinline)) void fn_0057dd1a(X86 *RECOMP_CTX c) {
    {   /* 0057dd1a PUSH 0x68 */
        uint32_t v_ = 0x68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd1c PUSH 0xa26f48 */
        uint32_t v_ = 0xa26f48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd21 MOV ECX,ESI */
    {   /* 0057dd23 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd28u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd23u; recomp_jump(c, 0x57dd28u); return;
}
__attribute__((noinline)) void fn_0057dd28(X86 *RECOMP_CTX c) {
    {   /* 0057dd28 PUSH 0x69 */
        uint32_t v_ = 0x69u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd2a PUSH 0xa26f40 */
        uint32_t v_ = 0xa26f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd2f MOV ECX,ESI */
    {   /* 0057dd31 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd36u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd31u; recomp_jump(c, 0x57dd36u); return;
}
__attribute__((noinline)) void fn_0057dd36(X86 *RECOMP_CTX c) {
    {   /* 0057dd36 PUSH 0x6a */
        uint32_t v_ = 0x6au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd38 PUSH 0xa26f38 */
        uint32_t v_ = 0xa26f38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd3d MOV ECX,ESI */
    {   /* 0057dd3f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd44u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd3fu; recomp_jump(c, 0x57dd44u); return;
}
__attribute__((noinline)) void fn_0057dd44(X86 *RECOMP_CTX c) {
    {   /* 0057dd44 PUSH 0x6b */
        uint32_t v_ = 0x6bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd46 PUSH 0xa26f30 */
        uint32_t v_ = 0xa26f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd4b MOV ECX,ESI */
    {   /* 0057dd4d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd52u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd4du; recomp_jump(c, 0x57dd52u); return;
}
__attribute__((noinline)) void fn_0057dd52(X86 *RECOMP_CTX c) {
    {   /* 0057dd52 PUSH 0x6c */
        uint32_t v_ = 0x6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd54 PUSH 0xa26f28 */
        uint32_t v_ = 0xa26f28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd59 MOV ECX,ESI */
    {   /* 0057dd5b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd60u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd5bu; recomp_jump(c, 0x57dd60u); return;
}
__attribute__((noinline)) void fn_0057dd60(X86 *RECOMP_CTX c) {
    {   /* 0057dd60 PUSH 0x6d */
        uint32_t v_ = 0x6du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd62 PUSH 0xa26f20 */
        uint32_t v_ = 0xa26f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd67 MOV ECX,ESI */
    {   /* 0057dd69 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd6eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd69u; recomp_jump(c, 0x57dd6eu); return;
}
__attribute__((noinline)) void fn_0057dd6e(X86 *RECOMP_CTX c) {
    {   /* 0057dd6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd70 PUSH 0xa26f14 */
        uint32_t v_ = 0xa26f14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd75 MOV ECX,ESI */
    {   /* 0057dd77 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd7cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd77u; recomp_jump(c, 0x57dd7cu); return;
}
__attribute__((noinline)) void fn_0057dd7c(X86 *RECOMP_CTX c) {
    {   /* 0057dd7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd7e PUSH 0xa26f08 */
        uint32_t v_ = 0xa26f08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd83 MOV ECX,ESI */
    {   /* 0057dd85 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd8au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd85u; recomp_jump(c, 0x57dd8au); return;
}
__attribute__((noinline)) void fn_0057dd8a(X86 *RECOMP_CTX c) {
    {   /* 0057dd8a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd8c PUSH 0xa26efc */
        uint32_t v_ = 0xa26efcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd91 MOV ECX,ESI */
    {   /* 0057dd93 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dd98u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dd93u; recomp_jump(c, 0x57dd98u); return;
}
__attribute__((noinline)) void fn_0057dd98(X86 *RECOMP_CTX c) {
    {   /* 0057dd98 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dd9a PUSH 0xa26ef0 */
        uint32_t v_ = 0xa26ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dd9f MOV ECX,ESI */
    {   /* 0057dda1 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dda6u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dda1u; recomp_jump(c, 0x57dda6u); return;
}
__attribute__((noinline)) void fn_0057dda6(X86 *RECOMP_CTX c) {
    {   /* 0057dda6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dda8 PUSH 0xa26ee4 */
        uint32_t v_ = 0xa26ee4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ddad MOV ECX,ESI */
    {   /* 0057ddaf CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ddb4u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ddafu; recomp_jump(c, 0x57ddb4u); return;
}
__attribute__((noinline)) void fn_0057ddb4(X86 *RECOMP_CTX c) {
    {   /* 0057ddb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ddb6 PUSH 0xa26ed8 */
        uint32_t v_ = 0xa26ed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ddbb MOV ECX,ESI */
    {   /* 0057ddbd CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ddc2u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ddbdu; recomp_jump(c, 0x57ddc2u); return;
}
__attribute__((noinline)) void fn_0057ddc2(X86 *RECOMP_CTX c) {
    {   /* 0057ddc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ddc4 PUSH 0xa26ecc */
        uint32_t v_ = 0xa26eccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ddc9 MOV ECX,ESI */
    {   /* 0057ddcb CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ddd0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ddcbu; recomp_jump(c, 0x57ddd0u); return;
}
__attribute__((noinline)) void fn_0057ddd0(X86 *RECOMP_CTX c) {
    {   /* 0057ddd0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ddd2 PUSH 0xa26ec0 */
        uint32_t v_ = 0xa26ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ddd7 MOV ECX,ESI */
    {   /* 0057ddd9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dddeu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ddd9u; recomp_jump(c, 0x57dddeu); return;
}
__attribute__((noinline)) void fn_0057ddde(X86 *RECOMP_CTX c) {
    {   /* 0057ddde PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dde0 PUSH 0xa26eb4 */
        uint32_t v_ = 0xa26eb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dde5 MOV ECX,ESI */
    {   /* 0057dde7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ddecu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dde7u; recomp_jump(c, 0x57ddecu); return;
}
__attribute__((noinline)) void fn_0057ddec(X86 *RECOMP_CTX c) {
    {   /* 0057ddec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ddee PUSH 0xa26ea8 */
        uint32_t v_ = 0xa26ea8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ddf3 MOV ECX,ESI */
    {   /* 0057ddf5 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ddfau);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ddf5u; recomp_jump(c, 0x57ddfau); return;
}
__attribute__((noinline)) void fn_0057ddfa(X86 *RECOMP_CTX c) {
    {   /* 0057ddfa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ddfc PUSH 0xa26e9c */
        uint32_t v_ = 0xa26e9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de01 MOV ECX,ESI */
    {   /* 0057de03 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de08u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de03u; recomp_jump(c, 0x57de08u); return;
}
__attribute__((noinline)) void fn_0057de08(X86 *RECOMP_CTX c) {
    {   /* 0057de08 PUSH 0x386 */
        uint32_t v_ = 0x386u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de0d PUSH 0xa26e94 */
        uint32_t v_ = 0xa26e94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de12 MOV ECX,ESI */
    {   /* 0057de14 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de19u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de14u; recomp_jump(c, 0x57de19u); return;
}
__attribute__((noinline)) void fn_0057de19(X86 *RECOMP_CTX c) {
    {   /* 0057de19 PUSH 0x389 */
        uint32_t v_ = 0x389u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de1e PUSH 0xa26e8c */
        uint32_t v_ = 0xa26e8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de23 MOV ECX,ESI */
    {   /* 0057de25 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de2au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de25u; recomp_jump(c, 0x57de2au); return;
}
__attribute__((noinline)) void fn_0057de2a(X86 *RECOMP_CTX c) {
    {   /* 0057de2a PUSH 0x388 */
        uint32_t v_ = 0x388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de2f PUSH 0xa26e88 */
        uint32_t v_ = 0xa26e88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de34 MOV ECX,ESI */
    {   /* 0057de36 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de3bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de36u; recomp_jump(c, 0x57de3bu); return;
}
__attribute__((noinline)) void fn_0057de3b(X86 *RECOMP_CTX c) {
    {   /* 0057de3b PUSH 0x388 */
        uint32_t v_ = 0x388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de40 PUSH 0xa26e84 */
        uint32_t v_ = 0xa26e84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de45 MOV ECX,ESI */
    {   /* 0057de47 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de4cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de47u; recomp_jump(c, 0x57de4cu); return;
}
__attribute__((noinline)) void fn_0057de4c(X86 *RECOMP_CTX c) {
    {   /* 0057de4c PUSH 0x385 */
        uint32_t v_ = 0x385u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de51 PUSH 0xa26e7c */
        uint32_t v_ = 0xa26e7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de56 MOV ECX,ESI */
    {   /* 0057de58 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de5du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de58u; recomp_jump(c, 0x57de5du); return;
}
__attribute__((noinline)) void fn_0057de5d(X86 *RECOMP_CTX c) {
    {   /* 0057de5d PUSH 0x3e7 */
        uint32_t v_ = 0x3e7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de62 PUSH 0xa26e70 */
        uint32_t v_ = 0xa26e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de67 MOV ECX,ESI */
    {   /* 0057de69 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de6eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de69u; recomp_jump(c, 0x57de6eu); return;
}
__attribute__((noinline)) void fn_0057de6e(X86 *RECOMP_CTX c) {
    {   /* 0057de6e PUSH 0x387 */
        uint32_t v_ = 0x387u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de73 PUSH 0xa26e68 */
        uint32_t v_ = 0xa26e68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de78 MOV ECX,ESI */
    {   /* 0057de7a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de7fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de7au; recomp_jump(c, 0x57de7fu); return;
}
__attribute__((noinline)) void fn_0057de7f(X86 *RECOMP_CTX c) {
    {   /* 0057de7f PUSH 0x38b */
        uint32_t v_ = 0x38bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de84 PUSH 0xa26e60 */
        uint32_t v_ = 0xa26e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de89 MOV ECX,ESI */
    {   /* 0057de8b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57de90u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de8bu; recomp_jump(c, 0x57de90u); return;
}
__attribute__((noinline)) void fn_0057de90(X86 *RECOMP_CTX c) {
    {   /* 0057de90 PUSH 0x3f9 */
        uint32_t v_ = 0x3f9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057de95 PUSH 0xa26e54 */
        uint32_t v_ = 0xa26e54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057de9a MOV ECX,ESI */
    {   /* 0057de9c CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dea1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57de9cu; recomp_jump(c, 0x57dea1u); return;
}
__attribute__((noinline)) void fn_0057dea1(X86 *RECOMP_CTX c) {
    {   /* 0057dea1 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dea6 PUSH 0xa26e48 */
        uint32_t v_ = 0xa26e48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057deab MOV ECX,ESI */
    {   /* 0057dead CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57deb2u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57deadu; recomp_jump(c, 0x57deb2u); return;
}
__attribute__((noinline)) void fn_0057deb2(X86 *RECOMP_CTX c) {
    {   /* 0057deb2 PUSH 0x418 */
        uint32_t v_ = 0x418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057deb7 PUSH 0xa26e34 */
        uint32_t v_ = 0xa26e34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057debc MOV ECX,ESI */
    {   /* 0057debe CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dec3u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57debeu; recomp_jump(c, 0x57dec3u); return;
}
__attribute__((noinline)) void fn_0057dec3(X86 *RECOMP_CTX c) {
    {   /* 0057dec3 PUSH 0x3f0 */
        uint32_t v_ = 0x3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dec8 PUSH 0xa26e24 */
        uint32_t v_ = 0xa26e24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057decd MOV ECX,ESI */
    {   /* 0057decf CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ded4u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57decfu; recomp_jump(c, 0x57ded4u); return;
}
__attribute__((noinline)) void fn_0057ded4(X86 *RECOMP_CTX c) {
    {   /* 0057ded4 PUSH 0x3fd */
        uint32_t v_ = 0x3fdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ded9 PUSH 0xa26e14 */
        uint32_t v_ = 0xa26e14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dede MOV ECX,ESI */
    {   /* 0057dee0 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dee5u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dee0u; recomp_jump(c, 0x57dee5u); return;
}
__attribute__((noinline)) void fn_0057dee5(X86 *RECOMP_CTX c) {
    {   /* 0057dee5 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057deea PUSH 0xa26e04 */
        uint32_t v_ = 0xa26e04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057deef MOV ECX,ESI */
    {   /* 0057def1 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57def6u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57def1u; recomp_jump(c, 0x57def6u); return;
}
__attribute__((noinline)) void fn_0057def6(X86 *RECOMP_CTX c) {
    {   /* 0057def6 PUSH 0x3fc */
        uint32_t v_ = 0x3fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057defb PUSH 0xa26df4 */
        uint32_t v_ = 0xa26df4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df00 MOV ECX,ESI */
    {   /* 0057df02 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df07u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df02u; recomp_jump(c, 0x57df07u); return;
}
__attribute__((noinline)) void fn_0057df07(X86 *RECOMP_CTX c) {
    {   /* 0057df07 PUSH 0x3f3 */
        uint32_t v_ = 0x3f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df0c PUSH 0xa26de4 */
        uint32_t v_ = 0xa26de4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df11 MOV ECX,ESI */
    {   /* 0057df13 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df18u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df13u; recomp_jump(c, 0x57df18u); return;
}
__attribute__((noinline)) void fn_0057df18(X86 *RECOMP_CTX c) {
    {   /* 0057df18 PUSH 0x3ed */
        uint32_t v_ = 0x3edu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df1d PUSH 0xa26dd4 */
        uint32_t v_ = 0xa26dd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df22 MOV ECX,ESI */
    {   /* 0057df24 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df29u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df24u; recomp_jump(c, 0x57df29u); return;
}
__attribute__((noinline)) void fn_0057df29(X86 *RECOMP_CTX c) {
    {   /* 0057df29 PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df2e PUSH 0xa26dc4 */
        uint32_t v_ = 0xa26dc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df33 MOV ECX,ESI */
    {   /* 0057df35 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df3au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df35u; recomp_jump(c, 0x57df3au); return;
}
__attribute__((noinline)) void fn_0057df3a(X86 *RECOMP_CTX c) {
    {   /* 0057df3a PUSH 0x3ee */
        uint32_t v_ = 0x3eeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df3f PUSH 0xa26db4 */
        uint32_t v_ = 0xa26db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df44 MOV ECX,ESI */
    {   /* 0057df46 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df4bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df46u; recomp_jump(c, 0x57df4bu); return;
}
__attribute__((noinline)) void fn_0057df4b(X86 *RECOMP_CTX c) {
    {   /* 0057df4b PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df50 PUSH 0xa26da0 */
        uint32_t v_ = 0xa26da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df55 MOV ECX,ESI */
    {   /* 0057df57 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df5cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df57u; recomp_jump(c, 0x57df5cu); return;
}
__attribute__((noinline)) void fn_0057df5c(X86 *RECOMP_CTX c) {
    {   /* 0057df5c PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df61 PUSH 0xa26d90 */
        uint32_t v_ = 0xa26d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df66 MOV ECX,ESI */
    {   /* 0057df68 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df6du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df68u; recomp_jump(c, 0x57df6du); return;
}
__attribute__((noinline)) void fn_0057df6d(X86 *RECOMP_CTX c) {
    {   /* 0057df6d PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df72 PUSH 0xa26d80 */
        uint32_t v_ = 0xa26d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df77 MOV ECX,ESI */
    {   /* 0057df79 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df7eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df79u; recomp_jump(c, 0x57df7eu); return;
}
__attribute__((noinline)) void fn_0057df7e(X86 *RECOMP_CTX c) {
    {   /* 0057df7e PUSH 0x3f6 */
        uint32_t v_ = 0x3f6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df83 PUSH 0xa26d70 */
        uint32_t v_ = 0xa26d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df88 MOV ECX,ESI */
    {   /* 0057df8a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57df8fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df8au; recomp_jump(c, 0x57df8fu); return;
}
__attribute__((noinline)) void fn_0057df8f(X86 *RECOMP_CTX c) {
    {   /* 0057df8f PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057df94 PUSH 0xa26d64 */
        uint32_t v_ = 0xa26d64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057df99 MOV ECX,ESI */
    {   /* 0057df9b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dfa0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57df9bu; recomp_jump(c, 0x57dfa0u); return;
}
__attribute__((noinline)) void fn_0057dfa0(X86 *RECOMP_CTX c) {
    {   /* 0057dfa0 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dfa5 PUSH 0xa26d50 */
        uint32_t v_ = 0xa26d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dfaa MOV ECX,ESI */
    {   /* 0057dfac CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dfb1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dfacu; recomp_jump(c, 0x57dfb1u); return;
}
__attribute__((noinline)) void fn_0057dfb1(X86 *RECOMP_CTX c) {
    {   /* 0057dfb1 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dfb6 PUSH 0xa26d44 */
        uint32_t v_ = 0xa26d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dfbb MOV ECX,ESI */
    {   /* 0057dfbd CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dfc2u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dfbdu; recomp_jump(c, 0x57dfc2u); return;
}
__attribute__((noinline)) void fn_0057dfc2(X86 *RECOMP_CTX c) {
    {   /* 0057dfc2 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dfc7 PUSH 0xa26d34 */
        uint32_t v_ = 0xa26d34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dfcc MOV ECX,ESI */
    {   /* 0057dfce CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dfd3u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dfceu; recomp_jump(c, 0x57dfd3u); return;
}
__attribute__((noinline)) void fn_0057dfd3(X86 *RECOMP_CTX c) {
    {   /* 0057dfd3 PUSH 0x41b */
        uint32_t v_ = 0x41bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dfd8 PUSH 0xa26d24 */
        uint32_t v_ = 0xa26d24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dfdd MOV ECX,ESI */
    {   /* 0057dfdf CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dfe4u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dfdfu; recomp_jump(c, 0x57dfe4u); return;
}
__attribute__((noinline)) void fn_0057dfe4(X86 *RECOMP_CTX c) {
    {   /* 0057dfe4 PUSH 0x401 */
        uint32_t v_ = 0x401u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dfe9 PUSH 0xa26d14 */
        uint32_t v_ = 0xa26d14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dfee MOV ECX,ESI */
    {   /* 0057dff0 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57dff5u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57dff0u; recomp_jump(c, 0x57dff5u); return;
}
__attribute__((noinline)) void fn_0057dff5(X86 *RECOMP_CTX c) {
    {   /* 0057dff5 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057dffa PUSH 0xa26d04 */
        uint32_t v_ = 0xa26d04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057dfff MOV ECX,ESI */
    {   /* 0057e001 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e006u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e001u; recomp_jump(c, 0x57e006u); return;
}
__attribute__((noinline)) void fn_0057e006(X86 *RECOMP_CTX c) {
    {   /* 0057e006 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e00b PUSH 0xa26cf8 */
        uint32_t v_ = 0xa26cf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e010 MOV ECX,ESI */
    {   /* 0057e012 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e017u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e012u; recomp_jump(c, 0x57e017u); return;
}
__attribute__((noinline)) void fn_0057e017(X86 *RECOMP_CTX c) {
    {   /* 0057e017 PUSH 0x3f8 */
        uint32_t v_ = 0x3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e01c PUSH 0xa26ce8 */
        uint32_t v_ = 0xa26ce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e021 MOV ECX,ESI */
    {   /* 0057e023 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e028u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e023u; recomp_jump(c, 0x57e028u); return;
}
__attribute__((noinline)) void fn_0057e028(X86 *RECOMP_CTX c) {
    {   /* 0057e028 PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e02d PUSH 0xa26cd8 */
        uint32_t v_ = 0xa26cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e032 MOV ECX,ESI */
    {   /* 0057e034 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e039u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e034u; recomp_jump(c, 0x57e039u); return;
}
__attribute__((noinline)) void fn_0057e039(X86 *RECOMP_CTX c) {
    {   /* 0057e039 PUSH 0x3f4 */
        uint32_t v_ = 0x3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e03e PUSH 0xa26cc8 */
        uint32_t v_ = 0xa26cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e043 MOV ECX,ESI */
    {   /* 0057e045 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e04au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e045u; recomp_jump(c, 0x57e04au); return;
}
__attribute__((noinline)) void fn_0057e04a(X86 *RECOMP_CTX c) {
    {   /* 0057e04a PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e04f PUSH 0xa26cbc */
        uint32_t v_ = 0xa26cbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e054 MOV ECX,ESI */
    {   /* 0057e056 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e05bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e056u; recomp_jump(c, 0x57e05bu); return;
}
__attribute__((noinline)) void fn_0057e05b(X86 *RECOMP_CTX c) {
    {   /* 0057e05b PUSH 0x3fb */
        uint32_t v_ = 0x3fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e060 PUSH 0xa26ca8 */
        uint32_t v_ = 0xa26ca8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e065 MOV ECX,ESI */
    {   /* 0057e067 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e06cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e067u; recomp_jump(c, 0x57e06cu); return;
}
__attribute__((noinline)) void fn_0057e06c(X86 *RECOMP_CTX c) {
    {   /* 0057e06c PUSH 0x3fa */
        uint32_t v_ = 0x3fau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e071 PUSH 0xa26c9c */
        uint32_t v_ = 0xa26c9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e076 MOV ECX,ESI */
    {   /* 0057e078 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e07du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e078u; recomp_jump(c, 0x57e07du); return;
}
__attribute__((noinline)) void fn_0057e07d(X86 *RECOMP_CTX c) {
    {   /* 0057e07d PUSH 0x403 */
        uint32_t v_ = 0x403u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e082 PUSH 0xa26c8c */
        uint32_t v_ = 0xa26c8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e087 MOV ECX,ESI */
    {   /* 0057e089 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e08eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e089u; recomp_jump(c, 0x57e08eu); return;
}
__attribute__((noinline)) void fn_0057e08e(X86 *RECOMP_CTX c) {
    {   /* 0057e08e PUSH 0x404 */
        uint32_t v_ = 0x404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e093 PUSH 0xa26c7c */
        uint32_t v_ = 0xa26c7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e098 MOV ECX,ESI */
    {   /* 0057e09a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e09fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e09au; recomp_jump(c, 0x57e09fu); return;
}
__attribute__((noinline)) void fn_0057e09f(X86 *RECOMP_CTX c) {
    {   /* 0057e09f PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e0a4 PUSH 0xa26c6c */
        uint32_t v_ = 0xa26c6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e0a9 MOV ECX,ESI */
    {   /* 0057e0ab CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e0b0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e0abu; recomp_jump(c, 0x57e0b0u); return;
}
__attribute__((noinline)) void fn_0057e0b0(X86 *RECOMP_CTX c) {
    {   /* 0057e0b0 PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e0b5 PUSH 0xa26c60 */
        uint32_t v_ = 0xa26c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e0ba MOV ECX,ESI */
    {   /* 0057e0bc CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e0c1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e0bcu; recomp_jump(c, 0x57e0c1u); return;
}
__attribute__((noinline)) void fn_0057e0c1(X86 *RECOMP_CTX c) {
    {   /* 0057e0c1 PUSH 0x408 */
        uint32_t v_ = 0x408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e0c6 PUSH 0xa26c50 */
        uint32_t v_ = 0xa26c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e0cb MOV ECX,ESI */
    {   /* 0057e0cd CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e0d2u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e0cdu; recomp_jump(c, 0x57e0d2u); return;
}
__attribute__((noinline)) void fn_0057e0d2(X86 *RECOMP_CTX c) {
    {   /* 0057e0d2 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e0d7 PUSH 0xa26c3c */
        uint32_t v_ = 0xa26c3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e0dc MOV ECX,ESI */
    {   /* 0057e0de CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e0e3u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e0deu; recomp_jump(c, 0x57e0e3u); return;
}
__attribute__((noinline)) void fn_0057e0e3(X86 *RECOMP_CTX c) {
    {   /* 0057e0e3 PUSH 0x40b */
        uint32_t v_ = 0x40bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e0e8 PUSH 0xa26c2c */
        uint32_t v_ = 0xa26c2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e0ed MOV ECX,ESI */
    {   /* 0057e0ef CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e0f4u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e0efu; recomp_jump(c, 0x57e0f4u); return;
}
__attribute__((noinline)) void fn_0057e0f4(X86 *RECOMP_CTX c) {
    {   /* 0057e0f4 PUSH 0x419 */
        uint32_t v_ = 0x419u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e0f9 PUSH 0xa26c1c */
        uint32_t v_ = 0xa26c1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e0fe MOV ECX,ESI */
    {   /* 0057e100 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e105u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e100u; recomp_jump(c, 0x57e105u); return;
}
__attribute__((noinline)) void fn_0057e105(X86 *RECOMP_CTX c) {
    {   /* 0057e105 PUSH 0x40d */
        uint32_t v_ = 0x40du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e10a PUSH 0xa26c08 */
        uint32_t v_ = 0xa26c08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e10f MOV ECX,ESI */
    {   /* 0057e111 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e116u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e111u; recomp_jump(c, 0x57e116u); return;
}
__attribute__((noinline)) void fn_0057e116(X86 *RECOMP_CTX c) {
    {   /* 0057e116 PUSH 0x40e */
        uint32_t v_ = 0x40eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e11b PUSH 0xa26bfc */
        uint32_t v_ = 0xa26bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e120 MOV ECX,ESI */
    {   /* 0057e122 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e127u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e122u; recomp_jump(c, 0x57e127u); return;
}
__attribute__((noinline)) void fn_0057e127(X86 *RECOMP_CTX c) {
    {   /* 0057e127 PUSH 0x40f */
        uint32_t v_ = 0x40fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e12c PUSH 0xa26bf0 */
        uint32_t v_ = 0xa26bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e131 MOV ECX,ESI */
    {   /* 0057e133 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e138u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e133u; recomp_jump(c, 0x57e138u); return;
}
__attribute__((noinline)) void fn_0057e138(X86 *RECOMP_CTX c) {
    {   /* 0057e138 PUSH 0x410 */
        uint32_t v_ = 0x410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e13d PUSH 0xa26be0 */
        uint32_t v_ = 0xa26be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e142 MOV ECX,ESI */
    {   /* 0057e144 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e149u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e144u; recomp_jump(c, 0x57e149u); return;
}
__attribute__((noinline)) void fn_0057e149(X86 *RECOMP_CTX c) {
    {   /* 0057e149 PUSH 0x412 */
        uint32_t v_ = 0x412u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e14e PUSH 0xa26bcc */
        uint32_t v_ = 0xa26bccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e153 MOV ECX,ESI */
    {   /* 0057e155 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e15au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e155u; recomp_jump(c, 0x57e15au); return;
}
__attribute__((noinline)) void fn_0057e15a(X86 *RECOMP_CTX c) {
    {   /* 0057e15a PUSH 0x411 */
        uint32_t v_ = 0x411u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e15f PUSH 0xa26bb8 */
        uint32_t v_ = 0xa26bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e164 MOV ECX,ESI */
    {   /* 0057e166 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e16bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e166u; recomp_jump(c, 0x57e16bu); return;
}
__attribute__((noinline)) void fn_0057e16b(X86 *RECOMP_CTX c) {
    {   /* 0057e16b PUSH 0x413 */
        uint32_t v_ = 0x413u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e170 PUSH 0xa26ba4 */
        uint32_t v_ = 0xa26ba4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e175 MOV ECX,ESI */
    {   /* 0057e177 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e17cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e177u; recomp_jump(c, 0x57e17cu); return;
}
__attribute__((noinline)) void fn_0057e17c(X86 *RECOMP_CTX c) {
    {   /* 0057e17c PUSH 0x414 */
        uint32_t v_ = 0x414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e181 PUSH 0xa26b98 */
        uint32_t v_ = 0xa26b98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e186 MOV ECX,ESI */
    {   /* 0057e188 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e18du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e188u; recomp_jump(c, 0x57e18du); return;
}
__attribute__((noinline)) void fn_0057e18d(X86 *RECOMP_CTX c) {
    {   /* 0057e18d PUSH 0x415 */
        uint32_t v_ = 0x415u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e192 PUSH 0xa26b88 */
        uint32_t v_ = 0xa26b88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e197 MOV ECX,ESI */
    {   /* 0057e199 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e19eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e199u; recomp_jump(c, 0x57e19eu); return;
}
__attribute__((noinline)) void fn_0057e19e(X86 *RECOMP_CTX c) {
    {   /* 0057e19e PUSH 0x416 */
        uint32_t v_ = 0x416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e1a3 PUSH 0xa26b78 */
        uint32_t v_ = 0xa26b78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e1a8 MOV ECX,ESI */
    {   /* 0057e1aa CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e1afu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e1aau; recomp_jump(c, 0x57e1afu); return;
}
__attribute__((noinline)) void fn_0057e1af(X86 *RECOMP_CTX c) {
    {   /* 0057e1af PUSH 0x417 */
        uint32_t v_ = 0x417u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e1b4 PUSH 0xa26b68 */
        uint32_t v_ = 0xa26b68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e1b9 MOV ECX,ESI */
    {   /* 0057e1bb CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e1c0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e1bbu; recomp_jump(c, 0x57e1c0u); return;
}
__attribute__((noinline)) void fn_0057e1c0(X86 *RECOMP_CTX c) {
    {   /* 0057e1c0 PUSH 0x7e4 */
        uint32_t v_ = 0x7e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e1c5 PUSH 0xa26b64 */
        uint32_t v_ = 0xa26b64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e1ca MOV ECX,ESI */
    {   /* 0057e1cc CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e1d1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e1ccu; recomp_jump(c, 0x57e1d1u); return;
}
__attribute__((noinline)) void fn_0057e1d1(X86 *RECOMP_CTX c) {
    {   /* 0057e1d1 PUSH 0x7d2 */
        uint32_t v_ = 0x7d2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e1d6 PUSH 0xa26b60 */
        uint32_t v_ = 0xa26b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e1db MOV ECX,ESI */
    {   /* 0057e1dd CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e1e2u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e1ddu; recomp_jump(c, 0x57e1e2u); return;
}
__attribute__((noinline)) void fn_0057e1e2(X86 *RECOMP_CTX c) {
    {   /* 0057e1e2 PUSH 0x7df */
        uint32_t v_ = 0x7dfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e1e7 PUSH 0xa26b5c */
        uint32_t v_ = 0xa26b5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e1ec MOV ECX,ESI */
    {   /* 0057e1ee CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e1f3u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e1eeu; recomp_jump(c, 0x57e1f3u); return;
}
__attribute__((noinline)) void fn_0057e1f3(X86 *RECOMP_CTX c) {
    {   /* 0057e1f3 PUSH 0x7e9 */
        uint32_t v_ = 0x7e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e1f8 PUSH 0xa26b54 */
        uint32_t v_ = 0xa26b54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e1fd MOV ECX,ESI */
    {   /* 0057e1ff CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e204u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e1ffu; recomp_jump(c, 0x57e204u); return;
}
__attribute__((noinline)) void fn_0057e204(X86 *RECOMP_CTX c) {
    {   /* 0057e204 PUSH 0x7d1 */
        uint32_t v_ = 0x7d1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e209 PUSH 0xa26b4c */
        uint32_t v_ = 0xa26b4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e20e MOV ECX,ESI */
    {   /* 0057e210 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e215u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e210u; recomp_jump(c, 0x57e215u); return;
}
__attribute__((noinline)) void fn_0057e215(X86 *RECOMP_CTX c) {
    {   /* 0057e215 PUSH 0x7d5 */
        uint32_t v_ = 0x7d5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e21a PUSH 0xa26b48 */
        uint32_t v_ = 0xa26b48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e21f MOV ECX,ESI */
    {   /* 0057e221 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e226u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e221u; recomp_jump(c, 0x57e226u); return;
}
__attribute__((noinline)) void fn_0057e226(X86 *RECOMP_CTX c) {
    {   /* 0057e226 PUSH 0x7da */
        uint32_t v_ = 0x7dau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e22b PUSH 0xa26b44 */
        uint32_t v_ = 0xa26b44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e230 MOV ECX,ESI */
    {   /* 0057e232 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e237u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e232u; recomp_jump(c, 0x57e237u); return;
}
__attribute__((noinline)) void fn_0057e237(X86 *RECOMP_CTX c) {
    {   /* 0057e237 PUSH 0x7e3 */
        uint32_t v_ = 0x7e3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e23c PUSH 0xa26b3c */
        uint32_t v_ = 0xa26b3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e241 MOV ECX,ESI */
    {   /* 0057e243 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e248u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e243u; recomp_jump(c, 0x57e248u); return;
}
__attribute__((noinline)) void fn_0057e248(X86 *RECOMP_CTX c) {
    {   /* 0057e248 PUSH 0x7d8 */
        uint32_t v_ = 0x7d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e24d PUSH 0xa26b38 */
        uint32_t v_ = 0xa26b38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e252 MOV ECX,ESI */
    {   /* 0057e254 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e259u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e254u; recomp_jump(c, 0x57e259u); return;
}
__attribute__((noinline)) void fn_0057e259(X86 *RECOMP_CTX c) {
    {   /* 0057e259 PUSH 0x7d9 */
        uint32_t v_ = 0x7d9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e25e PUSH 0xa26b34 */
        uint32_t v_ = 0xa26b34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e263 MOV ECX,ESI */
    {   /* 0057e265 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e26au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e265u; recomp_jump(c, 0x57e26au); return;
}
__attribute__((noinline)) void fn_0057e26a(X86 *RECOMP_CTX c) {
    {   /* 0057e26a PUSH 0x7e8 */
        uint32_t v_ = 0x7e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e26f PUSH 0xa26b30 */
        uint32_t v_ = 0xa26b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e274 MOV ECX,ESI */
    {   /* 0057e276 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e27bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e276u; recomp_jump(c, 0x57e27bu); return;
}
__attribute__((noinline)) void fn_0057e27b(X86 *RECOMP_CTX c) {
    {   /* 0057e27b PUSH 0x7e7 */
        uint32_t v_ = 0x7e7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e280 PUSH 0xa26b2c */
        uint32_t v_ = 0xa26b2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e285 MOV ECX,ESI */
    {   /* 0057e287 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e28cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e287u; recomp_jump(c, 0x57e28cu); return;
}
__attribute__((noinline)) void fn_0057e28c(X86 *RECOMP_CTX c) {
    {   /* 0057e28c PUSH 0x7dc */
        uint32_t v_ = 0x7dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e291 PUSH 0xa26b28 */
        uint32_t v_ = 0xa26b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e296 MOV ECX,ESI */
    {   /* 0057e298 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e29du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e298u; recomp_jump(c, 0x57e29du); return;
}
__attribute__((noinline)) void fn_0057e29d(X86 *RECOMP_CTX c) {
    {   /* 0057e29d PUSH 0x7db */
        uint32_t v_ = 0x7dbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e2a2 PUSH 0xa26b24 */
        uint32_t v_ = 0xa26b24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e2a7 MOV ECX,ESI */
    {   /* 0057e2a9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e2aeu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e2a9u; recomp_jump(c, 0x57e2aeu); return;
}
__attribute__((noinline)) void fn_0057e2ae(X86 *RECOMP_CTX c) {
    {   /* 0057e2ae PUSH 0x7de */
        uint32_t v_ = 0x7deu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e2b3 PUSH 0xa26b20 */
        uint32_t v_ = 0xa26b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e2b8 MOV ECX,ESI */
    {   /* 0057e2ba CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e2bfu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e2bau; recomp_jump(c, 0x57e2bfu); return;
}
__attribute__((noinline)) void fn_0057e2bf(X86 *RECOMP_CTX c) {
    {   /* 0057e2bf PUSH 0x7dd */
        uint32_t v_ = 0x7ddu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e2c4 PUSH 0xa26b1c */
        uint32_t v_ = 0xa26b1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e2c9 MOV ECX,ESI */
    {   /* 0057e2cb CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e2d0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e2cbu; recomp_jump(c, 0x57e2d0u); return;
}
__attribute__((noinline)) void fn_0057e2d0(X86 *RECOMP_CTX c) {
    {   /* 0057e2d0 PUSH 0x7e2 */
        uint32_t v_ = 0x7e2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e2d5 PUSH 0xa26b18 */
        uint32_t v_ = 0xa26b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e2da MOV ECX,ESI */
    {   /* 0057e2dc CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e2e1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e2dcu; recomp_jump(c, 0x57e2e1u); return;
}
__attribute__((noinline)) void fn_0057e2e1(X86 *RECOMP_CTX c) {
    {   /* 0057e2e1 PUSH 0x7d4 */
        uint32_t v_ = 0x7d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e2e6 PUSH 0xa26b14 */
        uint32_t v_ = 0xa26b14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e2eb MOV ECX,ESI */
    {   /* 0057e2ed CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e2f2u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e2edu; recomp_jump(c, 0x57e2f2u); return;
}
__attribute__((noinline)) void fn_0057e2f2(X86 *RECOMP_CTX c) {
    {   /* 0057e2f2 PUSH 0x7d4 */
        uint32_t v_ = 0x7d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e2f7 PUSH 0xa26b0c */
        uint32_t v_ = 0xa26b0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e2fc MOV ECX,ESI */
    {   /* 0057e2fe CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e303u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e2feu; recomp_jump(c, 0x57e303u); return;
}
__attribute__((noinline)) void fn_0057e303(X86 *RECOMP_CTX c) {
    {   /* 0057e303 PUSH 0x7e1 */
        uint32_t v_ = 0x7e1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e308 PUSH 0xa26b08 */
        uint32_t v_ = 0xa26b08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e30d MOV ECX,ESI */
    {   /* 0057e30f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e314u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e30fu; recomp_jump(c, 0x57e314u); return;
}
__attribute__((noinline)) void fn_0057e314(X86 *RECOMP_CTX c) {
    {   /* 0057e314 PUSH 0x7ea */
        uint32_t v_ = 0x7eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e319 PUSH 0xa26b04 */
        uint32_t v_ = 0xa26b04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e31e MOV ECX,ESI */
    {   /* 0057e320 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e325u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e320u; recomp_jump(c, 0x57e325u); return;
}
__attribute__((noinline)) void fn_0057e325(X86 *RECOMP_CTX c) {
    {   /* 0057e325 PUSH 0x7e5 */
        uint32_t v_ = 0x7e5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e32a PUSH 0xa26afc */
        uint32_t v_ = 0xa26afcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e32f MOV ECX,ESI */
    {   /* 0057e331 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e336u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e331u; recomp_jump(c, 0x57e336u); return;
}
__attribute__((noinline)) void fn_0057e336(X86 *RECOMP_CTX c) {
    {   /* 0057e336 PUSH 0x7e6 */
        uint32_t v_ = 0x7e6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e33b PUSH 0xa26af0 */
        uint32_t v_ = 0xa26af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e340 MOV ECX,ESI */
    {   /* 0057e342 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e347u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e342u; recomp_jump(c, 0x57e347u); return;
}
__attribute__((noinline)) void fn_0057e347(X86 *RECOMP_CTX c) {
    {   /* 0057e347 PUSH 0x7e0 */
        uint32_t v_ = 0x7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e34c PUSH 0xa26aec */
        uint32_t v_ = 0xa26aecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e351 MOV ECX,ESI */
    {   /* 0057e353 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e358u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e353u; recomp_jump(c, 0x57e358u); return;
}
__attribute__((noinline)) void fn_0057e358(X86 *RECOMP_CTX c) {
    {   /* 0057e358 PUSH 0x7d6 */
        uint32_t v_ = 0x7d6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e35d PUSH 0xa26ae4 */
        uint32_t v_ = 0xa26ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e362 MOV ECX,ESI */
    {   /* 0057e364 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e369u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e364u; recomp_jump(c, 0x57e369u); return;
}
__attribute__((noinline)) void fn_0057e369(X86 *RECOMP_CTX c) {
    {   /* 0057e369 PUSH 0x7eb */
        uint32_t v_ = 0x7ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e36e PUSH 0xa0dac8 */
        uint32_t v_ = 0xa0dac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e373 MOV ECX,ESI */
    {   /* 0057e375 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e37au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e375u; recomp_jump(c, 0x57e37au); return;
}
__attribute__((noinline)) void fn_0057e37a(X86 *RECOMP_CTX c) {
    {   /* 0057e37a PUSH 0x7d3 */
        uint32_t v_ = 0x7d3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e37f PUSH 0xa26ae0 */
        uint32_t v_ = 0xa26ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e384 MOV ECX,ESI */
    {   /* 0057e386 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e38bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e386u; recomp_jump(c, 0x57e38bu); return;
}
__attribute__((noinline)) void fn_0057e38b(X86 *RECOMP_CTX c) {
    {   /* 0057e38b PUSH 0x7e3 */
        uint32_t v_ = 0x7e3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e390 PUSH 0xa26ad8 */
        uint32_t v_ = 0xa26ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e395 MOV ECX,ESI */
    {   /* 0057e397 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e39cu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e397u; recomp_jump(c, 0x57e39cu); return;
}
__attribute__((noinline)) void fn_0057e39c(X86 *RECOMP_CTX c) {
    {   /* 0057e39c PUSH 0x7d7 */
        uint32_t v_ = 0x7d7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e3a1 PUSH 0xa26ad0 */
        uint32_t v_ = 0xa26ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e3a6 MOV ECX,ESI */
    {   /* 0057e3a8 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e3adu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e3a8u; recomp_jump(c, 0x57e3adu); return;
}
__attribute__((noinline)) void fn_0057e3ad(X86 *RECOMP_CTX c) {
    {   /* 0057e3ad PUSH 0xbba */
        uint32_t v_ = 0xbbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e3b2 PUSH 0xa26ac8 */
        uint32_t v_ = 0xa26ac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e3b7 MOV ECX,ESI */
    {   /* 0057e3b9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e3beu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e3b9u; recomp_jump(c, 0x57e3beu); return;
}
__attribute__((noinline)) void fn_0057e3be(X86 *RECOMP_CTX c) {
    {   /* 0057e3be PUSH 0xbbb */
        uint32_t v_ = 0xbbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e3c3 PUSH 0xa26ac4 */
        uint32_t v_ = 0xa26ac4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e3c8 MOV ECX,ESI */
    {   /* 0057e3ca CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e3cfu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e3cau; recomp_jump(c, 0x57e3cfu); return;
}
__attribute__((noinline)) void fn_0057e3cf(X86 *RECOMP_CTX c) {
    {   /* 0057e3cf PUSH 0xbbc */
        uint32_t v_ = 0xbbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e3d4 PUSH 0xa26abc */
        uint32_t v_ = 0xa26abcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e3d9 MOV ECX,ESI */
    {   /* 0057e3db CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e3e0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e3dbu; recomp_jump(c, 0x57e3e0u); return;
}
__attribute__((noinline)) void fn_0057e3e0(X86 *RECOMP_CTX c) {
    {   /* 0057e3e0 PUSH 0xbb9 */
        uint32_t v_ = 0xbb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e3e5 PUSH 0xa26ab4 */
        uint32_t v_ = 0xa26ab4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e3ea MOV ECX,ESI */
    {   /* 0057e3ec CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e3f1u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e3ecu; recomp_jump(c, 0x57e3f1u); return;
}
__attribute__((noinline)) void fn_0057e3f1(X86 *RECOMP_CTX c) {
    {   /* 0057e3f1 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e3f6 PUSH 0xa26aac */
        uint32_t v_ = 0xa26aacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e3fb MOV ECX,ESI */
    {   /* 0057e3fd CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e402u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e3fdu; recomp_jump(c, 0x57e402u); return;
}
__attribute__((noinline)) void fn_0057e402(X86 *RECOMP_CTX c) {
    {   /* 0057e402 PUSH 0xfec */
        uint32_t v_ = 0xfecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e407 PUSH 0xa26aa0 */
        uint32_t v_ = 0xa26aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e40c MOV ECX,ESI */
    {   /* 0057e40e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e413u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e40eu; recomp_jump(c, 0x57e413u); return;
}
__attribute__((noinline)) void fn_0057e413(X86 *RECOMP_CTX c) {
    {   /* 0057e413 PUSH 0xfce */
        uint32_t v_ = 0xfceu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e418 PUSH 0xa26a98 */
        uint32_t v_ = 0xa26a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e41d MOV ECX,ESI */
    {   /* 0057e41f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e424u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e41fu; recomp_jump(c, 0x57e424u); return;
}
__attribute__((noinline)) void fn_0057e424(X86 *RECOMP_CTX c) {
    {   /* 0057e424 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e429 PUSH 0xa26a8c */
        uint32_t v_ = 0xa26a8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e42e MOV ECX,ESI */
    {   /* 0057e430 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e435u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e430u; recomp_jump(c, 0x57e435u); return;
}
__attribute__((noinline)) void fn_0057e435(X86 *RECOMP_CTX c) {
    {   /* 0057e435 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e43a PUSH 0xa26a80 */
        uint32_t v_ = 0xa26a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e43f MOV ECX,ESI */
    {   /* 0057e441 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e446u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e441u; recomp_jump(c, 0x57e446u); return;
}
__attribute__((noinline)) void fn_0057e446(X86 *RECOMP_CTX c) {
    {   /* 0057e446 PUSH 0xfa2 */
        uint32_t v_ = 0xfa2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e44b PUSH 0xa1e9d0 */
        uint32_t v_ = 0xa1e9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e450 MOV ECX,ESI */
    {   /* 0057e452 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e457u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e452u; recomp_jump(c, 0x57e457u); return;
}
__attribute__((noinline)) void fn_0057e457(X86 *RECOMP_CTX c) {
    {   /* 0057e457 PUSH 0xfe3 */
        uint32_t v_ = 0xfe3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e45c PUSH 0xa26a70 */
        uint32_t v_ = 0xa26a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e461 MOV ECX,ESI */
    {   /* 0057e463 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e468u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e463u; recomp_jump(c, 0x57e468u); return;
}
__attribute__((noinline)) void fn_0057e468(X86 *RECOMP_CTX c) {
    {   /* 0057e468 PUSH 0xfe2 */
        uint32_t v_ = 0xfe2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e46d PUSH 0xa26a5c */
        uint32_t v_ = 0xa26a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e472 MOV ECX,ESI */
    {   /* 0057e474 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e479u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e474u; recomp_jump(c, 0x57e479u); return;
}
__attribute__((noinline)) void fn_0057e479(X86 *RECOMP_CTX c) {
    {   /* 0057e479 PUSH 0xfe1 */
        uint32_t v_ = 0xfe1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e47e PUSH 0xa26a54 */
        uint32_t v_ = 0xa26a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e483 MOV ECX,ESI */
    {   /* 0057e485 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e48au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e485u; recomp_jump(c, 0x57e48au); return;
}
__attribute__((noinline)) void fn_0057e48a(X86 *RECOMP_CTX c) {
    {   /* 0057e48a PUSH 0xfe4 */
        uint32_t v_ = 0xfe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e48f PUSH 0xa26a48 */
        uint32_t v_ = 0xa26a48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e494 MOV ECX,ESI */
    {   /* 0057e496 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e49bu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e496u; recomp_jump(c, 0x57e49bu); return;
}
__attribute__((noinline)) void fn_0057e49b(X86 *RECOMP_CTX c) {
    {   /* 0057e49b PUSH 0xfe5 */
        uint32_t v_ = 0xfe5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e4a0 PUSH 0xa26a3c */
        uint32_t v_ = 0xa26a3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e4a5 MOV ECX,ESI */
    {   /* 0057e4a7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e4acu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e4a7u; recomp_jump(c, 0x57e4acu); return;
}
__attribute__((noinline)) void fn_0057e4ac(X86 *RECOMP_CTX c) {
    {   /* 0057e4ac PUSH 0xfa9 */
        uint32_t v_ = 0xfa9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e4b1 PUSH 0xa26a30 */
        uint32_t v_ = 0xa26a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e4b6 MOV ECX,ESI */
    {   /* 0057e4b8 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e4bdu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e4b8u; recomp_jump(c, 0x57e4bdu); return;
}
__attribute__((noinline)) void fn_0057e4bd(X86 *RECOMP_CTX c) {
    {   /* 0057e4bd PUSH 0xfda */
        uint32_t v_ = 0xfdau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e4c2 PUSH 0xa26a24 */
        uint32_t v_ = 0xa26a24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e4c7 MOV ECX,ESI */
    {   /* 0057e4c9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e4ceu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e4c9u; recomp_jump(c, 0x57e4ceu); return;
}
__attribute__((noinline)) void fn_0057e4ce(X86 *RECOMP_CTX c) {
    {   /* 0057e4ce PUSH 0xfd9 */
        uint32_t v_ = 0xfd9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e4d3 PUSH 0xa26a18 */
        uint32_t v_ = 0xa26a18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e4d8 MOV ECX,ESI */
    {   /* 0057e4da CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e4dfu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e4dau; recomp_jump(c, 0x57e4dfu); return;
}
__attribute__((noinline)) void fn_0057e4df(X86 *RECOMP_CTX c) {
    {   /* 0057e4df PUSH 0xfda */
        uint32_t v_ = 0xfdau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e4e4 PUSH 0xa26a10 */
        uint32_t v_ = 0xa26a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e4e9 MOV ECX,ESI */
    {   /* 0057e4eb CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e4f0u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e4ebu; recomp_jump(c, 0x57e4f0u); return;
}
__attribute__((noinline)) void fn_0057e4f0(X86 *RECOMP_CTX c) {
    {   /* 0057e4f0 PUSH 0xfd9 */
        uint32_t v_ = 0xfd9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e4f5 PUSH 0xa26a08 */
        uint32_t v_ = 0xa26a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e4fa MOV ECX,ESI */
    {   /* 0057e4fc CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e501u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e4fcu; recomp_jump(c, 0x57e501u); return;
}
__attribute__((noinline)) void fn_0057e501(X86 *RECOMP_CTX c) {
    {   /* 0057e501 PUSH 0xfc8 */
        uint32_t v_ = 0xfc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e506 PUSH 0xa26a00 */
        uint32_t v_ = 0xa26a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e50b MOV ECX,ESI */
    {   /* 0057e50d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e512u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e50du; recomp_jump(c, 0x57e512u); return;
}
__attribute__((noinline)) void fn_0057e512(X86 *RECOMP_CTX c) {
    {   /* 0057e512 PUSH 0xfa4 */
        uint32_t v_ = 0xfa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e517 PUSH 0xa269f4 */
        uint32_t v_ = 0xa269f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e51c MOV ECX,ESI */
    {   /* 0057e51e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e523u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e51eu; recomp_jump(c, 0x57e523u); return;
}
__attribute__((noinline)) void fn_0057e523(X86 *RECOMP_CTX c) {
    {   /* 0057e523 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e528 PUSH 0xa26254 */
        uint32_t v_ = 0xa26254u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e52d MOV ECX,ESI */
    {   /* 0057e52f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e534u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e52fu; recomp_jump(c, 0x57e534u); return;
}
__attribute__((noinline)) void fn_0057e534(X86 *RECOMP_CTX c) {
    {   /* 0057e534 PUSH 0xfed */
        uint32_t v_ = 0xfedu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e539 PUSH 0xa269ec */
        uint32_t v_ = 0xa269ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e53e MOV ECX,ESI */
    {   /* 0057e540 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e545u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e540u; recomp_jump(c, 0x57e545u); return;
}
__attribute__((noinline)) void fn_0057e545(X86 *RECOMP_CTX c) {
    {   /* 0057e545 PUSH 0xfdc */
        uint32_t v_ = 0xfdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e54a PUSH 0xa269e0 */
        uint32_t v_ = 0xa269e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e54f MOV ECX,ESI */
    {   /* 0057e551 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e556u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e551u; recomp_jump(c, 0x57e556u); return;
}
__attribute__((noinline)) void fn_0057e556(X86 *RECOMP_CTX c) {
    {   /* 0057e556 PUSH 0xfe8 */
        uint32_t v_ = 0xfe8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e55b PUSH 0xa269d4 */
        uint32_t v_ = 0xa269d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e560 MOV ECX,ESI */
    {   /* 0057e562 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e567u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e562u; recomp_jump(c, 0x57e567u); return;
}
__attribute__((noinline)) void fn_0057e567(X86 *RECOMP_CTX c) {
    {   /* 0057e567 PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e56c PUSH 0xa269c8 */
        uint32_t v_ = 0xa269c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e571 MOV ECX,ESI */
    {   /* 0057e573 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e578u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e573u; recomp_jump(c, 0x57e578u); return;
}
__attribute__((noinline)) void fn_0057e578(X86 *RECOMP_CTX c) {
    {   /* 0057e578 PUSH 0xfe7 */
        uint32_t v_ = 0xfe7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e57d PUSH 0xa269bc */
        uint32_t v_ = 0xa269bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e582 MOV ECX,ESI */
    {   /* 0057e584 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e589u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e584u; recomp_jump(c, 0x57e589u); return;
}
__attribute__((noinline)) void fn_0057e589(X86 *RECOMP_CTX c) {
    {   /* 0057e589 PUSH 0xfe0 */
        uint32_t v_ = 0xfe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e58e PUSH 0xa269b0 */
        uint32_t v_ = 0xa269b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e593 MOV ECX,ESI */
    {   /* 0057e595 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e59au);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e595u; recomp_jump(c, 0x57e59au); return;
}
__attribute__((noinline)) void fn_0057e59a(X86 *RECOMP_CTX c) {
    {   /* 0057e59a PUSH 0xfd3 */
        uint32_t v_ = 0xfd3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e59f PUSH 0xa269a8 */
        uint32_t v_ = 0xa269a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e5a4 MOV ECX,ESI */
    {   /* 0057e5a6 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e5abu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e5a6u; recomp_jump(c, 0x57e5abu); return;
}
__attribute__((noinline)) void fn_0057e5ab(X86 *RECOMP_CTX c) {
    {   /* 0057e5ab PUSH 0xfcd */
        uint32_t v_ = 0xfcdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e5b0 PUSH 0xa269a0 */
        uint32_t v_ = 0xa269a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e5b5 MOV ECX,ESI */
    {   /* 0057e5b7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e5bcu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e5b7u; recomp_jump(c, 0x57e5bcu); return;
}
__attribute__((noinline)) void fn_0057e5bc(X86 *RECOMP_CTX c) {
    {   /* 0057e5bc PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e5c1 PUSH 0xa26998 */
        uint32_t v_ = 0xa26998u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e5c6 MOV ECX,ESI */
    {   /* 0057e5c8 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e5cdu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e5c8u; recomp_jump(c, 0x57e5cdu); return;
}
__attribute__((noinline)) void fn_0057e5cd(X86 *RECOMP_CTX c) {
    {   /* 0057e5cd PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e5d2 PUSH 0xa26994 */
        uint32_t v_ = 0xa26994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e5d7 MOV ECX,ESI */
    {   /* 0057e5d9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e5deu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e5d9u; recomp_jump(c, 0x57e5deu); return;
}
__attribute__((noinline)) void fn_0057e5de(X86 *RECOMP_CTX c) {
    {   /* 0057e5de PUSH 0xfd8 */
        uint32_t v_ = 0xfd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e5e3 PUSH 0xa2698c */
        uint32_t v_ = 0xa2698cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e5e8 MOV ECX,ESI */
    {   /* 0057e5ea CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e5efu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e5eau; recomp_jump(c, 0x57e5efu); return;
}
__attribute__((noinline)) void fn_0057e5ef(X86 *RECOMP_CTX c) {
    {   /* 0057e5ef PUSH 0xfd1 */
        uint32_t v_ = 0xfd1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e5f4 PUSH 0xa26984 */
        uint32_t v_ = 0xa26984u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e5f9 MOV ECX,ESI */
    {   /* 0057e5fb CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e600u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e5fbu; recomp_jump(c, 0x57e600u); return;
}
__attribute__((noinline)) void fn_0057e600(X86 *RECOMP_CTX c) {
    {   /* 0057e600 PUSH 0xfee */
        uint32_t v_ = 0xfeeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e605 PUSH 0xa26978 */
        uint32_t v_ = 0xa26978u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e60a MOV ECX,ESI */
    {   /* 0057e60c CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e611u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e60cu; recomp_jump(c, 0x57e611u); return;
}
__attribute__((noinline)) void fn_0057e611(X86 *RECOMP_CTX c) {
    {   /* 0057e611 PUSH 0xfa3 */
        uint32_t v_ = 0xfa3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e616 PUSH 0xa2696c */
        uint32_t v_ = 0xa2696cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e61b MOV ECX,ESI */
    {   /* 0057e61d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e622u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e61du; recomp_jump(c, 0x57e622u); return;
}
__attribute__((noinline)) void fn_0057e622(X86 *RECOMP_CTX c) {
    {   /* 0057e622 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e627 PUSH 0xa26960 */
        uint32_t v_ = 0xa26960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e62c MOV ECX,ESI */
    {   /* 0057e62e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e633u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e62eu; recomp_jump(c, 0x57e633u); return;
}
__attribute__((noinline)) void fn_0057e633(X86 *RECOMP_CTX c) {
    {   /* 0057e633 PUSH 0xfa6 */
        uint32_t v_ = 0xfa6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e638 PUSH 0xa26958 */
        uint32_t v_ = 0xa26958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e63d MOV ECX,ESI */
    {   /* 0057e63f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e644u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e63fu; recomp_jump(c, 0x57e644u); return;
}
__attribute__((noinline)) void fn_0057e644(X86 *RECOMP_CTX c) {
    {   /* 0057e644 PUSH 0xfdb */
        uint32_t v_ = 0xfdbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e649 PUSH 0xa2694c */
        uint32_t v_ = 0xa2694cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e64e MOV ECX,ESI */
    {   /* 0057e650 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e655u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e650u; recomp_jump(c, 0x57e655u); return;
}
__attribute__((noinline)) void fn_0057e655(X86 *RECOMP_CTX c) {
    {   /* 0057e655 PUSH 0xfdd */
        uint32_t v_ = 0xfddu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e65a PUSH 0xa26940 */
        uint32_t v_ = 0xa26940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e65f MOV ECX,ESI */
    {   /* 0057e661 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e666u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e661u; recomp_jump(c, 0x57e666u); return;
}
__attribute__((noinline)) void fn_0057e666(X86 *RECOMP_CTX c) {
    {   /* 0057e666 PUSH 0xfef */
        uint32_t v_ = 0xfefu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e66b PUSH 0xa26934 */
        uint32_t v_ = 0xa26934u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e670 MOV ECX,ESI */
    {   /* 0057e672 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e677u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e672u; recomp_jump(c, 0x57e677u); return;
}
__attribute__((noinline)) void fn_0057e677(X86 *RECOMP_CTX c) {
    {   /* 0057e677 PUSH 0xfd7 */
        uint32_t v_ = 0xfd7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e67c PUSH 0xa2692c */
        uint32_t v_ = 0xa2692cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e681 MOV ECX,ESI */
    {   /* 0057e683 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e688u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e683u; recomp_jump(c, 0x57e688u); return;
}
__attribute__((noinline)) void fn_0057e688(X86 *RECOMP_CTX c) {
    {   /* 0057e688 PUSH 0xfcc */
        uint32_t v_ = 0xfccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e68d PUSH 0xa26928 */
        uint32_t v_ = 0xa26928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e692 MOV ECX,ESI */
    {   /* 0057e694 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e699u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e694u; recomp_jump(c, 0x57e699u); return;
}
__attribute__((noinline)) void fn_0057e699(X86 *RECOMP_CTX c) {
    {   /* 0057e699 PUSH 0xfe9 */
        uint32_t v_ = 0xfe9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e69e PUSH 0xa26918 */
        uint32_t v_ = 0xa26918u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e6a3 MOV ECX,ESI */
    {   /* 0057e6a5 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e6aau);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e6a5u; recomp_jump(c, 0x57e6aau); return;
}
__attribute__((noinline)) void fn_0057e6aa(X86 *RECOMP_CTX c) {
    {   /* 0057e6aa PUSH 0xfea */
        uint32_t v_ = 0xfeau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e6af PUSH 0xa26904 */
        uint32_t v_ = 0xa26904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e6b4 MOV ECX,ESI */
    {   /* 0057e6b6 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e6bbu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e6b6u; recomp_jump(c, 0x57e6bbu); return;
}
__attribute__((noinline)) void fn_0057e6bb(X86 *RECOMP_CTX c) {
    {   /* 0057e6bb PUSH 0xfeb */
        uint32_t v_ = 0xfebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e6c0 PUSH 0xa268f8 */
        uint32_t v_ = 0xa268f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e6c5 MOV ECX,ESI */
    {   /* 0057e6c7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e6ccu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e6c7u; recomp_jump(c, 0x57e6ccu); return;
}
__attribute__((noinline)) void fn_0057e6cc(X86 *RECOMP_CTX c) {
    {   /* 0057e6cc PUSH 0xfdf */
        uint32_t v_ = 0xfdfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e6d1 PUSH 0xa268e8 */
        uint32_t v_ = 0xa268e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e6d6 MOV ECX,ESI */
    {   /* 0057e6d8 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e6ddu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e6d8u; recomp_jump(c, 0x57e6ddu); return;
}
__attribute__((noinline)) void fn_0057e6dd(X86 *RECOMP_CTX c) {
    {   /* 0057e6dd PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e6e2 PUSH 0xa268d8 */
        uint32_t v_ = 0xa268d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e6e7 MOV ECX,ESI */
    {   /* 0057e6e9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e6eeu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e6e9u; recomp_jump(c, 0x57e6eeu); return;
}
__attribute__((noinline)) void fn_0057e6ee(X86 *RECOMP_CTX c) {
    {   /* 0057e6ee PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e6f3 PUSH 0xa268d0 */
        uint32_t v_ = 0xa268d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e6f8 MOV ECX,ESI */
    {   /* 0057e6fa CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e6ffu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e6fau; recomp_jump(c, 0x57e6ffu); return;
}
__attribute__((noinline)) void fn_0057e6ff(X86 *RECOMP_CTX c) {
    {   /* 0057e6ff PUSH 0xfc9 */
        uint32_t v_ = 0xfc9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e704 PUSH 0xa268c8 */
        uint32_t v_ = 0xa268c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e709 MOV ECX,ESI */
    {   /* 0057e70b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e710u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e70bu; recomp_jump(c, 0x57e710u); return;
}
__attribute__((noinline)) void fn_0057e710(X86 *RECOMP_CTX c) {
    {   /* 0057e710 PUSH 0xfcf */
        uint32_t v_ = 0xfcfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e715 PUSH 0xa268c0 */
        uint32_t v_ = 0xa268c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e71a MOV ECX,ESI */
    {   /* 0057e71c CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e721u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e71cu; recomp_jump(c, 0x57e721u); return;
}
__attribute__((noinline)) void fn_0057e721(X86 *RECOMP_CTX c) {
    {   /* 0057e721 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e726 PUSH 0xa268b8 */
        uint32_t v_ = 0xa268b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e72b MOV ECX,ESI */
    {   /* 0057e72d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e732u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e72du; recomp_jump(c, 0x57e732u); return;
}
__attribute__((noinline)) void fn_0057e732(X86 *RECOMP_CTX c) {
    {   /* 0057e732 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e737 PUSH 0xa268b0 */
        uint32_t v_ = 0xa268b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e73c MOV ECX,ESI */
    {   /* 0057e73e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e743u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e73eu; recomp_jump(c, 0x57e743u); return;
}
__attribute__((noinline)) void fn_0057e743(X86 *RECOMP_CTX c) {
    {   /* 0057e743 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e748 PUSH 0xa268a8 */
        uint32_t v_ = 0xa268a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e74d MOV ECX,ESI */
    {   /* 0057e74f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e754u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e74fu; recomp_jump(c, 0x57e754u); return;
}
__attribute__((noinline)) void fn_0057e754(X86 *RECOMP_CTX c) {
    {   /* 0057e754 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e759 PUSH 0xa268a0 */
        uint32_t v_ = 0xa268a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e75e MOV ECX,ESI */
    {   /* 0057e760 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e765u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e760u; recomp_jump(c, 0x57e765u); return;
}
__attribute__((noinline)) void fn_0057e765(X86 *RECOMP_CTX c) {
    {   /* 0057e765 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e76a PUSH 0xa26898 */
        uint32_t v_ = 0xa26898u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e76f MOV ECX,ESI */
    {   /* 0057e771 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e776u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e771u; recomp_jump(c, 0x57e776u); return;
}
__attribute__((noinline)) void fn_0057e776(X86 *RECOMP_CTX c) {
    {   /* 0057e776 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e77b PUSH 0xa26890 */
        uint32_t v_ = 0xa26890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e780 MOV ECX,ESI */
    {   /* 0057e782 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e787u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e782u; recomp_jump(c, 0x57e787u); return;
}
__attribute__((noinline)) void fn_0057e787(X86 *RECOMP_CTX c) {
    {   /* 0057e787 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e78c PUSH 0xa26888 */
        uint32_t v_ = 0xa26888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e791 MOV ECX,ESI */
    {   /* 0057e793 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e798u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e793u; recomp_jump(c, 0x57e798u); return;
}
__attribute__((noinline)) void fn_0057e798(X86 *RECOMP_CTX c) {
    {   /* 0057e798 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e79d PUSH 0xa26880 */
        uint32_t v_ = 0xa26880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e7a2 MOV ECX,ESI */
    {   /* 0057e7a4 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e7a9u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e7a4u; recomp_jump(c, 0x57e7a9u); return;
}
__attribute__((noinline)) void fn_0057e7a9(X86 *RECOMP_CTX c) {
    {   /* 0057e7a9 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e7ae PUSH 0xa26878 */
        uint32_t v_ = 0xa26878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e7b3 MOV ECX,ESI */
    {   /* 0057e7b5 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e7bau);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e7b5u; recomp_jump(c, 0x57e7bau); return;
}
__attribute__((noinline)) void fn_0057e7ba(X86 *RECOMP_CTX c) {
    {   /* 0057e7ba PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e7bf PUSH 0xa26870 */
        uint32_t v_ = 0xa26870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e7c4 MOV ECX,ESI */
    {   /* 0057e7c6 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e7cbu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e7c6u; recomp_jump(c, 0x57e7cbu); return;
}
__attribute__((noinline)) void fn_0057e7cb(X86 *RECOMP_CTX c) {
    {   /* 0057e7cb PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e7d0 PUSH 0xa26868 */
        uint32_t v_ = 0xa26868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e7d5 MOV ECX,ESI */
    {   /* 0057e7d7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e7dcu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e7d7u; recomp_jump(c, 0x57e7dcu); return;
}
__attribute__((noinline)) void fn_0057e7dc(X86 *RECOMP_CTX c) {
    {   /* 0057e7dc PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e7e1 PUSH 0xa26860 */
        uint32_t v_ = 0xa26860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e7e6 MOV ECX,ESI */
    {   /* 0057e7e8 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e7edu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e7e8u; recomp_jump(c, 0x57e7edu); return;
}
__attribute__((noinline)) void fn_0057e7ed(X86 *RECOMP_CTX c) {
    {   /* 0057e7ed PUSH 0xfba */
        uint32_t v_ = 0xfbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e7f2 PUSH 0xa26858 */
        uint32_t v_ = 0xa26858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e7f7 MOV ECX,ESI */
    {   /* 0057e7f9 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e7feu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e7f9u; recomp_jump(c, 0x57e7feu); return;
}
__attribute__((noinline)) void fn_0057e7fe(X86 *RECOMP_CTX c) {
    {   /* 0057e7fe PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e803 PUSH 0xa26850 */
        uint32_t v_ = 0xa26850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e808 MOV ECX,ESI */
    {   /* 0057e80a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e80fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e80au; recomp_jump(c, 0x57e80fu); return;
}
__attribute__((noinline)) void fn_0057e80f(X86 *RECOMP_CTX c) {
    {   /* 0057e80f PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e814 PUSH 0xa26848 */
        uint32_t v_ = 0xa26848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e819 MOV ECX,ESI */
    {   /* 0057e81b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e820u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e81bu; recomp_jump(c, 0x57e820u); return;
}
__attribute__((noinline)) void fn_0057e820(X86 *RECOMP_CTX c) {
    {   /* 0057e820 PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e825 PUSH 0xa26840 */
        uint32_t v_ = 0xa26840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e82a MOV ECX,ESI */
    {   /* 0057e82c CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e831u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e82cu; recomp_jump(c, 0x57e831u); return;
}
__attribute__((noinline)) void fn_0057e831(X86 *RECOMP_CTX c) {
    {   /* 0057e831 PUSH 0xfbe */
        uint32_t v_ = 0xfbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e836 PUSH 0xa26838 */
        uint32_t v_ = 0xa26838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e83b MOV ECX,ESI */
    {   /* 0057e83d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e842u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e83du; recomp_jump(c, 0x57e842u); return;
}
__attribute__((noinline)) void fn_0057e842(X86 *RECOMP_CTX c) {
    {   /* 0057e842 PUSH 0xfbf */
        uint32_t v_ = 0xfbfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e847 PUSH 0xa26830 */
        uint32_t v_ = 0xa26830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e84c MOV ECX,ESI */
    {   /* 0057e84e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e853u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e84eu; recomp_jump(c, 0x57e853u); return;
}
__attribute__((noinline)) void fn_0057e853(X86 *RECOMP_CTX c) {
    {   /* 0057e853 PUSH 0xfc0 */
        uint32_t v_ = 0xfc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e858 PUSH 0xa26828 */
        uint32_t v_ = 0xa26828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e85d MOV ECX,ESI */
    {   /* 0057e85f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e864u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e85fu; recomp_jump(c, 0x57e864u); return;
}
__attribute__((noinline)) void fn_0057e864(X86 *RECOMP_CTX c) {
    {   /* 0057e864 PUSH 0xfc1 */
        uint32_t v_ = 0xfc1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e869 PUSH 0xa26820 */
        uint32_t v_ = 0xa26820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e86e MOV ECX,ESI */
    {   /* 0057e870 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e875u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e870u; recomp_jump(c, 0x57e875u); return;
}
__attribute__((noinline)) void fn_0057e875(X86 *RECOMP_CTX c) {
    {   /* 0057e875 PUSH 0xfc2 */
        uint32_t v_ = 0xfc2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e87a PUSH 0xa26818 */
        uint32_t v_ = 0xa26818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e87f MOV ECX,ESI */
    {   /* 0057e881 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e886u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e881u; recomp_jump(c, 0x57e886u); return;
}
__attribute__((noinline)) void fn_0057e886(X86 *RECOMP_CTX c) {
    {   /* 0057e886 PUSH 0xfc3 */
        uint32_t v_ = 0xfc3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e88b PUSH 0xa26810 */
        uint32_t v_ = 0xa26810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e890 MOV ECX,ESI */
    {   /* 0057e892 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e897u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e892u; recomp_jump(c, 0x57e897u); return;
}
__attribute__((noinline)) void fn_0057e897(X86 *RECOMP_CTX c) {
    {   /* 0057e897 PUSH 0xfc4 */
        uint32_t v_ = 0xfc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e89c PUSH 0xa26808 */
        uint32_t v_ = 0xa26808u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e8a1 MOV ECX,ESI */
    {   /* 0057e8a3 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e8a8u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e8a3u; recomp_jump(c, 0x57e8a8u); return;
}
__attribute__((noinline)) void fn_0057e8a8(X86 *RECOMP_CTX c) {
    {   /* 0057e8a8 PUSH 0xfc5 */
        uint32_t v_ = 0xfc5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e8ad PUSH 0xa26800 */
        uint32_t v_ = 0xa26800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e8b2 MOV ECX,ESI */
    {   /* 0057e8b4 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e8b9u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e8b4u; recomp_jump(c, 0x57e8b9u); return;
}
__attribute__((noinline)) void fn_0057e8b9(X86 *RECOMP_CTX c) {
    {   /* 0057e8b9 PUSH 0xfc6 */
        uint32_t v_ = 0xfc6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e8be PUSH 0xa267f8 */
        uint32_t v_ = 0xa267f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e8c3 MOV ECX,ESI */
    {   /* 0057e8c5 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e8cau);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e8c5u; recomp_jump(c, 0x57e8cau); return;
}
__attribute__((noinline)) void fn_0057e8ca(X86 *RECOMP_CTX c) {
    {   /* 0057e8ca PUSH 0xfc7 */
        uint32_t v_ = 0xfc7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e8cf PUSH 0xa267f0 */
        uint32_t v_ = 0xa267f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e8d4 MOV ECX,ESI */
    {   /* 0057e8d6 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e8dbu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e8d6u; recomp_jump(c, 0x57e8dbu); return;
}
__attribute__((noinline)) void fn_0057e8db(X86 *RECOMP_CTX c) {
    {   /* 0057e8db PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e8e0 PUSH 0xa26360 */
        uint32_t v_ = 0xa26360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e8e5 MOV ECX,ESI */
    {   /* 0057e8e7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e8ecu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e8e7u; recomp_jump(c, 0x57e8ecu); return;
}
__attribute__((noinline)) void fn_0057e8ec(X86 *RECOMP_CTX c) {
    {   /* 0057e8ec PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e8f1 PUSH 0xa267e8 */
        uint32_t v_ = 0xa267e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e8f6 MOV ECX,ESI */
    {   /* 0057e8f8 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e8fdu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e8f8u; recomp_jump(c, 0x57e8fdu); return;
}
__attribute__((noinline)) void fn_0057e8fd(X86 *RECOMP_CTX c) {
    {   /* 0057e8fd PUSH 0xfd5 */
        uint32_t v_ = 0xfd5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e902 PUSH 0xa267dc */
        uint32_t v_ = 0xa267dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e907 MOV ECX,ESI */
    {   /* 0057e909 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e90eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e909u; recomp_jump(c, 0x57e90eu); return;
}
__attribute__((noinline)) void fn_0057e90e(X86 *RECOMP_CTX c) {
    {   /* 0057e90e PUSH 0xfd6 */
        uint32_t v_ = 0xfd6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e913 PUSH 0xa267d0 */
        uint32_t v_ = 0xa267d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e918 MOV ECX,ESI */
    {   /* 0057e91a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e91fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e91au; recomp_jump(c, 0x57e91fu); return;
}
__attribute__((noinline)) void fn_0057e91f(X86 *RECOMP_CTX c) {
    {   /* 0057e91f PUSH 0xfd4 */
        uint32_t v_ = 0xfd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e924 PUSH 0xa267c4 */
        uint32_t v_ = 0xa267c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e929 MOV ECX,ESI */
    {   /* 0057e92b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e930u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e92bu; recomp_jump(c, 0x57e930u); return;
}
__attribute__((noinline)) void fn_0057e930(X86 *RECOMP_CTX c) {
    {   /* 0057e930 PUSH 0xff7 */
        uint32_t v_ = 0xff7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e935 PUSH 0xa267b8 */
        uint32_t v_ = 0xa267b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e93a MOV ECX,ESI */
    {   /* 0057e93c CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e941u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e93cu; recomp_jump(c, 0x57e941u); return;
}
__attribute__((noinline)) void fn_0057e941(X86 *RECOMP_CTX c) {
    {   /* 0057e941 PUSH 0xff8 */
        uint32_t v_ = 0xff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e946 PUSH 0xa267ac */
        uint32_t v_ = 0xa267acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e94b MOV ECX,ESI */
    {   /* 0057e94d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e952u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e94du; recomp_jump(c, 0x57e952u); return;
}
__attribute__((noinline)) void fn_0057e952(X86 *RECOMP_CTX c) {
    {   /* 0057e952 PUSH 0xff9 */
        uint32_t v_ = 0xff9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e957 PUSH 0xa267a0 */
        uint32_t v_ = 0xa267a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e95c MOV ECX,ESI */
    {   /* 0057e95e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e963u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e95eu; recomp_jump(c, 0x57e963u); return;
}
__attribute__((noinline)) void fn_0057e963(X86 *RECOMP_CTX c) {
    {   /* 0057e963 PUSH 0xffa */
        uint32_t v_ = 0xffau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e968 PUSH 0xa26794 */
        uint32_t v_ = 0xa26794u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e96d MOV ECX,ESI */
    {   /* 0057e96f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e974u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e96fu; recomp_jump(c, 0x57e974u); return;
}
__attribute__((noinline)) void fn_0057e974(X86 *RECOMP_CTX c) {
    {   /* 0057e974 PUSH 0xffb */
        uint32_t v_ = 0xffbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e979 PUSH 0xa26788 */
        uint32_t v_ = 0xa26788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e97e MOV ECX,ESI */
    {   /* 0057e980 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e985u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e980u; recomp_jump(c, 0x57e985u); return;
}
__attribute__((noinline)) void fn_0057e985(X86 *RECOMP_CTX c) {
    {   /* 0057e985 PUSH 0xffc */
        uint32_t v_ = 0xffcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e98a PUSH 0xa2677c */
        uint32_t v_ = 0xa2677cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e98f MOV ECX,ESI */
    {   /* 0057e991 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e996u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e991u; recomp_jump(c, 0x57e996u); return;
}
__attribute__((noinline)) void fn_0057e996(X86 *RECOMP_CTX c) {
    {   /* 0057e996 PUSH 0xffd */
        uint32_t v_ = 0xffdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e99b PUSH 0xa26770 */
        uint32_t v_ = 0xa26770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e9a0 MOV ECX,ESI */
    {   /* 0057e9a2 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e9a7u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e9a2u; recomp_jump(c, 0x57e9a7u); return;
}
__attribute__((noinline)) void fn_0057e9a7(X86 *RECOMP_CTX c) {
    {   /* 0057e9a7 PUSH 0xffe */
        uint32_t v_ = 0xffeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e9ac PUSH 0xa26764 */
        uint32_t v_ = 0xa26764u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e9b1 MOV ECX,ESI */
    {   /* 0057e9b3 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e9b8u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e9b3u; recomp_jump(c, 0x57e9b8u); return;
}
__attribute__((noinline)) void fn_0057e9b8(X86 *RECOMP_CTX c) {
    {   /* 0057e9b8 PUSH 0x1001 */
        uint32_t v_ = 0x1001u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e9bd PUSH 0xa26754 */
        uint32_t v_ = 0xa26754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e9c2 MOV ECX,ESI */
    {   /* 0057e9c4 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e9c9u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e9c4u; recomp_jump(c, 0x57e9c9u); return;
}
__attribute__((noinline)) void fn_0057e9c9(X86 *RECOMP_CTX c) {
    {   /* 0057e9c9 PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e9ce PUSH 0xa26748 */
        uint32_t v_ = 0xa26748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e9d3 MOV ECX,ESI */
    {   /* 0057e9d5 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e9dau);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e9d5u; recomp_jump(c, 0x57e9dau); return;
}
__attribute__((noinline)) void fn_0057e9da(X86 *RECOMP_CTX c) {
    {   /* 0057e9da PUSH 0xff6 */
        uint32_t v_ = 0xff6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e9df PUSH 0xa26740 */
        uint32_t v_ = 0xa26740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e9e4 MOV ECX,ESI */
    {   /* 0057e9e6 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e9ebu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e9e6u; recomp_jump(c, 0x57e9ebu); return;
}
__attribute__((noinline)) void fn_0057e9eb(X86 *RECOMP_CTX c) {
    {   /* 0057e9eb PUSH 0xff1 */
        uint32_t v_ = 0xff1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057e9f0 PUSH 0xa2673c */
        uint32_t v_ = 0xa2673cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057e9f5 MOV ECX,ESI */
    {   /* 0057e9f7 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57e9fcu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57e9f7u; recomp_jump(c, 0x57e9fcu); return;
}
__attribute__((noinline)) void fn_0057e9fc(X86 *RECOMP_CTX c) {
    {   /* 0057e9fc PUSH 0xff2 */
        uint32_t v_ = 0xff2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea01 PUSH 0xa26734 */
        uint32_t v_ = 0xa26734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea06 MOV ECX,ESI */
    {   /* 0057ea08 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea0du);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea08u; recomp_jump(c, 0x57ea0du); return;
}
__attribute__((noinline)) void fn_0057ea0d(X86 *RECOMP_CTX c) {
    {   /* 0057ea0d PUSH 0xff3 */
        uint32_t v_ = 0xff3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea12 PUSH 0xa2672c */
        uint32_t v_ = 0xa2672cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea17 MOV ECX,ESI */
    {   /* 0057ea19 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea1eu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea19u; recomp_jump(c, 0x57ea1eu); return;
}
__attribute__((noinline)) void fn_0057ea1e(X86 *RECOMP_CTX c) {
    {   /* 0057ea1e PUSH 0xff4 */
        uint32_t v_ = 0xff4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea23 PUSH 0xa26724 */
        uint32_t v_ = 0xa26724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea28 MOV ECX,ESI */
    {   /* 0057ea2a CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea2fu);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea2au; recomp_jump(c, 0x57ea2fu); return;
}
__attribute__((noinline)) void fn_0057ea2f(X86 *RECOMP_CTX c) {
    {   /* 0057ea2f PUSH 0xff5 */
        uint32_t v_ = 0xff5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea34 PUSH 0xa2671c */
        uint32_t v_ = 0xa2671cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea39 MOV ECX,ESI */
    {   /* 0057ea3b CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea40u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea3bu; recomp_jump(c, 0x57ea40u); return;
}
__attribute__((noinline)) void fn_0057ea40(X86 *RECOMP_CTX c) {
    {   /* 0057ea40 PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea45 PUSH 0xa26718 */
        uint32_t v_ = 0xa26718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea4a MOV ECX,ESI */
    {   /* 0057ea4c CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea51u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea4cu; recomp_jump(c, 0x57ea51u); return;
}
__attribute__((noinline)) void fn_0057ea51(X86 *RECOMP_CTX c) {
    {   /* 0057ea51 PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea56 PUSH 0xa26714 */
        uint32_t v_ = 0xa26714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea5b MOV ECX,ESI */
    {   /* 0057ea5d CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea62u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea5du; recomp_jump(c, 0x57ea62u); return;
}
__attribute__((noinline)) void fn_0057ea62(X86 *RECOMP_CTX c) {
    {   /* 0057ea62 PUSH 0xfd2 */
        uint32_t v_ = 0xfd2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea67 PUSH 0xa2670c */
        uint32_t v_ = 0xa2670cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea6c MOV ECX,ESI */
    {   /* 0057ea6e CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea73u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea6eu; recomp_jump(c, 0x57ea73u); return;
}
__attribute__((noinline)) void fn_0057ea73(X86 *RECOMP_CTX c) {
    {   /* 0057ea73 PUSH 0x138d */
        uint32_t v_ = 0x138du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea78 PUSH 0xa26704 */
        uint32_t v_ = 0xa26704u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea7d MOV ECX,ESI */
    {   /* 0057ea7f CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea84u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea7fu; recomp_jump(c, 0x57ea84u); return;
}
__attribute__((noinline)) void fn_0057ea84(X86 *RECOMP_CTX c) {
    {   /* 0057ea84 PUSH 0x138a */
        uint32_t v_ = 0x138au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea89 PUSH 0xa26700 */
        uint32_t v_ = 0xa26700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea8e MOV ECX,ESI */
    {   /* 0057ea90 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ea95u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ea90u; recomp_jump(c, 0x57ea95u); return;
}
__attribute__((noinline)) void fn_0057ea95(X86 *RECOMP_CTX c) {
    {   /* 0057ea95 PUSH 0x1389 */
        uint32_t v_ = 0x1389u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ea9a PUSH 0xa266f8 */
        uint32_t v_ = 0xa266f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ea9f MOV ECX,ESI */
    {   /* 0057eaa1 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eaa6u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57eaa1u; recomp_jump(c, 0x57eaa6u); return;
}
__attribute__((noinline)) void fn_0057eaa6(X86 *RECOMP_CTX c) {
    {   /* 0057eaa6 PUSH 0x138e */
        uint32_t v_ = 0x138eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eaab PUSH 0xa266f0 */
        uint32_t v_ = 0xa266f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057eab0 MOV ECX,ESI */
    {   /* 0057eab2 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eab7u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57eab2u; recomp_jump(c, 0x57eab7u); return;
}
__attribute__((noinline)) void fn_0057eab7(X86 *RECOMP_CTX c) {
    {   /* 0057eab7 PUSH 0x138c */
        uint32_t v_ = 0x138cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eabc PUSH 0xa266e8 */
        uint32_t v_ = 0xa266e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057eac1 MOV ECX,ESI */
    {   /* 0057eac3 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eac8u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57eac3u; recomp_jump(c, 0x57eac8u); return;
}
__attribute__((noinline)) void fn_0057eac8(X86 *RECOMP_CTX c) {
    {   /* 0057eac8 PUSH 0x138f */
        uint32_t v_ = 0x138fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eacd PUSH 0xa266e0 */
        uint32_t v_ = 0xa266e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057ead2 MOV ECX,ESI */
    {   /* 0057ead4 CALL 0x57db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ead9u);
        recomp_call(c, 0x57db40u);
    }
    c->eip = 0x57ead4u; recomp_jump(c, 0x57ead9u); return;
}
__attribute__((noinline)) void fn_0057ead9(X86 *RECOMP_CTX c) {
    {   /* 0057ead9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057eada RET */
}
__attribute__((noinline)) void fn_0057eae0(X86 *RECOMP_CTX c) {
    {   /* 0057eae0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eae2 PUSH 0x981c8b */
        uint32_t v_ = 0x981c8bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057eae7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057eaed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057eaee MOV dword ptr FS:[0x0],ESP */
    {   /* 0057eaf5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eaf6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0057eaf7 MOV EBX,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[3])) & 0xffu);  /* 0057eafb MOV AL,byte ptr [EBX] */
    {   /* 0057eafd CMP AL,0x26 */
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
    {   /* 0057eaff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eb00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eb01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x57eb02u; recomp_jump(c, 0x57eba5u); return; }  /* 0057eb02 JNE 0x57eba5 */
    c->eip = 0x57eb02u; recomp_jump(c, 0x57eb08u); return;
}
__attribute__((noinline)) void fn_0057eb08(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1bu;  /* 0057eb08 MOV EAX,0x1b */
    c->eip = 0x57eb08u; recomp_jump(c, 0x57eb0du); return;
}
__attribute__((noinline)) void fn_0057eb0d(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0057eb0d SHL EAX,0x4 */
    c->r[6] = rd32((c->r[0] + 0xae2164u));  /* 0057eb10 MOV ESI,dword ptr [EAX + 0xae2164] */
    {   /* 0057eb16 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57eb18u; recomp_jump(c, 0x57eb46u); return; }  /* 0057eb18 JE 0x57eb46 */
    c->eip = 0x57eb18u; recomp_jump(c, 0x57eb1au); return;
}
__attribute__((noinline)) void fn_0057eb1a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0057eb1a LEA EBX,dword ptr [EBX] */
    c->eip = 0x57eb1au; recomp_jump(c, 0x57eb20u); return;
}
__attribute__((noinline)) void fn_0057eb20(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0057eb20 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0057eb23 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0057eb26 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0057eb29 CMP byte ptr [EAX],0x0 */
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
    c->r[6] = rd32(c->r[6]);  /* 0057eb2c MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x57eb2eu; recomp_jump(c, 0x57eb42u); return; }  /* 0057eb2e JE 0x57eb42 */
    c->eip = 0x57eb2eu; recomp_jump(c, 0x57eb30u); return;
}
__attribute__((noinline)) void fn_0057eb30(X86 *RECOMP_CTX c) {
    {   /* 0057eb30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eb31 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eb32 CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x57eb37u);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x57eb32u; recomp_jump(c, 0x57eb37u); return;
}
__attribute__((noinline)) void fn_0057eb37(X86 *RECOMP_CTX c) {
    {   /* 0057eb37 ADD ESP,0x8 */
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
    {   /* 0057eb3a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57eb3cu; recomp_jump(c, 0x57ec29u); return; }  /* 0057eb3c JE 0x57ec29 */
    c->eip = 0x57eb3cu; recomp_jump(c, 0x57eb42u); return;
}
__attribute__((noinline)) void fn_0057eb42(X86 *RECOMP_CTX c) {
    {   /* 0057eb42 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57eb44u; recomp_jump(c, 0x57eb20u); return; }  /* 0057eb44 JNE 0x57eb20 */
    c->eip = 0x57eb44u; recomp_jump(c, 0x57eb46u); return;
}
__attribute__((noinline)) void fn_0057eb46(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 0057eb46 MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 0057eb4a CMP EBP,-0x1 */
        uint32_t a_ = c->r[5], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57eb4du; recomp_jump(c, 0x57eb5cu); return; }  /* 0057eb4d JNE 0x57eb5c */
    c->eip = 0x57eb4du; recomp_jump(c, 0x57eb4fu); return;
}
__attribute__((noinline)) void fn_0057eb4f(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16(0xabf09eu));  /* 0057eb4f MOVZX EBP,word ptr [0xabf09e] */
    {   /* 0057eb56 ADD EBP,0x2710 */
        uint32_t a_ = c->r[5], b_ = 0x2710u;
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
    c->eip = 0x57eb56u; recomp_jump(c, 0x57eb5cu); return;
}
__attribute__((noinline)) void fn_0057eb5c(X86 *RECOMP_CTX c) {
    {   /* 0057eb5c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eb5e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eb63u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57eb5eu; recomp_jump(c, 0x57eb63u); return;
}
__attribute__((noinline)) void fn_0057eb63(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057eb63 MOV ESI,EAX */
    {   /* 0057eb65 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0057eb68 MOV dword ptr [ESP + 0x24],ESI */
    {   /* 0057eb6c XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057eb6e CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0057eb70 MOV dword ptr [ESP + 0x1c],EDX */
    if (c->eflags_zf) { c->eip = 0x57eb74u; recomp_jump(c, 0x57ec41u); return; }  /* 0057eb74 JE 0x57ec41 */
    c->eip = 0x57eb74u; recomp_jump(c, 0x57eb7au); return;
}
__attribute__((noinline)) void fn_0057eb7a(X86 *RECOMP_CTX c) {
    {   /* 0057eb7a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 0057eb7d MOV ECX,ESP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[4]));  /* 0057eb7f MOV dword ptr [ESP + 0x18],ESP */
    {   /* 0057eb83 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eb84 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0057eb85 MOV dword ptr [ECX],EDX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[2]));  /* 0057eb87 MOV word ptr [ECX + 0x4],DX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[2]));  /* 0057eb8b MOV word ptr [ECX + 0x6],DX */
    {   /* 0057eb8f CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eb94u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57eb8fu; recomp_jump(c, 0x57eb94u); return;
}
__attribute__((noinline)) void fn_0057eb94(X86 *RECOMP_CTX c) {
    {   /* 0057eb94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057eb95 MOV ECX,ESI */
    {   /* 0057eb97 CALL 0x57d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eb9cu);
        recomp_call(c, 0x57d9a0u);
    }
    c->eip = 0x57eb97u; recomp_jump(c, 0x57eb9cu); return;
}
__attribute__((noinline)) void fn_0057eb9c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0057eb9c MOV EDI,EAX */
    {   /* 0057eb9e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57eba0u; recomp_jump(c, 0x57ec43u); return;  /* 0057eba0 JMP 0x57ec43 */
}
__attribute__((noinline)) void fn_0057eba5(X86 *RECOMP_CTX c) {
    {   /* 0057eba5 CMP AL,0x5f */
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
    if (c->eflags_zf) { c->eip = 0x57eba7u; recomp_jump(c, 0x57ebcbu); return; }  /* 0057eba7 JE 0x57ebcb */
    c->eip = 0x57eba7u; recomp_jump(c, 0x57eba9u); return;
}
__attribute__((noinline)) void fn_0057eba9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0057eba9 MOVSX EAX,AL */
    {   /* 0057ebac SUB EAX,0x40 */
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
    {   /* 0057ebaf CMP EAX,0x20 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x57ebb2u; recomp_jump(c, 0x57ebb7u); return; }  /* 0057ebb2 JLE 0x57ebb7 */
    c->eip = 0x57ebb2u; recomp_jump(c, 0x57ebb4u); return;
}
__attribute__((noinline)) void fn_0057ebb4(X86 *RECOMP_CTX c) {
    {   /* 0057ebb4 SUB EAX,0x20 */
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
    c->eip = 0x57ebb4u; recomp_jump(c, 0x57ebb7u); return;
}
__attribute__((noinline)) void fn_0057ebb7(X86 *RECOMP_CTX c) {
    {   /* 0057ebb7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57ebb9u; recomp_jump(c, 0x57ebc4u); return; }  /* 0057ebb9 JL 0x57ebc4 */
    c->eip = 0x57ebb9u; recomp_jump(c, 0x57ebbbu); return;
}
__attribute__((noinline)) void fn_0057ebbb(X86 *RECOMP_CTX c) {
    {   /* 0057ebbb CMP EAX,0x1a */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x57ebbeu; recomp_jump(c, 0x57eb0du); return; }  /* 0057ebbe JLE 0x57eb0d */
    c->eip = 0x57ebbeu; recomp_jump(c, 0x57ebc4u); return;
}
__attribute__((noinline)) void fn_0057ebc4(X86 *RECOMP_CTX c) {
    {   /* 0057ebc4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ebc6u; recomp_jump(c, 0x57eb0du); return;  /* 0057ebc6 JMP 0x57eb0d */
}
__attribute__((noinline)) void fn_0057ebcb(X86 *RECOMP_CTX c) {
    {   /* 0057ebcb XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ebcd CMP word ptr [0xabf09e],DI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x57ebd4u; recomp_jump(c, 0x57eb46u); return; }  /* 0057ebd4 JBE 0x57eb46 */
    c->eip = 0x57ebd4u; recomp_jump(c, 0x57ebdau); return;
}
__attribute__((noinline)) void fn_0057ebda(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0057ebda LEA EBX,dword ptr [EBX] */
    c->eip = 0x57ebdau; recomp_jump(c, 0x57ebe0u); return;
}
__attribute__((noinline)) void fn_0057ebe0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabf098u);  /* 0057ebe0 MOV EAX,dword ptr [0xabf098] */
    c->r[6] = rd32((c->r[0] + c->r[7] * 4u));  /* 0057ebe5 MOV ESI,dword ptr [EAX + EDI*0x4] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057ebe8 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0057ebeb CMP byte ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x57ebeeu; recomp_jump(c, 0x57ec00u); return; }  /* 0057ebee JE 0x57ec00 */
    c->eip = 0x57ebeeu; recomp_jump(c, 0x57ebf0u); return;
}
__attribute__((noinline)) void fn_0057ebf0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0057ebf0 MOV EAX,ECX */
    {   /* 0057ebf2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ebf3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ebf4 CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x57ebf9u);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x57ebf4u; recomp_jump(c, 0x57ebf9u); return;
}
__attribute__((noinline)) void fn_0057ebf9(X86 *RECOMP_CTX c) {
    {   /* 0057ebf9 ADD ESP,0x8 */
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
    {   /* 0057ebfc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ebfeu; recomp_jump(c, 0x57ec11u); return; }  /* 0057ebfe JE 0x57ec11 */
    c->eip = 0x57ebfeu; recomp_jump(c, 0x57ec00u); return;
}
__attribute__((noinline)) void fn_0057ec00(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(0xabf09eu));  /* 0057ec00 MOVZX EDX,word ptr [0xabf09e] */
    {   /* 0057ec07 INC EDI */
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
    {   /* 0057ec08 CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x57ec0au; recomp_jump(c, 0x57ebe0u); return; }  /* 0057ec0a JB 0x57ebe0 */
    c->eip = 0x57ec0au; recomp_jump(c, 0x57ec0cu); return;
}
__attribute__((noinline)) void fn_0057ec0c(X86 *RECOMP_CTX c) {
    c->eip = 0x57ec0cu; recomp_jump(c, 0x57eb46u); return;  /* 0057ec0c JMP 0x57eb46 */
}
__attribute__((noinline)) void fn_0057ec11(X86 *RECOMP_CTX c) {
    {   /* 0057ec11 INC dword ptr [ESI + 0x4] */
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
    c->r[0] = rd32(c->r[6]);  /* 0057ec14 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0057ec16 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057ec1a MOV dword ptr FS:[0x0],ECX */
    {   /* 0057ec21 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ec22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ec23 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0057ec24 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057ec25 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ec28 RET */
}
__attribute__((noinline)) void fn_0057ec29(X86 *RECOMP_CTX c) {
    {   /* 0057ec29 INC dword ptr [EDI + 0x4] */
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
    c->r[0] = rd32(c->r[7]);  /* 0057ec2c MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0057ec2e MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057ec32 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057ec39 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ec3a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ec3b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0057ec3c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057ec3d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ec40 RET */
}
__attribute__((noinline)) void fn_0057ec41(X86 *RECOMP_CTX c) {
    {   /* 0057ec41 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ec41u; recomp_jump(c, 0x57ec43u); return;
}
__attribute__((noinline)) void fn_0057ec43(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 0057ec43 MOV dword ptr [EDI + 0x4],EDX */
    c->r[6] = (uint32_t)(rd16(0xabf09eu));  /* 0057ec46 MOVZX ESI,word ptr [0xabf09e] */
    c->r[1] = (uint32_t)(rd16(0xabf09cu));  /* 0057ec4d MOVZX ECX,word ptr [0xabf09c] */
    {   /* 0057ec54 CMP ESI,ECX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0057ec56 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_cf) { c->eip = 0x57ec5eu; recomp_jump(c, 0x57ec76u); return; }  /* 0057ec5e JB 0x57ec76 */
    c->eip = 0x57ec5eu; recomp_jump(c, 0x57ec60u); return;
}
__attribute__((noinline)) void fn_0057ec60(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(0xabf0a2u));  /* 0057ec60 MOVZX EDX,word ptr [0xabf0a2] */
    {   /* 0057ec67 ADD EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    {   /* 0057ec69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xabf094u;  /* 0057ec6a MOV ECX,0xabf094 */
    {   /* 0057ec6f CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ec74u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x57ec6fu; recomp_jump(c, 0x57ec74u); return;
}
__attribute__((noinline)) void fn_0057ec74(X86 *RECOMP_CTX c) {
    {   /* 0057ec74 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ec74u; recomp_jump(c, 0x57ec76u); return;
}
__attribute__((noinline)) void fn_0057ec76(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(0xabf09eu));  /* 0057ec76 MOVZX EAX,word ptr [0xabf09e] */
    {   /* 0057ec7d CMP ESI,EAX */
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
    c->r[0] = rd32(0xabf098u);  /* 0057ec7f MOV EAX,dword ptr [0xabf098] */
    if (c->eflags_cf) { c->eip = 0x57ec84u; recomp_jump(c, 0x57ec92u); return; }  /* 0057ec84 JB 0x57ec92 */
    c->eip = 0x57ec84u; recomp_jump(c, 0x57ec86u); return;
}
__attribute__((noinline)) void fn_0057ec86(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x1u);  /* 0057ec86 LEA ECX,dword ptr [ESI + 0x1] */
    wr16(0xabf09eu, (uint16_t)((uint16_t)c->r[1]));  /* 0057ec89 MOV word ptr [0xabf09e],CX */
    c->eip = 0x57ec90u; recomp_jump(c, 0x57ec97u); return;  /* 0057ec90 JMP 0x57ec97 */
}
__attribute__((noinline)) void fn_0057ec92(X86 *RECOMP_CTX c) {
    {   /* 0057ec92 CMP dword ptr [EAX + ESI*0x4],EDX */
        uint32_t ad_ = (c->r[0] + c->r[6] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x57ec95u; recomp_jump(c, 0x57ec9eu); return; }  /* 0057ec95 JNE 0x57ec9e */
    c->eip = 0x57ec95u; recomp_jump(c, 0x57ec97u); return;
}
__attribute__((noinline)) void fn_0057ec97(X86 *RECOMP_CTX c) {
    {   /* 0057ec97 INC word ptr [0xabf0a0] */
        uint32_t ad_ = 0xabf0a0u;
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ec97u; recomp_jump(c, 0x57ec9eu); return;
}
__attribute__((noinline)) void fn_0057ec9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0057ec9e MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + c->r[6] * 4u), (uint32_t)(c->r[7]));  /* 0057eca2 MOV dword ptr [EAX + ESI*0x4],EDI */
    {   /* 0057eca5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057eca6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 0057eca7 MOV EAX,EBP */
    {   /* 0057eca9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057ecaa MOV dword ptr FS:[0x0],ECX */
    {   /* 0057ecb1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057ecb2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ecb5 RET */
}
__attribute__((noinline)) void fn_0057ecc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0057ecc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057ecc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ecc8 PUSH 0x981c8b */
        uint32_t v_ = 0x981c8bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eccd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057ecce MOV dword ptr FS:[0x0],ESP */
    {   /* 0057ecd5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ecd6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0057ecd7 MOV EBP,ECX */
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 0057ecd9 MOV ECX,dword ptr [EBP + 0x18] */
    {   /* 0057ecdc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0057ecdd MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0057ece1 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ece3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ece5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0057ece6 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x57ece8u; recomp_jump(c, 0x57ed0fu); return; }  /* 0057ece8 JE 0x57ed0f */
    c->eip = 0x57ece8u; recomp_jump(c, 0x57eceau); return;
}
__attribute__((noinline)) void fn_0057ecea(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0057ecea LEA EBX,dword ptr [EBX] */
    c->eip = 0x57eceau; recomp_jump(c, 0x57ecf0u); return;
}
__attribute__((noinline)) void fn_0057ecf0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x8u);  /* 0057ecf0 LEA EAX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0057ecf3 MOV EAX,dword ptr [EAX] */
    {   /* 0057ecf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 0057ecf7 MOV EDI,ECX */
    c->r[1] = rd32(c->r[1]);  /* 0057ecf9 MOV ECX,dword ptr [ECX] */
    if (c->eflags_zf) { c->eip = 0x57ecfbu; recomp_jump(c, 0x57ed07u); return; }  /* 0057ecfb JE 0x57ed07 */
    c->eip = 0x57ecfbu; recomp_jump(c, 0x57ecfdu); return;
}
__attribute__((noinline)) void fn_0057ecfd(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0x18u)));  /* 0057ecfd MOVZX EDX,word ptr [EAX + 0x18] */
    {   /* 0057ed01 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ed03u; recomp_jump(c, 0x57ed70u); return; }  /* 0057ed03 JE 0x57ed70 */
    c->eip = 0x57ed03u; recomp_jump(c, 0x57ed05u); return;
}
__attribute__((noinline)) void fn_0057ed05(X86 *RECOMP_CTX c) {
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57ed05u; recomp_jump(c, 0x57ed0du); return; }  /* 0057ed05 JG 0x57ed0d */
    c->eip = 0x57ed05u; recomp_jump(c, 0x57ed07u); return;
}
__attribute__((noinline)) void fn_0057ed07(X86 *RECOMP_CTX c) {
    {   /* 0057ed07 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57ed09u; recomp_jump(c, 0x57ecf0u); return; }  /* 0057ed09 JNE 0x57ecf0 */
    c->eip = 0x57ed09u; recomp_jump(c, 0x57ed0bu); return;
}
__attribute__((noinline)) void fn_0057ed0b(X86 *RECOMP_CTX c) {
    c->eip = 0x57ed0bu; recomp_jump(c, 0x57ed0fu); return;  /* 0057ed0b JMP 0x57ed0f */
}
__attribute__((noinline)) void fn_0057ed0d(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0057ed0d MOV BL,0x1 */
    c->eip = 0x57ed0du; recomp_jump(c, 0x57ed0fu); return;
}
__attribute__((noinline)) void fn_0057ed0f(X86 *RECOMP_CTX c) {
    {   /* 0057ed0f PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ed11 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ed16u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57ed11u; recomp_jump(c, 0x57ed16u); return;
}
__attribute__((noinline)) void fn_0057ed16(X86 *RECOMP_CTX c) {
    {   /* 0057ed16 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0057ed19 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0057ed1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0057ed1f MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x57ed27u; recomp_jump(c, 0x57ed35u); return; }  /* 0057ed27 JE 0x57ed35 */
    c->eip = 0x57ed27u; recomp_jump(c, 0x57ed29u); return;
}
__attribute__((noinline)) void fn_0057ed29(X86 *RECOMP_CTX c) {
    {   /* 0057ed29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057ed2a MOV ECX,EAX */
    {   /* 0057ed2c CALL 0x57d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ed31u);
        recomp_call(c, 0x57d890u);
    }
    c->eip = 0x57ed2cu; recomp_jump(c, 0x57ed31u); return;
}
__attribute__((noinline)) void fn_0057ed31(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057ed31 MOV ESI,EAX */
    c->eip = 0x57ed33u; recomp_jump(c, 0x57ed37u); return;  /* 0057ed33 JMP 0x57ed37 */
}
__attribute__((noinline)) void fn_0057ed35(X86 *RECOMP_CTX c) {
    {   /* 0057ed35 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ed35u; recomp_jump(c, 0x57ed37u); return;
}
__attribute__((noinline)) void fn_0057ed37(X86 *RECOMP_CTX c) {
    {   /* 0057ed37 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0057ed39 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0057ed41 MOV dword ptr [ESP + 0x20],ESI */
    if (c->eflags_zf) { c->eip = 0x57ed45u; recomp_jump(c, 0x57ed6eu); return; }  /* 0057ed45 JE 0x57ed6e */
    c->eip = 0x57ed45u; recomp_jump(c, 0x57ed47u); return;
}
__attribute__((noinline)) void fn_0057ed47(X86 *RECOMP_CTX c) {
    {   /* 0057ed47 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0057ed49 MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x57ed4bu; recomp_jump(c, 0x57ed61u); return; }  /* 0057ed4b JE 0x57ed61 */
    c->eip = 0x57ed4bu; recomp_jump(c, 0x57ed4du); return;
}
__attribute__((noinline)) void fn_0057ed4d(X86 *RECOMP_CTX c) {
    {   /* 0057ed4d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ed4fu; recomp_jump(c, 0x57ed61u); return; }  /* 0057ed4f JE 0x57ed61 */
    c->eip = 0x57ed4fu; recomp_jump(c, 0x57ed51u); return;
}
__attribute__((noinline)) void fn_0057ed51(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0057ed51 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0057ed55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ed56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x14u);  /* 0057ed57 LEA ECX,dword ptr [EBP + 0x14] */
    {   /* 0057ed5a CALL 0x53fe10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ed5fu);
        recomp_call(c, 0x53fe10u);
    }
    c->eip = 0x57ed5au; recomp_jump(c, 0x57ed5fu); return;
}
__attribute__((noinline)) void fn_0057ed5f(X86 *RECOMP_CTX c) {
    c->eip = 0x57ed5fu; recomp_jump(c, 0x57ed6eu); return;  /* 0057ed5f JMP 0x57ed6e */
}
__attribute__((noinline)) void fn_0057ed61(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0057ed61 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0057ed65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x14u);  /* 0057ed66 LEA ECX,dword ptr [EBP + 0x14] */
    {   /* 0057ed69 CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ed6eu);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x57ed69u; recomp_jump(c, 0x57ed6eu); return;
}
__attribute__((noinline)) void fn_0057ed6e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057ed6e MOV EAX,ESI */
    c->eip = 0x57ed6eu; recomp_jump(c, 0x57ed70u); return;
}
__attribute__((noinline)) void fn_0057ed70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057ed70 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0057ed74 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ed75 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ed76 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057ed77 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057ed7e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057ed7f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057ed82 RET 0x4 */
}
__attribute__((noinline)) void fn_0057ed90(X86 *RECOMP_CTX c) {
    {   /* 0057ed90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ed92 PUSH 0x981ca8 */
        uint32_t v_ = 0x981ca8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057ed97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057ed9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057ed9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057eda5 SUB ESP,0x8 */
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
    {   /* 0057eda8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eda9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057edab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057edac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0057edad MOV dword ptr [ESP + 0xc],EBX */
    wr16((c->r[4] + 0x10u), (uint16_t)((uint16_t)c->r[3]));  /* 0057edb1 MOV word ptr [ESP + 0x10],BX */
    wr16((c->r[4] + 0x12u), (uint16_t)((uint16_t)c->r[3]));  /* 0057edb6 MOV word ptr [ESP + 0x12],BX */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0057edbb MOV EDI,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0057edbf MOV dword ptr [ESP + 0x1c],EBX */
    {   /* 0057edc3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57edc3u; recomp_jump(c, 0x57edc5u); return;
}
__attribute__((noinline)) void fn_0057edc5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] * 4u + 0xae1770u));  /* 0057edc5 MOV EAX,dword ptr [ESI*0x4 + 0xae1770] */
    {   /* 0057edcc CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57edceu; recomp_jump(c, 0x57eddau); return; }  /* 0057edce JE 0x57edda */
    c->eip = 0x57edceu; recomp_jump(c, 0x57edd0u); return;
}
__attribute__((noinline)) void fn_0057edd0(X86 *RECOMP_CTX c) {
    {   /* 0057edd0 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57edd2u; recomp_jump(c, 0x57ee21u); return; }  /* 0057edd2 JE 0x57ee21 */
    c->eip = 0x57edd2u; recomp_jump(c, 0x57edd4u); return;
}
__attribute__((noinline)) void fn_0057edd4(X86 *RECOMP_CTX c) {
    {   /* 0057edd4 INC ESI */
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
    {   /* 0057edd5 CMP ESI,0x64 */
        uint32_t a_ = c->r[6], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57edd8u; recomp_jump(c, 0x57edc5u); return; }  /* 0057edd8 JL 0x57edc5 */
    c->eip = 0x57edd8u; recomp_jump(c, 0x57eddau); return;
}
__attribute__((noinline)) void fn_0057edda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae210cu);  /* 0057edda MOV EAX,dword ptr [0xae210c] */
    wr32((c->r[0] * 4u + 0xae1770u), (uint32_t)(c->r[7]));  /* 0057eddf MOV dword ptr [EAX*0x4 + 0xae1770],EDI */
    {   /* 0057ede6 INC EAX */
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
    {   /* 0057ede7 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae210cu, (uint32_t)(c->r[0]));  /* 0057edea MOV dword ptr [0xae210c],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57edefu; recomp_jump(c, 0x57ee04u); return; }  /* 0057edef JL 0x57ee04 */
    c->eip = 0x57edefu; recomp_jump(c, 0x57edf1u); return;
}
__attribute__((noinline)) void fn_0057edf1(X86 *RECOMP_CTX c) {
    {   /* 0057edf1 PUSH 0xdf3 */
        uint32_t v_ = 0xdf3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057edf6 PUSH 0xa27074 */
        uint32_t v_ = 0xa27074u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057edfb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057edfc CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee01u);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x57edfcu; recomp_jump(c, 0x57ee01u); return;
}
__attribute__((noinline)) void fn_0057ee01(X86 *RECOMP_CTX c) {
    {   /* 0057ee01 ADD ESP,0xc */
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
    c->eip = 0x57ee01u; recomp_jump(c, 0x57ee04u); return;
}
__attribute__((noinline)) void fn_0057ee04(X86 *RECOMP_CTX c) {
    {   /* 0057ee04 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee05 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee0au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57ee05u; recomp_jump(c, 0x57ee0au); return;
}
__attribute__((noinline)) void fn_0057ee0a(X86 *RECOMP_CTX c) {
    {   /* 0057ee0a ADD ESP,0x4 */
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
    {   /* 0057ee0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057ee0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ee0f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ee11 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0057ee12 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057ee16 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057ee1d ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ee20 RET */
}
__attribute__((noinline)) void fn_0057ee21(X86 *RECOMP_CTX c) {
    {   /* 0057ee21 PUSH 0xa2706c */
        uint32_t v_ = 0xa2706cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee26 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee2bu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x57ee26u; recomp_jump(c, 0x57ee2bu); return;
}
__attribute__((noinline)) void fn_0057ee2b(X86 *RECOMP_CTX c) {
    {   /* 0057ee2b PUSH 0xa27050 */
        uint32_t v_ = 0xa27050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee30 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee35u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x57ee30u; recomp_jump(c, 0x57ee35u); return;
}
__attribute__((noinline)) void fn_0057ee35(X86 *RECOMP_CTX c) {
    {   /* 0057ee35 PUSH 0xa27034 */
        uint32_t v_ = 0xa27034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee3a CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee3fu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x57ee3au; recomp_jump(c, 0x57ee3fu); return;
}
__attribute__((noinline)) void fn_0057ee3f(X86 *RECOMP_CTX c) {
    {   /* 0057ee3f ADD ESP,0xc */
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
    {   /* 0057ee42 CMP ESI,0x64 */
        uint32_t a_ = c->r[6], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x57ee45u; recomp_jump(c, 0x57ee83u); return; }  /* 0057ee45 JGE 0x57ee83 */
    c->eip = 0x57ee45u; recomp_jump(c, 0x57ee47u); return;
}
__attribute__((noinline)) void fn_0057ee47(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] * 4u + 0xae1770u);  /* 0057ee47 LEA ESI,dword ptr [ESI*0x4 + 0xae1770] */
    c->r[7] = c->r[7];  /* 0057ee4e MOV EDI,EDI */
    c->eip = 0x57ee4eu; recomp_jump(c, 0x57ee50u); return;
}
__attribute__((noinline)) void fn_0057ee50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057ee50 MOV EAX,dword ptr [ESI] */
    {   /* 0057ee52 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57ee54u; recomp_jump(c, 0x57ee83u); return; }  /* 0057ee54 JE 0x57ee83 */
    c->eip = 0x57ee54u; recomp_jump(c, 0x57ee56u); return;
}
__attribute__((noinline)) void fn_0057ee56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0057ee56 MOV EAX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0057ee58 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0057ee5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0057ee5c LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0057ee60 PUSH 0xa2702c */
        uint32_t v_ = 0xa2702cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee66 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee6bu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x57ee66u; recomp_jump(c, 0x57ee6bu); return;
}
__attribute__((noinline)) void fn_0057ee6b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0057ee6b MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0057ee6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee70 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee75u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x57ee70u; recomp_jump(c, 0x57ee75u); return;
}
__attribute__((noinline)) void fn_0057ee75(X86 *RECOMP_CTX c) {
    {   /* 0057ee75 ADD ESI,0x4 */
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
    {   /* 0057ee78 ADD ESP,0x10 */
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
    {   /* 0057ee7b CMP ESI,0xae1900 */
        uint32_t a_ = c->r[6], b_ = 0xae1900u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57ee81u; recomp_jump(c, 0x57ee50u); return; }  /* 0057ee81 JL 0x57ee50 */
    c->eip = 0x57ee81u; recomp_jump(c, 0x57ee83u); return;
}
__attribute__((noinline)) void fn_0057ee83(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0057ee83 MOV EAX,dword ptr [EDI] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0057ee85 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0057ee88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0057ee89 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0057ee8d PUSH 0xa26fec */
        uint32_t v_ = 0xa26fecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee93 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ee98u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x57ee93u; recomp_jump(c, 0x57ee98u); return;
}
__attribute__((noinline)) void fn_0057ee98(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0057ee98 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 0057ee9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ee9d CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eea2u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x57ee9du; recomp_jump(c, 0x57eea2u); return;
}
__attribute__((noinline)) void fn_0057eea2(X86 *RECOMP_CTX c) {
    {   /* 0057eea2 PUSH 0xa26fe4 */
        uint32_t v_ = 0xa26fe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eea7 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eeacu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x57eea7u; recomp_jump(c, 0x57eeacu); return;
}
__attribute__((noinline)) void fn_0057eeac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0057eeac MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0057eeaf ADD ESP,0x14 */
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
    {   /* 0057eeb2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57eeb4u; recomp_jump(c, 0x57eec0u); return; }  /* 0057eeb4 JE 0x57eec0 */
    c->eip = 0x57eeb4u; recomp_jump(c, 0x57eeb6u); return;
}
__attribute__((noinline)) void fn_0057eeb6(X86 *RECOMP_CTX c) {
L_0057eeb6: ;
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 0057eeb6 MOV dword ptr [EAX + 0xc],EBX */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0057eeb9 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0057eebc CMP EAX,EBX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0057eeb6u); }  /* 0057eebe JNE 0x57eeb6 */
    c->eip = 0x57eebeu; recomp_jump(c, 0x57eec0u); return;
}
__attribute__((noinline)) void fn_0057eec0(X86 *RECOMP_CTX c) {
    {   /* 0057eec0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eec1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57eec6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57eec1u; recomp_jump(c, 0x57eec6u); return;
}
__attribute__((noinline)) void fn_0057eec6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0057eec6 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0057eeca ADD ESP,0x4 */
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
    {   /* 0057eecd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057eece POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0057eecf MOV AL,0x1 */
    {   /* 0057eed1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057eed2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057eed9 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057eedc RET */
}
__attribute__((noinline)) void fn_0057eee0(X86 *RECOMP_CTX c) {
    {   /* 0057eee0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eee2 PUSH 0x981ccb */
        uint32_t v_ = 0x981ccbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057eee7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057eeed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057eeee MOV dword ptr FS:[0x0],ESP */
    {   /* 0057eef5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eef6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057eef7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057eef8 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0057eefa MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0057eefd MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0057ef00 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ef02 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef04u; recomp_jump(c, 0x57ef69u); return; }  /* 0057ef04 JE 0x57ef69 */
    c->eip = 0x57ef04u; recomp_jump(c, 0x57ef06u); return;
}
__attribute__((noinline)) void fn_0057ef06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0057ef06 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0057ef09 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0057ef0c CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57ef0eu; recomp_jump(c, 0x57ef61u); return; }  /* 0057ef0e JE 0x57ef61 */
    c->eip = 0x57ef0eu; recomp_jump(c, 0x57ef10u); return;
}
__attribute__((noinline)) void fn_0057ef10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0057ef10 MOV ECX,dword ptr [EAX] */
    {   /* 0057ef12 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef14u; recomp_jump(c, 0x57ef1cu); return; }  /* 0057ef14 JE 0x57ef1c */
    c->eip = 0x57ef14u; recomp_jump(c, 0x57ef16u); return;
}
__attribute__((noinline)) void fn_0057ef16(X86 *RECOMP_CTX c) {
L_0057ef16: ;
    c->r[1] = rd32(c->r[1]);  /* 0057ef16 MOV ECX,dword ptr [ECX] */
    {   /* 0057ef18 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057ef16u); }  /* 0057ef1a JNE 0x57ef16 */
    c->eip = 0x57ef1au; recomp_jump(c, 0x57ef1cu); return;
}
__attribute__((noinline)) void fn_0057ef1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0057ef1c MOV ECX,dword ptr [EAX] */
    {   /* 0057ef1e CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef20u; recomp_jump(c, 0x57ef28u); return; }  /* 0057ef20 JE 0x57ef28 */
    c->eip = 0x57ef20u; recomp_jump(c, 0x57ef22u); return;
}
__attribute__((noinline)) void fn_0057ef22(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0057ef22 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0057ef25 MOV dword ptr [ECX + 0x4],EDX */
    c->eip = 0x57ef25u; recomp_jump(c, 0x57ef28u); return;
}
__attribute__((noinline)) void fn_0057ef28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0057ef28 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0057ef2b CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef2du; recomp_jump(c, 0x57ef33u); return; }  /* 0057ef2d JE 0x57ef33 */
    c->eip = 0x57ef2du; recomp_jump(c, 0x57ef2fu); return;
}
__attribute__((noinline)) void fn_0057ef2f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0057ef2f MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0057ef31 MOV dword ptr [ECX],EDX */
    c->eip = 0x57ef31u; recomp_jump(c, 0x57ef33u); return;
}
__attribute__((noinline)) void fn_0057ef33(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0057ef33 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0057ef36 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef38u; recomp_jump(c, 0x57ef40u); return; }  /* 0057ef38 JE 0x57ef40 */
    c->eip = 0x57ef38u; recomp_jump(c, 0x57ef3au); return;
}
__attribute__((noinline)) void fn_0057ef3a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x14u));  /* 0057ef3a MOV EDX,dword ptr [EAX + 0x14] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[2]));  /* 0057ef3d MOV dword ptr [ECX + 0x14],EDX */
    c->eip = 0x57ef3du; recomp_jump(c, 0x57ef40u); return;
}
__attribute__((noinline)) void fn_0057ef40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0057ef40 MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 0057ef43 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef45u; recomp_jump(c, 0x57ef4du); return; }  /* 0057ef45 JE 0x57ef4d */
    c->eip = 0x57ef45u; recomp_jump(c, 0x57ef47u); return;
}
__attribute__((noinline)) void fn_0057ef47(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x10u));  /* 0057ef47 MOV EDX,dword ptr [EAX + 0x10] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 0057ef4a MOV dword ptr [ECX + 0x10],EDX */
    c->eip = 0x57ef4au; recomp_jump(c, 0x57ef4du); return;
}
__attribute__((noinline)) void fn_0057ef4d(X86 *RECOMP_CTX c) {
    {   /* 0057ef4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0057ef4e MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0057ef50 MOV dword ptr [EAX + 0x4],EDI */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[7]));  /* 0057ef53 MOV dword ptr [EAX + 0x10],EDI */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[7]));  /* 0057ef56 MOV dword ptr [EAX + 0x14],EDI */
    {   /* 0057ef59 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ef5eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57ef59u; recomp_jump(c, 0x57ef5eu); return;
}
__attribute__((noinline)) void fn_0057ef5e(X86 *RECOMP_CTX c) {
    {   /* 0057ef5e ADD ESP,0x4 */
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
    c->eip = 0x57ef5eu; recomp_jump(c, 0x57ef61u); return;
}
__attribute__((noinline)) void fn_0057ef61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0057ef61 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0057ef64 CMP dword ptr [EAX + 0x4],EDI */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x57ef67u; recomp_jump(c, 0x57ef06u); return; }  /* 0057ef67 JNE 0x57ef06 */
    c->eip = 0x57ef67u; recomp_jump(c, 0x57ef69u); return;
}
__attribute__((noinline)) void fn_0057ef69(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0057ef69 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0057ef6c CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef6eu; recomp_jump(c, 0x57ef7eu); return; }  /* 0057ef6e JE 0x57ef7e */
    c->eip = 0x57ef6eu; recomp_jump(c, 0x57ef70u); return;
}
__attribute__((noinline)) void fn_0057ef70(X86 *RECOMP_CTX c) {
    {   /* 0057ef70 CALL 0x57c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ef75u);
        recomp_call(c, 0x57c260u);
    }
    c->eip = 0x57ef70u; recomp_jump(c, 0x57ef75u); return;
}
__attribute__((noinline)) void fn_0057ef75(X86 *RECOMP_CTX c) {
    {   /* 0057ef75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ef76 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ef7bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57ef76u; recomp_jump(c, 0x57ef7bu); return;
}
__attribute__((noinline)) void fn_0057ef7b(X86 *RECOMP_CTX c) {
    {   /* 0057ef7b ADD ESP,0x4 */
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
    c->eip = 0x57ef7bu; recomp_jump(c, 0x57ef7eu); return;
}
__attribute__((noinline)) void fn_0057ef7e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0057ef7e MOV ECX,dword ptr [ESI + 0x14] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[7]));  /* 0057ef81 MOV dword ptr [ESI + 0x10],EDI */
    {   /* 0057ef84 CMP dword ptr [ECX + 0x14],EDI */
        uint32_t ad_ = (c->r[1] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x57ef87u; recomp_jump(c, 0x57eff3u); return; }  /* 0057ef87 JE 0x57eff3 */
    c->eip = 0x57ef87u; recomp_jump(c, 0x57ef89u); return;
}
__attribute__((noinline)) void fn_0057ef89(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0057ef89 LEA ESP,dword ptr [ESP] */
    c->eip = 0x57ef89u; recomp_jump(c, 0x57ef90u); return;
}
__attribute__((noinline)) void fn_0057ef90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 0057ef90 MOV EDX,dword ptr [ESI + 0x14] */
    c->r[0] = rd32((c->r[2] + 0x14u));  /* 0057ef93 MOV EAX,dword ptr [EDX + 0x14] */
    {   /* 0057ef96 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57ef98u; recomp_jump(c, 0x57efebu); return; }  /* 0057ef98 JE 0x57efeb */
    c->eip = 0x57ef98u; recomp_jump(c, 0x57ef9au); return;
}
__attribute__((noinline)) void fn_0057ef9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0057ef9a MOV ECX,dword ptr [EAX] */
    {   /* 0057ef9c CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ef9eu; recomp_jump(c, 0x57efa6u); return; }  /* 0057ef9e JE 0x57efa6 */
    c->eip = 0x57ef9eu; recomp_jump(c, 0x57efa0u); return;
}
__attribute__((noinline)) void fn_0057efa0(X86 *RECOMP_CTX c) {
L_0057efa0: ;
    c->r[1] = rd32(c->r[1]);  /* 0057efa0 MOV ECX,dword ptr [ECX] */
    {   /* 0057efa2 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057efa0u); }  /* 0057efa4 JNE 0x57efa0 */
    c->eip = 0x57efa4u; recomp_jump(c, 0x57efa6u); return;
}
__attribute__((noinline)) void fn_0057efa6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0057efa6 MOV ECX,dword ptr [EAX] */
    {   /* 0057efa8 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57efaau; recomp_jump(c, 0x57efb2u); return; }  /* 0057efaa JE 0x57efb2 */
    c->eip = 0x57efaau; recomp_jump(c, 0x57efacu); return;
}
__attribute__((noinline)) void fn_0057efac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0057efac MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0057efaf MOV dword ptr [ECX + 0x4],EDX */
    c->eip = 0x57efafu; recomp_jump(c, 0x57efb2u); return;
}
__attribute__((noinline)) void fn_0057efb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0057efb2 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0057efb5 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57efb7u; recomp_jump(c, 0x57efbdu); return; }  /* 0057efb7 JE 0x57efbd */
    c->eip = 0x57efb7u; recomp_jump(c, 0x57efb9u); return;
}
__attribute__((noinline)) void fn_0057efb9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0057efb9 MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0057efbb MOV dword ptr [ECX],EDX */
    c->eip = 0x57efbbu; recomp_jump(c, 0x57efbdu); return;
}
__attribute__((noinline)) void fn_0057efbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0057efbd MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0057efc0 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57efc2u; recomp_jump(c, 0x57efcau); return; }  /* 0057efc2 JE 0x57efca */
    c->eip = 0x57efc2u; recomp_jump(c, 0x57efc4u); return;
}
__attribute__((noinline)) void fn_0057efc4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x14u));  /* 0057efc4 MOV EDX,dword ptr [EAX + 0x14] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[2]));  /* 0057efc7 MOV dword ptr [ECX + 0x14],EDX */
    c->eip = 0x57efc7u; recomp_jump(c, 0x57efcau); return;
}
__attribute__((noinline)) void fn_0057efca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0057efca MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 0057efcd CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57efcfu; recomp_jump(c, 0x57efd7u); return; }  /* 0057efcf JE 0x57efd7 */
    c->eip = 0x57efcfu; recomp_jump(c, 0x57efd1u); return;
}
__attribute__((noinline)) void fn_0057efd1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x10u));  /* 0057efd1 MOV EDX,dword ptr [EAX + 0x10] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 0057efd4 MOV dword ptr [ECX + 0x10],EDX */
    c->eip = 0x57efd4u; recomp_jump(c, 0x57efd7u); return;
}
__attribute__((noinline)) void fn_0057efd7(X86 *RECOMP_CTX c) {
    {   /* 0057efd7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0057efd8 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0057efda MOV dword ptr [EAX + 0x4],EDI */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[7]));  /* 0057efdd MOV dword ptr [EAX + 0x10],EDI */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[7]));  /* 0057efe0 MOV dword ptr [EAX + 0x14],EDI */
    {   /* 0057efe3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57efe8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57efe3u; recomp_jump(c, 0x57efe8u); return;
}
__attribute__((noinline)) void fn_0057efe8(X86 *RECOMP_CTX c) {
    {   /* 0057efe8 ADD ESP,0x4 */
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
    c->eip = 0x57efe8u; recomp_jump(c, 0x57efebu); return;
}
__attribute__((noinline)) void fn_0057efeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0057efeb MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0057efee CMP dword ptr [EAX + 0x14],EDI */
        uint32_t ad_ = (c->r[0] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x57eff1u; recomp_jump(c, 0x57ef90u); return; }  /* 0057eff1 JNE 0x57ef90 */
    c->eip = 0x57eff1u; recomp_jump(c, 0x57eff3u); return;
}
__attribute__((noinline)) void fn_0057eff3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0057eff3 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0057eff6 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57eff8u; recomp_jump(c, 0x57f008u); return; }  /* 0057eff8 JE 0x57f008 */
    c->eip = 0x57eff8u; recomp_jump(c, 0x57effau); return;
}
__attribute__((noinline)) void fn_0057effa(X86 *RECOMP_CTX c) {
    {   /* 0057effa CALL 0x57c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x57efffu);
        recomp_call(c, 0x57c260u);
    }
    c->eip = 0x57effau; recomp_jump(c, 0x57efffu); return;
}
__attribute__((noinline)) void fn_0057efff(X86 *RECOMP_CTX c) {
    {   /* 0057efff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f000 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f005u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57f000u; recomp_jump(c, 0x57f005u); return;
}
__attribute__((noinline)) void fn_0057f005(X86 *RECOMP_CTX c) {
    {   /* 0057f005 ADD ESP,0x4 */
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
    c->eip = 0x57f005u; recomp_jump(c, 0x57f008u); return;
}
__attribute__((noinline)) void fn_0057f008(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[7]));  /* 0057f008 MOV dword ptr [ESI + 0x14],EDI */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057f00b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0057f00e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f00f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f014u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57f00fu; recomp_jump(c, 0x57f014u); return;
}
__attribute__((noinline)) void fn_0057f014(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0057f014 MOV dword ptr [ESI + 0x8],EDI */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[7]));  /* 0057f017 MOV word ptr [ESI + 0xe],DI */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[7]));  /* 0057f01b MOV word ptr [ESI + 0xc],DI */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0057f01f MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0057f021 MOV dword ptr [ESI + 0x4],EDI */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057f024 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0057f027 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f028 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f02du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57f028u; recomp_jump(c, 0x57f02du); return;
}
__attribute__((noinline)) void fn_0057f02d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0057f02d MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0057f031 ADD ESP,0x8 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0057f034 MOV dword ptr [ESI + 0x8],EDI */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[7]));  /* 0057f037 MOV word ptr [ESI + 0xe],DI */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[7]));  /* 0057f03b MOV word ptr [ESI + 0xc],DI */
    {   /* 0057f03f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057f040 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057f041 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057f048 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057f04b RET */
}
__attribute__((noinline)) void fn_0057f050(X86 *RECOMP_CTX c) {
    {   /* 0057f050 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0057f051 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0057f053 MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x5u))) & 0xffu);  /* 0057f055 MOV CL,byte ptr [EAX + 0x5] */
    {   /* 0057f058 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f05au; recomp_jump(c, 0x57f198u); return; }  /* 0057f05a JNE 0x57f198 */
    c->eip = 0x57f05au; recomp_jump(c, 0x57f060u); return;
}
__attribute__((noinline)) void fn_0057f060(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x14u));  /* 0057f060 MOV ECX,dword ptr [EDI + 0x14] */
    {   /* 0057f063 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0057f064 MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 0057f067 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f069 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x57f06au; recomp_jump(c, 0x57f151u); return; }  /* 0057f06a JE 0x57f151 */
    c->eip = 0x57f06au; recomp_jump(c, 0x57f070u); return;
}
__attribute__((noinline)) void fn_0057f070(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[7] + 0x18u))) & 0xffffu);  /* 0057f070 MOV SI,word ptr [EDI + 0x18] */
    {   /* 0057f074 CMP SI,0xfde */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0xfdeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f079u; recomp_jump(c, 0x57f0b4u); return; }  /* 0057f079 JE 0x57f0b4 */
    c->eip = 0x57f079u; recomp_jump(c, 0x57f07bu); return;
}
__attribute__((noinline)) void fn_0057f07b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0xcu))) & 0xffffu);  /* 0057f07b MOV AX,word ptr [EDI + 0xc] */
    {   /* 0057f07f CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x57f083u; recomp_jump(c, 0x57f09bu); return; }  /* 0057f083 JNE 0x57f09b */
    c->eip = 0x57f083u; recomp_jump(c, 0x57f085u); return;
}
__attribute__((noinline)) void fn_0057f085(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0057f085 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0057f088 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x57f08bu; recomp_jump(c, 0x57f090u); return;  /* 0057f08b JMP 0x57f090 */
}
__attribute__((noinline)) void fn_0057f090(X86 *RECOMP_CTX c) {
L_0057f090: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0057f090 MOV CL,byte ptr [EAX] */
    {   /* 0057f092 INC EAX */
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
    {   /* 0057f093 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f090u); }  /* 0057f095 JNE 0x57f090 */
    c->eip = 0x57f095u; recomp_jump(c, 0x57f097u); return;
}
__attribute__((noinline)) void fn_0057f097(X86 *RECOMP_CTX c) {
    {   /* 0057f097 SUB EAX,EDX */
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
    c->eip = 0x57f099u; recomp_jump(c, 0x57f09eu); return;  /* 0057f099 JMP 0x57f09e */
}
__attribute__((noinline)) void fn_0057f09b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0057f09b MOVZX EAX,AX */
    c->eip = 0x57f09bu; recomp_jump(c, 0x57f09eu); return;
}
__attribute__((noinline)) void fn_0057f09e(X86 *RECOMP_CTX c) {
    {   /* 0057f09e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57f0a0u; recomp_jump(c, 0x57f0b4u); return; }  /* 0057f0a0 JA 0x57f0b4 */
    c->eip = 0x57f0a0u; recomp_jump(c, 0x57f0a2u); return;
}
__attribute__((noinline)) void fn_0057f0a2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x1au))) & 0xffu);  /* 0057f0a2 MOV AL,byte ptr [EDI + 0x1a] */
    {   /* 0057f0a5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f0a7u; recomp_jump(c, 0x57f0b4u); return; }  /* 0057f0a7 JE 0x57f0b4 */
    c->eip = 0x57f0a7u; recomp_jump(c, 0x57f0a9u); return;
}
__attribute__((noinline)) void fn_0057f0a9(X86 *RECOMP_CTX c) {
    {   /* 0057f0a9 CMP SI,0xfe6 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0xfe6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f0aeu; recomp_jump(c, 0x57f140u); return; }  /* 0057f0ae JNE 0x57f140 */
    c->eip = 0x57f0aeu; recomp_jump(c, 0x57f0b4u); return;
}
__attribute__((noinline)) void fn_0057f0b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0057f0b4 MOV EAX,dword ptr [EBP] */
    {   /* 0057f0b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[5];  /* 0057f0b9 MOV ESI,EBP */
    if (c->eflags_zf) { c->eip = 0x57f0bbu; recomp_jump(c, 0x57f0c8u); return; }  /* 0057f0bb JE 0x57f0c8 */
    c->eip = 0x57f0bbu; recomp_jump(c, 0x57f0bdu); return;
}
__attribute__((noinline)) void fn_0057f0bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0057f0bd LEA ECX,dword ptr [ECX] */
    c->eip = 0x57f0bdu; recomp_jump(c, 0x57f0c0u); return;
}
__attribute__((noinline)) void fn_0057f0c0(X86 *RECOMP_CTX c) {
L_0057f0c0: ;
    c->r[6] = c->r[0];  /* 0057f0c0 MOV ESI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 0057f0c2 MOV EAX,dword ptr [ESI] */
    {   /* 0057f0c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f0c0u); }  /* 0057f0c6 JNE 0x57f0c0 */
    c->eip = 0x57f0c6u; recomp_jump(c, 0x57f0c8u); return;
}
__attribute__((noinline)) void fn_0057f0c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057f0c8 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0057f0cb MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0057f0ce ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    {   /* 0057f0d1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f0d3u; recomp_jump(c, 0x57f0e7u); return; }  /* 0057f0d3 JE 0x57f0e7 */
    c->eip = 0x57f0d3u; recomp_jump(c, 0x57f0d5u); return;
}
__attribute__((noinline)) void fn_0057f0d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0057f0d5 MOV EAX,dword ptr [EAX] */
    {   /* 0057f0d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f0d9u; recomp_jump(c, 0x57f0e7u); return; }  /* 0057f0d9 JE 0x57f0e7 */
    c->eip = 0x57f0d9u; recomp_jump(c, 0x57f0dbu); return;
}
__attribute__((noinline)) void fn_0057f0db(X86 *RECOMP_CTX c) {
    {   /* 0057f0db PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f0dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f0dd CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x57f0e2u);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x57f0ddu; recomp_jump(c, 0x57f0e2u); return;
}
__attribute__((noinline)) void fn_0057f0e2(X86 *RECOMP_CTX c) {
    {   /* 0057f0e2 ADD ESP,0x8 */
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
    c->eip = 0x57f0e5u; recomp_jump(c, 0x57f0f2u); return;  /* 0057f0e5 JMP 0x57f0f2 */
}
__attribute__((noinline)) void fn_0057f0e7(X86 *RECOMP_CTX c) {
    {   /* 0057f0e7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f0e9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0057f0eb SETE AL */
    c->r[0] = (c->r[0] + c->r[0] + 0xffffffffu);  /* 0057f0ee LEA EAX,dword ptr [EAX + EAX*0x1 + -0x1] */
    c->eip = 0x57f0eeu; recomp_jump(c, 0x57f0f2u); return;
}
__attribute__((noinline)) void fn_0057f0f2(X86 *RECOMP_CTX c) {
    {   /* 0057f0f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f0f4u; recomp_jump(c, 0x57f146u); return; }  /* 0057f0f4 JE 0x57f146 */
    c->eip = 0x57f0f4u; recomp_jump(c, 0x57f0f6u); return;
}
__attribute__((noinline)) void fn_0057f0f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0057f0f6 MOV EDX,dword ptr [EDI + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057f0f9 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0057f0fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f0fe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f0ff ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 0057f102 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f107u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57f102u; recomp_jump(c, 0x57f107u); return;
}
__attribute__((noinline)) void fn_0057f107(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057f107 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0057f10a MOV dword ptr [EAX + 0x4],0x0 */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057f111 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 0057f114 MOV ECX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[1]);  /* 0057f116 MOV EDX,dword ptr [ECX] */
    {   /* 0057f118 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57f11bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57f118u; recomp_jump(c, 0x57f11bu); return;
}
__attribute__((noinline)) void fn_0057f11b(X86 *RECOMP_CTX c) {
    {   /* 0057f11b CMP EAX,0x387 */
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
    if (!c->eflags_zf) { c->eip = 0x57f120u; recomp_jump(c, 0x57f12bu); return; }  /* 0057f120 JNE 0x57f12b */
    c->eip = 0x57f120u; recomp_jump(c, 0x57f122u); return;
}
__attribute__((noinline)) void fn_0057f122(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057f122 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0057f125 MOV EAX,dword ptr [EAX] */
    {   /* 0057f127 OR dword ptr [EAX + 0x2c],0x2 */
        uint32_t ad_ = (c->r[0] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57f127u; recomp_jump(c, 0x57f12bu); return;
}
__attribute__((noinline)) void fn_0057f12b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0057f12b MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0057f12e CMP word ptr [ECX + 0x18],0xfe6 */
        uint32_t ad_ = (c->r[1] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0xfe6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f134u; recomp_jump(c, 0x57f146u); return; }  /* 0057f134 JNE 0x57f146 */
    c->eip = 0x57f134u; recomp_jump(c, 0x57f136u); return;
}
__attribute__((noinline)) void fn_0057f136(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[1];  /* 0057f136 MOV EDX,ECX */
    c->r[0] = rd32(c->r[2]);  /* 0057f138 MOV EAX,dword ptr [EDX] */
    {   /* 0057f13a OR dword ptr [EAX + 0x2c],0x20 */
        uint32_t ad_ = (c->r[0] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57f13eu; recomp_jump(c, 0x57f146u); return;  /* 0057f13e JMP 0x57f146 */
}
__attribute__((noinline)) void fn_0057f140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0057f140 MOV EAX,dword ptr [EDI + 0x4] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0057f143 MOV dword ptr [EBP + 0x8],EAX */
    c->eip = 0x57f143u; recomp_jump(c, 0x57f146u); return;
}
__attribute__((noinline)) void fn_0057f146(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x14u));  /* 0057f146 MOV EBP,dword ptr [EBP + 0x14] */
    {   /* 0057f149 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f14bu; recomp_jump(c, 0x57f070u); return; }  /* 0057f14b JNE 0x57f070 */
    c->eip = 0x57f14bu; recomp_jump(c, 0x57f151u); return;
}
__attribute__((noinline)) void fn_0057f151(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x14u));  /* 0057f151 MOV ECX,dword ptr [EDI + 0x14] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0057f154 MOV ESI,dword ptr [ECX + 0x14] */
    {   /* 0057f157 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f159 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f15bu; recomp_jump(c, 0x57f196u); return; }  /* 0057f15b JE 0x57f196 */
    c->eip = 0x57f15bu; recomp_jump(c, 0x57f15du); return;
}
__attribute__((noinline)) void fn_0057f15d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0057f15d LEA ECX,dword ptr [ECX] */
    c->eip = 0x57f15du; recomp_jump(c, 0x57f160u); return;
}
__attribute__((noinline)) void fn_0057f160(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0057f160 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0057f163 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f165 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f167u; recomp_jump(c, 0x57f18du); return; }  /* 0057f167 JE 0x57f18d */
    c->eip = 0x57f167u; recomp_jump(c, 0x57f169u); return;
}
__attribute__((noinline)) void fn_0057f169(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057f169 MOV EAX,dword ptr [ESI] */
    {   /* 0057f16b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0057f16d MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x57f16fu; recomp_jump(c, 0x57f179u); return; }  /* 0057f16f JE 0x57f179 */
    c->eip = 0x57f16fu; recomp_jump(c, 0x57f171u); return;
}
__attribute__((noinline)) void fn_0057f171(X86 *RECOMP_CTX c) {
L_0057f171: ;
    c->r[1] = c->r[0];  /* 0057f171 MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0057f173 MOV EAX,dword ptr [ECX] */
    {   /* 0057f175 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f171u); }  /* 0057f177 JNE 0x57f171 */
    c->eip = 0x57f177u; recomp_jump(c, 0x57f179u); return;
}
__attribute__((noinline)) void fn_0057f179(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0057f179 MOV EDI,dword ptr [ECX + 0x8] */
    {   /* 0057f17c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f17eu; recomp_jump(c, 0x57f18du); return; }  /* 0057f17e JE 0x57f18d */
    c->eip = 0x57f17eu; recomp_jump(c, 0x57f180u); return;
}
__attribute__((noinline)) void fn_0057f180(X86 *RECOMP_CTX c) {
    {   /* 0057f180 CMP EDI,EDX */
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
    if (c->eflags_zf) { c->eip = 0x57f182u; recomp_jump(c, 0x57f18du); return; }  /* 0057f182 JE 0x57f18d */
    c->eip = 0x57f182u; recomp_jump(c, 0x57f184u); return;
}
__attribute__((noinline)) void fn_0057f184(X86 *RECOMP_CTX c) {
    {   /* 0057f184 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0057f186 MOV ECX,EDI */
    {   /* 0057f188 CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f18du);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57f188u; recomp_jump(c, 0x57f18du); return;
}
__attribute__((noinline)) void fn_0057f18d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x14u));  /* 0057f18d MOV ESI,dword ptr [ESI + 0x14] */
    {   /* 0057f190 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[7];  /* 0057f192 MOV EDX,EDI */
    if (!c->eflags_zf) { c->eip = 0x57f194u; recomp_jump(c, 0x57f160u); return; }  /* 0057f194 JNE 0x57f160 */
    c->eip = 0x57f194u; recomp_jump(c, 0x57f196u); return;
}
__attribute__((noinline)) void fn_0057f196(X86 *RECOMP_CTX c) {
    {   /* 0057f196 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057f197 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x57f197u; recomp_jump(c, 0x57f198u); return;
}
__attribute__((noinline)) void fn_0057f198(X86 *RECOMP_CTX c) {
    {   /* 0057f198 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057f199 RET */
}
__attribute__((noinline)) void fn_0057f1a0(X86 *RECOMP_CTX c) {
    {   /* 0057f1a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0057f1a1 MOV EBP,ESP */
    {   /* 0057f1a3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f1a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f1a8 PUSH 0x981d0c */
        uint32_t v_ = 0x981d0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057f1ad MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057f1b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057f1b4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0057f1bb SUB ESP,0x158 */
        uint32_t a_ = c->r[4], b_ = 0x158u;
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
    c->r[0] = rd32(0xad3404u);  /* 0057f1c1 MOV EAX,dword ptr [0xad3404] */
    {   /* 0057f1c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f1c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[0]));  /* 0057f1c8 MOV dword ptr [ESP + 0x158],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae2110u)) & 0xffu);  /* 0057f1cf MOV AL,byte ptr [0xae2110] */
    {   /* 0057f1d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057f1d5 MOV ESI,ECX */
    {   /* 0057f1d7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f1d9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0057f1db MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x57f1dfu; recomp_jump(c, 0x57f1edu); return; }  /* 0057f1df JE 0x57f1ed */
    c->eip = 0x57f1dfu; recomp_jump(c, 0x57f1e1u); return;
}
__attribute__((noinline)) void fn_0057f1e1(X86 *RECOMP_CTX c) {
    {   /* 0057f1e1 CMP word ptr [ESI + 0x18],0xfa2 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0xfa2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f1e7u; recomp_jump(c, 0x57fbddu); return; }  /* 0057f1e7 JNE 0x57fbdd */
    c->eip = 0x57f1e7u; recomp_jump(c, 0x57f1edu); return;
}
__attribute__((noinline)) void fn_0057f1ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057f1ed MOV EAX,dword ptr [ESI] */
    {   /* 0057f1ef CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57f1f1u; recomp_jump(c, 0x57fbddu); return; }  /* 0057f1f1 JE 0x57fbdd */
    c->eip = 0x57f1f1u; recomp_jump(c, 0x57f1f7u); return;
}
__attribute__((noinline)) void fn_0057f1f7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x5u))) & 0xffu);  /* 0057f1f7 MOV CL,byte ptr [EAX + 0x5] */
    {   /* 0057f1fa TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f1fcu; recomp_jump(c, 0x57fbddu); return; }  /* 0057f1fc JNE 0x57fbdd */
    c->eip = 0x57f1fcu; recomp_jump(c, 0x57f202u); return;
}
__attribute__((noinline)) void fn_0057f202(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[7]));  /* 0057f202 MOV dword ptr [ESP + 0x50],EDI */
    wr16((c->r[4] + 0x54u), (uint16_t)((uint16_t)c->r[7]));  /* 0057f206 MOV word ptr [ESP + 0x54],DI */
    wr16((c->r[4] + 0x56u), (uint16_t)((uint16_t)c->r[7]));  /* 0057f20b MOV word ptr [ESP + 0x56],DI */
    {   /* 0057f210 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x170u), (uint32_t)(c->r[7]));  /* 0057f211 MOV dword ptr [ESP + 0x170],EDI */
    {   /* 0057f218 CALL 0x57ed90 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f21du);
        recomp_call(c, 0x57ed90u);
    }
    c->eip = 0x57f218u; recomp_jump(c, 0x57f21du); return;
}
__attribute__((noinline)) void fn_0057f21d(X86 *RECOMP_CTX c) {
    {   /* 0057f21d ADD ESP,0x4 */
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
    {   /* 0057f220 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f222u; recomp_jump(c, 0x57f22au); return; }  /* 0057f222 JE 0x57f22a */
    c->eip = 0x57f222u; recomp_jump(c, 0x57f224u); return;
}
__attribute__((noinline)) void fn_0057f224(X86 *RECOMP_CTX c) {
    {   /* 0057f224 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x57f225u; recomp_jump(c, 0x57fbd5u); return;  /* 0057f225 JMP 0x57fbd5 */
}
__attribute__((noinline)) void fn_0057f22a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0057f22a MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0057f22d MOV dword ptr [ESP + 0x44],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 0057f231 MOV dword ptr [ESP + 0x3c],EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 0057f235 MOV dword ptr [ESP + 0x34],EDI */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0057f239 MOV dword ptr [ESP + 0x38],EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xa266d4u));  /* 0057f23d MOV dword ptr [ESP + 0x30],0xa266d4 */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0057f245 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0057f248 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0057f24b CMP EAX,EDI */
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
    wr8((c->r[4] + 0x16cu), (uint8_t)(0x1u));  /* 0057f24d MOV byte ptr [ESP + 0x16c],0x1 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0057f255 MOV dword ptr [ESP + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x57f259u; recomp_jump(c, 0x57fb0cu); return; }  /* 0057f259 JE 0x57fb0c */
    c->eip = 0x57f259u; recomp_jump(c, 0x57f25fu); return;
}
__attribute__((noinline)) void fn_0057f25f(X86 *RECOMP_CTX c) {
    ;  /* 0057f25f NOP */
    c->eip = 0x57f25fu; recomp_jump(c, 0x57f260u); return;
}
__attribute__((noinline)) void fn_0057f260(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0057f260 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[3] = rd32((c->r[2] + 0xcu));  /* 0057f264 MOV EBX,dword ptr [EDX + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0057f267 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0057f26a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0057f26c MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0057f270 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0057f274 MOV dword ptr [ESP + 0x1c],EDI */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[7]));  /* 0057f278 MOV word ptr [ESP + 0x20],DI */
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[7]));  /* 0057f27d MOV word ptr [ESP + 0x22],DI */
    c->r[1] = rd32((c->r[2] + 0x10u));  /* 0057f282 MOV ECX,dword ptr [EDX + 0x10] */
    {   /* 0057f285 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x16cu), (uint8_t)(0x2u));  /* 0057f287 MOV byte ptr [ESP + 0x16c],0x2 */
    c->r[0] = c->r[2];  /* 0057f28f MOV EAX,EDX */
    if (c->eflags_zf) { c->eip = 0x57f291u; recomp_jump(c, 0x57f29cu); return; }  /* 0057f291 JE 0x57f29c */
    c->eip = 0x57f291u; recomp_jump(c, 0x57f293u); return;
}
__attribute__((noinline)) void fn_0057f293(X86 *RECOMP_CTX c) {
L_0057f293: ;
    c->r[0] = c->r[1];  /* 0057f293 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0057f295 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0057f298 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f293u); }  /* 0057f29a JNE 0x57f293 */
    c->eip = 0x57f29au; recomp_jump(c, 0x57f29cu); return;
}
__attribute__((noinline)) void fn_0057f29c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0057f29c MOV ECX,dword ptr [EAX] */
    {   /* 0057f29e CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f2a0u; recomp_jump(c, 0x57f2aau); return; }  /* 0057f2a0 JE 0x57f2aa */
    c->eip = 0x57f2a0u; recomp_jump(c, 0x57f2a2u); return;
}
__attribute__((noinline)) void fn_0057f2a2(X86 *RECOMP_CTX c) {
L_0057f2a2: ;
    c->r[0] = c->r[1];  /* 0057f2a2 MOV EAX,ECX */
    c->r[1] = rd32(c->r[0]);  /* 0057f2a4 MOV ECX,dword ptr [EAX] */
    {   /* 0057f2a6 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f2a2u); }  /* 0057f2a8 JNE 0x57f2a2 */
    c->eip = 0x57f2a8u; recomp_jump(c, 0x57f2aau); return;
}
__attribute__((noinline)) void fn_0057f2aa(X86 *RECOMP_CTX c) {
    {   /* 0057f2aa CMP EBX,0xf */
        uint32_t a_ = c->r[3], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0057f2ad MOV ESI,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 0057f2b0 MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0057f2b2 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[6]));  /* 0057f2b6 MOV dword ptr [ESP + 0x40],ESI */
    if (!c->eflags_zf) { c->eip = 0x57f2bau; recomp_jump(c, 0x57f2ebu); return; }  /* 0057f2ba JNE 0x57f2eb */
    c->eip = 0x57f2bau; recomp_jump(c, 0x57f2bcu); return;
}
__attribute__((noinline)) void fn_0057f2bc(X86 *RECOMP_CTX c) {
    {   /* 0057f2bc CMP dword ptr [ESP + 0x3c],EDI */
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
    if (c->eflags_zf) { c->eip = 0x57f2c0u; recomp_jump(c, 0x57f30au); return; }  /* 0057f2c0 JE 0x57f30a */
    c->eip = 0x57f2c0u; recomp_jump(c, 0x57f2c2u); return;
}
__attribute__((noinline)) void fn_0057f2c2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[2] + 0x8u));  /* 0057f2c2 MOV EBX,dword ptr [EDX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0057f2c5 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0057f2c9 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0057f2cc MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0057f2d0 ADD EAX,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0057f2d3 MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0057f2d7 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[1] = (c->r[4] + 0x30u);  /* 0057f2da LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0057f2de MOV dword ptr [ESP + 0xc],EBX */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0057f2e2 MOV dword ptr [EAX],EDX */
    {   /* 0057f2e4 CALL 0x57c470 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f2e9u);
        recomp_call(c, 0x57c470u);
    }
    c->eip = 0x57f2e4u; recomp_jump(c, 0x57f2e9u); return;
}
__attribute__((noinline)) void fn_0057f2e9(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0057f2e9 FSTP ST0 */
    c->eip = 0x57f2e9u; recomp_jump(c, 0x57f2ebu); return;
}
__attribute__((noinline)) void fn_0057f2eb(X86 *RECOMP_CTX c) {
    {   /* 0057f2eb CMP EBX,0xa */
        uint32_t a_ = c->r[3], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f2eeu; recomp_jump(c, 0x57f30au); return; }  /* 0057f2ee JNE 0x57f30a */
    c->eip = 0x57f2eeu; recomp_jump(c, 0x57f2f0u); return;
}
__attribute__((noinline)) void fn_0057f2f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0057f2f0 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0057f2f4 ADD EAX,0x4 */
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
    {   /* 0057f2f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0057f2f8 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0057f2fc CALL 0x567b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f301u);
        recomp_call(c, 0x567b50u);
    }
    c->eip = 0x57f2fcu; recomp_jump(c, 0x57f301u); return;
}
__attribute__((noinline)) void fn_0057f301(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0057f301 MOV ESI,dword ptr [ESP + 0x18] */
    c->eip = 0x57f305u; recomp_jump(c, 0x57f62eu); return;  /* 0057f305 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f30a(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[6] + 0x18u))) & 0xffffu);  /* 0057f30a MOV SI,word ptr [ESI + 0x18] */
    {   /* 0057f30e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f310 CMP SI,0x2710 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x2710u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0057f315 MOV dword ptr [ESP + 0x48],EBX */
    if (c->eflags_cf) { c->eip = 0x57f319u; recomp_jump(c, 0x57f3bbu); return; }  /* 0057f319 JB 0x57f3bb */
    c->eip = 0x57f319u; recomp_jump(c, 0x57f31fu); return;
}
__attribute__((noinline)) void fn_0057f31f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 0057f31f MOVZX EAX,SI */
    {   /* 0057f322 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f323 CALL 0x57cb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f328u);
        recomp_call(c, 0x57cb00u);
    }
    c->eip = 0x57f323u; recomp_jump(c, 0x57f328u); return;
}
__attribute__((noinline)) void fn_0057f328(X86 *RECOMP_CTX c) {
    {   /* 0057f328 ADD ESP,0x4 */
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
    {   /* 0057f32b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f32c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0057f32d LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0057f331 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f336u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57f331u; recomp_jump(c, 0x57f336u); return;
}
__attribute__((noinline)) void fn_0057f336(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0057f336 MOV ESI,dword ptr [ESP + 0x1c] */
    c->r[1] = 0x3fu;  /* 0057f33a MOV ECX,0x3f */
    c->r[0] = 0x20202020u;  /* 0057f33f MOV EAX,0x20202020 */
    c->r[7] = (c->r[4] + 0x58u);  /* 0057f344 LEA EDI,dword ptr [ESP + 0x58] */
    rep_stosd(c);  /* 0057f348 STOSD.REP */
    stosw(c);  /* 0057f34a STOSW */
    stosb(c);  /* 0057f34c STOSB */
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[4] + 0x20u))) & 0xffffu);  /* 0057f34d MOV DI,word ptr [ESP + 0x20] */
    {   /* 0057f352 CMP DI,0xffff */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x157u), (uint8_t)((uint8_t)c->r[3]));  /* 0057f357 MOV byte ptr [ESP + 0x157],BL */
    if (!c->eflags_zf) { c->eip = 0x57f35eu; recomp_jump(c, 0x57f370u); return; }  /* 0057f35e JNE 0x57f370 */
    c->eip = 0x57f35eu; recomp_jump(c, 0x57f360u); return;
}
__attribute__((noinline)) void fn_0057f360(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057f360 MOV EAX,ESI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0057f362 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x57f362u; recomp_jump(c, 0x57f365u); return;
}
__attribute__((noinline)) void fn_0057f365(X86 *RECOMP_CTX c) {
L_0057f365: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0057f365 MOV CL,byte ptr [EAX] */
    {   /* 0057f367 INC EAX */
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
    {   /* 0057f368 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f365u); }  /* 0057f36a JNE 0x57f365 */
    c->eip = 0x57f36au; recomp_jump(c, 0x57f36cu); return;
}
__attribute__((noinline)) void fn_0057f36c(X86 *RECOMP_CTX c) {
    {   /* 0057f36c SUB EAX,EDX */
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
    c->eip = 0x57f36eu; recomp_jump(c, 0x57f373u); return;  /* 0057f36e JMP 0x57f373 */
}
__attribute__((noinline)) void fn_0057f370(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 0057f370 MOVZX EAX,DI */
    c->eip = 0x57f370u; recomp_jump(c, 0x57f373u); return;
}
__attribute__((noinline)) void fn_0057f373(X86 *RECOMP_CTX c) {
    {   /* 0057f373 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x57f374u; recomp_jump(c, 0x57f38du); return; }  /* 0057f374 JE 0x57f38d */
    c->eip = 0x57f374u; recomp_jump(c, 0x57f376u); return;
}
__attribute__((noinline)) void fn_0057f376(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0057f376 MOV ECX,ESI */
    {   /* 0057f378 NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 0057f37a SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f37c AND ECX,EAX */
        uint32_t r_ = (c->r[1] & c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[1] + c->r[6]))) & 0xffu);  /* 0057f37e MOV CL,byte ptr [ECX + ESI*0x1] */
    {   /* 0057f381 CMP CL,0x5f */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x5fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f384u; recomp_jump(c, 0x57f38du); return; }  /* 0057f384 JE 0x57f38d */
    c->eip = 0x57f384u; recomp_jump(c, 0x57f386u); return;
}
__attribute__((noinline)) void fn_0057f386(X86 *RECOMP_CTX c) {
    {   /* 0057f386 DEC EAX */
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
    wr8((c->r[4] + c->r[0] + 0x59u), (uint8_t)((uint8_t)c->r[1]));  /* 0057f387 MOV byte ptr [ESP + EAX*0x1 + 0x59],CL */
    if (!c->eflags_zf) { c->eip = 0x57f38bu; recomp_jump(c, 0x57f376u); return; }  /* 0057f38b JNE 0x57f376 */
    c->eip = 0x57f38bu; recomp_jump(c, 0x57f38du); return;
}
__attribute__((noinline)) void fn_0057f38d(X86 *RECOMP_CTX c) {
    {   /* 0057f38d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f38fu; recomp_jump(c, 0x57f3a4u); return; }  /* 0057f38f JE 0x57f3a4 */
    c->eip = 0x57f38fu; recomp_jump(c, 0x57f391u); return;
}
__attribute__((noinline)) void fn_0057f391(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x58u);  /* 0057f391 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 0057f395 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f396 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x57f39bu);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x57f396u; recomp_jump(c, 0x57f39bu); return;
}
__attribute__((noinline)) void fn_0057f39b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0057f39b MOV EBX,EAX */
    {   /* 0057f39d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0057f3a0 MOV dword ptr [ESP + 0x48],EBX */
    c->eip = 0x57f3a0u; recomp_jump(c, 0x57f3a4u); return;
}
__attribute__((noinline)) void fn_0057f3a4(X86 *RECOMP_CTX c) {
    {   /* 0057f3a4 CMP DI,0xffff */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f3a9u; recomp_jump(c, 0x57f3c0u); return; }  /* 0057f3a9 JNE 0x57f3c0 */
    c->eip = 0x57f3a9u; recomp_jump(c, 0x57f3abu); return;
}
__attribute__((noinline)) void fn_0057f3ab(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057f3ab MOV EAX,ESI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0057f3ad LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x57f3adu; recomp_jump(c, 0x57f3b0u); return;
}
__attribute__((noinline)) void fn_0057f3b0(X86 *RECOMP_CTX c) {
L_0057f3b0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0057f3b0 MOV CL,byte ptr [EAX] */
    {   /* 0057f3b2 INC EAX */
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
    {   /* 0057f3b3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f3b0u); }  /* 0057f3b5 JNE 0x57f3b0 */
    c->eip = 0x57f3b5u; recomp_jump(c, 0x57f3b7u); return;
}
__attribute__((noinline)) void fn_0057f3b7(X86 *RECOMP_CTX c) {
    {   /* 0057f3b7 SUB EAX,EDX */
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
    c->eip = 0x57f3b9u; recomp_jump(c, 0x57f3c3u); return;  /* 0057f3b9 JMP 0x57f3c3 */
}
__attribute__((noinline)) void fn_0057f3bb(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[4] + 0x20u))) & 0xffffu);  /* 0057f3bb MOV DI,word ptr [ESP + 0x20] */
    c->eip = 0x57f3bbu; recomp_jump(c, 0x57f3c0u); return;
}
__attribute__((noinline)) void fn_0057f3c0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 0057f3c0 MOVZX EAX,DI */
    c->eip = 0x57f3c0u; recomp_jump(c, 0x57f3c3u); return;
}
__attribute__((noinline)) void fn_0057f3c3(X86 *RECOMP_CTX c) {
    {   /* 0057f3c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0057f3c5 MOV ESI,dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x57f3c9u; recomp_jump(c, 0x57f5d8u); return; }  /* 0057f3c9 JE 0x57f5d8 */
    c->eip = 0x57f3c9u; recomp_jump(c, 0x57f3cfu); return;
}
__attribute__((noinline)) void fn_0057f3cf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057f3cf FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f3d5 FLD float ptr [ESI + 0x4] */
    {   /* 0057f3d8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f3da FNSTSW AX */
    {   /* 0057f3dc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f3dfu; recomp_jump(c, 0x57f5d8u); return; }  /* 0057f3df JNP 0x57f5d8 */
    c->eip = 0x57f3dfu; recomp_jump(c, 0x57f3e5u); return;
}
__attribute__((noinline)) void fn_0057f3e5(X86 *RECOMP_CTX c) {
    {   /* 0057f3e5 CMP DI,0xffff */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f3eau; recomp_jump(c, 0x57f3feu); return; }  /* 0057f3ea JNE 0x57f3fe */
    c->eip = 0x57f3eau; recomp_jump(c, 0x57f3ecu); return;
}
__attribute__((noinline)) void fn_0057f3ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0057f3ec MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0057f3f0 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x57f3f0u; recomp_jump(c, 0x57f3f3u); return;
}
__attribute__((noinline)) void fn_0057f3f3(X86 *RECOMP_CTX c) {
L_0057f3f3: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0057f3f3 MOV CL,byte ptr [EAX] */
    {   /* 0057f3f5 INC EAX */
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
    {   /* 0057f3f6 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f3f3u); }  /* 0057f3f8 JNE 0x57f3f3 */
    c->eip = 0x57f3f8u; recomp_jump(c, 0x57f3fau); return;
}
__attribute__((noinline)) void fn_0057f3fa(X86 *RECOMP_CTX c) {
    {   /* 0057f3fa SUB EAX,EDX */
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
    c->eip = 0x57f3fcu; recomp_jump(c, 0x57f401u); return;  /* 0057f3fc JMP 0x57f401 */
}
__attribute__((noinline)) void fn_0057f3fe(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 0057f3fe MOVZX EAX,DI */
    c->eip = 0x57f3feu; recomp_jump(c, 0x57f401u); return;
}
__attribute__((noinline)) void fn_0057f401(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057f401 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0057f405 DEC EAX */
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
    c->r[2] = c->r[1];  /* 0057f406 MOV EDX,ECX */
    {   /* 0057f408 NEG EDX */
        uint32_t b_ = c->r[2], a_ = 0u;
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
    {   /* 0057f40a SBB EDX,EDX */
        uint32_t a_ = c->r[2], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f40c AND EDX,EAX */
        uint32_t r_ = (c->r[2] & c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f40e CMP byte ptr [EDX + ECX*0x1],0x5f */
        uint32_t ad_ = (c->r[2] + c->r[1]);
        uint32_t a_ = rd8(ad_), b_ = 0x5fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f412u; recomp_jump(c, 0x57f430u); return; }  /* 0057f412 JE 0x57f430 */
    c->eip = 0x57f412u; recomp_jump(c, 0x57f414u); return;
}
__attribute__((noinline)) void fn_0057f414(X86 *RECOMP_CTX c) {
    {   /* 0057f414 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f416u; recomp_jump(c, 0x57f5d8u); return; }  /* 0057f416 JE 0x57f5d8 */
    c->eip = 0x57f416u; recomp_jump(c, 0x57f41cu); return;
}
__attribute__((noinline)) void fn_0057f41c(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 0057f41c FILD dword ptr [ESP + 0x48] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f420 FLD float ptr [ESI + 0x4] */
    {   /* 0057f423 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f425 FNSTSW AX */
    {   /* 0057f427 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f42au; recomp_jump(c, 0x57f5d8u); return; }  /* 0057f42a JNP 0x57f5d8 */
    c->eip = 0x57f42au; recomp_jump(c, 0x57f430u); return;
}
__attribute__((noinline)) void fn_0057f430(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0057f430 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0057f434 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f436 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f437 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0057f438 LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0057f43c MOV dword ptr [ESP + 0x30],EAX */
    wr16((c->r[4] + 0x34u), (uint16_t)((uint16_t)c->r[0]));  /* 0057f440 MOV word ptr [ESP + 0x34],AX */
    wr16((c->r[4] + 0x36u), (uint16_t)((uint16_t)c->r[0]));  /* 0057f445 MOV word ptr [ESP + 0x36],AX */
    {   /* 0057f44a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f44fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57f44au; recomp_jump(c, 0x57f44fu); return;
}
__attribute__((noinline)) void fn_0057f44f(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x16cu), (uint8_t)(0x3u));  /* 0057f44f MOV byte ptr [ESP + 0x16c],0x3 */
    c->r[2] = 0x2u;  /* 0057f457 MOV EDX,0x2 */
    c->r[4] = c->r[4];  /* 0057f45c LEA ESP,dword ptr [ESP] */
    c->eip = 0x57f45cu; recomp_jump(c, 0x57f460u); return;
}
__attribute__((noinline)) void fn_0057f460(X86 *RECOMP_CTX c) {
    {   /* 0057f460 CMP DI,0xffff */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f465u; recomp_jump(c, 0x57f47bu); return; }  /* 0057f465 JNE 0x57f47b */
    c->eip = 0x57f465u; recomp_jump(c, 0x57f467u); return;
}
__attribute__((noinline)) void fn_0057f467(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0057f467 MOV EAX,EBX */
    c->r[6] = (c->r[0] + 0x1u);  /* 0057f469 LEA ESI,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0057f46c LEA ESP,dword ptr [ESP] */
    c->eip = 0x57f46cu; recomp_jump(c, 0x57f470u); return;
}
__attribute__((noinline)) void fn_0057f470(X86 *RECOMP_CTX c) {
L_0057f470: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0057f470 MOV CL,byte ptr [EAX] */
    {   /* 0057f472 INC EAX */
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
    {   /* 0057f473 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f470u); }  /* 0057f475 JNE 0x57f470 */
    c->eip = 0x57f475u; recomp_jump(c, 0x57f477u); return;
}
__attribute__((noinline)) void fn_0057f477(X86 *RECOMP_CTX c) {
    {   /* 0057f477 SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    c->eip = 0x57f479u; recomp_jump(c, 0x57f47eu); return;  /* 0057f479 JMP 0x57f47e */
}
__attribute__((noinline)) void fn_0057f47b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 0057f47b MOVZX EAX,DI */
    c->eip = 0x57f47bu; recomp_jump(c, 0x57f47eu); return;
}
__attribute__((noinline)) void fn_0057f47e(X86 *RECOMP_CTX c) {
    {   /* 0057f47e CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x57f480u; recomp_jump(c, 0x57f496u); return; }  /* 0057f480 JAE 0x57f496 */
    c->eip = 0x57f480u; recomp_jump(c, 0x57f482u); return;
}
__attribute__((noinline)) void fn_0057f482(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0057f482 MOV EAX,EBX */
    {   /* 0057f484 NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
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
    c->r[1] = (c->r[2] + 0xffffffffu);  /* 0057f486 LEA ECX,dword ptr [EDX + -0x1] */
    {   /* 0057f489 SBB EAX,EAX */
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
    {   /* 0057f48b AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f48d CMP byte ptr [EAX + EBX*0x1],0x5f */
        uint32_t ad_ = (c->r[0] + c->r[3]);
        uint32_t a_ = rd8(ad_), b_ = 0x5fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f491u; recomp_jump(c, 0x57f496u); return; }  /* 0057f491 JE 0x57f496 */
    c->eip = 0x57f491u; recomp_jump(c, 0x57f493u); return;
}
__attribute__((noinline)) void fn_0057f493(X86 *RECOMP_CTX c) {
    {   /* 0057f493 INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57f494u; recomp_jump(c, 0x57f460u); return;  /* 0057f494 JMP 0x57f460 */
}
__attribute__((noinline)) void fn_0057f496(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 0057f496 MOV ESI,dword ptr [ESP + 0x28] */
    c->r[0] = c->r[3];  /* 0057f49a MOV EAX,EBX */
    {   /* 0057f49c NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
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
    c->r[1] = (c->r[2] + 0xffffffffu);  /* 0057f49e LEA ECX,dword ptr [EDX + -0x1] */
    {   /* 0057f4a1 SBB EAX,EAX */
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
    {   /* 0057f4a3 AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f4a5 CMP byte ptr [EAX + EBX*0x1],0x5f */
        uint32_t ad_ = (c->r[0] + c->r[3]);
        uint32_t a_ = rd8(ad_), b_ = 0x5fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f4a9u; recomp_jump(c, 0x57f4b7u); return; }  /* 0057f4a9 JNE 0x57f4b7 */
    c->eip = 0x57f4a9u; recomp_jump(c, 0x57f4abu); return;
}
__attribute__((noinline)) void fn_0057f4ab(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0057f4ab MOV EAX,ESI */
    {   /* 0057f4ad NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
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
    {   /* 0057f4af SBB EAX,EAX */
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
    {   /* 0057f4b1 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + c->r[6]), (uint8_t)(0x0u));  /* 0057f4b3 MOV byte ptr [EAX + ESI*0x1],0x0 */
    c->eip = 0x57f4b3u; recomp_jump(c, 0x57f4b7u); return;
}
__attribute__((noinline)) void fn_0057f4b7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0057f4b7 MOV EDI,dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 0057f4bb FLD float ptr [EDI + 0x4] */
    {   /* 0057f4be ADD EDI,0x4 */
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
    {   /* 0057f4c1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f4c6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57f4c1u; recomp_jump(c, 0x57f4c6u); return;
}
__attribute__((noinline)) void fn_0057f4c6(X86 *RECOMP_CTX c) {
    {   /* 0057f4c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f4c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0057f4c8 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0057f4cc PUSH 0x9ff6b4 */
        uint32_t v_ = 0x9ff6b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f4d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f4d2 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f4d7u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x57f4d2u; recomp_jump(c, 0x57f4d7u); return;
}
__attribute__((noinline)) void fn_0057f4d7(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0057f4d7 MOV dword ptr [EDI],0x0 */
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 0057f4dd MOV EDI,dword ptr [ESP + 0x38] */
    {   /* 0057f4e1 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f4e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f4e4 CALL 0x57eae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f4e9u);
        recomp_call(c, 0x57eae0u);
    }
    c->eip = 0x57f4e4u; recomp_jump(c, 0x57f4e9u); return;
}
__attribute__((noinline)) void fn_0057f4e9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 0057f4e9 MOV EBX,dword ptr [ESP + 0x2c] */
    c->r[6] = c->r[0];  /* 0057f4ed MOV ESI,EAX */
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 0057f4ef MOV EAX,dword ptr [EBX + 0x18] */
    {   /* 0057f4f2 ADD ESP,0x18 */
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
    {   /* 0057f4f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f4f7u; recomp_jump(c, 0x57f516u); return; }  /* 0057f4f7 JE 0x57f516 */
    c->eip = 0x57f4f7u; recomp_jump(c, 0x57f4f9u); return;
}
__attribute__((noinline)) void fn_0057f4f9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0057f4f9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x57f4f9u; recomp_jump(c, 0x57f500u); return;
}
__attribute__((noinline)) void fn_0057f500(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057f500 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057f503 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (uint32_t)(rd16((c->r[2] + 0x18u)));  /* 0057f506 MOVZX ECX,word ptr [EDX + 0x18] */
    {   /* 0057f50a CMP ECX,ESI */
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
    c->r[0] = rd32(c->r[0]);  /* 0057f50c MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57f50eu; recomp_jump(c, 0x57f54eu); return; }  /* 0057f50e JE 0x57f54e */
    c->eip = 0x57f50eu; recomp_jump(c, 0x57f510u); return;
}
__attribute__((noinline)) void fn_0057f510(X86 *RECOMP_CTX c) {
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57f510u; recomp_jump(c, 0x57f516u); return; }  /* 0057f510 JG 0x57f516 */
    c->eip = 0x57f510u; recomp_jump(c, 0x57f512u); return;
}
__attribute__((noinline)) void fn_0057f512(X86 *RECOMP_CTX c) {
    {   /* 0057f512 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f514u; recomp_jump(c, 0x57f500u); return; }  /* 0057f514 JNE 0x57f500 */
    c->eip = 0x57f514u; recomp_jump(c, 0x57f516u); return;
}
__attribute__((noinline)) void fn_0057f516(X86 *RECOMP_CTX c) {
    {   /* 0057f516 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0057f517 MOV ECX,EBX */
    {   /* 0057f519 CALL 0x57ecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f51eu);
        recomp_call(c, 0x57ecc0u);
    }
    c->eip = 0x57f519u; recomp_jump(c, 0x57f51eu); return;
}
__attribute__((noinline)) void fn_0057f51e(X86 *RECOMP_CTX c) {
    {   /* 0057f51e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f520u; recomp_jump(c, 0x57f52bu); return; }  /* 0057f520 JE 0x57f52b */
    c->eip = 0x57f520u; recomp_jump(c, 0x57f522u); return;
}
__attribute__((noinline)) void fn_0057f522(X86 *RECOMP_CTX c) {
    {   /* 0057f522 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057f524 MOV ECX,EAX */
    {   /* 0057f526 CALL 0x57fc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f52bu);
        recomp_call(c, 0x57fc60u);
    }
    c->eip = 0x57f526u; recomp_jump(c, 0x57f52bu); return;
}
__attribute__((noinline)) void fn_0057f52b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 0057f52b MOV EAX,dword ptr [EBX + 0x18] */
    {   /* 0057f52e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f530u; recomp_jump(c, 0x57f5b3u); return; }  /* 0057f530 JE 0x57f5b3 */
    c->eip = 0x57f530u; recomp_jump(c, 0x57f536u); return;
}
__attribute__((noinline)) void fn_0057f536(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057f536 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0057f539 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = (uint32_t)(rd16((c->r[2] + 0x18u)));  /* 0057f53c MOVZX ECX,word ptr [EDX + 0x18] */
    {   /* 0057f540 CMP ECX,ESI */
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
    c->r[0] = rd32(c->r[0]);  /* 0057f542 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x57f544u; recomp_jump(c, 0x57f54eu); return; }  /* 0057f544 JE 0x57f54e */
    c->eip = 0x57f544u; recomp_jump(c, 0x57f546u); return;
}
__attribute__((noinline)) void fn_0057f546(X86 *RECOMP_CTX c) {
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57f546u; recomp_jump(c, 0x57f5b3u); return; }  /* 0057f546 JG 0x57f5b3 */
    c->eip = 0x57f546u; recomp_jump(c, 0x57f548u); return;
}
__attribute__((noinline)) void fn_0057f548(X86 *RECOMP_CTX c) {
    {   /* 0057f548 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f54au; recomp_jump(c, 0x57f536u); return; }  /* 0057f54a JNE 0x57f536 */
    c->eip = 0x57f54au; recomp_jump(c, 0x57f54cu); return;
}
__attribute__((noinline)) void fn_0057f54c(X86 *RECOMP_CTX c) {
    c->eip = 0x57f54cu; recomp_jump(c, 0x57f5b3u); return;  /* 0057f54c JMP 0x57f5b3 */
}
__attribute__((noinline)) void fn_0057f54e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0057f54e MOV ESI,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0057f552 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0057f555 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f557 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57f559u; recomp_jump(c, 0x57f57fu); return; }  /* 0057f559 JE 0x57f57f */
    c->eip = 0x57f559u; recomp_jump(c, 0x57f55bu); return;
}
__attribute__((noinline)) void fn_0057f55b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0057f55b MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0057f55e CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57f560u; recomp_jump(c, 0x57f573u); return; }  /* 0057f560 JE 0x57f573 */
    c->eip = 0x57f560u; recomp_jump(c, 0x57f562u); return;
}
__attribute__((noinline)) void fn_0057f562(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0057f562 MOV dword ptr [ECX + 0x10],EAX */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0057f565 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0057f568 MOV ECX,dword ptr [ESI + 0x14] */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0057f56b MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0057f56e MOV dword ptr [ESI + 0x10],EBX */
    c->eip = 0x57f571u; recomp_jump(c, 0x57f589u); return;  /* 0057f571 JMP 0x57f589 */
}
__attribute__((noinline)) void fn_0057f573(X86 *RECOMP_CTX c) {
    {   /* 0057f573 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57f575u; recomp_jump(c, 0x57f57fu); return; }  /* 0057f575 JE 0x57f57f */
    c->eip = 0x57f575u; recomp_jump(c, 0x57f577u); return;
}
__attribute__((noinline)) void fn_0057f577(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[3]));  /* 0057f577 MOV dword ptr [EAX + 0x14],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0057f57a MOV dword ptr [ESI + 0x10],EBX */
    c->eip = 0x57f57du; recomp_jump(c, 0x57f58cu); return;  /* 0057f57d JMP 0x57f58c */
}
__attribute__((noinline)) void fn_0057f57f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0057f57f MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0057f582 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57f584u; recomp_jump(c, 0x57f58cu); return; }  /* 0057f584 JE 0x57f58c */
    c->eip = 0x57f584u; recomp_jump(c, 0x57f586u); return;
}
__attribute__((noinline)) void fn_0057f586(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[3]));  /* 0057f586 MOV dword ptr [EAX + 0x10],EBX */
    c->eip = 0x57f586u; recomp_jump(c, 0x57f589u); return;
}
__attribute__((noinline)) void fn_0057f589(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0057f589 MOV dword ptr [ESI + 0x14],EBX */
    c->eip = 0x57f589u; recomp_jump(c, 0x57f58cu); return;
}
__attribute__((noinline)) void fn_0057f58c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x14u));  /* 0057f58c MOV EAX,dword ptr [EDX + 0x14] */
    {   /* 0057f58f CMP dword ptr [EAX + 0x14],EBX */
        uint32_t ad_ = (c->r[0] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x57f592u; recomp_jump(c, 0x57f59cu); return; }  /* 0057f592 JE 0x57f59c */
    c->eip = 0x57f592u; recomp_jump(c, 0x57f594u); return;
}
__attribute__((noinline)) void fn_0057f594(X86 *RECOMP_CTX c) {
L_0057f594: ;
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0057f594 MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 0057f597 CMP dword ptr [EAX + 0x14],EBX */
        uint32_t ad_ = (c->r[0] + 0x14u);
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0057f594u); }  /* 0057f59a JNE 0x57f594 */
    c->eip = 0x57f59au; recomp_jump(c, 0x57f59cu); return;
}
__attribute__((noinline)) void fn_0057f59c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[6]));  /* 0057f59c MOV dword ptr [EAX + 0x14],ESI */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0057f59f MOV dword ptr [ESI + 0x10],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0057f5a2 MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0057f5a5 MOV dword ptr [ESI + 0x8],EAX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0057f5a8 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0057f5ab MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0057f5af MOV dword ptr [ESP + 0x40],EDX */
    c->eip = 0x57f5afu; recomp_jump(c, 0x57f5b3u); return;
}
__attribute__((noinline)) void fn_0057f5b3(X86 *RECOMP_CTX c) {
    {   /* 0057f5b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x170u), (uint8_t)(0x2u));  /* 0057f5b4 MOV byte ptr [ESP + 0x170],0x2 */
    {   /* 0057f5bc CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f5c1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57f5bcu; recomp_jump(c, 0x57f5c1u); return;
}
__attribute__((noinline)) void fn_0057f5c1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0057f5c1 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0057f5c5 ADD ESP,0x4 */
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
    {   /* 0057f5c8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0057f5ca MOV dword ptr [ESP + 0x28],EAX */
    wr16((c->r[4] + 0x2eu), (uint16_t)((uint16_t)c->r[0]));  /* 0057f5ce MOV word ptr [ESP + 0x2e],AX */
    wr16((c->r[4] + 0x2cu), (uint16_t)((uint16_t)c->r[0]));  /* 0057f5d3 MOV word ptr [ESP + 0x2c],AX */
    c->eip = 0x57f5d3u; recomp_jump(c, 0x57f5d8u); return;
}
__attribute__((noinline)) void fn_0057f5d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0057f5d8 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0057f5dc CMP ECX,0x7dd */
        uint32_t a_ = c->r[1], b_ = 0x7ddu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57f5e2u; recomp_jump(c, 0x57f8b2u); return; }  /* 0057f5e2 JG 0x57f8b2 */
    c->eip = 0x57f5e2u; recomp_jump(c, 0x57f5e8u); return;
}
__attribute__((noinline)) void fn_0057f5e8(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x57f5e8u; recomp_jump(c, 0x57f899u); return; }  /* 0057f5e8 JE 0x57f899 */
    c->eip = 0x57f5e8u; recomp_jump(c, 0x57f5eeu); return;
}
__attribute__((noinline)) void fn_0057f5ee(X86 *RECOMP_CTX c) {
    {   /* 0057f5ee CMP ECX,0x7d5 */
        uint32_t a_ = c->r[1], b_ = 0x7d5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57f5f4u; recomp_jump(c, 0x57f77du); return; }  /* 0057f5f4 JG 0x57f77d */
    c->eip = 0x57f5f4u; recomp_jump(c, 0x57f5fau); return;
}
__attribute__((noinline)) void fn_0057f5fa(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x57f5fau; recomp_jump(c, 0x57f757u); return; }  /* 0057f5fa JE 0x57f757 */
    c->eip = 0x57f5fau; recomp_jump(c, 0x57f600u); return;
}
__attribute__((noinline)) void fn_0057f600(X86 *RECOMP_CTX c) {
    {   /* 0057f600 CMP ECX,0x7d1 */
        uint32_t a_ = c->r[1], b_ = 0x7d1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x57f606u; recomp_jump(c, 0x57f717u); return; }  /* 0057f606 JG 0x57f717 */
    c->eip = 0x57f606u; recomp_jump(c, 0x57f60cu); return;
}
__attribute__((noinline)) void fn_0057f60c(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x57f60cu; recomp_jump(c, 0x57f692u); return; }  /* 0057f60c JE 0x57f692 */
    c->eip = 0x57f60cu; recomp_jump(c, 0x57f612u); return;
}
__attribute__((noinline)) void fn_0057f612(X86 *RECOMP_CTX c) {
    {   /* 0057f612 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f614u; recomp_jump(c, 0x57f62eu); return; }  /* 0057f614 JE 0x57f62e */
    c->eip = 0x57f614u; recomp_jump(c, 0x57f616u); return;
}
__attribute__((noinline)) void fn_0057f616(X86 *RECOMP_CTX c) {
    {   /* 0057f616 CMP ECX,0x23 */
        uint32_t a_ = c->r[1], b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f619u; recomp_jump(c, 0x57f62eu); return; }  /* 0057f619 JE 0x57f62e */
    c->eip = 0x57f619u; recomp_jump(c, 0x57f61bu); return;
}
__attribute__((noinline)) void fn_0057f61b(X86 *RECOMP_CTX c) {
    {   /* 0057f61b CMP ECX,0x65 */
        uint32_t a_ = c->r[1], b_ = 0x65u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f61eu; recomp_jump(c, 0x57f62eu); return; }  /* 0057f61e JE 0x57f62e */
    c->eip = 0x57f61eu; recomp_jump(c, 0x57f620u); return;
}
__attribute__((noinline)) void fn_0057f620(X86 *RECOMP_CTX c) {
    {   /* 0057f620 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f621 PUSH 0xa270a4 */
        uint32_t v_ = 0xa270a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f626 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f62bu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x57f626u; recomp_jump(c, 0x57f62bu); return;
}
__attribute__((noinline)) void fn_0057f62b(X86 *RECOMP_CTX c) {
    {   /* 0057f62b ADD ESP,0x8 */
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
    c->eip = 0x57f62bu; recomp_jump(c, 0x57f62eu); return;
}
__attribute__((noinline)) void fn_0057f62e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0057f62e MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057f632 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 0057f636 MOV EBX,dword ptr [EAX + 0x4] */
    {   /* 0057f639 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0057f63a MOV dword ptr [ESP + 0x28],EBX */
    wr8((c->r[4] + 0x170u), (uint8_t)(0x1u));  /* 0057f63e MOV byte ptr [ESP + 0x170],0x1 */
    {   /* 0057f646 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f64bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57f646u; recomp_jump(c, 0x57f64bu); return;
}
__attribute__((noinline)) void fn_0057f64b(X86 *RECOMP_CTX c) {
    {   /* 0057f64b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057f64d ADD ESP,0x4 */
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
    {   /* 0057f650 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0057f652 MOV dword ptr [ESP + 0x1c],EDI */
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[7]));  /* 0057f656 MOV word ptr [ESP + 0x22],DI */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[7]));  /* 0057f65b MOV word ptr [ESP + 0x20],DI */
    if (!c->eflags_zf) { c->eip = 0x57f660u; recomp_jump(c, 0x57f260u); return; }  /* 0057f660 JNE 0x57f260 */
    c->eip = 0x57f660u; recomp_jump(c, 0x57f666u); return;
}
__attribute__((noinline)) void fn_0057f666(X86 *RECOMP_CTX c) {
    {   /* 0057f666 CMP dword ptr [ESP + 0x3c],EDI */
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
    if (c->eflags_zf) { c->eip = 0x57f66au; recomp_jump(c, 0x57fb0cu); return; }  /* 0057f66a JE 0x57fb0c */
    c->eip = 0x57f66au; recomp_jump(c, 0x57f670u); return;
}
__attribute__((noinline)) void fn_0057f670(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0057f670 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0057f674 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0057f677 MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = c->r[0];  /* 0057f67a MOV ECX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 0057f67c MOV EAX,dword ptr [EAX] */
    {   /* 0057f67e CMP EAX,EDI */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0057f680 MOV dword ptr [ESP + 0x34],EAX */
    if (c->eflags_zf) { c->eip = 0x57f684u; recomp_jump(c, 0x57faf2u); return; }  /* 0057f684 JE 0x57faf2 */
    c->eip = 0x57f684u; recomp_jump(c, 0x57f68au); return;
}
__attribute__((noinline)) void fn_0057f68a(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0057f68a MOV dword ptr [EAX + 0x4],EDI */
    c->eip = 0x57f68du; recomp_jump(c, 0x57faf6u); return;  /* 0057f68d JMP 0x57faf6 */
}
__attribute__((noinline)) void fn_0057f692(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0057f692 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0057f696 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x57f699u; recomp_jump(c, 0x57f62eu); return; }  /* 0057f699 JE 0x57f62e */
    c->eip = 0x57f699u; recomp_jump(c, 0x57f69bu); return;
}
__attribute__((noinline)) void fn_0057f69b(X86 *RECOMP_CTX c) {
    {   /* 0057f69b CMP word ptr [ESI + 0x18],0xfde */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0xfdeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f6a1u; recomp_jump(c, 0x57f6cdu); return; }  /* 0057f6a1 JNE 0x57f6cd */
    c->eip = 0x57f6a1u; recomp_jump(c, 0x57f6a3u); return;
}
__attribute__((noinline)) void fn_0057f6a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0057f6a3 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0057f6a5 MOV EAX,dword ptr [ECX] */
    {   /* 0057f6a7 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57f6aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57f6a7u; recomp_jump(c, 0x57f6aau); return;
}
__attribute__((noinline)) void fn_0057f6aa(X86 *RECOMP_CTX c) {
    {   /* 0057f6aa CMP EAX,0x387 */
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
    if (!c->eflags_zf) { c->eip = 0x57f6afu; recomp_jump(c, 0x57f6cdu); return; }  /* 0057f6af JNE 0x57f6cd */
    c->eip = 0x57f6afu; recomp_jump(c, 0x57f6b1u); return;
}
__attribute__((noinline)) void fn_0057f6b1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0057f6b1 MOV EBX,dword ptr [ESP + 0x40] */
    c->r[1] = (c->r[3] + 0x8u);  /* 0057f6b5 LEA ECX,dword ptr [EBX + 0x8] */
    {   /* 0057f6b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0057f6b9 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057f6bc CALL 0x50d2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f6c1u);
        recomp_call(c, 0x50d2d0u);
    }
    c->eip = 0x57f6bcu; recomp_jump(c, 0x57f6c1u); return;
}
__attribute__((noinline)) void fn_0057f6c1(X86 *RECOMP_CTX c) {
    {   /* 0057f6c1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f6c3u; recomp_jump(c, 0x57f6d1u); return; }  /* 0057f6c3 JE 0x57f6d1 */
    c->eip = 0x57f6c3u; recomp_jump(c, 0x57f6c5u); return;
}
__attribute__((noinline)) void fn_0057f6c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057f6c5 MOV EAX,dword ptr [ESI] */
    {   /* 0057f6c7 OR dword ptr [EAX + 0x2c],0x2 */
        uint32_t ad_ = (c->r[0] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57f6cbu; recomp_jump(c, 0x57f6d1u); return;  /* 0057f6cb JMP 0x57f6d1 */
}
__attribute__((noinline)) void fn_0057f6cd(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0057f6cd MOV EBX,dword ptr [ESP + 0x40] */
    c->eip = 0x57f6cdu; recomp_jump(c, 0x57f6d1u); return;
}
__attribute__((noinline)) void fn_0057f6d1(X86 *RECOMP_CTX c) {
    {   /* 0057f6d1 CMP word ptr [ESI + 0x18],0xfe6 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0xfe6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f6d7u; recomp_jump(c, 0x57f6fdu); return; }  /* 0057f6d7 JNE 0x57f6fd */
    c->eip = 0x57f6d7u; recomp_jump(c, 0x57f6d9u); return;
}
__attribute__((noinline)) void fn_0057f6d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0057f6d9 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32(c->r[1]);  /* 0057f6db MOV EDX,dword ptr [ECX] */
    {   /* 0057f6dd CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x57f6e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57f6ddu; recomp_jump(c, 0x57f6e0u); return;
}
__attribute__((noinline)) void fn_0057f6e0(X86 *RECOMP_CTX c) {
    {   /* 0057f6e0 CMP EAX,0x386 */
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
    if (!c->eflags_zf) { c->eip = 0x57f6e5u; recomp_jump(c, 0x57f6fdu); return; }  /* 0057f6e5 JNE 0x57f6fd */
    c->eip = 0x57f6e5u; recomp_jump(c, 0x57f6e7u); return;
}
__attribute__((noinline)) void fn_0057f6e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x8u);  /* 0057f6e7 LEA EAX,dword ptr [EBX + 0x8] */
    {   /* 0057f6ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0057f6eb LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057f6ee CALL 0x50d2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f6f3u);
        recomp_call(c, 0x50d2d0u);
    }
    c->eip = 0x57f6eeu; recomp_jump(c, 0x57f6f3u); return;
}
__attribute__((noinline)) void fn_0057f6f3(X86 *RECOMP_CTX c) {
    {   /* 0057f6f3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f6f5u; recomp_jump(c, 0x57f6fdu); return; }  /* 0057f6f5 JE 0x57f6fd */
    c->eip = 0x57f6f5u; recomp_jump(c, 0x57f6f7u); return;
}
__attribute__((noinline)) void fn_0057f6f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0057f6f7 MOV EAX,dword ptr [ESI] */
    {   /* 0057f6f9 OR dword ptr [EAX + 0x2c],0x20 */
        uint32_t ad_ = (c->r[0] + 0x2cu);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57f6f9u; recomp_jump(c, 0x57f6fdu); return;
}
__attribute__((noinline)) void fn_0057f6fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0057f6fd MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0057f700 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0057f702 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057f705 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f706 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f70bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57f706u; recomp_jump(c, 0x57f70bu); return;
}
__attribute__((noinline)) void fn_0057f70b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057f70b MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0057f70f MOV dword ptr [ESI + 0x4],ECX */
    c->eip = 0x57f712u; recomp_jump(c, 0x57f62eu); return;  /* 0057f712 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f717(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0057f717 MOV EAX,ECX */
    {   /* 0057f719 SUB EAX,0x7d2 */
        uint32_t a_ = c->r[0], b_ = 0x7d2u;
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
    if (c->eflags_zf) { c->eip = 0x57f71eu; recomp_jump(c, 0x57f748u); return; }  /* 0057f71e JE 0x57f748 */
    c->eip = 0x57f71eu; recomp_jump(c, 0x57f720u); return;
}
__attribute__((noinline)) void fn_0057f720(X86 *RECOMP_CTX c) {
    {   /* 0057f720 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x57f721u; recomp_jump(c, 0x57f739u); return; }  /* 0057f721 JE 0x57f739 */
    c->eip = 0x57f721u; recomp_jump(c, 0x57f723u); return;
}
__attribute__((noinline)) void fn_0057f723(X86 *RECOMP_CTX c) {
    {   /* 0057f723 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x57f724u; recomp_jump(c, 0x57f620u); return; }  /* 0057f724 JNE 0x57f620 */
    c->eip = 0x57f724u; recomp_jump(c, 0x57f72au); return;
}
__attribute__((noinline)) void fn_0057f72a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0057f731 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f734u; recomp_jump(c, 0x57f62eu); return;  /* 0057f734 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f739(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f739 FLD float ptr [ESI + 0x4] */
    {   /* 0057f73c FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0057f740 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f743u; recomp_jump(c, 0x57f62eu); return;  /* 0057f743 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f748(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0057f74f FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f752u; recomp_jump(c, 0x57f62eu); return;  /* 0057f752 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f757(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057f757 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f75d FLD float ptr [ESP + 0x10] */
    {   /* 0057f761 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f763 FNSTSW AX */
    {   /* 0057f765 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f768u; recomp_jump(c, 0x57f62eu); return; }  /* 0057f768 JNP 0x57f62e */
    c->eip = 0x57f768u; recomp_jump(c, 0x57f76eu); return;
}
__attribute__((noinline)) void fn_0057f76e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f76e FLD float ptr [ESI + 0x4] */
    {   /* 0057f771 FDIV float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0057f775 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f778u; recomp_jump(c, 0x57f62eu); return;  /* 0057f778 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f77d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xfffff82au);  /* 0057f77d LEA EAX,dword ptr [ECX + -0x7d6] */
    {   /* 0057f783 CMP EAX,0x6 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57f786u; recomp_jump(c, 0x57f620u); return; }  /* 0057f786 JA 0x57f620 */
    c->eip = 0x57f786u; recomp_jump(c, 0x57f78cu); return;
}
__attribute__((noinline)) void fn_0057f78c(X86 *RECOMP_CTX c) {
    {   /* 0057f78c JMP dword ptr [EAX*0x4 + 0x57fc00] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x57fc00u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0057f793(X86 *RECOMP_CTX c) {
    {   /* 0057f793 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057f795 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f79au);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x57f795u; recomp_jump(c, 0x57f79au); return;
}
__attribute__((noinline)) void fn_0057f79a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0057f79a MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0057f79e FILD dword ptr [ESP + 0x18] */
    {   /* 0057f7a2 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0057f7a8 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0057f7ac FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0057f7af CALL 0x404610 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f7b4u);
        recomp_call(c, 0x404610u);
    }
    c->eip = 0x57f7afu; recomp_jump(c, 0x57f7b4u); return;
}
__attribute__((noinline)) void fn_0057f7b4(X86 *RECOMP_CTX c) {
    {   /* 0057f7b4 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0057f7ba ADD ESP,0x4 */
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
    {   /* 0057f7bd FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f7c0u; recomp_jump(c, 0x57f62eu); return;  /* 0057f7c0 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f7c5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f7c5 FLD float ptr [ESI + 0x4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f7c8 MOV dword ptr [ESP + 0xc],0x2 */
    {   /* 0057f7d0 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f7d4 FNSTSW AX */
    {   /* 0057f7d6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f7d9u; recomp_jump(c, 0x57f7e3u); return; }  /* 0057f7d9 JE 0x57f7e3 */
    c->eip = 0x57f7d9u; recomp_jump(c, 0x57f7dbu); return;
}
__attribute__((noinline)) void fn_0057f7db(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f7db MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f7dbu; recomp_jump(c, 0x57f7e3u); return;
}
__attribute__((noinline)) void fn_0057f7e3(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f7e3 FILD dword ptr [ESP + 0xc] */
    {   /* 0057f7e7 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f7eau; recomp_jump(c, 0x57f62eu); return;  /* 0057f7ea JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f7ef(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f7ef FLD float ptr [ESI + 0x4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f7f2 MOV dword ptr [ESP + 0xc],0x2 */
    {   /* 0057f7fa FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f7fe FNSTSW AX */
    {   /* 0057f800 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f803u; recomp_jump(c, 0x57f80du); return; }  /* 0057f803 JE 0x57f80d */
    c->eip = 0x57f803u; recomp_jump(c, 0x57f805u); return;
}
__attribute__((noinline)) void fn_0057f805(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f805 MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f805u; recomp_jump(c, 0x57f80du); return;
}
__attribute__((noinline)) void fn_0057f80d(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f80d FILD dword ptr [ESP + 0xc] */
    {   /* 0057f811 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f814u; recomp_jump(c, 0x57f62eu); return;  /* 0057f814 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f819(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f819 FLD float ptr [ESP + 0x10] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f81d MOV dword ptr [ESP + 0xc],0x2 */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f825 FLD float ptr [ESI + 0x4] */
    {   /* 0057f828 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f82a FNSTSW AX */
    {   /* 0057f82c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f82fu; recomp_jump(c, 0x57f839u); return; }  /* 0057f82f JNP 0x57f839 */
    c->eip = 0x57f82fu; recomp_jump(c, 0x57f831u); return;
}
__attribute__((noinline)) void fn_0057f831(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f831 MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f831u; recomp_jump(c, 0x57f839u); return;
}
__attribute__((noinline)) void fn_0057f839(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f839 FILD dword ptr [ESP + 0xc] */
    {   /* 0057f83d FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f840u; recomp_jump(c, 0x57f62eu); return;  /* 0057f840 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f845(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f845 FLD float ptr [ESI + 0x4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f848 MOV dword ptr [ESP + 0xc],0x2 */
    {   /* 0057f850 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f854 FNSTSW AX */
    {   /* 0057f856 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f859u; recomp_jump(c, 0x57f863u); return; }  /* 0057f859 JNP 0x57f863 */
    c->eip = 0x57f859u; recomp_jump(c, 0x57f85bu); return;
}
__attribute__((noinline)) void fn_0057f85b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f85b MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f85bu; recomp_jump(c, 0x57f863u); return;
}
__attribute__((noinline)) void fn_0057f863(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f863 FILD dword ptr [ESP + 0xc] */
    {   /* 0057f867 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f86au; recomp_jump(c, 0x57f62eu); return;  /* 0057f86a JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f86f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f86f FLD float ptr [ESI + 0x4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f872 MOV dword ptr [ESP + 0xc],0x2 */
    {   /* 0057f87a FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f87e FNSTSW AX */
    {   /* 0057f880 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f883u; recomp_jump(c, 0x57f88du); return; }  /* 0057f883 JNP 0x57f88d */
    c->eip = 0x57f883u; recomp_jump(c, 0x57f885u); return;
}
__attribute__((noinline)) void fn_0057f885(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f885 MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f885u; recomp_jump(c, 0x57f88du); return;
}
__attribute__((noinline)) void fn_0057f88d(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f88d FILD dword ptr [ESP + 0xc] */
    {   /* 0057f891 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f894u; recomp_jump(c, 0x57f62eu); return;  /* 0057f894 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f899(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f899 FLD float ptr [ESI + 0x4] */
    {   /* 0057f89c FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f8a0 FNSTSW AX */
    {   /* 0057f8a2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57f8a5u; recomp_jump(c, 0x57f910u); return; }  /* 0057f8a5 JP 0x57f910 */
    c->eip = 0x57f8a5u; recomp_jump(c, 0x57f8a7u); return;
}
__attribute__((noinline)) void fn_0057f8a7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f8a7 FLD float ptr [ESI + 0x4] */
    {   /* 0057f8aa FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f8adu; recomp_jump(c, 0x57f62eu); return;  /* 0057f8ad JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f8b2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xfffff822u);  /* 0057f8b2 LEA EAX,dword ptr [ECX + -0x7de] */
    {   /* 0057f8b8 CMP EAX,0xd */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x57f8bbu; recomp_jump(c, 0x57f620u); return; }  /* 0057f8bb JA 0x57f620 */
    c->eip = 0x57f8bbu; recomp_jump(c, 0x57f8c1u); return;
}
__attribute__((noinline)) void fn_0057f8c1(X86 *RECOMP_CTX c) {
    {   /* 0057f8c1 JMP dword ptr [EAX*0x4 + 0x57fc1c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x57fc1cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0057f8c8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057f8c8 FLD float ptr [0x9f5b50] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f8ce MOV dword ptr [ESP + 0xc],0x1 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f8d6 FLD float ptr [ESP + 0x10] */
    {   /* 0057f8da FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f8dc FNSTSW AX */
    {   /* 0057f8de TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f8e1u; recomp_jump(c, 0x57f8ebu); return; }  /* 0057f8e1 JNP 0x57f8eb */
    c->eip = 0x57f8e1u; recomp_jump(c, 0x57f8e3u); return;
}
__attribute__((noinline)) void fn_0057f8e3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f8e3 MOV dword ptr [ESP + 0xc],0x2 */
    c->eip = 0x57f8e3u; recomp_jump(c, 0x57f8ebu); return;
}
__attribute__((noinline)) void fn_0057f8eb(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f8eb FILD dword ptr [ESP + 0xc] */
    {   /* 0057f8ef FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f8f2u; recomp_jump(c, 0x57f62eu); return;  /* 0057f8f2 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f8f7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f8f7 FLD float ptr [ESI + 0x4] */
    {   /* 0057f8fa FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f8fe FNSTSW AX */
    {   /* 0057f900 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f903u; recomp_jump(c, 0x57f910u); return; }  /* 0057f903 JNE 0x57f910 */
    c->eip = 0x57f903u; recomp_jump(c, 0x57f905u); return;
}
__attribute__((noinline)) void fn_0057f905(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f905 FLD float ptr [ESI + 0x4] */
    {   /* 0057f908 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f90bu; recomp_jump(c, 0x57f62eu); return;  /* 0057f90b JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f910(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f910 FLD float ptr [ESP + 0x10] */
    {   /* 0057f914 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f917u; recomp_jump(c, 0x57f62eu); return;  /* 0057f917 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f91c(X86 *RECOMP_CTX c) {
    {   /* 0057f91c CMP dword ptr [ESI + 0x4],0x40000000 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x40000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57f923u; recomp_jump(c, 0x57f940u); return; }  /* 0057f923 JNE 0x57f940 */
    c->eip = 0x57f923u; recomp_jump(c, 0x57f925u); return;
}
__attribute__((noinline)) void fn_0057f925(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057f925 FLD float ptr [0x9f5b50] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f92b MOV dword ptr [ESP + 0xc],0x2 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f933 FLD float ptr [ESP + 0x10] */
    {   /* 0057f937 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f939 FNSTSW AX */
    {   /* 0057f93b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57f93eu; recomp_jump(c, 0x57f948u); return; }  /* 0057f93e JNP 0x57f948 */
    c->eip = 0x57f93eu; recomp_jump(c, 0x57f940u); return;
}
__attribute__((noinline)) void fn_0057f940(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f940 MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f940u; recomp_jump(c, 0x57f948u); return;
}
__attribute__((noinline)) void fn_0057f948(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f948 FILD dword ptr [ESP + 0xc] */
    {   /* 0057f94c FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f94fu; recomp_jump(c, 0x57f62eu); return;  /* 0057f94f JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f954(X86 *RECOMP_CTX c) {
    {   /* 0057f954 CMP dword ptr [ESI + 0x4],0x40000000 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x40000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57f95bu; recomp_jump(c, 0x57f978u); return; }  /* 0057f95b JE 0x57f978 */
    c->eip = 0x57f95bu; recomp_jump(c, 0x57f95du); return;
}
__attribute__((noinline)) void fn_0057f95d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057f95d FLD float ptr [0x9f5b50] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f963 MOV dword ptr [ESP + 0xc],0x1 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f96b FLD float ptr [ESP + 0x10] */
    {   /* 0057f96f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f971 FNSTSW AX */
    {   /* 0057f973 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57f976u; recomp_jump(c, 0x57f980u); return; }  /* 0057f976 JP 0x57f980 */
    c->eip = 0x57f976u; recomp_jump(c, 0x57f978u); return;
}
__attribute__((noinline)) void fn_0057f978(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f978 MOV dword ptr [ESP + 0xc],0x2 */
    c->eip = 0x57f978u; recomp_jump(c, 0x57f980u); return;
}
__attribute__((noinline)) void fn_0057f980(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f980 FILD dword ptr [ESP + 0xc] */
    {   /* 0057f984 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f987u; recomp_jump(c, 0x57f62eu); return;  /* 0057f987 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f98c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f98c FLD float ptr [ESP + 0x10] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x2u));  /* 0057f990 MOV dword ptr [ESP + 0xc],0x2 */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f998 FLD float ptr [ESI + 0x4] */
    {   /* 0057f99b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f99d FNSTSW AX */
    {   /* 0057f99f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57f9a2u; recomp_jump(c, 0x57f9acu); return; }  /* 0057f9a2 JP 0x57f9ac */
    c->eip = 0x57f9a2u; recomp_jump(c, 0x57f9a4u); return;
}
__attribute__((noinline)) void fn_0057f9a4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0057f9a4 MOV dword ptr [ESP + 0xc],0x1 */
    c->eip = 0x57f9a4u; recomp_jump(c, 0x57f9acu); return;
}
__attribute__((noinline)) void fn_0057f9ac(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0057f9ac FILD dword ptr [ESP + 0xc] */
    {   /* 0057f9b0 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f9b3u; recomp_jump(c, 0x57f62eu); return;  /* 0057f9b3 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057f9b8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f9b8 FLD float ptr [ESI + 0x4] */
    {   /* 0057f9bb FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057f9c1 FNSTSW AX */
    {   /* 0057f9c3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57f9c6u; recomp_jump(c, 0x57f9e9u); return; }  /* 0057f9c6 JP 0x57f9e9 */
    c->eip = 0x57f9c6u; recomp_jump(c, 0x57f9c8u); return;
}
__attribute__((noinline)) void fn_0057f9c8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057f9c8 FLD float ptr [ESI + 0x4] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0057f9cb FABS */
    {   /* 0057f9cd FDIV float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0057f9d1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57f9d6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57f9d1u; recomp_jump(c, 0x57f9d6u); return;
}
__attribute__((noinline)) void fn_0057f9d6(X86 *RECOMP_CTX c) {
    {   /* 0057f9d6 INC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0057f9d7 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0057f9db FILD dword ptr [ESP + 0x14] */
    {   /* 0057f9df FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0057f9e3 FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0057f9e6 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57f9e6u; recomp_jump(c, 0x57f9e9u); return;
}
__attribute__((noinline)) void fn_0057f9e9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0057f9e9 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 0057f9ec MOV dword ptr [ESP + 0x4c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 0057f9f0 FLD float ptr [ESP + 0x4c] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057f9f4 FLD float ptr [ESP + 0x10] */
    {   /* 0057f9f8 CALL 0x96133a */
        c->r[4] -= 4; wr32(c->r[4], 0x57f9fdu);
        recomp_call(c, 0x96133au);
    }
    c->eip = 0x57f9f8u; recomp_jump(c, 0x57f9fdu); return;
}
__attribute__((noinline)) void fn_0057f9fd(X86 *RECOMP_CTX c) {
    {   /* 0057f9fd FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57fa00u; recomp_jump(c, 0x57f62eu); return;  /* 0057fa00 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057fa05(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0057fa0c FST float ptr [ESP + 0xc] */
    {   /* 0057fa10 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fa15u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57fa10u; recomp_jump(c, 0x57fa15u); return;
}
__attribute__((noinline)) void fn_0057fa15(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0057fa15 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0057fa19 FILD dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0057fa1d FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0057fa21 FSUB ST1 */
    {   /* 0057fa23 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057fa29 FNSTSW AX */
    {   /* 0057fa2b TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fa2eu; recomp_jump(c, 0x57fa36u); return; }  /* 0057fa2e JE 0x57fa36 */
    c->eip = 0x57fa2eu; recomp_jump(c, 0x57fa30u); return;
}
__attribute__((noinline)) void fn_0057fa30(X86 *RECOMP_CTX c) {
    {   /* 0057fa30 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x57fa30u; recomp_jump(c, 0x57fa36u); return;
}
__attribute__((noinline)) void fn_0057fa36(X86 *RECOMP_CTX c) {
    {   /* 0057fa36 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57fa39u; recomp_jump(c, 0x57f62eu); return;  /* 0057fa39 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057fa3e(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0057fa45 FST float ptr [ESP + 0xc] */
    {   /* 0057fa49 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fa4eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57fa49u; recomp_jump(c, 0x57fa4eu); return;
}
__attribute__((noinline)) void fn_0057fa4e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0057fa4e MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0057fa52 FILD dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0057fa56 FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0057fa5a FSUBR ST1 */
    {   /* 0057fa5c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057fa62 FNSTSW AX */
    {   /* 0057fa64 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fa67u; recomp_jump(c, 0x57fa6fu); return; }  /* 0057fa67 JE 0x57fa6f */
    c->eip = 0x57fa67u; recomp_jump(c, 0x57fa69u); return;
}
__attribute__((noinline)) void fn_0057fa69(X86 *RECOMP_CTX c) {
    {   /* 0057fa69 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x57fa69u; recomp_jump(c, 0x57fa6fu); return;
}
__attribute__((noinline)) void fn_0057fa6f(X86 *RECOMP_CTX c) {
    {   /* 0057fa6f FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57fa72u; recomp_jump(c, 0x57f62eu); return;  /* 0057fa72 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057fa77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fa77 FLD float ptr [ESI + 0x4] */
    {   /* 0057fa7a FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057fa80 FNSTSW AX */
    {   /* 0057fa82 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57fa85u; recomp_jump(c, 0x57f62eu); return; }  /* 0057fa85 JP 0x57f62e */
    c->eip = 0x57fa85u; recomp_jump(c, 0x57fa8bu); return;
}
__attribute__((noinline)) void fn_0057fa8b(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0057fa92 FABS */
    {   /* 0057fa94 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57fa97u; recomp_jump(c, 0x57f62eu); return;  /* 0057fa97 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057fa9c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0057fa9c FLD float ptr [0x9f5b50] */
    c->eip = 0x57fa9cu; recomp_jump(c, 0x57faa2u); return;
}
__attribute__((noinline)) void fn_0057faa2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0057faa2 FLD float ptr [ESP + 0x10] */
    {   /* 0057faa6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057faa8 FNSTSW AX */
    {   /* 0057faaa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57faadu; recomp_jump(c, 0x57fac2u); return; }  /* 0057faad JP 0x57fac2 */
    c->eip = 0x57faadu; recomp_jump(c, 0x57faafu); return;
}
__attribute__((noinline)) void fn_0057faaf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057faaf FLD float ptr [ESI + 0x4] */
    {   /* 0057fab2 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57fab5u; recomp_jump(c, 0x57f62eu); return;  /* 0057fab5 JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057faba(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0057faba FLD float ptr [0x9eb4e0] */
    c->eip = 0x57fac0u; recomp_jump(c, 0x57faa2u); return;  /* 0057fac0 JMP 0x57faa2 */
}
__attribute__((noinline)) void fn_0057fac2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0057fac2 FLD float ptr [0xa60f94] */
    {   /* 0057fac8 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57facbu; recomp_jump(c, 0x57f62eu); return;  /* 0057facb JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057fad0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fad0 FLD float ptr [ESI + 0x4] */
    fpush(c, 0.69314718055994530942);  /* 0057fad3 FLDLN2 */
    fxch(c, 1);  /* 0057fad5 FXCH ST0,ST1 */
    {   /* 0057fad7 FYL2X */
        fset(c, 1, fx87_exact(c, ST(c, 1) * log2(ST(c, 0))));
        fdrop(c);
    }
    {   /* 0057fad9 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57fadcu; recomp_jump(c, 0x57f62eu); return;  /* 0057fadc JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057fae1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fae1 FLD float ptr [ESI + 0x4] */
    fpush(c, 0.30102999566398119521);  /* 0057fae4 FLDLG2 */
    fxch(c, 1);  /* 0057fae6 FXCH ST0,ST1 */
    {   /* 0057fae8 FYL2X */
        fset(c, 1, fx87_exact(c, ST(c, 1) * log2(ST(c, 0))));
        fdrop(c);
    }
    {   /* 0057faea FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x57faedu; recomp_jump(c, 0x57f62eu); return;  /* 0057faed JMP 0x57f62e */
}
__attribute__((noinline)) void fn_0057faf2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0057faf2 MOV dword ptr [ESP + 0x38],EDI */
    c->eip = 0x57faf2u; recomp_jump(c, 0x57faf6u); return;
}
__attribute__((noinline)) void fn_0057faf6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0057faf6 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0057fafa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0057fafb LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0057faff CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x57fb02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57faffu; recomp_jump(c, 0x57fb02u); return;
}
__attribute__((noinline)) void fn_0057fb02(X86 *RECOMP_CTX c) {
    {   /* 0057fb02 DEC dword ptr [ESP + 0x3c] */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    if (!c->eflags_zf) { c->eip = 0x57fb06u; recomp_jump(c, 0x57f670u); return; }  /* 0057fb06 JNE 0x57f670 */
    c->eip = 0x57fb06u; recomp_jump(c, 0x57fb0cu); return;
}
__attribute__((noinline)) void fn_0057fb0c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0057fb0c MOV ESI,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0057fb10 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0057fb13 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0057fb16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fb18u; recomp_jump(c, 0x57fb4cu); return; }  /* 0057fb18 JE 0x57fb4c */
    c->eip = 0x57fb18u; recomp_jump(c, 0x57fb1au); return;
}
__attribute__((noinline)) void fn_0057fb1a(X86 *RECOMP_CTX c) {
    {   /* 0057fb1a CMP word ptr [ESI + 0x18],0xfde */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0xfdeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57fb20u; recomp_jump(c, 0x57fb4cu); return; }  /* 0057fb20 JNE 0x57fb4c */
    c->eip = 0x57fb20u; recomp_jump(c, 0x57fb22u); return;
}
__attribute__((noinline)) void fn_0057fb22(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0057fb22 FLD float ptr [ESP + 0x44] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fb26 FLD float ptr [ESI + 0x4] */
    {   /* 0057fb29 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057fb2b FNSTSW AX */
    {   /* 0057fb2d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x57fb30u; recomp_jump(c, 0x57fb4cu); return; }  /* 0057fb30 JNP 0x57fb4c */
    c->eip = 0x57fb30u; recomp_jump(c, 0x57fb32u); return;
}
__attribute__((noinline)) void fn_0057fb32(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fb32 FLD float ptr [ESI + 0x4] */
    {   /* 0057fb35 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fb3au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57fb35u; recomp_jump(c, 0x57fb3au); return;
}
__attribute__((noinline)) void fn_0057fb3a(X86 *RECOMP_CTX c) {
    {   /* 0057fb3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x8u);  /* 0057fb3b LEA EDX,dword ptr [ESI + 0x8] */
    {   /* 0057fb3e PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fb43 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fb44 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fb49u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x57fb44u; recomp_jump(c, 0x57fb49u); return;
}
__attribute__((noinline)) void fn_0057fb49(X86 *RECOMP_CTX c) {
    {   /* 0057fb49 ADD ESP,0xc */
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
    c->eip = 0x57fb49u; recomp_jump(c, 0x57fb4cu); return;
}
__attribute__((noinline)) void fn_0057fb4c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0057fb4c FLD float ptr [ESP + 0x44] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fb50 FLD float ptr [ESI + 0x4] */
    {   /* 0057fb53 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057fb55 FNSTSW AX */
    {   /* 0057fb57 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57fb5au; recomp_jump(c, 0x57fb6eu); return; }  /* 0057fb5a JP 0x57fb6e */
    c->eip = 0x57fb5au; recomp_jump(c, 0x57fb5cu); return;
}
__attribute__((noinline)) void fn_0057fb5c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0057fb5c MOV ECX,ESI */
    {   /* 0057fb5e CALL 0x57c520 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fb63u);
        recomp_call(c, 0x57c520u);
    }
    c->eip = 0x57fb5eu; recomp_jump(c, 0x57fb63u); return;
}
__attribute__((noinline)) void fn_0057fb63(X86 *RECOMP_CTX c) {
    {   /* 0057fb63 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57fb65u; recomp_jump(c, 0x57fb6eu); return; }  /* 0057fb65 JNE 0x57fb6e */
    c->eip = 0x57fb65u; recomp_jump(c, 0x57fb67u); return;
}
__attribute__((noinline)) void fn_0057fb67(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x8u))) & 0xffu);  /* 0057fb67 MOV AL,byte ptr [EBP + 0x8] */
    {   /* 0057fb6a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fb6cu; recomp_jump(c, 0x57fbacu); return; }  /* 0057fb6c JE 0x57fbac */
    c->eip = 0x57fb6cu; recomp_jump(c, 0x57fb6eu); return;
}
__attribute__((noinline)) void fn_0057fb6e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0057fb6e MOV ECX,ESI */
    {   /* 0057fb70 CALL 0x57f050 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fb75u);
        recomp_call(c, 0x57f050u);
    }
    c->eip = 0x57fb70u; recomp_jump(c, 0x57fb75u); return;
}
__attribute__((noinline)) void fn_0057fb75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0057fb75 MOV ECX,dword ptr [ESI] */
    {   /* 0057fb77 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fb79u; recomp_jump(c, 0x57fbacu); return; }  /* 0057fb79 JE 0x57fbac */
    c->eip = 0x57fb79u; recomp_jump(c, 0x57fb7bu); return;
}
__attribute__((noinline)) void fn_0057fb7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x4u))) & 0xffu);  /* 0057fb7b MOV AL,byte ptr [ECX + 0x4] */
    {   /* 0057fb7e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57fb80u; recomp_jump(c, 0x57fbacu); return; }  /* 0057fb80 JNE 0x57fbac */
    c->eip = 0x57fb80u; recomp_jump(c, 0x57fb82u); return;
}
__attribute__((noinline)) void fn_0057fb82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057fb82 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0057fb85 MOV EDX,dword ptr [ECX] */
    {   /* 0057fb87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0057fb88 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0057fb8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x18u)));  /* 0057fb8c MOVZX EAX,word ptr [ESI + 0x18] */
    {   /* 0057fb90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fb91 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x57fb94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x57fb91u; recomp_jump(c, 0x57fb94u); return;
}
__attribute__((noinline)) void fn_0057fb94(X86 *RECOMP_CTX c) {
    {   /* 0057fb94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57fb96u; recomp_jump(c, 0x57fbacu); return; }  /* 0057fb96 JNE 0x57fbac */
    c->eip = 0x57fb96u; recomp_jump(c, 0x57fb98u); return;
}
__attribute__((noinline)) void fn_0057fb98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057fb98 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0057fb9b MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x18u)));  /* 0057fb9e MOVZX EDX,word ptr [ESI + 0x18] */
    {   /* 0057fba2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fba3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[6]);  /* 0057fba4 MOV ECX,dword ptr [ESI] */
    {   /* 0057fba6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fba7 CALL 0x57d0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fbacu);
        recomp_call(c, 0x57d0c0u);
    }
    c->eip = 0x57fba7u; recomp_jump(c, 0x57fbacu); return;
}
__attribute__((noinline)) void fn_0057fbac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae210cu);  /* 0057fbac MOV EAX,dword ptr [0xae210c] */
    {   /* 0057fbb1 DEC EAX */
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
    c->r[1] = (c->r[4] + 0x30u);  /* 0057fbb2 LEA ECX,dword ptr [ESP + 0x30] */
    wr32(0xae210cu, (uint32_t)(c->r[0]));  /* 0057fbb6 MOV dword ptr [0xae210c],EAX */
    wr32((c->r[0] * 4u + 0xae1770u), (uint32_t)(0x0u));  /* 0057fbbb MOV dword ptr [EAX*0x4 + 0xae1770],0x0 */
    wr8((c->r[4] + 0x16cu), (uint8_t)(0x0u));  /* 0057fbc6 MOV byte ptr [ESP + 0x16c],0x0 */
    {   /* 0057fbce CALL 0x57d010 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fbd3u);
        recomp_call(c, 0x57d010u);
    }
    c->eip = 0x57fbceu; recomp_jump(c, 0x57fbd3u); return;
}
__attribute__((noinline)) void fn_0057fbd3(X86 *RECOMP_CTX c) {
    {   /* 0057fbd3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x57fbd3u; recomp_jump(c, 0x57fbd5u); return;
}
__attribute__((noinline)) void fn_0057fbd5(X86 *RECOMP_CTX c) {
    {   /* 0057fbd5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fbdau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57fbd5u; recomp_jump(c, 0x57fbdau); return;
}
__attribute__((noinline)) void fn_0057fbda(X86 *RECOMP_CTX c) {
    {   /* 0057fbda ADD ESP,0x4 */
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
    c->eip = 0x57fbdau; recomp_jump(c, 0x57fbddu); return;
}
__attribute__((noinline)) void fn_0057fbdd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 0057fbdd MOV ECX,dword ptr [ESP + 0x164] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057fbe4 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x15cu));  /* 0057fbeb MOV ECX,dword ptr [ESP + 0x15c] */
    {   /* 0057fbf2 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x57fbf7u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x57fbf2u; recomp_jump(c, 0x57fbf7u); return;
}
__attribute__((noinline)) void fn_0057fbf7(X86 *RECOMP_CTX c) {
    {   /* 0057fbf7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057fbf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057fbf9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0057fbfa MOV ESP,EBP */
    {   /* 0057fbfc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057fbfd RET 0x4 */
}
__attribute__((noinline)) void fn_0057fc60(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0057fc60 FLD float ptr [ESP + 0x4] */
    {   /* 0057fc64 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057fc65 MOV ESI,ECX */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0057fc67 FLD float ptr [ESI + 0x4] */
    wr8((c->r[6] + 0x1au), (uint8_t)(0x1u));  /* 0057fc6a MOV byte ptr [ESI + 0x1a],0x1 */
    {   /* 0057fc6e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0057fc70 FNSTSW AX */
    {   /* 0057fc72 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x57fc75u; recomp_jump(c, 0x57fc7fu); return; }  /* 0057fc75 JP 0x57fc7f */
    c->eip = 0x57fc75u; recomp_jump(c, 0x57fc77u); return;
}
__attribute__((noinline)) void fn_0057fc77(X86 *RECOMP_CTX c) {
    {   /* 0057fc77 CMP word ptr [ESI + 0x18],0xfde */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0xfdeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57fc7du; recomp_jump(c, 0x57fca5u); return; }  /* 0057fc7d JNE 0x57fca5 */
    c->eip = 0x57fc7du; recomp_jump(c, 0x57fc7fu); return;
}
__attribute__((noinline)) void fn_0057fc7f(X86 *RECOMP_CTX c) {
    {   /* 0057fc7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fc81 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0057fc86 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057fc89 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fc8eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57fc89u; recomp_jump(c, 0x57fc8eu); return;
}
__attribute__((noinline)) void fn_0057fc8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0057fc8e MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = c->r[6];  /* 0057fc92 MOV ECX,ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0057fc94 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0057fc97 CALL 0x57c2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fc9cu);
        recomp_call(c, 0x57c2b0u);
    }
    c->eip = 0x57fc97u; recomp_jump(c, 0x57fc9cu); return;
}
__attribute__((noinline)) void fn_0057fc9c(X86 *RECOMP_CTX c) {
    {   /* 0057fc9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057fc9e MOV ECX,ESI */
    {   /* 0057fca0 CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fca5u);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57fca0u; recomp_jump(c, 0x57fca5u); return;
}
__attribute__((noinline)) void fn_0057fca5(X86 *RECOMP_CTX c) {
    {   /* 0057fca5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057fca6 RET 0x4 */
}
__attribute__((noinline)) void fn_0057fcb0(X86 *RECOMP_CTX c) {
    {   /* 0057fcb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fcb2 PUSH 0x981ca8 */
        uint32_t v_ = 0x981ca8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057fcb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057fcbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057fcbe MOV dword ptr FS:[0x0],ESP */
    {   /* 0057fcc5 SUB ESP,0xc */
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
    {   /* 0057fcc8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fcc9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fcca XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0057fccc MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0057fcce MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1au))) & 0xffu);  /* 0057fcd2 MOV AL,byte ptr [ESI + 0x1a] */
    {   /* 0057fcd5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fcd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fcd7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0057fcd8 LEA ECX,dword ptr [ESP + 0x18] */
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[0]));  /* 0057fcdc MOV byte ptr [ESP + 0x17],AL */
    wr8((c->r[6] + 0x1au), (uint8_t)((uint8_t)c->r[3]));  /* 0057fce0 MOV byte ptr [ESI + 0x1a],BL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0057fce3 MOV dword ptr [ESP + 0x18],EBX */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[3]));  /* 0057fce7 MOV word ptr [ESP + 0x1c],BX */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[3]));  /* 0057fcec MOV word ptr [ESP + 0x1e],BX */
    {   /* 0057fcf1 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fcf6u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57fcf1u; recomp_jump(c, 0x57fcf6u); return;
}
__attribute__((noinline)) void fn_0057fcf6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0057fcf6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0057fcfa CMP EDI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0057fcfc MOV dword ptr [ESP + 0x20],EBX */
    if (c->eflags_zf) { c->eip = 0x57fd00u; recomp_jump(c, 0x57fd24u); return; }  /* 0057fd00 JE 0x57fd24 */
    c->eip = 0x57fd00u; recomp_jump(c, 0x57fd02u); return;
}
__attribute__((noinline)) void fn_0057fd02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x14u))) & 0xffffu);  /* 0057fd02 MOV AX,word ptr [ESP + 0x14] */
    {   /* 0057fd07 CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x57fd0bu; recomp_jump(c, 0x57fd1du); return; }  /* 0057fd0b JNE 0x57fd1d */
    c->eip = 0x57fd0bu; recomp_jump(c, 0x57fd0du); return;
}
__attribute__((noinline)) void fn_0057fd0d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0057fd0d MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0057fd0f LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x57fd0fu; recomp_jump(c, 0x57fd12u); return;
}
__attribute__((noinline)) void fn_0057fd12(X86 *RECOMP_CTX c) {
L_0057fd12: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0057fd12 MOV CL,byte ptr [EAX] */
    {   /* 0057fd14 INC EAX */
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
    {   /* 0057fd15 CMP CL,BL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057fd12u); }  /* 0057fd17 JNE 0x57fd12 */
    c->eip = 0x57fd17u; recomp_jump(c, 0x57fd19u); return;
}
__attribute__((noinline)) void fn_0057fd19(X86 *RECOMP_CTX c) {
    {   /* 0057fd19 SUB EAX,EDX */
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
    c->eip = 0x57fd1bu; recomp_jump(c, 0x57fd20u); return;  /* 0057fd1b JMP 0x57fd20 */
}
__attribute__((noinline)) void fn_0057fd1d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0057fd1d MOVZX EAX,AX */
    c->eip = 0x57fd1du; recomp_jump(c, 0x57fd20u); return;
}
__attribute__((noinline)) void fn_0057fd20(X86 *RECOMP_CTX c) {
    {   /* 0057fd20 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x57fd22u; recomp_jump(c, 0x57fd37u); return; }  /* 0057fd22 JNE 0x57fd37 */
    c->eip = 0x57fd22u; recomp_jump(c, 0x57fd24u); return;
}
__attribute__((noinline)) void fn_0057fd24(X86 *RECOMP_CTX c) {
    {   /* 0057fd24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fd25 PUSH 0x9f23b8 */
        uint32_t v_ = 0x9f23b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0057fd2a LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0057fd2e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fd33u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57fd2eu; recomp_jump(c, 0x57fd33u); return;
}
__attribute__((noinline)) void fn_0057fd33(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0057fd33 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x57fd33u; recomp_jump(c, 0x57fd37u); return;
}
__attribute__((noinline)) void fn_0057fd37(X86 *RECOMP_CTX c) {
    {   /* 0057fd37 CMP byte ptr [ESP + 0xf],BL */
        uint32_t ad_ = (c->r[4] + 0xfu);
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
    if (!c->eflags_zf) { c->eip = 0x57fd3bu; recomp_jump(c, 0x57fd63u); return; }  /* 0057fd3b JNE 0x57fd63 */
    c->eip = 0x57fd3bu; recomp_jump(c, 0x57fd3du); return;
}
__attribute__((noinline)) void fn_0057fd3d(X86 *RECOMP_CTX c) {
    {   /* 0057fd3d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57fd3fu; recomp_jump(c, 0x57fd54u); return; }  /* 0057fd3f JE 0x57fd54 */
    c->eip = 0x57fd3fu; recomp_jump(c, 0x57fd41u); return;
}
__attribute__((noinline)) void fn_0057fd41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0057fd41 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0057fd44 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57fd46u; recomp_jump(c, 0x57fd54u); return; }  /* 0057fd46 JE 0x57fd54 */
    c->eip = 0x57fd46u; recomp_jump(c, 0x57fd48u); return;
}
__attribute__((noinline)) void fn_0057fd48(X86 *RECOMP_CTX c) {
    {   /* 0057fd48 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fd49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fd4a CALL 0x412720 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fd4fu);
        recomp_call(c, 0x412720u);
    }
    c->eip = 0x57fd4au; recomp_jump(c, 0x57fd4fu); return;
}
__attribute__((noinline)) void fn_0057fd4f(X86 *RECOMP_CTX c) {
    {   /* 0057fd4f ADD ESP,0x8 */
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
    c->eip = 0x57fd52u; recomp_jump(c, 0x57fd5fu); return;  /* 0057fd52 JMP 0x57fd5f */
}
__attribute__((noinline)) void fn_0057fd54(X86 *RECOMP_CTX c) {
    {   /* 0057fd54 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057fd56 CMP EDI,EBX */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0057fd58 SETE AL */
    c->r[0] = (c->r[0] + c->r[0] + 0xffffffffu);  /* 0057fd5b LEA EAX,dword ptr [EAX + EAX*0x1 + -0x1] */
    c->eip = 0x57fd5bu; recomp_jump(c, 0x57fd5fu); return;
}
__attribute__((noinline)) void fn_0057fd5f(X86 *RECOMP_CTX c) {
    {   /* 0057fd5f CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57fd61u; recomp_jump(c, 0x57fd80u); return; }  /* 0057fd61 JE 0x57fd80 */
    c->eip = 0x57fd61u; recomp_jump(c, 0x57fd63u); return;
}
__attribute__((noinline)) void fn_0057fd63(X86 *RECOMP_CTX c) {
    {   /* 0057fd63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0057fd64 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0057fd67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fd68 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fd6du);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x57fd68u; recomp_jump(c, 0x57fd6du); return;
}
__attribute__((noinline)) void fn_0057fd6d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0057fd6d MOV ECX,ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0057fd6f MOV dword ptr [ESI + 0x4],EBX */
    {   /* 0057fd72 CALL 0x57c2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fd77u);
        recomp_call(c, 0x57c2b0u);
    }
    c->eip = 0x57fd72u; recomp_jump(c, 0x57fd77u); return;
}
__attribute__((noinline)) void fn_0057fd77(X86 *RECOMP_CTX c) {
    {   /* 0057fd77 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0057fd79 MOV ECX,ESI */
    {   /* 0057fd7b CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fd80u);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57fd7bu; recomp_jump(c, 0x57fd80u); return;
}
__attribute__((noinline)) void fn_0057fd80(X86 *RECOMP_CTX c) {
    {   /* 0057fd80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fd81 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fd86u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x57fd81u; recomp_jump(c, 0x57fd86u); return;
}
__attribute__((noinline)) void fn_0057fd86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057fd86 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0057fd8a ADD ESP,0x4 */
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
    {   /* 0057fd8d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057fd8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057fd8f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057fd90 MOV dword ptr FS:[0x0],ECX */
    {   /* 0057fd97 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0057fd9a RET 0x4 */
}
__attribute__((noinline)) void fn_0057fda0(X86 *RECOMP_CTX c) {
    {   /* 0057fda0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fda1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0057fda2 MOV EBX,ECX */
    c->r[6] = rd32((c->r[3] + 0x10u));  /* 0057fda4 MOV ESI,dword ptr [EBX + 0x10] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0057fda7 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0057fdaa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fdab XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057fdad CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57fdafu; recomp_jump(c, 0x57fdb9u); return; }  /* 0057fdaf JE 0x57fdb9 */
    c->eip = 0x57fdafu; recomp_jump(c, 0x57fdb1u); return;
}
__attribute__((noinline)) void fn_0057fdb1(X86 *RECOMP_CTX c) {
L_0057fdb1: ;
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0057fdb1 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0057fdb4 CMP dword ptr [ESI + 0x4],EDI */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0057fdb1u); }  /* 0057fdb7 JNE 0x57fdb1 */
    c->eip = 0x57fdb7u; recomp_jump(c, 0x57fdb9u); return;
}
__attribute__((noinline)) void fn_0057fdb9(X86 *RECOMP_CTX c) {
    {   /* 0057fdb9 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fdbb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fdc0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57fdbbu; recomp_jump(c, 0x57fdc0u); return;
}
__attribute__((noinline)) void fn_0057fdc0(X86 *RECOMP_CTX c) {
    {   /* 0057fdc0 ADD ESP,0x4 */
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
    {   /* 0057fdc3 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x57fdc5u; recomp_jump(c, 0x57fddeu); return; }  /* 0057fdc5 JE 0x57fdde */
    c->eip = 0x57fdc5u; recomp_jump(c, 0x57fdc7u); return;
}
__attribute__((noinline)) void fn_0057fdc7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0057fdc7 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0057fdcb MOV dword ptr [EAX],ESI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0057fdcd MOV dword ptr [EAX + 0x4],EDI */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 0057fdd0 MOV dword ptr [EAX + 0x8],EDI */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0057fdd3 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[7]));  /* 0057fdd6 MOV dword ptr [EAX + 0x10],EDI */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[7]));  /* 0057fdd9 MOV dword ptr [EAX + 0x14],EDI */
    c->eip = 0x57fddcu; recomp_jump(c, 0x57fde0u); return;  /* 0057fddc JMP 0x57fde0 */
}
__attribute__((noinline)) void fn_0057fdde(X86 *RECOMP_CTX c) {
    {   /* 0057fdde XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57fddeu; recomp_jump(c, 0x57fde0u); return;
}
__attribute__((noinline)) void fn_0057fde0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0057fde0 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0057fde4 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0057fde7 MOV dword ptr [EAX + 0x8],EDX */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0057fdea MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0057fded PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0057fdee MOV ECX,EBX */
    {   /* 0057fdf0 CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fdf5u);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57fdf0u; recomp_jump(c, 0x57fdf5u); return;
}
__attribute__((noinline)) void fn_0057fdf5(X86 *RECOMP_CTX c) {
    {   /* 0057fdf5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0057fdf6 MOV EAX,ESI */
    {   /* 0057fdf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057fdf9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057fdfa RET 0x8 */
}
__attribute__((noinline)) void fn_0057fe00(X86 *RECOMP_CTX c) {
    {   /* 0057fe00 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fe01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0057fe02 MOV EBP,ECX */
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0057fe04 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0057fe07 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0057fe0a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057fe0c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x57fe0du; recomp_jump(c, 0x57fe1au); return; }  /* 0057fe0d JE 0x57fe1a */
    c->eip = 0x57fe0du; recomp_jump(c, 0x57fe0fu); return;
}
__attribute__((noinline)) void fn_0057fe0f(X86 *RECOMP_CTX c) {
    ;  /* 0057fe0f NOP */
    c->eip = 0x57fe0fu; recomp_jump(c, 0x57fe10u); return;
}
__attribute__((noinline)) void fn_0057fe10(X86 *RECOMP_CTX c) {
L_0057fe10: ;
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0057fe10 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0057fe13 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0057fe16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057fe10u); }  /* 0057fe18 JNE 0x57fe10 */
    c->eip = 0x57fe18u; recomp_jump(c, 0x57fe1au); return;
}
__attribute__((noinline)) void fn_0057fe1a(X86 *RECOMP_CTX c) {
    {   /* 0057fe1a PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fe1c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fe21u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57fe1cu; recomp_jump(c, 0x57fe21u); return;
}
__attribute__((noinline)) void fn_0057fe21(X86 *RECOMP_CTX c) {
    {   /* 0057fe21 ADD ESP,0x4 */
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
    {   /* 0057fe24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fe26u; recomp_jump(c, 0x57fe63u); return; }  /* 0057fe26 JE 0x57fe63 */
    c->eip = 0x57fe26u; recomp_jump(c, 0x57fe28u); return;
}
__attribute__((noinline)) void fn_0057fe28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057fe28 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0057fe2c MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0057fe30 MOV dword ptr [EAX + 0x8],ECX */
    c->r[7] = c->r[0];  /* 0057fe33 MOV EDI,EAX */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0057fe35 MOV dword ptr [EAX],ESI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0057fe37 MOV dword ptr [EAX + 0x4],0x0 */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0057fe3e MOV dword ptr [EAX + 0xc],EDX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0x0u));  /* 0057fe41 MOV dword ptr [EAX + 0x10],0x0 */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x0u));  /* 0057fe48 MOV dword ptr [EAX + 0x14],0x0 */
    {   /* 0057fe4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0057fe51 MOV ECX,EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0057fe53 MOV dword ptr [ESI + 0x4],EDI */
    {   /* 0057fe56 CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fe5bu);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57fe56u; recomp_jump(c, 0x57fe5bu); return;
}
__attribute__((noinline)) void fn_0057fe5b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0057fe5b MOV EAX,EDI */
    {   /* 0057fe5d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057fe5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057fe5f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057fe60 RET 0x8 */
}
__attribute__((noinline)) void fn_0057fe63(X86 *RECOMP_CTX c) {
    {   /* 0057fe63 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057fe65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0057fe66 MOV ECX,EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0057fe68 MOV dword ptr [ESI + 0x4],EDI */
    {   /* 0057fe6b CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fe70u);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57fe6bu; recomp_jump(c, 0x57fe70u); return;
}
__attribute__((noinline)) void fn_0057fe70(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0057fe70 MOV EAX,EDI */
    {   /* 0057fe72 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0057fe73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057fe74 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0057fe75 RET 0x8 */
}
__attribute__((noinline)) void fn_0057fe80(X86 *RECOMP_CTX c) {
    {   /* 0057fe80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fe81 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0057fe82 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0057fe86 CMP EBP,0xfa1 */
        uint32_t a_ = c->r[5], b_ = 0xfa1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0057fe8c MOV dword ptr [ESP + 0x4],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57fe90u; recomp_jump(c, 0x57ff3bu); return; }  /* 0057fe90 JL 0x57ff3b */
    c->eip = 0x57fe90u; recomp_jump(c, 0x57fe96u); return;
}
__attribute__((noinline)) void fn_0057fe96(X86 *RECOMP_CTX c) {
    {   /* 0057fe96 CMP EBP,dword ptr [0xabf090] */
        uint32_t a_ = c->r[5], b_ = rd32(0xabf090u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57fe9cu; recomp_jump(c, 0x57feaau); return; }  /* 0057fe9c JL 0x57feaa */
    c->eip = 0x57fe9cu; recomp_jump(c, 0x57fe9eu); return;
}
__attribute__((noinline)) void fn_0057fe9e(X86 *RECOMP_CTX c) {
    {   /* 0057fe9e CMP EBP,0x2710 */
        uint32_t a_ = c->r[5], b_ = 0x2710u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57fea4u; recomp_jump(c, 0x57ff3bu); return; }  /* 0057fea4 JL 0x57ff3b */
    c->eip = 0x57fea4u; recomp_jump(c, 0x57feaau); return;
}
__attribute__((noinline)) void fn_0057feaa(X86 *RECOMP_CTX c) {
    {   /* 0057feaa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057feab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057feac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x10u));  /* 0057fead MOV EDI,dword ptr [ECX + 0x10] */
    wr32((c->r[7] + 0xcu), (uint32_t)(0x65u));  /* 0057feb0 MOV dword ptr [EDI + 0xc],0x65 */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0057feb7 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0057feba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57febcu; recomp_jump(c, 0x57fecau); return; }  /* 0057febc JE 0x57feca */
    c->eip = 0x57febcu; recomp_jump(c, 0x57febeu); return;
}
__attribute__((noinline)) void fn_0057febe(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0057febe MOV EDI,EDI */
    c->eip = 0x57febeu; recomp_jump(c, 0x57fec0u); return;
}
__attribute__((noinline)) void fn_0057fec0(X86 *RECOMP_CTX c) {
L_0057fec0: ;
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0057fec0 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0057fec3 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0057fec6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057fec0u); }  /* 0057fec8 JNE 0x57fec0 */
    c->eip = 0x57fec8u; recomp_jump(c, 0x57fecau); return;
}
__attribute__((noinline)) void fn_0057feca(X86 *RECOMP_CTX c) {
    {   /* 0057feca PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fecc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fed1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57feccu; recomp_jump(c, 0x57fed1u); return;
}
__attribute__((noinline)) void fn_0057fed1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0057fed1 MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[6] = c->r[0];  /* 0057fed5 MOV ESI,EAX */
    {   /* 0057fed7 ADD ESP,0x4 */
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
    {   /* 0057feda TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57fedcu; recomp_jump(c, 0x57feffu); return; }  /* 0057fedc JE 0x57feff */
    c->eip = 0x57fedcu; recomp_jump(c, 0x57fedeu); return;
}
__attribute__((noinline)) void fn_0057fede(X86 *RECOMP_CTX c) {
    {   /* 0057fede PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0057fedf MOV ECX,EBX */
    {   /* 0057fee1 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57fee6u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x57fee1u; recomp_jump(c, 0x57fee6u); return;
}
__attribute__((noinline)) void fn_0057fee6(X86 *RECOMP_CTX c) {
    {   /* 0057fee6 FSTP float ptr [ESI + 0x8] */
        wrf32((c->r[6] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0057fee9 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0057feed XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0057feef MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0057fef1 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0057fef4 MOV dword ptr [ESI + 0xc],ECX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0057fef7 MOV dword ptr [ESI + 0x10],EAX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0057fefa MOV dword ptr [ESI + 0x14],EAX */
    c->eip = 0x57fefdu; recomp_jump(c, 0x57ff01u); return;  /* 0057fefd JMP 0x57ff01 */
}
__attribute__((noinline)) void fn_0057feff(X86 *RECOMP_CTX c) {
    {   /* 0057feff XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57feffu; recomp_jump(c, 0x57ff01u); return;
}
__attribute__((noinline)) void fn_0057ff01(X86 *RECOMP_CTX c) {
    {   /* 0057ff01 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0057ff02 MOV ECX,EBX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[6]));  /* 0057ff04 MOV dword ptr [EDI + 0x4],ESI */
    {   /* 0057ff07 CALL 0x57ecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ff0cu);
        recomp_call(c, 0x57ecc0u);
    }
    c->eip = 0x57ff07u; recomp_jump(c, 0x57ff0cu); return;
}
__attribute__((noinline)) void fn_0057ff0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0057ff0c MOV EAX,dword ptr [EAX + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0057ff0f MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 0057ff12 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57ff14u; recomp_jump(c, 0x57ff20u); return; }  /* 0057ff14 JE 0x57ff20 */
    c->eip = 0x57ff14u; recomp_jump(c, 0x57ff16u); return;
}
__attribute__((noinline)) void fn_0057ff16(X86 *RECOMP_CTX c) {
L_0057ff16: ;
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0057ff16 MOV EAX,dword ptr [EAX + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0057ff19 MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 0057ff1c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0057ff16u); }  /* 0057ff1e JNE 0x57ff16 */
    c->eip = 0x57ff1eu; recomp_jump(c, 0x57ff20u); return;
}
__attribute__((noinline)) void fn_0057ff20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057ff20 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[6]));  /* 0057ff24 MOV dword ptr [EAX + 0x14],ESI */
    {   /* 0057ff27 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0057ff29 MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0057ff2c CALL 0x57f1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ff31u);
        recomp_call(c, 0x57f1a0u);
    }
    c->eip = 0x57ff2cu; recomp_jump(c, 0x57ff31u); return;
}
__attribute__((noinline)) void fn_0057ff31(X86 *RECOMP_CTX c) {
    {   /* 0057ff31 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0057ff32 MOV EAX,ESI */
    {   /* 0057ff34 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0057ff35 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0057ff36 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0057ff37 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057ff38 RET 0xc */
}
__attribute__((noinline)) void fn_0057ff3b(X86 *RECOMP_CTX c) {
    {   /* 0057ff3b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ff3d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0057ff3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0057ff3f RET 0xc */
}
__attribute__((noinline)) void fn_0057ff50(X86 *RECOMP_CTX c) {
    {   /* 0057ff50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ff52 PUSH 0x981e0b */
        uint32_t v_ = 0x981e0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057ff57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057ff5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057ff5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0057ff65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ff66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ff67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0057ff68 MOV ESI,ECX */
    {   /* 0057ff6a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ff6c PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0057ff6e MOV dword ptr [ESI + 0x4],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0057ff71 MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0057ff74 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ff79u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57ff74u; recomp_jump(c, 0x57ff79u); return;
}
__attribute__((noinline)) void fn_0057ff79(X86 *RECOMP_CTX c) {
    {   /* 0057ff79 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0057ff7c MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0057ff80 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0057ff82 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x57ff86u; recomp_jump(c, 0x57ff97u); return; }  /* 0057ff86 JE 0x57ff97 */
    c->eip = 0x57ff86u; recomp_jump(c, 0x57ff88u); return;
}
__attribute__((noinline)) void fn_0057ff88(X86 *RECOMP_CTX c) {
    {   /* 0057ff88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ff89 PUSH 0xa270cc */
        uint32_t v_ = 0xa270ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057ff8e MOV ECX,EAX */
    {   /* 0057ff90 CALL 0x57da80 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ff95u);
        recomp_call(c, 0x57da80u);
    }
    c->eip = 0x57ff90u; recomp_jump(c, 0x57ff95u); return;
}
__attribute__((noinline)) void fn_0057ff95(X86 *RECOMP_CTX c) {
    c->eip = 0x57ff95u; recomp_jump(c, 0x57ff99u); return;  /* 0057ff95 JMP 0x57ff99 */
}
__attribute__((noinline)) void fn_0057ff97(X86 *RECOMP_CTX c) {
    {   /* 0057ff97 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x57ff97u; recomp_jump(c, 0x57ff99u); return;
}
__attribute__((noinline)) void fn_0057ff99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0057ff99 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0057ff9d MOV dword ptr [ESI + 0xc],EDI */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0057ffa0 MOV dword ptr [ESI],EAX */
    wr8((c->r[6] + 0x10u), (uint8_t)(0x1u));  /* 0057ffa2 MOV byte ptr [ESI + 0x10],0x1 */
    {   /* 0057ffa6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0057ffa7 MOV EAX,ESI */
    {   /* 0057ffa9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0057ffaa MOV dword ptr FS:[0x0],ECX */
    {   /* 0057ffb1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0057ffb4 RET */
}
__attribute__((noinline)) void fn_0057ffc0(X86 *RECOMP_CTX c) {
    {   /* 0057ffc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ffc2 PUSH 0x981e0b */
        uint32_t v_ = 0x981e0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0057ffc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0057ffcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0057ffce MOV dword ptr FS:[0x0],ESP */
    {   /* 0057ffd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ffd6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ffd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057ffd8 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0057ffda MOV EDI,ECX */
    {   /* 0057ffdc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ffe1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x57ffdcu; recomp_jump(c, 0x57ffe1u); return;
}
__attribute__((noinline)) void fn_0057ffe1(X86 *RECOMP_CTX c) {
    {   /* 0057ffe1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0057ffe4 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0057ffe8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057ffea CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0057ffec MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x57fff0u; recomp_jump(c, 0x580001u); return; }  /* 0057fff0 JE 0x580001 */
    c->eip = 0x57fff0u; recomp_jump(c, 0x57fff2u); return;
}
__attribute__((noinline)) void fn_0057fff2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0057fff2 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0057fff6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057fff7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057fff8 MOV ECX,EAX */
    {   /* 0057fffa CALL 0x57da80 */
        c->r[4] -= 4; wr32(c->r[4], 0x57ffffu);
        recomp_call(c, 0x57da80u);
    }
    c->eip = 0x57fffau; recomp_jump(c, 0x57ffffu); return;
}
__attribute__((noinline)) void fn_0057ffff(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0057ffff MOV ESI,EAX */
    c->eip = 0x57ffffu; recomp_jump(c, 0x580001u); return;
}
bool unit_0057d391(X86* c, uint32_t va) {
    switch (va) {
    case 0x57d391: fn_0057d391(c); return true;
    case 0x57d39a: fn_0057d39a(c); return true;
    case 0x57d3a1: fn_0057d3a1(c); return true;
    case 0x57d3a5: fn_0057d3a5(c); return true;
    case 0x57d3ac: fn_0057d3ac(c); return true;
    case 0x57d3b3: fn_0057d3b3(c); return true;
    case 0x57d3b9: fn_0057d3b9(c); return true;
    case 0x57d3bd: fn_0057d3bd(c); return true;
    case 0x57d3c1: fn_0057d3c1(c); return true;
    case 0x57d3c5: fn_0057d3c5(c); return true;
    case 0x57d3d3: fn_0057d3d3(c); return true;
    case 0x57d3d8: fn_0057d3d8(c); return true;
    case 0x57d3dd: fn_0057d3dd(c); return true;
    case 0x57d3e2: fn_0057d3e2(c); return true;
    case 0x57d3e4: fn_0057d3e4(c); return true;
    case 0x57d3f0: fn_0057d3f0(c); return true;
    case 0x57d3ff: fn_0057d3ff(c); return true;
    case 0x57d406: fn_0057d406(c); return true;
    case 0x57d420: fn_0057d420(c); return true;
    case 0x57d42c: fn_0057d42c(c); return true;
    case 0x57d430: fn_0057d430(c); return true;
    case 0x57d444: fn_0057d444(c); return true;
    case 0x57d457: fn_0057d457(c); return true;
    case 0x57d45d: fn_0057d45d(c); return true;
    case 0x57d461: fn_0057d461(c); return true;
    case 0x57d466: fn_0057d466(c); return true;
    case 0x57d47c: fn_0057d47c(c); return true;
    case 0x57d487: fn_0057d487(c); return true;
    case 0x57d496: fn_0057d496(c); return true;
    case 0x57d49d: fn_0057d49d(c); return true;
    case 0x57d4ad: fn_0057d4ad(c); return true;
    case 0x57d4b0: fn_0057d4b0(c); return true;
    case 0x57d4bb: fn_0057d4bb(c); return true;
    case 0x57d4c8: fn_0057d4c8(c); return true;
    case 0x57d4cf: fn_0057d4cf(c); return true;
    case 0x57d4d3: fn_0057d4d3(c); return true;
    case 0x57d4de: fn_0057d4de(c); return true;
    case 0x57d4e5: fn_0057d4e5(c); return true;
    case 0x57d4e7: fn_0057d4e7(c); return true;
    case 0x57d4f1: fn_0057d4f1(c); return true;
    case 0x57d4fa: fn_0057d4fa(c); return true;
    case 0x57d504: fn_0057d504(c); return true;
    case 0x57d50e: fn_0057d50e(c); return true;
    case 0x57d518: fn_0057d518(c); return true;
    case 0x57d520: fn_0057d520(c); return true;
    case 0x57d52f: fn_0057d52f(c); return true;
    case 0x57d54a: fn_0057d54a(c); return true;
    case 0x57d552: fn_0057d552(c); return true;
    case 0x57d555: fn_0057d555(c); return true;
    case 0x57d559: fn_0057d559(c); return true;
    case 0x57d560: fn_0057d560(c); return true;
    case 0x57d58c: fn_0057d58c(c); return true;
    case 0x57d59a: fn_0057d59a(c); return true;
    case 0x57d59c: fn_0057d59c(c); return true;
    case 0x57d5a1: fn_0057d5a1(c); return true;
    case 0x57d5a8: fn_0057d5a8(c); return true;
    case 0x57d5af: fn_0057d5af(c); return true;
    case 0x57d5c4: fn_0057d5c4(c); return true;
    case 0x57d5cb: fn_0057d5cb(c); return true;
    case 0x57d5e3: fn_0057d5e3(c); return true;
    case 0x57d5ea: fn_0057d5ea(c); return true;
    case 0x57d5f6: fn_0057d5f6(c); return true;
    case 0x57d607: fn_0057d607(c); return true;
    case 0x57d60e: fn_0057d60e(c); return true;
    case 0x57d624: fn_0057d624(c); return true;
    case 0x57d62c: fn_0057d62c(c); return true;
    case 0x57d635: fn_0057d635(c); return true;
    case 0x57d641: fn_0057d641(c); return true;
    case 0x57d645: fn_0057d645(c); return true;
    case 0x57d657: fn_0057d657(c); return true;
    case 0x57d65e: fn_0057d65e(c); return true;
    case 0x57d662: fn_0057d662(c); return true;
    case 0x57d674: fn_0057d674(c); return true;
    case 0x57d67b: fn_0057d67b(c); return true;
    case 0x57d67f: fn_0057d67f(c); return true;
    case 0x57d686: fn_0057d686(c); return true;
    case 0x57d695: fn_0057d695(c); return true;
    case 0x57d6a0: fn_0057d6a0(c); return true;
    case 0x57d6a7: fn_0057d6a7(c); return true;
    case 0x57d6ab: fn_0057d6ab(c); return true;
    case 0x57d6bc: fn_0057d6bc(c); return true;
    case 0x57d6c3: fn_0057d6c3(c); return true;
    case 0x57d6c5: fn_0057d6c5(c); return true;
    case 0x57d6d6: fn_0057d6d6(c); return true;
    case 0x57d6dd: fn_0057d6dd(c); return true;
    case 0x57d6ee: fn_0057d6ee(c); return true;
    case 0x57d6f5: fn_0057d6f5(c); return true;
    case 0x57d700: fn_0057d700(c); return true;
    case 0x57d707: fn_0057d707(c); return true;
    case 0x57d70a: fn_0057d70a(c); return true;
    case 0x57d715: fn_0057d715(c); return true;
    case 0x57d71b: fn_0057d71b(c); return true;
    case 0x57d721: fn_0057d721(c); return true;
    case 0x57d732: fn_0057d732(c); return true;
    case 0x57d739: fn_0057d739(c); return true;
    case 0x57d741: fn_0057d741(c); return true;
    case 0x57d74b: fn_0057d74b(c); return true;
    case 0x57d75c: fn_0057d75c(c); return true;
    case 0x57d763: fn_0057d763(c); return true;
    case 0x57d76b: fn_0057d76b(c); return true;
    case 0x57d77f: fn_0057d77f(c); return true;
    case 0x57d786: fn_0057d786(c); return true;
    case 0x57d78e: fn_0057d78e(c); return true;
    case 0x57d7a2: fn_0057d7a2(c); return true;
    case 0x57d7a9: fn_0057d7a9(c); return true;
    case 0x57d7b8: fn_0057d7b8(c); return true;
    case 0x57d7bd: fn_0057d7bd(c); return true;
    case 0x57d7d1: fn_0057d7d1(c); return true;
    case 0x57d7d8: fn_0057d7d8(c); return true;
    case 0x57d7dc: fn_0057d7dc(c); return true;
    case 0x57d7e0: fn_0057d7e0(c); return true;
    case 0x57d7e5: fn_0057d7e5(c); return true;
    case 0x57d7ef: fn_0057d7ef(c); return true;
    case 0x57d7fd: fn_0057d7fd(c); return true;
    case 0x57d804: fn_0057d804(c); return true;
    case 0x57d814: fn_0057d814(c); return true;
    case 0x57d820: fn_0057d820(c); return true;
    case 0x57d828: fn_0057d828(c); return true;
    case 0x57d82f: fn_0057d82f(c); return true;
    case 0x57d835: fn_0057d835(c); return true;
    case 0x57d838: fn_0057d838(c); return true;
    case 0x57d840: fn_0057d840(c); return true;
    case 0x57d849: fn_0057d849(c); return true;
    case 0x57d850: fn_0057d850(c); return true;
    case 0x57d856: fn_0057d856(c); return true;
    case 0x57d85a: fn_0057d85a(c); return true;
    case 0x57d860: fn_0057d860(c); return true;
    case 0x57d867: fn_0057d867(c); return true;
    case 0x57d86c: fn_0057d86c(c); return true;
    case 0x57d877: fn_0057d877(c); return true;
    case 0x57d87b: fn_0057d87b(c); return true;
    case 0x57d882: fn_0057d882(c); return true;
    case 0x57d889: fn_0057d889(c); return true;
    case 0x57d890: fn_0057d890(c); return true;
    case 0x57d8d4: fn_0057d8d4(c); return true;
    case 0x57d8db: fn_0057d8db(c); return true;
    case 0x57d8f2: fn_0057d8f2(c); return true;
    case 0x57d8f4: fn_0057d8f4(c); return true;
    case 0x57d8fe: fn_0057d8fe(c); return true;
    case 0x57d905: fn_0057d905(c); return true;
    case 0x57d91c: fn_0057d91c(c); return true;
    case 0x57d91e: fn_0057d91e(c); return true;
    case 0x57d940: fn_0057d940(c); return true;
    case 0x57d981: fn_0057d981(c); return true;
    case 0x57d9a0: fn_0057d9a0(c); return true;
    case 0x57d9e7: fn_0057d9e7(c); return true;
    case 0x57d9ed: fn_0057d9ed(c); return true;
    case 0x57da10: fn_0057da10(c); return true;
    case 0x57da58: fn_0057da58(c); return true;
    case 0x57da80: fn_0057da80(c); return true;
    case 0x57dacd: fn_0057dacd(c); return true;
    case 0x57daf0: fn_0057daf0(c); return true;
    case 0x57db1d: fn_0057db1d(c); return true;
    case 0x57db23: fn_0057db23(c); return true;
    case 0x57db40: fn_0057db40(c); return true;
    case 0x57db63: fn_0057db63(c); return true;
    case 0x57db6d: fn_0057db6d(c); return true;
    case 0x57db71: fn_0057db71(c); return true;
    case 0x57db76: fn_0057db76(c); return true;
    case 0x57db7d: fn_0057db7d(c); return true;
    case 0x57db94: fn_0057db94(c); return true;
    case 0x57dba1: fn_0057dba1(c); return true;
    case 0x57dba3: fn_0057dba3(c); return true;
    case 0x57dba7: fn_0057dba7(c); return true;
    case 0x57dbb2: fn_0057dbb2(c); return true;
    case 0x57dbb5: fn_0057dbb5(c); return true;
    case 0x57dbb9: fn_0057dbb9(c); return true;
    case 0x57dbbe: fn_0057dbbe(c); return true;
    case 0x57dbc2: fn_0057dbc2(c); return true;
    case 0x57dbc9: fn_0057dbc9(c); return true;
    case 0x57dbdc: fn_0057dbdc(c); return true;
    case 0x57dbe9: fn_0057dbe9(c); return true;
    case 0x57dbeb: fn_0057dbeb(c); return true;
    case 0x57dbed: fn_0057dbed(c); return true;
    case 0x57dc08: fn_0057dc08(c); return true;
    case 0x57dc1b: fn_0057dc1b(c); return true;
    case 0x57dc1d: fn_0057dc1d(c); return true;
    case 0x57dc3e: fn_0057dc3e(c); return true;
    case 0x57dc60: fn_0057dc60(c); return true;
    case 0x57dc6f: fn_0057dc6f(c); return true;
    case 0x57dc7d: fn_0057dc7d(c); return true;
    case 0x57dc8b: fn_0057dc8b(c); return true;
    case 0x57dc99: fn_0057dc99(c); return true;
    case 0x57dca7: fn_0057dca7(c); return true;
    case 0x57dcb5: fn_0057dcb5(c); return true;
    case 0x57dcc3: fn_0057dcc3(c); return true;
    case 0x57dcd1: fn_0057dcd1(c); return true;
    case 0x57dcdf: fn_0057dcdf(c); return true;
    case 0x57dcf0: fn_0057dcf0(c); return true;
    case 0x57dcfe: fn_0057dcfe(c); return true;
    case 0x57dd0c: fn_0057dd0c(c); return true;
    case 0x57dd1a: fn_0057dd1a(c); return true;
    case 0x57dd28: fn_0057dd28(c); return true;
    case 0x57dd36: fn_0057dd36(c); return true;
    case 0x57dd44: fn_0057dd44(c); return true;
    case 0x57dd52: fn_0057dd52(c); return true;
    case 0x57dd60: fn_0057dd60(c); return true;
    case 0x57dd6e: fn_0057dd6e(c); return true;
    case 0x57dd7c: fn_0057dd7c(c); return true;
    case 0x57dd8a: fn_0057dd8a(c); return true;
    case 0x57dd98: fn_0057dd98(c); return true;
    case 0x57dda6: fn_0057dda6(c); return true;
    case 0x57ddb4: fn_0057ddb4(c); return true;
    case 0x57ddc2: fn_0057ddc2(c); return true;
    case 0x57ddd0: fn_0057ddd0(c); return true;
    case 0x57ddde: fn_0057ddde(c); return true;
    case 0x57ddec: fn_0057ddec(c); return true;
    case 0x57ddfa: fn_0057ddfa(c); return true;
    case 0x57de08: fn_0057de08(c); return true;
    case 0x57de19: fn_0057de19(c); return true;
    case 0x57de2a: fn_0057de2a(c); return true;
    case 0x57de3b: fn_0057de3b(c); return true;
    case 0x57de4c: fn_0057de4c(c); return true;
    case 0x57de5d: fn_0057de5d(c); return true;
    case 0x57de6e: fn_0057de6e(c); return true;
    case 0x57de7f: fn_0057de7f(c); return true;
    case 0x57de90: fn_0057de90(c); return true;
    case 0x57dea1: fn_0057dea1(c); return true;
    case 0x57deb2: fn_0057deb2(c); return true;
    case 0x57dec3: fn_0057dec3(c); return true;
    case 0x57ded4: fn_0057ded4(c); return true;
    case 0x57dee5: fn_0057dee5(c); return true;
    case 0x57def6: fn_0057def6(c); return true;
    case 0x57df07: fn_0057df07(c); return true;
    case 0x57df18: fn_0057df18(c); return true;
    case 0x57df29: fn_0057df29(c); return true;
    case 0x57df3a: fn_0057df3a(c); return true;
    case 0x57df4b: fn_0057df4b(c); return true;
    case 0x57df5c: fn_0057df5c(c); return true;
    case 0x57df6d: fn_0057df6d(c); return true;
    case 0x57df7e: fn_0057df7e(c); return true;
    case 0x57df8f: fn_0057df8f(c); return true;
    case 0x57dfa0: fn_0057dfa0(c); return true;
    case 0x57dfb1: fn_0057dfb1(c); return true;
    case 0x57dfc2: fn_0057dfc2(c); return true;
    case 0x57dfd3: fn_0057dfd3(c); return true;
    case 0x57dfe4: fn_0057dfe4(c); return true;
    case 0x57dff5: fn_0057dff5(c); return true;
    case 0x57e006: fn_0057e006(c); return true;
    case 0x57e017: fn_0057e017(c); return true;
    case 0x57e028: fn_0057e028(c); return true;
    case 0x57e039: fn_0057e039(c); return true;
    case 0x57e04a: fn_0057e04a(c); return true;
    case 0x57e05b: fn_0057e05b(c); return true;
    case 0x57e06c: fn_0057e06c(c); return true;
    case 0x57e07d: fn_0057e07d(c); return true;
    case 0x57e08e: fn_0057e08e(c); return true;
    case 0x57e09f: fn_0057e09f(c); return true;
    case 0x57e0b0: fn_0057e0b0(c); return true;
    case 0x57e0c1: fn_0057e0c1(c); return true;
    case 0x57e0d2: fn_0057e0d2(c); return true;
    case 0x57e0e3: fn_0057e0e3(c); return true;
    case 0x57e0f4: fn_0057e0f4(c); return true;
    case 0x57e105: fn_0057e105(c); return true;
    case 0x57e116: fn_0057e116(c); return true;
    case 0x57e127: fn_0057e127(c); return true;
    case 0x57e138: fn_0057e138(c); return true;
    case 0x57e149: fn_0057e149(c); return true;
    case 0x57e15a: fn_0057e15a(c); return true;
    case 0x57e16b: fn_0057e16b(c); return true;
    case 0x57e17c: fn_0057e17c(c); return true;
    case 0x57e18d: fn_0057e18d(c); return true;
    case 0x57e19e: fn_0057e19e(c); return true;
    case 0x57e1af: fn_0057e1af(c); return true;
    case 0x57e1c0: fn_0057e1c0(c); return true;
    case 0x57e1d1: fn_0057e1d1(c); return true;
    case 0x57e1e2: fn_0057e1e2(c); return true;
    case 0x57e1f3: fn_0057e1f3(c); return true;
    case 0x57e204: fn_0057e204(c); return true;
    case 0x57e215: fn_0057e215(c); return true;
    case 0x57e226: fn_0057e226(c); return true;
    case 0x57e237: fn_0057e237(c); return true;
    case 0x57e248: fn_0057e248(c); return true;
    case 0x57e259: fn_0057e259(c); return true;
    case 0x57e26a: fn_0057e26a(c); return true;
    case 0x57e27b: fn_0057e27b(c); return true;
    case 0x57e28c: fn_0057e28c(c); return true;
    case 0x57e29d: fn_0057e29d(c); return true;
    case 0x57e2ae: fn_0057e2ae(c); return true;
    case 0x57e2bf: fn_0057e2bf(c); return true;
    case 0x57e2d0: fn_0057e2d0(c); return true;
    case 0x57e2e1: fn_0057e2e1(c); return true;
    case 0x57e2f2: fn_0057e2f2(c); return true;
    case 0x57e303: fn_0057e303(c); return true;
    case 0x57e314: fn_0057e314(c); return true;
    case 0x57e325: fn_0057e325(c); return true;
    case 0x57e336: fn_0057e336(c); return true;
    case 0x57e347: fn_0057e347(c); return true;
    case 0x57e358: fn_0057e358(c); return true;
    case 0x57e369: fn_0057e369(c); return true;
    case 0x57e37a: fn_0057e37a(c); return true;
    case 0x57e38b: fn_0057e38b(c); return true;
    case 0x57e39c: fn_0057e39c(c); return true;
    case 0x57e3ad: fn_0057e3ad(c); return true;
    case 0x57e3be: fn_0057e3be(c); return true;
    case 0x57e3cf: fn_0057e3cf(c); return true;
    case 0x57e3e0: fn_0057e3e0(c); return true;
    case 0x57e3f1: fn_0057e3f1(c); return true;
    case 0x57e402: fn_0057e402(c); return true;
    case 0x57e413: fn_0057e413(c); return true;
    case 0x57e424: fn_0057e424(c); return true;
    case 0x57e435: fn_0057e435(c); return true;
    case 0x57e446: fn_0057e446(c); return true;
    case 0x57e457: fn_0057e457(c); return true;
    case 0x57e468: fn_0057e468(c); return true;
    case 0x57e479: fn_0057e479(c); return true;
    case 0x57e48a: fn_0057e48a(c); return true;
    case 0x57e49b: fn_0057e49b(c); return true;
    case 0x57e4ac: fn_0057e4ac(c); return true;
    case 0x57e4bd: fn_0057e4bd(c); return true;
    case 0x57e4ce: fn_0057e4ce(c); return true;
    case 0x57e4df: fn_0057e4df(c); return true;
    case 0x57e4f0: fn_0057e4f0(c); return true;
    case 0x57e501: fn_0057e501(c); return true;
    case 0x57e512: fn_0057e512(c); return true;
    case 0x57e523: fn_0057e523(c); return true;
    case 0x57e534: fn_0057e534(c); return true;
    case 0x57e545: fn_0057e545(c); return true;
    case 0x57e556: fn_0057e556(c); return true;
    case 0x57e567: fn_0057e567(c); return true;
    case 0x57e578: fn_0057e578(c); return true;
    case 0x57e589: fn_0057e589(c); return true;
    case 0x57e59a: fn_0057e59a(c); return true;
    case 0x57e5ab: fn_0057e5ab(c); return true;
    case 0x57e5bc: fn_0057e5bc(c); return true;
    case 0x57e5cd: fn_0057e5cd(c); return true;
    case 0x57e5de: fn_0057e5de(c); return true;
    case 0x57e5ef: fn_0057e5ef(c); return true;
    case 0x57e600: fn_0057e600(c); return true;
    case 0x57e611: fn_0057e611(c); return true;
    case 0x57e622: fn_0057e622(c); return true;
    case 0x57e633: fn_0057e633(c); return true;
    case 0x57e644: fn_0057e644(c); return true;
    case 0x57e655: fn_0057e655(c); return true;
    case 0x57e666: fn_0057e666(c); return true;
    case 0x57e677: fn_0057e677(c); return true;
    case 0x57e688: fn_0057e688(c); return true;
    case 0x57e699: fn_0057e699(c); return true;
    case 0x57e6aa: fn_0057e6aa(c); return true;
    case 0x57e6bb: fn_0057e6bb(c); return true;
    case 0x57e6cc: fn_0057e6cc(c); return true;
    case 0x57e6dd: fn_0057e6dd(c); return true;
    case 0x57e6ee: fn_0057e6ee(c); return true;
    case 0x57e6ff: fn_0057e6ff(c); return true;
    case 0x57e710: fn_0057e710(c); return true;
    case 0x57e721: fn_0057e721(c); return true;
    case 0x57e732: fn_0057e732(c); return true;
    case 0x57e743: fn_0057e743(c); return true;
    case 0x57e754: fn_0057e754(c); return true;
    case 0x57e765: fn_0057e765(c); return true;
    case 0x57e776: fn_0057e776(c); return true;
    case 0x57e787: fn_0057e787(c); return true;
    case 0x57e798: fn_0057e798(c); return true;
    case 0x57e7a9: fn_0057e7a9(c); return true;
    case 0x57e7ba: fn_0057e7ba(c); return true;
    case 0x57e7cb: fn_0057e7cb(c); return true;
    case 0x57e7dc: fn_0057e7dc(c); return true;
    case 0x57e7ed: fn_0057e7ed(c); return true;
    case 0x57e7fe: fn_0057e7fe(c); return true;
    case 0x57e80f: fn_0057e80f(c); return true;
    case 0x57e820: fn_0057e820(c); return true;
    case 0x57e831: fn_0057e831(c); return true;
    case 0x57e842: fn_0057e842(c); return true;
    case 0x57e853: fn_0057e853(c); return true;
    case 0x57e864: fn_0057e864(c); return true;
    case 0x57e875: fn_0057e875(c); return true;
    case 0x57e886: fn_0057e886(c); return true;
    case 0x57e897: fn_0057e897(c); return true;
    case 0x57e8a8: fn_0057e8a8(c); return true;
    case 0x57e8b9: fn_0057e8b9(c); return true;
    case 0x57e8ca: fn_0057e8ca(c); return true;
    case 0x57e8db: fn_0057e8db(c); return true;
    case 0x57e8ec: fn_0057e8ec(c); return true;
    case 0x57e8fd: fn_0057e8fd(c); return true;
    case 0x57e90e: fn_0057e90e(c); return true;
    case 0x57e91f: fn_0057e91f(c); return true;
    case 0x57e930: fn_0057e930(c); return true;
    case 0x57e941: fn_0057e941(c); return true;
    case 0x57e952: fn_0057e952(c); return true;
    case 0x57e963: fn_0057e963(c); return true;
    case 0x57e974: fn_0057e974(c); return true;
    case 0x57e985: fn_0057e985(c); return true;
    case 0x57e996: fn_0057e996(c); return true;
    case 0x57e9a7: fn_0057e9a7(c); return true;
    case 0x57e9b8: fn_0057e9b8(c); return true;
    case 0x57e9c9: fn_0057e9c9(c); return true;
    case 0x57e9da: fn_0057e9da(c); return true;
    case 0x57e9eb: fn_0057e9eb(c); return true;
    case 0x57e9fc: fn_0057e9fc(c); return true;
    case 0x57ea0d: fn_0057ea0d(c); return true;
    case 0x57ea1e: fn_0057ea1e(c); return true;
    case 0x57ea2f: fn_0057ea2f(c); return true;
    case 0x57ea40: fn_0057ea40(c); return true;
    case 0x57ea51: fn_0057ea51(c); return true;
    case 0x57ea62: fn_0057ea62(c); return true;
    case 0x57ea73: fn_0057ea73(c); return true;
    case 0x57ea84: fn_0057ea84(c); return true;
    case 0x57ea95: fn_0057ea95(c); return true;
    case 0x57eaa6: fn_0057eaa6(c); return true;
    case 0x57eab7: fn_0057eab7(c); return true;
    case 0x57eac8: fn_0057eac8(c); return true;
    case 0x57ead9: fn_0057ead9(c); return true;
    case 0x57eae0: fn_0057eae0(c); return true;
    case 0x57eb08: fn_0057eb08(c); return true;
    case 0x57eb0d: fn_0057eb0d(c); return true;
    case 0x57eb1a: fn_0057eb1a(c); return true;
    case 0x57eb20: fn_0057eb20(c); return true;
    case 0x57eb30: fn_0057eb30(c); return true;
    case 0x57eb37: fn_0057eb37(c); return true;
    case 0x57eb42: fn_0057eb42(c); return true;
    case 0x57eb46: fn_0057eb46(c); return true;
    case 0x57eb4f: fn_0057eb4f(c); return true;
    case 0x57eb5c: fn_0057eb5c(c); return true;
    case 0x57eb63: fn_0057eb63(c); return true;
    case 0x57eb7a: fn_0057eb7a(c); return true;
    case 0x57eb94: fn_0057eb94(c); return true;
    case 0x57eb9c: fn_0057eb9c(c); return true;
    case 0x57eba5: fn_0057eba5(c); return true;
    case 0x57eba9: fn_0057eba9(c); return true;
    case 0x57ebb4: fn_0057ebb4(c); return true;
    case 0x57ebb7: fn_0057ebb7(c); return true;
    case 0x57ebbb: fn_0057ebbb(c); return true;
    case 0x57ebc4: fn_0057ebc4(c); return true;
    case 0x57ebcb: fn_0057ebcb(c); return true;
    case 0x57ebda: fn_0057ebda(c); return true;
    case 0x57ebe0: fn_0057ebe0(c); return true;
    case 0x57ebf0: fn_0057ebf0(c); return true;
    case 0x57ebf9: fn_0057ebf9(c); return true;
    case 0x57ec00: fn_0057ec00(c); return true;
    case 0x57ec0c: fn_0057ec0c(c); return true;
    case 0x57ec11: fn_0057ec11(c); return true;
    case 0x57ec29: fn_0057ec29(c); return true;
    case 0x57ec41: fn_0057ec41(c); return true;
    case 0x57ec43: fn_0057ec43(c); return true;
    case 0x57ec60: fn_0057ec60(c); return true;
    case 0x57ec74: fn_0057ec74(c); return true;
    case 0x57ec76: fn_0057ec76(c); return true;
    case 0x57ec86: fn_0057ec86(c); return true;
    case 0x57ec92: fn_0057ec92(c); return true;
    case 0x57ec97: fn_0057ec97(c); return true;
    case 0x57ec9e: fn_0057ec9e(c); return true;
    case 0x57ecc0: fn_0057ecc0(c); return true;
    case 0x57ecea: fn_0057ecea(c); return true;
    case 0x57ecf0: fn_0057ecf0(c); return true;
    case 0x57ecfd: fn_0057ecfd(c); return true;
    case 0x57ed05: fn_0057ed05(c); return true;
    case 0x57ed07: fn_0057ed07(c); return true;
    case 0x57ed0b: fn_0057ed0b(c); return true;
    case 0x57ed0d: fn_0057ed0d(c); return true;
    case 0x57ed0f: fn_0057ed0f(c); return true;
    case 0x57ed16: fn_0057ed16(c); return true;
    case 0x57ed29: fn_0057ed29(c); return true;
    case 0x57ed31: fn_0057ed31(c); return true;
    case 0x57ed35: fn_0057ed35(c); return true;
    case 0x57ed37: fn_0057ed37(c); return true;
    case 0x57ed47: fn_0057ed47(c); return true;
    case 0x57ed4d: fn_0057ed4d(c); return true;
    case 0x57ed51: fn_0057ed51(c); return true;
    case 0x57ed5f: fn_0057ed5f(c); return true;
    case 0x57ed61: fn_0057ed61(c); return true;
    case 0x57ed6e: fn_0057ed6e(c); return true;
    case 0x57ed70: fn_0057ed70(c); return true;
    case 0x57ed90: fn_0057ed90(c); return true;
    case 0x57edc5: fn_0057edc5(c); return true;
    case 0x57edd0: fn_0057edd0(c); return true;
    case 0x57edd4: fn_0057edd4(c); return true;
    case 0x57edda: fn_0057edda(c); return true;
    case 0x57edf1: fn_0057edf1(c); return true;
    case 0x57ee01: fn_0057ee01(c); return true;
    case 0x57ee04: fn_0057ee04(c); return true;
    case 0x57ee0a: fn_0057ee0a(c); return true;
    case 0x57ee21: fn_0057ee21(c); return true;
    case 0x57ee2b: fn_0057ee2b(c); return true;
    case 0x57ee35: fn_0057ee35(c); return true;
    case 0x57ee3f: fn_0057ee3f(c); return true;
    case 0x57ee47: fn_0057ee47(c); return true;
    case 0x57ee50: fn_0057ee50(c); return true;
    case 0x57ee56: fn_0057ee56(c); return true;
    case 0x57ee6b: fn_0057ee6b(c); return true;
    case 0x57ee75: fn_0057ee75(c); return true;
    case 0x57ee83: fn_0057ee83(c); return true;
    case 0x57ee98: fn_0057ee98(c); return true;
    case 0x57eea2: fn_0057eea2(c); return true;
    case 0x57eeac: fn_0057eeac(c); return true;
    case 0x57eeb6: fn_0057eeb6(c); return true;
    case 0x57eec0: fn_0057eec0(c); return true;
    case 0x57eec6: fn_0057eec6(c); return true;
    case 0x57eee0: fn_0057eee0(c); return true;
    case 0x57ef06: fn_0057ef06(c); return true;
    case 0x57ef10: fn_0057ef10(c); return true;
    case 0x57ef16: fn_0057ef16(c); return true;
    case 0x57ef1c: fn_0057ef1c(c); return true;
    case 0x57ef22: fn_0057ef22(c); return true;
    case 0x57ef28: fn_0057ef28(c); return true;
    case 0x57ef2f: fn_0057ef2f(c); return true;
    case 0x57ef33: fn_0057ef33(c); return true;
    case 0x57ef3a: fn_0057ef3a(c); return true;
    case 0x57ef40: fn_0057ef40(c); return true;
    case 0x57ef47: fn_0057ef47(c); return true;
    case 0x57ef4d: fn_0057ef4d(c); return true;
    case 0x57ef5e: fn_0057ef5e(c); return true;
    case 0x57ef61: fn_0057ef61(c); return true;
    case 0x57ef69: fn_0057ef69(c); return true;
    case 0x57ef70: fn_0057ef70(c); return true;
    case 0x57ef75: fn_0057ef75(c); return true;
    case 0x57ef7b: fn_0057ef7b(c); return true;
    case 0x57ef7e: fn_0057ef7e(c); return true;
    case 0x57ef89: fn_0057ef89(c); return true;
    case 0x57ef90: fn_0057ef90(c); return true;
    case 0x57ef9a: fn_0057ef9a(c); return true;
    case 0x57efa0: fn_0057efa0(c); return true;
    case 0x57efa6: fn_0057efa6(c); return true;
    case 0x57efac: fn_0057efac(c); return true;
    case 0x57efb2: fn_0057efb2(c); return true;
    case 0x57efb9: fn_0057efb9(c); return true;
    case 0x57efbd: fn_0057efbd(c); return true;
    case 0x57efc4: fn_0057efc4(c); return true;
    case 0x57efca: fn_0057efca(c); return true;
    case 0x57efd1: fn_0057efd1(c); return true;
    case 0x57efd7: fn_0057efd7(c); return true;
    case 0x57efe8: fn_0057efe8(c); return true;
    case 0x57efeb: fn_0057efeb(c); return true;
    case 0x57eff3: fn_0057eff3(c); return true;
    case 0x57effa: fn_0057effa(c); return true;
    case 0x57efff: fn_0057efff(c); return true;
    case 0x57f005: fn_0057f005(c); return true;
    case 0x57f008: fn_0057f008(c); return true;
    case 0x57f014: fn_0057f014(c); return true;
    case 0x57f02d: fn_0057f02d(c); return true;
    case 0x57f050: fn_0057f050(c); return true;
    case 0x57f060: fn_0057f060(c); return true;
    case 0x57f070: fn_0057f070(c); return true;
    case 0x57f07b: fn_0057f07b(c); return true;
    case 0x57f085: fn_0057f085(c); return true;
    case 0x57f090: fn_0057f090(c); return true;
    case 0x57f097: fn_0057f097(c); return true;
    case 0x57f09b: fn_0057f09b(c); return true;
    case 0x57f09e: fn_0057f09e(c); return true;
    case 0x57f0a2: fn_0057f0a2(c); return true;
    case 0x57f0a9: fn_0057f0a9(c); return true;
    case 0x57f0b4: fn_0057f0b4(c); return true;
    case 0x57f0bd: fn_0057f0bd(c); return true;
    case 0x57f0c0: fn_0057f0c0(c); return true;
    case 0x57f0c8: fn_0057f0c8(c); return true;
    case 0x57f0d5: fn_0057f0d5(c); return true;
    case 0x57f0db: fn_0057f0db(c); return true;
    case 0x57f0e2: fn_0057f0e2(c); return true;
    case 0x57f0e7: fn_0057f0e7(c); return true;
    case 0x57f0f2: fn_0057f0f2(c); return true;
    case 0x57f0f6: fn_0057f0f6(c); return true;
    case 0x57f107: fn_0057f107(c); return true;
    case 0x57f11b: fn_0057f11b(c); return true;
    case 0x57f122: fn_0057f122(c); return true;
    case 0x57f12b: fn_0057f12b(c); return true;
    case 0x57f136: fn_0057f136(c); return true;
    case 0x57f140: fn_0057f140(c); return true;
    case 0x57f146: fn_0057f146(c); return true;
    case 0x57f151: fn_0057f151(c); return true;
    case 0x57f15d: fn_0057f15d(c); return true;
    case 0x57f160: fn_0057f160(c); return true;
    case 0x57f169: fn_0057f169(c); return true;
    case 0x57f171: fn_0057f171(c); return true;
    case 0x57f179: fn_0057f179(c); return true;
    case 0x57f180: fn_0057f180(c); return true;
    case 0x57f184: fn_0057f184(c); return true;
    case 0x57f18d: fn_0057f18d(c); return true;
    case 0x57f196: fn_0057f196(c); return true;
    case 0x57f198: fn_0057f198(c); return true;
    case 0x57f1a0: fn_0057f1a0(c); return true;
    case 0x57f1e1: fn_0057f1e1(c); return true;
    case 0x57f1ed: fn_0057f1ed(c); return true;
    case 0x57f1f7: fn_0057f1f7(c); return true;
    case 0x57f202: fn_0057f202(c); return true;
    case 0x57f21d: fn_0057f21d(c); return true;
    case 0x57f224: fn_0057f224(c); return true;
    case 0x57f22a: fn_0057f22a(c); return true;
    case 0x57f25f: fn_0057f25f(c); return true;
    case 0x57f260: fn_0057f260(c); return true;
    case 0x57f293: fn_0057f293(c); return true;
    case 0x57f29c: fn_0057f29c(c); return true;
    case 0x57f2a2: fn_0057f2a2(c); return true;
    case 0x57f2aa: fn_0057f2aa(c); return true;
    case 0x57f2bc: fn_0057f2bc(c); return true;
    case 0x57f2c2: fn_0057f2c2(c); return true;
    case 0x57f2e9: fn_0057f2e9(c); return true;
    case 0x57f2eb: fn_0057f2eb(c); return true;
    case 0x57f2f0: fn_0057f2f0(c); return true;
    case 0x57f301: fn_0057f301(c); return true;
    case 0x57f30a: fn_0057f30a(c); return true;
    case 0x57f31f: fn_0057f31f(c); return true;
    case 0x57f328: fn_0057f328(c); return true;
    case 0x57f336: fn_0057f336(c); return true;
    case 0x57f360: fn_0057f360(c); return true;
    case 0x57f365: fn_0057f365(c); return true;
    case 0x57f36c: fn_0057f36c(c); return true;
    case 0x57f370: fn_0057f370(c); return true;
    case 0x57f373: fn_0057f373(c); return true;
    case 0x57f376: fn_0057f376(c); return true;
    case 0x57f386: fn_0057f386(c); return true;
    case 0x57f38d: fn_0057f38d(c); return true;
    case 0x57f391: fn_0057f391(c); return true;
    case 0x57f39b: fn_0057f39b(c); return true;
    case 0x57f3a4: fn_0057f3a4(c); return true;
    case 0x57f3ab: fn_0057f3ab(c); return true;
    case 0x57f3b0: fn_0057f3b0(c); return true;
    case 0x57f3b7: fn_0057f3b7(c); return true;
    case 0x57f3bb: fn_0057f3bb(c); return true;
    case 0x57f3c0: fn_0057f3c0(c); return true;
    case 0x57f3c3: fn_0057f3c3(c); return true;
    case 0x57f3cf: fn_0057f3cf(c); return true;
    case 0x57f3e5: fn_0057f3e5(c); return true;
    case 0x57f3ec: fn_0057f3ec(c); return true;
    case 0x57f3f3: fn_0057f3f3(c); return true;
    case 0x57f3fa: fn_0057f3fa(c); return true;
    case 0x57f3fe: fn_0057f3fe(c); return true;
    case 0x57f401: fn_0057f401(c); return true;
    case 0x57f414: fn_0057f414(c); return true;
    case 0x57f41c: fn_0057f41c(c); return true;
    case 0x57f430: fn_0057f430(c); return true;
    case 0x57f44f: fn_0057f44f(c); return true;
    case 0x57f460: fn_0057f460(c); return true;
    case 0x57f467: fn_0057f467(c); return true;
    case 0x57f470: fn_0057f470(c); return true;
    case 0x57f477: fn_0057f477(c); return true;
    case 0x57f47b: fn_0057f47b(c); return true;
    case 0x57f47e: fn_0057f47e(c); return true;
    case 0x57f482: fn_0057f482(c); return true;
    case 0x57f493: fn_0057f493(c); return true;
    case 0x57f496: fn_0057f496(c); return true;
    case 0x57f4ab: fn_0057f4ab(c); return true;
    case 0x57f4b7: fn_0057f4b7(c); return true;
    case 0x57f4c6: fn_0057f4c6(c); return true;
    case 0x57f4d7: fn_0057f4d7(c); return true;
    case 0x57f4e9: fn_0057f4e9(c); return true;
    case 0x57f4f9: fn_0057f4f9(c); return true;
    case 0x57f500: fn_0057f500(c); return true;
    case 0x57f510: fn_0057f510(c); return true;
    case 0x57f512: fn_0057f512(c); return true;
    case 0x57f516: fn_0057f516(c); return true;
    case 0x57f51e: fn_0057f51e(c); return true;
    case 0x57f522: fn_0057f522(c); return true;
    case 0x57f52b: fn_0057f52b(c); return true;
    case 0x57f536: fn_0057f536(c); return true;
    case 0x57f546: fn_0057f546(c); return true;
    case 0x57f548: fn_0057f548(c); return true;
    case 0x57f54c: fn_0057f54c(c); return true;
    case 0x57f54e: fn_0057f54e(c); return true;
    case 0x57f55b: fn_0057f55b(c); return true;
    case 0x57f562: fn_0057f562(c); return true;
    case 0x57f573: fn_0057f573(c); return true;
    case 0x57f577: fn_0057f577(c); return true;
    case 0x57f57f: fn_0057f57f(c); return true;
    case 0x57f586: fn_0057f586(c); return true;
    case 0x57f589: fn_0057f589(c); return true;
    case 0x57f58c: fn_0057f58c(c); return true;
    case 0x57f594: fn_0057f594(c); return true;
    case 0x57f59c: fn_0057f59c(c); return true;
    case 0x57f5b3: fn_0057f5b3(c); return true;
    case 0x57f5c1: fn_0057f5c1(c); return true;
    case 0x57f5d8: fn_0057f5d8(c); return true;
    case 0x57f5e8: fn_0057f5e8(c); return true;
    case 0x57f5ee: fn_0057f5ee(c); return true;
    case 0x57f5fa: fn_0057f5fa(c); return true;
    case 0x57f600: fn_0057f600(c); return true;
    case 0x57f60c: fn_0057f60c(c); return true;
    case 0x57f612: fn_0057f612(c); return true;
    case 0x57f616: fn_0057f616(c); return true;
    case 0x57f61b: fn_0057f61b(c); return true;
    case 0x57f620: fn_0057f620(c); return true;
    case 0x57f62b: fn_0057f62b(c); return true;
    case 0x57f62e: fn_0057f62e(c); return true;
    case 0x57f64b: fn_0057f64b(c); return true;
    case 0x57f666: fn_0057f666(c); return true;
    case 0x57f670: fn_0057f670(c); return true;
    case 0x57f68a: fn_0057f68a(c); return true;
    case 0x57f692: fn_0057f692(c); return true;
    case 0x57f69b: fn_0057f69b(c); return true;
    case 0x57f6a3: fn_0057f6a3(c); return true;
    case 0x57f6aa: fn_0057f6aa(c); return true;
    case 0x57f6b1: fn_0057f6b1(c); return true;
    case 0x57f6c1: fn_0057f6c1(c); return true;
    case 0x57f6c5: fn_0057f6c5(c); return true;
    case 0x57f6cd: fn_0057f6cd(c); return true;
    case 0x57f6d1: fn_0057f6d1(c); return true;
    case 0x57f6d9: fn_0057f6d9(c); return true;
    case 0x57f6e0: fn_0057f6e0(c); return true;
    case 0x57f6e7: fn_0057f6e7(c); return true;
    case 0x57f6f3: fn_0057f6f3(c); return true;
    case 0x57f6f7: fn_0057f6f7(c); return true;
    case 0x57f6fd: fn_0057f6fd(c); return true;
    case 0x57f70b: fn_0057f70b(c); return true;
    case 0x57f717: fn_0057f717(c); return true;
    case 0x57f720: fn_0057f720(c); return true;
    case 0x57f723: fn_0057f723(c); return true;
    case 0x57f72a: fn_0057f72a(c); return true;
    case 0x57f739: fn_0057f739(c); return true;
    case 0x57f748: fn_0057f748(c); return true;
    case 0x57f757: fn_0057f757(c); return true;
    case 0x57f76e: fn_0057f76e(c); return true;
    case 0x57f77d: fn_0057f77d(c); return true;
    case 0x57f78c: fn_0057f78c(c); return true;
    case 0x57f793: fn_0057f793(c); return true;
    case 0x57f79a: fn_0057f79a(c); return true;
    case 0x57f7b4: fn_0057f7b4(c); return true;
    case 0x57f7c5: fn_0057f7c5(c); return true;
    case 0x57f7db: fn_0057f7db(c); return true;
    case 0x57f7e3: fn_0057f7e3(c); return true;
    case 0x57f7ef: fn_0057f7ef(c); return true;
    case 0x57f805: fn_0057f805(c); return true;
    case 0x57f80d: fn_0057f80d(c); return true;
    case 0x57f819: fn_0057f819(c); return true;
    case 0x57f831: fn_0057f831(c); return true;
    case 0x57f839: fn_0057f839(c); return true;
    case 0x57f845: fn_0057f845(c); return true;
    case 0x57f85b: fn_0057f85b(c); return true;
    case 0x57f863: fn_0057f863(c); return true;
    case 0x57f86f: fn_0057f86f(c); return true;
    case 0x57f885: fn_0057f885(c); return true;
    case 0x57f88d: fn_0057f88d(c); return true;
    case 0x57f899: fn_0057f899(c); return true;
    case 0x57f8a7: fn_0057f8a7(c); return true;
    case 0x57f8b2: fn_0057f8b2(c); return true;
    case 0x57f8c1: fn_0057f8c1(c); return true;
    case 0x57f8c8: fn_0057f8c8(c); return true;
    case 0x57f8e3: fn_0057f8e3(c); return true;
    case 0x57f8eb: fn_0057f8eb(c); return true;
    case 0x57f8f7: fn_0057f8f7(c); return true;
    case 0x57f905: fn_0057f905(c); return true;
    case 0x57f910: fn_0057f910(c); return true;
    case 0x57f91c: fn_0057f91c(c); return true;
    case 0x57f925: fn_0057f925(c); return true;
    case 0x57f940: fn_0057f940(c); return true;
    case 0x57f948: fn_0057f948(c); return true;
    case 0x57f954: fn_0057f954(c); return true;
    case 0x57f95d: fn_0057f95d(c); return true;
    case 0x57f978: fn_0057f978(c); return true;
    case 0x57f980: fn_0057f980(c); return true;
    case 0x57f98c: fn_0057f98c(c); return true;
    case 0x57f9a4: fn_0057f9a4(c); return true;
    case 0x57f9ac: fn_0057f9ac(c); return true;
    case 0x57f9b8: fn_0057f9b8(c); return true;
    case 0x57f9c8: fn_0057f9c8(c); return true;
    case 0x57f9d6: fn_0057f9d6(c); return true;
    case 0x57f9e9: fn_0057f9e9(c); return true;
    case 0x57f9fd: fn_0057f9fd(c); return true;
    case 0x57fa05: fn_0057fa05(c); return true;
    case 0x57fa15: fn_0057fa15(c); return true;
    case 0x57fa30: fn_0057fa30(c); return true;
    case 0x57fa36: fn_0057fa36(c); return true;
    case 0x57fa3e: fn_0057fa3e(c); return true;
    case 0x57fa4e: fn_0057fa4e(c); return true;
    case 0x57fa69: fn_0057fa69(c); return true;
    case 0x57fa6f: fn_0057fa6f(c); return true;
    case 0x57fa77: fn_0057fa77(c); return true;
    case 0x57fa8b: fn_0057fa8b(c); return true;
    case 0x57fa9c: fn_0057fa9c(c); return true;
    case 0x57faa2: fn_0057faa2(c); return true;
    case 0x57faaf: fn_0057faaf(c); return true;
    case 0x57faba: fn_0057faba(c); return true;
    case 0x57fac2: fn_0057fac2(c); return true;
    case 0x57fad0: fn_0057fad0(c); return true;
    case 0x57fae1: fn_0057fae1(c); return true;
    case 0x57faf2: fn_0057faf2(c); return true;
    case 0x57faf6: fn_0057faf6(c); return true;
    case 0x57fb02: fn_0057fb02(c); return true;
    case 0x57fb0c: fn_0057fb0c(c); return true;
    case 0x57fb1a: fn_0057fb1a(c); return true;
    case 0x57fb22: fn_0057fb22(c); return true;
    case 0x57fb32: fn_0057fb32(c); return true;
    case 0x57fb3a: fn_0057fb3a(c); return true;
    case 0x57fb49: fn_0057fb49(c); return true;
    case 0x57fb4c: fn_0057fb4c(c); return true;
    case 0x57fb5c: fn_0057fb5c(c); return true;
    case 0x57fb63: fn_0057fb63(c); return true;
    case 0x57fb67: fn_0057fb67(c); return true;
    case 0x57fb6e: fn_0057fb6e(c); return true;
    case 0x57fb75: fn_0057fb75(c); return true;
    case 0x57fb7b: fn_0057fb7b(c); return true;
    case 0x57fb82: fn_0057fb82(c); return true;
    case 0x57fb94: fn_0057fb94(c); return true;
    case 0x57fb98: fn_0057fb98(c); return true;
    case 0x57fbac: fn_0057fbac(c); return true;
    case 0x57fbd3: fn_0057fbd3(c); return true;
    case 0x57fbd5: fn_0057fbd5(c); return true;
    case 0x57fbda: fn_0057fbda(c); return true;
    case 0x57fbdd: fn_0057fbdd(c); return true;
    case 0x57fbf7: fn_0057fbf7(c); return true;
    case 0x57fc60: fn_0057fc60(c); return true;
    case 0x57fc77: fn_0057fc77(c); return true;
    case 0x57fc7f: fn_0057fc7f(c); return true;
    case 0x57fc8e: fn_0057fc8e(c); return true;
    case 0x57fc9c: fn_0057fc9c(c); return true;
    case 0x57fca5: fn_0057fca5(c); return true;
    case 0x57fcb0: fn_0057fcb0(c); return true;
    case 0x57fcf6: fn_0057fcf6(c); return true;
    case 0x57fd02: fn_0057fd02(c); return true;
    case 0x57fd0d: fn_0057fd0d(c); return true;
    case 0x57fd12: fn_0057fd12(c); return true;
    case 0x57fd19: fn_0057fd19(c); return true;
    case 0x57fd1d: fn_0057fd1d(c); return true;
    case 0x57fd20: fn_0057fd20(c); return true;
    case 0x57fd24: fn_0057fd24(c); return true;
    case 0x57fd33: fn_0057fd33(c); return true;
    case 0x57fd37: fn_0057fd37(c); return true;
    case 0x57fd3d: fn_0057fd3d(c); return true;
    case 0x57fd41: fn_0057fd41(c); return true;
    case 0x57fd48: fn_0057fd48(c); return true;
    case 0x57fd4f: fn_0057fd4f(c); return true;
    case 0x57fd54: fn_0057fd54(c); return true;
    case 0x57fd5f: fn_0057fd5f(c); return true;
    case 0x57fd63: fn_0057fd63(c); return true;
    case 0x57fd6d: fn_0057fd6d(c); return true;
    case 0x57fd77: fn_0057fd77(c); return true;
    case 0x57fd80: fn_0057fd80(c); return true;
    case 0x57fd86: fn_0057fd86(c); return true;
    case 0x57fda0: fn_0057fda0(c); return true;
    case 0x57fdb1: fn_0057fdb1(c); return true;
    case 0x57fdb9: fn_0057fdb9(c); return true;
    case 0x57fdc0: fn_0057fdc0(c); return true;
    case 0x57fdc7: fn_0057fdc7(c); return true;
    case 0x57fdde: fn_0057fdde(c); return true;
    case 0x57fde0: fn_0057fde0(c); return true;
    case 0x57fdf5: fn_0057fdf5(c); return true;
    case 0x57fe00: fn_0057fe00(c); return true;
    case 0x57fe0f: fn_0057fe0f(c); return true;
    case 0x57fe10: fn_0057fe10(c); return true;
    case 0x57fe1a: fn_0057fe1a(c); return true;
    case 0x57fe21: fn_0057fe21(c); return true;
    case 0x57fe28: fn_0057fe28(c); return true;
    case 0x57fe5b: fn_0057fe5b(c); return true;
    case 0x57fe63: fn_0057fe63(c); return true;
    case 0x57fe70: fn_0057fe70(c); return true;
    case 0x57fe80: fn_0057fe80(c); return true;
    case 0x57fe96: fn_0057fe96(c); return true;
    case 0x57fe9e: fn_0057fe9e(c); return true;
    case 0x57feaa: fn_0057feaa(c); return true;
    case 0x57febe: fn_0057febe(c); return true;
    case 0x57fec0: fn_0057fec0(c); return true;
    case 0x57feca: fn_0057feca(c); return true;
    case 0x57fed1: fn_0057fed1(c); return true;
    case 0x57fede: fn_0057fede(c); return true;
    case 0x57fee6: fn_0057fee6(c); return true;
    case 0x57feff: fn_0057feff(c); return true;
    case 0x57ff01: fn_0057ff01(c); return true;
    case 0x57ff0c: fn_0057ff0c(c); return true;
    case 0x57ff16: fn_0057ff16(c); return true;
    case 0x57ff20: fn_0057ff20(c); return true;
    case 0x57ff31: fn_0057ff31(c); return true;
    case 0x57ff3b: fn_0057ff3b(c); return true;
    case 0x57ff50: fn_0057ff50(c); return true;
    case 0x57ff79: fn_0057ff79(c); return true;
    case 0x57ff88: fn_0057ff88(c); return true;
    case 0x57ff95: fn_0057ff95(c); return true;
    case 0x57ff97: fn_0057ff97(c); return true;
    case 0x57ff99: fn_0057ff99(c); return true;
    case 0x57ffc0: fn_0057ffc0(c); return true;
    case 0x57ffe1: fn_0057ffe1(c); return true;
    case 0x57fff2: fn_0057fff2(c); return true;
    case 0x57ffff: fn_0057ffff(c); return true;
    default: return false;
    }
}
