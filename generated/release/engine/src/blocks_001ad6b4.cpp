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
__attribute__((noinline)) void fn_005ad6b4(X86 *RECOMP_CTX c) {
    {   /* 005ad6b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6b6 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6bb CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad6c0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad6bbu; recomp_jump(c, 0x5ad6c0u); return;
}
__attribute__((noinline)) void fn_005ad6c0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xf4u), (uint32_t)(0x0u));  /* 005ad6c0 MOV dword ptr [ESI + 0xf4],0x0 */
    {   /* 005ad6ca CALL 0x5aab10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad6cfu);
        recomp_call(c, 0x5aab10u);
    }
    c->eip = 0x5ad6cau; recomp_jump(c, 0x5ad6cfu); return;
}
__attribute__((noinline)) void fn_005ad6cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005ad6cf MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005ad6d2 PUSH 0xcb18967f */
        uint32_t v_ = 0xcb18967fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6d7 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6dc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad6e1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad6dcu; recomp_jump(c, 0x5ad6e1u); return;
}
__attribute__((noinline)) void fn_005ad6e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005ad6e1 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005ad6e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6e6 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6eb CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad6f0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad6ebu; recomp_jump(c, 0x5ad6f0u); return;
}
__attribute__((noinline)) void fn_005ad6f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005ad6f0 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005ad6f3 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6f8 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad6fd CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad702u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad6fdu; recomp_jump(c, 0x5ad702u); return;
}
__attribute__((noinline)) void fn_005ad702(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005ad702 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005ad705 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad70a PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad70f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad714u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad70fu; recomp_jump(c, 0x5ad714u); return;
}
__attribute__((noinline)) void fn_005ad714(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 005ad714 MOV EDX,dword ptr [ESI + 0x58] */
    c->r[7] = rd32((c->r[2] + 0x34u));  /* 005ad717 MOV EDI,dword ptr [EDX + 0x34] */
    {   /* 005ad71a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ad71cu; recomp_jump(c, 0x5ad7abu); return; }  /* 005ad71c JE 0x5ad7ab */
    c->eip = 0x5ad71cu; recomp_jump(c, 0x5ad722u); return;
}
__attribute__((noinline)) void fn_005ad722(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x8u));  /* 005ad722 MOV EBX,dword ptr [EDI + 0x8] */
    c->r[0] = (c->r[7] + 0x8u);  /* 005ad725 LEA EAX,dword ptr [EDI + 0x8] */
    c->r[7] = rd32(c->r[7]);  /* 005ad728 MOV EDI,dword ptr [EDI] */
    {   /* 005ad72a PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ad72f MOV ECX,EBX */
    {   /* 005ad731 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad736u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad731u; recomp_jump(c, 0x5ad736u); return;
}
__attribute__((noinline)) void fn_005ad736(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa29498u));  /* 005ad736 FLD float ptr [0xa29498] */
    {   /* 005ad73c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ad73e FNSTSW AX */
    {   /* 005ad740 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ad743u; recomp_jump(c, 0x5ad760u); return; }  /* 005ad743 JP 0x5ad760 */
    c->eip = 0x5ad743u; recomp_jump(c, 0x5ad745u); return;
}
__attribute__((noinline)) void fn_005ad745(X86 *RECOMP_CTX c) {
    {   /* 005ad745 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ad74a MOV ECX,EBX */
    {   /* 005ad74c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad751u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad74cu; recomp_jump(c, 0x5ad751u); return;
}
__attribute__((noinline)) void fn_005ad751(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005ad751 FLD float ptr [0x9f5b50] */
    {   /* 005ad757 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ad759 FNSTSW AX */
    {   /* 005ad75b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5ad75eu; recomp_jump(c, 0x5ad766u); return; }  /* 005ad75e JNP 0x5ad766 */
    c->eip = 0x5ad75eu; recomp_jump(c, 0x5ad760u); return;
}
__attribute__((noinline)) void fn_005ad760(X86 *RECOMP_CTX c) {
    {   /* 005ad760 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ad762u; recomp_jump(c, 0x5ad722u); return; }  /* 005ad762 JNE 0x5ad722 */
    c->eip = 0x5ad762u; recomp_jump(c, 0x5ad764u); return;
}
__attribute__((noinline)) void fn_005ad764(X86 *RECOMP_CTX c) {
    c->eip = 0x5ad764u; recomp_jump(c, 0x5ad7abu); return;  /* 005ad764 JMP 0x5ad7ab */
}
__attribute__((noinline)) void fn_005ad766(X86 *RECOMP_CTX c) {
    {   /* 005ad766 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ad76b MOV ECX,EBX */
    {   /* 005ad76d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad772u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad76du; recomp_jump(c, 0x5ad772u); return;
}
__attribute__((noinline)) void fn_005ad772(X86 *RECOMP_CTX c) {
    {   /* 005ad772 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ad776 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ad77b MOV ECX,EBX */
    {   /* 005ad77d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad782u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad77du; recomp_jump(c, 0x5ad782u); return;
}
__attribute__((noinline)) void fn_005ad782(X86 *RECOMP_CTX c) {
    {   /* 005ad782 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005ad786 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[6] + 0x58u));  /* 005ad78a MOV ESI,dword ptr [ESI + 0x58] */
    {   /* 005ad78d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad78e PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ad793 MOV ECX,ESI */
    {   /* 005ad795 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad79au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad795u; recomp_jump(c, 0x5ad79au); return;
}
__attribute__((noinline)) void fn_005ad79a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005ad79a MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005ad79e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad79f PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ad7a4 MOV ECX,ESI */
    {   /* 005ad7a6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad7abu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad7a6u; recomp_jump(c, 0x5ad7abu); return;
}
__attribute__((noinline)) void fn_005ad7ab(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 005ad7ab LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 005ad7af CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad7b4u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x5ad7afu; recomp_jump(c, 0x5ad7b4u); return;
}
__attribute__((noinline)) void fn_005ad7b4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 005ad7b4 LEA ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xffffffffu));  /* 005ad7b8 MOV dword ptr [ESP + 0x3c],0xffffffff */
    {   /* 005ad7c0 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad7c5u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x5ad7c0u; recomp_jump(c, 0x5ad7c5u); return;
}
__attribute__((noinline)) void fn_005ad7c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005ad7c5 MOV ECX,dword ptr [ESP + 0x34] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ad7c9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ad7d0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ad7d1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ad7d2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005ad7d3 MOV ESP,EBP */
    {   /* 005ad7d5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ad7d6 RET 0x8 */
}
__attribute__((noinline)) void fn_005ad7d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ad7d9 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ad7dc PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad7e1 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad7e6u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad7e1u; recomp_jump(c, 0x5ad7e6u); return;
}
__attribute__((noinline)) void fn_005ad7e6(X86 *RECOMP_CTX c) {
    {   /* 005ad7e6 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad7ebu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ad7e6u; recomp_jump(c, 0x5ad7ebu); return;
}
__attribute__((noinline)) void fn_005ad7eb(X86 *RECOMP_CTX c) {
    {   /* 005ad7eb CMP EDI,0x7 */
        uint32_t a_ = c->r[7], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 005ad7ee MOV EBX,EAX */
    if (!c->eflags_zf) { c->eip = 0x5ad7f0u; recomp_jump(c, 0x5ad7f5u); return; }  /* 005ad7f0 JNE 0x5ad7f5 */
    c->eip = 0x5ad7f0u; recomp_jump(c, 0x5ad7f2u); return;
}
__attribute__((noinline)) void fn_005ad7f2(X86 *RECOMP_CTX c) {
    {   /* 005ad7f2 DEC EBX */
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
    c->eip = 0x5ad7f3u; recomp_jump(c, 0x5ad7f6u); return;  /* 005ad7f3 JMP 0x5ad7f6 */
}
__attribute__((noinline)) void fn_005ad7f5(X86 *RECOMP_CTX c) {
    {   /* 005ad7f5 INC EBX */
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
    c->eip = 0x5ad7f5u; recomp_jump(c, 0x5ad7f6u); return;
}
__attribute__((noinline)) void fn_005ad7f6(X86 *RECOMP_CTX c) {
    {   /* 005ad7f6 CMP EBX,0x1 */
        uint32_t a_ = c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005ad7f9 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ad7fdu; recomp_jump(c, 0x5ad806u); return; }  /* 005ad7fd JGE 0x5ad806 */
    c->eip = 0x5ad7fdu; recomp_jump(c, 0x5ad7ffu); return;
}
__attribute__((noinline)) void fn_005ad7ff(X86 *RECOMP_CTX c) {
    c->r[3] = 0x5u;  /* 005ad7ff MOV EBX,0x5 */
    c->eip = 0x5ad804u; recomp_jump(c, 0x5ad810u); return;  /* 005ad804 JMP 0x5ad810 */
}
__attribute__((noinline)) void fn_005ad806(X86 *RECOMP_CTX c) {
    {   /* 005ad806 CMP EBX,0x5 */
        uint32_t a_ = c->r[3], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ad809u; recomp_jump(c, 0x5ad814u); return; }  /* 005ad809 JLE 0x5ad814 */
    c->eip = 0x5ad809u; recomp_jump(c, 0x5ad80bu); return;
}
__attribute__((noinline)) void fn_005ad80b(X86 *RECOMP_CTX c) {
    c->r[3] = 0x1u;  /* 005ad80b MOV EBX,0x1 */
    c->eip = 0x5ad80bu; recomp_jump(c, 0x5ad810u); return;
}
__attribute__((noinline)) void fn_005ad810(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005ad810 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x5ad810u; recomp_jump(c, 0x5ad814u); return;
}
__attribute__((noinline)) void fn_005ad814(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005ad814 FILD dword ptr [ESP + 0x10] */
    {   /* 005ad818 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ad819 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ad81c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ad81f PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad824 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad829u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ad824u; recomp_jump(c, 0x5ad829u); return;
}
__attribute__((noinline)) void fn_005ad829(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 005ad829 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 005ad82c MOV EDX,dword ptr [ESI] */
    {   /* 005ad82e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad82f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ad830 MOV ECX,ESI */
    {   /* 005ad832 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ad835u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ad832u; recomp_jump(c, 0x5ad835u); return;
}
__attribute__((noinline)) void fn_005ad835(X86 *RECOMP_CTX c) {
    {   /* 005ad835 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad837 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ad837u; recomp_jump(c, 0x5ad838u); return;
}
__attribute__((noinline)) void fn_005ad838(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ad838 MOV ECX,ESI */
    {   /* 005ad83a CALL 0x5ac8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad83fu);
        recomp_call(c, 0x5ac8f0u);
    }
    c->eip = 0x5ad83au; recomp_jump(c, 0x5ad83fu); return;
}
__attribute__((noinline)) void fn_005ad83f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005ad83f MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 005ad843 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ad844 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ad845 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ad84c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005ad84d MOV ESP,EBP */
    {   /* 005ad84f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ad850 RET 0x8 */
}
__attribute__((noinline)) void fn_005ad860(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005ad860 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005ad864 SUB ESP,0xc */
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
    {   /* 005ad867 CMP EAX,0xd */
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
    {   /* 005ad86a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ad86b MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5ad86du; recomp_jump(c, 0x5ad8b7u); return; }  /* 005ad86d JNE 0x5ad8b7 */
    c->eip = 0x5ad86du; recomp_jump(c, 0x5ad86fu); return;
}
__attribute__((noinline)) void fn_005ad86f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 005ad86f FLD float ptr [ESP + 0x18] */
    {   /* 005ad873 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ad879 FNSTSW AX */
    {   /* 005ad87b TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ad87eu; recomp_jump(c, 0x5adb26u); return; }  /* 005ad87e JNE 0x5adb26 */
    c->eip = 0x5ad87eu; recomp_jump(c, 0x5ad884u); return;
}
__attribute__((noinline)) void fn_005ad884(X86 *RECOMP_CTX c) {
    {   /* 005ad884 CALL 0x56c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad889u);
        recomp_call(c, 0x56c360u);
    }
    c->eip = 0x5ad884u; recomp_jump(c, 0x5ad889u); return;
}
__attribute__((noinline)) void fn_005ad889(X86 *RECOMP_CTX c) {
    {   /* 005ad889 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5ad88cu; recomp_jump(c, 0x5adb26u); return; }  /* 005ad88c JNE 0x5adb26 */
    c->eip = 0x5ad88cu; recomp_jump(c, 0x5ad892u); return;
}
__attribute__((noinline)) void fn_005ad892(X86 *RECOMP_CTX c) {
    {   /* 005ad892 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad894 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad899 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad89eu);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x5ad899u; recomp_jump(c, 0x5ad89eu); return;
}
__attribute__((noinline)) void fn_005ad89e(X86 *RECOMP_CTX c) {
    {   /* 005ad89e ADD ESP,0x8 */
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
    {   /* 005ad8a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ad8a3u; recomp_jump(c, 0x5adb26u); return; }  /* 005ad8a3 JNE 0x5adb26 */
    c->eip = 0x5ad8a3u; recomp_jump(c, 0x5ad8a9u); return;
}
__attribute__((noinline)) void fn_005ad8a9(X86 *RECOMP_CTX c) {
    {   /* 005ad8a9 CALL 0x598c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad8aeu);
        recomp_call(c, 0x598c60u);
    }
    c->eip = 0x5ad8a9u; recomp_jump(c, 0x5ad8aeu); return;
}
__attribute__((noinline)) void fn_005ad8ae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005ad8ae MOV AL,0x1 */
    {   /* 005ad8b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ad8b1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ad8b4 RET 0x8 */
}
__attribute__((noinline)) void fn_005ad8b7(X86 *RECOMP_CTX c) {
    {   /* 005ad8b7 CMP EAX,0xe */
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
    if (!c->eflags_zf) { c->eip = 0x5ad8bau; recomp_jump(c, 0x5ad904u); return; }  /* 005ad8ba JNE 0x5ad904 */
    c->eip = 0x5ad8bau; recomp_jump(c, 0x5ad8bcu); return;
}
__attribute__((noinline)) void fn_005ad8bc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 005ad8bc FLD float ptr [ESP + 0x18] */
    {   /* 005ad8c0 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ad8c6 FNSTSW AX */
    {   /* 005ad8c8 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ad8cbu; recomp_jump(c, 0x5adb26u); return; }  /* 005ad8cb JNE 0x5adb26 */
    c->eip = 0x5ad8cbu; recomp_jump(c, 0x5ad8d1u); return;
}
__attribute__((noinline)) void fn_005ad8d1(X86 *RECOMP_CTX c) {
    {   /* 005ad8d1 CALL 0x56c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad8d6u);
        recomp_call(c, 0x56c360u);
    }
    c->eip = 0x5ad8d1u; recomp_jump(c, 0x5ad8d6u); return;
}
__attribute__((noinline)) void fn_005ad8d6(X86 *RECOMP_CTX c) {
    {   /* 005ad8d6 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5ad8d9u; recomp_jump(c, 0x5adb26u); return; }  /* 005ad8d9 JNE 0x5adb26 */
    c->eip = 0x5ad8d9u; recomp_jump(c, 0x5ad8dfu); return;
}
__attribute__((noinline)) void fn_005ad8df(X86 *RECOMP_CTX c) {
    {   /* 005ad8df PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad8e1 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad8e6 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad8ebu);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x5ad8e6u; recomp_jump(c, 0x5ad8ebu); return;
}
__attribute__((noinline)) void fn_005ad8eb(X86 *RECOMP_CTX c) {
    {   /* 005ad8eb ADD ESP,0x8 */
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
    {   /* 005ad8ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ad8f0u; recomp_jump(c, 0x5adb26u); return; }  /* 005ad8f0 JNE 0x5adb26 */
    c->eip = 0x5ad8f0u; recomp_jump(c, 0x5ad8f6u); return;
}
__attribute__((noinline)) void fn_005ad8f6(X86 *RECOMP_CTX c) {
    {   /* 005ad8f6 CALL 0x598b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad8fbu);
        recomp_call(c, 0x598b80u);
    }
    c->eip = 0x5ad8f6u; recomp_jump(c, 0x5ad8fbu); return;
}
__attribute__((noinline)) void fn_005ad8fb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005ad8fb MOV AL,0x1 */
    {   /* 005ad8fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ad8fe ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ad901 RET 0x8 */
}
__attribute__((noinline)) void fn_005ad904(X86 *RECOMP_CTX c) {
    {   /* 005ad904 CMP EAX,0xb */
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
    if (!c->eflags_zf) { c->eip = 0x5ad907u; recomp_jump(c, 0x5adb26u); return; }  /* 005ad907 JNE 0x5adb26 */
    c->eip = 0x5ad907u; recomp_jump(c, 0x5ad90du); return;
}
__attribute__((noinline)) void fn_005ad90d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 005ad90d FLD float ptr [ESP + 0x18] */
    {   /* 005ad911 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ad917 FNSTSW AX */
    {   /* 005ad919 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ad91cu; recomp_jump(c, 0x5adb26u); return; }  /* 005ad91c JNE 0x5adb26 */
    c->eip = 0x5ad91cu; recomp_jump(c, 0x5ad922u); return;
}
__attribute__((noinline)) void fn_005ad922(X86 *RECOMP_CTX c) {
    {   /* 005ad922 CALL 0x56c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad927u);
        recomp_call(c, 0x56c360u);
    }
    c->eip = 0x5ad922u; recomp_jump(c, 0x5ad927u); return;
}
__attribute__((noinline)) void fn_005ad927(X86 *RECOMP_CTX c) {
    {   /* 005ad927 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5ad92au; recomp_jump(c, 0x5adb26u); return; }  /* 005ad92a JNE 0x5adb26 */
    c->eip = 0x5ad92au; recomp_jump(c, 0x5ad930u); return;
}
__attribute__((noinline)) void fn_005ad930(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ad930 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ad933 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad938 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad93du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad938u; recomp_jump(c, 0x5ad93du); return;
}
__attribute__((noinline)) void fn_005ad93d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005ad93d FLD float ptr [0x9f5b50] */
    {   /* 005ad943 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ad945 FNSTSW AX */
    {   /* 005ad947 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ad94au; recomp_jump(c, 0x5ada38u); return; }  /* 005ad94a JP 0x5ada38 */
    c->eip = 0x5ad94au; recomp_jump(c, 0x5ad950u); return;
}
__attribute__((noinline)) void fn_005ad950(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 005ad950 MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 005ad953 PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0xdcu), (uint8_t)(0x0u));  /* 005ad958 MOV byte ptr [ESI + 0xdc],0x0 */
    {   /* 005ad95f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad964u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad95fu; recomp_jump(c, 0x5ad964u); return;
}
__attribute__((noinline)) void fn_005ad964(X86 *RECOMP_CTX c) {
    {   /* 005ad964 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ad968 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005ad96b PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad970 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad975u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad970u; recomp_jump(c, 0x5ad975u); return;
}
__attribute__((noinline)) void fn_005ad975(X86 *RECOMP_CTX c) {
    {   /* 005ad975 FSUBR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 005ad979 MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 005ad97c PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad981 FSTP float ptr [ESI + 0xd4] */
        wrf32((c->r[6] + 0xd4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ad987 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad98cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad987u; recomp_jump(c, 0x5ad98cu); return;
}
__attribute__((noinline)) void fn_005ad98c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ad98c MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005ad98f FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ad993 PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad998 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad99du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ad998u; recomp_jump(c, 0x5ad99du); return;
}
__attribute__((noinline)) void fn_005ad99d(X86 *RECOMP_CTX c) {
    {   /* 005ad99d FSUBR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005ad9a1 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad9a6 FSTP float ptr [ESI + 0xd8] */
        wrf32((c->r[6] + 0xd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xad51d4u);  /* 005ad9ac MOV EAX,dword ptr [0xad51d4] */
    {   /* 005ad9b1 ADD EAX,0x62c */
        uint32_t a_ = c->r[0], b_ = 0x62cu;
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
    c->r[1] = rd32(c->r[0]);  /* 005ad9b6 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005ad9b8 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005ad9bb MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 005ad9be MOV dword ptr [ESP + 0x8],ECX */
    c->r[1] = (c->r[4] + 0x8u);  /* 005ad9c2 LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 005ad9c6 MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005ad9ca MOV dword ptr [ESP + 0x10],EAX */
    {   /* 005ad9ce CALL 0x538ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad9d3u);
        recomp_call(c, 0x538ec0u);
    }
    c->eip = 0x5ad9ceu; recomp_jump(c, 0x5ad9d3u); return;
}
__attribute__((noinline)) void fn_005ad9d3(X86 *RECOMP_CTX c) {
    {   /* 005ad9d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ad9d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5ad9d7u; recomp_jump(c, 0x5ada05u); return; }  /* 005ad9d7 JE 0x5ada05 */
    c->eip = 0x5ad9d7u; recomp_jump(c, 0x5ad9d9u); return;
}
__attribute__((noinline)) void fn_005ad9d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf130u);  /* 005ad9d9 MOV ECX,dword ptr [0xadf130] */
    c->r[2] = rd32(0xadf0c0u);  /* 005ad9df MOV EDX,dword ptr [0xadf0c0] */
    c->r[0] = rd32(0xadf0d8u);  /* 005ad9e5 MOV EAX,dword ptr [0xadf0d8] */
    {   /* 005ad9ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad9eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad9ec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad9ee PUSH 0x5aca20 */
        uint32_t v_ = 0x5aca20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad9f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ad9f4 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ad9f9u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5ad9f4u; recomp_jump(c, 0x5ad9f9u); return;
}
__attribute__((noinline)) void fn_005ad9f9(X86 *RECOMP_CTX c) {
    {   /* 005ad9f9 ADD ESP,0x18 */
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
    {   /* 005ad9fc XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ad9fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ad9ff ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ada02 RET 0x8 */
}
__attribute__((noinline)) void fn_005ada05(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade8b0u);  /* 005ada05 MOV ECX,dword ptr [0xade8b0] */
    c->r[2] = rd32(0xadf938u);  /* 005ada0b MOV EDX,dword ptr [0xadf938] */
    c->r[0] = rd32(0xadf7b8u);  /* 005ada11 MOV EAX,dword ptr [0xadf7b8] */
    {   /* 005ada16 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadf628u);  /* 005ada17 MOV ECX,dword ptr [0xadf628] */
    {   /* 005ada1d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada1e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada1f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada21 PUSH 0x5aca20 */
        uint32_t v_ = 0x5aca20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada27 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ada2cu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5ada27u; recomp_jump(c, 0x5ada2cu); return;
}
__attribute__((noinline)) void fn_005ada2c(X86 *RECOMP_CTX c) {
    {   /* 005ada2c ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ada2f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ada31 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ada32 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ada35 RET 0x8 */
}
__attribute__((noinline)) void fn_005ada38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ada38 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ada3b PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada40 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ada45u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ada40u; recomp_jump(c, 0x5ada45u); return;
}
__attribute__((noinline)) void fn_005ada45(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005ada45 FLD float ptr [0x9eb4e0] */
    {   /* 005ada4b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ada4d FNSTSW AX */
    {   /* 005ada4f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ada52u; recomp_jump(c, 0x5adb26u); return; }  /* 005ada52 JP 0x5adb26 */
    c->eip = 0x5ada52u; recomp_jump(c, 0x5ada58u); return;
}
__attribute__((noinline)) void fn_005ada58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 005ada58 MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 005ada5b PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0xdcu), (uint8_t)(0x1u));  /* 005ada60 MOV byte ptr [ESI + 0xdc],0x1 */
    {   /* 005ada67 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ada6cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ada67u; recomp_jump(c, 0x5ada6cu); return;
}
__attribute__((noinline)) void fn_005ada6c(X86 *RECOMP_CTX c) {
    {   /* 005ada6c FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 005ada70 MOV ECX,dword ptr [ESI + 0x60] */
    {   /* 005ada73 PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada78 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ada7du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ada78u; recomp_jump(c, 0x5ada7du); return;
}
__attribute__((noinline)) void fn_005ada7d(X86 *RECOMP_CTX c) {
    {   /* 005ada7d FSUBR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 005ada81 MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 005ada84 PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ada89 FSTP float ptr [ESI + 0xd4] */
        wrf32((c->r[6] + 0xd4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ada8f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ada94u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ada8fu; recomp_jump(c, 0x5ada94u); return;
}
__attribute__((noinline)) void fn_005ada94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 005ada94 MOV ECX,dword ptr [ESI + 0x60] */
    {   /* 005ada97 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ada9b PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adaa0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adaa5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5adaa0u; recomp_jump(c, 0x5adaa5u); return;
}
__attribute__((noinline)) void fn_005adaa5(X86 *RECOMP_CTX c) {
    {   /* 005adaa5 FSUBR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005adaa9 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8u);  /* 005adaae LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 005adab2 FSTP float ptr [ESI + 0xd8] */
        wrf32((c->r[6] + 0xd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 005adab8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005adabe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adabf CALL 0x597d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adac4u);
        recomp_call(c, 0x597d80u);
    }
    c->eip = 0x5adabfu; recomp_jump(c, 0x5adac4u); return;
}
__attribute__((noinline)) void fn_005adac4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005adac4 MOV ECX,EAX */
    {   /* 005adac6 CALL 0x538ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adacbu);
        recomp_call(c, 0x538ec0u);
    }
    c->eip = 0x5adac6u; recomp_jump(c, 0x5adacbu); return;
}
__attribute__((noinline)) void fn_005adacb(X86 *RECOMP_CTX c) {
    {   /* 005adacb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005adacd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5adacfu; recomp_jump(c, 0x5adafdu); return; }  /* 005adacf JE 0x5adafd */
    c->eip = 0x5adacfu; recomp_jump(c, 0x5adad1u); return;
}
__attribute__((noinline)) void fn_005adad1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf130u);  /* 005adad1 MOV EAX,dword ptr [0xadf130] */
    c->r[1] = rd32(0xadf0c0u);  /* 005adad6 MOV ECX,dword ptr [0xadf0c0] */
    c->r[2] = rd32(0xadf0d8u);  /* 005adadc MOV EDX,dword ptr [0xadf0d8] */
    {   /* 005adae2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adae3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adae4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adae6 PUSH 0x5aca20 */
        uint32_t v_ = 0x5aca20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adaeb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adaec CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adaf1u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5adaecu; recomp_jump(c, 0x5adaf1u); return;
}
__attribute__((noinline)) void fn_005adaf1(X86 *RECOMP_CTX c) {
    {   /* 005adaf1 ADD ESP,0x18 */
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
    {   /* 005adaf4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005adaf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005adaf7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adafa RET 0x8 */
}
__attribute__((noinline)) void fn_005adafd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b0u);  /* 005adafd MOV EAX,dword ptr [0xade8b0] */
    c->r[1] = rd32(0xadf938u);  /* 005adb02 MOV ECX,dword ptr [0xadf938] */
    c->r[2] = rd32(0xadf7b8u);  /* 005adb08 MOV EDX,dword ptr [0xadf7b8] */
    {   /* 005adb0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf628u);  /* 005adb0f MOV EAX,dword ptr [0xadf628] */
    {   /* 005adb14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adb15 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adb16 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adb18 PUSH 0x5aca20 */
        uint32_t v_ = 0x5aca20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adb1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adb1e CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adb23u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5adb1eu; recomp_jump(c, 0x5adb23u); return;
}
__attribute__((noinline)) void fn_005adb23(X86 *RECOMP_CTX c) {
    {   /* 005adb23 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5adb23u; recomp_jump(c, 0x5adb26u); return;
}
__attribute__((noinline)) void fn_005adb26(X86 *RECOMP_CTX c) {
    {   /* 005adb26 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005adb28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005adb29 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adb2c RET 0x8 */
}
__attribute__((noinline)) void fn_005adb30(X86 *RECOMP_CTX c) {
    {   /* 005adb30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005adb31 MOV ESI,ECX */
    {   /* 005adb33 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adb38u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5adb33u; recomp_jump(c, 0x5adb38u); return;
}
__attribute__((noinline)) void fn_005adb38(X86 *RECOMP_CTX c) {
    {   /* 005adb38 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005adb3a MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005adb3d MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005adb40 MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005adb43 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005adb46 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005adb49 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005adb4c MOV dword ptr [ESI + 0x40],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 005adb4f MOV dword ptr [ESI + 0x44],EAX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 005adb52 MOV dword ptr [ESI + 0x48],EAX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 005adb55 MOV dword ptr [ESI + 0x4c],EAX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 005adb58 MOV dword ptr [ESI + 0x50],EAX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 005adb5b MOV dword ptr [ESI + 0x54],EAX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 005adb5e MOV dword ptr [ESI + 0x58],EAX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 005adb61 MOV dword ptr [ESI + 0x5c],EAX */
    wr32(c->r[6], (uint32_t)(0xa2952cu));  /* 005adb64 MOV dword ptr [ESI],0xa2952c */
    wr8((c->r[6] + 0x60u), (uint8_t)(0x1u));  /* 005adb6a MOV byte ptr [ESI + 0x60],0x1 */
    c->r[0] = c->r[6];  /* 005adb6e MOV EAX,ESI */
    {   /* 005adb70 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005adb71 RET */
}
__attribute__((noinline)) void fn_005adb80(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3e9u;  /* 005adb80 MOV EAX,0x3e9 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005adb85 RET */
}
__attribute__((noinline)) void fn_005adb90(X86 *RECOMP_CTX c) {
    {   /* 005adb90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adb92 PUSH 0x982cb8 */
        uint32_t v_ = 0x982cb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005adb97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005adb9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005adb9e MOV dword ptr FS:[0x0],ESP */
    {   /* 005adba5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adba6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005adba7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 005adba9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa2952cu));  /* 005adbad MOV dword ptr [ESI],0xa2952c */
    {   /* 005adbb3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adbb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 005adbb7 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 005adbbf CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adbc4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5adbbfu; recomp_jump(c, 0x5adbc4u); return;
}
__attribute__((noinline)) void fn_005adbc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005adbc4 MOV ECX,dword ptr [ESI + 0x5c] */
    wr32((c->r[0] + 0xb4u), (uint32_t)(c->r[1]));  /* 005adbc7 MOV dword ptr [EAX + 0xb4],ECX */
    {   /* 005adbcd ADD ESP,0x8 */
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
    c->r[1] = c->r[6];  /* 005adbd0 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 005adbd2 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 005adbda CALL 0x578930 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adbdfu);
        recomp_call(c, 0x578930u);
    }
    c->eip = 0x5adbdau; recomp_jump(c, 0x5adbdfu); return;
}
__attribute__((noinline)) void fn_005adbdf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005adbdf MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005adbe3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005adbe4 MOV dword ptr FS:[0x0],ECX */
    {   /* 005adbeb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005adbee RET */
}
__attribute__((noinline)) void fn_005adbf0(X86 *RECOMP_CTX c) {
    {   /* 005adbf0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adbf1 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adbf6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adbfbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5adbf6u; recomp_jump(c, 0x5adbfbu); return;
}
__attribute__((noinline)) void fn_005adbfb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005adbfb MOV EDI,EAX */
    {   /* 005adbfd ADD ESP,0x4 */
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
    {   /* 005adc00 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adc02u; recomp_jump(c, 0x5adc9du); return; }  /* 005adc02 JE 0x5adc9d */
    c->eip = 0x5adc02u; recomp_jump(c, 0x5adc08u); return;
}
__attribute__((noinline)) void fn_005adc08(X86 *RECOMP_CTX c) {
    {   /* 005adc08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005adc09 MOV ECX,EDI */
    {   /* 005adc0b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc10u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5adc0bu; recomp_jump(c, 0x5adc10u); return;
}
__attribute__((noinline)) void fn_005adc10(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005adc10 MOV ESI,EAX */
    {   /* 005adc12 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adc14u; recomp_jump(c, 0x5adc9cu); return; }  /* 005adc14 JE 0x5adc9c */
    c->eip = 0x5adc14u; recomp_jump(c, 0x5adc1au); return;
}
__attribute__((noinline)) void fn_005adc1a(X86 *RECOMP_CTX c) {
    {   /* 005adc1a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc1c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xabf7eeu, (uint8_t)(0x1u));  /* 005adc1e MOV byte ptr [0xabf7ee],0x1 */
    {   /* 005adc25 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc2au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5adc25u; recomp_jump(c, 0x5adc2au); return;
}
__attribute__((noinline)) void fn_005adc2a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xb0u))) & 0xffu);  /* 005adc2a MOV CL,byte ptr [EAX + 0xb0] */
    {   /* 005adc30 ADD ESP,0x8 */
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
    {   /* 005adc33 CMP CL,0xff */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5adc36u; recomp_jump(c, 0x5adc4du); return; }  /* 005adc36 JNE 0x5adc4d */
    c->eip = 0x5adc36u; recomp_jump(c, 0x5adc38u); return;
}
__attribute__((noinline)) void fn_005adc38(X86 *RECOMP_CTX c) {
    {   /* 005adc38 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc3a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc3c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc41u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5adc3cu; recomp_jump(c, 0x5adc41u); return;
}
__attribute__((noinline)) void fn_005adc41(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x60u))) & 0xffu);  /* 005adc41 MOV CL,byte ptr [ESI + 0x60] */
    {   /* 005adc44 ADD ESP,0x8 */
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
    wr8((c->r[0] + 0xb0u), (uint8_t)((uint8_t)c->r[1]));  /* 005adc47 MOV byte ptr [EAX + 0xb0],CL */
    c->eip = 0x5adc47u; recomp_jump(c, 0x5adc4du); return;
}
__attribute__((noinline)) void fn_005adc4d(X86 *RECOMP_CTX c) {
    {   /* 005adc4d PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc52 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005adc57 MOV ECX,EDI */
    {   /* 005adc59 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc5eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5adc59u; recomp_jump(c, 0x5adc5eu); return;
}
__attribute__((noinline)) void fn_005adc5e(X86 *RECOMP_CTX c) {
    {   /* 005adc5e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc62 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc67u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5adc62u; recomp_jump(c, 0x5adc67u); return;
}
__attribute__((noinline)) void fn_005adc67(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 005adc67 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 005adc6a ADD ESP,0x8 */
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
    {   /* 005adc6d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adc6fu; recomp_jump(c, 0x5adc94u); return; }  /* 005adc6f JE 0x5adc94 */
    c->eip = 0x5adc6fu; recomp_jump(c, 0x5adc71u); return;
}
__attribute__((noinline)) void fn_005adc71(X86 *RECOMP_CTX c) {
    {   /* 005adc71 PUSH 0x40e */
        uint32_t v_ = 0x40eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc76 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adc78 CALL 0x57b150 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc7du);
        recomp_call(c, 0x57b150u);
    }
    c->eip = 0x5adc78u; recomp_jump(c, 0x5adc7du); return;
}
__attribute__((noinline)) void fn_005adc7d(X86 *RECOMP_CTX c) {
    {   /* 005adc7d ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005adc80 MOV ECX,EAX */
    {   /* 005adc82 CALL 0x57af10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adc87u);
        recomp_call(c, 0x57af10u);
    }
    c->eip = 0x5adc82u; recomp_jump(c, 0x5adc87u); return;
}
__attribute__((noinline)) void fn_005adc87(X86 *RECOMP_CTX c) {
    {   /* 005adc87 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5adc89u; recomp_jump(c, 0x5adc94u); return; }  /* 005adc89 JNE 0x5adc94 */
    c->eip = 0x5adc89u; recomp_jump(c, 0x5adc8bu); return;
}
__attribute__((noinline)) void fn_005adc8b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005adc8b MOV ECX,ESI */
    {   /* 005adc8d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005adc8e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5adc8fu; recomp_jump(c, 0x5779c0u); return;  /* 005adc8f JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_005adc94(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005adc94 MOV EDX,dword ptr [ESI] */
    {   /* 005adc96 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005adc98 MOV ECX,ESI */
    {   /* 005adc9a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5adc9cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5adc9au; recomp_jump(c, 0x5adc9cu); return;
}
__attribute__((noinline)) void fn_005adc9c(X86 *RECOMP_CTX c) {
    {   /* 005adc9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5adc9cu; recomp_jump(c, 0x5adc9du); return;
}
__attribute__((noinline)) void fn_005adc9d(X86 *RECOMP_CTX c) {
    {   /* 005adc9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005adc9e RET */
}
__attribute__((noinline)) void fn_005adca0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005adca0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005adca4 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5adca7u; recomp_jump(c, 0x5adcb3u); return; }  /* 005adca7 JNE 0x5adcb3 */
    c->eip = 0x5adca7u; recomp_jump(c, 0x5adca9u); return;
}
__attribute__((noinline)) void fn_005adca9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005adca9 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005adcad MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adcb0 RET 0x8 */
}
__attribute__((noinline)) void fn_005adcb3(X86 *RECOMP_CTX c) {
    {   /* 005adcb3 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5adcb6u; recomp_jump(c, 0x5adcc2u); return; }  /* 005adcb6 JNE 0x5adcc2 */
    c->eip = 0x5adcb6u; recomp_jump(c, 0x5adcb8u); return;
}
__attribute__((noinline)) void fn_005adcb8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005adcb8 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005adcbc MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adcbf RET 0x8 */
}
__attribute__((noinline)) void fn_005adcc2(X86 *RECOMP_CTX c) {
    {   /* 005adcc2 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5adcc5u; recomp_jump(c, 0x5adcd1u); return; }  /* 005adcc5 JNE 0x5adcd1 */
    c->eip = 0x5adcc5u; recomp_jump(c, 0x5adcc7u); return;
}
__attribute__((noinline)) void fn_005adcc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005adcc7 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005adccb MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adcce RET 0x8 */
}
__attribute__((noinline)) void fn_005adcd1(X86 *RECOMP_CTX c) {
    {   /* 005adcd1 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5adcd4u; recomp_jump(c, 0x5adce0u); return; }  /* 005adcd4 JNE 0x5adce0 */
    c->eip = 0x5adcd4u; recomp_jump(c, 0x5adcd6u); return;
}
__attribute__((noinline)) void fn_005adcd6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005adcd6 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005adcda MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adcdd RET 0x8 */
}
__attribute__((noinline)) void fn_005adce0(X86 *RECOMP_CTX c) {
    {   /* 005adce0 CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x5adce3u; recomp_jump(c, 0x5adcefu); return; }  /* 005adce3 JNE 0x5adcef */
    c->eip = 0x5adce3u; recomp_jump(c, 0x5adce5u); return;
}
__attribute__((noinline)) void fn_005adce5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005adce5 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 005adce9 MOV dword ptr [ECX + 0x38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adcec RET 0x8 */
}
__attribute__((noinline)) void fn_005adcef(X86 *RECOMP_CTX c) {
    {   /* 005adcef CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5adcf2u; recomp_jump(c, 0x5adcfeu); return; }  /* 005adcf2 JNE 0x5adcfe */
    c->eip = 0x5adcf2u; recomp_jump(c, 0x5adcf4u); return;
}
__attribute__((noinline)) void fn_005adcf4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005adcf4 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[2]));  /* 005adcf8 MOV dword ptr [ECX + 0x3c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adcfb RET 0x8 */
}
__attribute__((noinline)) void fn_005adcfe(X86 *RECOMP_CTX c) {
    {   /* 005adcfe CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5add01u; recomp_jump(c, 0x5add0du); return; }  /* 005add01 JNE 0x5add0d */
    c->eip = 0x5add01u; recomp_jump(c, 0x5add03u); return;
}
__attribute__((noinline)) void fn_005add03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005add03 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[0]));  /* 005add07 MOV dword ptr [ECX + 0x40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add0a RET 0x8 */
}
__attribute__((noinline)) void fn_005add0d(X86 *RECOMP_CTX c) {
    {   /* 005add0d CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x5add10u; recomp_jump(c, 0x5add1cu); return; }  /* 005add10 JNE 0x5add1c */
    c->eip = 0x5add10u; recomp_jump(c, 0x5add12u); return;
}
__attribute__((noinline)) void fn_005add12(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005add12 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[2]));  /* 005add16 MOV dword ptr [ECX + 0x44],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add19 RET 0x8 */
}
__attribute__((noinline)) void fn_005add1c(X86 *RECOMP_CTX c) {
    {   /* 005add1c CMP EAX,0x9 */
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
    if (!c->eflags_zf) { c->eip = 0x5add1fu; recomp_jump(c, 0x5add2bu); return; }  /* 005add1f JNE 0x5add2b */
    c->eip = 0x5add1fu; recomp_jump(c, 0x5add21u); return;
}
__attribute__((noinline)) void fn_005add21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005add21 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x48u), (uint32_t)(c->r[0]));  /* 005add25 MOV dword ptr [ECX + 0x48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add28 RET 0x8 */
}
__attribute__((noinline)) void fn_005add2b(X86 *RECOMP_CTX c) {
    {   /* 005add2b CMP EAX,0xa */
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
    if (!c->eflags_zf) { c->eip = 0x5add2eu; recomp_jump(c, 0x5add3au); return; }  /* 005add2e JNE 0x5add3a */
    c->eip = 0x5add2eu; recomp_jump(c, 0x5add30u); return;
}
__attribute__((noinline)) void fn_005add30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005add30 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4cu), (uint32_t)(c->r[2]));  /* 005add34 MOV dword ptr [ECX + 0x4c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add37 RET 0x8 */
}
__attribute__((noinline)) void fn_005add3a(X86 *RECOMP_CTX c) {
    {   /* 005add3a CMP EAX,0xb */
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
    if (!c->eflags_zf) { c->eip = 0x5add3du; recomp_jump(c, 0x5add49u); return; }  /* 005add3d JNE 0x5add49 */
    c->eip = 0x5add3du; recomp_jump(c, 0x5add3fu); return;
}
__attribute__((noinline)) void fn_005add3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005add3f MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[0]));  /* 005add43 MOV dword ptr [ECX + 0x50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add46 RET 0x8 */
}
__attribute__((noinline)) void fn_005add49(X86 *RECOMP_CTX c) {
    {   /* 005add49 CMP EAX,0xc */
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
    if (!c->eflags_zf) { c->eip = 0x5add4cu; recomp_jump(c, 0x5add58u); return; }  /* 005add4c JNE 0x5add58 */
    c->eip = 0x5add4cu; recomp_jump(c, 0x5add4eu); return;
}
__attribute__((noinline)) void fn_005add4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005add4e MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x54u), (uint32_t)(c->r[2]));  /* 005add52 MOV dword ptr [ECX + 0x54],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add55 RET 0x8 */
}
__attribute__((noinline)) void fn_005add58(X86 *RECOMP_CTX c) {
    {   /* 005add58 CMP EAX,0xd */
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
    if (!c->eflags_zf) { c->eip = 0x5add5bu; recomp_jump(c, 0x5add64u); return; }  /* 005add5b JNE 0x5add64 */
    c->eip = 0x5add5bu; recomp_jump(c, 0x5add5du); return;
}
__attribute__((noinline)) void fn_005add5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005add5d MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x58u), (uint32_t)(c->r[0]));  /* 005add61 MOV dword ptr [ECX + 0x58],EAX */
    c->eip = 0x5add61u; recomp_jump(c, 0x5add64u); return;
}
__attribute__((noinline)) void fn_005add64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005add64 RET 0x8 */
}
__attribute__((noinline)) void fn_005add70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005add70 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005add74 DEC EAX */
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
    {   /* 005add75 CMP EAX,0xc */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5add78u; recomp_jump(c, 0x5addcfu); return; }  /* 005add78 JA 0x5addcf */
    c->eip = 0x5add78u; recomp_jump(c, 0x5add7au); return;
}
__attribute__((noinline)) void fn_005add7a(X86 *RECOMP_CTX c) {
    {   /* 005add7a JMP dword ptr [EAX*0x4 + 0x5addd4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5addd4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005add81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 005add81 MOV EAX,dword ptr [ECX + 0x28] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005add84 RET 0x4 */
}
__attribute__((noinline)) void fn_005add87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x2cu));  /* 005add87 MOV EAX,dword ptr [ECX + 0x2c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005add8a RET 0x4 */
}
__attribute__((noinline)) void fn_005add8d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 005add8d MOV EAX,dword ptr [ECX + 0x30] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005add90 RET 0x4 */
}
__attribute__((noinline)) void fn_005add93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 005add93 MOV EAX,dword ptr [ECX + 0x34] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005add96 RET 0x4 */
}
__attribute__((noinline)) void fn_005add99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 005add99 MOV EAX,dword ptr [ECX + 0x38] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005add9c RET 0x4 */
}
__attribute__((noinline)) void fn_005add9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 005add9f MOV EAX,dword ptr [ECX + 0x3c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005adda2 RET 0x4 */
}
__attribute__((noinline)) void fn_005adda5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 005adda5 MOV EAX,dword ptr [ECX + 0x40] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005adda8 RET 0x4 */
}
__attribute__((noinline)) void fn_005addab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 005addab MOV EAX,dword ptr [ECX + 0x44] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addae RET 0x4 */
}
__attribute__((noinline)) void fn_005addb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 005addb1 MOV EAX,dword ptr [ECX + 0x48] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addb4 RET 0x4 */
}
__attribute__((noinline)) void fn_005addb7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4cu));  /* 005addb7 MOV EAX,dword ptr [ECX + 0x4c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addba RET 0x4 */
}
__attribute__((noinline)) void fn_005addbd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x50u));  /* 005addbd MOV EAX,dword ptr [ECX + 0x50] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addc0 RET 0x4 */
}
__attribute__((noinline)) void fn_005addc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x54u));  /* 005addc3 MOV EAX,dword ptr [ECX + 0x54] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addc6 RET 0x4 */
}
__attribute__((noinline)) void fn_005addc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 005addc9 MOV EAX,dword ptr [ECX + 0x58] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addcc RET 0x4 */
}
__attribute__((noinline)) void fn_005addcf(X86 *RECOMP_CTX c) {
    {   /* 005addcf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005addd1 RET 0x4 */
}
__attribute__((noinline)) void fn_005ade10(X86 *RECOMP_CTX c) {
    {   /* 005ade10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ade11 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005ade13 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005ade16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ade18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5ade19u; recomp_jump(c, 0x5adf0cu); return; }  /* 005ade19 JE 0x5adf0c */
    c->eip = 0x5ade19u; recomp_jump(c, 0x5ade1fu); return;
}
__attribute__((noinline)) void fn_005ade1f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 005ade1f MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 005ade23 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ade25u; recomp_jump(c, 0x5adf0cu); return; }  /* 005ade25 JE 0x5adf0c */
    c->eip = 0x5ade25u; recomp_jump(c, 0x5ade2bu); return;
}
__attribute__((noinline)) void fn_005ade2b(X86 *RECOMP_CTX c) {
    {   /* 005ade2b PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ade30 MOV ECX,EDI */
    {   /* 005ade32 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade37u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ade32u; recomp_jump(c, 0x5ade37u); return;
}
__attribute__((noinline)) void fn_005ade37(X86 *RECOMP_CTX c) {
    {   /* 005ade37 FCOMP float ptr [0x9f83c4] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f83c4u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ade3d FNSTSW AX */
    {   /* 005ade3f TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ade42u; recomp_jump(c, 0x5adf0cu); return; }  /* 005ade42 JNE 0x5adf0c */
    c->eip = 0x5ade42u; recomp_jump(c, 0x5ade48u); return;
}
__attribute__((noinline)) void fn_005ade48(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ade48 MOV ECX,EDI */
    {   /* 005ade4a CALL 0x57c850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade4fu);
        recomp_call(c, 0x57c850u);
    }
    c->eip = 0x5ade4au; recomp_jump(c, 0x5ade4fu); return;
}
__attribute__((noinline)) void fn_005ade4f(X86 *RECOMP_CTX c) {
    {   /* 005ade4f FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ade53 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ade58 MOV ECX,EDI */
    {   /* 005ade5a CALL 0x57c190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade5fu);
        recomp_call(c, 0x57c190u);
    }
    c->eip = 0x5ade5au; recomp_jump(c, 0x5ade5fu); return;
}
__attribute__((noinline)) void fn_005ade5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ade5f MOV ECX,EAX */
    {   /* 005ade61 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade66u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ade61u; recomp_jump(c, 0x5ade66u); return;
}
__attribute__((noinline)) void fn_005ade66(X86 *RECOMP_CTX c) {
    {   /* 005ade66 FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005ade6a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005ade6b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005ade6e FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005ade74 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ade77 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ade7c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade81u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ade7cu; recomp_jump(c, 0x5ade81u); return;
}
__attribute__((noinline)) void fn_005ade81(X86 *RECOMP_CTX c) {
    {   /* 005ade81 PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ade86 MOV ECX,EDI */
    {   /* 005ade88 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade8du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ade88u; recomp_jump(c, 0x5ade8du); return;
}
__attribute__((noinline)) void fn_005ade8d(X86 *RECOMP_CTX c) {
    {   /* 005ade8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005ade8e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005ade91 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ade94 PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ade99 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ade9eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ade99u; recomp_jump(c, 0x5ade9eu); return;
}
__attribute__((noinline)) void fn_005ade9e(X86 *RECOMP_CTX c) {
    {   /* 005ade9e PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005adea3 MOV ECX,EDI */
    {   /* 005adea5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adeaau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5adea5u; recomp_jump(c, 0x5adeaau); return;
}
__attribute__((noinline)) void fn_005adeaa(X86 *RECOMP_CTX c) {
    {   /* 005adeaa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005adeab MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005adeae FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005adeb1 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adeb6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adebbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5adeb6u; recomp_jump(c, 0x5adebbu); return;
}
__attribute__((noinline)) void fn_005adebb(X86 *RECOMP_CTX c) {
    {   /* 005adebb PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005adec0 MOV ECX,EDI */
    {   /* 005adec2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adec7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5adec2u; recomp_jump(c, 0x5adec7u); return;
}
__attribute__((noinline)) void fn_005adec7(X86 *RECOMP_CTX c) {
    {   /* 005adec7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005adec8 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005adecb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005adece PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aded3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aded8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aded3u; recomp_jump(c, 0x5aded8u); return;
}
__attribute__((noinline)) void fn_005aded8(X86 *RECOMP_CTX c) {
    {   /* 005aded8 PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005adedd MOV ECX,EDI */
    {   /* 005adedf CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adee4u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5adedfu; recomp_jump(c, 0x5adee4u); return;
}
__attribute__((noinline)) void fn_005adee4(X86 *RECOMP_CTX c) {
    {   /* 005adee4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005adee5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005adee8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005adeeb PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adef0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adef5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5adef0u; recomp_jump(c, 0x5adef5u); return;
}
__attribute__((noinline)) void fn_005adef5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005adef5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005adef8 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adefd PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adf02 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adf07u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5adf02u; recomp_jump(c, 0x5adf07u); return;
}
__attribute__((noinline)) void fn_005adf07(X86 *RECOMP_CTX c) {
    {   /* 005adf07 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005adf08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adf09 RET 0x8 */
}
__attribute__((noinline)) void fn_005adf0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005adf0c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005adf0f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adf11u; recomp_jump(c, 0x5adf07u); return; }  /* 005adf11 JE 0x5adf07 */
    c->eip = 0x5adf11u; recomp_jump(c, 0x5adf13u); return;
}
__attribute__((noinline)) void fn_005adf13(X86 *RECOMP_CTX c) {
    {   /* 005adf13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005adf14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 005adf15 MOV dword ptr [ESP + 0x8],0x3f800000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa1u));  /* 005adf1d MOV dword ptr [ESP + 0x4],0xfa1 */
    c->eip = 0x5adf25u; recomp_jump(c, 0x5800a0u); return;  /* 005adf25 JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_005adf30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x30u));  /* 005adf30 MOV ECX,dword ptr [ECX + 0x30] */
    {   /* 005adf33 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adf35u; recomp_jump(c, 0x5adf4cu); return; }  /* 005adf35 JE 0x5adf4c */
    c->eip = 0x5adf35u; recomp_jump(c, 0x5adf37u); return;
}
__attribute__((noinline)) void fn_005adf37(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 005adf37 MOV dword ptr [ESP + 0x8],0x3f800000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa1u));  /* 005adf3f MOV dword ptr [ESP + 0x4],0xfa1 */
    c->eip = 0x5adf47u; recomp_jump(c, 0x5800a0u); return;  /* 005adf47 JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_005adf4c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005adf4c RET 0x8 */
}
__attribute__((noinline)) void fn_005adf50(X86 *RECOMP_CTX c) {
    {   /* 005adf50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005adf51 MOV ESI,ECX */
    {   /* 005adf53 CALL 0x5adb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adf58u);
        recomp_call(c, 0x5adb90u);
    }
    c->eip = 0x5adf53u; recomp_jump(c, 0x5adf58u); return;
}
__attribute__((noinline)) void fn_005adf58(X86 *RECOMP_CTX c) {
    {   /* 005adf58 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adf5du; recomp_jump(c, 0x5adf68u); return; }  /* 005adf5d JE 0x5adf68 */
    c->eip = 0x5adf5du; recomp_jump(c, 0x5adf5fu); return;
}
__attribute__((noinline)) void fn_005adf5f(X86 *RECOMP_CTX c) {
    {   /* 005adf5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adf60 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adf65u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5adf60u; recomp_jump(c, 0x5adf65u); return;
}
__attribute__((noinline)) void fn_005adf65(X86 *RECOMP_CTX c) {
    {   /* 005adf65 ADD ESP,0x4 */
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
    c->eip = 0x5adf65u; recomp_jump(c, 0x5adf68u); return;
}
__attribute__((noinline)) void fn_005adf68(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005adf68 MOV EAX,ESI */
    {   /* 005adf6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005adf6b RET 0x4 */
}
__attribute__((noinline)) void fn_005adf70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005adf70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005adf76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adf78 PUSH 0x982cd8 */
        uint32_t v_ = 0x982cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adf7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005adf7e MOV dword ptr FS:[0x0],ESP */
    {   /* 005adf85 SUB ESP,0x18 */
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
    {   /* 005adf88 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adf8d CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adf92u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5adf8du; recomp_jump(c, 0x5adf92u); return;
}
__attribute__((noinline)) void fn_005adf92(X86 *RECOMP_CTX c) {
    {   /* 005adf92 ADD ESP,0x4 */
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
    {   /* 005adf95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5adf97u; recomp_jump(c, 0x5adfa1u); return; }  /* 005adf97 JE 0x5adfa1 */
    c->eip = 0x5adf97u; recomp_jump(c, 0x5adf99u); return;
}
__attribute__((noinline)) void fn_005adf99(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005adf99 MOV EDX,dword ptr [EAX] */
    {   /* 005adf9b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005adf9d MOV ECX,EAX */
    {   /* 005adf9f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5adfa1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5adf9fu; recomp_jump(c, 0x5adfa1u); return;
}
__attribute__((noinline)) void fn_005adfa1(X86 *RECOMP_CTX c) {
    {   /* 005adfa1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfa2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfa3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfa4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfa6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfa8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adfadu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5adfa8u; recomp_jump(c, 0x5adfadu); return;
}
__attribute__((noinline)) void fn_005adfad(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005adfad MOV EDI,EAX */
    {   /* 005adfaf ADD ESP,0x8 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 005adfb2 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 005adfb6 CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adfbbu);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5adfb6u; recomp_jump(c, 0x5adfbbu); return;
}
__attribute__((noinline)) void fn_005adfbb(X86 *RECOMP_CTX c) {
    {   /* 005adfbb FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005adfbf CALL 0x583580 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adfc4u);
        recomp_call(c, 0x583580u);
    }
    c->eip = 0x5adfbfu; recomp_jump(c, 0x5adfc4u); return;
}
__attribute__((noinline)) void fn_005adfc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 005adfc4 MOV ECX,dword ptr [EDI + 0x68] */
    {   /* 005adfc7 PUSH 0xa26004 */
        uint32_t v_ = 0xa26004u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfcc CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adfd1u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5adfccu; recomp_jump(c, 0x5adfd1u); return;
}
__attribute__((noinline)) void fn_005adfd1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005adfd1 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 005adfd3 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 005adfd5 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 005adfd9 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5adfdeu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5adfd9u; recomp_jump(c, 0x5adfdeu); return;
}
__attribute__((noinline)) void fn_005adfde(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005adfde MOV EBX,EAX */
    {   /* 005adfe0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005adfe2 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x5adfe6u; recomp_jump(c, 0x5ae29eu); return; }  /* 005adfe6 JE 0x5ae29e */
    c->eip = 0x5adfe6u; recomp_jump(c, 0x5adfecu); return;
}
__attribute__((noinline)) void fn_005adfec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005adfec MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005adfee MOV ECX,EBX */
    {   /* 005adff0 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5adff3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5adff0u; recomp_jump(c, 0x5adff3u); return;
}
__attribute__((noinline)) void fn_005adff3(X86 *RECOMP_CTX c) {
    {   /* 005adff3 CMP EAX,0x3e9 */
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
    if (!c->eflags_zf) { c->eip = 0x5adff8u; recomp_jump(c, 0x5ae28fu); return; }  /* 005adff8 JNE 0x5ae28f */
    c->eip = 0x5adff8u; recomp_jump(c, 0x5adffeu); return;
}
__attribute__((noinline)) void fn_005adffe(X86 *RECOMP_CTX c) {
    {   /* 005adffe PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005adfff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae001 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae006 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae00b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae00d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae00e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae013u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ae00eu; recomp_jump(c, 0x5ae013u); return;
}
__attribute__((noinline)) void fn_005ae013(X86 *RECOMP_CTX c) {
    {   /* 005ae013 ADD ESP,0x14 */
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
    {   /* 005ae016 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ae017 MOV ECX,EBX */
    {   /* 005ae019 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae01eu);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5ae019u; recomp_jump(c, 0x5ae01eu); return;
}
__attribute__((noinline)) void fn_005ae01e(X86 *RECOMP_CTX c) {
    {   /* 005ae01e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae020 PUSH 0xabe80c */
        uint32_t v_ = 0xabe80cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae025 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae02a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae02c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae02d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae032u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ae02du; recomp_jump(c, 0x5ae032u); return;
}
__attribute__((noinline)) void fn_005ae032(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ae032 MOV EBP,EAX */
    c->r[0] = rd32((c->r[5] + 0x2cu));  /* 005ae034 MOV EAX,dword ptr [EBP + 0x2c] */
    {   /* 005ae037 ADD ESP,0x14 */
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
    {   /* 005ae03a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae03cu; recomp_jump(c, 0x5ae04cu); return; }  /* 005ae03c JE 0x5ae04c */
    c->eip = 0x5ae03cu; recomp_jump(c, 0x5ae03eu); return;
}
__attribute__((noinline)) void fn_005ae03e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 005ae03e MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 005ae041 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae043u; recomp_jump(c, 0x5ae04cu); return; }  /* 005ae043 JE 0x5ae04c */
    c->eip = 0x5ae043u; recomp_jump(c, 0x5ae045u); return;
}
__attribute__((noinline)) void fn_005ae045(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 005ae045 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 005ae048 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ae04au; recomp_jump(c, 0x5ae06eu); return; }  /* 005ae04a JNE 0x5ae06e */
    c->eip = 0x5ae04au; recomp_jump(c, 0x5ae04cu); return;
}
__attribute__((noinline)) void fn_005ae04c(X86 *RECOMP_CTX c) {
    {   /* 005ae04c PUSH 0xa29588 */
        uint32_t v_ = 0xa29588u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae051 CALL 0x4046c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae056u);
        recomp_call(c, 0x4046c0u);
    }
    c->eip = 0x5ae051u; recomp_jump(c, 0x5ae056u); return;
}
__attribute__((noinline)) void fn_005ae056(X86 *RECOMP_CTX c) {
    {   /* 005ae056 ADD ESP,0x4 */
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
    {   /* 005ae059 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ae05a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae05b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ae05c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae05e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005ae05f MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ae063 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ae06a ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae06d RET */
}
__attribute__((noinline)) void fn_005ae06e(X86 *RECOMP_CTX c) {
    {   /* 005ae06e PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae073 MOV ECX,ESI */
    {   /* 005ae075 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae07au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ae075u; recomp_jump(c, 0x5ae07au); return;
}
__attribute__((noinline)) void fn_005ae07a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005ae07a FLD float ptr [0xa25b74] */
    {   /* 005ae080 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ae082 FNSTSW AX */
    {   /* 005ae084 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5ae087u; recomp_jump(c, 0x5ae0a4u); return; }  /* 005ae087 JNP 0x5ae0a4 */
    c->eip = 0x5ae087u; recomp_jump(c, 0x5ae089u); return;
}
__attribute__((noinline)) void fn_005ae089(X86 *RECOMP_CTX c) {
    {   /* 005ae089 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae08e MOV ECX,ESI */
    {   /* 005ae090 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae095u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ae090u; recomp_jump(c, 0x5ae095u); return;
}
__attribute__((noinline)) void fn_005ae095(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005ae095 FLD float ptr [0xa25b78] */
    {   /* 005ae09b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ae09d FNSTSW AX */
    {   /* 005ae09f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ae0a2u; recomp_jump(c, 0x5ae0b5u); return; }  /* 005ae0a2 JP 0x5ae0b5 */
    c->eip = 0x5ae0a2u; recomp_jump(c, 0x5ae0a4u); return;
}
__attribute__((noinline)) void fn_005ae0a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ae0a4 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005ae0a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0a9 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae0ae MOV ECX,ESI */
    {   /* 005ae0b0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae0b5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae0b0u; recomp_jump(c, 0x5ae0b5u); return;
}
__attribute__((noinline)) void fn_005ae0b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 005ae0b5 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 005ae0b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 005ae0bb MOV EDX,dword ptr [ESP + 0x3c] */
    wr8((c->r[7] + 0xb0u), (uint8_t)(0xffu));  /* 005ae0bf MOV byte ptr [EDI + 0xb0],0xff */
    wr32((c->r[5] + 0x5cu), (uint32_t)(c->r[2]));  /* 005ae0c6 MOV dword ptr [EBP + 0x5c],EDX */
    if (c->eflags_zf) { c->eip = 0x5ae0c9u; recomp_jump(c, 0x5ae0f2u); return; }  /* 005ae0c9 JE 0x5ae0f2 */
    c->eip = 0x5ae0c9u; recomp_jump(c, 0x5ae0cbu); return;
}
__attribute__((noinline)) void fn_005ae0cb(X86 *RECOMP_CTX c) {
    {   /* 005ae0cb CMP byte ptr [EAX],0x0 */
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
    c->r[1] = rd32((c->r[5] + 0x34u));  /* 005ae0ce MOV ECX,dword ptr [EBP + 0x34] */
    if (c->eflags_zf) { c->eip = 0x5ae0d1u; recomp_jump(c, 0x5ae0e0u); return; }  /* 005ae0d1 JE 0x5ae0e0 */
    c->eip = 0x5ae0d1u; recomp_jump(c, 0x5ae0d3u); return;
}
__attribute__((noinline)) void fn_005ae0d3(X86 *RECOMP_CTX c) {
    {   /* 005ae0d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0d4 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0d9 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae0deu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ae0d9u; recomp_jump(c, 0x5ae0deu); return;
}
__attribute__((noinline)) void fn_005ae0de(X86 *RECOMP_CTX c) {
    c->eip = 0x5ae0deu; recomp_jump(c, 0x5ae104u); return;  /* 005ae0de JMP 0x5ae104 */
}
__attribute__((noinline)) void fn_005ae0e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005ae0e0 MOV EAX,dword ptr [0xade800] */
    {   /* 005ae0e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0e6 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0eb CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae0f0u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ae0ebu; recomp_jump(c, 0x5ae0f0u); return;
}
__attribute__((noinline)) void fn_005ae0f0(X86 *RECOMP_CTX c) {
    c->eip = 0x5ae0f0u; recomp_jump(c, 0x5ae104u); return;  /* 005ae0f0 JMP 0x5ae104 */
}
__attribute__((noinline)) void fn_005ae0f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x34u));  /* 005ae0f2 MOV ECX,dword ptr [EBP + 0x34] */
    {   /* 005ae0f5 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0fa PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae0ff CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae104u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae0ffu; recomp_jump(c, 0x5ae104u); return;
}
__attribute__((noinline)) void fn_005ae104(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x48u));  /* 005ae104 MOV EDI,dword ptr [ESP + 0x48] */
    {   /* 005ae108 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae10au; recomp_jump(c, 0x5ae1dfu); return; }  /* 005ae10a JE 0x5ae1df */
    c->eip = 0x5ae10au; recomp_jump(c, 0x5ae110u); return;
}
__attribute__((noinline)) void fn_005ae110(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 005ae110 MOV ECX,dword ptr [EDI] */
    {   /* 005ae112 ADD ECX,0x4 */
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
    c->r[0] = c->r[1];  /* 005ae115 MOV EAX,ECX */
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 005ae117 MOV dword ptr [EDI],ECX */
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 005ae119 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 005ae11c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 005ae11d LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 005ae121 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae126u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5ae121u; recomp_jump(c, 0x5ae126u); return;
}
__attribute__((noinline)) void fn_005ae126(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 005ae126 MOV dword ptr [ESP + 0x30],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 005ae12e MOV dword ptr [ESP + 0x10],0x4 */
    c->eip = 0x5ae136u; recomp_jump(c, 0x5ae140u); return;  /* 005ae136 JMP 0x5ae140 */
}
__attribute__((noinline)) void fn_005ae140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005ae140 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 005ae144 CMP AX,0xffff */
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
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 005ae148 MOV EBX,dword ptr [ESP + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x5ae14cu; recomp_jump(c, 0x5ae15eu); return; }  /* 005ae14c JNE 0x5ae15e */
    c->eip = 0x5ae14cu; recomp_jump(c, 0x5ae14eu); return;
}
__attribute__((noinline)) void fn_005ae14e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 005ae14e MOV EAX,EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 005ae150 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x5ae150u; recomp_jump(c, 0x5ae153u); return;
}
__attribute__((noinline)) void fn_005ae153(X86 *RECOMP_CTX c) {
L_005ae153: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005ae153 MOV CL,byte ptr [EAX] */
    {   /* 005ae155 INC EAX */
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
    {   /* 005ae156 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005ae153u); }  /* 005ae158 JNE 0x5ae153 */
    c->eip = 0x5ae158u; recomp_jump(c, 0x5ae15au); return;
}
__attribute__((noinline)) void fn_005ae15a(X86 *RECOMP_CTX c) {
    {   /* 005ae15a SUB EAX,EDX */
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
    c->eip = 0x5ae15cu; recomp_jump(c, 0x5ae161u); return;  /* 005ae15c JMP 0x5ae161 */
}
__attribute__((noinline)) void fn_005ae15e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005ae15e MOVZX EAX,AX */
    c->eip = 0x5ae15eu; recomp_jump(c, 0x5ae161u); return;
}
__attribute__((noinline)) void fn_005ae161(X86 *RECOMP_CTX c) {
    {   /* 005ae161 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae163u; recomp_jump(c, 0x5ae1cau); return; }  /* 005ae163 JE 0x5ae1ca */
    c->eip = 0x5ae163u; recomp_jump(c, 0x5ae165u); return;
}
__attribute__((noinline)) void fn_005ae165(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005ae165 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005ae169 INC EAX */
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
    {   /* 005ae16a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ae16b MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005ae16d MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005ae171 CALL 0x5add70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae176u);
        recomp_call(c, 0x5add70u);
    }
    c->eip = 0x5ae171u; recomp_jump(c, 0x5ae176u); return;
}
__attribute__((noinline)) void fn_005ae176(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ae176 MOV ESI,EAX */
    {   /* 005ae178 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae17au; recomp_jump(c, 0x5ae19cu); return; }  /* 005ae17a JE 0x5ae19c */
    c->eip = 0x5ae17au; recomp_jump(c, 0x5ae17cu); return;
}
__attribute__((noinline)) void fn_005ae17c(X86 *RECOMP_CTX c) {
    {   /* 005ae17c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae17d PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae182 MOV ECX,ESI */
    {   /* 005ae184 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae189u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ae184u; recomp_jump(c, 0x5ae189u); return;
}
__attribute__((noinline)) void fn_005ae189(X86 *RECOMP_CTX c) {
    {   /* 005ae189 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae18e PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae193 MOV ECX,ESI */
    {   /* 005ae195 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae19au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae195u; recomp_jump(c, 0x5ae19au); return;
}
__attribute__((noinline)) void fn_005ae19a(X86 *RECOMP_CTX c) {
    c->eip = 0x5ae19au; recomp_jump(c, 0x5ae1a9u); return;  /* 005ae19a JMP 0x5ae1a9 */
}
__attribute__((noinline)) void fn_005ae19c(X86 *RECOMP_CTX c) {
    {   /* 005ae19c PUSH 0xa29568 */
        uint32_t v_ = 0xa29568u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae1a1 CALL 0x4046c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae1a6u);
        recomp_call(c, 0x4046c0u);
    }
    c->eip = 0x5ae1a1u; recomp_jump(c, 0x5ae1a6u); return;
}
__attribute__((noinline)) void fn_005ae1a6(X86 *RECOMP_CTX c) {
    {   /* 005ae1a6 ADD ESP,0x4 */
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
    c->eip = 0x5ae1a6u; recomp_jump(c, 0x5ae1a9u); return;
}
__attribute__((noinline)) void fn_005ae1a9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ae1a9 MOV EDX,dword ptr [EDI] */
    {   /* 005ae1ab ADD EDX,0x4 */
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
    c->r[0] = c->r[2];  /* 005ae1ae MOV EAX,EDX */
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 005ae1b0 MOV dword ptr [EDI],EDX */
    c->r[2] = rd32((c->r[0] + 0xfffffffcu));  /* 005ae1b2 MOV EDX,dword ptr [EAX + -0x4] */
    {   /* 005ae1b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae1b7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 005ae1b8 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 005ae1bc CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae1c1u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ae1bcu; recomp_jump(c, 0x5ae1c1u); return;
}
__attribute__((noinline)) void fn_005ae1c1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005ae1c1 MOV ESI,dword ptr [ESP + 0x14] */
    c->eip = 0x5ae1c5u; recomp_jump(c, 0x5ae140u); return;  /* 005ae1c5 JMP 0x5ae140 */
}
__attribute__((noinline)) void fn_005ae1ca(X86 *RECOMP_CTX c) {
    {   /* 005ae1ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 005ae1cb MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 005ae1d3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae1d8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae1d3u; recomp_jump(c, 0x5ae1d8u); return;
}
__attribute__((noinline)) void fn_005ae1d8(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 005ae1d8 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 005ae1dc ADD ESP,0x4 */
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
    c->eip = 0x5ae1dcu; recomp_jump(c, 0x5ae1dfu); return;
}
__attribute__((noinline)) void fn_005ae1df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 005ae1df MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 005ae1e3 CMP byte ptr [EAX],0x0 */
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
    c->r[1] = rd32((c->r[5] + 0x2cu));  /* 005ae1e6 MOV ECX,dword ptr [EBP + 0x2c] */
    if (!c->eflags_zf) { c->eip = 0x5ae1e9u; recomp_jump(c, 0x5ae1f0u); return; }  /* 005ae1e9 JNE 0x5ae1f0 */
    c->eip = 0x5ae1e9u; recomp_jump(c, 0x5ae1ebu); return;
}
__attribute__((noinline)) void fn_005ae1eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadea38u);  /* 005ae1eb MOV EAX,dword ptr [0xadea38] */
    c->eip = 0x5ae1ebu; recomp_jump(c, 0x5ae1f0u); return;
}
__attribute__((noinline)) void fn_005ae1f0(X86 *RECOMP_CTX c) {
    {   /* 005ae1f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae1f1 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae1f6 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae1fbu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ae1f6u; recomp_jump(c, 0x5ae1fbu); return;
}
__attribute__((noinline)) void fn_005ae1fb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 005ae1fb MOV CL,byte ptr [ESP + 0x40] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005ae1ff MOV EDX,dword ptr [ESP + 0x1c] */
    wr8((c->r[5] + 0x60u), (uint8_t)((uint8_t)c->r[1]));  /* 005ae203 MOV byte ptr [EBP + 0x60],CL */
    {   /* 005ae206 CMP byte ptr [EDX + 0x8],0x1 */
        uint32_t ad_ = (c->r[2] + 0x8u);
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005ae20a SETNE AL */
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 005ae20d MOVZX ECX,AL */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 005ae210 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 005ae214 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae215 MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005ae217 FILD dword ptr [ESP + 0x20] */
    {   /* 005ae21b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ae21e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae223 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae228u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae223u; recomp_jump(c, 0x5ae228u); return;
}
__attribute__((noinline)) void fn_005ae228(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae1350u);  /* 005ae228 MOV ECX,dword ptr [0xae1350] */
    {   /* 005ae22e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae230 CALL 0x566270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae235u);
        recomp_call(c, 0x566270u);
    }
    c->eip = 0x5ae230u; recomp_jump(c, 0x5ae235u); return;
}
__attribute__((noinline)) void fn_005ae235(X86 *RECOMP_CTX c) {
    {   /* 005ae235 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae237u; recomp_jump(c, 0x5ae244u); return; }  /* 005ae237 JE 0x5ae244 */
    c->eip = 0x5ae237u; recomp_jump(c, 0x5ae239u); return;
}
__attribute__((noinline)) void fn_005ae239(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005ae239 MOV ECX,dword ptr [0xad51a8] */
    {   /* 005ae23f CALL 0x4081c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae244u);
        recomp_call(c, 0x4081c0u);
    }
    c->eip = 0x5ae23fu; recomp_jump(c, 0x5ae244u); return;
}
__attribute__((noinline)) void fn_005ae244(X86 *RECOMP_CTX c) {
    {   /* 005ae244 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae246 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae24bu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5ae246u; recomp_jump(c, 0x5ae24bu); return;
}
__attribute__((noinline)) void fn_005ae24b(X86 *RECOMP_CTX c) {
    {   /* 005ae24b ADD ESP,0x4 */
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
    {   /* 005ae24e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae250 MOV ECX,ESI */
    {   /* 005ae252 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae257u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5ae252u; recomp_jump(c, 0x5ae257u); return;
}
__attribute__((noinline)) void fn_005ae257(X86 *RECOMP_CTX c) {
    {   /* 005ae257 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae259 MOV ECX,ESI */
    {   /* 005ae25b CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae260u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5ae25bu; recomp_jump(c, 0x5ae260u); return;
}
__attribute__((noinline)) void fn_005ae260(X86 *RECOMP_CTX c) {
    {   /* 005ae260 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ae262 MOV ECX,EBX */
    {   /* 005ae264 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae269u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5ae264u; recomp_jump(c, 0x5ae269u); return;
}
__attribute__((noinline)) void fn_005ae269(X86 *RECOMP_CTX c) {
    {   /* 005ae269 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae26e PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae273 MOV ECX,ESI */
    {   /* 005ae275 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae27au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae275u; recomp_jump(c, 0x5ae27au); return;
}
__attribute__((noinline)) void fn_005ae27a(X86 *RECOMP_CTX c) {
    {   /* 005ae27a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ae27b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae27c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005ae27d MOV AL,0x1 */
    {   /* 005ae27f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005ae280 MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ae284 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ae28b ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae28e RET */
}
__attribute__((noinline)) void fn_005ae28f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 005ae28f MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 005ae292 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae294u; recomp_jump(c, 0x5ae29eu); return; }  /* 005ae294 JE 0x5ae29e */
    c->eip = 0x5ae294u; recomp_jump(c, 0x5ae296u); return;
}
__attribute__((noinline)) void fn_005ae296(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005ae296 MOV EDX,dword ptr [EBX] */
    {   /* 005ae298 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ae29a MOV ECX,EBX */
    {   /* 005ae29c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5ae29eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ae29cu; recomp_jump(c, 0x5ae29eu); return;
}
__attribute__((noinline)) void fn_005ae29e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005ae29e MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005ae2a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae2a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ae2a4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae2a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ae2a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ae2ae ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae2b1 RET */
}
__attribute__((noinline)) void fn_005ae2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005ae2c0 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ae2c4 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 005ae2c8 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 005ae2cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005ae2cf MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005ae2d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005ae2d4 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005ae2d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2db CALL 0x5adf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae2e0u);
        recomp_call(c, 0x5adf70u);
    }
    c->eip = 0x5ae2dbu; recomp_jump(c, 0x5ae2e0u); return;
}
__attribute__((noinline)) void fn_005ae2e0(X86 *RECOMP_CTX c) {
    {   /* 005ae2e0 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005ae2e5 MOV BL,AL */
    {   /* 005ae2e7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae2ecu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5ae2e7u; recomp_jump(c, 0x5ae2ecu); return;
}
__attribute__((noinline)) void fn_005ae2ec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ae2ec MOV ESI,EAX */
    {   /* 005ae2ee ADD ESP,0x18 */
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
    {   /* 005ae2f1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae2f3u; recomp_jump(c, 0x5ae34cu); return; }  /* 005ae2f3 JE 0x5ae34c */
    c->eip = 0x5ae2f3u; recomp_jump(c, 0x5ae2f5u); return;
}
__attribute__((noinline)) void fn_005ae2f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 005ae2f5 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 005ae2f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2fa PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae2ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae300 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae302 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae304 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae309u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5ae304u; recomp_jump(c, 0x5ae309u); return;
}
__attribute__((noinline)) void fn_005ae309(X86 *RECOMP_CTX c) {
    {   /* 005ae309 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 005ae30c MOV ECX,EAX */
    {   /* 005ae30e CALL 0x5717e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae313u);
        recomp_call(c, 0x5717e0u);
    }
    c->eip = 0x5ae30eu; recomp_jump(c, 0x5ae313u); return;
}
__attribute__((noinline)) void fn_005ae313(X86 *RECOMP_CTX c) {
    {   /* 005ae313 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae318 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae31d MOV ECX,ESI */
    {   /* 005ae31f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae324u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae31fu; recomp_jump(c, 0x5ae324u); return;
}
__attribute__((noinline)) void fn_005ae324(X86 *RECOMP_CTX c) {
    {   /* 005ae324 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae329 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae32e MOV ECX,ESI */
    {   /* 005ae330 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae335u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae330u; recomp_jump(c, 0x5ae335u); return;
}
__attribute__((noinline)) void fn_005ae335(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ae335 MOV ECX,ESI */
    {   /* 005ae337 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae33cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5ae337u; recomp_jump(c, 0x5ae33cu); return;
}
__attribute__((noinline)) void fn_005ae33c(X86 *RECOMP_CTX c) {
    {   /* 005ae33c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae33e MOV ECX,ESI */
    wr32((c->r[0] + 0x24u), (uint32_t)(0x1u));  /* 005ae340 MOV dword ptr [EAX + 0x24],0x1 */
    {   /* 005ae347 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae34cu);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5ae347u; recomp_jump(c, 0x5ae34cu); return;
}
__attribute__((noinline)) void fn_005ae34c(X86 *RECOMP_CTX c) {
    {   /* 005ae34c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 005ae34d MOV AL,BL */
    {   /* 005ae34f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae350 RET */
}
__attribute__((noinline)) void fn_005ae360(X86 *RECOMP_CTX c) {
    {   /* 005ae360 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae362 PUSH 0x982d08 */
        uint32_t v_ = 0x982d08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005ae367 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005ae36d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005ae36e MOV dword ptr FS:[0x0],ESP */
    {   /* 005ae375 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    {   /* 005ae378 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae379 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae37a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae37b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae37d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ae37f MOV ESI,ECX */
    {   /* 005ae381 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae386u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5ae381u; recomp_jump(c, 0x5ae386u); return;
}
__attribute__((noinline)) void fn_005ae386(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x7eu)));  /* 005ae386 MOVZX EAX,word ptr [EAX + 0x7e] */
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ae38a MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ae38d ADD ESP,0x8 */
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
    {   /* 005ae390 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005ae395 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 005ae399 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae39eu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5ae399u; recomp_jump(c, 0x5ae39eu); return;
}
__attribute__((noinline)) void fn_005ae39e(X86 *RECOMP_CTX c) {
    {   /* 005ae39e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae3a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 005ae3a1 LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 005ae3a5 MOV dword ptr [ESP + 0x28],0x0 */
    wr16((c->r[4] + 0x2cu), (uint16_t)(0x0u));  /* 005ae3ad MOV word ptr [ESP + 0x2c],0x0 */
    wr16((c->r[4] + 0x2eu), (uint16_t)(0x0u));  /* 005ae3b4 MOV word ptr [ESP + 0x2e],0x0 */
    {   /* 005ae3bb CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae3c0u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ae3bbu; recomp_jump(c, 0x5ae3c0u); return;
}
__attribute__((noinline)) void fn_005ae3c0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 005ae3c0 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 005ae3c4 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae3c6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ae3c8u; recomp_jump(c, 0x5ae3d0u); return;  /* 005ae3c8 JMP 0x5ae3d0 */
}
__attribute__((noinline)) void fn_005ae3d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x24u))) & 0xffffu);  /* 005ae3d0 MOV AX,word ptr [ESP + 0x24] */
    {   /* 005ae3d5 CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x5ae3d9u; recomp_jump(c, 0x5ae3ebu); return; }  /* 005ae3d9 JNE 0x5ae3eb */
    c->eip = 0x5ae3d9u; recomp_jump(c, 0x5ae3dbu); return;
}
__attribute__((noinline)) void fn_005ae3db(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 005ae3db MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 005ae3dd LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x5ae3ddu; recomp_jump(c, 0x5ae3e0u); return;
}
__attribute__((noinline)) void fn_005ae3e0(X86 *RECOMP_CTX c) {
L_005ae3e0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005ae3e0 MOV CL,byte ptr [EAX] */
    {   /* 005ae3e2 INC EAX */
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
    {   /* 005ae3e3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005ae3e0u); }  /* 005ae3e5 JNE 0x5ae3e0 */
    c->eip = 0x5ae3e5u; recomp_jump(c, 0x5ae3e7u); return;
}
__attribute__((noinline)) void fn_005ae3e7(X86 *RECOMP_CTX c) {
    {   /* 005ae3e7 SUB EAX,EDX */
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
    c->eip = 0x5ae3e9u; recomp_jump(c, 0x5ae3eeu); return;  /* 005ae3e9 JMP 0x5ae3ee */
}
__attribute__((noinline)) void fn_005ae3eb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005ae3eb MOVZX EAX,AX */
    c->eip = 0x5ae3ebu; recomp_jump(c, 0x5ae3eeu); return;
}
__attribute__((noinline)) void fn_005ae3ee(X86 *RECOMP_CTX c) {
    {   /* 005ae3ee CMP ESI,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x5ae3f0u; recomp_jump(c, 0x5ae43au); return; }  /* 005ae3f0 JAE 0x5ae43a */
    c->eip = 0x5ae3f0u; recomp_jump(c, 0x5ae3f2u); return;
}
__attribute__((noinline)) void fn_005ae3f2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ae3f2 MOV ECX,EDI */
    {   /* 005ae3f4 NEG ECX */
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
    {   /* 005ae3f6 SBB ECX,ECX */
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
    {   /* 005ae3f8 AND ECX,ESI */
        uint32_t r_ = (c->r[1] & c->r[6]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[7]))) & 0xffu);  /* 005ae3fa MOV AL,byte ptr [ECX + EDI*0x1] */
    {   /* 005ae3fd CMP AL,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae3ffu; recomp_jump(c, 0x5ae40fu); return; }  /* 005ae3ff JNE 0x5ae40f */
    c->eip = 0x5ae3ffu; recomp_jump(c, 0x5ae401u); return;
}
__attribute__((noinline)) void fn_005ae401(X86 *RECOMP_CTX c) {
    {   /* 005ae401 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005ae403 MOV BL,0x1 */
    {   /* 005ae405 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae40au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae405u; recomp_jump(c, 0x5ae40au); return;
}
__attribute__((noinline)) void fn_005ae40a(X86 *RECOMP_CTX c) {
    {   /* 005ae40a ADD ESP,0x4 */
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
    c->eip = 0x5ae40du; recomp_jump(c, 0x5ae431u); return;  /* 005ae40d JMP 0x5ae431 */
}
__attribute__((noinline)) void fn_005ae40f(X86 *RECOMP_CTX c) {
    {   /* 005ae40f CMP AL,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae411u; recomp_jump(c, 0x5ae421u); return; }  /* 005ae411 JNE 0x5ae421 */
    c->eip = 0x5ae411u; recomp_jump(c, 0x5ae413u); return;
}
__attribute__((noinline)) void fn_005ae413(X86 *RECOMP_CTX c) {
    {   /* 005ae413 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae415 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae417 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae41cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae417u; recomp_jump(c, 0x5ae41cu); return;
}
__attribute__((noinline)) void fn_005ae41c(X86 *RECOMP_CTX c) {
    {   /* 005ae41c ADD ESP,0x4 */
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
    c->eip = 0x5ae41fu; recomp_jump(c, 0x5ae431u); return;  /* 005ae41f JMP 0x5ae431 */
}
__attribute__((noinline)) void fn_005ae421(X86 *RECOMP_CTX c) {
    {   /* 005ae421 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae423u; recomp_jump(c, 0x5ae431u); return; }  /* 005ae423 JE 0x5ae431 */
    c->eip = 0x5ae423u; recomp_jump(c, 0x5ae425u); return;
}
__attribute__((noinline)) void fn_005ae425(X86 *RECOMP_CTX c) {
    wr8(0x0u, (uint8_t)((uint8_t)c->r[0]));  /* 005ae425 MOV byte ptr [0x0],AL */
    wr8(0x0u, (uint8_t)(0x0u));  /* 005ae42a MOV byte ptr [0x0],0x0 */
    c->eip = 0x5ae42au; recomp_jump(c, 0x5ae431u); return;
}
__attribute__((noinline)) void fn_005ae431(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005ae431 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005ae435 INC ESI */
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
    {   /* 005ae436 CMP ESI,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x5ae438u; recomp_jump(c, 0x5ae3d0u); return; }  /* 005ae438 JBE 0x5ae3d0 */
    c->eip = 0x5ae438u; recomp_jump(c, 0x5ae43au); return;
}
__attribute__((noinline)) void fn_005ae43a(X86 *RECOMP_CTX c) {
    {   /* 005ae43a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae43c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae441u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae43cu; recomp_jump(c, 0x5ae441u); return;
}
__attribute__((noinline)) void fn_005ae441(X86 *RECOMP_CTX c) {
    {   /* 005ae441 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae443 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae448u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae443u; recomp_jump(c, 0x5ae448u); return;
}
__attribute__((noinline)) void fn_005ae448(X86 *RECOMP_CTX c) {
    {   /* 005ae448 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae449 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae44eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae449u; recomp_jump(c, 0x5ae44eu); return;
}
__attribute__((noinline)) void fn_005ae44e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005ae44e MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 005ae452 ADD ESP,0xc */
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
    {   /* 005ae455 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae456 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ae457 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ae458 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ae45f ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae462 RET */
}
__attribute__((noinline)) void fn_005ae470(X86 *RECOMP_CTX c) {
    {   /* 005ae470 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 005ae471 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 005ae475 CMP EBX,0x2 */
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
    {   /* 005ae478 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005ae479 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5ae47bu; recomp_jump(c, 0x5ae487u); return; }  /* 005ae47b JNE 0x5ae487 */
    c->eip = 0x5ae47bu; recomp_jump(c, 0x5ae47du); return;
}
__attribute__((noinline)) void fn_005ae47d(X86 *RECOMP_CTX c) {
    {   /* 005ae47d CALL 0x5ae360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae482u);
        recomp_call(c, 0x5ae360u);
    }
    c->eip = 0x5ae47du; recomp_jump(c, 0x5ae482u); return;
}
__attribute__((noinline)) void fn_005ae482(X86 *RECOMP_CTX c) {
    {   /* 005ae482 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae483 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae484 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae487(X86 *RECOMP_CTX c) {
    {   /* 005ae487 CMP EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5ae48au; recomp_jump(c, 0x5ae4cdu); return; }  /* 005ae48a JL 0x5ae4cd */
    c->eip = 0x5ae48au; recomp_jump(c, 0x5ae48cu); return;
}
__attribute__((noinline)) void fn_005ae48c(X86 *RECOMP_CTX c) {
    {   /* 005ae48c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae48d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae48f CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae494u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5ae48fu; recomp_jump(c, 0x5ae494u); return;
}
__attribute__((noinline)) void fn_005ae494(X86 *RECOMP_CTX c) {
    {   /* 005ae494 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae496 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae498 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae499 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae49eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5ae499u; recomp_jump(c, 0x5ae49eu); return;
}
__attribute__((noinline)) void fn_005ae49e(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x98u), (uint32_t)(c->r[6]));  /* 005ae49e MOV dword ptr [EAX + 0x98],ESI */
    wr32((c->r[0] + 0x9cu), (uint32_t)(c->r[6]));  /* 005ae4a4 MOV dword ptr [EAX + 0x9c],ESI */
    wr32((c->r[0] + 0xa0u), (uint32_t)(c->r[6]));  /* 005ae4aa MOV dword ptr [EAX + 0xa0],ESI */
    wr32((c->r[0] + 0xa4u), (uint32_t)(c->r[6]));  /* 005ae4b0 MOV dword ptr [EAX + 0xa4],ESI */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x60u))) & 0xffu);  /* 005ae4b6 MOV CL,byte ptr [EDI + 0x60] */
    {   /* 005ae4b9 ADD CL,BL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae4bb SUB CL,0x4 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae4be ADD ESP,0xc */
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
    wr8((c->r[0] + 0xb0u), (uint8_t)((uint8_t)c->r[1]));  /* 005ae4c1 MOV byte ptr [EAX + 0xb0],CL */
    {   /* 005ae4c7 CALL 0x5adbf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae4ccu);
        recomp_call(c, 0x5adbf0u);
    }
    c->eip = 0x5ae4c7u; recomp_jump(c, 0x5ae4ccu); return;
}
__attribute__((noinline)) void fn_005ae4cc(X86 *RECOMP_CTX c) {
    {   /* 005ae4cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5ae4ccu; recomp_jump(c, 0x5ae4cdu); return;
}
__attribute__((noinline)) void fn_005ae4cd(X86 *RECOMP_CTX c) {
    {   /* 005ae4cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae4ce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae4cf RET 0x8 */
}
__attribute__((noinline)) void fn_005ae4e0(X86 *RECOMP_CTX c) {
    {   /* 005ae4e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ae4e1 MOV ESI,ECX */
    {   /* 005ae4e3 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae4e8u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5ae4e3u; recomp_jump(c, 0x5ae4e8u); return;
}
__attribute__((noinline)) void fn_005ae4e8(X86 *RECOMP_CTX c) {
    {   /* 005ae4e8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005ae4ea MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005ae4ed MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005ae4f0 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005ae4f3 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005ae4f6 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005ae4f9 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005ae4fc MOV dword ptr [ESI + 0x40],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 005ae4ff MOV dword ptr [ESI + 0x44],EAX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 005ae502 MOV dword ptr [ESI + 0x4c],EAX */
    wr32(c->r[6], (uint32_t)(0xa295e4u));  /* 005ae505 MOV dword ptr [ESI],0xa295e4 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x1u));  /* 005ae50b MOV dword ptr [ESI + 0x54],0x1 */
    c->r[0] = c->r[6];  /* 005ae512 MOV EAX,ESI */
    {   /* 005ae514 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae515 RET */
}
__attribute__((noinline)) void fn_005ae520(X86 *RECOMP_CTX c) {
    c->r[0] = 0x401u;  /* 005ae520 MOV EAX,0x401 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae525 RET */
}
__attribute__((noinline)) void fn_005ae530(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa295e4u));  /* 005ae530 MOV dword ptr [ECX],0xa295e4 */
    c->eip = 0x5ae536u; recomp_jump(c, 0x578930u); return;  /* 005ae536 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005ae540(X86 *RECOMP_CTX c) {
    {   /* 005ae540 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae541 PUSH 0x401 */
        uint32_t v_ = 0x401u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae546 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae54bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5ae546u; recomp_jump(c, 0x5ae54bu); return;
}
__attribute__((noinline)) void fn_005ae54b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ae54b MOV ESI,EAX */
    {   /* 005ae54d ADD ESP,0x4 */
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
    {   /* 005ae550 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae552u; recomp_jump(c, 0x5ae57du); return; }  /* 005ae552 JE 0x5ae57d */
    c->eip = 0x5ae552u; recomp_jump(c, 0x5ae554u); return;
}
__attribute__((noinline)) void fn_005ae554(X86 *RECOMP_CTX c) {
    {   /* 005ae554 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae555 MOV ECX,ESI */
    {   /* 005ae557 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae55cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5ae557u; recomp_jump(c, 0x5ae55cu); return;
}
__attribute__((noinline)) void fn_005ae55c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ae55c MOV EDI,EAX */
    {   /* 005ae55e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae560u; recomp_jump(c, 0x5ae57cu); return; }  /* 005ae560 JE 0x5ae57c */
    c->eip = 0x5ae560u; recomp_jump(c, 0x5ae562u); return;
}
__attribute__((noinline)) void fn_005ae562(X86 *RECOMP_CTX c) {
    {   /* 005ae562 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae567 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae56c MOV ECX,ESI */
    {   /* 005ae56e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae573u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae56eu; recomp_jump(c, 0x5ae573u); return;
}
__attribute__((noinline)) void fn_005ae573(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ae573 MOV ECX,EDI */
    {   /* 005ae575 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae576 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5ae577u; recomp_jump(c, 0x5779c0u); return;  /* 005ae577 JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_005ae57c(X86 *RECOMP_CTX c) {
    {   /* 005ae57c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5ae57cu; recomp_jump(c, 0x5ae57du); return;
}
__attribute__((noinline)) void fn_005ae57d(X86 *RECOMP_CTX c) {
    {   /* 005ae57d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae57e RET */
}
__attribute__((noinline)) void fn_005ae580(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005ae580 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005ae584 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae587u; recomp_jump(c, 0x5ae593u); return; }  /* 005ae587 JNE 0x5ae593 */
    c->eip = 0x5ae587u; recomp_jump(c, 0x5ae589u); return;
}
__attribute__((noinline)) void fn_005ae589(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ae589 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005ae58d MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae590 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae593(X86 *RECOMP_CTX c) {
    {   /* 005ae593 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae596u; recomp_jump(c, 0x5ae5a2u); return; }  /* 005ae596 JNE 0x5ae5a2 */
    c->eip = 0x5ae596u; recomp_jump(c, 0x5ae598u); return;
}
__attribute__((noinline)) void fn_005ae598(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005ae598 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005ae59c MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae59f RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5a2(X86 *RECOMP_CTX c) {
    {   /* 005ae5a2 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5a5u; recomp_jump(c, 0x5ae5b1u); return; }  /* 005ae5a5 JNE 0x5ae5b1 */
    c->eip = 0x5ae5a5u; recomp_jump(c, 0x5ae5a7u); return;
}
__attribute__((noinline)) void fn_005ae5a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ae5a7 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005ae5ab MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae5ae RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5b1(X86 *RECOMP_CTX c) {
    {   /* 005ae5b1 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5b4u; recomp_jump(c, 0x5ae5c0u); return; }  /* 005ae5b4 JNE 0x5ae5c0 */
    c->eip = 0x5ae5b4u; recomp_jump(c, 0x5ae5b6u); return;
}
__attribute__((noinline)) void fn_005ae5b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005ae5b6 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005ae5ba MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae5bd RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5c0(X86 *RECOMP_CTX c) {
    {   /* 005ae5c0 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5c3u; recomp_jump(c, 0x5ae5cfu); return; }  /* 005ae5c3 JNE 0x5ae5cf */
    c->eip = 0x5ae5c3u; recomp_jump(c, 0x5ae5c5u); return;
}
__attribute__((noinline)) void fn_005ae5c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ae5c5 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 005ae5c9 MOV dword ptr [ECX + 0x38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae5cc RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5cf(X86 *RECOMP_CTX c) {
    {   /* 005ae5cf CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5d2u; recomp_jump(c, 0x5ae5deu); return; }  /* 005ae5d2 JNE 0x5ae5de */
    c->eip = 0x5ae5d2u; recomp_jump(c, 0x5ae5d4u); return;
}
__attribute__((noinline)) void fn_005ae5d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005ae5d4 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[2]));  /* 005ae5d8 MOV dword ptr [ECX + 0x3c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae5db RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5de(X86 *RECOMP_CTX c) {
    {   /* 005ae5de CMP EAX,0x9 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5e1u; recomp_jump(c, 0x5ae5edu); return; }  /* 005ae5e1 JNE 0x5ae5ed */
    c->eip = 0x5ae5e1u; recomp_jump(c, 0x5ae5e3u); return;
}
__attribute__((noinline)) void fn_005ae5e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ae5e3 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[0]));  /* 005ae5e7 MOV dword ptr [ECX + 0x40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae5ea RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5ed(X86 *RECOMP_CTX c) {
    {   /* 005ae5ed CMP EAX,0xa */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5f0u; recomp_jump(c, 0x5ae5fcu); return; }  /* 005ae5f0 JNE 0x5ae5fc */
    c->eip = 0x5ae5f0u; recomp_jump(c, 0x5ae5f2u); return;
}
__attribute__((noinline)) void fn_005ae5f2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005ae5f2 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[2]));  /* 005ae5f6 MOV dword ptr [ECX + 0x44],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae5f9 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae5fc(X86 *RECOMP_CTX c) {
    {   /* 005ae5fc CMP EAX,0xb */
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
    if (!c->eflags_zf) { c->eip = 0x5ae5ffu; recomp_jump(c, 0x5ae60bu); return; }  /* 005ae5ff JNE 0x5ae60b */
    c->eip = 0x5ae5ffu; recomp_jump(c, 0x5ae601u); return;
}
__attribute__((noinline)) void fn_005ae601(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ae601 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x48u), (uint32_t)(c->r[0]));  /* 005ae605 MOV dword ptr [ECX + 0x48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae608 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae60b(X86 *RECOMP_CTX c) {
    {   /* 005ae60b CMP EAX,0xc */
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
    if (!c->eflags_zf) { c->eip = 0x5ae60eu; recomp_jump(c, 0x5ae617u); return; }  /* 005ae60e JNE 0x5ae617 */
    c->eip = 0x5ae60eu; recomp_jump(c, 0x5ae610u); return;
}
__attribute__((noinline)) void fn_005ae610(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005ae610 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4cu), (uint32_t)(c->r[2]));  /* 005ae614 MOV dword ptr [ECX + 0x4c],EDX */
    c->eip = 0x5ae614u; recomp_jump(c, 0x5ae617u); return;
}
__attribute__((noinline)) void fn_005ae617(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae617 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae620(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005ae620 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005ae624 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae627u; recomp_jump(c, 0x5ae6f4u); return; }  /* 005ae627 JNE 0x5ae6f4 */
    c->eip = 0x5ae627u; recomp_jump(c, 0x5ae62du); return;
}
__attribute__((noinline)) void fn_005ae62d(X86 *RECOMP_CTX c) {
    {   /* 005ae62d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae62e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae630 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae635u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5ae630u; recomp_jump(c, 0x5ae635u); return;
}
__attribute__((noinline)) void fn_005ae635(X86 *RECOMP_CTX c) {
    {   /* 005ae635 PUSH 0x3f0 */
        uint32_t v_ = 0x3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae63a CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae63fu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5ae63au; recomp_jump(c, 0x5ae63fu); return;
}
__attribute__((noinline)) void fn_005ae63f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ae63f MOV ECX,dword ptr [0xad51d4] */
    c->r[6] = c->r[0];  /* 005ae645 MOV ESI,EAX */
    c->r[0] = rd32(0xae30c4u);  /* 005ae647 MOV EAX,dword ptr [0xae30c4] */
    {   /* 005ae64c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0x11cu), (uint32_t)(c->r[0]));  /* 005ae64d MOV dword ptr [ECX + 0x11c],EAX */
    {   /* 005ae653 CALL 0x58aae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae658u);
        recomp_call(c, 0x58aae0u);
    }
    c->eip = 0x5ae653u; recomp_jump(c, 0x5ae658u); return;
}
__attribute__((noinline)) void fn_005ae658(X86 *RECOMP_CTX c) {
    {   /* 005ae658 ADD ESP,0xc */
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
    {   /* 005ae65b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae65du; recomp_jump(c, 0x5ae684u); return; }  /* 005ae65d JE 0x5ae684 */
    c->eip = 0x5ae65du; recomp_jump(c, 0x5ae65fu); return;
}
__attribute__((noinline)) void fn_005ae65f(X86 *RECOMP_CTX c) {
    {   /* 005ae65f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae661 PUSH 0xabe83c */
        uint32_t v_ = 0xabe83cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae666 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae66b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae66d MOV ECX,ESI */
    {   /* 005ae66f CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae674u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5ae66fu; recomp_jump(c, 0x5ae674u); return;
}
__attribute__((noinline)) void fn_005ae674(X86 *RECOMP_CTX c) {
    {   /* 005ae674 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae675 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae67au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ae675u; recomp_jump(c, 0x5ae67au); return;
}
__attribute__((noinline)) void fn_005ae67a(X86 *RECOMP_CTX c) {
    {   /* 005ae67a ADD ESP,0x14 */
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
    {   /* 005ae67d CALL 0x58c130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae682u);
        recomp_call(c, 0x58c130u);
    }
    c->eip = 0x5ae67du; recomp_jump(c, 0x5ae682u); return;
}
__attribute__((noinline)) void fn_005ae682(X86 *RECOMP_CTX c) {
    c->eip = 0x5ae682u; recomp_jump(c, 0x5ae6b6u); return;  /* 005ae682 JMP 0x5ae6b6 */
}
__attribute__((noinline)) void fn_005ae684(X86 *RECOMP_CTX c) {
    {   /* 005ae684 PUSH 0x40d */
        uint32_t v_ = 0x40du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae689 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae68eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5ae689u; recomp_jump(c, 0x5ae68eu); return;
}
__attribute__((noinline)) void fn_005ae68e(X86 *RECOMP_CTX c) {
    {   /* 005ae68e ADD ESP,0x4 */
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
    {   /* 005ae691 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae693 PUSH 0xabf80c */
        uint32_t v_ = 0xabf80cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae698 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae69d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ae69f MOV ECX,EAX */
    {   /* 005ae6a1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6a6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5ae6a1u; recomp_jump(c, 0x5ae6a6u); return;
}
__attribute__((noinline)) void fn_005ae6a6(X86 *RECOMP_CTX c) {
    {   /* 005ae6a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae6a7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6acu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ae6a7u; recomp_jump(c, 0x5ae6acu); return;
}
__attribute__((noinline)) void fn_005ae6ac(X86 *RECOMP_CTX c) {
    {   /* 005ae6ac ADD ESP,0x14 */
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
    c->r[1] = c->r[0];  /* 005ae6af MOV ECX,EAX */
    {   /* 005ae6b1 CALL 0x5c9a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6b6u);
        recomp_call(c, 0x5c9a80u);
    }
    c->eip = 0x5ae6b1u; recomp_jump(c, 0x5ae6b6u); return;
}
__attribute__((noinline)) void fn_005ae6b6(X86 *RECOMP_CTX c) {
    {   /* 005ae6b6 PUSH 0x401 */
        uint32_t v_ = 0x401u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae6bb CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6c0u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5ae6bbu; recomp_jump(c, 0x5ae6c0u); return;
}
__attribute__((noinline)) void fn_005ae6c0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ae6c0 MOV ESI,EAX */
    {   /* 005ae6c2 ADD ESP,0x4 */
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
    {   /* 005ae6c5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae6c7u; recomp_jump(c, 0x5ae6f0u); return; }  /* 005ae6c7 JE 0x5ae6f0 */
    c->eip = 0x5ae6c7u; recomp_jump(c, 0x5ae6c9u); return;
}
__attribute__((noinline)) void fn_005ae6c9(X86 *RECOMP_CTX c) {
    {   /* 005ae6c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae6ca MOV ECX,ESI */
    {   /* 005ae6cc CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6d1u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5ae6ccu; recomp_jump(c, 0x5ae6d1u); return;
}
__attribute__((noinline)) void fn_005ae6d1(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ae6d1 MOV EDI,EAX */
    {   /* 005ae6d3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae6d5u; recomp_jump(c, 0x5ae6efu); return; }  /* 005ae6d5 JE 0x5ae6ef */
    c->eip = 0x5ae6d5u; recomp_jump(c, 0x5ae6d7u); return;
}
__attribute__((noinline)) void fn_005ae6d7(X86 *RECOMP_CTX c) {
    {   /* 005ae6d7 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae6dc PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae6e1 MOV ECX,ESI */
    {   /* 005ae6e3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6e8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae6e3u; recomp_jump(c, 0x5ae6e8u); return;
}
__attribute__((noinline)) void fn_005ae6e8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ae6e8 MOV ECX,EDI */
    {   /* 005ae6ea CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae6efu);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5ae6eau; recomp_jump(c, 0x5ae6efu); return;
}
__attribute__((noinline)) void fn_005ae6ef(X86 *RECOMP_CTX c) {
    {   /* 005ae6ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5ae6efu; recomp_jump(c, 0x5ae6f0u); return;
}
__attribute__((noinline)) void fn_005ae6f0(X86 *RECOMP_CTX c) {
    {   /* 005ae6f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5ae6f0u; recomp_jump(c, 0x5ae6f1u); return;
}
__attribute__((noinline)) void fn_005ae6f1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae6f1 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae6f4(X86 *RECOMP_CTX c) {
    {   /* 005ae6f4 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5ae6f7u; recomp_jump(c, 0x5ae6f1u); return; }  /* 005ae6f7 JNE 0x5ae6f1 */
    c->eip = 0x5ae6f7u; recomp_jump(c, 0x5ae6f9u); return;
}
__attribute__((noinline)) void fn_005ae6f9(X86 *RECOMP_CTX c) {
    {   /* 005ae6f9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae6fb CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae700u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5ae6fbu; recomp_jump(c, 0x5ae700u); return;
}
__attribute__((noinline)) void fn_005ae700(X86 *RECOMP_CTX c) {
    {   /* 005ae700 ADD ESP,0x4 */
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
    {   /* 005ae703 CALL 0x5ae540 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae708u);
        recomp_call(c, 0x5ae540u);
    }
    c->eip = 0x5ae703u; recomp_jump(c, 0x5ae708u); return;
}
__attribute__((noinline)) void fn_005ae708(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae708 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae710(X86 *RECOMP_CTX c) {
    {   /* 005ae710 SUB ESP,0x130 */
        uint32_t a_ = c->r[4], b_ = 0x130u;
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
    c->r[0] = rd32(0xad3404u);  /* 005ae716 MOV EAX,dword ptr [0xad3404] */
    {   /* 005ae71b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae71c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x134u), (uint32_t)(c->r[0]));  /* 005ae71d MOV dword ptr [ESP + 0x134],EAX */
    c->r[0] = rd32(0xae30c4u);  /* 005ae724 MOV EAX,dword ptr [0xae30c4] */
    {   /* 005ae729 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae72a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ae72b MOV ESI,ECX */
    {   /* 005ae72d CALL 0x58aae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae732u);
        recomp_call(c, 0x58aae0u);
    }
    c->eip = 0x5ae72du; recomp_jump(c, 0x5ae732u); return;
}
__attribute__((noinline)) void fn_005ae732(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005ae732 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005ae735 ADD ESP,0x4 */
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
    {   /* 005ae738 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 005ae739 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ae73f CALL 0x5d5280 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae744u);
        recomp_call(c, 0x5d5280u);
    }
    c->eip = 0x5ae73fu; recomp_jump(c, 0x5ae744u); return;
}
__attribute__((noinline)) void fn_005ae744(X86 *RECOMP_CTX c) {
    {   /* 005ae744 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ae74a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae74fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ae74au; recomp_jump(c, 0x5ae74fu); return;
}
__attribute__((noinline)) void fn_005ae74f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x50u));  /* 005ae74f MOV EDX,dword ptr [ESI + 0x50] */
    c->r[1] = rd32(0xad51d4u);  /* 005ae752 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ae758 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 005ae759 MOV EBX,EAX */
    {   /* 005ae75b CALL 0x5d5230 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae760u);
        recomp_call(c, 0x5d5230u);
    }
    c->eip = 0x5ae75bu; recomp_jump(c, 0x5ae760u); return;
}
__attribute__((noinline)) void fn_005ae760(X86 *RECOMP_CTX c) {
    {   /* 005ae760 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ae766 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae76bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ae766u; recomp_jump(c, 0x5ae76bu); return;
}
__attribute__((noinline)) void fn_005ae76b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ae76b MOV EDI,EAX */
    c->r[0] = rd32(0xae30c4u);  /* 005ae76d MOV EAX,dword ptr [0xae30c4] */
    {   /* 005ae772 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae774u; recomp_jump(c, 0x5ae77au); return; }  /* 005ae774 JE 0x5ae77a */
    c->eip = 0x5ae774u; recomp_jump(c, 0x5ae776u); return;
}
__attribute__((noinline)) void fn_005ae776(X86 *RECOMP_CTX c) {
    {   /* 005ae776 SUB EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae778 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->eip = 0x5ae778u; recomp_jump(c, 0x5ae77au); return;
}
__attribute__((noinline)) void fn_005ae77a(X86 *RECOMP_CTX c) {
    {   /* 005ae77a CMP EBX,0x64 */
        uint32_t a_ = c->r[3], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ae77du; recomp_jump(c, 0x5ae784u); return; }  /* 005ae77d JGE 0x5ae784 */
    c->eip = 0x5ae77du; recomp_jump(c, 0x5ae77fu); return;
}
__attribute__((noinline)) void fn_005ae77f(X86 *RECOMP_CTX c) {
    c->r[3] = 0x64u;  /* 005ae77f MOV EBX,0x64 */
    c->eip = 0x5ae77fu; recomp_jump(c, 0x5ae784u); return;
}
__attribute__((noinline)) void fn_005ae784(X86 *RECOMP_CTX c) {
    {   /* 005ae784 CMP EDI,0x64 */
        uint32_t a_ = c->r[7], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ae787u; recomp_jump(c, 0x5ae78eu); return; }  /* 005ae787 JLE 0x5ae78e */
    c->eip = 0x5ae787u; recomp_jump(c, 0x5ae789u); return;
}
__attribute__((noinline)) void fn_005ae789(X86 *RECOMP_CTX c) {
    c->r[7] = 0x64u;  /* 005ae789 MOV EDI,0x64 */
    c->eip = 0x5ae789u; recomp_jump(c, 0x5ae78eu); return;
}
__attribute__((noinline)) void fn_005ae78e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005ae78e MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005ae791 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae796 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae79bu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5ae796u; recomp_jump(c, 0x5ae79bu); return;
}
__attribute__((noinline)) void fn_005ae79b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005ae79b MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005ae79e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae79f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7a0 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7a5 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae7aau);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5ae7a5u; recomp_jump(c, 0x5ae7aau); return;
}
__attribute__((noinline)) void fn_005ae7aa(X86 *RECOMP_CTX c) {
    {   /* 005ae7aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 005ae7ab LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005ae7af PUSH 0xa29620 */
        uint32_t v_ = 0xa29620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7b5 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae7bau);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5ae7b5u; recomp_jump(c, 0x5ae7bau); return;
}
__attribute__((noinline)) void fn_005ae7ba(X86 *RECOMP_CTX c) {
    {   /* 005ae7ba ADD ESP,0x14 */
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
    c->r[1] = (c->r[4] + 0xcu);  /* 005ae7bd LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 005ae7c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005ae7c2 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005ae7c5 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7ca CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae7cfu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ae7cau; recomp_jump(c, 0x5ae7cfu); return;
}
__attribute__((noinline)) void fn_005ae7cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005ae7cf MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005ae7d2 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7d7 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae7dcu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5ae7d7u; recomp_jump(c, 0x5ae7dcu); return;
}
__attribute__((noinline)) void fn_005ae7dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005ae7dc MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005ae7df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7e1 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7e6 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae7ebu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5ae7e6u; recomp_jump(c, 0x5ae7ebu); return;
}
__attribute__((noinline)) void fn_005ae7eb(X86 *RECOMP_CTX c) {
    {   /* 005ae7eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 005ae7ec LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005ae7f0 PUSH 0xa29620 */
        uint32_t v_ = 0xa29620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae7f6 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae7fbu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5ae7f6u; recomp_jump(c, 0x5ae7fbu); return;
}
__attribute__((noinline)) void fn_005ae7fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005ae7fb MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005ae7fe ADD ESP,0x14 */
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
    c->r[0] = (c->r[4] + 0xcu);  /* 005ae801 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 005ae805 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae806 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae80b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae810u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ae80bu; recomp_jump(c, 0x5ae810u); return;
}
__attribute__((noinline)) void fn_005ae810(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x138u));  /* 005ae810 MOV ECX,dword ptr [ESP + 0x138] */
    {   /* 005ae817 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae818 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ae819 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ae81a CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae81fu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5ae81au; recomp_jump(c, 0x5ae81fu); return;
}
__attribute__((noinline)) void fn_005ae81f(X86 *RECOMP_CTX c) {
    {   /* 005ae81f ADD ESP,0x130 */
        uint32_t a_ = c->r[4], b_ = 0x130u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae825 RET */
}
__attribute__((noinline)) void fn_005ae830(X86 *RECOMP_CTX c) {
    {   /* 005ae830 CMP dword ptr [ESP + 0x4],0x4 */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae835 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ae836 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5ae838u; recomp_jump(c, 0x5ae8d5u); return; }  /* 005ae838 JNE 0x5ae8d5 */
    c->eip = 0x5ae838u; recomp_jump(c, 0x5ae83eu); return;
}
__attribute__((noinline)) void fn_005ae83e(X86 *RECOMP_CTX c) {
    {   /* 005ae83e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae83f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae841 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae843 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae848u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5ae843u; recomp_jump(c, 0x5ae848u); return;
}
__attribute__((noinline)) void fn_005ae848(X86 *RECOMP_CTX c) {
    {   /* 005ae848 ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 005ae84b MOV EDI,EAX */
    {   /* 005ae84d CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae852u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x5ae84du; recomp_jump(c, 0x5ae852u); return;
}
__attribute__((noinline)) void fn_005ae852(X86 *RECOMP_CTX c) {
    {   /* 005ae852 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ae858 FADD float ptr [EDI + 0x20] */
        double v_ = (double)rdf32((c->r[7] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ae85b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae860u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ae85bu; recomp_jump(c, 0x5ae860u); return;
}
__attribute__((noinline)) void fn_005ae860(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005ae860 MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005ae863 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005ae867 FILD dword ptr [ESP + 0xc] */
    {   /* 005ae86b FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ae86f CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae874u);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x5ae86fu; recomp_jump(c, 0x5ae874u); return;
}
__attribute__((noinline)) void fn_005ae874(X86 *RECOMP_CTX c) {
    {   /* 005ae874 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005ae878 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005ae87b PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae880 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ae884 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae889u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ae884u; recomp_jump(c, 0x5ae889u); return;
}
__attribute__((noinline)) void fn_005ae889(X86 *RECOMP_CTX c) {
    {   /* 005ae889 FDIVR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005ae88d MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005ae890 PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae895 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae89a FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ae89e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae8a3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae89eu; recomp_jump(c, 0x5ae8a3u); return;
}
__attribute__((noinline)) void fn_005ae8a3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005ae8a3 FLD float ptr [ESP + 0xc] */
    {   /* 005ae8a7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae8acu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ae8a7u; recomp_jump(c, 0x5ae8acu); return;
}
__attribute__((noinline)) void fn_005ae8ac(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005ae8ac MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005ae8b0 FILD dword ptr [ESP + 0xc] */
    {   /* 005ae8b4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005ae8b5 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005ae8b8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ae8bb PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae8c0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae8c5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae8c0u; recomp_jump(c, 0x5ae8c5u); return;
}
__attribute__((noinline)) void fn_005ae8c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005ae8c5 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005ae8c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae8ca PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae8cf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae8d4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ae8cfu; recomp_jump(c, 0x5ae8d4u); return;
}
__attribute__((noinline)) void fn_005ae8d4(X86 *RECOMP_CTX c) {
    {   /* 005ae8d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5ae8d4u; recomp_jump(c, 0x5ae8d5u); return;
}
__attribute__((noinline)) void fn_005ae8d5(X86 *RECOMP_CTX c) {
    {   /* 005ae8d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ae8d6 RET 0x8 */
}
__attribute__((noinline)) void fn_005ae8e0(X86 *RECOMP_CTX c) {
    {   /* 005ae8e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ae8e1 MOV ESI,ECX */
    {   /* 005ae8e3 CALL 0x5ae530 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae8e8u);
        recomp_call(c, 0x5ae530u);
    }
    c->eip = 0x5ae8e3u; recomp_jump(c, 0x5ae8e8u); return;
}
__attribute__((noinline)) void fn_005ae8e8(X86 *RECOMP_CTX c) {
    {   /* 005ae8e8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae8edu; recomp_jump(c, 0x5ae8f8u); return; }  /* 005ae8ed JE 0x5ae8f8 */
    c->eip = 0x5ae8edu; recomp_jump(c, 0x5ae8efu); return;
}
__attribute__((noinline)) void fn_005ae8ef(X86 *RECOMP_CTX c) {
    {   /* 005ae8ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae8f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae8f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ae8f0u; recomp_jump(c, 0x5ae8f5u); return;
}
__attribute__((noinline)) void fn_005ae8f5(X86 *RECOMP_CTX c) {
    {   /* 005ae8f5 ADD ESP,0x4 */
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
    c->eip = 0x5ae8f5u; recomp_jump(c, 0x5ae8f8u); return;
}
__attribute__((noinline)) void fn_005ae8f8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005ae8f8 MOV EAX,ESI */
    {   /* 005ae8fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005ae8fb RET 0x4 */
}
__attribute__((noinline)) void fn_005ae900(X86 *RECOMP_CTX c) {
    {   /* 005ae900 SUB ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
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
    c->r[0] = rd32(0xad3404u);  /* 005ae906 MOV EAX,dword ptr [0xad3404] */
    {   /* 005ae90b PUSH 0x401 */
        uint32_t v_ = 0x401u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x138u), (uint32_t)(c->r[0]));  /* 005ae910 MOV dword ptr [ESP + 0x138],EAX */
    {   /* 005ae917 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae91cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5ae917u; recomp_jump(c, 0x5ae91cu); return;
}
__attribute__((noinline)) void fn_005ae91c(X86 *RECOMP_CTX c) {
    {   /* 005ae91c ADD ESP,0x4 */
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
    {   /* 005ae91f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae921u; recomp_jump(c, 0x5ae92bu); return; }  /* 005ae921 JE 0x5ae92b */
    c->eip = 0x5ae921u; recomp_jump(c, 0x5ae923u); return;
}
__attribute__((noinline)) void fn_005ae923(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005ae923 MOV EDX,dword ptr [EAX] */
    {   /* 005ae925 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ae927 MOV ECX,EAX */
    {   /* 005ae929 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5ae92bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ae929u; recomp_jump(c, 0x5ae92bu); return;
}
__attribute__((noinline)) void fn_005ae92b(X86 *RECOMP_CTX c) {
    {   /* 005ae92b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae92c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae92d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae92f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae931 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae936u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5ae931u; recomp_jump(c, 0x5ae936u); return;
}
__attribute__((noinline)) void fn_005ae936(X86 *RECOMP_CTX c) {
    {   /* 005ae936 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005ae939 MOV ESI,EAX */
    {   /* 005ae93b CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae940u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5ae93bu; recomp_jump(c, 0x5ae940u); return;
}
__attribute__((noinline)) void fn_005ae940(X86 *RECOMP_CTX c) {
    {   /* 005ae940 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005ae944 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005ae947 PUSH 0xa25fe4 */
        uint32_t v_ = 0xa25fe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae94c CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae951u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5ae94cu; recomp_jump(c, 0x5ae951u); return;
}
__attribute__((noinline)) void fn_005ae951(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ae951 MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 005ae953 MOV ECX,EDI */
    {   /* 005ae955 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae95au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5ae955u; recomp_jump(c, 0x5ae95au); return;
}
__attribute__((noinline)) void fn_005ae95a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ae95a MOV ESI,EAX */
    {   /* 005ae95c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 005ae95e MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x5ae962u; recomp_jump(c, 0x5aecb1u); return; }  /* 005ae962 JE 0x5aecb1 */
    c->eip = 0x5ae962u; recomp_jump(c, 0x5ae968u); return;
}
__attribute__((noinline)) void fn_005ae968(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005ae968 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005ae96a MOV ECX,ESI */
    {   /* 005ae96c CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ae96fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ae96cu; recomp_jump(c, 0x5ae96fu); return;
}
__attribute__((noinline)) void fn_005ae96f(X86 *RECOMP_CTX c) {
    {   /* 005ae96f CMP EAX,0x401 */
        uint32_t a_ = c->r[0], b_ = 0x401u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ae974u; recomp_jump(c, 0x5aeca2u); return; }  /* 005ae974 JNE 0x5aeca2 */
    c->eip = 0x5ae974u; recomp_jump(c, 0x5ae97au); return;
}
__attribute__((noinline)) void fn_005ae97a(X86 *RECOMP_CTX c) {
    {   /* 005ae97a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae97c PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae981 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae986 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae988 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae989 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae98eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ae989u; recomp_jump(c, 0x5ae98eu); return;
}
__attribute__((noinline)) void fn_005ae98e(X86 *RECOMP_CTX c) {
    {   /* 005ae98e ADD ESP,0x14 */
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
    {   /* 005ae991 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ae992 MOV ECX,ESI */
    {   /* 005ae994 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae999u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5ae994u; recomp_jump(c, 0x5ae999u); return;
}
__attribute__((noinline)) void fn_005ae999(X86 *RECOMP_CTX c) {
    {   /* 005ae999 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae99b PUSH 0xabf7f0 */
        uint32_t v_ = 0xabf7f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae9a0 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae9a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae9a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae9a8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae9adu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ae9a8u; recomp_jump(c, 0x5ae9adu); return;
}
__attribute__((noinline)) void fn_005ae9ad(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ae9ad MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 005ae9af MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 005ae9b2 ADD ESP,0x14 */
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
    {   /* 005ae9b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae9b7u; recomp_jump(c, 0x5ae9dcu); return; }  /* 005ae9b7 JE 0x5ae9dc */
    c->eip = 0x5ae9b7u; recomp_jump(c, 0x5ae9b9u); return;
}
__attribute__((noinline)) void fn_005ae9b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005ae9b9 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005ae9bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae9beu; recomp_jump(c, 0x5ae9dcu); return; }  /* 005ae9be JE 0x5ae9dc */
    c->eip = 0x5ae9beu; recomp_jump(c, 0x5ae9c0u); return;
}
__attribute__((noinline)) void fn_005ae9c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005ae9c0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005ae9c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae9c5u; recomp_jump(c, 0x5ae9dcu); return; }  /* 005ae9c5 JE 0x5ae9dc */
    c->eip = 0x5ae9c5u; recomp_jump(c, 0x5ae9c7u); return;
}
__attribute__((noinline)) void fn_005ae9c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 005ae9c7 MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 005ae9ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae9ccu; recomp_jump(c, 0x5ae9dcu); return; }  /* 005ae9cc JE 0x5ae9dc */
    c->eip = 0x5ae9ccu; recomp_jump(c, 0x5ae9ceu); return;
}
__attribute__((noinline)) void fn_005ae9ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 005ae9ce MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 005ae9d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ae9d3u; recomp_jump(c, 0x5ae9dcu); return; }  /* 005ae9d3 JE 0x5ae9dc */
    c->eip = 0x5ae9d3u; recomp_jump(c, 0x5ae9d5u); return;
}
__attribute__((noinline)) void fn_005ae9d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 005ae9d5 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 005ae9d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ae9dau; recomp_jump(c, 0x5aea00u); return; }  /* 005ae9da JNE 0x5aea00 */
    c->eip = 0x5ae9dau; recomp_jump(c, 0x5ae9dcu); return;
}
__attribute__((noinline)) void fn_005ae9dc(X86 *RECOMP_CTX c) {
    {   /* 005ae9dc PUSH 0xa29630 */
        uint32_t v_ = 0xa29630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ae9e1 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae9e6u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5ae9e1u; recomp_jump(c, 0x5ae9e6u); return;
}
__attribute__((noinline)) void fn_005ae9e6(X86 *RECOMP_CTX c) {
    {   /* 005ae9e6 ADD ESP,0x4 */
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
    {   /* 005ae9e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ae9ea XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ae9ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 005ae9ed MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 005ae9f4 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5ae9f9u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5ae9f4u; recomp_jump(c, 0x5ae9f9u); return;
}
__attribute__((noinline)) void fn_005ae9f9(X86 *RECOMP_CTX c) {
    {   /* 005ae9f9 ADD ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ae9ff RET */
}
__attribute__((noinline)) void fn_005aea00(X86 *RECOMP_CTX c) {
    {   /* 005aea00 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aea05 MOV ECX,EDI */
    {   /* 005aea07 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aea0cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aea07u; recomp_jump(c, 0x5aea0cu); return;
}
__attribute__((noinline)) void fn_005aea0c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005aea0c FLD float ptr [0xa25b74] */
    {   /* 005aea12 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005aea14 FNSTSW AX */
    {   /* 005aea16 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5aea19u; recomp_jump(c, 0x5aea36u); return; }  /* 005aea19 JNP 0x5aea36 */
    c->eip = 0x5aea19u; recomp_jump(c, 0x5aea1bu); return;
}
__attribute__((noinline)) void fn_005aea1b(X86 *RECOMP_CTX c) {
    {   /* 005aea1b PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aea20 MOV ECX,EDI */
    {   /* 005aea22 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aea27u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aea22u; recomp_jump(c, 0x5aea27u); return;
}
__attribute__((noinline)) void fn_005aea27(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005aea27 FLD float ptr [0xa25b78] */
    {   /* 005aea2d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005aea2f FNSTSW AX */
    {   /* 005aea31 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5aea34u; recomp_jump(c, 0x5aea47u); return; }  /* 005aea34 JP 0x5aea47 */
    c->eip = 0x5aea34u; recomp_jump(c, 0x5aea36u); return;
}
__attribute__((noinline)) void fn_005aea36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005aea36 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005aea3a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aea3b PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aea40 MOV ECX,EDI */
    {   /* 005aea42 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aea47u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aea42u; recomp_jump(c, 0x5aea47u); return;
}
__attribute__((noinline)) void fn_005aea47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14cu))) & 0xffu);  /* 005aea47 MOV AL,byte ptr [ESP + 0x14c] */
    {   /* 005aea4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x148u));  /* 005aea4f MOV EBX,dword ptr [ESP + 0x148] */
    c->r[2] = rd32(c->r[3]);  /* 005aea56 MOV EDX,dword ptr [EBX] */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[2]));  /* 005aea58 MOV dword ptr [ESI + 0x54],EDX */
    wr8((c->r[6] + 0x5cu), (uint8_t)((uint8_t)c->r[0]));  /* 005aea5b MOV byte ptr [ESI + 0x5c],AL */
    fpush(c, (double)rdf32(0xaddf68u));  /* 005aea5e FLD float ptr [0xaddf68] */
    c->r[1] = rd32(c->r[3]);  /* 005aea64 MOV ECX,dword ptr [EBX] */
    {   /* 005aea66 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae30c4u, (uint32_t)(c->r[1]));  /* 005aea67 MOV dword ptr [0xae30c4],ECX */
    {   /* 005aea6d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aea72u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5aea6du; recomp_jump(c, 0x5aea72u); return;
}
__attribute__((noinline)) void fn_005aea72(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x150u));  /* 005aea72 MOV EDI,dword ptr [ESP + 0x150] */
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005aea79 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005aea7c PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aea81 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005aea86 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[7]));  /* 005aea8a MOV dword ptr [ESI + 0x50],EDI */
    {   /* 005aea8d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aea92u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aea8du; recomp_jump(c, 0x5aea92u); return;
}
__attribute__((noinline)) void fn_005aea92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005aea92 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005aea95 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aea97 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aea9c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeaa1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aea9cu; recomp_jump(c, 0x5aeaa1u); return;
}
__attribute__((noinline)) void fn_005aeaa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005aeaa1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005aeaa4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeaa6 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeaab CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeab0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aeaabu; recomp_jump(c, 0x5aeab0u); return;
}
__attribute__((noinline)) void fn_005aeab0(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005aeab0 FILD dword ptr [ESP + 0x10] */
    {   /* 005aeab4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005aeab5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005aeab8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005aeabb PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeac0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeac5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aeac0u; recomp_jump(c, 0x5aeac5u); return;
}
__attribute__((noinline)) void fn_005aeac5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005aeac5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005aeac8 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeacd PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aead2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aead7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aead2u; recomp_jump(c, 0x5aead7u); return;
}
__attribute__((noinline)) void fn_005aead7(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(c->r[3]));  /* 005aead7 FILD dword ptr [EBX] */
    {   /* 005aead9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005aeada MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005aeadd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005aeae0 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeae5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeaeau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aeae5u; recomp_jump(c, 0x5aeaeau); return;
}
__attribute__((noinline)) void fn_005aeaea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005aeaea MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005aeaed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeaef PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeaf4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeaf9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aeaf4u; recomp_jump(c, 0x5aeaf9u); return;
}
__attribute__((noinline)) void fn_005aeaf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005aeaf9 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005aeaff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb00 CALL 0x5d5280 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb05u);
        recomp_call(c, 0x5d5280u);
    }
    c->eip = 0x5aeb00u; recomp_jump(c, 0x5aeb05u); return;
}
__attribute__((noinline)) void fn_005aeb05(X86 *RECOMP_CTX c) {
    {   /* 005aeb05 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005aeb0b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb10u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5aeb0bu; recomp_jump(c, 0x5aeb10u); return;
}
__attribute__((noinline)) void fn_005aeb10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005aeb10 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005aeb16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 005aeb17 MOV EBX,EAX */
    {   /* 005aeb19 CALL 0x5d5230 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb1eu);
        recomp_call(c, 0x5d5230u);
    }
    c->eip = 0x5aeb19u; recomp_jump(c, 0x5aeb1eu); return;
}
__attribute__((noinline)) void fn_005aeb1e(X86 *RECOMP_CTX c) {
    {   /* 005aeb1e FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005aeb24 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb29u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5aeb24u; recomp_jump(c, 0x5aeb29u); return;
}
__attribute__((noinline)) void fn_005aeb29(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 005aeb29 MOV EDX,dword ptr [0xad51d4] */
    c->r[5] = c->r[0];  /* 005aeb2f MOV EBP,EAX */
    c->r[0] = rd32((c->r[2] + 0x11cu));  /* 005aeb31 MOV EAX,dword ptr [EDX + 0x11c] */
    {   /* 005aeb37 SUB EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aeb39 ADD EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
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
    {   /* 005aeb3b CMP EBX,0x64 */
        uint32_t a_ = c->r[3], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5aeb3eu; recomp_jump(c, 0x5aeb45u); return; }  /* 005aeb3e JGE 0x5aeb45 */
    c->eip = 0x5aeb3eu; recomp_jump(c, 0x5aeb40u); return;
}
__attribute__((noinline)) void fn_005aeb40(X86 *RECOMP_CTX c) {
    c->r[3] = 0x64u;  /* 005aeb40 MOV EBX,0x64 */
    c->eip = 0x5aeb40u; recomp_jump(c, 0x5aeb45u); return;
}
__attribute__((noinline)) void fn_005aeb45(X86 *RECOMP_CTX c) {
    {   /* 005aeb45 CMP EBP,0x64 */
        uint32_t a_ = c->r[5], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5aeb48u; recomp_jump(c, 0x5aeb4fu); return; }  /* 005aeb48 JLE 0x5aeb4f */
    c->eip = 0x5aeb48u; recomp_jump(c, 0x5aeb4au); return;
}
__attribute__((noinline)) void fn_005aeb4a(X86 *RECOMP_CTX c) {
    c->r[5] = 0x64u;  /* 005aeb4a MOV EBP,0x64 */
    c->eip = 0x5aeb4au; recomp_jump(c, 0x5aeb4fu); return;
}
__attribute__((noinline)) void fn_005aeb4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005aeb4f MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005aeb52 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb57 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb5cu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5aeb57u; recomp_jump(c, 0x5aeb5cu); return;
}
__attribute__((noinline)) void fn_005aeb5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005aeb5c MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005aeb5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb61 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb66 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb6bu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5aeb66u; recomp_jump(c, 0x5aeb6bu); return;
}
__attribute__((noinline)) void fn_005aeb6b(X86 *RECOMP_CTX c) {
    {   /* 005aeb6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 005aeb6c LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 005aeb70 PUSH 0xa29620 */
        uint32_t v_ = 0xa29620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb76 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb7bu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5aeb76u; recomp_jump(c, 0x5aeb7bu); return;
}
__attribute__((noinline)) void fn_005aeb7b(X86 *RECOMP_CTX c) {
    {   /* 005aeb7b ADD ESP,0x14 */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 005aeb7e LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005aeb82 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005aeb83 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005aeb86 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb8b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb90u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5aeb8bu; recomp_jump(c, 0x5aeb90u); return;
}
__attribute__((noinline)) void fn_005aeb90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005aeb90 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005aeb93 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeb98 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeb9du);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5aeb98u; recomp_jump(c, 0x5aeb9du); return;
}
__attribute__((noinline)) void fn_005aeb9d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005aeb9d MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005aeba0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeba1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeba2 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeba7 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aebacu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5aeba7u; recomp_jump(c, 0x5aebacu); return;
}
__attribute__((noinline)) void fn_005aebac(X86 *RECOMP_CTX c) {
    {   /* 005aebac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 005aebad LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 005aebb1 PUSH 0xa29620 */
        uint32_t v_ = 0xa29620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebb6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebb7 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aebbcu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5aebb7u; recomp_jump(c, 0x5aebbcu); return;
}
__attribute__((noinline)) void fn_005aebbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005aebbc MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005aebbf ADD ESP,0x14 */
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
    c->r[0] = (c->r[4] + 0x18u);  /* 005aebc2 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005aebc6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebc7 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebcc CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aebd1u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5aebccu; recomp_jump(c, 0x5aebd1u); return;
}
__attribute__((noinline)) void fn_005aebd1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005aebd1 MOV EDX,dword ptr [EDI] */
    {   /* 005aebd3 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aebd5 MOV ECX,EDI */
    {   /* 005aebd7 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5aebddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aebd7u; recomp_jump(c, 0x5aebddu); return;
}
__attribute__((noinline)) void fn_005aebdd(X86 *RECOMP_CTX c) {
    {   /* 005aebdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebde CALL 0x55e0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aebe3u);
        recomp_call(c, 0x55e0c0u);
    }
    c->eip = 0x5aebdeu; recomp_jump(c, 0x5aebe3u); return;
}
__attribute__((noinline)) void fn_005aebe3(X86 *RECOMP_CTX c) {
    {   /* 005aebe3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebe4 CALL 0x55e100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aebe9u);
        recomp_call(c, 0x55e100u);
    }
    c->eip = 0x5aebe4u; recomp_jump(c, 0x5aebe9u); return;
}
__attribute__((noinline)) void fn_005aebe9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005aebe9 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005aebec ADD ESP,0x8 */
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
    {   /* 005aebef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebf0 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aebf5 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aebfau);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5aebf5u; recomp_jump(c, 0x5aebfau); return;
}
__attribute__((noinline)) void fn_005aebfa(X86 *RECOMP_CTX c) {
    {   /* 005aebfa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005aebfb LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005aebff PUSH 0x9ee53c */
        uint32_t v_ = 0x9ee53cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec05 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec0au);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5aec05u; recomp_jump(c, 0x5aec0au); return;
}
__attribute__((noinline)) void fn_005aec0a(X86 *RECOMP_CTX c) {
    {   /* 005aec0a ADD ESP,0x10 */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 005aec0d LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005aec11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005aec12 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005aec15 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec1a CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec1fu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5aec1au; recomp_jump(c, 0x5aec1fu); return;
}
__attribute__((noinline)) void fn_005aec1f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005aec1f MOV ECX,EDI */
    {   /* 005aec21 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec26u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5aec21u; recomp_jump(c, 0x5aec26u); return;
}
__attribute__((noinline)) void fn_005aec26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005aec26 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005aec29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec2a PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec2f CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec34u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5aec2fu; recomp_jump(c, 0x5aec34u); return;
}
__attribute__((noinline)) void fn_005aec34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005aec34 MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[7]);  /* 005aec39 MOV EDX,dword ptr [EDI] */
    {   /* 005aec3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aec3c MOV ECX,EDI */
    {   /* 005aec3e CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5aec44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aec3eu; recomp_jump(c, 0x5aec44u); return;
}
__attribute__((noinline)) void fn_005aec44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005aec44 MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005aec47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec48 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec4d CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec52u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5aec4du; recomp_jump(c, 0x5aec52u); return;
}
__attribute__((noinline)) void fn_005aec52(X86 *RECOMP_CTX c) {
    {   /* 005aec52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec53 PUSH 0x9f6ce4 */
        uint32_t v_ = 0x9f6ce4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 005aec58 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 005aec5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec5d CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec62u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5aec5du; recomp_jump(c, 0x5aec62u); return;
}
__attribute__((noinline)) void fn_005aec62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005aec62 MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005aec65 ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x18u);  /* 005aec68 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005aec6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec6d PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec72 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec77u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5aec72u; recomp_jump(c, 0x5aec77u); return;
}
__attribute__((noinline)) void fn_005aec77(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005aec77 MOV ECX,ESI */
    {   /* 005aec79 CALL 0x5ae710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec7eu);
        recomp_call(c, 0x5ae710u);
    }
    c->eip = 0x5aec79u; recomp_jump(c, 0x5aec7eu); return;
}
__attribute__((noinline)) void fn_005aec7e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005aec7e MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005aec82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aec84 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec89u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5aec84u; recomp_jump(c, 0x5aec89u); return;
}
__attribute__((noinline)) void fn_005aec89(X86 *RECOMP_CTX c) {
    {   /* 005aec89 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005aec8a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005aec8b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005aec8c MOV AL,0x1 */
    {   /* 005aec8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 005aec8f MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 005aec96 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5aec9bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5aec96u; recomp_jump(c, 0x5aec9bu); return;
}
__attribute__((noinline)) void fn_005aec9b(X86 *RECOMP_CTX c) {
    {   /* 005aec9b ADD ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aeca1 RET */
}
__attribute__((noinline)) void fn_005aeca2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005aeca2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005aeca5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aeca7u; recomp_jump(c, 0x5aecb1u); return; }  /* 005aeca7 JE 0x5aecb1 */
    c->eip = 0x5aeca7u; recomp_jump(c, 0x5aeca9u); return;
}
__attribute__((noinline)) void fn_005aeca9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005aeca9 MOV EAX,dword ptr [ESI] */
    {   /* 005aecab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005aecad MOV ECX,ESI */
    {   /* 005aecaf CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5aecb1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aecafu; recomp_jump(c, 0x5aecb1u); return;
}
__attribute__((noinline)) void fn_005aecb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x13cu));  /* 005aecb1 MOV ECX,dword ptr [ESP + 0x13c] */
    {   /* 005aecb8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005aecb9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aecbb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005aecbc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5aecc1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5aecbcu; recomp_jump(c, 0x5aecc1u); return;
}
__attribute__((noinline)) void fn_005aecc1(X86 *RECOMP_CTX c) {
    {   /* 005aecc1 ADD ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aecc7 RET */
}
__attribute__((noinline)) void fn_005aecd0(X86 *RECOMP_CTX c) {
    {   /* 005aecd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005aecd1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005aecd3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005aecd6 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aecdb CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aece0u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aecdbu; recomp_jump(c, 0x5aece0u); return;
}
__attribute__((noinline)) void fn_005aece0(X86 *RECOMP_CTX c) {
    {   /* 005aece0 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aece5u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5aece0u; recomp_jump(c, 0x5aece5u); return;
}
__attribute__((noinline)) void fn_005aece5(X86 *RECOMP_CTX c) {
    {   /* 005aece5 CMP dword ptr [0xae30c4],EAX */
        uint32_t ad_ = 0xae30c4u;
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
    if (c->eflags_zf) { c->eip = 0x5aecebu; recomp_jump(c, 0x5aecfau); return; }  /* 005aeceb JE 0x5aecfa */
    c->eip = 0x5aecebu; recomp_jump(c, 0x5aecedu); return;
}
__attribute__((noinline)) void fn_005aeced(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005aeced MOV ECX,ESI */
    wr32(0xae30c4u, (uint32_t)(c->r[0]));  /* 005aecef MOV dword ptr [0xae30c4],EAX */
    {   /* 005aecf4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5aecf5u; recomp_jump(c, 0x5ae710u); return;  /* 005aecf5 JMP 0x5ae710 */
}
__attribute__((noinline)) void fn_005aecfa(X86 *RECOMP_CTX c) {
    {   /* 005aecfa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aecfb RET */
}
__attribute__((noinline)) void fn_005aed00(X86 *RECOMP_CTX c) {
    {   /* 005aed00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005aed01 MOV ESI,ECX */
    {   /* 005aed03 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aed08u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5aed03u; recomp_jump(c, 0x5aed08u); return;
}
__attribute__((noinline)) void fn_005aed08(X86 *RECOMP_CTX c) {
    {   /* 005aed08 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005aed0a MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005aed0d MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005aed10 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005aed13 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005aed16 MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005aed19 MOV dword ptr [ESI + 0x28],EAX */
    wr32(c->r[6], (uint32_t)(0xa29694u));  /* 005aed1c MOV dword ptr [ESI],0xa29694 */
    c->r[0] = c->r[6];  /* 005aed22 MOV EAX,ESI */
    {   /* 005aed24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aed25 RET */
}
__attribute__((noinline)) void fn_005aed30(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3f7u;  /* 005aed30 MOV EAX,0x3f7 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aed35 RET */
}
__attribute__((noinline)) void fn_005aed40(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa29694u));  /* 005aed40 MOV dword ptr [ECX],0xa29694 */
    c->eip = 0x5aed46u; recomp_jump(c, 0x578930u); return;  /* 005aed46 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005aed50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005aed50 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005aed54 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5aed57u; recomp_jump(c, 0x5aed63u); return; }  /* 005aed57 JNE 0x5aed63 */
    c->eip = 0x5aed57u; recomp_jump(c, 0x5aed59u); return;
}
__attribute__((noinline)) void fn_005aed59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005aed59 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005aed5d MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aed60 RET 0x8 */
}
__attribute__((noinline)) void fn_005aed63(X86 *RECOMP_CTX c) {
    {   /* 005aed63 CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x5aed66u; recomp_jump(c, 0x5aed72u); return; }  /* 005aed66 JNE 0x5aed72 */
    c->eip = 0x5aed66u; recomp_jump(c, 0x5aed68u); return;
}
__attribute__((noinline)) void fn_005aed68(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005aed68 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005aed6c MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aed6f RET 0x8 */
}
__attribute__((noinline)) void fn_005aed72(X86 *RECOMP_CTX c) {
    {   /* 005aed72 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5aed75u; recomp_jump(c, 0x5aed81u); return; }  /* 005aed75 JNE 0x5aed81 */
    c->eip = 0x5aed75u; recomp_jump(c, 0x5aed77u); return;
}
__attribute__((noinline)) void fn_005aed77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005aed77 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005aed7b MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aed7e RET 0x8 */
}
__attribute__((noinline)) void fn_005aed81(X86 *RECOMP_CTX c) {
    {   /* 005aed81 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5aed84u; recomp_jump(c, 0x5aed90u); return; }  /* 005aed84 JNE 0x5aed90 */
    c->eip = 0x5aed84u; recomp_jump(c, 0x5aed86u); return;
}
__attribute__((noinline)) void fn_005aed86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005aed86 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005aed8a MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aed8d RET 0x8 */
}
__attribute__((noinline)) void fn_005aed90(X86 *RECOMP_CTX c) {
    {   /* 005aed90 CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x5aed93u; recomp_jump(c, 0x5aed9fu); return; }  /* 005aed93 JNE 0x5aed9f */
    c->eip = 0x5aed93u; recomp_jump(c, 0x5aed95u); return;
}
__attribute__((noinline)) void fn_005aed95(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005aed95 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 005aed99 MOV dword ptr [ECX + 0x38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aed9c RET 0x8 */
}
__attribute__((noinline)) void fn_005aed9f(X86 *RECOMP_CTX c) {
    {   /* 005aed9f CMP EAX,0x9 */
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
    if (!c->eflags_zf) { c->eip = 0x5aeda2u; recomp_jump(c, 0x5aedabu); return; }  /* 005aeda2 JNE 0x5aedab */
    c->eip = 0x5aeda2u; recomp_jump(c, 0x5aeda4u); return;
}
__attribute__((noinline)) void fn_005aeda4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005aeda4 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[2]));  /* 005aeda8 MOV dword ptr [ECX + 0x3c],EDX */
    c->eip = 0x5aeda8u; recomp_jump(c, 0x5aedabu); return;
}
__attribute__((noinline)) void fn_005aedab(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aedab RET 0x8 */
}
__attribute__((noinline)) void fn_005aedb0(X86 *RECOMP_CTX c) {
    {   /* 005aedb0 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aedb5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aedbau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5aedb5u; recomp_jump(c, 0x5aedbau); return;
}
__attribute__((noinline)) void fn_005aedba(X86 *RECOMP_CTX c) {
    {   /* 005aedba ADD ESP,0x4 */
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
    {   /* 005aedbd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aedbfu; recomp_jump(c, 0x5aedd3u); return; }  /* 005aedbf JE 0x5aedd3 */
    c->eip = 0x5aedbfu; recomp_jump(c, 0x5aedc1u); return;
}
__attribute__((noinline)) void fn_005aedc1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005aedc1 MOV ECX,EAX */
    {   /* 005aedc3 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aedc8u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5aedc3u; recomp_jump(c, 0x5aedc8u); return;
}
__attribute__((noinline)) void fn_005aedc8(X86 *RECOMP_CTX c) {
    {   /* 005aedc8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aedcau; recomp_jump(c, 0x5aedd3u); return; }  /* 005aedca JE 0x5aedd3 */
    c->eip = 0x5aedcau; recomp_jump(c, 0x5aedccu); return;
}
__attribute__((noinline)) void fn_005aedcc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005aedcc MOV ECX,EAX */
    c->eip = 0x5aedceu; recomp_jump(c, 0x577af0u); return;  /* 005aedce JMP 0x577af0 */
}
__attribute__((noinline)) void fn_005aedd3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aedd3 RET */
}
__attribute__((noinline)) void fn_005aede0(X86 *RECOMP_CTX c) {
    {   /* 005aede0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005aede1 MOV ESI,ECX */
    {   /* 005aede3 CALL 0x5aed40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aede8u);
        recomp_call(c, 0x5aed40u);
    }
    c->eip = 0x5aede3u; recomp_jump(c, 0x5aede8u); return;
}
__attribute__((noinline)) void fn_005aede8(X86 *RECOMP_CTX c) {
    {   /* 005aede8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aededu; recomp_jump(c, 0x5aedf8u); return; }  /* 005aeded JE 0x5aedf8 */
    c->eip = 0x5aededu; recomp_jump(c, 0x5aedefu); return;
}
__attribute__((noinline)) void fn_005aedef(X86 *RECOMP_CTX c) {
    {   /* 005aedef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aedf0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aedf5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5aedf0u; recomp_jump(c, 0x5aedf5u); return;
}
__attribute__((noinline)) void fn_005aedf5(X86 *RECOMP_CTX c) {
    {   /* 005aedf5 ADD ESP,0x4 */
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
    c->eip = 0x5aedf5u; recomp_jump(c, 0x5aedf8u); return;
}
__attribute__((noinline)) void fn_005aedf8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005aedf8 MOV EAX,ESI */
    {   /* 005aedfa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005aedfb RET 0x4 */
}
__attribute__((noinline)) void fn_005aee00(X86 *RECOMP_CTX c) {
    {   /* 005aee00 SUB ESP,0x8 */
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
    {   /* 005aee03 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee08 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee0du);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5aee08u; recomp_jump(c, 0x5aee0du); return;
}
__attribute__((noinline)) void fn_005aee0d(X86 *RECOMP_CTX c) {
    {   /* 005aee0d ADD ESP,0x4 */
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
    {   /* 005aee10 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aee12u; recomp_jump(c, 0x5aee1cu); return; }  /* 005aee12 JE 0x5aee1c */
    c->eip = 0x5aee12u; recomp_jump(c, 0x5aee14u); return;
}
__attribute__((noinline)) void fn_005aee14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005aee14 MOV EDX,dword ptr [EAX] */
    {   /* 005aee16 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005aee18 MOV ECX,EAX */
    {   /* 005aee1a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5aee1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aee1au; recomp_jump(c, 0x5aee1cu); return;
}
__attribute__((noinline)) void fn_005aee1c(X86 *RECOMP_CTX c) {
    {   /* 005aee1c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee1e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee1f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee23 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee28u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5aee23u; recomp_jump(c, 0x5aee28u); return;
}
__attribute__((noinline)) void fn_005aee28(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005aee28 MOV ESI,EAX */
    {   /* 005aee2a ADD ESP,0x8 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 005aee2d MOV dword ptr [ESP + 0xc],ESI */
    {   /* 005aee31 CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee36u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5aee31u; recomp_jump(c, 0x5aee36u); return;
}
__attribute__((noinline)) void fn_005aee36(X86 *RECOMP_CTX c) {
    {   /* 005aee36 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005aee3a MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005aee3d PUSH 0xa25d84 */
        uint32_t v_ = 0xa25d84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee42 CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee47u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5aee42u; recomp_jump(c, 0x5aee47u); return;
}
__attribute__((noinline)) void fn_005aee47(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005aee47 MOV EBP,EAX */
    c->r[1] = c->r[5];  /* 005aee49 MOV ECX,EBP */
    {   /* 005aee4b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee50u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5aee4bu; recomp_jump(c, 0x5aee50u); return;
}
__attribute__((noinline)) void fn_005aee50(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005aee50 MOV EDI,EAX */
    {   /* 005aee52 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aee54u; recomp_jump(c, 0x5aefa0u); return; }  /* 005aee54 JE 0x5aefa0 */
    c->eip = 0x5aee54u; recomp_jump(c, 0x5aee5au); return;
}
__attribute__((noinline)) void fn_005aee5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005aee5a MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005aee5c MOV ECX,EDI */
    {   /* 005aee5e CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5aee61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aee5eu; recomp_jump(c, 0x5aee61u); return;
}
__attribute__((noinline)) void fn_005aee61(X86 *RECOMP_CTX c) {
    {   /* 005aee61 CMP EAX,0x3f7 */
        uint32_t a_ = c->r[0], b_ = 0x3f7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5aee66u; recomp_jump(c, 0x5aef91u); return; }  /* 005aee66 JNE 0x5aef91 */
    c->eip = 0x5aee66u; recomp_jump(c, 0x5aee6cu); return;
}
__attribute__((noinline)) void fn_005aee6c(X86 *RECOMP_CTX c) {
    {   /* 005aee6c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee6e PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee73 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee7a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee7b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee80u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5aee7bu; recomp_jump(c, 0x5aee80u); return;
}
__attribute__((noinline)) void fn_005aee80(X86 *RECOMP_CTX c) {
    {   /* 005aee80 ADD ESP,0x14 */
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
    {   /* 005aee83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aee84 MOV ECX,EDI */
    {   /* 005aee86 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee8bu);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5aee86u; recomp_jump(c, 0x5aee8bu); return;
}
__attribute__((noinline)) void fn_005aee8b(X86 *RECOMP_CTX c) {
    {   /* 005aee8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee8d PUSH 0xabf82c */
        uint32_t v_ = 0xabf82cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee92 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee97 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee99 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aee9a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5aee9fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5aee9au; recomp_jump(c, 0x5aee9fu); return;
}
__attribute__((noinline)) void fn_005aee9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 005aee9f MOV ECX,dword ptr [EAX + 0x28] */
    {   /* 005aeea2 ADD ESP,0x14 */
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
    {   /* 005aeea5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aeea7u; recomp_jump(c, 0x5aeeccu); return; }  /* 005aeea7 JE 0x5aeecc */
    c->eip = 0x5aeea7u; recomp_jump(c, 0x5aeea9u); return;
}
__attribute__((noinline)) void fn_005aeea9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x2cu));  /* 005aeea9 MOV ECX,dword ptr [EAX + 0x2c] */
    {   /* 005aeeac TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aeeaeu; recomp_jump(c, 0x5aeeccu); return; }  /* 005aeeae JE 0x5aeecc */
    c->eip = 0x5aeeaeu; recomp_jump(c, 0x5aeeb0u); return;
}
__attribute__((noinline)) void fn_005aeeb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x30u));  /* 005aeeb0 MOV ECX,dword ptr [EAX + 0x30] */
    {   /* 005aeeb3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aeeb5u; recomp_jump(c, 0x5aeeccu); return; }  /* 005aeeb5 JE 0x5aeecc */
    c->eip = 0x5aeeb5u; recomp_jump(c, 0x5aeeb7u); return;
}
__attribute__((noinline)) void fn_005aeeb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x34u));  /* 005aeeb7 MOV ECX,dword ptr [EAX + 0x34] */
    {   /* 005aeeba TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aeebcu; recomp_jump(c, 0x5aeeccu); return; }  /* 005aeebc JE 0x5aeecc */
    c->eip = 0x5aeebcu; recomp_jump(c, 0x5aeebeu); return;
}
__attribute__((noinline)) void fn_005aeebe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x38u));  /* 005aeebe MOV ECX,dword ptr [EAX + 0x38] */
    {   /* 005aeec1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aeec3u; recomp_jump(c, 0x5aeeccu); return; }  /* 005aeec3 JE 0x5aeecc */
    c->eip = 0x5aeec3u; recomp_jump(c, 0x5aeec5u); return;
}
__attribute__((noinline)) void fn_005aeec5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 005aeec5 MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 005aeec8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5aeecau; recomp_jump(c, 0x5aeee2u); return; }  /* 005aeeca JNE 0x5aeee2 */
    c->eip = 0x5aeecau; recomp_jump(c, 0x5aeeccu); return;
}
__attribute__((noinline)) void fn_005aeecc(X86 *RECOMP_CTX c) {
    {   /* 005aeecc PUSH 0xa296d0 */
        uint32_t v_ = 0xa296d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aeed1 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeed6u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5aeed1u; recomp_jump(c, 0x5aeed6u); return;
}
__attribute__((noinline)) void fn_005aeed6(X86 *RECOMP_CTX c) {
    {   /* 005aeed6 ADD ESP,0x4 */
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
    {   /* 005aeed9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005aeeda POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005aeedb XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aeedd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005aeede ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aeee1 RET */
}
__attribute__((noinline)) void fn_005aeee2(X86 *RECOMP_CTX c) {
    {   /* 005aeee2 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005aeee7 MOV ECX,EBP */
    {   /* 005aeee9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeeeeu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aeee9u; recomp_jump(c, 0x5aeeeeu); return;
}
__attribute__((noinline)) void fn_005aeeee(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005aeeee FLD float ptr [0xa25b74] */
    {   /* 005aeef4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005aeef6 FNSTSW AX */
    {   /* 005aeef8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5aeefbu; recomp_jump(c, 0x5aef18u); return; }  /* 005aeefb JNP 0x5aef18 */
    c->eip = 0x5aeefbu; recomp_jump(c, 0x5aeefdu); return;
}
__attribute__((noinline)) void fn_005aeefd(X86 *RECOMP_CTX c) {
    {   /* 005aeefd PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005aef02 MOV ECX,EBP */
    {   /* 005aef04 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aef09u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5aef04u; recomp_jump(c, 0x5aef09u); return;
}
__attribute__((noinline)) void fn_005aef09(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005aef09 FLD float ptr [0xa25b78] */
    {   /* 005aef0f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005aef11 FNSTSW AX */
    {   /* 005aef13 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5aef16u; recomp_jump(c, 0x5aef29u); return; }  /* 005aef16 JP 0x5aef29 */
    c->eip = 0x5aef16u; recomp_jump(c, 0x5aef18u); return;
}
__attribute__((noinline)) void fn_005aef18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005aef18 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005aef1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aef1d PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005aef22 MOV ECX,EBP */
    {   /* 005aef24 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aef29u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aef24u; recomp_jump(c, 0x5aef29u); return;
}
__attribute__((noinline)) void fn_005aef29(X86 *RECOMP_CTX c) {
    {   /* 005aef29 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aef2a XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aef2c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 005aef2e MOV EDI,EDI */
    c->eip = 0x5aef2eu; recomp_jump(c, 0x5aef30u); return;
}
__attribute__((noinline)) void fn_005aef30(X86 *RECOMP_CTX c) {
    {   /* 005aef30 CMP ESI,0xa */
        uint32_t a_ = c->r[6], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5aef33u; recomp_jump(c, 0x5aef5eu); return; }  /* 005aef33 JGE 0x5aef5e */
    c->eip = 0x5aef33u; recomp_jump(c, 0x5aef35u); return;
}
__attribute__((noinline)) void fn_005aef35(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005aef35 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005aef39 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aef3a CALL 0x5708a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aef3fu);
        recomp_call(c, 0x5708a0u);
    }
    c->eip = 0x5aef3au; recomp_jump(c, 0x5aef3fu); return;
}
__attribute__((noinline)) void fn_005aef3f(X86 *RECOMP_CTX c) {
    {   /* 005aef3f CMP EAX,0x3f7 */
        uint32_t a_ = c->r[0], b_ = 0x3f7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aef44u; recomp_jump(c, 0x5aef5eu); return; }  /* 005aef44 JE 0x5aef5e */
    c->eip = 0x5aef44u; recomp_jump(c, 0x5aef46u); return;
}
__attribute__((noinline)) void fn_005aef46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005aef46 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005aef4a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aef4b CALL 0x5708a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aef50u);
        recomp_call(c, 0x5708a0u);
    }
    c->eip = 0x5aef4bu; recomp_jump(c, 0x5aef50u); return;
}
__attribute__((noinline)) void fn_005aef50(X86 *RECOMP_CTX c) {
    {   /* 005aef50 CMP EAX,0x3f5 */
        uint32_t a_ = c->r[0], b_ = 0x3f5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5aef55u; recomp_jump(c, 0x5aef59u); return; }  /* 005aef55 JNE 0x5aef59 */
    c->eip = 0x5aef55u; recomp_jump(c, 0x5aef57u); return;
}
__attribute__((noinline)) void fn_005aef57(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005aef57 MOV BL,0x1 */
    c->eip = 0x5aef57u; recomp_jump(c, 0x5aef59u); return;
}
__attribute__((noinline)) void fn_005aef59(X86 *RECOMP_CTX c) {
    {   /* 005aef59 INC ESI */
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
    {   /* 005aef5a TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aef5cu; recomp_jump(c, 0x5aef30u); return; }  /* 005aef5c JE 0x5aef30 */
    c->eip = 0x5aef5cu; recomp_jump(c, 0x5aef5eu); return;
}
__attribute__((noinline)) void fn_005aef5e(X86 *RECOMP_CTX c) {
    {   /* 005aef5e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aef60 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005aef62 SETNE DL */
    {   /* 005aef65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005aef66 MOV ECX,EBP */
    {   /* 005aef68 INC EDX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005aef69 MOV dword ptr [ESP + 0x18],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005aef6d FILD dword ptr [ESP + 0x18] */
    {   /* 005aef71 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005aef74 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aef79 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aef7eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aef79u; recomp_jump(c, 0x5aef7eu); return;
}
__attribute__((noinline)) void fn_005aef7e(X86 *RECOMP_CTX c) {
    {   /* 005aef7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aef80 MOV ECX,EDI */
    {   /* 005aef82 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aef87u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5aef82u; recomp_jump(c, 0x5aef87u); return;
}
__attribute__((noinline)) void fn_005aef87(X86 *RECOMP_CTX c) {
    {   /* 005aef87 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005aef88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005aef89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005aef8a MOV AL,0x1 */
    {   /* 005aef8c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005aef8d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aef90 RET */
}
__attribute__((noinline)) void fn_005aef91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 005aef91 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 005aef94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aef96u; recomp_jump(c, 0x5aefa0u); return; }  /* 005aef96 JE 0x5aefa0 */
    c->eip = 0x5aef96u; recomp_jump(c, 0x5aef98u); return;
}
__attribute__((noinline)) void fn_005aef98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005aef98 MOV EAX,dword ptr [EDI] */
    {   /* 005aef9a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005aef9c MOV ECX,EDI */
    {   /* 005aef9e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5aefa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5aef9eu; recomp_jump(c, 0x5aefa0u); return;
}
__attribute__((noinline)) void fn_005aefa0(X86 *RECOMP_CTX c) {
    {   /* 005aefa0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005aefa1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005aefa2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005aefa4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005aefa5 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005aefa8 RET */
}
__attribute__((noinline)) void fn_005aefb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005aefb0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005aefb4 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5aefb7u; recomp_jump(c, 0x5aeffdu); return; }  /* 005aefb7 JNE 0x5aeffd */
    c->eip = 0x5aefb7u; recomp_jump(c, 0x5aefb9u); return;
}
__attribute__((noinline)) void fn_005aefb9(X86 *RECOMP_CTX c) {
    {   /* 005aefb9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aefba PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aefbf CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aefc4u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5aefbfu; recomp_jump(c, 0x5aefc4u); return;
}
__attribute__((noinline)) void fn_005aefc4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005aefc4 MOV ESI,EAX */
    {   /* 005aefc6 ADD ESP,0x4 */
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
    {   /* 005aefc9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aefcbu; recomp_jump(c, 0x5aeff4u); return; }  /* 005aefcb JE 0x5aeff4 */
    c->eip = 0x5aefcbu; recomp_jump(c, 0x5aefcdu); return;
}
__attribute__((noinline)) void fn_005aefcd(X86 *RECOMP_CTX c) {
    {   /* 005aefcd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005aefce MOV ECX,ESI */
    {   /* 005aefd0 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aefd5u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5aefd0u; recomp_jump(c, 0x5aefd5u); return;
}
__attribute__((noinline)) void fn_005aefd5(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005aefd5 MOV EDI,EAX */
    {   /* 005aefd7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5aefd9u; recomp_jump(c, 0x5aeff3u); return; }  /* 005aefd9 JE 0x5aeff3 */
    c->eip = 0x5aefd9u; recomp_jump(c, 0x5aefdbu); return;
}
__attribute__((noinline)) void fn_005aefdb(X86 *RECOMP_CTX c) {
    {   /* 005aefdb PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005aefe0 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005aefe5 MOV ECX,ESI */
    {   /* 005aefe7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aefecu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5aefe7u; recomp_jump(c, 0x5aefecu); return;
}
__attribute__((noinline)) void fn_005aefec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005aefec MOV ECX,EDI */
    {   /* 005aefee CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeff3u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5aefeeu; recomp_jump(c, 0x5aeff3u); return;
}
__attribute__((noinline)) void fn_005aeff3(X86 *RECOMP_CTX c) {
    {   /* 005aeff3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5aeff3u; recomp_jump(c, 0x5aeff4u); return;
}
__attribute__((noinline)) void fn_005aeff4(X86 *RECOMP_CTX c) {
    {   /* 005aeff4 CALL 0x5af3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5aeff9u);
        recomp_call(c, 0x5af3b0u);
    }
    c->eip = 0x5aeff4u; recomp_jump(c, 0x5aeff9u); return;
}
__attribute__((noinline)) void fn_005aeff9(X86 *RECOMP_CTX c) {
    {   /* 005aeff9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005aeffa RET 0x8 */
}
__attribute__((noinline)) void fn_005aeffd(X86 *RECOMP_CTX c) {
    {   /* 005aeffd CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x5af000u; recomp_jump(c, 0x5af02du); return; }  /* 005af000 JNE 0x5af02d */
    c->eip = 0x5af000u; recomp_jump(c, 0x5af002u); return;
}
__attribute__((noinline)) void fn_005af002(X86 *RECOMP_CTX c) {
    {   /* 005af002 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af007 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af00cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af007u; recomp_jump(c, 0x5af00cu); return;
}
__attribute__((noinline)) void fn_005af00c(X86 *RECOMP_CTX c) {
    {   /* 005af00c ADD ESP,0x4 */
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
    {   /* 005af00f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af011u; recomp_jump(c, 0x5af025u); return; }  /* 005af011 JE 0x5af025 */
    c->eip = 0x5af011u; recomp_jump(c, 0x5af013u); return;
}
__attribute__((noinline)) void fn_005af013(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af013 MOV ECX,EAX */
    {   /* 005af015 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af01au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af015u; recomp_jump(c, 0x5af01au); return;
}
__attribute__((noinline)) void fn_005af01a(X86 *RECOMP_CTX c) {
    {   /* 005af01a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af01cu; recomp_jump(c, 0x5af025u); return; }  /* 005af01c JE 0x5af025 */
    c->eip = 0x5af01cu; recomp_jump(c, 0x5af01eu); return;
}
__attribute__((noinline)) void fn_005af01e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af01e MOV ECX,EAX */
    {   /* 005af020 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af025u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5af020u; recomp_jump(c, 0x5af025u); return;
}
__attribute__((noinline)) void fn_005af025(X86 *RECOMP_CTX c) {
    {   /* 005af025 CALL 0x595ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af02au);
        recomp_call(c, 0x595ed0u);
    }
    c->eip = 0x5af025u; recomp_jump(c, 0x5af02au); return;
}
__attribute__((noinline)) void fn_005af02a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af02a RET 0x8 */
}
__attribute__((noinline)) void fn_005af02d(X86 *RECOMP_CTX c) {
    {   /* 005af02d CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5af030u; recomp_jump(c, 0x5af05du); return; }  /* 005af030 JNE 0x5af05d */
    c->eip = 0x5af030u; recomp_jump(c, 0x5af032u); return;
}
__attribute__((noinline)) void fn_005af032(X86 *RECOMP_CTX c) {
    {   /* 005af032 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af037 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af03cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af037u; recomp_jump(c, 0x5af03cu); return;
}
__attribute__((noinline)) void fn_005af03c(X86 *RECOMP_CTX c) {
    {   /* 005af03c ADD ESP,0x4 */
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
    {   /* 005af03f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af041u; recomp_jump(c, 0x5af055u); return; }  /* 005af041 JE 0x5af055 */
    c->eip = 0x5af041u; recomp_jump(c, 0x5af043u); return;
}
__attribute__((noinline)) void fn_005af043(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af043 MOV ECX,EAX */
    {   /* 005af045 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af04au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af045u; recomp_jump(c, 0x5af04au); return;
}
__attribute__((noinline)) void fn_005af04a(X86 *RECOMP_CTX c) {
    {   /* 005af04a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af04cu; recomp_jump(c, 0x5af055u); return; }  /* 005af04c JE 0x5af055 */
    c->eip = 0x5af04cu; recomp_jump(c, 0x5af04eu); return;
}
__attribute__((noinline)) void fn_005af04e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af04e MOV ECX,EAX */
    {   /* 005af050 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af055u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5af050u; recomp_jump(c, 0x5af055u); return;
}
__attribute__((noinline)) void fn_005af055(X86 *RECOMP_CTX c) {
    {   /* 005af055 CALL 0x5d0750 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af05au);
        recomp_call(c, 0x5d0750u);
    }
    c->eip = 0x5af055u; recomp_jump(c, 0x5af05au); return;
}
__attribute__((noinline)) void fn_005af05a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af05a RET 0x8 */
}
__attribute__((noinline)) void fn_005af05d(X86 *RECOMP_CTX c) {
    {   /* 005af05d CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5af060u; recomp_jump(c, 0x5af08du); return; }  /* 005af060 JNE 0x5af08d */
    c->eip = 0x5af060u; recomp_jump(c, 0x5af062u); return;
}
__attribute__((noinline)) void fn_005af062(X86 *RECOMP_CTX c) {
    {   /* 005af062 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af067 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af06cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af067u; recomp_jump(c, 0x5af06cu); return;
}
__attribute__((noinline)) void fn_005af06c(X86 *RECOMP_CTX c) {
    {   /* 005af06c ADD ESP,0x4 */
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
    {   /* 005af06f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af071u; recomp_jump(c, 0x5af085u); return; }  /* 005af071 JE 0x5af085 */
    c->eip = 0x5af071u; recomp_jump(c, 0x5af073u); return;
}
__attribute__((noinline)) void fn_005af073(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af073 MOV ECX,EAX */
    {   /* 005af075 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af07au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af075u; recomp_jump(c, 0x5af07au); return;
}
__attribute__((noinline)) void fn_005af07a(X86 *RECOMP_CTX c) {
    {   /* 005af07a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af07cu; recomp_jump(c, 0x5af085u); return; }  /* 005af07c JE 0x5af085 */
    c->eip = 0x5af07cu; recomp_jump(c, 0x5af07eu); return;
}
__attribute__((noinline)) void fn_005af07e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af07e MOV ECX,EAX */
    {   /* 005af080 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af085u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5af080u; recomp_jump(c, 0x5af085u); return;
}
__attribute__((noinline)) void fn_005af085(X86 *RECOMP_CTX c) {
    {   /* 005af085 CALL 0x5882b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af08au);
        recomp_call(c, 0x5882b0u);
    }
    c->eip = 0x5af085u; recomp_jump(c, 0x5af08au); return;
}
__attribute__((noinline)) void fn_005af08a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af08a RET 0x8 */
}
__attribute__((noinline)) void fn_005af08d(X86 *RECOMP_CTX c) {
    {   /* 005af08d CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x5af090u; recomp_jump(c, 0x5af0bau); return; }  /* 005af090 JNE 0x5af0ba */
    c->eip = 0x5af090u; recomp_jump(c, 0x5af092u); return;
}
__attribute__((noinline)) void fn_005af092(X86 *RECOMP_CTX c) {
    {   /* 005af092 PUSH 0x3f7 */
        uint32_t v_ = 0x3f7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af097 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af09cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af097u; recomp_jump(c, 0x5af09cu); return;
}
__attribute__((noinline)) void fn_005af09c(X86 *RECOMP_CTX c) {
    {   /* 005af09c ADD ESP,0x4 */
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
    {   /* 005af09f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af0a1u; recomp_jump(c, 0x5af0b5u); return; }  /* 005af0a1 JE 0x5af0b5 */
    c->eip = 0x5af0a1u; recomp_jump(c, 0x5af0a3u); return;
}
__attribute__((noinline)) void fn_005af0a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af0a3 MOV ECX,EAX */
    {   /* 005af0a5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af0aau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af0a5u; recomp_jump(c, 0x5af0aau); return;
}
__attribute__((noinline)) void fn_005af0aa(X86 *RECOMP_CTX c) {
    {   /* 005af0aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af0acu; recomp_jump(c, 0x5af0b5u); return; }  /* 005af0ac JE 0x5af0b5 */
    c->eip = 0x5af0acu; recomp_jump(c, 0x5af0aeu); return;
}
__attribute__((noinline)) void fn_005af0ae(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af0ae MOV ECX,EAX */
    {   /* 005af0b0 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af0b5u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5af0b0u; recomp_jump(c, 0x5af0b5u); return;
}
__attribute__((noinline)) void fn_005af0b5(X86 *RECOMP_CTX c) {
    {   /* 005af0b5 CALL 0x58e6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af0bau);
        recomp_call(c, 0x58e6e0u);
    }
    c->eip = 0x5af0b5u; recomp_jump(c, 0x5af0bau); return;
}
__attribute__((noinline)) void fn_005af0ba(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af0ba RET 0x8 */
}
__attribute__((noinline)) void fn_005af0c0(X86 *RECOMP_CTX c) {
    {   /* 005af0c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005af0c1 MOV ESI,ECX */
    {   /* 005af0c3 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af0c8u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5af0c3u; recomp_jump(c, 0x5af0c8u); return;
}
__attribute__((noinline)) void fn_005af0c8(X86 *RECOMP_CTX c) {
    {   /* 005af0c8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005af0ca MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005af0cd MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005af0d0 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005af0d3 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005af0d6 MOV dword ptr [ESI + 0x38],EAX */
    wr32(c->r[6], (uint32_t)(0xa2972cu));  /* 005af0d9 MOV dword ptr [ESI],0xa2972c */
    c->r[0] = c->r[6];  /* 005af0df MOV EAX,ESI */
    {   /* 005af0e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af0e2 RET */
}
__attribute__((noinline)) void fn_005af0f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3f5u;  /* 005af0f0 MOV EAX,0x3f5 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af0f5 RET */
}
__attribute__((noinline)) void fn_005af100(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2972cu));  /* 005af100 MOV dword ptr [ECX],0xa2972c */
    c->eip = 0x5af106u; recomp_jump(c, 0x578930u); return;  /* 005af106 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005af110(X86 *RECOMP_CTX c) {
    {   /* 005af110 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af111 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af112 CALL 0x5d0250 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af117u);
        recomp_call(c, 0x5d0250u);
    }
    c->eip = 0x5af112u; recomp_jump(c, 0x5af117u); return;
}
__attribute__((noinline)) void fn_005af117(X86 *RECOMP_CTX c) {
    {   /* 005af117 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af119u; recomp_jump(c, 0x5af1bau); return; }  /* 005af119 JE 0x5af1ba */
    c->eip = 0x5af119u; recomp_jump(c, 0x5af11fu); return;
}
__attribute__((noinline)) void fn_005af11f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 005af11f MOV ECX,dword ptr [0xad51b0] */
    {   /* 005af125 CALL 0x43b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af12au);
        recomp_call(c, 0x43b250u);
    }
    c->eip = 0x5af125u; recomp_jump(c, 0x5af12au); return;
}
__attribute__((noinline)) void fn_005af12a(X86 *RECOMP_CTX c) {
    {   /* 005af12a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af12cu; recomp_jump(c, 0x5af1bau); return; }  /* 005af12c JE 0x5af1ba */
    c->eip = 0x5af12cu; recomp_jump(c, 0x5af132u); return;
}
__attribute__((noinline)) void fn_005af132(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 005af132 MOV ECX,dword ptr [0xad51b0] */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 005af138 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 005af13b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af13du; recomp_jump(c, 0x5af1b0u); return; }  /* 005af13d JNE 0x5af1b0 */
    c->eip = 0x5af13du; recomp_jump(c, 0x5af13fu); return;
}
__attribute__((noinline)) void fn_005af13f(X86 *RECOMP_CTX c) {
    {   /* 005af13f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af141 CALL 0x43b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af146u);
        recomp_call(c, 0x43b250u);
    }
    c->eip = 0x5af141u; recomp_jump(c, 0x5af146u); return;
}
__attribute__((noinline)) void fn_005af146(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af146 MOV ECX,EAX */
    {   /* 005af148 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af14du);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x5af148u; recomp_jump(c, 0x5af14du); return;
}
__attribute__((noinline)) void fn_005af14d(X86 *RECOMP_CTX c) {
    {   /* 005af14d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af14fu; recomp_jump(c, 0x5af1b0u); return; }  /* 005af14f JE 0x5af1b0 */
    c->eip = 0x5af14fu; recomp_jump(c, 0x5af151u); return;
}
__attribute__((noinline)) void fn_005af151(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad5208u)) & 0xffu);  /* 005af151 MOV AL,byte ptr [0xad5208] */
    {   /* 005af156 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af158u; recomp_jump(c, 0x5af1b0u); return; }  /* 005af158 JE 0x5af1b0 */
    c->eip = 0x5af158u; recomp_jump(c, 0x5af15au); return;
}
__attribute__((noinline)) void fn_005af15a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf6c0u);  /* 005af15a MOV EAX,dword ptr [0xadf6c0] */
    {   /* 005af15f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af161 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af163 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af165 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af167 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af168 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af16du);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5af168u; recomp_jump(c, 0x5af16du); return;
}
__attribute__((noinline)) void fn_005af16d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x9eb0bcu);  /* 005af16d MOV ESI,dword ptr [0x9eb0bc] */
    {   /* 005af173 ADD ESP,0x14 */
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
    {   /* 005af176 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x5af178u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af176u; recomp_jump(c, 0x5af178u); return;
}
__attribute__((noinline)) void fn_005af178(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[0] + 0x3e8u);  /* 005af178 LEA EDI,dword ptr [EAX + 0x3e8] */
    {   /* 005af17e CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x5af180u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af17eu; recomp_jump(c, 0x5af180u); return;
}
__attribute__((noinline)) void fn_005af180(X86 *RECOMP_CTX c) {
    {   /* 005af180 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x5af182u; recomp_jump(c, 0x5af19fu); return; }  /* 005af182 JAE 0x5af19f */
    c->eip = 0x5af182u; recomp_jump(c, 0x5af184u); return;
}
__attribute__((noinline)) void fn_005af184(X86 *RECOMP_CTX c) {
    {   /* 005af184 CALL 0x56c530 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af189u);
        recomp_call(c, 0x56c530u);
    }
    c->eip = 0x5af184u; recomp_jump(c, 0x5af189u); return;
}
__attribute__((noinline)) void fn_005af189(X86 *RECOMP_CTX c) {
    {   /* 005af189 CALL 0x56c5b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af18eu);
        recomp_call(c, 0x56c5b0u);
    }
    c->eip = 0x5af189u; recomp_jump(c, 0x5af18eu); return;
}
__attribute__((noinline)) void fn_005af18e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005af18e MOV ECX,dword ptr [0xad51a8] */
    {   /* 005af194 CALL 0x408700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af199u);
        recomp_call(c, 0x408700u);
    }
    c->eip = 0x5af194u; recomp_jump(c, 0x5af199u); return;
}
__attribute__((noinline)) void fn_005af199(X86 *RECOMP_CTX c) {
    {   /* 005af199 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x5af19bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af199u; recomp_jump(c, 0x5af19bu); return;
}
__attribute__((noinline)) void fn_005af19b(X86 *RECOMP_CTX c) {
    {   /* 005af19b CMP EAX,EDI */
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
    if (c->eflags_cf) { c->eip = 0x5af19du; recomp_jump(c, 0x5af184u); return; }  /* 005af19d JB 0x5af184 */
    c->eip = 0x5af19du; recomp_jump(c, 0x5af19fu); return;
}
__attribute__((noinline)) void fn_005af19f(X86 *RECOMP_CTX c) {
    {   /* 005af19f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af1a1 CALL 0x4e22e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af1a6u);
        recomp_call(c, 0x4e22e0u);
    }
    c->eip = 0x5af1a1u; recomp_jump(c, 0x5af1a6u); return;
}
__attribute__((noinline)) void fn_005af1a6(X86 *RECOMP_CTX c) {
    {   /* 005af1a6 ADD ESP,0x4 */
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
    {   /* 005af1a9 CALL 0x56d130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af1aeu);
        recomp_call(c, 0x56d130u);
    }
    c->eip = 0x5af1a9u; recomp_jump(c, 0x5af1aeu); return;
}
__attribute__((noinline)) void fn_005af1ae(X86 *RECOMP_CTX c) {
    c->eip = 0x5af1aeu; recomp_jump(c, 0x5af1bau); return;  /* 005af1ae JMP 0x5af1ba */
}
__attribute__((noinline)) void fn_005af1b0(X86 *RECOMP_CTX c) {
    {   /* 005af1b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af1b2 CALL 0x4e22e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af1b7u);
        recomp_call(c, 0x4e22e0u);
    }
    c->eip = 0x5af1b2u; recomp_jump(c, 0x5af1b7u); return;
}
__attribute__((noinline)) void fn_005af1b7(X86 *RECOMP_CTX c) {
    {   /* 005af1b7 ADD ESP,0x4 */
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
    c->eip = 0x5af1b7u; recomp_jump(c, 0x5af1bau); return;
}
__attribute__((noinline)) void fn_005af1ba(X86 *RECOMP_CTX c) {
    {   /* 005af1ba PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af1bf CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af1c4u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af1bfu; recomp_jump(c, 0x5af1c4u); return;
}
__attribute__((noinline)) void fn_005af1c4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005af1c4 MOV ESI,EAX */
    {   /* 005af1c6 ADD ESP,0x4 */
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
    {   /* 005af1c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af1cbu; recomp_jump(c, 0x5af208u); return; }  /* 005af1cb JE 0x5af208 */
    c->eip = 0x5af1cbu; recomp_jump(c, 0x5af1cdu); return;
}
__attribute__((noinline)) void fn_005af1cd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005af1cd MOV ECX,ESI */
    {   /* 005af1cf CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af1d4u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af1cfu; recomp_jump(c, 0x5af1d4u); return;
}
__attribute__((noinline)) void fn_005af1d4(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005af1d4 MOV EDI,EAX */
    {   /* 005af1d6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af1d8u; recomp_jump(c, 0x5af208u); return; }  /* 005af1d8 JE 0x5af208 */
    c->eip = 0x5af1d8u; recomp_jump(c, 0x5af1dau); return;
}
__attribute__((noinline)) void fn_005af1da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005af1da MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005af1e0 MOV EDX,dword ptr [ECX] */
    {   /* 005af1e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af1e4 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af1eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af1e4u; recomp_jump(c, 0x5af1eau); return;
}
__attribute__((noinline)) void fn_005af1ea(X86 *RECOMP_CTX c) {
    {   /* 005af1ea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af1ecu; recomp_jump(c, 0x5af208u); return; }  /* 005af1ec JNE 0x5af208 */
    c->eip = 0x5af1ecu; recomp_jump(c, 0x5af1eeu); return;
}
__attribute__((noinline)) void fn_005af1ee(X86 *RECOMP_CTX c) {
    {   /* 005af1ee PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af1f3 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af1f8 MOV ECX,ESI */
    {   /* 005af1fa CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af1ffu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5af1fau; recomp_jump(c, 0x5af1ffu); return;
}
__attribute__((noinline)) void fn_005af1ff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005af1ff MOV ECX,EDI */
    {   /* 005af201 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005af202 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5af203u; recomp_jump(c, 0x5779c0u); return;  /* 005af203 JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_005af208(X86 *RECOMP_CTX c) {
    {   /* 005af208 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005af209 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af20a RET */
}
__attribute__((noinline)) void fn_005af210(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 005af210 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 005af213 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af215u; recomp_jump(c, 0x5af236u); return; }  /* 005af215 JE 0x5af236 */
    c->eip = 0x5af215u; recomp_jump(c, 0x5af217u); return;
}
__attribute__((noinline)) void fn_005af217(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 005af217 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 005af21a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af21cu; recomp_jump(c, 0x5af236u); return; }  /* 005af21c JE 0x5af236 */
    c->eip = 0x5af21cu; recomp_jump(c, 0x5af21eu); return;
}
__attribute__((noinline)) void fn_005af21e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x2cu));  /* 005af21e MOV EAX,dword ptr [ECX + 0x2c] */
    {   /* 005af221 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af223u; recomp_jump(c, 0x5af236u); return; }  /* 005af223 JE 0x5af236 */
    c->eip = 0x5af223u; recomp_jump(c, 0x5af225u); return;
}
__attribute__((noinline)) void fn_005af225(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 005af225 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 005af228 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af22au; recomp_jump(c, 0x5af236u); return; }  /* 005af22a JE 0x5af236 */
    c->eip = 0x5af22au; recomp_jump(c, 0x5af22cu); return;
}
__attribute__((noinline)) void fn_005af22c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 005af22c MOV EAX,dword ptr [ECX + 0x38] */
    {   /* 005af22f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af231u; recomp_jump(c, 0x5af236u); return; }  /* 005af231 JE 0x5af236 */
    c->eip = 0x5af231u; recomp_jump(c, 0x5af233u); return;
}
__attribute__((noinline)) void fn_005af233(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005af233 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af235 RET */
}
__attribute__((noinline)) void fn_005af236(X86 *RECOMP_CTX c) {
    {   /* 005af236 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af238 RET */
}
__attribute__((noinline)) void fn_005af240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005af240 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005af244 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5af247u; recomp_jump(c, 0x5af253u); return; }  /* 005af247 JNE 0x5af253 */
    c->eip = 0x5af247u; recomp_jump(c, 0x5af249u); return;
}
__attribute__((noinline)) void fn_005af249(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af249 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005af24d MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af250 RET 0x8 */
}
__attribute__((noinline)) void fn_005af253(X86 *RECOMP_CTX c) {
    {   /* 005af253 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5af256u; recomp_jump(c, 0x5af262u); return; }  /* 005af256 JNE 0x5af262 */
    c->eip = 0x5af256u; recomp_jump(c, 0x5af258u); return;
}
__attribute__((noinline)) void fn_005af258(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af258 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005af25c MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af25f RET 0x8 */
}
__attribute__((noinline)) void fn_005af262(X86 *RECOMP_CTX c) {
    {   /* 005af262 CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x5af265u; recomp_jump(c, 0x5af271u); return; }  /* 005af265 JNE 0x5af271 */
    c->eip = 0x5af265u; recomp_jump(c, 0x5af267u); return;
}
__attribute__((noinline)) void fn_005af267(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af267 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005af26b MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af26e RET 0x8 */
}
__attribute__((noinline)) void fn_005af271(X86 *RECOMP_CTX c) {
    {   /* 005af271 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5af274u; recomp_jump(c, 0x5af280u); return; }  /* 005af274 JNE 0x5af280 */
    c->eip = 0x5af274u; recomp_jump(c, 0x5af276u); return;
}
__attribute__((noinline)) void fn_005af276(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005af276 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005af27a MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af27d RET 0x8 */
}
__attribute__((noinline)) void fn_005af280(X86 *RECOMP_CTX c) {
    {   /* 005af280 CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x5af283u; recomp_jump(c, 0x5af28cu); return; }  /* 005af283 JNE 0x5af28c */
    c->eip = 0x5af283u; recomp_jump(c, 0x5af285u); return;
}
__attribute__((noinline)) void fn_005af285(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005af285 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 005af289 MOV dword ptr [ECX + 0x38],EAX */
    c->eip = 0x5af289u; recomp_jump(c, 0x5af28cu); return;
}
__attribute__((noinline)) void fn_005af28c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af28c RET 0x8 */
}
__attribute__((noinline)) void fn_005af290(X86 *RECOMP_CTX c) {
    {   /* 005af290 SUB ESP,0x10 */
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
    {   /* 005af293 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af298u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x5af293u; recomp_jump(c, 0x5af298u); return;
}
__attribute__((noinline)) void fn_005af298(X86 *RECOMP_CTX c) {
    {   /* 005af298 CMP AL,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5af29au; recomp_jump(c, 0x5af2eeu); return; }  /* 005af29a JNE 0x5af2ee */
    c->eip = 0x5af29au; recomp_jump(c, 0x5af29cu); return;
}
__attribute__((noinline)) void fn_005af29c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[4];  /* 005af29c LEA EAX,dword ptr [ESP] */
    {   /* 005af29f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f800000u));  /* 005af2a0 MOV dword ptr [ESP + 0x4],0x3f800000 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 005af2a8 MOV dword ptr [ESP + 0x8],0x0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 005af2b0 MOV dword ptr [ESP + 0xc],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 005af2b8 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 005af2c0 CALL 0x56f070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af2c5u);
        recomp_call(c, 0x56f070u);
    }
    c->eip = 0x5af2c0u; recomp_jump(c, 0x5af2c5u); return;
}
__attribute__((noinline)) void fn_005af2c5(X86 *RECOMP_CTX c) {
    {   /* 005af2c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af2c7 CALL 0x570260 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af2ccu);
        recomp_call(c, 0x570260u);
    }
    c->eip = 0x5af2c7u; recomp_jump(c, 0x5af2ccu); return;
}
__attribute__((noinline)) void fn_005af2cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 005af2cc MOV ECX,dword ptr [0xad51b0] */
    {   /* 005af2d2 ADD ESP,0x8 */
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
    {   /* 005af2d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af2d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af2d9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af2db CALL 0x43b0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af2e0u);
        recomp_call(c, 0x43b0c0u);
    }
    c->eip = 0x5af2dbu; recomp_jump(c, 0x5af2e0u); return;
}
__attribute__((noinline)) void fn_005af2e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005af2e0 MOV ECX,dword ptr [0xad51a8] */
    wr8((c->r[1] + 0x1u), (uint8_t)(0x1u));  /* 005af2e6 MOV byte ptr [ECX + 0x1],0x1 */
    {   /* 005af2ea ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af2ed RET */
}
__attribute__((noinline)) void fn_005af2ee(X86 *RECOMP_CTX c) {
    {   /* 005af2ee CMP AL,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5af2f0u; recomp_jump(c, 0x5af32au); return; }  /* 005af2f0 JNE 0x5af32a */
    c->eip = 0x5af2f0u; recomp_jump(c, 0x5af2f2u); return;
}
__attribute__((noinline)) void fn_005af2f2(X86 *RECOMP_CTX c) {
    {   /* 005af2f2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af2f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af2f6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af2fbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5af2f6u; recomp_jump(c, 0x5af2fbu); return;
}
__attribute__((noinline)) void fn_005af2fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x68u));  /* 005af2fb MOV EDX,dword ptr [EAX + 0x68] */
    c->r[1] = rd32((c->r[2] + 0x24u));  /* 005af2fe MOV ECX,dword ptr [EDX + 0x24] */
    {   /* 005af301 OR byte ptr [ECX + 0x100],0x1 */
        uint32_t ad_ = (c->r[1] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 005af308 MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 005af30b MOV ECX,dword ptr [ECX + 0x24] */
    {   /* 005af30e OR byte ptr [ECX + 0x100],0x1 */
        uint32_t ad_ = (c->r[1] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005af315 ADD ESP,0x8 */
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
    {   /* 005af318 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005af31a MOV ECX,EAX */
    {   /* 005af31c CALL 0x571ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af321u);
        recomp_call(c, 0x571ac0u);
    }
    c->eip = 0x5af31cu; recomp_jump(c, 0x5af321u); return;
}
__attribute__((noinline)) void fn_005af321(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 005af321 MOV EDX,dword ptr [0xad51a8] */
    wr8(c->r[2], (uint8_t)(0x1u));  /* 005af327 MOV byte ptr [EDX],0x1 */
    c->eip = 0x5af327u; recomp_jump(c, 0x5af32au); return;
}
__attribute__((noinline)) void fn_005af32a(X86 *RECOMP_CTX c) {
    {   /* 005af32a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af32d RET */
}
__attribute__((noinline)) void fn_005af330(X86 *RECOMP_CTX c) {
    {   /* 005af330 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af332 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af337u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5af332u; recomp_jump(c, 0x5af337u); return;
}
__attribute__((noinline)) void fn_005af337(X86 *RECOMP_CTX c) {
    {   /* 005af337 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af338 RET 0x8 */
}
__attribute__((noinline)) void fn_005af340(X86 *RECOMP_CTX c) {
    {   /* 005af340 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af345 CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af34au);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x5af345u; recomp_jump(c, 0x5af34au); return;
}
__attribute__((noinline)) void fn_005af34a(X86 *RECOMP_CTX c) {
    {   /* 005af34a ADD ESP,0x4 */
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
    {   /* 005af34d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af34fu; recomp_jump(c, 0x5af37au); return; }  /* 005af34f JE 0x5af37a */
    c->eip = 0x5af34fu; recomp_jump(c, 0x5af351u); return;
}
__attribute__((noinline)) void fn_005af351(X86 *RECOMP_CTX c) {
    {   /* 005af351 CMP dword ptr [ESP + 0x4],0x5 */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af356u; recomp_jump(c, 0x5af37au); return; }  /* 005af356 JNE 0x5af37a */
    c->eip = 0x5af356u; recomp_jump(c, 0x5af358u); return;
}
__attribute__((noinline)) void fn_005af358(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005af358 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005af35e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af360u; recomp_jump(c, 0x5af37au); return; }  /* 005af360 JE 0x5af37a */
    c->eip = 0x5af360u; recomp_jump(c, 0x5af362u); return;
}
__attribute__((noinline)) void fn_005af362(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005af362 MOV EAX,dword ptr [ECX] */
    {   /* 005af364 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af366 CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af36cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af366u; recomp_jump(c, 0x5af36cu); return;
}
__attribute__((noinline)) void fn_005af36c(X86 *RECOMP_CTX c) {
    {   /* 005af36c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af36eu; recomp_jump(c, 0x5af37au); return; }  /* 005af36e JNE 0x5af37a */
    c->eip = 0x5af36eu; recomp_jump(c, 0x5af370u); return;
}
__attribute__((noinline)) void fn_005af370(X86 *RECOMP_CTX c) {
    {   /* 005af370 CALL 0x5af110 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af375u);
        recomp_call(c, 0x5af110u);
    }
    c->eip = 0x5af370u; recomp_jump(c, 0x5af375u); return;
}
__attribute__((noinline)) void fn_005af375(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005af375 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af377 RET 0x8 */
}
__attribute__((noinline)) void fn_005af37a(X86 *RECOMP_CTX c) {
    {   /* 005af37a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005af37c RET 0x8 */
}
__attribute__((noinline)) void fn_005af380(X86 *RECOMP_CTX c) {
    {   /* 005af380 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af385 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af38au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af385u; recomp_jump(c, 0x5af38au); return;
}
__attribute__((noinline)) void fn_005af38a(X86 *RECOMP_CTX c) {
    {   /* 005af38a ADD ESP,0x4 */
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
    {   /* 005af38d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af38fu; recomp_jump(c, 0x5af3a3u); return; }  /* 005af38f JE 0x5af3a3 */
    c->eip = 0x5af38fu; recomp_jump(c, 0x5af391u); return;
}
__attribute__((noinline)) void fn_005af391(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af391 MOV ECX,EAX */
    {   /* 005af393 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af398u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af393u; recomp_jump(c, 0x5af398u); return;
}
__attribute__((noinline)) void fn_005af398(X86 *RECOMP_CTX c) {
    {   /* 005af398 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af39au; recomp_jump(c, 0x5af3a3u); return; }  /* 005af39a JE 0x5af3a3 */
    c->eip = 0x5af39au; recomp_jump(c, 0x5af39cu); return;
}
__attribute__((noinline)) void fn_005af39c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af39c MOV ECX,EAX */
    c->eip = 0x5af39eu; recomp_jump(c, 0x5779c0u); return;  /* 005af39e JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_005af3a3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af3a3 RET */
}
__attribute__((noinline)) void fn_005af3b0(X86 *RECOMP_CTX c) {
    {   /* 005af3b0 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af3b5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af3bau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af3b5u; recomp_jump(c, 0x5af3bau); return;
}
__attribute__((noinline)) void fn_005af3ba(X86 *RECOMP_CTX c) {
    {   /* 005af3ba ADD ESP,0x4 */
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
    {   /* 005af3bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af3bfu; recomp_jump(c, 0x5af3d3u); return; }  /* 005af3bf JE 0x5af3d3 */
    c->eip = 0x5af3bfu; recomp_jump(c, 0x5af3c1u); return;
}
__attribute__((noinline)) void fn_005af3c1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af3c1 MOV ECX,EAX */
    {   /* 005af3c3 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af3c8u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af3c3u; recomp_jump(c, 0x5af3c8u); return;
}
__attribute__((noinline)) void fn_005af3c8(X86 *RECOMP_CTX c) {
    {   /* 005af3c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af3cau; recomp_jump(c, 0x5af3d3u); return; }  /* 005af3ca JE 0x5af3d3 */
    c->eip = 0x5af3cau; recomp_jump(c, 0x5af3ccu); return;
}
__attribute__((noinline)) void fn_005af3cc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005af3cc MOV ECX,EAX */
    c->eip = 0x5af3ceu; recomp_jump(c, 0x577af0u); return;  /* 005af3ce JMP 0x577af0 */
}
__attribute__((noinline)) void fn_005af3d3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af3d3 RET */
}
__attribute__((noinline)) void fn_005af3e0(X86 *RECOMP_CTX c) {
    {   /* 005af3e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005af3e1 MOV ESI,ECX */
    {   /* 005af3e3 CALL 0x5af100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af3e8u);
        recomp_call(c, 0x5af100u);
    }
    c->eip = 0x5af3e3u; recomp_jump(c, 0x5af3e8u); return;
}
__attribute__((noinline)) void fn_005af3e8(X86 *RECOMP_CTX c) {
    {   /* 005af3e8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af3edu; recomp_jump(c, 0x5af3f8u); return; }  /* 005af3ed JE 0x5af3f8 */
    c->eip = 0x5af3edu; recomp_jump(c, 0x5af3efu); return;
}
__attribute__((noinline)) void fn_005af3ef(X86 *RECOMP_CTX c) {
    {   /* 005af3ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af3f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af3f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5af3f0u; recomp_jump(c, 0x5af3f5u); return;
}
__attribute__((noinline)) void fn_005af3f5(X86 *RECOMP_CTX c) {
    {   /* 005af3f5 ADD ESP,0x4 */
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
    c->eip = 0x5af3f5u; recomp_jump(c, 0x5af3f8u); return;
}
__attribute__((noinline)) void fn_005af3f8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005af3f8 MOV EAX,ESI */
    {   /* 005af3fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005af3fb RET 0x4 */
}
__attribute__((noinline)) void fn_005af400(X86 *RECOMP_CTX c) {
    {   /* 005af400 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af401 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af402 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af403 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af405 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af407 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af40cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5af407u; recomp_jump(c, 0x5af40cu); return;
}
__attribute__((noinline)) void fn_005af40c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 005af40c MOV EAX,dword ptr [EAX + 0x68] */
    c->r[6] = rd32((c->r[0] + 0x34u));  /* 005af40f MOV ESI,dword ptr [EAX + 0x34] */
    {   /* 005af412 ADD ESP,0x8 */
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
    {   /* 005af415 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af417u; recomp_jump(c, 0x5af46eu); return; }  /* 005af417 JE 0x5af46e */
    c->eip = 0x5af417u; recomp_jump(c, 0x5af419u); return;
}
__attribute__((noinline)) void fn_005af419(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 005af419 LEA ESP,dword ptr [ESP] */
    c->eip = 0x5af419u; recomp_jump(c, 0x5af420u); return;
}
__attribute__((noinline)) void fn_005af420(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 005af420 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 005af423 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 005af425 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 005af428 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x5af42au; recomp_jump(c, 0x5af46au); return; }  /* 005af42a JE 0x5af46a */
    c->eip = 0x5af42au; recomp_jump(c, 0x5af42cu); return;
}
__attribute__((noinline)) void fn_005af42c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005af42c MOV ECX,EDI */
    {   /* 005af42e CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af433u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af42eu; recomp_jump(c, 0x5af433u); return;
}
__attribute__((noinline)) void fn_005af433(X86 *RECOMP_CTX c) {
    {   /* 005af433 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af435u; recomp_jump(c, 0x5af46au); return; }  /* 005af435 JE 0x5af46a */
    c->eip = 0x5af435u; recomp_jump(c, 0x5af437u); return;
}
__attribute__((noinline)) void fn_005af437(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005af437 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 005af43a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af43cu; recomp_jump(c, 0x5af46au); return; }  /* 005af43c JE 0x5af46a */
    c->eip = 0x5af43cu; recomp_jump(c, 0x5af43eu); return;
}
__attribute__((noinline)) void fn_005af43e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 005af43e MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 005af441 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x5af444u; recomp_jump(c, 0x5af44bu); return; }  /* 005af444 JE 0x5af44b */
    c->eip = 0x5af444u; recomp_jump(c, 0x5af446u); return;
}
__attribute__((noinline)) void fn_005af446(X86 *RECOMP_CTX c) {
    {   /* 005af446 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5af449u; recomp_jump(c, 0x5af46au); return; }  /* 005af449 JNE 0x5af46a */
    c->eip = 0x5af449u; recomp_jump(c, 0x5af44bu); return;
}
__attribute__((noinline)) void fn_005af44b(X86 *RECOMP_CTX c) {
    {   /* 005af44b PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005af450 MOV ECX,EDI */
    {   /* 005af452 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af457u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5af452u; recomp_jump(c, 0x5af457u); return;
}
__attribute__((noinline)) void fn_005af457(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa26528u));  /* 005af457 FLD float ptr [0xa26528] */
    {   /* 005af45d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005af45f FNSTSW AX */
    {   /* 005af461 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5af464u; recomp_jump(c, 0x5af60cu); return; }  /* 005af464 JP 0x5af60c */
    c->eip = 0x5af464u; recomp_jump(c, 0x5af46au); return;
}
__attribute__((noinline)) void fn_005af46a(X86 *RECOMP_CTX c) {
    {   /* 005af46a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af46cu; recomp_jump(c, 0x5af420u); return; }  /* 005af46c JNE 0x5af420 */
    c->eip = 0x5af46cu; recomp_jump(c, 0x5af46eu); return;
}
__attribute__((noinline)) void fn_005af46e(X86 *RECOMP_CTX c) {
    {   /* 005af46e PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af473 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af478u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5af473u; recomp_jump(c, 0x5af478u); return;
}
__attribute__((noinline)) void fn_005af478(X86 *RECOMP_CTX c) {
    {   /* 005af478 ADD ESP,0x4 */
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
    {   /* 005af47b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af47du; recomp_jump(c, 0x5af487u); return; }  /* 005af47d JE 0x5af487 */
    c->eip = 0x5af47du; recomp_jump(c, 0x5af47fu); return;
}
__attribute__((noinline)) void fn_005af47f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005af47f MOV EDX,dword ptr [EAX] */
    {   /* 005af481 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005af483 MOV ECX,EAX */
    {   /* 005af485 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5af487u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af485u; recomp_jump(c, 0x5af487u); return;
}
__attribute__((noinline)) void fn_005af487(X86 *RECOMP_CTX c) {
    {   /* 005af487 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af489 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af48b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af490u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5af48bu; recomp_jump(c, 0x5af490u); return;
}
__attribute__((noinline)) void fn_005af490(X86 *RECOMP_CTX c) {
    {   /* 005af490 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005af493 MOV ESI,EAX */
    {   /* 005af495 CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af49au);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5af495u; recomp_jump(c, 0x5af49au); return;
}
__attribute__((noinline)) void fn_005af49a(X86 *RECOMP_CTX c) {
    {   /* 005af49a FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005af49e MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005af4a1 PUSH 0xa25d60 */
        uint32_t v_ = 0xa25d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4a6 CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af4abu);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5af4a6u; recomp_jump(c, 0x5af4abu); return;
}
__attribute__((noinline)) void fn_005af4ab(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005af4ab MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 005af4ad MOV ECX,EDI */
    {   /* 005af4af CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af4b4u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5af4afu; recomp_jump(c, 0x5af4b4u); return;
}
__attribute__((noinline)) void fn_005af4b4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005af4b4 MOV ESI,EAX */
    {   /* 005af4b6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5af4b8u; recomp_jump(c, 0x5af60cu); return; }  /* 005af4b8 JE 0x5af60c */
    c->eip = 0x5af4b8u; recomp_jump(c, 0x5af4beu); return;
}
__attribute__((noinline)) void fn_005af4be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005af4be MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005af4c0 MOV ECX,ESI */
    {   /* 005af4c2 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5af4c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5af4c2u; recomp_jump(c, 0x5af4c5u); return;
}
__attribute__((noinline)) void fn_005af4c5(X86 *RECOMP_CTX c) {
    {   /* 005af4c5 CMP EAX,0x3f5 */
        uint32_t a_ = c->r[0], b_ = 0x3f5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af4cau; recomp_jump(c, 0x5af5fdu); return; }  /* 005af4ca JNE 0x5af5fd */
    c->eip = 0x5af4cau; recomp_jump(c, 0x5af4d0u); return;
}
__attribute__((noinline)) void fn_005af4d0(X86 *RECOMP_CTX c) {
    {   /* 005af4d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4d1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4d3 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af4d8u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5af4d3u; recomp_jump(c, 0x5af4d8u); return;
}
__attribute__((noinline)) void fn_005af4d8(X86 *RECOMP_CTX c) {
    {   /* 005af4d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4da PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4df PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4e7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5af4ecu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5af4e7u; recomp_jump(c, 0x5af4ecu); return;
}
__attribute__((noinline)) void fn_005af4ec(X86 *RECOMP_CTX c) {
    {   /* 005af4ec ADD ESP,0x18 */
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
    {   /* 005af4ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005af4f0 MOV ECX,ESI */
    {   /* 005af4f2 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af4f7u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5af4f2u; recomp_jump(c, 0x5af4f7u); return;
}
__attribute__((noinline)) void fn_005af4f7(X86 *RECOMP_CTX c) {
    {   /* 005af4f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4f9 PUSH 0xabe8ac */
        uint32_t v_ = 0xabe8acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af4fe PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af503 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af505 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af506 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5af50bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5af506u; recomp_jump(c, 0x5af50bu); return;
}
__attribute__((noinline)) void fn_005af50b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005af50b MOV EBX,EAX */
    {   /* 005af50d ADD ESP,0x14 */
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
    c->r[1] = c->r[3];  /* 005af510 MOV ECX,EBX */
    {   /* 005af512 CALL 0x5af210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af517u);
        recomp_call(c, 0x5af210u);
    }
    c->eip = 0x5af512u; recomp_jump(c, 0x5af517u); return;
}
__attribute__((noinline)) void fn_005af517(X86 *RECOMP_CTX c) {
    {   /* 005af517 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5af519u; recomp_jump(c, 0x5af52fu); return; }  /* 005af519 JNE 0x5af52f */
    c->eip = 0x5af519u; recomp_jump(c, 0x5af51bu); return;
}
__attribute__((noinline)) void fn_005af51b(X86 *RECOMP_CTX c) {
    {   /* 005af51b PUSH 0xa29768 */
        uint32_t v_ = 0xa29768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af520 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af525u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5af520u; recomp_jump(c, 0x5af525u); return;
}
__attribute__((noinline)) void fn_005af525(X86 *RECOMP_CTX c) {
    {   /* 005af525 ADD ESP,0x4 */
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
    {   /* 005af528 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005af529 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005af52a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005af52c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005af52d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005af52e RET */
}
__attribute__((noinline)) void fn_005af52f(X86 *RECOMP_CTX c) {
    {   /* 005af52f PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005af534 MOV ECX,EDI */
    {   /* 005af536 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af53bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5af536u; recomp_jump(c, 0x5af53bu); return;
}
__attribute__((noinline)) void fn_005af53b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005af53b FLD float ptr [0xa25b74] */
    {   /* 005af541 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005af543 FNSTSW AX */
    {   /* 005af545 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5af548u; recomp_jump(c, 0x5af565u); return; }  /* 005af548 JNP 0x5af565 */
    c->eip = 0x5af548u; recomp_jump(c, 0x5af54au); return;
}
__attribute__((noinline)) void fn_005af54a(X86 *RECOMP_CTX c) {
    {   /* 005af54a PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005af54f MOV ECX,EDI */
    {   /* 005af551 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af556u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5af551u; recomp_jump(c, 0x5af556u); return;
}
__attribute__((noinline)) void fn_005af556(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005af556 FLD float ptr [0xa25b78] */
    {   /* 005af55c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005af55e FNSTSW AX */
    {   /* 005af560 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5af563u; recomp_jump(c, 0x5af576u); return; }  /* 005af563 JP 0x5af576 */
    c->eip = 0x5af563u; recomp_jump(c, 0x5af565u); return;
}
__attribute__((noinline)) void fn_005af565(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005af565 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005af569 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005af56a PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005af56f MOV ECX,EDI */
    {   /* 005af571 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af576u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5af571u; recomp_jump(c, 0x5af576u); return;
}
__attribute__((noinline)) void fn_005af576(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005af576 MOV ECX,dword ptr [0xad7800] */
    {   /* 005af57c CALL 0x452320 */
        c->r[4] -= 4; wr32(c->r[4], 0x5af581u);
        recomp_call(c, 0x452320u);
    }
    c->eip = 0x5af57cu; recomp_jump(c, 0x5af581u); return;
}
bool unit_005ad6b4(X86* c, uint32_t va) {
    switch (va) {
    case 0x5ad6b4: fn_005ad6b4(c); return true;
    case 0x5ad6c0: fn_005ad6c0(c); return true;
    case 0x5ad6cf: fn_005ad6cf(c); return true;
    case 0x5ad6e1: fn_005ad6e1(c); return true;
    case 0x5ad6f0: fn_005ad6f0(c); return true;
    case 0x5ad702: fn_005ad702(c); return true;
    case 0x5ad714: fn_005ad714(c); return true;
    case 0x5ad722: fn_005ad722(c); return true;
    case 0x5ad736: fn_005ad736(c); return true;
    case 0x5ad745: fn_005ad745(c); return true;
    case 0x5ad751: fn_005ad751(c); return true;
    case 0x5ad760: fn_005ad760(c); return true;
    case 0x5ad764: fn_005ad764(c); return true;
    case 0x5ad766: fn_005ad766(c); return true;
    case 0x5ad772: fn_005ad772(c); return true;
    case 0x5ad782: fn_005ad782(c); return true;
    case 0x5ad79a: fn_005ad79a(c); return true;
    case 0x5ad7ab: fn_005ad7ab(c); return true;
    case 0x5ad7b4: fn_005ad7b4(c); return true;
    case 0x5ad7c5: fn_005ad7c5(c); return true;
    case 0x5ad7d9: fn_005ad7d9(c); return true;
    case 0x5ad7e6: fn_005ad7e6(c); return true;
    case 0x5ad7eb: fn_005ad7eb(c); return true;
    case 0x5ad7f2: fn_005ad7f2(c); return true;
    case 0x5ad7f5: fn_005ad7f5(c); return true;
    case 0x5ad7f6: fn_005ad7f6(c); return true;
    case 0x5ad7ff: fn_005ad7ff(c); return true;
    case 0x5ad806: fn_005ad806(c); return true;
    case 0x5ad80b: fn_005ad80b(c); return true;
    case 0x5ad810: fn_005ad810(c); return true;
    case 0x5ad814: fn_005ad814(c); return true;
    case 0x5ad829: fn_005ad829(c); return true;
    case 0x5ad835: fn_005ad835(c); return true;
    case 0x5ad838: fn_005ad838(c); return true;
    case 0x5ad83f: fn_005ad83f(c); return true;
    case 0x5ad860: fn_005ad860(c); return true;
    case 0x5ad86f: fn_005ad86f(c); return true;
    case 0x5ad884: fn_005ad884(c); return true;
    case 0x5ad889: fn_005ad889(c); return true;
    case 0x5ad892: fn_005ad892(c); return true;
    case 0x5ad89e: fn_005ad89e(c); return true;
    case 0x5ad8a9: fn_005ad8a9(c); return true;
    case 0x5ad8ae: fn_005ad8ae(c); return true;
    case 0x5ad8b7: fn_005ad8b7(c); return true;
    case 0x5ad8bc: fn_005ad8bc(c); return true;
    case 0x5ad8d1: fn_005ad8d1(c); return true;
    case 0x5ad8d6: fn_005ad8d6(c); return true;
    case 0x5ad8df: fn_005ad8df(c); return true;
    case 0x5ad8eb: fn_005ad8eb(c); return true;
    case 0x5ad8f6: fn_005ad8f6(c); return true;
    case 0x5ad8fb: fn_005ad8fb(c); return true;
    case 0x5ad904: fn_005ad904(c); return true;
    case 0x5ad90d: fn_005ad90d(c); return true;
    case 0x5ad922: fn_005ad922(c); return true;
    case 0x5ad927: fn_005ad927(c); return true;
    case 0x5ad930: fn_005ad930(c); return true;
    case 0x5ad93d: fn_005ad93d(c); return true;
    case 0x5ad950: fn_005ad950(c); return true;
    case 0x5ad964: fn_005ad964(c); return true;
    case 0x5ad975: fn_005ad975(c); return true;
    case 0x5ad98c: fn_005ad98c(c); return true;
    case 0x5ad99d: fn_005ad99d(c); return true;
    case 0x5ad9d3: fn_005ad9d3(c); return true;
    case 0x5ad9d9: fn_005ad9d9(c); return true;
    case 0x5ad9f9: fn_005ad9f9(c); return true;
    case 0x5ada05: fn_005ada05(c); return true;
    case 0x5ada2c: fn_005ada2c(c); return true;
    case 0x5ada38: fn_005ada38(c); return true;
    case 0x5ada45: fn_005ada45(c); return true;
    case 0x5ada58: fn_005ada58(c); return true;
    case 0x5ada6c: fn_005ada6c(c); return true;
    case 0x5ada7d: fn_005ada7d(c); return true;
    case 0x5ada94: fn_005ada94(c); return true;
    case 0x5adaa5: fn_005adaa5(c); return true;
    case 0x5adac4: fn_005adac4(c); return true;
    case 0x5adacb: fn_005adacb(c); return true;
    case 0x5adad1: fn_005adad1(c); return true;
    case 0x5adaf1: fn_005adaf1(c); return true;
    case 0x5adafd: fn_005adafd(c); return true;
    case 0x5adb23: fn_005adb23(c); return true;
    case 0x5adb26: fn_005adb26(c); return true;
    case 0x5adb30: fn_005adb30(c); return true;
    case 0x5adb38: fn_005adb38(c); return true;
    case 0x5adb80: fn_005adb80(c); return true;
    case 0x5adb90: fn_005adb90(c); return true;
    case 0x5adbc4: fn_005adbc4(c); return true;
    case 0x5adbdf: fn_005adbdf(c); return true;
    case 0x5adbf0: fn_005adbf0(c); return true;
    case 0x5adbfb: fn_005adbfb(c); return true;
    case 0x5adc08: fn_005adc08(c); return true;
    case 0x5adc10: fn_005adc10(c); return true;
    case 0x5adc1a: fn_005adc1a(c); return true;
    case 0x5adc2a: fn_005adc2a(c); return true;
    case 0x5adc38: fn_005adc38(c); return true;
    case 0x5adc41: fn_005adc41(c); return true;
    case 0x5adc4d: fn_005adc4d(c); return true;
    case 0x5adc5e: fn_005adc5e(c); return true;
    case 0x5adc67: fn_005adc67(c); return true;
    case 0x5adc71: fn_005adc71(c); return true;
    case 0x5adc7d: fn_005adc7d(c); return true;
    case 0x5adc87: fn_005adc87(c); return true;
    case 0x5adc8b: fn_005adc8b(c); return true;
    case 0x5adc94: fn_005adc94(c); return true;
    case 0x5adc9c: fn_005adc9c(c); return true;
    case 0x5adc9d: fn_005adc9d(c); return true;
    case 0x5adca0: fn_005adca0(c); return true;
    case 0x5adca9: fn_005adca9(c); return true;
    case 0x5adcb3: fn_005adcb3(c); return true;
    case 0x5adcb8: fn_005adcb8(c); return true;
    case 0x5adcc2: fn_005adcc2(c); return true;
    case 0x5adcc7: fn_005adcc7(c); return true;
    case 0x5adcd1: fn_005adcd1(c); return true;
    case 0x5adcd6: fn_005adcd6(c); return true;
    case 0x5adce0: fn_005adce0(c); return true;
    case 0x5adce5: fn_005adce5(c); return true;
    case 0x5adcef: fn_005adcef(c); return true;
    case 0x5adcf4: fn_005adcf4(c); return true;
    case 0x5adcfe: fn_005adcfe(c); return true;
    case 0x5add03: fn_005add03(c); return true;
    case 0x5add0d: fn_005add0d(c); return true;
    case 0x5add12: fn_005add12(c); return true;
    case 0x5add1c: fn_005add1c(c); return true;
    case 0x5add21: fn_005add21(c); return true;
    case 0x5add2b: fn_005add2b(c); return true;
    case 0x5add30: fn_005add30(c); return true;
    case 0x5add3a: fn_005add3a(c); return true;
    case 0x5add3f: fn_005add3f(c); return true;
    case 0x5add49: fn_005add49(c); return true;
    case 0x5add4e: fn_005add4e(c); return true;
    case 0x5add58: fn_005add58(c); return true;
    case 0x5add5d: fn_005add5d(c); return true;
    case 0x5add64: fn_005add64(c); return true;
    case 0x5add70: fn_005add70(c); return true;
    case 0x5add7a: fn_005add7a(c); return true;
    case 0x5add81: fn_005add81(c); return true;
    case 0x5add87: fn_005add87(c); return true;
    case 0x5add8d: fn_005add8d(c); return true;
    case 0x5add93: fn_005add93(c); return true;
    case 0x5add99: fn_005add99(c); return true;
    case 0x5add9f: fn_005add9f(c); return true;
    case 0x5adda5: fn_005adda5(c); return true;
    case 0x5addab: fn_005addab(c); return true;
    case 0x5addb1: fn_005addb1(c); return true;
    case 0x5addb7: fn_005addb7(c); return true;
    case 0x5addbd: fn_005addbd(c); return true;
    case 0x5addc3: fn_005addc3(c); return true;
    case 0x5addc9: fn_005addc9(c); return true;
    case 0x5addcf: fn_005addcf(c); return true;
    case 0x5ade10: fn_005ade10(c); return true;
    case 0x5ade1f: fn_005ade1f(c); return true;
    case 0x5ade2b: fn_005ade2b(c); return true;
    case 0x5ade37: fn_005ade37(c); return true;
    case 0x5ade48: fn_005ade48(c); return true;
    case 0x5ade4f: fn_005ade4f(c); return true;
    case 0x5ade5f: fn_005ade5f(c); return true;
    case 0x5ade66: fn_005ade66(c); return true;
    case 0x5ade81: fn_005ade81(c); return true;
    case 0x5ade8d: fn_005ade8d(c); return true;
    case 0x5ade9e: fn_005ade9e(c); return true;
    case 0x5adeaa: fn_005adeaa(c); return true;
    case 0x5adebb: fn_005adebb(c); return true;
    case 0x5adec7: fn_005adec7(c); return true;
    case 0x5aded8: fn_005aded8(c); return true;
    case 0x5adee4: fn_005adee4(c); return true;
    case 0x5adef5: fn_005adef5(c); return true;
    case 0x5adf07: fn_005adf07(c); return true;
    case 0x5adf0c: fn_005adf0c(c); return true;
    case 0x5adf13: fn_005adf13(c); return true;
    case 0x5adf30: fn_005adf30(c); return true;
    case 0x5adf37: fn_005adf37(c); return true;
    case 0x5adf4c: fn_005adf4c(c); return true;
    case 0x5adf50: fn_005adf50(c); return true;
    case 0x5adf58: fn_005adf58(c); return true;
    case 0x5adf5f: fn_005adf5f(c); return true;
    case 0x5adf65: fn_005adf65(c); return true;
    case 0x5adf68: fn_005adf68(c); return true;
    case 0x5adf70: fn_005adf70(c); return true;
    case 0x5adf92: fn_005adf92(c); return true;
    case 0x5adf99: fn_005adf99(c); return true;
    case 0x5adfa1: fn_005adfa1(c); return true;
    case 0x5adfad: fn_005adfad(c); return true;
    case 0x5adfbb: fn_005adfbb(c); return true;
    case 0x5adfc4: fn_005adfc4(c); return true;
    case 0x5adfd1: fn_005adfd1(c); return true;
    case 0x5adfde: fn_005adfde(c); return true;
    case 0x5adfec: fn_005adfec(c); return true;
    case 0x5adff3: fn_005adff3(c); return true;
    case 0x5adffe: fn_005adffe(c); return true;
    case 0x5ae013: fn_005ae013(c); return true;
    case 0x5ae01e: fn_005ae01e(c); return true;
    case 0x5ae032: fn_005ae032(c); return true;
    case 0x5ae03e: fn_005ae03e(c); return true;
    case 0x5ae045: fn_005ae045(c); return true;
    case 0x5ae04c: fn_005ae04c(c); return true;
    case 0x5ae056: fn_005ae056(c); return true;
    case 0x5ae06e: fn_005ae06e(c); return true;
    case 0x5ae07a: fn_005ae07a(c); return true;
    case 0x5ae089: fn_005ae089(c); return true;
    case 0x5ae095: fn_005ae095(c); return true;
    case 0x5ae0a4: fn_005ae0a4(c); return true;
    case 0x5ae0b5: fn_005ae0b5(c); return true;
    case 0x5ae0cb: fn_005ae0cb(c); return true;
    case 0x5ae0d3: fn_005ae0d3(c); return true;
    case 0x5ae0de: fn_005ae0de(c); return true;
    case 0x5ae0e0: fn_005ae0e0(c); return true;
    case 0x5ae0f0: fn_005ae0f0(c); return true;
    case 0x5ae0f2: fn_005ae0f2(c); return true;
    case 0x5ae104: fn_005ae104(c); return true;
    case 0x5ae110: fn_005ae110(c); return true;
    case 0x5ae126: fn_005ae126(c); return true;
    case 0x5ae140: fn_005ae140(c); return true;
    case 0x5ae14e: fn_005ae14e(c); return true;
    case 0x5ae153: fn_005ae153(c); return true;
    case 0x5ae15a: fn_005ae15a(c); return true;
    case 0x5ae15e: fn_005ae15e(c); return true;
    case 0x5ae161: fn_005ae161(c); return true;
    case 0x5ae165: fn_005ae165(c); return true;
    case 0x5ae176: fn_005ae176(c); return true;
    case 0x5ae17c: fn_005ae17c(c); return true;
    case 0x5ae189: fn_005ae189(c); return true;
    case 0x5ae19a: fn_005ae19a(c); return true;
    case 0x5ae19c: fn_005ae19c(c); return true;
    case 0x5ae1a6: fn_005ae1a6(c); return true;
    case 0x5ae1a9: fn_005ae1a9(c); return true;
    case 0x5ae1c1: fn_005ae1c1(c); return true;
    case 0x5ae1ca: fn_005ae1ca(c); return true;
    case 0x5ae1d8: fn_005ae1d8(c); return true;
    case 0x5ae1df: fn_005ae1df(c); return true;
    case 0x5ae1eb: fn_005ae1eb(c); return true;
    case 0x5ae1f0: fn_005ae1f0(c); return true;
    case 0x5ae1fb: fn_005ae1fb(c); return true;
    case 0x5ae228: fn_005ae228(c); return true;
    case 0x5ae235: fn_005ae235(c); return true;
    case 0x5ae239: fn_005ae239(c); return true;
    case 0x5ae244: fn_005ae244(c); return true;
    case 0x5ae24b: fn_005ae24b(c); return true;
    case 0x5ae257: fn_005ae257(c); return true;
    case 0x5ae260: fn_005ae260(c); return true;
    case 0x5ae269: fn_005ae269(c); return true;
    case 0x5ae27a: fn_005ae27a(c); return true;
    case 0x5ae28f: fn_005ae28f(c); return true;
    case 0x5ae296: fn_005ae296(c); return true;
    case 0x5ae29e: fn_005ae29e(c); return true;
    case 0x5ae2c0: fn_005ae2c0(c); return true;
    case 0x5ae2e0: fn_005ae2e0(c); return true;
    case 0x5ae2ec: fn_005ae2ec(c); return true;
    case 0x5ae2f5: fn_005ae2f5(c); return true;
    case 0x5ae309: fn_005ae309(c); return true;
    case 0x5ae313: fn_005ae313(c); return true;
    case 0x5ae324: fn_005ae324(c); return true;
    case 0x5ae335: fn_005ae335(c); return true;
    case 0x5ae33c: fn_005ae33c(c); return true;
    case 0x5ae34c: fn_005ae34c(c); return true;
    case 0x5ae360: fn_005ae360(c); return true;
    case 0x5ae386: fn_005ae386(c); return true;
    case 0x5ae39e: fn_005ae39e(c); return true;
    case 0x5ae3c0: fn_005ae3c0(c); return true;
    case 0x5ae3d0: fn_005ae3d0(c); return true;
    case 0x5ae3db: fn_005ae3db(c); return true;
    case 0x5ae3e0: fn_005ae3e0(c); return true;
    case 0x5ae3e7: fn_005ae3e7(c); return true;
    case 0x5ae3eb: fn_005ae3eb(c); return true;
    case 0x5ae3ee: fn_005ae3ee(c); return true;
    case 0x5ae3f2: fn_005ae3f2(c); return true;
    case 0x5ae401: fn_005ae401(c); return true;
    case 0x5ae40a: fn_005ae40a(c); return true;
    case 0x5ae40f: fn_005ae40f(c); return true;
    case 0x5ae413: fn_005ae413(c); return true;
    case 0x5ae41c: fn_005ae41c(c); return true;
    case 0x5ae421: fn_005ae421(c); return true;
    case 0x5ae425: fn_005ae425(c); return true;
    case 0x5ae431: fn_005ae431(c); return true;
    case 0x5ae43a: fn_005ae43a(c); return true;
    case 0x5ae441: fn_005ae441(c); return true;
    case 0x5ae448: fn_005ae448(c); return true;
    case 0x5ae44e: fn_005ae44e(c); return true;
    case 0x5ae470: fn_005ae470(c); return true;
    case 0x5ae47d: fn_005ae47d(c); return true;
    case 0x5ae482: fn_005ae482(c); return true;
    case 0x5ae487: fn_005ae487(c); return true;
    case 0x5ae48c: fn_005ae48c(c); return true;
    case 0x5ae494: fn_005ae494(c); return true;
    case 0x5ae49e: fn_005ae49e(c); return true;
    case 0x5ae4cc: fn_005ae4cc(c); return true;
    case 0x5ae4cd: fn_005ae4cd(c); return true;
    case 0x5ae4e0: fn_005ae4e0(c); return true;
    case 0x5ae4e8: fn_005ae4e8(c); return true;
    case 0x5ae520: fn_005ae520(c); return true;
    case 0x5ae530: fn_005ae530(c); return true;
    case 0x5ae540: fn_005ae540(c); return true;
    case 0x5ae54b: fn_005ae54b(c); return true;
    case 0x5ae554: fn_005ae554(c); return true;
    case 0x5ae55c: fn_005ae55c(c); return true;
    case 0x5ae562: fn_005ae562(c); return true;
    case 0x5ae573: fn_005ae573(c); return true;
    case 0x5ae57c: fn_005ae57c(c); return true;
    case 0x5ae57d: fn_005ae57d(c); return true;
    case 0x5ae580: fn_005ae580(c); return true;
    case 0x5ae589: fn_005ae589(c); return true;
    case 0x5ae593: fn_005ae593(c); return true;
    case 0x5ae598: fn_005ae598(c); return true;
    case 0x5ae5a2: fn_005ae5a2(c); return true;
    case 0x5ae5a7: fn_005ae5a7(c); return true;
    case 0x5ae5b1: fn_005ae5b1(c); return true;
    case 0x5ae5b6: fn_005ae5b6(c); return true;
    case 0x5ae5c0: fn_005ae5c0(c); return true;
    case 0x5ae5c5: fn_005ae5c5(c); return true;
    case 0x5ae5cf: fn_005ae5cf(c); return true;
    case 0x5ae5d4: fn_005ae5d4(c); return true;
    case 0x5ae5de: fn_005ae5de(c); return true;
    case 0x5ae5e3: fn_005ae5e3(c); return true;
    case 0x5ae5ed: fn_005ae5ed(c); return true;
    case 0x5ae5f2: fn_005ae5f2(c); return true;
    case 0x5ae5fc: fn_005ae5fc(c); return true;
    case 0x5ae601: fn_005ae601(c); return true;
    case 0x5ae60b: fn_005ae60b(c); return true;
    case 0x5ae610: fn_005ae610(c); return true;
    case 0x5ae617: fn_005ae617(c); return true;
    case 0x5ae620: fn_005ae620(c); return true;
    case 0x5ae62d: fn_005ae62d(c); return true;
    case 0x5ae635: fn_005ae635(c); return true;
    case 0x5ae63f: fn_005ae63f(c); return true;
    case 0x5ae658: fn_005ae658(c); return true;
    case 0x5ae65f: fn_005ae65f(c); return true;
    case 0x5ae674: fn_005ae674(c); return true;
    case 0x5ae67a: fn_005ae67a(c); return true;
    case 0x5ae682: fn_005ae682(c); return true;
    case 0x5ae684: fn_005ae684(c); return true;
    case 0x5ae68e: fn_005ae68e(c); return true;
    case 0x5ae6a6: fn_005ae6a6(c); return true;
    case 0x5ae6ac: fn_005ae6ac(c); return true;
    case 0x5ae6b6: fn_005ae6b6(c); return true;
    case 0x5ae6c0: fn_005ae6c0(c); return true;
    case 0x5ae6c9: fn_005ae6c9(c); return true;
    case 0x5ae6d1: fn_005ae6d1(c); return true;
    case 0x5ae6d7: fn_005ae6d7(c); return true;
    case 0x5ae6e8: fn_005ae6e8(c); return true;
    case 0x5ae6ef: fn_005ae6ef(c); return true;
    case 0x5ae6f0: fn_005ae6f0(c); return true;
    case 0x5ae6f1: fn_005ae6f1(c); return true;
    case 0x5ae6f4: fn_005ae6f4(c); return true;
    case 0x5ae6f9: fn_005ae6f9(c); return true;
    case 0x5ae700: fn_005ae700(c); return true;
    case 0x5ae708: fn_005ae708(c); return true;
    case 0x5ae710: fn_005ae710(c); return true;
    case 0x5ae732: fn_005ae732(c); return true;
    case 0x5ae744: fn_005ae744(c); return true;
    case 0x5ae74f: fn_005ae74f(c); return true;
    case 0x5ae760: fn_005ae760(c); return true;
    case 0x5ae76b: fn_005ae76b(c); return true;
    case 0x5ae776: fn_005ae776(c); return true;
    case 0x5ae77a: fn_005ae77a(c); return true;
    case 0x5ae77f: fn_005ae77f(c); return true;
    case 0x5ae784: fn_005ae784(c); return true;
    case 0x5ae789: fn_005ae789(c); return true;
    case 0x5ae78e: fn_005ae78e(c); return true;
    case 0x5ae79b: fn_005ae79b(c); return true;
    case 0x5ae7aa: fn_005ae7aa(c); return true;
    case 0x5ae7ba: fn_005ae7ba(c); return true;
    case 0x5ae7cf: fn_005ae7cf(c); return true;
    case 0x5ae7dc: fn_005ae7dc(c); return true;
    case 0x5ae7eb: fn_005ae7eb(c); return true;
    case 0x5ae7fb: fn_005ae7fb(c); return true;
    case 0x5ae810: fn_005ae810(c); return true;
    case 0x5ae81f: fn_005ae81f(c); return true;
    case 0x5ae830: fn_005ae830(c); return true;
    case 0x5ae83e: fn_005ae83e(c); return true;
    case 0x5ae848: fn_005ae848(c); return true;
    case 0x5ae852: fn_005ae852(c); return true;
    case 0x5ae860: fn_005ae860(c); return true;
    case 0x5ae874: fn_005ae874(c); return true;
    case 0x5ae889: fn_005ae889(c); return true;
    case 0x5ae8a3: fn_005ae8a3(c); return true;
    case 0x5ae8ac: fn_005ae8ac(c); return true;
    case 0x5ae8c5: fn_005ae8c5(c); return true;
    case 0x5ae8d4: fn_005ae8d4(c); return true;
    case 0x5ae8d5: fn_005ae8d5(c); return true;
    case 0x5ae8e0: fn_005ae8e0(c); return true;
    case 0x5ae8e8: fn_005ae8e8(c); return true;
    case 0x5ae8ef: fn_005ae8ef(c); return true;
    case 0x5ae8f5: fn_005ae8f5(c); return true;
    case 0x5ae8f8: fn_005ae8f8(c); return true;
    case 0x5ae900: fn_005ae900(c); return true;
    case 0x5ae91c: fn_005ae91c(c); return true;
    case 0x5ae923: fn_005ae923(c); return true;
    case 0x5ae92b: fn_005ae92b(c); return true;
    case 0x5ae936: fn_005ae936(c); return true;
    case 0x5ae940: fn_005ae940(c); return true;
    case 0x5ae951: fn_005ae951(c); return true;
    case 0x5ae95a: fn_005ae95a(c); return true;
    case 0x5ae968: fn_005ae968(c); return true;
    case 0x5ae96f: fn_005ae96f(c); return true;
    case 0x5ae97a: fn_005ae97a(c); return true;
    case 0x5ae98e: fn_005ae98e(c); return true;
    case 0x5ae999: fn_005ae999(c); return true;
    case 0x5ae9ad: fn_005ae9ad(c); return true;
    case 0x5ae9b9: fn_005ae9b9(c); return true;
    case 0x5ae9c0: fn_005ae9c0(c); return true;
    case 0x5ae9c7: fn_005ae9c7(c); return true;
    case 0x5ae9ce: fn_005ae9ce(c); return true;
    case 0x5ae9d5: fn_005ae9d5(c); return true;
    case 0x5ae9dc: fn_005ae9dc(c); return true;
    case 0x5ae9e6: fn_005ae9e6(c); return true;
    case 0x5ae9f9: fn_005ae9f9(c); return true;
    case 0x5aea00: fn_005aea00(c); return true;
    case 0x5aea0c: fn_005aea0c(c); return true;
    case 0x5aea1b: fn_005aea1b(c); return true;
    case 0x5aea27: fn_005aea27(c); return true;
    case 0x5aea36: fn_005aea36(c); return true;
    case 0x5aea47: fn_005aea47(c); return true;
    case 0x5aea72: fn_005aea72(c); return true;
    case 0x5aea92: fn_005aea92(c); return true;
    case 0x5aeaa1: fn_005aeaa1(c); return true;
    case 0x5aeab0: fn_005aeab0(c); return true;
    case 0x5aeac5: fn_005aeac5(c); return true;
    case 0x5aead7: fn_005aead7(c); return true;
    case 0x5aeaea: fn_005aeaea(c); return true;
    case 0x5aeaf9: fn_005aeaf9(c); return true;
    case 0x5aeb05: fn_005aeb05(c); return true;
    case 0x5aeb10: fn_005aeb10(c); return true;
    case 0x5aeb1e: fn_005aeb1e(c); return true;
    case 0x5aeb29: fn_005aeb29(c); return true;
    case 0x5aeb40: fn_005aeb40(c); return true;
    case 0x5aeb45: fn_005aeb45(c); return true;
    case 0x5aeb4a: fn_005aeb4a(c); return true;
    case 0x5aeb4f: fn_005aeb4f(c); return true;
    case 0x5aeb5c: fn_005aeb5c(c); return true;
    case 0x5aeb6b: fn_005aeb6b(c); return true;
    case 0x5aeb7b: fn_005aeb7b(c); return true;
    case 0x5aeb90: fn_005aeb90(c); return true;
    case 0x5aeb9d: fn_005aeb9d(c); return true;
    case 0x5aebac: fn_005aebac(c); return true;
    case 0x5aebbc: fn_005aebbc(c); return true;
    case 0x5aebd1: fn_005aebd1(c); return true;
    case 0x5aebdd: fn_005aebdd(c); return true;
    case 0x5aebe3: fn_005aebe3(c); return true;
    case 0x5aebe9: fn_005aebe9(c); return true;
    case 0x5aebfa: fn_005aebfa(c); return true;
    case 0x5aec0a: fn_005aec0a(c); return true;
    case 0x5aec1f: fn_005aec1f(c); return true;
    case 0x5aec26: fn_005aec26(c); return true;
    case 0x5aec34: fn_005aec34(c); return true;
    case 0x5aec44: fn_005aec44(c); return true;
    case 0x5aec52: fn_005aec52(c); return true;
    case 0x5aec62: fn_005aec62(c); return true;
    case 0x5aec77: fn_005aec77(c); return true;
    case 0x5aec7e: fn_005aec7e(c); return true;
    case 0x5aec89: fn_005aec89(c); return true;
    case 0x5aec9b: fn_005aec9b(c); return true;
    case 0x5aeca2: fn_005aeca2(c); return true;
    case 0x5aeca9: fn_005aeca9(c); return true;
    case 0x5aecb1: fn_005aecb1(c); return true;
    case 0x5aecc1: fn_005aecc1(c); return true;
    case 0x5aecd0: fn_005aecd0(c); return true;
    case 0x5aece0: fn_005aece0(c); return true;
    case 0x5aece5: fn_005aece5(c); return true;
    case 0x5aeced: fn_005aeced(c); return true;
    case 0x5aecfa: fn_005aecfa(c); return true;
    case 0x5aed00: fn_005aed00(c); return true;
    case 0x5aed08: fn_005aed08(c); return true;
    case 0x5aed30: fn_005aed30(c); return true;
    case 0x5aed40: fn_005aed40(c); return true;
    case 0x5aed50: fn_005aed50(c); return true;
    case 0x5aed59: fn_005aed59(c); return true;
    case 0x5aed63: fn_005aed63(c); return true;
    case 0x5aed68: fn_005aed68(c); return true;
    case 0x5aed72: fn_005aed72(c); return true;
    case 0x5aed77: fn_005aed77(c); return true;
    case 0x5aed81: fn_005aed81(c); return true;
    case 0x5aed86: fn_005aed86(c); return true;
    case 0x5aed90: fn_005aed90(c); return true;
    case 0x5aed95: fn_005aed95(c); return true;
    case 0x5aed9f: fn_005aed9f(c); return true;
    case 0x5aeda4: fn_005aeda4(c); return true;
    case 0x5aedab: fn_005aedab(c); return true;
    case 0x5aedb0: fn_005aedb0(c); return true;
    case 0x5aedba: fn_005aedba(c); return true;
    case 0x5aedc1: fn_005aedc1(c); return true;
    case 0x5aedc8: fn_005aedc8(c); return true;
    case 0x5aedcc: fn_005aedcc(c); return true;
    case 0x5aedd3: fn_005aedd3(c); return true;
    case 0x5aede0: fn_005aede0(c); return true;
    case 0x5aede8: fn_005aede8(c); return true;
    case 0x5aedef: fn_005aedef(c); return true;
    case 0x5aedf5: fn_005aedf5(c); return true;
    case 0x5aedf8: fn_005aedf8(c); return true;
    case 0x5aee00: fn_005aee00(c); return true;
    case 0x5aee0d: fn_005aee0d(c); return true;
    case 0x5aee14: fn_005aee14(c); return true;
    case 0x5aee1c: fn_005aee1c(c); return true;
    case 0x5aee28: fn_005aee28(c); return true;
    case 0x5aee36: fn_005aee36(c); return true;
    case 0x5aee47: fn_005aee47(c); return true;
    case 0x5aee50: fn_005aee50(c); return true;
    case 0x5aee5a: fn_005aee5a(c); return true;
    case 0x5aee61: fn_005aee61(c); return true;
    case 0x5aee6c: fn_005aee6c(c); return true;
    case 0x5aee80: fn_005aee80(c); return true;
    case 0x5aee8b: fn_005aee8b(c); return true;
    case 0x5aee9f: fn_005aee9f(c); return true;
    case 0x5aeea9: fn_005aeea9(c); return true;
    case 0x5aeeb0: fn_005aeeb0(c); return true;
    case 0x5aeeb7: fn_005aeeb7(c); return true;
    case 0x5aeebe: fn_005aeebe(c); return true;
    case 0x5aeec5: fn_005aeec5(c); return true;
    case 0x5aeecc: fn_005aeecc(c); return true;
    case 0x5aeed6: fn_005aeed6(c); return true;
    case 0x5aeee2: fn_005aeee2(c); return true;
    case 0x5aeeee: fn_005aeeee(c); return true;
    case 0x5aeefd: fn_005aeefd(c); return true;
    case 0x5aef09: fn_005aef09(c); return true;
    case 0x5aef18: fn_005aef18(c); return true;
    case 0x5aef29: fn_005aef29(c); return true;
    case 0x5aef30: fn_005aef30(c); return true;
    case 0x5aef35: fn_005aef35(c); return true;
    case 0x5aef3f: fn_005aef3f(c); return true;
    case 0x5aef46: fn_005aef46(c); return true;
    case 0x5aef50: fn_005aef50(c); return true;
    case 0x5aef57: fn_005aef57(c); return true;
    case 0x5aef59: fn_005aef59(c); return true;
    case 0x5aef5e: fn_005aef5e(c); return true;
    case 0x5aef7e: fn_005aef7e(c); return true;
    case 0x5aef87: fn_005aef87(c); return true;
    case 0x5aef91: fn_005aef91(c); return true;
    case 0x5aef98: fn_005aef98(c); return true;
    case 0x5aefa0: fn_005aefa0(c); return true;
    case 0x5aefb0: fn_005aefb0(c); return true;
    case 0x5aefb9: fn_005aefb9(c); return true;
    case 0x5aefc4: fn_005aefc4(c); return true;
    case 0x5aefcd: fn_005aefcd(c); return true;
    case 0x5aefd5: fn_005aefd5(c); return true;
    case 0x5aefdb: fn_005aefdb(c); return true;
    case 0x5aefec: fn_005aefec(c); return true;
    case 0x5aeff3: fn_005aeff3(c); return true;
    case 0x5aeff4: fn_005aeff4(c); return true;
    case 0x5aeff9: fn_005aeff9(c); return true;
    case 0x5aeffd: fn_005aeffd(c); return true;
    case 0x5af002: fn_005af002(c); return true;
    case 0x5af00c: fn_005af00c(c); return true;
    case 0x5af013: fn_005af013(c); return true;
    case 0x5af01a: fn_005af01a(c); return true;
    case 0x5af01e: fn_005af01e(c); return true;
    case 0x5af025: fn_005af025(c); return true;
    case 0x5af02a: fn_005af02a(c); return true;
    case 0x5af02d: fn_005af02d(c); return true;
    case 0x5af032: fn_005af032(c); return true;
    case 0x5af03c: fn_005af03c(c); return true;
    case 0x5af043: fn_005af043(c); return true;
    case 0x5af04a: fn_005af04a(c); return true;
    case 0x5af04e: fn_005af04e(c); return true;
    case 0x5af055: fn_005af055(c); return true;
    case 0x5af05a: fn_005af05a(c); return true;
    case 0x5af05d: fn_005af05d(c); return true;
    case 0x5af062: fn_005af062(c); return true;
    case 0x5af06c: fn_005af06c(c); return true;
    case 0x5af073: fn_005af073(c); return true;
    case 0x5af07a: fn_005af07a(c); return true;
    case 0x5af07e: fn_005af07e(c); return true;
    case 0x5af085: fn_005af085(c); return true;
    case 0x5af08a: fn_005af08a(c); return true;
    case 0x5af08d: fn_005af08d(c); return true;
    case 0x5af092: fn_005af092(c); return true;
    case 0x5af09c: fn_005af09c(c); return true;
    case 0x5af0a3: fn_005af0a3(c); return true;
    case 0x5af0aa: fn_005af0aa(c); return true;
    case 0x5af0ae: fn_005af0ae(c); return true;
    case 0x5af0b5: fn_005af0b5(c); return true;
    case 0x5af0ba: fn_005af0ba(c); return true;
    case 0x5af0c0: fn_005af0c0(c); return true;
    case 0x5af0c8: fn_005af0c8(c); return true;
    case 0x5af0f0: fn_005af0f0(c); return true;
    case 0x5af100: fn_005af100(c); return true;
    case 0x5af110: fn_005af110(c); return true;
    case 0x5af117: fn_005af117(c); return true;
    case 0x5af11f: fn_005af11f(c); return true;
    case 0x5af12a: fn_005af12a(c); return true;
    case 0x5af132: fn_005af132(c); return true;
    case 0x5af13f: fn_005af13f(c); return true;
    case 0x5af146: fn_005af146(c); return true;
    case 0x5af14d: fn_005af14d(c); return true;
    case 0x5af151: fn_005af151(c); return true;
    case 0x5af15a: fn_005af15a(c); return true;
    case 0x5af16d: fn_005af16d(c); return true;
    case 0x5af178: fn_005af178(c); return true;
    case 0x5af180: fn_005af180(c); return true;
    case 0x5af184: fn_005af184(c); return true;
    case 0x5af189: fn_005af189(c); return true;
    case 0x5af18e: fn_005af18e(c); return true;
    case 0x5af199: fn_005af199(c); return true;
    case 0x5af19b: fn_005af19b(c); return true;
    case 0x5af19f: fn_005af19f(c); return true;
    case 0x5af1a6: fn_005af1a6(c); return true;
    case 0x5af1ae: fn_005af1ae(c); return true;
    case 0x5af1b0: fn_005af1b0(c); return true;
    case 0x5af1b7: fn_005af1b7(c); return true;
    case 0x5af1ba: fn_005af1ba(c); return true;
    case 0x5af1c4: fn_005af1c4(c); return true;
    case 0x5af1cd: fn_005af1cd(c); return true;
    case 0x5af1d4: fn_005af1d4(c); return true;
    case 0x5af1da: fn_005af1da(c); return true;
    case 0x5af1ea: fn_005af1ea(c); return true;
    case 0x5af1ee: fn_005af1ee(c); return true;
    case 0x5af1ff: fn_005af1ff(c); return true;
    case 0x5af208: fn_005af208(c); return true;
    case 0x5af210: fn_005af210(c); return true;
    case 0x5af217: fn_005af217(c); return true;
    case 0x5af21e: fn_005af21e(c); return true;
    case 0x5af225: fn_005af225(c); return true;
    case 0x5af22c: fn_005af22c(c); return true;
    case 0x5af233: fn_005af233(c); return true;
    case 0x5af236: fn_005af236(c); return true;
    case 0x5af240: fn_005af240(c); return true;
    case 0x5af249: fn_005af249(c); return true;
    case 0x5af253: fn_005af253(c); return true;
    case 0x5af258: fn_005af258(c); return true;
    case 0x5af262: fn_005af262(c); return true;
    case 0x5af267: fn_005af267(c); return true;
    case 0x5af271: fn_005af271(c); return true;
    case 0x5af276: fn_005af276(c); return true;
    case 0x5af280: fn_005af280(c); return true;
    case 0x5af285: fn_005af285(c); return true;
    case 0x5af28c: fn_005af28c(c); return true;
    case 0x5af290: fn_005af290(c); return true;
    case 0x5af298: fn_005af298(c); return true;
    case 0x5af29c: fn_005af29c(c); return true;
    case 0x5af2c5: fn_005af2c5(c); return true;
    case 0x5af2cc: fn_005af2cc(c); return true;
    case 0x5af2e0: fn_005af2e0(c); return true;
    case 0x5af2ee: fn_005af2ee(c); return true;
    case 0x5af2f2: fn_005af2f2(c); return true;
    case 0x5af2fb: fn_005af2fb(c); return true;
    case 0x5af321: fn_005af321(c); return true;
    case 0x5af32a: fn_005af32a(c); return true;
    case 0x5af330: fn_005af330(c); return true;
    case 0x5af337: fn_005af337(c); return true;
    case 0x5af340: fn_005af340(c); return true;
    case 0x5af34a: fn_005af34a(c); return true;
    case 0x5af351: fn_005af351(c); return true;
    case 0x5af358: fn_005af358(c); return true;
    case 0x5af362: fn_005af362(c); return true;
    case 0x5af36c: fn_005af36c(c); return true;
    case 0x5af370: fn_005af370(c); return true;
    case 0x5af375: fn_005af375(c); return true;
    case 0x5af37a: fn_005af37a(c); return true;
    case 0x5af380: fn_005af380(c); return true;
    case 0x5af38a: fn_005af38a(c); return true;
    case 0x5af391: fn_005af391(c); return true;
    case 0x5af398: fn_005af398(c); return true;
    case 0x5af39c: fn_005af39c(c); return true;
    case 0x5af3a3: fn_005af3a3(c); return true;
    case 0x5af3b0: fn_005af3b0(c); return true;
    case 0x5af3ba: fn_005af3ba(c); return true;
    case 0x5af3c1: fn_005af3c1(c); return true;
    case 0x5af3c8: fn_005af3c8(c); return true;
    case 0x5af3cc: fn_005af3cc(c); return true;
    case 0x5af3d3: fn_005af3d3(c); return true;
    case 0x5af3e0: fn_005af3e0(c); return true;
    case 0x5af3e8: fn_005af3e8(c); return true;
    case 0x5af3ef: fn_005af3ef(c); return true;
    case 0x5af3f5: fn_005af3f5(c); return true;
    case 0x5af3f8: fn_005af3f8(c); return true;
    case 0x5af400: fn_005af400(c); return true;
    case 0x5af40c: fn_005af40c(c); return true;
    case 0x5af419: fn_005af419(c); return true;
    case 0x5af420: fn_005af420(c); return true;
    case 0x5af42c: fn_005af42c(c); return true;
    case 0x5af433: fn_005af433(c); return true;
    case 0x5af437: fn_005af437(c); return true;
    case 0x5af43e: fn_005af43e(c); return true;
    case 0x5af446: fn_005af446(c); return true;
    case 0x5af44b: fn_005af44b(c); return true;
    case 0x5af457: fn_005af457(c); return true;
    case 0x5af46a: fn_005af46a(c); return true;
    case 0x5af46e: fn_005af46e(c); return true;
    case 0x5af478: fn_005af478(c); return true;
    case 0x5af47f: fn_005af47f(c); return true;
    case 0x5af487: fn_005af487(c); return true;
    case 0x5af490: fn_005af490(c); return true;
    case 0x5af49a: fn_005af49a(c); return true;
    case 0x5af4ab: fn_005af4ab(c); return true;
    case 0x5af4b4: fn_005af4b4(c); return true;
    case 0x5af4be: fn_005af4be(c); return true;
    case 0x5af4c5: fn_005af4c5(c); return true;
    case 0x5af4d0: fn_005af4d0(c); return true;
    case 0x5af4d8: fn_005af4d8(c); return true;
    case 0x5af4ec: fn_005af4ec(c); return true;
    case 0x5af4f7: fn_005af4f7(c); return true;
    case 0x5af50b: fn_005af50b(c); return true;
    case 0x5af517: fn_005af517(c); return true;
    case 0x5af51b: fn_005af51b(c); return true;
    case 0x5af525: fn_005af525(c); return true;
    case 0x5af52f: fn_005af52f(c); return true;
    case 0x5af53b: fn_005af53b(c); return true;
    case 0x5af54a: fn_005af54a(c); return true;
    case 0x5af556: fn_005af556(c); return true;
    case 0x5af565: fn_005af565(c); return true;
    case 0x5af576: fn_005af576(c); return true;
    default: return false;
    }
}
