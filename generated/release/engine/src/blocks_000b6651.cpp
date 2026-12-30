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
__attribute__((noinline)) void fn_004b6651(X86 *RECOMP_CTX c) {
    {   /* 004b6651 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004b6652 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004b6653 RET 0x8 */
}
__attribute__((noinline)) void fn_004b6660(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004b6660 MOV DL,byte ptr [ESP + 0x4] */
    {   /* 004b6664 CMP DL,0x4 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6667u; recomp_jump(c, 0x4b66d0u); return; }  /* 004b6667 JAE 0x4b66d0 */
    c->eip = 0x4b6667u; recomp_jump(c, 0x4b6669u); return;
}
__attribute__((noinline)) void fn_004b6669(X86 *RECOMP_CTX c) {
    {   /* 004b6669 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[4] + 0xcu))) & 0xffffu);  /* 004b666a MOV DI,word ptr [ESP + 0xc] */
    {   /* 004b666f CMP DI,0x121 */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6674u; recomp_jump(c, 0x4b66cfu); return; }  /* 004b6674 JAE 0x4b66cf */
    c->eip = 0x4b6674u; recomp_jump(c, 0x4b6676u); return;
}
__attribute__((noinline)) void fn_004b6676(X86 *RECOMP_CTX c) {
    {   /* 004b6676 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[4] + 0x14u))) & 0xffffu);  /* 004b6677 MOV SI,word ptr [ESP + 0x14] */
    {   /* 004b667c CMP SI,0x8 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6680u; recomp_jump(c, 0x4b66ceu); return; }  /* 004b6680 JAE 0x4b66ce */
    c->eip = 0x4b6680u; recomp_jump(c, 0x4b6682u); return;
}
__attribute__((noinline)) void fn_004b6682(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 004b6682 MOV ECX,dword ptr [ECX + 0x24] */
    {   /* 004b6685 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6687u; recomp_jump(c, 0x4b66ceu); return; }  /* 004b6687 JE 0x4b66ce */
    c->eip = 0x4b6687u; recomp_jump(c, 0x4b6689u); return;
}
__attribute__((noinline)) void fn_004b6689(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 004b6689 FLD float ptr [ESP + 0x18] */
    {   /* 004b668d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004b6693 FNSTSW AX */
    {   /* 004b6695 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)((uint8_t)c->r[2]);  /* 004b6698 MOVZX EAX,DL */
    if (!c->eflags_zf) { c->eip = 0x4b669bu; recomp_jump(c, 0x4b66b6u); return; }  /* 004b669b JNE 0x4b66b6 */
    c->eip = 0x4b669bu; recomp_jump(c, 0x4b669du); return;
}
__attribute__((noinline)) void fn_004b669d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u + 0x40u));  /* 004b669d MOV EAX,dword ptr [ECX + EAX*0x4 + 0x40] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 004b66a1 FLD float ptr [ESP + 0x18] */
    c->r[2] = (uint32_t)((uint16_t)c->r[7]);  /* 004b66a5 MOVZX EDX,DI */
    c->r[2] = rd32((c->r[0] + c->r[2] * 4u));  /* 004b66a8 MOV EDX,dword ptr [EAX + EDX*0x4] */
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 004b66ab MOVZX ECX,SI */
    {   /* 004b66ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004b66af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004b66b0 FSTP float ptr [EDX + ECX*0x4] */
        wrf32((c->r[2] + c->r[1] * 4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004b66b3 RET 0x10 */
}
__attribute__((noinline)) void fn_004b66b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + c->r[0] * 4u + 0x40u));  /* 004b66b6 MOV ECX,dword ptr [ECX + EAX*0x4 + 0x40] */
    {   /* 004b66ba TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b66bcu; recomp_jump(c, 0x4b66ceu); return; }  /* 004b66bc JE 0x4b66ce */
    c->eip = 0x4b66bcu; recomp_jump(c, 0x4b66beu); return;
}
__attribute__((noinline)) void fn_004b66be(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[7]);  /* 004b66be MOVZX EDX,DI */
    c->r[1] = rd32((c->r[1] + c->r[2] * 4u));  /* 004b66c1 MOV ECX,dword ptr [ECX + EDX*0x4] */
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 004b66c4 MOVZX EAX,SI */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(0x0u));  /* 004b66c7 MOV dword ptr [ECX + EAX*0x4],0x0 */
    c->eip = 0x4b66c7u; recomp_jump(c, 0x4b66ceu); return;
}
__attribute__((noinline)) void fn_004b66ce(X86 *RECOMP_CTX c) {
    {   /* 004b66ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4b66ceu; recomp_jump(c, 0x4b66cfu); return;
}
__attribute__((noinline)) void fn_004b66cf(X86 *RECOMP_CTX c) {
    {   /* 004b66cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4b66cfu; recomp_jump(c, 0x4b66d0u); return;
}
__attribute__((noinline)) void fn_004b66d0(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004b66d0 RET 0x10 */
}
__attribute__((noinline)) void fn_004b66e0(X86 *RECOMP_CTX c) {
    {   /* 004b66e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 004b66e1 MOV BL,byte ptr [ESP + 0x8] */
    {   /* 004b66e5 CMP BL,0x4 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b66e8u; recomp_jump(c, 0x4b6835u); return; }  /* 004b66e8 JAE 0x4b6835 */
    c->eip = 0x4b66e8u; recomp_jump(c, 0x4b66eeu); return;
}
__attribute__((noinline)) void fn_004b66ee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0xcu))) & 0xffffu);  /* 004b66ee MOV AX,word ptr [ESP + 0xc] */
    {   /* 004b66f3 CMP AX,0x8 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b66f7u; recomp_jump(c, 0x4b6835u); return; }  /* 004b66f7 JAE 0x4b6835 */
    c->eip = 0x4b66f7u; recomp_jump(c, 0x4b66fdu); return;
}
__attribute__((noinline)) void fn_004b66fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004b66fd MOV EDX,dword ptr [ECX + 0x24] */
    {   /* 004b6700 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6702u; recomp_jump(c, 0x4b6835u); return; }  /* 004b6702 JE 0x4b6835 */
    c->eip = 0x4b6702u; recomp_jump(c, 0x4b6708u); return;
}
__attribute__((noinline)) void fn_004b6708(X86 *RECOMP_CTX c) {
    {   /* 004b6708 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004b6709 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004b670a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)((uint16_t)c->r[0]);  /* 004b670b MOVZX EDI,AX */
    {   /* 004b670e CMP EDI,0x7 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 004b6711 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4b6715u; recomp_jump(c, 0x4b6746u); return; }  /* 004b6715 JGE 0x4b6746 */
    c->eip = 0x4b6715u; recomp_jump(c, 0x4b6717u); return;
}
__attribute__((noinline)) void fn_004b6717(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)((uint8_t)c->r[3]);  /* 004b6717 MOVZX ESI,BL */
    c->r[6] = (c->r[6] * 4u + 0x30u);  /* 004b671a LEA ESI,dword ptr [ESI*0x4 + 0x30] */
    c->r[0] = c->r[7] * 4u;  /* 004b6721 LEA EAX,dword ptr [EDI*0x4] */
    c->eip = 0x4b6728u; recomp_jump(c, 0x4b6730u); return;  /* 004b6728 JMP 0x4b6730 */
}
__attribute__((noinline)) void fn_004b6730(X86 *RECOMP_CTX c) {
L_004b6730: ;
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004b6730 MOV EDX,dword ptr [ECX + 0x24] */
    c->r[2] = rd32((c->r[6] + c->r[2]));  /* 004b6733 MOV EDX,dword ptr [ESI + EDX*0x1] */
    c->r[5] = rd32((c->r[2] + c->r[0] + 0x4u));  /* 004b6736 MOV EBP,dword ptr [EDX + EAX*0x1 + 0x4] */
    {   /* 004b673a ADD EDX,EAX */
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
    {   /* 004b673c ADD EAX,0x4 */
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
    {   /* 004b673f CMP EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 004b6742 MOV dword ptr [EDX],EBP */
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x004b6730u); }  /* 004b6744 JL 0x4b6730 */
    c->eip = 0x4b6744u; recomp_jump(c, 0x4b6746u); return;
}
__attribute__((noinline)) void fn_004b6746(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6746 MOV EAX,dword ptr [ECX + 0x24] */
    c->r[6] = (uint32_t)((uint8_t)c->r[3]);  /* 004b6749 MOVZX ESI,BL */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u + 0x30u));  /* 004b674c MOV EAX,dword ptr [EAX + ESI*0x4 + 0x30] */
    {   /* 004b6750 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[2]));  /* 004b6752 MOV dword ptr [EAX + 0x1c],EDX */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6755 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b6758 CMP dword ptr [EAX + ESI*0x4 + 0x40],EDX */
        uint32_t ad_ = (c->r[0] + c->r[6] * 4u + 0x40u);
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
    if (c->eflags_zf) { c->eip = 0x4b675cu; recomp_jump(c, 0x4b6832u); return; }  /* 004b675c JE 0x4b6832 */
    c->eip = 0x4b675cu; recomp_jump(c, 0x4b6762u); return;
}
__attribute__((noinline)) void fn_004b6762(X86 *RECOMP_CTX c) {
    c->r[5] = 0x7u;  /* 004b6762 MOV EBP,0x7 */
    {   /* 004b6767 SUB EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 004b6769 MOV dword ptr [ESP + 0x18],EBP */
    c->r[1] = c->r[1];  /* 004b676d LEA ECX,dword ptr [ECX] */
    c->eip = 0x4b676du; recomp_jump(c, 0x4b6770u); return;
}
__attribute__((noinline)) void fn_004b6770(X86 *RECOMP_CTX c) {
    {   /* 004b6770 CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[7];  /* 004b6773 MOV EBX,EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4b6775u; recomp_jump(c, 0x4b67e8u); return; }  /* 004b6775 JL 0x4b67e8 */
    c->eip = 0x4b6775u; recomp_jump(c, 0x4b6777u); return;
}
__attribute__((noinline)) void fn_004b6777(X86 *RECOMP_CTX c) {
    c->r[7] = 0x3u;  /* 004b6777 MOV EDI,0x3 */
    {   /* 004b677c SUB EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = shr32_f(c, c->r[7], 0x2u);  /* 004b677e SHR EDI,0x2 */
    c->r[0] = (c->r[3] * 4u + 0x8u);  /* 004b6781 LEA EAX,dword ptr [EBX*0x4 + 0x8] */
    c->r[3] = (c->r[3] + c->r[7] * 4u + 0x4u);  /* 004b6788 LEA EBX,dword ptr [EBX + EDI*0x4 + 0x4] */
    c->r[4] = c->r[4];  /* 004b678c LEA ESP,dword ptr [ESP] */
    c->eip = 0x4b678cu; recomp_jump(c, 0x4b6790u); return;
}
__attribute__((noinline)) void fn_004b6790(X86 *RECOMP_CTX c) {
L_004b6790: ;
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 004b6790 MOV EDI,dword ptr [ECX + 0x24] */
    c->r[7] = rd32((c->r[7] + c->r[6] * 4u + 0x40u));  /* 004b6793 MOV EDI,dword ptr [EDI + ESI*0x4 + 0x40] */
    c->r[7] = rd32((c->r[7] + c->r[2]));  /* 004b6797 MOV EDI,dword ptr [EDI + EDX*0x1] */
    c->r[5] = rd32((c->r[7] + c->r[0] + 0xfffffffcu));  /* 004b679a MOV EBP,dword ptr [EDI + EAX*0x1 + -0x4] */
    c->r[7] = (c->r[7] + c->r[0] + 0xfffffff8u);  /* 004b679e LEA EDI,dword ptr [EDI + EAX*0x1 + -0x8] */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 004b67a2 MOV dword ptr [EDI],EBP */
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 004b67a4 MOV EDI,dword ptr [ECX + 0x24] */
    c->r[7] = rd32((c->r[7] + c->r[6] * 4u + 0x40u));  /* 004b67a7 MOV EDI,dword ptr [EDI + ESI*0x4 + 0x40] */
    c->r[7] = rd32((c->r[2] + c->r[7]));  /* 004b67ab MOV EDI,dword ptr [EDX + EDI*0x1] */
    c->r[5] = rd32((c->r[0] + c->r[7]));  /* 004b67ae MOV EBP,dword ptr [EAX + EDI*0x1] */
    wr32((c->r[0] + c->r[7] + 0xfffffffcu), (uint32_t)(c->r[5]));  /* 004b67b1 MOV dword ptr [EAX + EDI*0x1 + -0x4],EBP */
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 004b67b5 MOV EDI,dword ptr [ECX + 0x24] */
    c->r[7] = rd32((c->r[7] + c->r[6] * 4u + 0x40u));  /* 004b67b8 MOV EDI,dword ptr [EDI + ESI*0x4 + 0x40] */
    c->r[7] = rd32((c->r[2] + c->r[7]));  /* 004b67bc MOV EDI,dword ptr [EDX + EDI*0x1] */
    c->r[5] = rd32((c->r[0] + c->r[7] + 0x4u));  /* 004b67bf MOV EBP,dword ptr [EAX + EDI*0x1 + 0x4] */
    wr32((c->r[0] + c->r[7]), (uint32_t)(c->r[5]));  /* 004b67c3 MOV dword ptr [EAX + EDI*0x1],EBP */
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 004b67c6 MOV EDI,dword ptr [ECX + 0x24] */
    c->r[7] = rd32((c->r[7] + c->r[6] * 4u + 0x40u));  /* 004b67c9 MOV EDI,dword ptr [EDI + ESI*0x4 + 0x40] */
    c->r[7] = rd32((c->r[2] + c->r[7]));  /* 004b67cd MOV EDI,dword ptr [EDX + EDI*0x1] */
    c->r[5] = rd32((c->r[0] + c->r[7] + 0x8u));  /* 004b67d0 MOV EBP,dword ptr [EAX + EDI*0x1 + 0x8] */
    wr32((c->r[0] + c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 004b67d4 MOV dword ptr [EAX + EDI*0x1 + 0x4],EBP */
    {   /* 004b67d8 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 004b67db CMP EAX,0x18 */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x004b6790u); }  /* 004b67de JL 0x4b6790 */
    c->eip = 0x4b67deu; recomp_jump(c, 0x4b67e0u); return;
}
__attribute__((noinline)) void fn_004b67e0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 004b67e0 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004b67e4 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x4b67e4u; recomp_jump(c, 0x4b67e8u); return;
}
__attribute__((noinline)) void fn_004b67e8(X86 *RECOMP_CTX c) {
    {   /* 004b67e8 CMP EBX,0x7 */
        uint32_t a_ = c->r[3], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4b67ebu; recomp_jump(c, 0x4b6812u); return; }  /* 004b67eb JGE 0x4b6812 */
    c->eip = 0x4b67ebu; recomp_jump(c, 0x4b67edu); return;
}
__attribute__((noinline)) void fn_004b67ed(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3] * 4u;  /* 004b67ed LEA EAX,dword ptr [EBX*0x4] */
    c->eip = 0x4b67edu; recomp_jump(c, 0x4b67f4u); return;
}
__attribute__((noinline)) void fn_004b67f4(X86 *RECOMP_CTX c) {
L_004b67f4: ;
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 004b67f4 MOV EDI,dword ptr [ECX + 0x24] */
    c->r[7] = rd32((c->r[7] + c->r[6] * 4u + 0x40u));  /* 004b67f7 MOV EDI,dword ptr [EDI + ESI*0x4 + 0x40] */
    c->r[7] = rd32((c->r[7] + c->r[2]));  /* 004b67fb MOV EDI,dword ptr [EDI + EDX*0x1] */
    c->r[3] = rd32((c->r[7] + c->r[0] + 0x4u));  /* 004b67fe MOV EBX,dword ptr [EDI + EAX*0x1 + 0x4] */
    {   /* 004b6802 ADD EDI,EAX */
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
    {   /* 004b6804 ADD EAX,0x4 */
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
    {   /* 004b6807 CMP EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 004b680a MOV dword ptr [EDI],EBX */
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x004b67f4u); }  /* 004b680c JL 0x4b67f4 */
    c->eip = 0x4b680cu; recomp_jump(c, 0x4b680eu); return;
}
__attribute__((noinline)) void fn_004b680e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004b680e MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x4b680eu; recomp_jump(c, 0x4b6812u); return;
}
__attribute__((noinline)) void fn_004b6812(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6812 MOV EAX,dword ptr [ECX + 0x24] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u + 0x40u));  /* 004b6815 MOV EAX,dword ptr [EAX + ESI*0x4 + 0x40] */
    c->r[0] = rd32((c->r[0] + c->r[2]));  /* 004b6819 MOV EAX,dword ptr [EAX + EDX*0x1] */
    {   /* 004b681c ADD EDX,0x4 */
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
    {   /* 004b681f CMP EDX,0x484 */
        uint32_t a_ = c->r[2], b_ = 0x484u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x1cu), (uint32_t)(0x0u));  /* 004b6825 MOV dword ptr [EAX + 0x1c],0x0 */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4b682cu; recomp_jump(c, 0x4b6770u); return; }  /* 004b682c JL 0x4b6770 */
    c->eip = 0x4b682cu; recomp_jump(c, 0x4b6832u); return;
}
__attribute__((noinline)) void fn_004b6832(X86 *RECOMP_CTX c) {
    {   /* 004b6832 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004b6833 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004b6834 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x4b6834u; recomp_jump(c, 0x4b6835u); return;
}
__attribute__((noinline)) void fn_004b6835(X86 *RECOMP_CTX c) {
    {   /* 004b6835 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004b6836 RET 0x8 */
}
__attribute__((noinline)) void fn_004b6840(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004b6840 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 004b6844 CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6846u; recomp_jump(c, 0x4b6a1du); return; }  /* 004b6846 JAE 0x4b6a1d */
    c->eip = 0x4b6846u; recomp_jump(c, 0x4b684cu); return;
}
__attribute__((noinline)) void fn_004b684c(X86 *RECOMP_CTX c) {
    {   /* 004b684c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[4] + 0xcu))) & 0xffffu);  /* 004b684d MOV DI,word ptr [ESP + 0xc] */
    {   /* 004b6852 CMP DI,0x8 */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6856u; recomp_jump(c, 0x4b6a1cu); return; }  /* 004b6856 JAE 0x4b6a1c */
    c->eip = 0x4b6856u; recomp_jump(c, 0x4b685cu); return;
}
__attribute__((noinline)) void fn_004b685c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004b685c MOV EDX,dword ptr [ECX + 0x24] */
    {   /* 004b685f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6861u; recomp_jump(c, 0x4b6a1cu); return; }  /* 004b6861 JE 0x4b6a1c */
    c->eip = 0x4b6861u; recomp_jump(c, 0x4b6867u); return;
}
__attribute__((noinline)) void fn_004b6867(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 004b6867 MOVZX EDX,AL */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b686a MOV EAX,dword ptr [ECX + 0x24] */
    c->r[7] = (uint32_t)((uint16_t)c->r[7]);  /* 004b686d MOVZX EDI,DI */
    {   /* 004b6870 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[0] + c->r[2] * 4u + 0x30u));  /* 004b6871 MOV EBX,dword ptr [EAX + EDX*0x4 + 0x30] */
    c->r[7] = shl32_f(c, c->r[7], 0x2u);  /* 004b6875 SHL EDI,0x2 */
    c->r[3] = rd32((c->r[7] + c->r[3]));  /* 004b6878 MOV EBX,dword ptr [EDI + EBX*0x1] */
    {   /* 004b687b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + c->r[2] * 4u + 0x20u));  /* 004b687c MOV ESI,dword ptr [EAX + EDX*0x4 + 0x20] */
    wr32((c->r[0] + c->r[2] * 4u + 0x20u), (uint32_t)(c->r[3]));  /* 004b6880 MOV dword ptr [EAX + EDX*0x4 + 0x20],EBX */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6884 MOV EAX,dword ptr [ECX + 0x24] */
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x30u));  /* 004b6887 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x30] */
    wr32((c->r[7] + c->r[0]), (uint32_t)(c->r[6]));  /* 004b688b MOV dword ptr [EDI + EAX*0x1],ESI */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b688e MOV EAX,dword ptr [ECX + 0x24] */
    c->r[6] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b6891 MOV ESI,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b6895 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6897u; recomp_jump(c, 0x4b6a1au); return; }  /* 004b6897 JE 0x4b6a1a */
    c->eip = 0x4b6897u; recomp_jump(c, 0x4b689du); return;
}
__attribute__((noinline)) void fn_004b689d(X86 *RECOMP_CTX c) {
    {   /* 004b689d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    ;  /* 004b689f NOP */
    c->eip = 0x4b689fu; recomp_jump(c, 0x4b68a0u); return;
}
__attribute__((noinline)) void fn_004b68a0(X86 *RECOMP_CTX c) {
    {   /* 004b68a0 CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b68a5 FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b68abu; recomp_jump(c, 0x4b68c6u); return; }  /* 004b68ab JAE 0x4b68c6 */
    c->eip = 0x4b68abu; recomp_jump(c, 0x4b68adu); return;
}
__attribute__((noinline)) void fn_004b68ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b68ad MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b68b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b68b2u; recomp_jump(c, 0x4b68c6u); return; }  /* 004b68b2 JE 0x4b68c6 */
    c->eip = 0x4b68b2u; recomp_jump(c, 0x4b68b4u); return;
}
__attribute__((noinline)) void fn_004b68b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b68b4 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b68b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b68bau; recomp_jump(c, 0x4b68c6u); return; }  /* 004b68ba JE 0x4b68c6 */
    c->eip = 0x4b68bau; recomp_jump(c, 0x4b68bcu); return;
}
__attribute__((noinline)) void fn_004b68bc(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b68bc MOVZX EBX,SI */
    fdrop(c);  /* 004b68bf FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b68c1 MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32(c->r[0]));  /* 004b68c4 FLD float ptr [EAX] */
    c->eip = 0x4b68c4u; recomp_jump(c, 0x4b68c6u); return;
}
__attribute__((noinline)) void fn_004b68c6(X86 *RECOMP_CTX c) {
    {   /* 004b68c6 CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b68cb FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b68d1u; recomp_jump(c, 0x4b68edu); return; }  /* 004b68d1 JAE 0x4b68ed */
    c->eip = 0x4b68d1u; recomp_jump(c, 0x4b68d3u); return;
}
__attribute__((noinline)) void fn_004b68d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b68d3 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b68d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b68d8u; recomp_jump(c, 0x4b68edu); return; }  /* 004b68d8 JE 0x4b68ed */
    c->eip = 0x4b68d8u; recomp_jump(c, 0x4b68dau); return;
}
__attribute__((noinline)) void fn_004b68da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b68da MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b68de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b68e0u; recomp_jump(c, 0x4b68edu); return; }  /* 004b68e0 JE 0x4b68ed */
    c->eip = 0x4b68e0u; recomp_jump(c, 0x4b68e2u); return;
}
__attribute__((noinline)) void fn_004b68e2(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b68e2 MOVZX EBX,SI */
    fdrop(c);  /* 004b68e5 FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b68e7 MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 004b68ea FLD float ptr [EAX + 0x4] */
    c->eip = 0x4b68eau; recomp_jump(c, 0x4b68edu); return;
}
__attribute__((noinline)) void fn_004b68ed(X86 *RECOMP_CTX c) {
    {   /* 004b68ed CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004b68f2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b68f4 FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b68fau; recomp_jump(c, 0x4b6916u); return; }  /* 004b68fa JAE 0x4b6916 */
    c->eip = 0x4b68fau; recomp_jump(c, 0x4b68fcu); return;
}
__attribute__((noinline)) void fn_004b68fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b68fc MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b68ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6901u; recomp_jump(c, 0x4b6916u); return; }  /* 004b6901 JE 0x4b6916 */
    c->eip = 0x4b6901u; recomp_jump(c, 0x4b6903u); return;
}
__attribute__((noinline)) void fn_004b6903(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b6903 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b6907 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6909u; recomp_jump(c, 0x4b6916u); return; }  /* 004b6909 JE 0x4b6916 */
    c->eip = 0x4b6909u; recomp_jump(c, 0x4b690bu); return;
}
__attribute__((noinline)) void fn_004b690b(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b690b MOVZX EBX,SI */
    fdrop(c);  /* 004b690e FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b6910 MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 004b6913 FLD float ptr [EAX + 0x8] */
    c->eip = 0x4b6913u; recomp_jump(c, 0x4b6916u); return;
}
__attribute__((noinline)) void fn_004b6916(X86 *RECOMP_CTX c) {
    {   /* 004b6916 CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004b691b FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b691d FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b6923u; recomp_jump(c, 0x4b693fu); return; }  /* 004b6923 JAE 0x4b693f */
    c->eip = 0x4b6923u; recomp_jump(c, 0x4b6925u); return;
}
__attribute__((noinline)) void fn_004b6925(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6925 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b6928 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b692au; recomp_jump(c, 0x4b693fu); return; }  /* 004b692a JE 0x4b693f */
    c->eip = 0x4b692au; recomp_jump(c, 0x4b692cu); return;
}
__attribute__((noinline)) void fn_004b692c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b692c MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b6930 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6932u; recomp_jump(c, 0x4b693fu); return; }  /* 004b6932 JE 0x4b693f */
    c->eip = 0x4b6932u; recomp_jump(c, 0x4b6934u); return;
}
__attribute__((noinline)) void fn_004b6934(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b6934 MOVZX EBX,SI */
    fdrop(c);  /* 004b6937 FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b6939 MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 004b693c FLD float ptr [EAX + 0xc] */
    c->eip = 0x4b693cu; recomp_jump(c, 0x4b693fu); return;
}
__attribute__((noinline)) void fn_004b693f(X86 *RECOMP_CTX c) {
    {   /* 004b693f CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004b6944 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b6946 FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b694cu; recomp_jump(c, 0x4b6968u); return; }  /* 004b694c JAE 0x4b6968 */
    c->eip = 0x4b694cu; recomp_jump(c, 0x4b694eu); return;
}
__attribute__((noinline)) void fn_004b694e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b694e MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b6951 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6953u; recomp_jump(c, 0x4b6968u); return; }  /* 004b6953 JE 0x4b6968 */
    c->eip = 0x4b6953u; recomp_jump(c, 0x4b6955u); return;
}
__attribute__((noinline)) void fn_004b6955(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b6955 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b6959 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b695bu; recomp_jump(c, 0x4b6968u); return; }  /* 004b695b JE 0x4b6968 */
    c->eip = 0x4b695bu; recomp_jump(c, 0x4b695du); return;
}
__attribute__((noinline)) void fn_004b695d(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b695d MOVZX EBX,SI */
    fdrop(c);  /* 004b6960 FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b6962 MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x10u)));  /* 004b6965 FLD float ptr [EAX + 0x10] */
    c->eip = 0x4b6965u; recomp_jump(c, 0x4b6968u); return;
}
__attribute__((noinline)) void fn_004b6968(X86 *RECOMP_CTX c) {
    {   /* 004b6968 CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004b696d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b696f FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b6975u; recomp_jump(c, 0x4b6991u); return; }  /* 004b6975 JAE 0x4b6991 */
    c->eip = 0x4b6975u; recomp_jump(c, 0x4b6977u); return;
}
__attribute__((noinline)) void fn_004b6977(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6977 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b697a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b697cu; recomp_jump(c, 0x4b6991u); return; }  /* 004b697c JE 0x4b6991 */
    c->eip = 0x4b697cu; recomp_jump(c, 0x4b697eu); return;
}
__attribute__((noinline)) void fn_004b697e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b697e MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b6982 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6984u; recomp_jump(c, 0x4b6991u); return; }  /* 004b6984 JE 0x4b6991 */
    c->eip = 0x4b6984u; recomp_jump(c, 0x4b6986u); return;
}
__attribute__((noinline)) void fn_004b6986(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b6986 MOVZX EBX,SI */
    fdrop(c);  /* 004b6989 FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b698b MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x14u)));  /* 004b698e FLD float ptr [EAX + 0x14] */
    c->eip = 0x4b698eu; recomp_jump(c, 0x4b6991u); return;
}
__attribute__((noinline)) void fn_004b6991(X86 *RECOMP_CTX c) {
    {   /* 004b6991 CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004b6996 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b6998 FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b699eu; recomp_jump(c, 0x4b69bau); return; }  /* 004b699e JAE 0x4b69ba */
    c->eip = 0x4b699eu; recomp_jump(c, 0x4b69a0u); return;
}
__attribute__((noinline)) void fn_004b69a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b69a0 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b69a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b69a5u; recomp_jump(c, 0x4b69bau); return; }  /* 004b69a5 JE 0x4b69ba */
    c->eip = 0x4b69a5u; recomp_jump(c, 0x4b69a7u); return;
}
__attribute__((noinline)) void fn_004b69a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b69a7 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b69ab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b69adu; recomp_jump(c, 0x4b69bau); return; }  /* 004b69ad JE 0x4b69ba */
    c->eip = 0x4b69adu; recomp_jump(c, 0x4b69afu); return;
}
__attribute__((noinline)) void fn_004b69af(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b69af MOVZX EBX,SI */
    fdrop(c);  /* 004b69b2 FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b69b4 MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x18u)));  /* 004b69b7 FLD float ptr [EAX + 0x18] */
    c->eip = 0x4b69b7u; recomp_jump(c, 0x4b69bau); return;
}
__attribute__((noinline)) void fn_004b69ba(X86 *RECOMP_CTX c) {
    {   /* 004b69ba CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004b69bf FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b69c1 FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b69c7u; recomp_jump(c, 0x4b69e3u); return; }  /* 004b69c7 JAE 0x4b69e3 */
    c->eip = 0x4b69c7u; recomp_jump(c, 0x4b69c9u); return;
}
__attribute__((noinline)) void fn_004b69c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b69c9 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 004b69cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b69ceu; recomp_jump(c, 0x4b69e3u); return; }  /* 004b69ce JE 0x4b69e3 */
    c->eip = 0x4b69ceu; recomp_jump(c, 0x4b69d0u); return;
}
__attribute__((noinline)) void fn_004b69d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b69d0 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    {   /* 004b69d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b69d6u; recomp_jump(c, 0x4b69e3u); return; }  /* 004b69d6 JE 0x4b69e3 */
    c->eip = 0x4b69d6u; recomp_jump(c, 0x4b69d8u); return;
}
__attribute__((noinline)) void fn_004b69d8(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 004b69d8 MOVZX EBX,SI */
    fdrop(c);  /* 004b69db FSTP ST0 */
    c->r[0] = rd32((c->r[0] + c->r[3] * 4u));  /* 004b69dd MOV EAX,dword ptr [EAX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x1cu)));  /* 004b69e0 FLD float ptr [EAX + 0x1c] */
    c->eip = 0x4b69e0u; recomp_jump(c, 0x4b69e3u); return;
}
__attribute__((noinline)) void fn_004b69e3(X86 *RECOMP_CTX c) {
    {   /* 004b69e3 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 004b69e5 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 004b69eb FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004b69f1 FNSTSW AX */
    {   /* 004b69f3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4b69f6u; recomp_jump(c, 0x4b6a00u); return; }  /* 004b69f6 JP 0x4b6a00 */
    c->eip = 0x4b69f6u; recomp_jump(c, 0x4b69f8u); return;
}
__attribute__((noinline)) void fn_004b69f8(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004b69f8 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b69fa FLD float ptr [0xa60f94] */
    c->eip = 0x4b69fau; recomp_jump(c, 0x4b6a00u); return;
}
__attribute__((noinline)) void fn_004b6a00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004b6a00 MOV EAX,dword ptr [ECX + 0x24] */
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u + 0x40u));  /* 004b6a03 MOV EAX,dword ptr [EAX + EDX*0x4 + 0x40] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 004b6a07 MOV EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 004b6a0a INC ESI */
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
    {   /* 004b6a0b FSTP float ptr [EDI + EAX*0x1] */
        wrf32((c->r[7] + c->r[0]), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004b6a0e CMP ESI,0x121 */
        uint32_t a_ = c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4b6a14u; recomp_jump(c, 0x4b68a0u); return; }  /* 004b6a14 JL 0x4b68a0 */
    c->eip = 0x4b6a14u; recomp_jump(c, 0x4b6a1au); return;
}
__attribute__((noinline)) void fn_004b6a1a(X86 *RECOMP_CTX c) {
    {   /* 004b6a1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004b6a1b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4b6a1bu; recomp_jump(c, 0x4b6a1cu); return;
}
__attribute__((noinline)) void fn_004b6a1c(X86 *RECOMP_CTX c) {
    {   /* 004b6a1c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4b6a1cu; recomp_jump(c, 0x4b6a1du); return;
}
__attribute__((noinline)) void fn_004b6a1d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004b6a1d RET 0x8 */
}
__attribute__((noinline)) void fn_004b6a20(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004b6a20 MOV AL,byte ptr [ESP + 0x4] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b6a24 FLD float ptr [0xa60f94] */
    {   /* 004b6a2a CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6a2cu; recomp_jump(c, 0x4b6bdcu); return; }  /* 004b6a2c JAE 0x4b6bdc */
    c->eip = 0x4b6a2cu; recomp_jump(c, 0x4b6a32u); return;
}
__attribute__((noinline)) void fn_004b6a32(X86 *RECOMP_CTX c) {
    {   /* 004b6a32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[4] + 0xcu))) & 0xffffu);  /* 004b6a33 MOV DI,word ptr [ESP + 0xc] */
    {   /* 004b6a38 CMP DI,0x8 */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4b6a3cu; recomp_jump(c, 0x4b6bdbu); return; }  /* 004b6a3c JAE 0x4b6bdb */
    c->eip = 0x4b6a3cu; recomp_jump(c, 0x4b6a42u); return;
}
__attribute__((noinline)) void fn_004b6a42(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004b6a42 MOV EDX,dword ptr [ECX + 0x24] */
    {   /* 004b6a45 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6a47u; recomp_jump(c, 0x4b6bdbu); return; }  /* 004b6a47 JE 0x4b6bdb */
    c->eip = 0x4b6a47u; recomp_jump(c, 0x4b6a4du); return;
}
__attribute__((noinline)) void fn_004b6a4d(X86 *RECOMP_CTX c) {
    {   /* 004b6a4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)((uint8_t)c->r[0]);  /* 004b6a4e MOVZX ESI,AL */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u + 0x30u));  /* 004b6a51 MOV EAX,dword ptr [EDX + ESI*0x4 + 0x30] */
    {   /* 004b6a55 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6a57u; recomp_jump(c, 0x4b6bdau); return; }  /* 004b6a57 JE 0x4b6bda */
    c->eip = 0x4b6a57u; recomp_jump(c, 0x4b6a5du); return;
}
__attribute__((noinline)) void fn_004b6a5d(X86 *RECOMP_CTX c) {
    {   /* 004b6a5d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (uint32_t)((uint16_t)c->r[7]);  /* 004b6a5e MOVZX EBX,DI */
    c->r[3] = shl32_f(c, c->r[3], 0x2u);  /* 004b6a61 SHL EBX,0x2 */
    {   /* 004b6a64 CMP dword ptr [EBX + EAX*0x1],0x0 */
        uint32_t ad_ = (c->r[3] + c->r[0]);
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
    if (c->eflags_zf) { c->eip = 0x4b6a68u; recomp_jump(c, 0x4b6bd9u); return; }  /* 004b6a68 JE 0x4b6bd9 */
    c->eip = 0x4b6a68u; recomp_jump(c, 0x4b6a6eu); return;
}
__attribute__((noinline)) void fn_004b6a6e(X86 *RECOMP_CTX c) {
    {   /* 004b6a6e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4b6a6eu; recomp_jump(c, 0x4b6a70u); return;
}
__attribute__((noinline)) void fn_004b6a70(X86 *RECOMP_CTX c) {
    {   /* 004b6a70 CMP AX,0x121 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 004b6a74 FLD float ptr [0xa60f94] */
    if (!c->eflags_cf) { c->eip = 0x4b6a7au; recomp_jump(c, 0x4b6a8fu); return; }  /* 004b6a7a JAE 0x4b6a8f */
    c->eip = 0x4b6a7au; recomp_jump(c, 0x4b6a7cu); return;
}
__attribute__((noinline)) void fn_004b6a7c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + c->r[6] * 4u + 0x40u));  /* 004b6a7c MOV ECX,dword ptr [EDX + ESI*0x4 + 0x40] */
    {   /* 004b6a80 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4b6a82u; recomp_jump(c, 0x4b6a8fu); return; }  /* 004b6a82 JE 0x4b6a8f */
    c->eip = 0x4b6a82u; recomp_jump(c, 0x4b6a84u); return;
}
__attribute__((noinline)) void fn_004b6a84(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint16_t)c->r[0]);  /* 004b6a84 MOVZX EDI,AX */
    fdrop(c);  /* 004b6a87 FSTP ST0 */
    c->r[1] = rd32((c->r[1] + c->r[7] * 4u));  /* 004b6a89 MOV ECX,dword ptr [ECX + EDI*0x4] */
    fpush(c, (double)rdf32((c->r[3] + c->r[1])));  /* 004b6a8c FLD float ptr [EBX + ECX*0x1] */
    c->eip = 0x4b6a8cu; recomp_jump(c, 0x4b6a8fu); return;
}
bool unit_004b6651(X86* c, uint32_t va) {
    switch (va) {
    case 0x4b6651: fn_004b6651(c); return true;
    case 0x4b6660: fn_004b6660(c); return true;
    case 0x4b6669: fn_004b6669(c); return true;
    case 0x4b6676: fn_004b6676(c); return true;
    case 0x4b6682: fn_004b6682(c); return true;
    case 0x4b6689: fn_004b6689(c); return true;
    case 0x4b669d: fn_004b669d(c); return true;
    case 0x4b66b6: fn_004b66b6(c); return true;
    case 0x4b66be: fn_004b66be(c); return true;
    case 0x4b66ce: fn_004b66ce(c); return true;
    case 0x4b66cf: fn_004b66cf(c); return true;
    case 0x4b66d0: fn_004b66d0(c); return true;
    case 0x4b66e0: fn_004b66e0(c); return true;
    case 0x4b66ee: fn_004b66ee(c); return true;
    case 0x4b66fd: fn_004b66fd(c); return true;
    case 0x4b6708: fn_004b6708(c); return true;
    case 0x4b6717: fn_004b6717(c); return true;
    case 0x4b6730: fn_004b6730(c); return true;
    case 0x4b6746: fn_004b6746(c); return true;
    case 0x4b6762: fn_004b6762(c); return true;
    case 0x4b6770: fn_004b6770(c); return true;
    case 0x4b6777: fn_004b6777(c); return true;
    case 0x4b6790: fn_004b6790(c); return true;
    case 0x4b67e0: fn_004b67e0(c); return true;
    case 0x4b67e8: fn_004b67e8(c); return true;
    case 0x4b67ed: fn_004b67ed(c); return true;
    case 0x4b67f4: fn_004b67f4(c); return true;
    case 0x4b680e: fn_004b680e(c); return true;
    case 0x4b6812: fn_004b6812(c); return true;
    case 0x4b6832: fn_004b6832(c); return true;
    case 0x4b6835: fn_004b6835(c); return true;
    case 0x4b6840: fn_004b6840(c); return true;
    case 0x4b684c: fn_004b684c(c); return true;
    case 0x4b685c: fn_004b685c(c); return true;
    case 0x4b6867: fn_004b6867(c); return true;
    case 0x4b689d: fn_004b689d(c); return true;
    case 0x4b68a0: fn_004b68a0(c); return true;
    case 0x4b68ad: fn_004b68ad(c); return true;
    case 0x4b68b4: fn_004b68b4(c); return true;
    case 0x4b68bc: fn_004b68bc(c); return true;
    case 0x4b68c6: fn_004b68c6(c); return true;
    case 0x4b68d3: fn_004b68d3(c); return true;
    case 0x4b68da: fn_004b68da(c); return true;
    case 0x4b68e2: fn_004b68e2(c); return true;
    case 0x4b68ed: fn_004b68ed(c); return true;
    case 0x4b68fc: fn_004b68fc(c); return true;
    case 0x4b6903: fn_004b6903(c); return true;
    case 0x4b690b: fn_004b690b(c); return true;
    case 0x4b6916: fn_004b6916(c); return true;
    case 0x4b6925: fn_004b6925(c); return true;
    case 0x4b692c: fn_004b692c(c); return true;
    case 0x4b6934: fn_004b6934(c); return true;
    case 0x4b693f: fn_004b693f(c); return true;
    case 0x4b694e: fn_004b694e(c); return true;
    case 0x4b6955: fn_004b6955(c); return true;
    case 0x4b695d: fn_004b695d(c); return true;
    case 0x4b6968: fn_004b6968(c); return true;
    case 0x4b6977: fn_004b6977(c); return true;
    case 0x4b697e: fn_004b697e(c); return true;
    case 0x4b6986: fn_004b6986(c); return true;
    case 0x4b6991: fn_004b6991(c); return true;
    case 0x4b69a0: fn_004b69a0(c); return true;
    case 0x4b69a7: fn_004b69a7(c); return true;
    case 0x4b69af: fn_004b69af(c); return true;
    case 0x4b69ba: fn_004b69ba(c); return true;
    case 0x4b69c9: fn_004b69c9(c); return true;
    case 0x4b69d0: fn_004b69d0(c); return true;
    case 0x4b69d8: fn_004b69d8(c); return true;
    case 0x4b69e3: fn_004b69e3(c); return true;
    case 0x4b69f8: fn_004b69f8(c); return true;
    case 0x4b6a00: fn_004b6a00(c); return true;
    case 0x4b6a1a: fn_004b6a1a(c); return true;
    case 0x4b6a1c: fn_004b6a1c(c); return true;
    case 0x4b6a1d: fn_004b6a1d(c); return true;
    case 0x4b6a20: fn_004b6a20(c); return true;
    case 0x4b6a32: fn_004b6a32(c); return true;
    case 0x4b6a42: fn_004b6a42(c); return true;
    case 0x4b6a4d: fn_004b6a4d(c); return true;
    case 0x4b6a5d: fn_004b6a5d(c); return true;
    case 0x4b6a6e: fn_004b6a6e(c); return true;
    case 0x4b6a70: fn_004b6a70(c); return true;
    case 0x4b6a7c: fn_004b6a7c(c); return true;
    case 0x4b6a84: fn_004b6a84(c); return true;
    default: return false;
    }
}
