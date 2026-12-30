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
__attribute__((noinline)) void fn_006fc7ea(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fc7ea MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fc7ee MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fc7f2 ADD ESP,0x4 */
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
    {   /* 006fc7f5 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006fc7f7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x6fc7fbu; recomp_jump(c, 0x6fc80bu); return; }  /* 006fc7fb JB 0x6fc80b */
    c->eip = 0x6fc7fbu; recomp_jump(c, 0x6fc7fdu); return;
}
__attribute__((noinline)) void fn_006fc7fd(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fc7fd MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fc801 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 006fc803 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fc804 MOV ECX,ESI */
    {   /* 006fc806 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc80bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fc806u; recomp_jump(c, 0x6fc80bu); return;
}
__attribute__((noinline)) void fn_006fc80b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 006fc80b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 006fc80f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc810 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fc811 MOV ECX,ESI */
    {   /* 006fc813 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc818u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fc813u; recomp_jump(c, 0x6fc818u); return;
}
__attribute__((noinline)) void fn_006fc818(X86 *RECOMP_CTX c) {
    {   /* 006fc818 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[3] + 0x100u))) & 0xffu);  /* 006fc81a MOV CL,byte ptr [EBX + 0x100] */
    {   /* 006fc820 AND ECX,0xffffff01 */
        uint32_t r_ = (c->r[1] & 0xffffff01u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc826 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc827 PUSH 0xa3a908 */
        uint32_t v_ = 0xa3a908u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc82c CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc831u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fc82cu; recomp_jump(c, 0x6fc831u); return;
}
__attribute__((noinline)) void fn_006fc831(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fc831 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fc835 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fc839 ADD ESP,0x8 */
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
    {   /* 006fc83c CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006fc83e MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x6fc842u; recomp_jump(c, 0x6fc852u); return; }  /* 006fc842 JB 0x6fc852 */
    c->eip = 0x6fc842u; recomp_jump(c, 0x6fc844u); return;
}
__attribute__((noinline)) void fn_006fc844(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fc844 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fc848 ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 006fc84a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fc84b MOV ECX,ESI */
    {   /* 006fc84d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc852u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fc84du; recomp_jump(c, 0x6fc852u); return;
}
__attribute__((noinline)) void fn_006fc852(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 006fc852 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006fc856 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc857 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fc858 MOV ECX,ESI */
    {   /* 006fc85a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc85fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fc85au; recomp_jump(c, 0x6fc85fu); return;
}
__attribute__((noinline)) void fn_006fc85f(X86 *RECOMP_CTX c) {
    {   /* 006fc85f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fc860 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fc861 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fc862 RET 0x4 */
}
__attribute__((noinline)) void fn_006fc870(X86 *RECOMP_CTX c) {
    {   /* 006fc870 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc871 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006fc872 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006fc876 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fc877 MOV ESI,ECX */
    {   /* 006fc879 CALL 0x778110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc87eu);
        recomp_call(c, 0x778110u);
    }
    c->eip = 0x6fc879u; recomp_jump(c, 0x6fc87eu); return;
}
__attribute__((noinline)) void fn_006fc87e(X86 *RECOMP_CTX c) {
    {   /* 006fc87e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fc880u; recomp_jump(c, 0x6fc8beu); return; }  /* 006fc880 JE 0x6fc8be */
    c->eip = 0x6fc880u; recomp_jump(c, 0x6fc882u); return;
}
__attribute__((noinline)) void fn_006fc882(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x100u))) & 0xffu);  /* 006fc882 MOV AL,byte ptr [EDI + 0x100] */
    {   /* 006fc888 XOR AL,byte ptr [ESI + 0x100] */
        uint32_t r_ = ((uint8_t)c->r[0] ^ rd8((c->r[6] + 0x100u))) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc88e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fc890u; recomp_jump(c, 0x6fc8beu); return; }  /* 006fc890 JNE 0x6fc8be */
    c->eip = 0x6fc890u; recomp_jump(c, 0x6fc892u); return;
}
__attribute__((noinline)) void fn_006fc892(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0x100u))) & 0xffffu);  /* 006fc892 MOV AX,word ptr [EDI + 0x100] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x100u))) & 0xffffu);  /* 006fc899 MOV CX,word ptr [ESI + 0x100] */
    {   /* 006fc8a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 006fc8a1 MOV BL,CL */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 006fc8a3 MOV DL,AL */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[3], 0x1u)) & 0xffu);  /* 006fc8a5 SHR BL,0x1 */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[2], 0x1u)) & 0xffu);  /* 006fc8a7 SHR DL,0x1 */
    {   /* 006fc8a9 XOR DL,BL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc8ab TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc8ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x6fc8afu; recomp_jump(c, 0x6fc8beu); return; }  /* 006fc8af JNE 0x6fc8be */
    c->eip = 0x6fc8afu; recomp_jump(c, 0x6fc8b1u); return;
}
__attribute__((noinline)) void fn_006fc8b1(X86 *RECOMP_CTX c) {
    {   /* 006fc8b1 XOR AL,CL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc8b3 TEST AL,0x3c */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x3cu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fc8b5u; recomp_jump(c, 0x6fc8beu); return; }  /* 006fc8b5 JNE 0x6fc8be */
    c->eip = 0x6fc8b5u; recomp_jump(c, 0x6fc8b7u); return;
}
__attribute__((noinline)) void fn_006fc8b7(X86 *RECOMP_CTX c) {
    {   /* 006fc8b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fc8b8 MOV AL,0x1 */
    {   /* 006fc8ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fc8bb RET 0x4 */
}
__attribute__((noinline)) void fn_006fc8be(X86 *RECOMP_CTX c) {
    {   /* 006fc8be POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fc8bf XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc8c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fc8c2 RET 0x4 */
}
__attribute__((noinline)) void fn_006fc8d0(X86 *RECOMP_CTX c) {
    {   /* 006fc8d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc8d2 PUSH 0x98770b */
        uint32_t v_ = 0x98770bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fc8d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fc8dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fc8de MOV dword ptr FS:[0x0],ESP */
    {   /* 006fc8e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc8e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc8e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc8e8 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fc8ed MOV EDI,ECX */
    {   /* 006fc8ef CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc8f4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fc8efu; recomp_jump(c, 0x6fc8f4u); return;
}
__attribute__((noinline)) void fn_006fc8f4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006fc8f4 MOV ESI,EAX */
    {   /* 006fc8f6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 006fc8f9 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 006fc8fd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 006fc8ff MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fc907u; recomp_jump(c, 0x6fc921u); return; }  /* 006fc907 JE 0x6fc921 */
    c->eip = 0x6fc907u; recomp_jump(c, 0x6fc909u); return;
}
__attribute__((noinline)) void fn_006fc909(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006fc909 MOV ECX,ESI */
    {   /* 006fc90b CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc910u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x6fc90bu; recomp_jump(c, 0x6fc910u); return;
}
__attribute__((noinline)) void fn_006fc910(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9eb83cu));  /* 006fc910 MOV dword ptr [ESI],0x9eb83c */
    wr16((c->r[6] + 0x100u), (uint16_t)(0xfu));  /* 006fc916 MOV word ptr [ESI + 0x100],0xf */
    c->eip = 0x6fc91fu; recomp_jump(c, 0x6fc923u); return;  /* 006fc91f JMP 0x6fc923 */
}
__attribute__((noinline)) void fn_006fc921(X86 *RECOMP_CTX c) {
    {   /* 006fc921 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fc921u; recomp_jump(c, 0x6fc923u); return;
}
__attribute__((noinline)) void fn_006fc923(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006fc923 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006fc927 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc928 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fc929 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006fc92b MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 006fc933 CALL 0x6f0fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc938u);
        recomp_call(c, 0x6f0fa0u);
    }
    c->eip = 0x6fc933u; recomp_jump(c, 0x6fc938u); return;
}
__attribute__((noinline)) void fn_006fc938(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x100u))) & 0xffffu);  /* 006fc938 MOV CX,word ptr [EDI + 0x100] */
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[1]));  /* 006fc93f MOV word ptr [ESI + 0x100],CX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006fc946 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006fc94a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 006fc94b MOV EAX,ESI */
    {   /* 006fc94d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fc94e MOV dword ptr FS:[0x0],ECX */
    {   /* 006fc955 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fc958 RET 0x4 */
}
__attribute__((noinline)) void fn_006fc960(X86 *RECOMP_CTX c) {
    {   /* 006fc960 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc962 PUSH 0x98770b */
        uint32_t v_ = 0x98770bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fc967 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fc96d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fc96e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fc975 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc976 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc977 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc97c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc981u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fc97cu; recomp_jump(c, 0x6fc981u); return;
}
__attribute__((noinline)) void fn_006fc981(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006fc981 MOV ESI,EAX */
    {   /* 006fc983 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006fc986 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 006fc98a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fc98c CMP ESI,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006fc98e MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x6fc992u; recomp_jump(c, 0x6fc9acu); return; }  /* 006fc992 JE 0x6fc9ac */
    c->eip = 0x6fc992u; recomp_jump(c, 0x6fc994u); return;
}
__attribute__((noinline)) void fn_006fc994(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006fc994 MOV ECX,ESI */
    {   /* 006fc996 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc99bu);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x6fc996u; recomp_jump(c, 0x6fc99bu); return;
}
__attribute__((noinline)) void fn_006fc99b(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9eb83cu));  /* 006fc99b MOV dword ptr [ESI],0x9eb83c */
    wr16((c->r[6] + 0x100u), (uint16_t)(0xfu));  /* 006fc9a1 MOV word ptr [ESI + 0x100],0xf */
    c->r[0] = c->r[6];  /* 006fc9aa MOV EAX,ESI */
    c->eip = 0x6fc9aau; recomp_jump(c, 0x6fc9acu); return;
}
__attribute__((noinline)) void fn_006fc9ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fc9ac MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006fc9b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fc9b1 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fc9b8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fc9bb RET */
}
__attribute__((noinline)) void fn_006fc9c0(X86 *RECOMP_CTX c) {
    {   /* 006fc9c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc9c2 PUSH 0x98770b */
        uint32_t v_ = 0x98770bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fc9c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fc9cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fc9ce MOV dword ptr FS:[0x0],ESP */
    {   /* 006fc9d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc9d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc9d7 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fc9dc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc9e1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fc9dcu; recomp_jump(c, 0x6fc9e1u); return;
}
__attribute__((noinline)) void fn_006fc9e1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006fc9e1 MOV ESI,EAX */
    {   /* 006fc9e3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006fc9e6 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 006fc9ea TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 006fc9ec MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fc9f4u; recomp_jump(c, 0x6fca0eu); return; }  /* 006fc9f4 JE 0x6fca0e */
    c->eip = 0x6fc9f4u; recomp_jump(c, 0x6fc9f6u); return;
}
__attribute__((noinline)) void fn_006fc9f6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006fc9f6 MOV ECX,ESI */
    {   /* 006fc9f8 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fc9fdu);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x6fc9f8u; recomp_jump(c, 0x6fc9fdu); return;
}
__attribute__((noinline)) void fn_006fc9fd(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9eb83cu));  /* 006fc9fd MOV dword ptr [ESI],0x9eb83c */
    wr16((c->r[6] + 0x100u), (uint16_t)(0xfu));  /* 006fca03 MOV word ptr [ESI + 0x100],0xf */
    c->eip = 0x6fca0cu; recomp_jump(c, 0x6fca10u); return;  /* 006fca0c JMP 0x6fca10 */
}
__attribute__((noinline)) void fn_006fca0e(X86 *RECOMP_CTX c) {
    {   /* 006fca0e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fca0eu; recomp_jump(c, 0x6fca10u); return;
}
__attribute__((noinline)) void fn_006fca10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482c0u);  /* 006fca10 MOV EAX,dword ptr [0xb482c0] */
    {   /* 006fca15 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 006fca17 MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fca1fu; recomp_jump(c, 0x6fca57u); return; }  /* 006fca1f JE 0x6fca57 */
    c->eip = 0x6fca1fu; recomp_jump(c, 0x6fca21u); return;
}
__attribute__((noinline)) void fn_006fca21(X86 *RECOMP_CTX c) {
    {   /* 006fca21 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fca23u; recomp_jump(c, 0x6fca43u); return; }  /* 006fca23 JE 0x6fca43 */
    c->eip = 0x6fca23u; recomp_jump(c, 0x6fca25u); return;
}
__attribute__((noinline)) void fn_006fca25(X86 *RECOMP_CTX c) {
    {   /* 006fca25 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 006fca26 MOV EDI,EAX */
    {   /* 006fca28 ADD EAX,0x4 */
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
    {   /* 006fca2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fca2c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fca32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fca2cu; recomp_jump(c, 0x6fca32u); return;
}
__attribute__((noinline)) void fn_006fca32(X86 *RECOMP_CTX c) {
    {   /* 006fca32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fca34u; recomp_jump(c, 0x6fca42u); return; }  /* 006fca34 JNE 0x6fca42 */
    c->eip = 0x6fca34u; recomp_jump(c, 0x6fca36u); return;
}
__attribute__((noinline)) void fn_006fca36(X86 *RECOMP_CTX c) {
    {   /* 006fca36 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fca38u; recomp_jump(c, 0x6fca42u); return; }  /* 006fca38 JE 0x6fca42 */
    c->eip = 0x6fca38u; recomp_jump(c, 0x6fca3au); return;
}
__attribute__((noinline)) void fn_006fca3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006fca3a MOV EAX,dword ptr [EDI] */
    {   /* 006fca3c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fca3e MOV ECX,EDI */
    {   /* 006fca40 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fca42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fca40u; recomp_jump(c, 0x6fca42u); return;
}
__attribute__((noinline)) void fn_006fca42(X86 *RECOMP_CTX c) {
    {   /* 006fca42 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x6fca42u; recomp_jump(c, 0x6fca43u); return;
}
__attribute__((noinline)) void fn_006fca43(X86 *RECOMP_CTX c) {
    {   /* 006fca43 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb482c0u, (uint32_t)(c->r[6]));  /* 006fca45 MOV dword ptr [0xb482c0],ESI */
    if (c->eflags_zf) { c->eip = 0x6fca4bu; recomp_jump(c, 0x6fca57u); return; }  /* 006fca4b JE 0x6fca57 */
    c->eip = 0x6fca4bu; recomp_jump(c, 0x6fca4du); return;
}
__attribute__((noinline)) void fn_006fca4d(X86 *RECOMP_CTX c) {
    {   /* 006fca4d ADD ESI,0x4 */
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
    {   /* 006fca50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fca51 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fca57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fca51u; recomp_jump(c, 0x6fca57u); return;
}
__attribute__((noinline)) void fn_006fca57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fca57 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006fca5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fca5c MOV dword ptr FS:[0x0],ECX */
    {   /* 006fca63 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fca66 RET */
}
__attribute__((noinline)) void fn_006fca70(X86 *RECOMP_CTX c) {
    {   /* 006fca70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb482c0u);  /* 006fca71 MOV ESI,dword ptr [0xb482c0] */
    {   /* 006fca77 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fca79u; recomp_jump(c, 0x6fca9fu); return; }  /* 006fca79 JE 0x6fca9f */
    c->eip = 0x6fca79u; recomp_jump(c, 0x6fca7bu); return;
}
__attribute__((noinline)) void fn_006fca7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fca7b LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fca7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fca7f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fca85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fca7fu; recomp_jump(c, 0x6fca85u); return;
}
__attribute__((noinline)) void fn_006fca85(X86 *RECOMP_CTX c) {
    {   /* 006fca85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fca87u; recomp_jump(c, 0x6fca95u); return; }  /* 006fca87 JNE 0x6fca95 */
    c->eip = 0x6fca87u; recomp_jump(c, 0x6fca89u); return;
}
__attribute__((noinline)) void fn_006fca89(X86 *RECOMP_CTX c) {
    {   /* 006fca89 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fca8bu; recomp_jump(c, 0x6fca95u); return; }  /* 006fca8b JE 0x6fca95 */
    c->eip = 0x6fca8bu; recomp_jump(c, 0x6fca8du); return;
}
__attribute__((noinline)) void fn_006fca8d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fca8d MOV EDX,dword ptr [ESI] */
    {   /* 006fca8f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fca91 MOV ECX,ESI */
    {   /* 006fca93 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fca95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fca93u; recomp_jump(c, 0x6fca95u); return;
}
__attribute__((noinline)) void fn_006fca95(X86 *RECOMP_CTX c) {
    wr32(0xb482c0u, (uint32_t)(0x0u));  /* 006fca95 MOV dword ptr [0xb482c0],0x0 */
    c->eip = 0x6fca95u; recomp_jump(c, 0x6fca9fu); return;
}
__attribute__((noinline)) void fn_006fca9f(X86 *RECOMP_CTX c) {
    {   /* 006fca9f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fcaa0 RET */
}
__attribute__((noinline)) void fn_006fcab0(X86 *RECOMP_CTX c) {
    {   /* 006fcab0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcab1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcab2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006fcab3 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 006fcab7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fcab8 MOV ESI,ECX */
    {   /* 006fcaba CALL 0x6f1010 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcabfu);
        recomp_call(c, 0x6f1010u);
    }
    c->eip = 0x6fcabau; recomp_jump(c, 0x6fcabfu); return;
}
__attribute__((noinline)) void fn_006fcabf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 006fcabf MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 006fcac5 ADD ESI,0x100 */
        uint32_t a_ = c->r[6], b_ = 0x100u;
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
    {   /* 006fcacb CMP EAX,0xa000102 */
        uint32_t a_ = c->r[0], b_ = 0xa000102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fcad0u; recomp_jump(c, 0x6fcae2u); return; }  /* 006fcad0 JAE 0x6fcae2 */
    c->eip = 0x6fcad0u; recomp_jump(c, 0x6fcad2u); return;
}
__attribute__((noinline)) void fn_006fcad2(X86 *RECOMP_CTX c) {
    {   /* 006fcad2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x25cu))) & 0xffu);  /* 006fcad4 MOV AL,byte ptr [EDI + 0x25c] */
    {   /* 006fcada AND EAX,0x3 */
        uint32_t r_ = (c->r[0] & 0x3u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[6], (uint16_t)((uint16_t)c->r[0]));  /* 006fcadd MOV word ptr [ESI],AX */
    c->eip = 0x6fcae0u; recomp_jump(c, 0x6fcb01u); return;  /* 006fcae0 JMP 0x6fcb01 */
}
__attribute__((noinline)) void fn_006fcae2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006fcae2 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006fcae8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006fcaea LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fcaee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcaef PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcaf1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcaf2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x2u));  /* 006fcaf3 MOV dword ptr [ESP + 0x24],0x2 */
    {   /* 006fcafb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fcafeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fcafbu; recomp_jump(c, 0x6fcafeu); return;
}
__attribute__((noinline)) void fn_006fcafe(X86 *RECOMP_CTX c) {
    {   /* 006fcafe ADD ESP,0x14 */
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
    c->eip = 0x6fcafeu; recomp_jump(c, 0x6fcb01u); return;
}
__attribute__((noinline)) void fn_006fcb01(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 006fcb01 MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 006fcb07 CMP EAX,0x4010005 */
        uint32_t a_ = c->r[0], b_ = 0x4010005u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fcb0cu; recomp_jump(c, 0x6fcb53u); return; }  /* 006fcb0c JB 0x6fcb53 */
    c->eip = 0x6fcb0cu; recomp_jump(c, 0x6fcb0eu); return;
}
__attribute__((noinline)) void fn_006fcb0e(X86 *RECOMP_CTX c) {
    {   /* 006fcb0e CMP EAX,0x14010002 */
        uint32_t a_ = c->r[0], b_ = 0x14010002u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fcb13u; recomp_jump(c, 0x6fcb53u); return; }  /* 006fcb13 JAE 0x6fcb53 */
    c->eip = 0x6fcb13u; recomp_jump(c, 0x6fcb15u); return;
}
__attribute__((noinline)) void fn_006fcb15(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 006fcb15 MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 006fcb1b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 006fcb1d LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006fcb21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb22 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 006fcb24 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fcb28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 006fcb2a MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 006fcb32 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fcb35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fcb32u; recomp_jump(c, 0x6fcb35u); return;
}
__attribute__((noinline)) void fn_006fcb35(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006fcb35 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 006fcb39 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16(c->r[6])) & 0xffffu);  /* 006fcb3b MOV CX,word ptr [ESI] */
    c->r[0] = c->r[2] * 4u;  /* 006fcb3e LEA EAX,dword ptr [EDX*0x4] */
    {   /* 006fcb45 ADD ESP,0x14 */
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
    {   /* 006fcb48 AND ECX,0xffc3 */
        uint32_t r_ = (c->r[1] & 0xffc3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fcb4e OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[6], (uint16_t)((uint16_t)c->r[1]));  /* 006fcb50 MOV word ptr [ESI],CX */
    c->eip = 0x6fcb50u; recomp_jump(c, 0x6fcb53u); return;
}
__attribute__((noinline)) void fn_006fcb53(X86 *RECOMP_CTX c) {
    {   /* 006fcb53 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fcb54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fcb55 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fcb56 RET 0x4 */
}
__attribute__((noinline)) void fn_006fcb60(X86 *RECOMP_CTX c) {
    {   /* 006fcb60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006fcb62 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 006fcb66 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fcb68 MOV EDI,ECX */
    {   /* 006fcb6a CALL 0x778100 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcb6fu);
        recomp_call(c, 0x778100u);
    }
    c->eip = 0x6fcb6au; recomp_jump(c, 0x6fcb6fu); return;
}
__attribute__((noinline)) void fn_006fcb6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 006fcb6f MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 006fcb75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006fcb77 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fcb7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb7c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb7e ADD EDI,0x100 */
        uint32_t a_ = c->r[7], b_ = 0x100u;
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
    {   /* 006fcb84 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcb85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x2u));  /* 006fcb86 MOV dword ptr [ESP + 0x24],0x2 */
    {   /* 006fcb8e CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fcb91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fcb8eu; recomp_jump(c, 0x6fcb91u); return;
}
__attribute__((noinline)) void fn_006fcb91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 006fcb91 MOV EAX,dword ptr [ESI + 0xd8] */
    {   /* 006fcb97 ADD ESP,0x14 */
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
    {   /* 006fcb9a CMP EAX,0x4010005 */
        uint32_t a_ = c->r[0], b_ = 0x4010005u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fcb9fu; recomp_jump(c, 0x6fcbd9u); return; }  /* 006fcb9f JB 0x6fcbd9 */
    c->eip = 0x6fcb9fu; recomp_jump(c, 0x6fcba1u); return;
}
__attribute__((noinline)) void fn_006fcba1(X86 *RECOMP_CTX c) {
    {   /* 006fcba1 CMP EAX,0x14010002 */
        uint32_t a_ = c->r[0], b_ = 0x14010002u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fcba6u; recomp_jump(c, 0x6fcbd9u); return; }  /* 006fcba6 JAE 0x6fcbd9 */
    c->eip = 0x6fcba6u; recomp_jump(c, 0x6fcba8u); return;
}
__attribute__((noinline)) void fn_006fcba8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x220u));  /* 006fcba8 MOV ESI,dword ptr [ESI + 0x220] */
    {   /* 006fcbae XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 006fcbb0 MOV DL,byte ptr [EDI] */
    {   /* 006fcbb2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 006fcbb4 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fcbb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcbb9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006fcbbb LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fcbbf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 006fcbc0 SHR EDX,0x2 */
    {   /* 006fcbc3 AND EDX,0xf */
        uint32_t r_ = (c->r[2] & 0xfu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fcbc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 006fcbc7 MOV dword ptr [ESP + 0x1c],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 006fcbcb MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 006fcbd3 CALL dword ptr [ESI + 0x8] */
        uint32_t t_ = rd32((c->r[6] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fcbd6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fcbd3u; recomp_jump(c, 0x6fcbd6u); return;
}
__attribute__((noinline)) void fn_006fcbd6(X86 *RECOMP_CTX c) {
    {   /* 006fcbd6 ADD ESP,0x14 */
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
    c->eip = 0x6fcbd6u; recomp_jump(c, 0x6fcbd9u); return;
}
__attribute__((noinline)) void fn_006fcbd9(X86 *RECOMP_CTX c) {
    {   /* 006fcbd9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fcbda POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fcbdb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fcbdc RET 0x4 */
}
__attribute__((noinline)) void fn_006fcbe0(X86 *RECOMP_CTX c) {
    {   /* 006fcbe0 SUB ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    {   /* 006fcbe3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcbe4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 006fcbe5 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 006fcbe9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcbea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006fcbeb MOV EBX,ECX */
    {   /* 006fcbed CALL 0x6f1060 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcbf2u);
        recomp_call(c, 0x6f1060u);
    }
    c->eip = 0x6fcbedu; recomp_jump(c, 0x6fcbf2u); return;
}
__attribute__((noinline)) void fn_006fcbf2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482b8u);  /* 006fcbf2 MOV EAX,dword ptr [0xb482b8] */
    {   /* 006fcbf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcbf8 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcbfdu);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x6fcbf8u; recomp_jump(c, 0x6fcbfdu); return;
}
__attribute__((noinline)) void fn_006fcbfd(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fcbfd MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fcc01 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fcc05 ADD ESP,0x4 */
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
    {   /* 006fcc08 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006fcc0a MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_cf) { c->eip = 0x6fcc0eu; recomp_jump(c, 0x6fcc1eu); return; }  /* 006fcc0e JB 0x6fcc1e */
    c->eip = 0x6fcc0eu; recomp_jump(c, 0x6fcc10u); return;
}
__attribute__((noinline)) void fn_006fcc10(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fcc10 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fcc14 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 006fcc16 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcc17 MOV ECX,ESI */
    {   /* 006fcc19 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcc1eu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fcc19u; recomp_jump(c, 0x6fcc1eu); return;
}
__attribute__((noinline)) void fn_006fcc1e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 006fcc1e LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 006fcc22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcc23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcc24 MOV ECX,ESI */
    {   /* 006fcc26 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcc2bu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fcc26u; recomp_jump(c, 0x6fcc2bu); return;
}
__attribute__((noinline)) void fn_006fcc2b(X86 *RECOMP_CTX c) {
    {   /* 006fcc2b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[3] + 0x100u))) & 0xffu);  /* 006fcc2d MOV CL,byte ptr [EBX + 0x100] */
    {   /* 006fcc33 AND ECX,0xffffff01 */
        uint32_t r_ = (c->r[1] & 0xffffff01u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fcc39 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcc3a PUSH 0xa3a9bc */
        uint32_t v_ = 0xa3a9bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcc3f CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcc44u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fcc3fu; recomp_jump(c, 0x6fcc44u); return;
}
__attribute__((noinline)) void fn_006fcc44(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fcc44 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fcc48 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fcc4c ADD ESP,0x8 */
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
    {   /* 006fcc4f CMP EDI,EDX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006fcc51 MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_cf) { c->eip = 0x6fcc55u; recomp_jump(c, 0x6fcc65u); return; }  /* 006fcc55 JB 0x6fcc65 */
    c->eip = 0x6fcc55u; recomp_jump(c, 0x6fcc57u); return;
}
__attribute__((noinline)) void fn_006fcc57(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fcc57 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fcc5b ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 006fcc5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcc5e MOV ECX,ESI */
    {   /* 006fcc60 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcc65u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fcc60u; recomp_jump(c, 0x6fcc65u); return;
}
__attribute__((noinline)) void fn_006fcc65(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 006fcc65 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006fcc69 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcc6a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcc6b MOV ECX,ESI */
    {   /* 006fcc6d CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcc72u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fcc6du; recomp_jump(c, 0x6fcc72u); return;
}
__attribute__((noinline)) void fn_006fcc72(X86 *RECOMP_CTX c) {
    {   /* 006fcc72 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[3] + 0x100u))) & 0xffu);  /* 006fcc74 MOV DL,byte ptr [EBX + 0x100] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[2], 0x1u)) & 0xffu);  /* 006fcc7a SHR DL,0x1 */
    {   /* 006fcc7c AND EDX,0xffffff01 */
        uint32_t r_ = (c->r[2] & 0xffffff01u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fcc82 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcc83 PUSH 0xa3a9b0 */
        uint32_t v_ = 0xa3a9b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcc88 CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcc8du);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fcc88u; recomp_jump(c, 0x6fcc8du); return;
}
__attribute__((noinline)) void fn_006fcc8d(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fcc8d MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 006fcc91 MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fcc95 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 006fcc99 ADD ESP,0x8 */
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
    {   /* 006fcc9c CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6fcc9eu; recomp_jump(c, 0x6fccaeu); return; }  /* 006fcc9e JB 0x6fccae */
    c->eip = 0x6fcc9eu; recomp_jump(c, 0x6fcca0u); return;
}
__attribute__((noinline)) void fn_006fcca0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fcca0 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 006fcca4 ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 006fcca6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcca7 MOV ECX,ESI */
    {   /* 006fcca9 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fccaeu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fcca9u; recomp_jump(c, 0x6fccaeu); return;
}
__attribute__((noinline)) void fn_006fccae(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x30u);  /* 006fccae LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 006fccb2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fccb3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fccb4 MOV ECX,ESI */
    {   /* 006fccb6 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fccbbu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fccb6u; recomp_jump(c, 0x6fccbbu); return;
}
__attribute__((noinline)) void fn_006fccbb(X86 *RECOMP_CTX c) {
    {   /* 006fccbb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x100u))) & 0xffu);  /* 006fccbd MOV AL,byte ptr [EBX + 0x100] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0xa3a9a4u));  /* 006fccc3 MOV dword ptr [ESP + 0xc],0xa3a9a4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa3a998u));  /* 006fcccb MOV dword ptr [ESP + 0x10],0xa3a998 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xa3a98cu));  /* 006fccd3 MOV dword ptr [ESP + 0x14],0xa3a98c */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xa3a97cu));  /* 006fccdb MOV dword ptr [ESP + 0x18],0xa3a97c */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xa3a96cu));  /* 006fcce3 MOV dword ptr [ESP + 0x1c],0xa3a96c */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xa3a95cu));  /* 006fcceb MOV dword ptr [ESP + 0x20],0xa3a95c */
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 006fccf3 SHR EAX,0x2 */
    {   /* 006fccf6 AND EAX,0xf */
        uint32_t r_ = (c->r[0] & 0xfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xa3a948u));  /* 006fccf9 MOV dword ptr [ESP + 0x24],0xa3a948 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xa3a93cu));  /* 006fcd01 MOV dword ptr [ESP + 0x28],0xa3a93c */
    c->r[1] = rd32((c->r[4] + c->r[0] * 4u + 0xcu));  /* 006fcd09 MOV ECX,dword ptr [ESP + EAX*0x4 + 0xc] */
    {   /* 006fcd0d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcd0e PUSH 0xa3a92c */
        uint32_t v_ = 0xa3a92cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcd13 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcd18u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x6fcd13u; recomp_jump(c, 0x6fcd18u); return;
}
__attribute__((noinline)) void fn_006fcd18(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fcd18 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fcd1c MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fcd20 ADD ESP,0x8 */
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
    {   /* 006fcd23 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006fcd25 MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_cf) { c->eip = 0x6fcd29u; recomp_jump(c, 0x6fcd39u); return; }  /* 006fcd29 JB 0x6fcd39 */
    c->eip = 0x6fcd29u; recomp_jump(c, 0x6fcd2bu); return;
}
__attribute__((noinline)) void fn_006fcd2b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fcd2b MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fcd2f ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 006fcd31 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcd32 MOV ECX,ESI */
    {   /* 006fcd34 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcd39u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fcd34u; recomp_jump(c, 0x6fcd39u); return;
}
__attribute__((noinline)) void fn_006fcd39(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 006fcd39 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006fcd3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcd3e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fcd3f MOV ECX,ESI */
    {   /* 006fcd41 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcd46u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fcd41u; recomp_jump(c, 0x6fcd46u); return;
}
__attribute__((noinline)) void fn_006fcd46(X86 *RECOMP_CTX c) {
    {   /* 006fcd46 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fcd47 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fcd48 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fcd49 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fcd4c RET 0x4 */
}
__attribute__((noinline)) void fn_006fcd50(X86 *RECOMP_CTX c) {
    {   /* 006fcd50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 006fcd51 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006fcd57 FLD float ptr [ESP + 0xc] */
    {   /* 006fcd5b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcd5d FNSTSW AX */
    {   /* 006fcd5f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fcd62u; recomp_jump(c, 0x6fcd7fu); return; }  /* 006fcd62 JP 0x6fcd7f */
    c->eip = 0x6fcd62u; recomp_jump(c, 0x6fcd64u); return;
}
__attribute__((noinline)) void fn_006fcd64(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 006fcd64 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006fcd6a FLD float ptr [ESP + 0x8] */
    {   /* 006fcd6e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcd70 FNSTSW AX */
    {   /* 006fcd72 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fcd75u; recomp_jump(c, 0x6fcd7fu); return; }  /* 006fcd75 JP 0x6fcd7f */
    c->eip = 0x6fcd75u; recomp_jump(c, 0x6fcd77u); return;
}
__attribute__((noinline)) void fn_006fcd77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 006fcd77 FLD float ptr [0xa60f94] */
    {   /* 006fcd7d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fcd7e RET */
}
__attribute__((noinline)) void fn_006fcd7f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006fcd7f FLD float ptr [ESP + 0x8] */
    wr32(c->r[4], (uint32_t)(0x0u));  /* 006fcd83 MOV dword ptr [ESP],0x0 */
    fset(c, 0, fabs(ST(c, 0)));  /* 006fcd8a FABS */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006fcd8c FLD float ptr [ESP + 0xc] */
    fset(c, 0, fabs(ST(c, 0)));  /* 006fcd90 FABS */
    fxch(c, 1);  /* 006fcd92 FXCH ST0,ST1 */
    fxch(c, 1);  /* 006fcd94 FXCH ST0,ST1 */
    {   /* 006fcd96 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcd98 FNSTSW AX */
    {   /* 006fcd9a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fcd9du; recomp_jump(c, 0x6fce93u); return; }  /* 006fcd9d JP 0x6fce93 */
    c->eip = 0x6fcd9du; recomp_jump(c, 0x6fcda3u); return;
}
__attribute__((noinline)) void fn_006fcda3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006fcda3 FLD float ptr [ESP + 0xc] */
    {   /* 006fcda7 FDIV float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006fcdab FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcdb1 FNSTSW AX */
    {   /* 006fcdb3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fcdb6u; recomp_jump(c, 0x6fce59u); return; }  /* 006fcdb6 JNE 0x6fce59 */
    c->eip = 0x6fcdb6u; recomp_jump(c, 0x6fcdbcu); return;
}
__attribute__((noinline)) void fn_006fcdbc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482c4u);  /* 006fcdbc MOV EAX,dword ptr [0xb482c4] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 006fcdc1 MOV dword ptr [ESP],EAX */
    c->eip = 0x6fcdc1u; recomp_jump(c, 0x6fcdc4u); return;
}
__attribute__((noinline)) void fn_006fcdc4(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 006fcdc4 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006fcdc6 FMUL ST1 */
    fpush(c, (double)rdf32(0xa3a9f0u));  /* 006fcdc8 FLD float ptr [0xa3a9f0] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006fcdce FMUL ST1 */
    {   /* 006fcdd0 FSUB float ptr [0xa3a9ec] */
        double v_ = (double)rdf32(0xa3a9ecu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006fcdd6 FMUL ST1 */
    {   /* 006fcdd8 FADD float ptr [0xa3a9e8] */
        double v_ = (double)rdf32(0xa3a9e8u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006fcdde FMUL ST1 */
    {   /* 006fcde0 FSUB float ptr [0xa3a9e4] */
        double v_ = (double)rdf32(0xa3a9e4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006fcde6 FMUL ST1 */
    {   /* 006fcde8 FADD float ptr [0xa3a9e0] */
        double v_ = (double)rdf32(0xa3a9e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006fcdee FMULP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) * ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006fcdf0 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 006fcdf2 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32(c->r[4]));  /* 006fcdf8 FLD float ptr [ESP] */
    {   /* 006fcdfb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcdfd FNSTSW AX */
    {   /* 006fcdff TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6fce02u; recomp_jump(c, 0x6fce07u); return; }  /* 006fce02 JNP 0x6fce07 */
    c->eip = 0x6fce02u; recomp_jump(c, 0x6fce04u); return;
}
__attribute__((noinline)) void fn_006fce04(X86 *RECOMP_CTX c) {
    {   /* 006fce04 FSUBR float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->eip = 0x6fce04u; recomp_jump(c, 0x6fce07u); return;
}
__attribute__((noinline)) void fn_006fce07(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006fce07 FLD float ptr [ESP + 0x8] */
    {   /* 006fce0b FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fce11 FNSTSW AX */
    {   /* 006fce13 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fce16u; recomp_jump(c, 0x6fce2fu); return; }  /* 006fce16 JP 0x6fce2f */
    c->eip = 0x6fce16u; recomp_jump(c, 0x6fce18u); return;
}
__attribute__((noinline)) void fn_006fce18(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006fce18 FLD float ptr [ESP + 0xc] */
    {   /* 006fce1c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fce22 FNSTSW AX */
    {   /* 006fce24 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fce27u; recomp_jump(c, 0x6fce2fu); return; }  /* 006fce27 JP 0x6fce2f */
    c->eip = 0x6fce27u; recomp_jump(c, 0x6fce29u); return;
}
__attribute__((noinline)) void fn_006fce29(X86 *RECOMP_CTX c) {
    {   /* 006fce29 FSUB float ptr [0xb482cc] */
        double v_ = (double)rdf32(0xb482ccu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x6fce29u; recomp_jump(c, 0x6fce2fu); return;
}
__attribute__((noinline)) void fn_006fce2f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006fce2f FLD float ptr [ESP + 0x8] */
    {   /* 006fce33 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fce39 FNSTSW AX */
    {   /* 006fce3b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fce3eu; recomp_jump(c, 0x6fce57u); return; }  /* 006fce3e JNE 0x6fce57 */
    c->eip = 0x6fce3eu; recomp_jump(c, 0x6fce40u); return;
}
__attribute__((noinline)) void fn_006fce40(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006fce40 FLD float ptr [ESP + 0xc] */
    {   /* 006fce44 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fce4a FNSTSW AX */
    {   /* 006fce4c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fce4fu; recomp_jump(c, 0x6fce57u); return; }  /* 006fce4f JP 0x6fce57 */
    c->eip = 0x6fce4fu; recomp_jump(c, 0x6fce51u); return;
}
__attribute__((noinline)) void fn_006fce51(X86 *RECOMP_CTX c) {
    {   /* 006fce51 FADD float ptr [0xb482cc] */
        double v_ = (double)rdf32(0xb482ccu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x6fce51u; recomp_jump(c, 0x6fce57u); return;
}
__attribute__((noinline)) void fn_006fce57(X86 *RECOMP_CTX c) {
    {   /* 006fce57 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fce58 RET */
}
__attribute__((noinline)) void fn_006fce59(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006fce59 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fce5f FNSTSW AX */
    {   /* 006fce61 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fce64u; recomp_jump(c, 0x6fce76u); return; }  /* 006fce64 JP 0x6fce76 */
    c->eip = 0x6fce64u; recomp_jump(c, 0x6fce66u); return;
}
__attribute__((noinline)) void fn_006fce66(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482c4u));  /* 006fce66 FLD float ptr [0xb482c4] */
    fset(c, 0, -(ST(c, 0)));  /* 006fce6c FCHS */
    {   /* 006fce6e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x6fce71u; recomp_jump(c, 0x6fcdc4u); return;  /* 006fce71 JMP 0x6fcdc4 */
}
__attribute__((noinline)) void fn_006fce76(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006fce76 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006fce78 FLD float ptr [ESP + 0x8] */
    {   /* 006fce7c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xb482c4u));  /* 006fce82 FLD float ptr [0xb482c4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fce88 FNSTSW AX */
    {   /* 006fce8a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fce8du; recomp_jump(c, 0x6fce57u); return; }  /* 006fce8d JE 0x6fce57 */
    c->eip = 0x6fce8du; recomp_jump(c, 0x6fce8fu); return;
}
__attribute__((noinline)) void fn_006fce8f(X86 *RECOMP_CTX c) {
    fset(c, 0, -(ST(c, 0)));  /* 006fce8f FCHS */
    {   /* 006fce91 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fce92 RET */
}
__attribute__((noinline)) void fn_006fce93(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006fce93 FLD float ptr [ESP + 0x8] */
    {   /* 006fce97 FDIV float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 006fce9b FLD float ptr [0xa60f94] */
    fpush_st(c, 1);  /* 006fcea1 FLD ST1 */
    {   /* 006fcea3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcea5 FNSTSW AX */
    {   /* 006fcea7 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6fceaau; recomp_jump(c, 0x6fcdc4u); return; }  /* 006fceaa JP 0x6fcdc4 */
    c->eip = 0x6fceaau; recomp_jump(c, 0x6fceb0u); return;
}
__attribute__((noinline)) void fn_006fceb0(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006fceb0 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006fceb2 FLD float ptr [ESP + 0xc] */
    {   /* 006fceb6 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006fcebc FNSTSW AX */
    {   /* 006fcebe TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fcec1u; recomp_jump(c, 0x6fcecbu); return; }  /* 006fcec1 JNE 0x6fcecb */
    c->eip = 0x6fcec1u; recomp_jump(c, 0x6fcec3u); return;
}
__attribute__((noinline)) void fn_006fcec3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 006fcec3 FLD float ptr [0xa60f94] */
    {   /* 006fcec9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fceca RET */
}
__attribute__((noinline)) void fn_006fcecb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482ccu));  /* 006fcecb FLD float ptr [0xb482cc] */
    {   /* 006fced1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fced2 RET */
}
__attribute__((noinline)) void fn_006fcee0(X86 *RECOMP_CTX c) {
    {   /* 006fcee0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcee1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006fcee2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006fcee6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 006fcee7 MOV EAX,EBP */
    {   /* 006fcee9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fceea MOV ESI,ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 006fceec LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 006fceef NOP */
    c->eip = 0x6fceefu; recomp_jump(c, 0x6fcef0u); return;
}
__attribute__((noinline)) void fn_006fcef0(X86 *RECOMP_CTX c) {
L_006fcef0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 006fcef0 MOV CL,byte ptr [EAX] */
    {   /* 006fcef2 INC EAX */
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
    {   /* 006fcef3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x006fcef0u); }  /* 006fcef5 JNE 0x6fcef0 */
    c->eip = 0x6fcef5u; recomp_jump(c, 0x6fcef7u); return;
}
__attribute__((noinline)) void fn_006fcef7(X86 *RECOMP_CTX c) {
    {   /* 006fcef7 SUB EAX,EDX */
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
    c->r[7] = (c->r[0] + 0x40u);  /* 006fcef9 LEA EDI,dword ptr [EAX + 0x40] */
    {   /* 006fcefc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcefd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcf02u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fcefdu; recomp_jump(c, 0x6fcf02u); return;
}
__attribute__((noinline)) void fn_006fcf02(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 006fcf02 FLD float ptr [ESI + 0x8] */
    {   /* 006fcf05 SUB ESP,0x14 */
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
    {   /* 006fcf08 FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    c->r[3] = c->r[0];  /* 006fcf0c MOV EBX,EAX */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 006fcf0e FLD float ptr [ESI + 0x4] */
    {   /* 006fcf11 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[6]));  /* 006fcf15 FLD float ptr [ESI] */
    {   /* 006fcf17 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 006fcf1a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcf1b PUSH 0xa3a9f4 */
        uint32_t v_ = 0xa3a9f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcf20 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcf21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcf22 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcf27u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x6fcf22u; recomp_jump(c, 0x6fcf27u); return;
}
__attribute__((noinline)) void fn_006fcf27(X86 *RECOMP_CTX c) {
    {   /* 006fcf27 ADD ESP,0x28 */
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
    {   /* 006fcf2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fcf2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fcf2c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 006fcf2d MOV EAX,EBX */
    {   /* 006fcf2f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fcf30 RET 0x4 */
}
__attribute__((noinline)) void fn_006fcf40(X86 *RECOMP_CTX c) {
    {   /* 006fcf40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcf41 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcf46 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fcf4bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fcf46u; recomp_jump(c, 0x6fcf4bu); return;
}
__attribute__((noinline)) void fn_006fcf4b(X86 *RECOMP_CTX c) {
    {   /* 006fcf4b ADD ESP,0x4 */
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
    {   /* 006fcf4e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fcf4eu; recomp_jump(c, 0x6fcf50u); return;
}
__attribute__((noinline)) void fn_006fcf50(X86 *RECOMP_CTX c) {
L_006fcf50: ;
    c->r[2] = c->r[1];  /* 006fcf50 MOV EDX,ECX */
    {   /* 006fcf52 OR EDX,0x3f80 */
        uint32_t r_ = (c->r[2] | 0x3f80u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x10u);  /* 006fcf58 SHL EDX,0x10 */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 006fcf5b MOV dword ptr [ESP],EDX */
    fpush(c, (double)rdf32(c->r[4]));  /* 006fcf5e FLD float ptr [ESP] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 006fcf61 FSQRT */
    {   /* 006fcf63 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[4]);  /* 006fcf66 MOV EDX,dword ptr [ESP] */
    {   /* 006fcf69 AND EDX,0x7fffff */
        uint32_t r_ = (c->r[2] & 0x7fffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + c->r[1] * 4u), (uint32_t)(c->r[2]));  /* 006fcf6f MOV dword ptr [EAX + ECX*0x4],EDX */
    c->r[2] = c->r[1];  /* 006fcf72 MOV EDX,ECX */
    {   /* 006fcf74 OR EDX,0x4000 */
        uint32_t r_ = (c->r[2] | 0x4000u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x10u);  /* 006fcf7a SHL EDX,0x10 */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 006fcf7d MOV dword ptr [ESP],EDX */
    fpush(c, (double)rdf32(c->r[4]));  /* 006fcf80 FLD float ptr [ESP] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 006fcf83 FSQRT */
    {   /* 006fcf85 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[4]);  /* 006fcf88 MOV EDX,dword ptr [ESP] */
    {   /* 006fcf8b AND EDX,0x7fffff */
        uint32_t r_ = (c->r[2] & 0x7fffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + c->r[1] * 4u + 0x200u), (uint32_t)(c->r[2]));  /* 006fcf91 MOV dword ptr [EAX + ECX*0x4 + 0x200],EDX */
    {   /* 006fcf98 INC ECX */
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
    {   /* 006fcf99 CMP ECX,0x80 */
        uint32_t a_ = c->r[1], b_ = 0x80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x006fcf50u); }  /* 006fcf9f JB 0x6fcf50 */
    c->eip = 0x6fcf9fu; recomp_jump(c, 0x6fcfa1u); return;
}
__attribute__((noinline)) void fn_006fcfa1(X86 *RECOMP_CTX c) {
    {   /* 006fcfa1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fcfa2 RET */
}
__attribute__((noinline)) void fn_006fcfb0(X86 *RECOMP_CTX c) {
    {   /* 006fcfb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcfb1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006fcfb2 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fcfb6 MOV EAX,dword ptr [EDI + 0x220] */
    c->r[6] = c->r[1];  /* 006fcfbc MOV ESI,ECX */
    {   /* 006fcfbe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006fcfc0 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006fcfc4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcfc5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcfc7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcfc8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 006fcfc9 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 006fcfd1 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fcfd4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fcfd1u; recomp_jump(c, 0x6fcfd4u); return;
}
__attribute__((noinline)) void fn_006fcfd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fcfd4 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006fcfda PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 006fcfdc LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 006fcfe0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcfe1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 006fcfe3 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fcfe6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fcfe7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 006fcfe8 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 006fcff0 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fcff3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fcff0u; recomp_jump(c, 0x6fcff3u); return;
}
__attribute__((noinline)) void fn_006fcff3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x220u));  /* 006fcff3 MOV EDI,dword ptr [EDI + 0x220] */
    {   /* 006fcff9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 006fcffb LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 006fcfff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd000 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd002 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 006fd005 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd006 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 006fd007 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 006fd00f CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd012u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd00fu; recomp_jump(c, 0x6fd012u); return;
}
__attribute__((noinline)) void fn_006fd012(X86 *RECOMP_CTX c) {
    {   /* 006fd012 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd015 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd016 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd017 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd020(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006fd020 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 006fd024 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd025 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006fd027 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32(c->r[6]);  /* 006fd02b MOV EAX,dword ptr [ESI] */
    {   /* 006fd02d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd02e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd02f MOV ECX,ESI */
    {   /* 006fd031 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd034u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd031u; recomp_jump(c, 0x6fd034u); return;
}
__attribute__((noinline)) void fn_006fd034(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x104u));  /* 006fd034 MOV EAX,dword ptr [ESI + 0x104] */
    {   /* 006fd03a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd03cu; recomp_jump(c, 0x6fd048u); return; }  /* 006fd03c JE 0x6fd048 */
    c->eip = 0x6fd03cu; recomp_jump(c, 0x6fd03eu); return;
}
__attribute__((noinline)) void fn_006fd03e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006fd03e MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 006fd040 MOV EAX,dword ptr [ECX] */
    {   /* 006fd042 CALL dword ptr [EAX + 0x94] */
        uint32_t t_ = rd32((c->r[0] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd048u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd042u; recomp_jump(c, 0x6fd048u); return;
}
__attribute__((noinline)) void fn_006fd048(X86 *RECOMP_CTX c) {
    {   /* 006fd048 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fd049 RET 0x8 */
}
__attribute__((noinline)) void fn_006fd050(X86 *RECOMP_CTX c) {
    {   /* 006fd050 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd051 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fd053 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 006fd057 MOV EAX,dword ptr [ESI] */
    {   /* 006fd059 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd05a MOV ECX,ESI */
    {   /* 006fd05c CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd05fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd05cu; recomp_jump(c, 0x6fd05fu); return;
}
__attribute__((noinline)) void fn_006fd05f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x104u));  /* 006fd05f MOV EAX,dword ptr [ESI + 0x104] */
    {   /* 006fd065 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd067u; recomp_jump(c, 0x6fd073u); return; }  /* 006fd067 JE 0x6fd073 */
    c->eip = 0x6fd067u; recomp_jump(c, 0x6fd069u); return;
}
__attribute__((noinline)) void fn_006fd069(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006fd069 MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 006fd06b MOV EDX,dword ptr [ECX] */
    {   /* 006fd06d CALL dword ptr [EDX + 0x94] */
        uint32_t t_ = rd32((c->r[2] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd073u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd06du; recomp_jump(c, 0x6fd073u); return;
}
__attribute__((noinline)) void fn_006fd073(X86 *RECOMP_CTX c) {
    {   /* 006fd073 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd074 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd080(X86 *RECOMP_CTX c) {
    {   /* 006fd080 TEST byte ptr [ECX + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[1] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd087u; recomp_jump(c, 0x6fd098u); return; }  /* 006fd087 JNE 0x6fd098 */
    c->eip = 0x6fd087u; recomp_jump(c, 0x6fd089u); return;
}
__attribute__((noinline)) void fn_006fd089(X86 *RECOMP_CTX c) {
L_006fd089: ;
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006fd089 MOV EAX,dword ptr [ESP + 0x4] */
L_006fd08d: ;
    c->r[2] = rd32(c->r[0]);  /* 006fd08d MOV EDX,dword ptr [EAX] */
L_006fd08f: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 006fd08f MOV dword ptr [ESP + 0x4],ECX */
L_006fd093: ;
    c->r[1] = c->r[0];  /* 006fd093 MOV ECX,EAX */
L_006fd095: ;
    {   /* 006fd095 JMP dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006fd098(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd098 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd0a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006fd0a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006fd0a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd0a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fd0a8 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x6fd0aau; recomp_jump(c, 0x6fd103u); return; }  /* 006fd0aa JE 0x6fd103 */
    c->eip = 0x6fd0aau; recomp_jump(c, 0x6fd0acu); return;
}
__attribute__((noinline)) void fn_006fd0ac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 006fd0ac MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 006fd0af TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd0b1u; recomp_jump(c, 0x6fd103u); return; }  /* 006fd0b1 JE 0x6fd103 */
    c->eip = 0x6fd0b1u; recomp_jump(c, 0x6fd0b3u); return;
}
__attribute__((noinline)) void fn_006fd0b3(X86 *RECOMP_CTX c) {
    {   /* 006fd0b3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fd0b3u; recomp_jump(c, 0x6fd0b4u); return;
}
__attribute__((noinline)) void fn_006fd0b4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 006fd0b4 MOV CL,byte ptr [EAX] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 006fd0b6 MOV BL,byte ptr [ESI] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 006fd0b8 MOV DL,CL */
    {   /* 006fd0ba CMP CL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x6fd0bcu; recomp_jump(c, 0x6fd0ecu); return; }  /* 006fd0bc JNE 0x6fd0ec */
    c->eip = 0x6fd0bcu; recomp_jump(c, 0x6fd0beu); return;
}
__attribute__((noinline)) void fn_006fd0be(X86 *RECOMP_CTX c) {
    {   /* 006fd0be TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd0c0u; recomp_jump(c, 0x6fd0d8u); return; }  /* 006fd0c0 JE 0x6fd0d8 */
    c->eip = 0x6fd0c0u; recomp_jump(c, 0x6fd0c2u); return;
}
__attribute__((noinline)) void fn_006fd0c2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 006fd0c2 MOV CL,byte ptr [EAX + 0x1] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x1u))) & 0xffu);  /* 006fd0c5 MOV BL,byte ptr [ESI + 0x1] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 006fd0c8 MOV DL,CL */
    {   /* 006fd0ca CMP CL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x6fd0ccu; recomp_jump(c, 0x6fd0ecu); return; }  /* 006fd0cc JNE 0x6fd0ec */
    c->eip = 0x6fd0ccu; recomp_jump(c, 0x6fd0ceu); return;
}
__attribute__((noinline)) void fn_006fd0ce(X86 *RECOMP_CTX c) {
    {   /* 006fd0ce ADD EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 006fd0d1 ADD ESI,0x2 */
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
    {   /* 006fd0d4 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd0d6u; recomp_jump(c, 0x6fd0b4u); return; }  /* 006fd0d6 JNE 0x6fd0b4 */
    c->eip = 0x6fd0d6u; recomp_jump(c, 0x6fd0d8u); return;
}
__attribute__((noinline)) void fn_006fd0d8(X86 *RECOMP_CTX c) {
    {   /* 006fd0d8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0da XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006fd0de SETNE DL */
    {   /* 006fd0e1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fd0e2 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0e3 AND EDX,EDI */
        uint32_t r_ = (c->r[2] & c->r[7]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[2];  /* 006fd0e6 MOV EAX,EDX */
    {   /* 006fd0e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd0e9 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd0ec(X86 *RECOMP_CTX c) {
    {   /* 006fd0ec SBB EAX,EAX */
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
    {   /* 006fd0ee SBB EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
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
    {   /* 006fd0f1 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006fd0f5 SETNE DL */
    {   /* 006fd0f8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fd0f9 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0fa AND EDX,EDI */
        uint32_t r_ = (c->r[2] & c->r[7]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd0fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[2];  /* 006fd0fd MOV EAX,EDX */
    {   /* 006fd0ff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd100 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd103(X86 *RECOMP_CTX c) {
    {   /* 006fd103 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd104 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd106 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd107 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd120(X86 *RECOMP_CTX c) {
    {   /* 006fd120 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006fd121 MOV EBX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[3]);  /* 006fd125 MOV EAX,dword ptr [EBX] */
    {   /* 006fd127 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd128 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fd129 MOV EDI,ECX */
    c->r[6] = rd32(c->r[7]);  /* 006fd12b MOV ESI,dword ptr [EDI] */
    {   /* 006fd12d CMP ESI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x6fd12fu; recomp_jump(c, 0x6fd161u); return; }  /* 006fd12f JE 0x6fd161 */
    c->eip = 0x6fd12fu; recomp_jump(c, 0x6fd131u); return;
}
__attribute__((noinline)) void fn_006fd131(X86 *RECOMP_CTX c) {
    {   /* 006fd131 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd133u; recomp_jump(c, 0x6fd14fu); return; }  /* 006fd133 JE 0x6fd14f */
    c->eip = 0x6fd133u; recomp_jump(c, 0x6fd135u); return;
}
__attribute__((noinline)) void fn_006fd135(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fd135 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fd138 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd139 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd13fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd139u; recomp_jump(c, 0x6fd13fu); return;
}
__attribute__((noinline)) void fn_006fd13f(X86 *RECOMP_CTX c) {
    {   /* 006fd13f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd141u; recomp_jump(c, 0x6fd14fu); return; }  /* 006fd141 JNE 0x6fd14f */
    c->eip = 0x6fd141u; recomp_jump(c, 0x6fd143u); return;
}
__attribute__((noinline)) void fn_006fd143(X86 *RECOMP_CTX c) {
    {   /* 006fd143 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd145u; recomp_jump(c, 0x6fd14fu); return; }  /* 006fd145 JE 0x6fd14f */
    c->eip = 0x6fd145u; recomp_jump(c, 0x6fd147u); return;
}
__attribute__((noinline)) void fn_006fd147(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd147 MOV EDX,dword ptr [ESI] */
    {   /* 006fd149 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd14b MOV ECX,ESI */
    {   /* 006fd14d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd14fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd14du; recomp_jump(c, 0x6fd14fu); return;
}
__attribute__((noinline)) void fn_006fd14f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 006fd14f MOV EAX,dword ptr [EBX] */
    {   /* 006fd151 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 006fd153 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x6fd155u; recomp_jump(c, 0x6fd161u); return; }  /* 006fd155 JE 0x6fd161 */
    c->eip = 0x6fd155u; recomp_jump(c, 0x6fd157u); return;
}
__attribute__((noinline)) void fn_006fd157(X86 *RECOMP_CTX c) {
    {   /* 006fd157 ADD EAX,0x4 */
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
    {   /* 006fd15a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd15b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd161u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd15bu; recomp_jump(c, 0x6fd161u); return;
}
__attribute__((noinline)) void fn_006fd161(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006fd161 MOV EAX,EDI */
    {   /* 006fd163 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd164 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd165 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd166 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd190(X86 *RECOMP_CTX c) {
    {   /* 006fd190 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd192 PUSH 0x987728 */
        uint32_t v_ = 0x987728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fd197 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fd19d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fd19e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fd1a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd1a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd1a7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006fd1a9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa3aa10u));  /* 006fd1ad MOV dword ptr [ESI],0xa3aa10 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 006fd1b3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 006fd1bb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd1c0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6fd1bbu; recomp_jump(c, 0x6fd1c0u); return;
}
__attribute__((noinline)) void fn_006fd1c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fd1c0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa3aa04u));  /* 006fd1c4 MOV dword ptr [ESI],0xa3aa04 */
    {   /* 006fd1ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fd1cb MOV dword ptr FS:[0x0],ECX */
    {   /* 006fd1d2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd1d5 RET */
}
__attribute__((noinline)) void fn_006fd1e0(X86 *RECOMP_CTX c) {
    {   /* 006fd1e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd1e2 PUSH 0x98776c */
        uint32_t v_ = 0x98776cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fd1e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fd1ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fd1ee MOV dword ptr FS:[0x0],ESP */
    {   /* 006fd1f5 SUB ESP,0x8 */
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
    {   /* 006fd1f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd1f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd1fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd1fb MOV ESI,ECX */
    {   /* 006fd1fd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006fd1fe MOV dword ptr [ESP + 0x10],ESI */
    wr32(c->r[6], (uint32_t)(0xa3aa20u));  /* 006fd202 MOV dword ptr [ESI],0xa3aa20 */
    c->r[3] = (c->r[6] + 0x180u);  /* 006fd208 LEA EBX,dword ptr [ESI + 0x180] */
    c->r[1] = c->r[3];  /* 006fd20e MOV ECX,EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 006fd210 MOV dword ptr [ESP + 0x20],0x2 */
    {   /* 006fd218 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd21du);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6fd218u; recomp_jump(c, 0x6fd21du); return;
}
__attribute__((noinline)) void fn_006fd21d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x190u));  /* 006fd21d MOV EDI,dword ptr [ESI + 0x190] */
    {   /* 006fd223 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 006fd225 MOV EBP,dword ptr [0x9eb07c] */
    if (c->eflags_zf) { c->eip = 0x6fd22bu; recomp_jump(c, 0x6fd24du); return; }  /* 006fd22b JE 0x6fd24d */
    c->eip = 0x6fd22bu; recomp_jump(c, 0x6fd22du); return;
}
__attribute__((noinline)) void fn_006fd22d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 006fd22d LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006fd230 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd231 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd233u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd231u; recomp_jump(c, 0x6fd233u); return;
}
__attribute__((noinline)) void fn_006fd233(X86 *RECOMP_CTX c) {
    {   /* 006fd233 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd235u; recomp_jump(c, 0x6fd243u); return; }  /* 006fd235 JNE 0x6fd243 */
    c->eip = 0x6fd235u; recomp_jump(c, 0x6fd237u); return;
}
__attribute__((noinline)) void fn_006fd237(X86 *RECOMP_CTX c) {
    {   /* 006fd237 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd239u; recomp_jump(c, 0x6fd243u); return; }  /* 006fd239 JE 0x6fd243 */
    c->eip = 0x6fd239u; recomp_jump(c, 0x6fd23bu); return;
}
__attribute__((noinline)) void fn_006fd23b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006fd23b MOV EDX,dword ptr [EDI] */
    {   /* 006fd23d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fd23f MOV ECX,EDI */
    {   /* 006fd241 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd243u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd241u; recomp_jump(c, 0x6fd243u); return;
}
__attribute__((noinline)) void fn_006fd243(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x190u), (uint32_t)(0x0u));  /* 006fd243 MOV dword ptr [ESI + 0x190],0x0 */
    c->eip = 0x6fd243u; recomp_jump(c, 0x6fd24du); return;
}
__attribute__((noinline)) void fn_006fd24d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x190u));  /* 006fd24d MOV EDI,dword ptr [ESI + 0x190] */
    {   /* 006fd253 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 006fd255 MOV byte ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x6fd25au; recomp_jump(c, 0x6fd272u); return; }  /* 006fd25a JE 0x6fd272 */
    c->eip = 0x6fd25au; recomp_jump(c, 0x6fd25cu); return;
}
__attribute__((noinline)) void fn_006fd25c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 006fd25c LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006fd25f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd260 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd262u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd260u; recomp_jump(c, 0x6fd262u); return;
}
__attribute__((noinline)) void fn_006fd262(X86 *RECOMP_CTX c) {
    {   /* 006fd262 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd264u; recomp_jump(c, 0x6fd272u); return; }  /* 006fd264 JNE 0x6fd272 */
    c->eip = 0x6fd264u; recomp_jump(c, 0x6fd266u); return;
}
__attribute__((noinline)) void fn_006fd266(X86 *RECOMP_CTX c) {
    {   /* 006fd266 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd268u; recomp_jump(c, 0x6fd272u); return; }  /* 006fd268 JE 0x6fd272 */
    c->eip = 0x6fd268u; recomp_jump(c, 0x6fd26au); return;
}
__attribute__((noinline)) void fn_006fd26a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006fd26a MOV EDX,dword ptr [EDI] */
    {   /* 006fd26c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fd26e MOV ECX,EDI */
    {   /* 006fd270 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd272u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd270u; recomp_jump(c, 0x6fd272u); return;
}
__attribute__((noinline)) void fn_006fd272(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[3];  /* 006fd272 MOV EDI,EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 006fd274 MOV dword ptr [ESP + 0x14],EDI */
    wr32(c->r[7], (uint32_t)(0xa3aa10u));  /* 006fd278 MOV dword ptr [EDI],0xa3aa10 */
    c->r[1] = c->r[7];  /* 006fd27e MOV ECX,EDI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 006fd280 MOV byte ptr [ESP + 0x20],0x3 */
    {   /* 006fd285 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd28au);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6fd285u; recomp_jump(c, 0x6fd28au); return;
}
__attribute__((noinline)) void fn_006fd28a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006fd28a MOV ECX,ESI */
    wr32(c->r[7], (uint32_t)(0xa3aa04u));  /* 006fd28c MOV dword ptr [EDI],0xa3aa04 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 006fd292 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 006fd29a CALL 0x6f1e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd29fu);
        recomp_call(c, 0x6f1e20u);
    }
    c->eip = 0x6fd29au; recomp_jump(c, 0x6fd29fu); return;
}
__attribute__((noinline)) void fn_006fd29f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006fd29f MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 006fd2a3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd2a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd2a5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fd2a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fd2a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fd2ae ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd2b1 RET */
}
__attribute__((noinline)) void fn_006fd2c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48380u;  /* 006fd2c0 MOV EAX,0xb48380 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd2c5 RET */
}
__attribute__((noinline)) void fn_006fd2d0(X86 *RECOMP_CTX c) {
    {   /* 006fd2d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd2d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd2d2 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x104u));  /* 006fd2d4 MOV ECX,dword ptr [ESI + 0x104] */
    {   /* 006fd2da TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd2dcu; recomp_jump(c, 0x6fd31fu); return; }  /* 006fd2dc JE 0x6fd31f */
    c->eip = 0x6fd2dcu; recomp_jump(c, 0x6fd2deu); return;
}
__attribute__((noinline)) void fn_006fd2de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006fd2de MOV EAX,dword ptr [ECX] */
    {   /* 006fd2e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd2e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 006fd2e2 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 006fd2e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd2e7 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd2edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd2e7u; recomp_jump(c, 0x6fd2edu); return;
}
__attribute__((noinline)) void fn_006fd2ed(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 006fd2ed MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 006fd2f1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd2f3u; recomp_jump(c, 0x6fd30fu); return; }  /* 006fd2f3 JE 0x6fd30f */
    c->eip = 0x6fd2f3u; recomp_jump(c, 0x6fd2f5u); return;
}
__attribute__((noinline)) void fn_006fd2f5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 006fd2f5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006fd2f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd2f9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd2ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd2f9u; recomp_jump(c, 0x6fd2ffu); return;
}
__attribute__((noinline)) void fn_006fd2ff(X86 *RECOMP_CTX c) {
    {   /* 006fd2ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd301u; recomp_jump(c, 0x6fd32eu); return; }  /* 006fd301 JNE 0x6fd32e */
    c->eip = 0x6fd301u; recomp_jump(c, 0x6fd303u); return;
}
__attribute__((noinline)) void fn_006fd303(X86 *RECOMP_CTX c) {
    {   /* 006fd303 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd305u; recomp_jump(c, 0x6fd32eu); return; }  /* 006fd305 JE 0x6fd32e */
    c->eip = 0x6fd305u; recomp_jump(c, 0x6fd307u); return;
}
__attribute__((noinline)) void fn_006fd307(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006fd307 MOV EDX,dword ptr [EDI] */
    {   /* 006fd309 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fd30b MOV ECX,EDI */
    {   /* 006fd30d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd30fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd30du; recomp_jump(c, 0x6fd30fu); return;
}
__attribute__((noinline)) void fn_006fd30f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006fd30f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006fd313 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[0]));  /* 006fd314 MOV dword ptr [ESI + 0x104],EAX */
    {   /* 006fd31a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd31b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd31c RET 0x4 */
}
__attribute__((noinline)) void fn_006fd31f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006fd31f MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[2]));  /* 006fd323 MOV dword ptr [ESI + 0x104],EDX */
    {   /* 006fd329 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd32a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd32b RET 0x4 */
}
__attribute__((noinline)) void fn_006fd32e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006fd32e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006fd332 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[1]));  /* 006fd333 MOV dword ptr [ESI + 0x104],ECX */
    {   /* 006fd339 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd33a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd33b RET 0x4 */
}
__attribute__((noinline)) void fn_006fd340(X86 *RECOMP_CTX c) {
    {   /* 006fd340 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006fd341 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006fd345 CMP EBX,0xa */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6fd348u; recomp_jump(c, 0x6fd350u); return; }  /* 006fd348 JL 0x6fd350 */
    c->eip = 0x6fd348u; recomp_jump(c, 0x6fd34au); return;
}
__attribute__((noinline)) void fn_006fd34a(X86 *RECOMP_CTX c) {
    {   /* 006fd34a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd34c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd34d RET 0x4 */
}
__attribute__((noinline)) void fn_006fd350(X86 *RECOMP_CTX c) {
    {   /* 006fd350 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x184u));  /* 006fd351 MOV ESI,dword ptr [ECX + 0x184] */
    {   /* 006fd357 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd359 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd35au; recomp_jump(c, 0x6fd37bu); return; }  /* 006fd35a JE 0x6fd37b */
    c->eip = 0x6fd35au; recomp_jump(c, 0x6fd35cu); return;
}
__attribute__((noinline)) void fn_006fd35c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 006fd35c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6fd35cu; recomp_jump(c, 0x6fd360u); return;
}
__attribute__((noinline)) void fn_006fd360(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 006fd360 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 006fd363 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 006fd365 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 006fd368 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x6fd36au; recomp_jump(c, 0x6fd377u); return; }  /* 006fd36a JE 0x6fd377 */
    c->eip = 0x6fd36au; recomp_jump(c, 0x6fd36cu); return;
}
__attribute__((noinline)) void fn_006fd36c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006fd36c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006fd36e MOV ECX,EDI */
    {   /* 006fd370 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd373u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd370u; recomp_jump(c, 0x6fd373u); return;
}
__attribute__((noinline)) void fn_006fd373(X86 *RECOMP_CTX c) {
    {   /* 006fd373 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6fd375u; recomp_jump(c, 0x6fd383u); return; }  /* 006fd375 JE 0x6fd383 */
    c->eip = 0x6fd375u; recomp_jump(c, 0x6fd377u); return;
}
__attribute__((noinline)) void fn_006fd377(X86 *RECOMP_CTX c) {
    {   /* 006fd377 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd379u; recomp_jump(c, 0x6fd360u); return; }  /* 006fd379 JNE 0x6fd360 */
    c->eip = 0x6fd379u; recomp_jump(c, 0x6fd37bu); return;
}
__attribute__((noinline)) void fn_006fd37b(X86 *RECOMP_CTX c) {
    {   /* 006fd37b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd37c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd37d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd37f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd380 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd383(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006fd383 MOV EAX,EDI */
    {   /* 006fd385 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd386 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd387 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd388 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd390(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 006fd390 MOV AL,byte ptr [ESP + 0x8] */
    {   /* 006fd394 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd396 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd397 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x6fd399u; recomp_jump(c, 0x6fd3a7u); return; }  /* 006fd399 JE 0x6fd3a7 */
    c->eip = 0x6fd399u; recomp_jump(c, 0x6fd39bu); return;
}
__attribute__((noinline)) void fn_006fd39b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006fd39b MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006fd39f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd3a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd3a2 CALL 0x475580 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd3a7u);
        recomp_call(c, 0x475580u);
    }
    c->eip = 0x6fd3a2u; recomp_jump(c, 0x6fd3a7u); return;
}
__attribute__((noinline)) void fn_006fd3a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd3a7 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd3a9 MOV ECX,ESI */
    {   /* 006fd3ab CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd3aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd3abu; recomp_jump(c, 0x6fd3aeu); return;
}
__attribute__((noinline)) void fn_006fd3ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fd3ae MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd3b0 MOV ECX,ESI */
    {   /* 006fd3b2 CALL dword ptr [EAX + 0x78] */
        uint32_t t_ = rd32((c->r[0] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd3b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd3b2u; recomp_jump(c, 0x6fd3b5u); return;
}
__attribute__((noinline)) void fn_006fd3b5(X86 *RECOMP_CTX c) {
    {   /* 006fd3b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fd3b6 RET 0x8 */
}
__attribute__((noinline)) void fn_006fd3c0(X86 *RECOMP_CTX c) {
    {   /* 006fd3c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd3c1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fd3c3 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006fd3c7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x100u))) & 0xffu);  /* 006fd3c9 MOV AL,byte ptr [ESI + 0x100] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x3u)) & 0xffu);  /* 006fd3cf SHR AL,0x3 */
    {   /* 006fd3d2 AND EAX,0xffffff01 */
        uint32_t r_ = (c->r[0] & 0xffffff01u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd3d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd3d8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd3d9 MOV ECX,ESI */
    {   /* 006fd3db CALL 0x475580 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd3e0u);
        recomp_call(c, 0x475580u);
    }
    c->eip = 0x6fd3dbu; recomp_jump(c, 0x6fd3e0u); return;
}
__attribute__((noinline)) void fn_006fd3e0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x100u))) & 0xffu);  /* 006fd3e0 MOV DL,byte ptr [ESI + 0x100] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[2], 0x2u)) & 0xffu);  /* 006fd3e6 SHR DL,0x2 */
    {   /* 006fd3e9 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd3ecu; recomp_jump(c, 0x6fd3fcu); return; }  /* 006fd3ec JE 0x6fd3fc */
    c->eip = 0x6fd3ecu; recomp_jump(c, 0x6fd3eeu); return;
}
__attribute__((noinline)) void fn_006fd3ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fd3ee MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd3f0 MOV ECX,ESI */
    {   /* 006fd3f2 CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd3f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd3f2u; recomp_jump(c, 0x6fd3f5u); return;
}
__attribute__((noinline)) void fn_006fd3f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd3f5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd3f7 MOV ECX,ESI */
    {   /* 006fd3f9 CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd3fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd3f9u; recomp_jump(c, 0x6fd3fcu); return;
}
__attribute__((noinline)) void fn_006fd3fc(X86 *RECOMP_CTX c) {
    {   /* 006fd3fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd3fd RET 0x4 */
}
__attribute__((noinline)) void fn_006fd400(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006fd400 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006fd404 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd406 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd407 CALL 0x475580 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd40cu);
        recomp_call(c, 0x475580u);
    }
    c->eip = 0x6fd407u; recomp_jump(c, 0x6fd40cu); return;
}
__attribute__((noinline)) void fn_006fd40c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd40c RET 0x4 */
}
__attribute__((noinline)) void fn_006fd410(X86 *RECOMP_CTX c) {
    {   /* 006fd410 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd412 PUSH 0x98779b */
        uint32_t v_ = 0x98779bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fd417 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fd41d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fd41e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fd425 SUB ESP,0x8 */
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
    {   /* 006fd428 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd429 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd42a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd42b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd42d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fd42e MOV EDI,ECX */
    {   /* 006fd430 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006fd432 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 006fd436 PUSH 0xb48300 */
        uint32_t v_ = 0xb48300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 006fd43b MOV dword ptr [ESP + 0x24],EBX */
    {   /* 006fd43f CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd445u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd43fu; recomp_jump(c, 0x6fd445u); return;
}
__attribute__((noinline)) void fn_006fd445(X86 *RECOMP_CTX c) {
    {   /* 006fd445 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd44bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd445u; recomp_jump(c, 0x6fd44bu); return;
}
__attribute__((noinline)) void fn_006fd44b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4837cu);  /* 006fd44b MOV ECX,dword ptr [0xb4837c] */
    c->r[5] = rd32(0x9eb07cu);  /* 006fd451 MOV EBP,dword ptr [0x9eb07c] */
    {   /* 006fd457 INC ECX */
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
    wr32(0xb48378u, (uint32_t)(c->r[0]));  /* 006fd458 MOV dword ptr [0xb48378],EAX */
    wr32(0xb4837cu, (uint32_t)(c->r[1]));  /* 006fd45d MOV dword ptr [0xb4837c],ECX */
    c->r[1] = rd32((c->r[7] + 0x104u));  /* 006fd463 MOV ECX,dword ptr [EDI + 0x104] */
    {   /* 006fd469 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6fd46bu; recomp_jump(c, 0x6fd51au); return; }  /* 006fd46b JE 0x6fd51a */
    c->eip = 0x6fd46bu; recomp_jump(c, 0x6fd471u); return;
}
__attribute__((noinline)) void fn_006fd471(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 006fd471 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fd475 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd476 CALL 0x700c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd47bu);
        recomp_call(c, 0x700c00u);
    }
    c->eip = 0x6fd476u; recomp_jump(c, 0x6fd47bu); return;
}
__attribute__((noinline)) void fn_006fd47b(X86 *RECOMP_CTX c) {
    {   /* 006fd47b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006fd47c LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 006fd480 MOV byte ptr [ESP + 0x24],0x1 */
    {   /* 006fd485 CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd48au);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x6fd485u; recomp_jump(c, 0x6fd48au); return;
}
__attribute__((noinline)) void fn_006fd48a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 006fd48a MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 006fd48e CMP ESI,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 006fd490 MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x6fd494u; recomp_jump(c, 0x6fd4acu); return; }  /* 006fd494 JE 0x6fd4ac */
    c->eip = 0x6fd494u; recomp_jump(c, 0x6fd496u); return;
}
__attribute__((noinline)) void fn_006fd496(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fd496 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fd499 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd49a CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd49cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd49au; recomp_jump(c, 0x6fd49cu); return;
}
__attribute__((noinline)) void fn_006fd49c(X86 *RECOMP_CTX c) {
    {   /* 006fd49c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd49eu; recomp_jump(c, 0x6fd4acu); return; }  /* 006fd49e JNE 0x6fd4ac */
    c->eip = 0x6fd49eu; recomp_jump(c, 0x6fd4a0u); return;
}
__attribute__((noinline)) void fn_006fd4a0(X86 *RECOMP_CTX c) {
    {   /* 006fd4a0 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6fd4a2u; recomp_jump(c, 0x6fd4acu); return; }  /* 006fd4a2 JE 0x6fd4ac */
    c->eip = 0x6fd4a2u; recomp_jump(c, 0x6fd4a4u); return;
}
__attribute__((noinline)) void fn_006fd4a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd4a4 MOV EDX,dword ptr [ESI] */
    {   /* 006fd4a6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd4a8 MOV ECX,ESI */
    {   /* 006fd4aa CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd4acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd4aau; recomp_jump(c, 0x6fd4acu); return;
}
__attribute__((noinline)) void fn_006fd4ac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006fd4ac MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x6fd4acu; recomp_jump(c, 0x6fd4b0u); return;
}
__attribute__((noinline)) void fn_006fd4b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006fd4b0 MOV EAX,dword ptr [EDI] */
    {   /* 006fd4b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fd4b3 MOV ECX,EDI */
    {   /* 006fd4b5 CALL dword ptr [EAX + 0x6c] */
        uint32_t t_ = rd32((c->r[0] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd4b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd4b5u; recomp_jump(c, 0x6fd4b8u); return;
}
__attribute__((noinline)) void fn_006fd4b8(X86 *RECOMP_CTX c) {
    {   /* 006fd4b8 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6fd4bau; recomp_jump(c, 0x6fd4d0u); return; }  /* 006fd4ba JE 0x6fd4d0 */
    c->eip = 0x6fd4bau; recomp_jump(c, 0x6fd4bcu); return;
}
__attribute__((noinline)) void fn_006fd4bc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fd4bc LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fd4bf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd4c0 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd4c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd4c0u; recomp_jump(c, 0x6fd4c2u); return;
}
__attribute__((noinline)) void fn_006fd4c2(X86 *RECOMP_CTX c) {
    {   /* 006fd4c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd4c4u; recomp_jump(c, 0x6fd4ceu); return; }  /* 006fd4c4 JNE 0x6fd4ce */
    c->eip = 0x6fd4c4u; recomp_jump(c, 0x6fd4c6u); return;
}
__attribute__((noinline)) void fn_006fd4c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd4c6 MOV EDX,dword ptr [ESI] */
    {   /* 006fd4c8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd4ca MOV ECX,ESI */
    {   /* 006fd4cc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd4ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd4ccu; recomp_jump(c, 0x6fd4ceu); return;
}
__attribute__((noinline)) void fn_006fd4ce(X86 *RECOMP_CTX c) {
    {   /* 006fd4ce XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fd4ceu; recomp_jump(c, 0x6fd4d0u); return;
}
__attribute__((noinline)) void fn_006fd4d0(X86 *RECOMP_CTX c) {
    {   /* 006fd4d0 DEC dword ptr [0xb4837c] */
        uint32_t ad_ = 0xb4837cu;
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
    if (!c->eflags_zf) { c->eip = 0x6fd4d6u; recomp_jump(c, 0x6fd4deu); return; }  /* 006fd4d6 JNE 0x6fd4de */
    c->eip = 0x6fd4d6u; recomp_jump(c, 0x6fd4d8u); return;
}
__attribute__((noinline)) void fn_006fd4d8(X86 *RECOMP_CTX c) {
    wr32(0xb48378u, (uint32_t)(c->r[3]));  /* 006fd4d8 MOV dword ptr [0xb48378],EBX */
    c->eip = 0x6fd4d8u; recomp_jump(c, 0x6fd4deu); return;
}
__attribute__((noinline)) void fn_006fd4de(X86 *RECOMP_CTX c) {
    {   /* 006fd4de PUSH 0xb48300 */
        uint32_t v_ = 0xb48300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd4e3 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd4e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd4e3u; recomp_jump(c, 0x6fd4e9u); return;
}
__attribute__((noinline)) void fn_006fd4e9(X86 *RECOMP_CTX c) {
    {   /* 006fd4e9 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 006fd4eb MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fd4f3u; recomp_jump(c, 0x6fd507u); return; }  /* 006fd4f3 JE 0x6fd507 */
    c->eip = 0x6fd4f3u; recomp_jump(c, 0x6fd4f5u); return;
}
__attribute__((noinline)) void fn_006fd4f5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fd4f5 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fd4f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd4f9 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd4fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd4f9u; recomp_jump(c, 0x6fd4fbu); return;
}
__attribute__((noinline)) void fn_006fd4fb(X86 *RECOMP_CTX c) {
    {   /* 006fd4fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd4fdu; recomp_jump(c, 0x6fd507u); return; }  /* 006fd4fd JNE 0x6fd507 */
    c->eip = 0x6fd4fdu; recomp_jump(c, 0x6fd4ffu); return;
}
__attribute__((noinline)) void fn_006fd4ff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd4ff MOV EDX,dword ptr [ESI] */
    {   /* 006fd501 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd503 MOV ECX,ESI */
    {   /* 006fd505 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd507u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd505u; recomp_jump(c, 0x6fd507u); return;
}
__attribute__((noinline)) void fn_006fd507(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006fd507 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 006fd50b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd50c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd50d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fd50e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fd50f MOV dword ptr FS:[0x0],ECX */
    {   /* 006fd516 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd519 RET */
}
__attribute__((noinline)) void fn_006fd51a(X86 *RECOMP_CTX c) {
    {   /* 006fd51a PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd51c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd521u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fd51cu; recomp_jump(c, 0x6fd521u); return;
}
__attribute__((noinline)) void fn_006fd521(X86 *RECOMP_CTX c) {
    {   /* 006fd521 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fd524 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 006fd528 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)(0x2u));  /* 006fd52a MOV byte ptr [ESP + 0x20],0x2 */
    if (c->eflags_zf) { c->eip = 0x6fd52fu; recomp_jump(c, 0x6fd53au); return; }  /* 006fd52f JE 0x6fd53a */
    c->eip = 0x6fd52fu; recomp_jump(c, 0x6fd531u); return;
}
__attribute__((noinline)) void fn_006fd531(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006fd531 MOV ECX,EAX */
    {   /* 006fd533 CALL 0x772780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd538u);
        recomp_call(c, 0x772780u);
    }
    c->eip = 0x6fd533u; recomp_jump(c, 0x6fd538u); return;
}
__attribute__((noinline)) void fn_006fd538(X86 *RECOMP_CTX c) {
    c->eip = 0x6fd538u; recomp_jump(c, 0x6fd53cu); return;  /* 006fd538 JMP 0x6fd53c */
}
__attribute__((noinline)) void fn_006fd53a(X86 *RECOMP_CTX c) {
    {   /* 006fd53a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fd53au; recomp_jump(c, 0x6fd53cu); return;
}
__attribute__((noinline)) void fn_006fd53c(X86 *RECOMP_CTX c) {
    {   /* 006fd53c CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 006fd53e MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x6fd542u; recomp_jump(c, 0x6fd4b0u); return; }  /* 006fd542 JE 0x6fd4b0 */
    c->eip = 0x6fd542u; recomp_jump(c, 0x6fd548u); return;
}
__attribute__((noinline)) void fn_006fd548(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006fd548 MOV ESI,EAX */
    {   /* 006fd54a ADD EAX,0x4 */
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
    {   /* 006fd54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 006fd54e MOV dword ptr [ESP + 0x14],ESI */
    {   /* 006fd552 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd558u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd552u; recomp_jump(c, 0x6fd558u); return;
}
__attribute__((noinline)) void fn_006fd558(X86 *RECOMP_CTX c) {
    c->eip = 0x6fd558u; recomp_jump(c, 0x6fd4b0u); return;  /* 006fd558 JMP 0x6fd4b0 */
}
__attribute__((noinline)) void fn_006fd560(X86 *RECOMP_CTX c) {
    {   /* 006fd560 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0xcu));  /* 006fd561 MOV ESI,dword ptr [ECX + 0xc] */
    {   /* 006fd564 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd566u; recomp_jump(c, 0x6fd57au); return; }  /* 006fd566 JE 0x6fd57a */
    c->eip = 0x6fd566u; recomp_jump(c, 0x6fd568u); return;
}
__attribute__((noinline)) void fn_006fd568(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fd568 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd56a MOV ECX,ESI */
    {   /* 006fd56c CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd56fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd56cu; recomp_jump(c, 0x6fd56fu); return;
}
__attribute__((noinline)) void fn_006fd56f(X86 *RECOMP_CTX c) {
    {   /* 006fd56f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd571u; recomp_jump(c, 0x6fd57eu); return; }  /* 006fd571 JNE 0x6fd57e */
    c->eip = 0x6fd571u; recomp_jump(c, 0x6fd573u); return;
}
__attribute__((noinline)) void fn_006fd573(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 006fd573 MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 006fd576 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd578u; recomp_jump(c, 0x6fd568u); return; }  /* 006fd578 JNE 0x6fd568 */
    c->eip = 0x6fd578u; recomp_jump(c, 0x6fd57au); return;
}
__attribute__((noinline)) void fn_006fd57a(X86 *RECOMP_CTX c) {
    {   /* 006fd57a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd57c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd57d RET */
}
__attribute__((noinline)) void fn_006fd57e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fd57e MOV AL,0x1 */
    {   /* 006fd580 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd581 RET */
}
__attribute__((noinline)) void fn_006fd590(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x184u));  /* 006fd590 MOV EAX,dword ptr [ECX + 0x184] */
    {   /* 006fd596 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd598u; recomp_jump(c, 0x6fd5b6u); return; }  /* 006fd598 JE 0x6fd5b6 */
    c->eip = 0x6fd598u; recomp_jump(c, 0x6fd59au); return;
}
__attribute__((noinline)) void fn_006fd59a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 006fd59a LEA EBX,dword ptr [EBX] */
    c->eip = 0x6fd59au; recomp_jump(c, 0x6fd5a0u); return;
}
__attribute__((noinline)) void fn_006fd5a0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x8u);  /* 006fd5a0 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 006fd5a3 MOV ECX,dword ptr [ECX] */
    {   /* 006fd5a5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 006fd5a7 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6fd5a9u; recomp_jump(c, 0x6fd5b2u); return; }  /* 006fd5a9 JE 0x6fd5b2 */
    c->eip = 0x6fd5a9u; recomp_jump(c, 0x6fd5abu); return;
}
__attribute__((noinline)) void fn_006fd5ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 006fd5ab MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 006fd5ae TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd5b0u; recomp_jump(c, 0x6fd5b9u); return; }  /* 006fd5b0 JNE 0x6fd5b9 */
    c->eip = 0x6fd5b0u; recomp_jump(c, 0x6fd5b2u); return;
}
__attribute__((noinline)) void fn_006fd5b2(X86 *RECOMP_CTX c) {
    {   /* 006fd5b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd5b4u; recomp_jump(c, 0x6fd5a0u); return; }  /* 006fd5b4 JNE 0x6fd5a0 */
    c->eip = 0x6fd5b4u; recomp_jump(c, 0x6fd5b6u); return;
}
__attribute__((noinline)) void fn_006fd5b6(X86 *RECOMP_CTX c) {
    {   /* 006fd5b6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd5b8 RET */
}
__attribute__((noinline)) void fn_006fd5b9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fd5b9 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd5bb RET */
}
__attribute__((noinline)) void fn_006fd5c0(X86 *RECOMP_CTX c) {
    {   /* 006fd5c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd5c2 PUSH 0x9877dc */
        uint32_t v_ = 0x9877dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fd5c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fd5cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fd5ce MOV dword ptr FS:[0x0],ESP */
    {   /* 006fd5d5 SUB ESP,0x8 */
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
    {   /* 006fd5d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd5d9 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 006fd5db MOV dword ptr [ESP + 0x8],0x0 */
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 006fd5e3 MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 006fd5e9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd5ebu; recomp_jump(c, 0x6fd619u); return; }  /* 006fd5eb JNE 0x6fd619 */
    c->eip = 0x6fd5ebu; recomp_jump(c, 0x6fd5edu); return;
}
__attribute__((noinline)) void fn_006fd5ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006fd5ed MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 006fd5f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 006fd5f3 MOV ESI,dword ptr [ESP + 0x1c] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 006fd5f7 MOV dword ptr [ESI],EAX */
    if (c->eflags_zf) { c->eip = 0x6fd5f9u; recomp_jump(c, 0x6fd605u); return; }  /* 006fd5f9 JE 0x6fd605 */
    c->eip = 0x6fd5f9u; recomp_jump(c, 0x6fd5fbu); return;
}
__attribute__((noinline)) void fn_006fd5fb(X86 *RECOMP_CTX c) {
    {   /* 006fd5fb ADD EAX,0x4 */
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
    {   /* 006fd5fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd5ff CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd605u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd5ffu; recomp_jump(c, 0x6fd605u); return;
}
__attribute__((noinline)) void fn_006fd605(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006fd605 MOV EAX,ESI */
    {   /* 006fd607 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fd608 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fd60c MOV dword ptr FS:[0x0],ECX */
    {   /* 006fd613 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006fd616 RET 0xc */
}
__attribute__((noinline)) void fn_006fd619(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 006fd619 MOV dword ptr [ESP + 0x4],0x0 */
    {   /* 006fd621 PUSH 0xb48300 */
        uint32_t v_ = 0xb48300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 006fd626 MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 006fd62e CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd634u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd62eu; recomp_jump(c, 0x6fd634u); return;
}
__attribute__((noinline)) void fn_006fd634(X86 *RECOMP_CTX c) {
    {   /* 006fd634 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd63au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd634u; recomp_jump(c, 0x6fd63au); return;
}
__attribute__((noinline)) void fn_006fd63a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4837cu);  /* 006fd63a MOV ECX,dword ptr [0xb4837c] */
    wr32(0xb48378u, (uint32_t)(c->r[0]));  /* 006fd640 MOV dword ptr [0xb48378],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 006fd645 MOV AL,byte ptr [ESP + 0x24] */
    {   /* 006fd649 INC ECX */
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
    {   /* 006fd64a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4837cu, (uint32_t)(c->r[1]));  /* 006fd64c MOV dword ptr [0xb4837c],ECX */
    if (c->eflags_zf) { c->eip = 0x6fd652u; recomp_jump(c, 0x6fd689u); return; }  /* 006fd652 JE 0x6fd689 */
    c->eip = 0x6fd652u; recomp_jump(c, 0x6fd654u); return;
}
__attribute__((noinline)) void fn_006fd654(X86 *RECOMP_CTX c) {
    {   /* 006fd654 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd656 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd65bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fd656u; recomp_jump(c, 0x6fd65bu); return;
}
__attribute__((noinline)) void fn_006fd65b(X86 *RECOMP_CTX c) {
    {   /* 006fd65b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006fd65e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006fd662 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x2u));  /* 006fd664 MOV byte ptr [ESP + 0x14],0x2 */
    if (c->eflags_zf) { c->eip = 0x6fd669u; recomp_jump(c, 0x6fd67fu); return; }  /* 006fd669 JE 0x6fd67f */
    c->eip = 0x6fd669u; recomp_jump(c, 0x6fd66bu); return;
}
__attribute__((noinline)) void fn_006fd66b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006fd66b MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 006fd66f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006fd670 MOV ECX,EAX */
    {   /* 006fd672 CALL 0x7723e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd677u);
        recomp_call(c, 0x7723e0u);
    }
    c->eip = 0x6fd672u; recomp_jump(c, 0x6fd677u); return;
}
__attribute__((noinline)) void fn_006fd677(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 006fd677 MOV byte ptr [ESP + 0x14],0x1 */
    {   /* 006fd67c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fd67du; recomp_jump(c, 0x6fd68eu); return;  /* 006fd67d JMP 0x6fd68e */
}
__attribute__((noinline)) void fn_006fd67f(X86 *RECOMP_CTX c) {
    {   /* 006fd67f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 006fd681 MOV byte ptr [ESP + 0x14],0x1 */
    {   /* 006fd686 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fd687u; recomp_jump(c, 0x6fd68eu); return;  /* 006fd687 JMP 0x6fd68e */
}
__attribute__((noinline)) void fn_006fd689(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006fd689 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006fd68d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fd68du; recomp_jump(c, 0x6fd68eu); return;
}
__attribute__((noinline)) void fn_006fd68e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 006fd68e LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 006fd692 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd697u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x6fd692u; recomp_jump(c, 0x6fd697u); return;
}
__attribute__((noinline)) void fn_006fd697(X86 *RECOMP_CTX c) {
    {   /* 006fd697 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[6] + 0x184u));  /* 006fd698 MOV EBP,dword ptr [ESI + 0x184] */
    {   /* 006fd69e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd6a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd6a1u; recomp_jump(c, 0x6fd703u); return; }  /* 006fd6a1 JE 0x6fd703 */
    c->eip = 0x6fd6a1u; recomp_jump(c, 0x6fd6a3u); return;
}
__attribute__((noinline)) void fn_006fd6a3(X86 *RECOMP_CTX c) {
    {   /* 006fd6a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fd6a3u; recomp_jump(c, 0x6fd6a4u); return;
}
__attribute__((noinline)) void fn_006fd6a4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 006fd6a4 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 006fd6a7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0x8u);  /* 006fd6a9 LEA EAX,dword ptr [EBP + 0x8] */
    c->r[5] = rd32(c->r[5]);  /* 006fd6ac MOV EBP,dword ptr [EBP] */
    if (c->eflags_zf) { c->eip = 0x6fd6afu; recomp_jump(c, 0x6fd6feu); return; }  /* 006fd6af JE 0x6fd6fe */
    c->eip = 0x6fd6afu; recomp_jump(c, 0x6fd6b1u); return;
}
__attribute__((noinline)) void fn_006fd6b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fd6b1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd6b3 MOV ECX,ESI */
    {   /* 006fd6b5 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd6b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd6b5u; recomp_jump(c, 0x6fd6b8u); return;
}
__attribute__((noinline)) void fn_006fd6b8(X86 *RECOMP_CTX c) {
    {   /* 006fd6b8 CMP EAX,0xa */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x6fd6bbu; recomp_jump(c, 0x6fd6feu); return; }  /* 006fd6bb JG 0x6fd6fe */
    c->eip = 0x6fd6bbu; recomp_jump(c, 0x6fd6bdu); return;
}
__attribute__((noinline)) void fn_006fd6bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd6bd MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fd6bf MOV ECX,ESI */
    {   /* 006fd6c1 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd6c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd6c1u; recomp_jump(c, 0x6fd6c4u); return;
}
__attribute__((noinline)) void fn_006fd6c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006fd6c4 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32((c->r[1] + c->r[0] * 4u + 0x8u));  /* 006fd6c8 MOV EDI,dword ptr [ECX + EAX*0x4 + 0x8] */
    {   /* 006fd6cc CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[1] + c->r[0] * 4u + 0x8u);  /* 006fd6ce LEA EBX,dword ptr [ECX + EAX*0x4 + 0x8] */
    if (c->eflags_zf) { c->eip = 0x6fd6d2u; recomp_jump(c, 0x6fd6feu); return; }  /* 006fd6d2 JE 0x6fd6fe */
    c->eip = 0x6fd6d2u; recomp_jump(c, 0x6fd6d4u); return;
}
__attribute__((noinline)) void fn_006fd6d4(X86 *RECOMP_CTX c) {
    {   /* 006fd6d4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd6d6u; recomp_jump(c, 0x6fd6f2u); return; }  /* 006fd6d6 JE 0x6fd6f2 */
    c->eip = 0x6fd6d6u; recomp_jump(c, 0x6fd6d8u); return;
}
__attribute__((noinline)) void fn_006fd6d8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 006fd6d8 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 006fd6db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd6dc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd6e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd6dcu; recomp_jump(c, 0x6fd6e2u); return;
}
__attribute__((noinline)) void fn_006fd6e2(X86 *RECOMP_CTX c) {
    {   /* 006fd6e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd6e4u; recomp_jump(c, 0x6fd6f2u); return; }  /* 006fd6e4 JNE 0x6fd6f2 */
    c->eip = 0x6fd6e4u; recomp_jump(c, 0x6fd6e6u); return;
}
__attribute__((noinline)) void fn_006fd6e6(X86 *RECOMP_CTX c) {
    {   /* 006fd6e6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd6e8u; recomp_jump(c, 0x6fd6f2u); return; }  /* 006fd6e8 JE 0x6fd6f2 */
    c->eip = 0x6fd6e8u; recomp_jump(c, 0x6fd6eau); return;
}
__attribute__((noinline)) void fn_006fd6ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006fd6ea MOV EAX,dword ptr [EDI] */
    {   /* 006fd6ec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fd6ee MOV ECX,EDI */
    {   /* 006fd6f0 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd6f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd6f0u; recomp_jump(c, 0x6fd6f2u); return;
}
__attribute__((noinline)) void fn_006fd6f2(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 006fd6f2 MOV dword ptr [EBX],ESI */
    {   /* 006fd6f4 ADD ESI,0x4 */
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
    {   /* 006fd6f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd6f8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd6feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd6f8u; recomp_jump(c, 0x6fd6feu); return;
}
__attribute__((noinline)) void fn_006fd6fe(X86 *RECOMP_CTX c) {
    {   /* 006fd6fe TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd700u; recomp_jump(c, 0x6fd6a4u); return; }  /* 006fd700 JNE 0x6fd6a4 */
    c->eip = 0x6fd700u; recomp_jump(c, 0x6fd702u); return;
}
__attribute__((noinline)) void fn_006fd702(X86 *RECOMP_CTX c) {
    {   /* 006fd702 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6fd702u; recomp_jump(c, 0x6fd703u); return;
}
__attribute__((noinline)) void fn_006fd703(X86 *RECOMP_CTX c) {
    {   /* 006fd703 DEC dword ptr [0xb4837c] */
        uint32_t ad_ = 0xb4837cu;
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
    if (!c->eflags_zf) { c->eip = 0x6fd709u; recomp_jump(c, 0x6fd715u); return; }  /* 006fd709 JNE 0x6fd715 */
    c->eip = 0x6fd709u; recomp_jump(c, 0x6fd70bu); return;
}
__attribute__((noinline)) void fn_006fd70b(X86 *RECOMP_CTX c) {
    wr32(0xb48378u, (uint32_t)(0x0u));  /* 006fd70b MOV dword ptr [0xb48378],0x0 */
    c->eip = 0x6fd70bu; recomp_jump(c, 0x6fd715u); return;
}
__attribute__((noinline)) void fn_006fd715(X86 *RECOMP_CTX c) {
    {   /* 006fd715 PUSH 0xb48300 */
        uint32_t v_ = 0xb48300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd71a CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd720u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd71au; recomp_jump(c, 0x6fd720u); return;
}
__attribute__((noinline)) void fn_006fd720(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006fd720 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 006fd724 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006fd726 MOV EDI,dword ptr [ESP + 0x24] */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 006fd72a MOV dword ptr [EDI],ESI */
    if (c->eflags_zf) { c->eip = 0x6fd72cu; recomp_jump(c, 0x6fd738u); return; }  /* 006fd72c JE 0x6fd738 */
    c->eip = 0x6fd72cu; recomp_jump(c, 0x6fd72eu); return;
}
__attribute__((noinline)) void fn_006fd72e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fd72e LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fd731 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd732 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd738u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd732u; recomp_jump(c, 0x6fd738u); return;
}
__attribute__((noinline)) void fn_006fd738(X86 *RECOMP_CTX c) {
    {   /* 006fd738 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 006fd73a MOV dword ptr [ESP + 0x10],0x1 */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x0u));  /* 006fd742 MOV byte ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fd747u; recomp_jump(c, 0x6fd75fu); return; }  /* 006fd747 JE 0x6fd75f */
    c->eip = 0x6fd747u; recomp_jump(c, 0x6fd749u); return;
}
__attribute__((noinline)) void fn_006fd749(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006fd749 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006fd74c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd74d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd753u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd74du; recomp_jump(c, 0x6fd753u); return;
}
__attribute__((noinline)) void fn_006fd753(X86 *RECOMP_CTX c) {
    {   /* 006fd753 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd755u; recomp_jump(c, 0x6fd75fu); return; }  /* 006fd755 JNE 0x6fd75f */
    c->eip = 0x6fd755u; recomp_jump(c, 0x6fd757u); return;
}
__attribute__((noinline)) void fn_006fd757(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fd757 MOV EAX,dword ptr [ESI] */
    {   /* 006fd759 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd75b MOV ECX,ESI */
    {   /* 006fd75d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd75fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd75du; recomp_jump(c, 0x6fd75fu); return;
}
__attribute__((noinline)) void fn_006fd75f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006fd75f MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = c->r[7];  /* 006fd763 MOV EAX,EDI */
    {   /* 006fd765 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd766 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fd767 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fd768 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fd76f ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006fd772 RET 0xc */
}
__attribute__((noinline)) void fn_006fd780(X86 *RECOMP_CTX c) {
    {   /* 006fd780 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd782 PUSH 0x987800 */
        uint32_t v_ = 0x987800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fd787 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fd78d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fd78e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fd795 SUB ESP,0x8 */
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
    {   /* 006fd798 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd799 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd79a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd79c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fd79d MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006fd79f MOV dword ptr [ESP + 0xc],ESI */
    c->r[1] = rd32((c->r[7] + 0x104u));  /* 006fd7a3 MOV ECX,dword ptr [EDI + 0x104] */
    {   /* 006fd7a9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 006fd7ab MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 006fd7b1 MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x6fd7b5u; recomp_jump(c, 0x6fd7f7u); return; }  /* 006fd7b5 JE 0x6fd7f7 */
    c->eip = 0x6fd7b5u; recomp_jump(c, 0x6fd7b7u); return;
}
__attribute__((noinline)) void fn_006fd7b7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 006fd7b7 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 006fd7bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd7bc CALL 0x702220 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd7c1u);
        recomp_call(c, 0x702220u);
    }
    c->eip = 0x6fd7bcu; recomp_jump(c, 0x6fd7c1u); return;
}
__attribute__((noinline)) void fn_006fd7c1(X86 *RECOMP_CTX c) {
    {   /* 006fd7c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006fd7c2 LEA ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 006fd7c6 MOV byte ptr [ESP + 0x20],0x1 */
    {   /* 006fd7cb CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd7d0u);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x6fd7cbu; recomp_jump(c, 0x6fd7d0u); return;
}
__attribute__((noinline)) void fn_006fd7d0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006fd7d0 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 006fd7d4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x0u));  /* 006fd7d6 MOV byte ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fd7dbu; recomp_jump(c, 0x6fd7f3u); return; }  /* 006fd7db JE 0x6fd7f3 */
    c->eip = 0x6fd7dbu; recomp_jump(c, 0x6fd7ddu); return;
}
__attribute__((noinline)) void fn_006fd7dd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fd7dd LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fd7e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd7e1 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd7e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd7e1u; recomp_jump(c, 0x6fd7e3u); return;
}
__attribute__((noinline)) void fn_006fd7e3(X86 *RECOMP_CTX c) {
    {   /* 006fd7e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd7e5u; recomp_jump(c, 0x6fd7f3u); return; }  /* 006fd7e5 JNE 0x6fd7f3 */
    c->eip = 0x6fd7e5u; recomp_jump(c, 0x6fd7e7u); return;
}
__attribute__((noinline)) void fn_006fd7e7(X86 *RECOMP_CTX c) {
    {   /* 006fd7e7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd7e9u; recomp_jump(c, 0x6fd7f3u); return; }  /* 006fd7e9 JE 0x6fd7f3 */
    c->eip = 0x6fd7e9u; recomp_jump(c, 0x6fd7ebu); return;
}
__attribute__((noinline)) void fn_006fd7eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd7eb MOV EDX,dword ptr [ESI] */
    {   /* 006fd7ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd7ef MOV ECX,ESI */
    {   /* 006fd7f1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd7f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd7f1u; recomp_jump(c, 0x6fd7f3u); return;
}
__attribute__((noinline)) void fn_006fd7f3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006fd7f3 MOV ESI,dword ptr [ESP + 0xc] */
    c->eip = 0x6fd7f3u; recomp_jump(c, 0x6fd7f7u); return;
}
__attribute__((noinline)) void fn_006fd7f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006fd7f7 MOV EAX,dword ptr [EDI] */
    {   /* 006fd7f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fd7fa MOV ECX,EDI */
    {   /* 006fd7fc CALL dword ptr [EAX + 0x70] */
        uint32_t t_ = rd32((c->r[0] + 0x70u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd7ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd7fcu; recomp_jump(c, 0x6fd7ffu); return;
}
__attribute__((noinline)) void fn_006fd7ff(X86 *RECOMP_CTX c) {
    {   /* 006fd7ff TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006fd801 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fd809u; recomp_jump(c, 0x6fd81du); return; }  /* 006fd809 JE 0x6fd81d */
    c->eip = 0x6fd809u; recomp_jump(c, 0x6fd80bu); return;
}
__attribute__((noinline)) void fn_006fd80b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fd80b LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fd80e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd80f CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x6fd811u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd80fu; recomp_jump(c, 0x6fd811u); return;
}
__attribute__((noinline)) void fn_006fd811(X86 *RECOMP_CTX c) {
    {   /* 006fd811 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd813u; recomp_jump(c, 0x6fd81du); return; }  /* 006fd813 JNE 0x6fd81d */
    c->eip = 0x6fd813u; recomp_jump(c, 0x6fd815u); return;
}
__attribute__((noinline)) void fn_006fd815(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fd815 MOV EDX,dword ptr [ESI] */
    {   /* 006fd817 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd819 MOV ECX,ESI */
    {   /* 006fd81b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fd81du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd81bu; recomp_jump(c, 0x6fd81du); return;
}
__attribute__((noinline)) void fn_006fd81d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006fd81d MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006fd821 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd822 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd823 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fd824 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fd82b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fd82e RET */
}
__attribute__((noinline)) void fn_006fd830(X86 *RECOMP_CTX c) {
    {   /* 006fd830 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x184u));  /* 006fd831 MOV ESI,dword ptr [ECX + 0x184] */
    {   /* 006fd837 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd839u; recomp_jump(c, 0x6fd86fu); return; }  /* 006fd839 JE 0x6fd86f */
    c->eip = 0x6fd839u; recomp_jump(c, 0x6fd83bu); return;
}
__attribute__((noinline)) void fn_006fd83b(X86 *RECOMP_CTX c) {
    {   /* 006fd83b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 006fd83c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6fd83cu; recomp_jump(c, 0x6fd840u); return;
}
__attribute__((noinline)) void fn_006fd840(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 006fd840 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 006fd843 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 006fd845 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 006fd848 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x6fd84au; recomp_jump(c, 0x6fd858u); return; }  /* 006fd84a JE 0x6fd858 */
    c->eip = 0x6fd84au; recomp_jump(c, 0x6fd84cu); return;
}
__attribute__((noinline)) void fn_006fd84c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006fd84c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006fd84e MOV ECX,EDI */
    {   /* 006fd850 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd853u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd850u; recomp_jump(c, 0x6fd853u); return;
}
__attribute__((noinline)) void fn_006fd853(X86 *RECOMP_CTX c) {
    {   /* 006fd853 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x6fd856u; recomp_jump(c, 0x6fd861u); return; }  /* 006fd856 JE 0x6fd861 */
    c->eip = 0x6fd856u; recomp_jump(c, 0x6fd858u); return;
}
__attribute__((noinline)) void fn_006fd858(X86 *RECOMP_CTX c) {
    {   /* 006fd858 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd85au; recomp_jump(c, 0x6fd840u); return; }  /* 006fd85a JNE 0x6fd840 */
    c->eip = 0x6fd85au; recomp_jump(c, 0x6fd85cu); return;
}
__attribute__((noinline)) void fn_006fd85c(X86 *RECOMP_CTX c) {
    {   /* 006fd85c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd85d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd85e RET 0x4 */
}
__attribute__((noinline)) void fn_006fd861(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006fd861 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 006fd865 MOV EDX,dword ptr [ECX] */
    {   /* 006fd867 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd868 CALL dword ptr [EDX + 0xb8] */
        uint32_t t_ = rd32((c->r[2] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd86eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd868u; recomp_jump(c, 0x6fd86eu); return;
}
__attribute__((noinline)) void fn_006fd86e(X86 *RECOMP_CTX c) {
    {   /* 006fd86e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x6fd86eu; recomp_jump(c, 0x6fd86fu); return;
}
__attribute__((noinline)) void fn_006fd86f(X86 *RECOMP_CTX c) {
    {   /* 006fd86f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd870 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd880(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006fd880 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006fd884 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 006fd885 MOV EBP,dword ptr [EAX + 0x8] */
    {   /* 006fd888 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd88au; recomp_jump(c, 0x6fd8dbu); return; }  /* 006fd88a JE 0x6fd8db */
    c->eip = 0x6fd88au; recomp_jump(c, 0x6fd88cu); return;
}
__attribute__((noinline)) void fn_006fd88c(X86 *RECOMP_CTX c) {
    {   /* 006fd88c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd88d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd88e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 006fd88f NOP */
    c->eip = 0x6fd88fu; recomp_jump(c, 0x6fd890u); return;
}
__attribute__((noinline)) void fn_006fd890(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006fd890 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 006fd894 MOV ESI,dword ptr [ECX + 0x4] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 006fd897 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 006fd89a MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[5] + 0x8u);  /* 006fd89c LEA EAX,dword ptr [EBP + 0x8] */
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 006fd89f MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 006fd8a2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd8a3 MOV ECX,ESI */
    {   /* 006fd8a5 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd8a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd8a5u; recomp_jump(c, 0x6fd8a8u); return;
}
__attribute__((noinline)) void fn_006fd8a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006fd8a8 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[7] = rd32((c->r[1] + c->r[0] * 4u));  /* 006fd8ab MOV EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 006fd8ae TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd8b0u; recomp_jump(c, 0x6fd8c8u); return; }  /* 006fd8b0 JE 0x6fd8c8 */
    c->eip = 0x6fd8b0u; recomp_jump(c, 0x6fd8b2u); return;
}
__attribute__((noinline)) void fn_006fd8b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 006fd8b2 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 006fd8b5 MOV EDX,dword ptr [ESI] */
    {   /* 006fd8b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd8b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd8b9 MOV ECX,ESI */
    {   /* 006fd8bb CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd8beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd8bbu; recomp_jump(c, 0x6fd8beu); return;
}
__attribute__((noinline)) void fn_006fd8be(X86 *RECOMP_CTX c) {
    {   /* 006fd8be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd8c0u; recomp_jump(c, 0x6fd8d4u); return; }  /* 006fd8c0 JNE 0x6fd8d4 */
    c->eip = 0x6fd8c0u; recomp_jump(c, 0x6fd8c2u); return;
}
__attribute__((noinline)) void fn_006fd8c2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 006fd8c2 MOV EDI,dword ptr [EDI] */
    {   /* 006fd8c4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd8c6u; recomp_jump(c, 0x6fd8b2u); return; }  /* 006fd8c6 JNE 0x6fd8b2 */
    c->eip = 0x6fd8c6u; recomp_jump(c, 0x6fd8c8u); return;
}
__attribute__((noinline)) void fn_006fd8c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006fd8c8 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 006fd8cc MOV EDX,dword ptr [EBX] */
    {   /* 006fd8ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006fd8cf MOV ECX,EBX */
    {   /* 006fd8d1 CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd8d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd8d1u; recomp_jump(c, 0x6fd8d4u); return;
}
__attribute__((noinline)) void fn_006fd8d4(X86 *RECOMP_CTX c) {
    {   /* 006fd8d4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd8d6u; recomp_jump(c, 0x6fd890u); return; }  /* 006fd8d6 JNE 0x6fd890 */
    c->eip = 0x6fd8d6u; recomp_jump(c, 0x6fd8d8u); return;
}
__attribute__((noinline)) void fn_006fd8d8(X86 *RECOMP_CTX c) {
    {   /* 006fd8d8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd8d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fd8da POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6fd8dau; recomp_jump(c, 0x6fd8dbu); return;
}
__attribute__((noinline)) void fn_006fd8db(X86 *RECOMP_CTX c) {
    {   /* 006fd8db POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fd8dc RET 0x8 */
}
__attribute__((noinline)) void fn_006fd8e0(X86 *RECOMP_CTX c) {
    {   /* 006fd8e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd8e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006fd8e2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006fd8e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fd8e7 MOV ESI,ECX */
    {   /* 006fd8e9 CALL 0x6f1ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd8eeu);
        recomp_call(c, 0x6f1ec0u);
    }
    c->eip = 0x6fd8e9u; recomp_jump(c, 0x6fd8eeu); return;
}
__attribute__((noinline)) void fn_006fd8ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 006fd8ee MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 006fd8f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd8f6u; recomp_jump(c, 0x6fd907u); return; }  /* 006fd8f6 JE 0x6fd907 */
    c->eip = 0x6fd8f6u; recomp_jump(c, 0x6fd8f8u); return;
}
__attribute__((noinline)) void fn_006fd8f8(X86 *RECOMP_CTX c) {
    {   /* 006fd8f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x180u);  /* 006fd8f9 LEA EAX,dword ptr [ESI + 0x180] */
    {   /* 006fd8ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fd900 MOV ECX,ESI */
    {   /* 006fd902 CALL 0x6fd880 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd907u);
        recomp_call(c, 0x6fd880u);
    }
    c->eip = 0x6fd902u; recomp_jump(c, 0x6fd907u); return;
}
__attribute__((noinline)) void fn_006fd907(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x190u));  /* 006fd907 MOV ECX,dword ptr [ESI + 0x190] */
    {   /* 006fd90d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd90fu; recomp_jump(c, 0x6fd917u); return; }  /* 006fd90f JE 0x6fd917 */
    c->eip = 0x6fd90fu; recomp_jump(c, 0x6fd911u); return;
}
__attribute__((noinline)) void fn_006fd911(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006fd911 MOV EDX,dword ptr [ECX] */
    {   /* 006fd913 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd914 CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd917u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd914u; recomp_jump(c, 0x6fd917u); return;
}
__attribute__((noinline)) void fn_006fd917(X86 *RECOMP_CTX c) {
    {   /* 006fd917 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd918 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd919 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd920(X86 *RECOMP_CTX c) {
    {   /* 006fd920 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006fd921 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006fd925 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd926 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fd927 MOV EDI,ECX */
    {   /* 006fd929 CALL 0x6f2200 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd92eu);
        recomp_call(c, 0x6f2200u);
    }
    c->eip = 0x6fd929u; recomp_jump(c, 0x6fd92eu); return;
}
__attribute__((noinline)) void fn_006fd92e(X86 *RECOMP_CTX c) {
    {   /* 006fd92e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd930u; recomp_jump(c, 0x6fd937u); return; }  /* 006fd930 JNE 0x6fd937 */
    c->eip = 0x6fd930u; recomp_jump(c, 0x6fd932u); return;
}
__attribute__((noinline)) void fn_006fd932(X86 *RECOMP_CTX c) {
    {   /* 006fd932 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fd933 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd934 RET 0x4 */
}
__attribute__((noinline)) void fn_006fd937(X86 *RECOMP_CTX c) {
    {   /* 006fd937 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x184u));  /* 006fd938 MOV ESI,dword ptr [EDI + 0x184] */
    {   /* 006fd93e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd940u; recomp_jump(c, 0x6fd958u); return; }  /* 006fd940 JE 0x6fd958 */
    c->eip = 0x6fd940u; recomp_jump(c, 0x6fd942u); return;
}
__attribute__((noinline)) void fn_006fd942(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006fd942 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 006fd945 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 006fd947 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 006fd94a MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x6fd94cu; recomp_jump(c, 0x6fd954u); return; }  /* 006fd94c JE 0x6fd954 */
    c->eip = 0x6fd94cu; recomp_jump(c, 0x6fd94eu); return;
}
__attribute__((noinline)) void fn_006fd94e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006fd94e MOV EAX,dword ptr [ECX] */
    {   /* 006fd950 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd951 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd954u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd951u; recomp_jump(c, 0x6fd954u); return;
}
__attribute__((noinline)) void fn_006fd954(X86 *RECOMP_CTX c) {
    {   /* 006fd954 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd956u; recomp_jump(c, 0x6fd942u); return; }  /* 006fd956 JNE 0x6fd942 */
    c->eip = 0x6fd956u; recomp_jump(c, 0x6fd958u); return;
}
__attribute__((noinline)) void fn_006fd958(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x190u));  /* 006fd958 MOV ECX,dword ptr [EDI + 0x190] */
    {   /* 006fd95e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd960 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6fd961u; recomp_jump(c, 0x6fd969u); return; }  /* 006fd961 JE 0x6fd969 */
    c->eip = 0x6fd961u; recomp_jump(c, 0x6fd963u); return;
}
__attribute__((noinline)) void fn_006fd963(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006fd963 MOV EDX,dword ptr [ECX] */
    {   /* 006fd965 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd966 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd969u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd966u; recomp_jump(c, 0x6fd969u); return;
}
__attribute__((noinline)) void fn_006fd969(X86 *RECOMP_CTX c) {
    {   /* 006fd969 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fd96a MOV AL,0x1 */
    {   /* 006fd96c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd96d RET 0x4 */
}
__attribute__((noinline)) void fn_006fd970(X86 *RECOMP_CTX c) {
    {   /* 006fd970 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd971 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006fd972 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006fd976 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006fd977 MOV EBX,ECX */
    {   /* 006fd979 CALL 0x6f2330 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd97eu);
        recomp_call(c, 0x6f2330u);
    }
    c->eip = 0x6fd979u; recomp_jump(c, 0x6fd97eu); return;
}
__attribute__((noinline)) void fn_006fd97e(X86 *RECOMP_CTX c) {
    {   /* 006fd97e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd980u; recomp_jump(c, 0x6fd9b6u); return; }  /* 006fd980 JE 0x6fd9b6 */
    c->eip = 0x6fd980u; recomp_jump(c, 0x6fd982u); return;
}
__attribute__((noinline)) void fn_006fd982(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x100u))) & 0xffu);  /* 006fd982 MOV AL,byte ptr [EBP + 0x100] */
    {   /* 006fd988 XOR AL,byte ptr [EBX + 0x100] */
        uint32_t r_ = ((uint8_t)c->r[0] ^ rd8((c->r[3] + 0x100u))) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd98e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd990u; recomp_jump(c, 0x6fd9b6u); return; }  /* 006fd990 JNE 0x6fd9b6 */
    c->eip = 0x6fd990u; recomp_jump(c, 0x6fd992u); return;
}
__attribute__((noinline)) void fn_006fd992(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x118u);  /* 006fd992 LEA ECX,dword ptr [EBP + 0x118] */
    {   /* 006fd998 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x118u);  /* 006fd999 LEA ECX,dword ptr [EBX + 0x118] */
    {   /* 006fd99f CALL 0x730660 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fd9a4u);
        recomp_call(c, 0x730660u);
    }
    c->eip = 0x6fd99fu; recomp_jump(c, 0x6fd9a4u); return;
}
__attribute__((noinline)) void fn_006fd9a4(X86 *RECOMP_CTX c) {
    {   /* 006fd9a4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd9a6u; recomp_jump(c, 0x6fd9b6u); return; }  /* 006fd9a6 JNE 0x6fd9b6 */
    c->eip = 0x6fd9a6u; recomp_jump(c, 0x6fd9a8u); return;
}
__attribute__((noinline)) void fn_006fd9a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x18cu));  /* 006fd9a8 MOV EAX,dword ptr [EBX + 0x18c] */
    {   /* 006fd9ae CMP EAX,dword ptr [EBP + 0x18c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0x18cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd9b4u; recomp_jump(c, 0x6fd9bdu); return; }  /* 006fd9b4 JE 0x6fd9bd */
    c->eip = 0x6fd9b4u; recomp_jump(c, 0x6fd9b6u); return;
}
__attribute__((noinline)) void fn_006fd9b6(X86 *RECOMP_CTX c) {
    {   /* 006fd9b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fd9b7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd9b9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fd9ba RET 0x4 */
}
__attribute__((noinline)) void fn_006fd9bd(X86 *RECOMP_CTX c) {
    {   /* 006fd9bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fd9bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd9c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6fd9c1u; recomp_jump(c, 0x6fd9f8u); return; }  /* 006fd9c1 JBE 0x6fd9f8 */
    c->eip = 0x6fd9c1u; recomp_jump(c, 0x6fd9c3u); return;
}
__attribute__((noinline)) void fn_006fd9c3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x184u));  /* 006fd9c3 MOV ESI,dword ptr [EBX + 0x184] */
    {   /* 006fd9c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[5] + 0x184u));  /* 006fd9cb MOV EDI,dword ptr [EBP + 0x184] */
    if (c->eflags_zf) { c->eip = 0x6fd9d1u; recomp_jump(c, 0x6fd9f8u); return; }  /* 006fd9d1 JE 0x6fd9f8 */
    c->eip = 0x6fd9d1u; recomp_jump(c, 0x6fd9d3u); return;
}
__attribute__((noinline)) void fn_006fd9d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006fd9d3 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 006fd9d6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 006fd9d8 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 006fd9db MOV ESI,dword ptr [ESI] */
    c->r[0] = (c->r[7] + 0x8u);  /* 006fd9dd LEA EAX,dword ptr [EDI + 0x8] */
    c->r[7] = rd32(c->r[7]);  /* 006fd9e0 MOV EDI,dword ptr [EDI] */
    c->r[0] = rd32(c->r[0]);  /* 006fd9e2 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6fd9e4u; recomp_jump(c, 0x6fda1fu); return; }  /* 006fd9e4 JE 0x6fda1f */
    c->eip = 0x6fd9e4u; recomp_jump(c, 0x6fd9e6u); return;
}
__attribute__((noinline)) void fn_006fd9e6(X86 *RECOMP_CTX c) {
    {   /* 006fd9e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd9e8u; recomp_jump(c, 0x6fda16u); return; }  /* 006fd9e8 JE 0x6fda16 */
    c->eip = 0x6fd9e8u; recomp_jump(c, 0x6fd9eau); return;
}
__attribute__((noinline)) void fn_006fd9ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006fd9ea MOV EDX,dword ptr [ECX] */
    {   /* 006fd9ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fd9ed CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fd9f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fd9edu; recomp_jump(c, 0x6fd9f0u); return;
}
__attribute__((noinline)) void fn_006fd9f0(X86 *RECOMP_CTX c) {
    {   /* 006fd9f0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fd9f2u; recomp_jump(c, 0x6fda16u); return; }  /* 006fd9f2 JE 0x6fda16 */
    c->eip = 0x6fd9f2u; recomp_jump(c, 0x6fd9f4u); return;
}
__attribute__((noinline)) void fn_006fd9f4(X86 *RECOMP_CTX c) {
    {   /* 006fd9f4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fd9f6u; recomp_jump(c, 0x6fd9d3u); return; }  /* 006fd9f6 JNE 0x6fd9d3 */
    c->eip = 0x6fd9f6u; recomp_jump(c, 0x6fd9f8u); return;
}
__attribute__((noinline)) void fn_006fd9f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x190u));  /* 006fd9f8 MOV ECX,dword ptr [EBX + 0x190] */
    {   /* 006fd9fe TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x190u));  /* 006fda00 MOV EAX,dword ptr [EBP + 0x190] */
    if (c->eflags_zf) { c->eip = 0x6fda06u; recomp_jump(c, 0x6fda25u); return; }  /* 006fda06 JE 0x6fda25 */
    c->eip = 0x6fda06u; recomp_jump(c, 0x6fda08u); return;
}
__attribute__((noinline)) void fn_006fda08(X86 *RECOMP_CTX c) {
    {   /* 006fda08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fda0au; recomp_jump(c, 0x6fda25u); return; }  /* 006fda0a JE 0x6fda25 */
    c->eip = 0x6fda0au; recomp_jump(c, 0x6fda0cu); return;
}
__attribute__((noinline)) void fn_006fda0c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006fda0c MOV EDX,dword ptr [ECX] */
    {   /* 006fda0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fda0f CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fda12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fda0fu; recomp_jump(c, 0x6fda12u); return;
}
__attribute__((noinline)) void fn_006fda12(X86 *RECOMP_CTX c) {
    {   /* 006fda12 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fda14u; recomp_jump(c, 0x6fda29u); return; }  /* 006fda14 JNE 0x6fda29 */
    c->eip = 0x6fda14u; recomp_jump(c, 0x6fda16u); return;
}
__attribute__((noinline)) void fn_006fda16(X86 *RECOMP_CTX c) {
    {   /* 006fda16 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fda17 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fda18 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fda19 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fda1b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fda1c RET 0x4 */
}
__attribute__((noinline)) void fn_006fda1f(X86 *RECOMP_CTX c) {
    {   /* 006fda1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fda21u; recomp_jump(c, 0x6fda16u); return; }  /* 006fda21 JNE 0x6fda16 */
    c->eip = 0x6fda21u; recomp_jump(c, 0x6fda23u); return;
}
__attribute__((noinline)) void fn_006fda23(X86 *RECOMP_CTX c) {
    c->eip = 0x6fda23u; recomp_jump(c, 0x6fd9f4u); return;  /* 006fda23 JMP 0x6fd9f4 */
}
__attribute__((noinline)) void fn_006fda25(X86 *RECOMP_CTX c) {
    {   /* 006fda25 CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x6fda27u; recomp_jump(c, 0x6fda16u); return; }  /* 006fda27 JNE 0x6fda16 */
    c->eip = 0x6fda27u; recomp_jump(c, 0x6fda29u); return;
}
__attribute__((noinline)) void fn_006fda29(X86 *RECOMP_CTX c) {
    {   /* 006fda29 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fda2a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fda2b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fda2c MOV AL,0x1 */
    {   /* 006fda2e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fda2f RET 0x4 */
}
__attribute__((noinline)) void fn_006fda40(X86 *RECOMP_CTX c) {
    {   /* 006fda40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fda41 MOV ESI,ECX */
    {   /* 006fda43 CALL 0x6fd1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fda48u);
        recomp_call(c, 0x6fd1e0u);
    }
    c->eip = 0x6fda43u; recomp_jump(c, 0x6fda48u); return;
}
__attribute__((noinline)) void fn_006fda48(X86 *RECOMP_CTX c) {
    {   /* 006fda48 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fda4du; recomp_jump(c, 0x6fda58u); return; }  /* 006fda4d JE 0x6fda58 */
    c->eip = 0x6fda4du; recomp_jump(c, 0x6fda4fu); return;
}
__attribute__((noinline)) void fn_006fda4f(X86 *RECOMP_CTX c) {
    {   /* 006fda4f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fda50 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fda55u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6fda50u; recomp_jump(c, 0x6fda55u); return;
}
__attribute__((noinline)) void fn_006fda55(X86 *RECOMP_CTX c) {
    {   /* 006fda55 ADD ESP,0x4 */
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
    c->eip = 0x6fda55u; recomp_jump(c, 0x6fda58u); return;
}
__attribute__((noinline)) void fn_006fda58(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006fda58 MOV EAX,ESI */
    {   /* 006fda5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fda5b RET 0x4 */
}
__attribute__((noinline)) void fn_006fda60(X86 *RECOMP_CTX c) {
    {   /* 006fda60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fda61 MOV ESI,ECX */
    {   /* 006fda63 CALL 0x6fd190 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fda68u);
        recomp_call(c, 0x6fd190u);
    }
    c->eip = 0x6fda63u; recomp_jump(c, 0x6fda68u); return;
}
__attribute__((noinline)) void fn_006fda68(X86 *RECOMP_CTX c) {
    {   /* 006fda68 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fda6du; recomp_jump(c, 0x6fda78u); return; }  /* 006fda6d JE 0x6fda78 */
    c->eip = 0x6fda6du; recomp_jump(c, 0x6fda6fu); return;
}
__attribute__((noinline)) void fn_006fda6f(X86 *RECOMP_CTX c) {
    {   /* 006fda6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fda70 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fda75u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6fda70u; recomp_jump(c, 0x6fda75u); return;
}
__attribute__((noinline)) void fn_006fda75(X86 *RECOMP_CTX c) {
    {   /* 006fda75 ADD ESP,0x4 */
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
    c->eip = 0x6fda75u; recomp_jump(c, 0x6fda78u); return;
}
__attribute__((noinline)) void fn_006fda78(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006fda78 MOV EAX,ESI */
    {   /* 006fda7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fda7b RET 0x4 */
}
__attribute__((noinline)) void fn_006fda80(X86 *RECOMP_CTX c) {
    {   /* 006fda80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fda81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fda82 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 006fda84 MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 006fda87 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fda89u; recomp_jump(c, 0x6fdaa2u); return; }  /* 006fda89 JE 0x6fdaa2 */
    c->eip = 0x6fda89u; recomp_jump(c, 0x6fda8bu); return;
}
__attribute__((noinline)) void fn_006fda8b(X86 *RECOMP_CTX c) {
    c->eip = 0x6fda8bu; recomp_jump(c, 0x6fda90u); return;  /* 006fda8b JMP 0x6fda90 */
}
__attribute__((noinline)) void fn_006fda90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fda90 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fda92 MOV ECX,ESI */
    {   /* 006fda94 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fda97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fda94u; recomp_jump(c, 0x6fda97u); return;
}
__attribute__((noinline)) void fn_006fda97(X86 *RECOMP_CTX c) {
    {   /* 006fda97 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fda99u; recomp_jump(c, 0x6fdb0du); return; }  /* 006fda99 JNE 0x6fdb0d */
    c->eip = 0x6fda99u; recomp_jump(c, 0x6fda9bu); return;
}
__attribute__((noinline)) void fn_006fda9b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 006fda9b MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 006fda9e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdaa0u; recomp_jump(c, 0x6fda90u); return; }  /* 006fdaa0 JNE 0x6fda90 */
    c->eip = 0x6fdaa0u; recomp_jump(c, 0x6fdaa2u); return;
}
__attribute__((noinline)) void fn_006fdaa2(X86 *RECOMP_CTX c) {
    {   /* 006fdaa2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fdaa2u; recomp_jump(c, 0x6fdaa4u); return;
}
__attribute__((noinline)) void fn_006fdaa4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 006fdaa4 MOV DL,byte ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006fdaa8 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006fdaac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006fdaae SETE AL */
    {   /* 006fdab1 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 006fdab3 MOV byte ptr [ECX],AL */
    if (!c->eflags_zf) { c->eip = 0x6fdab5u; recomp_jump(c, 0x6fdabcu); return; }  /* 006fdab5 JNE 0x6fdabc */
    c->eip = 0x6fdab5u; recomp_jump(c, 0x6fdab7u); return;
}
__attribute__((noinline)) void fn_006fdab7(X86 *RECOMP_CTX c) {
    {   /* 006fdab7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006fdab9 SETE DL */
    c->eip = 0x6fdab9u; recomp_jump(c, 0x6fdabcu); return;
}
__attribute__((noinline)) void fn_006fdabc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x184u));  /* 006fdabc MOV EAX,dword ptr [EDI + 0x184] */
    {   /* 006fdac2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdac4u; recomp_jump(c, 0x6fdadcu); return; }  /* 006fdac4 JE 0x6fdadc */
    c->eip = 0x6fdac4u; recomp_jump(c, 0x6fdac6u); return;
}
__attribute__((noinline)) void fn_006fdac6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x8u);  /* 006fdac6 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 006fdac9 MOV ECX,dword ptr [ECX] */
    {   /* 006fdacb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 006fdacd MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6fdacfu; recomp_jump(c, 0x6fdad8u); return; }  /* 006fdacf JE 0x6fdad8 */
    c->eip = 0x6fdacfu; recomp_jump(c, 0x6fdad1u); return;
}
__attribute__((noinline)) void fn_006fdad1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0xcu));  /* 006fdad1 MOV ESI,dword ptr [ECX + 0xc] */
    {   /* 006fdad4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdad6u; recomp_jump(c, 0x6fdb11u); return; }  /* 006fdad6 JNE 0x6fdb11 */
    c->eip = 0x6fdad6u; recomp_jump(c, 0x6fdad8u); return;
}
__attribute__((noinline)) void fn_006fdad8(X86 *RECOMP_CTX c) {
    {   /* 006fdad8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdadau; recomp_jump(c, 0x6fdac6u); return; }  /* 006fdada JNE 0x6fdac6 */
    c->eip = 0x6fdadau; recomp_jump(c, 0x6fdadcu); return;
}
__attribute__((noinline)) void fn_006fdadc(X86 *RECOMP_CTX c) {
    {   /* 006fdadc XOR CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdade TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdae0u; recomp_jump(c, 0x6fdb13u); return; }  /* 006fdae0 JNE 0x6fdb13 */
    c->eip = 0x6fdae0u; recomp_jump(c, 0x6fdae2u); return;
}
__attribute__((noinline)) void fn_006fdae2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 006fdae2 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 006fdae5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdae7u; recomp_jump(c, 0x6fdb13u); return; }  /* 006fdae7 JNE 0x6fdb13 */
    c->eip = 0x6fdae7u; recomp_jump(c, 0x6fdae9u); return;
}
__attribute__((noinline)) void fn_006fdae9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006fdae9 MOV EDX,dword ptr [ESP + 0xc] */
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 006fdaed MOV byte ptr [EDX],CL */
    {   /* 006fdaef AND byte ptr [EDI + 0x100],0xfd */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfdu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fdaefu; recomp_jump(c, 0x6fdaf6u); return;
}
__attribute__((noinline)) void fn_006fdaf6(X86 *RECOMP_CTX c) {
    {   /* 006fdaf6 AND byte ptr [EDI + 0x100],0xfb */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfbu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fdaf6u; recomp_jump(c, 0x6fdafdu); return;
}
__attribute__((noinline)) void fn_006fdafd(X86 *RECOMP_CTX c) {
    {   /* 006fdafd TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdaffu; recomp_jump(c, 0x6fdb38u); return; }  /* 006fdaff JE 0x6fdb38 */
    c->eip = 0x6fdaffu; recomp_jump(c, 0x6fdb01u); return;
}
__attribute__((noinline)) void fn_006fdb01(X86 *RECOMP_CTX c) {
    {   /* 006fdb01 OR byte ptr [EDI + 0x100],0x18 */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x18u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdb08 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fdb09 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006fdb0a RET 0xc */
}
__attribute__((noinline)) void fn_006fdb0d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fdb0d MOV AL,0x1 */
    c->eip = 0x6fdb0fu; recomp_jump(c, 0x6fdaa4u); return;  /* 006fdb0f JMP 0x6fdaa4 */
}
__attribute__((noinline)) void fn_006fdb11(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fdb11 MOV CL,0x1 */
    c->eip = 0x6fdb11u; recomp_jump(c, 0x6fdb13u); return;
}
__attribute__((noinline)) void fn_006fdb13(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006fdb13 MOV EAX,dword ptr [ESP + 0xc] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 006fdb17 MOV byte ptr [EAX],0x1 */
    {   /* 006fdb1a OR byte ptr [EDI + 0x100],0x2 */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x2u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdb21 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0x100u))) & 0xffffu);  /* 006fdb23 MOV AX,word ptr [EDI + 0x100] */
    if (c->eflags_zf) { c->eip = 0x6fdb2au; recomp_jump(c, 0x6fdaf6u); return; }  /* 006fdb2a JE 0x6fdaf6 */
    c->eip = 0x6fdb2au; recomp_jump(c, 0x6fdb2cu); return;
}
__attribute__((noinline)) void fn_006fdb2c(X86 *RECOMP_CTX c) {
    {   /* 006fdb2c OR EAX,0x4 */
        uint32_t r_ = (c->r[0] | 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[7] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 006fdb2f MOV word ptr [EDI + 0x100],AX */
    c->eip = 0x6fdb36u; recomp_jump(c, 0x6fdafdu); return;  /* 006fdb36 JMP 0x6fdafd */
}
__attribute__((noinline)) void fn_006fdb38(X86 *RECOMP_CTX c) {
    {   /* 006fdb38 AND byte ptr [EDI + 0x100],0xf7 */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xf7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdb3f OR byte ptr [EDI + 0x100],0x10 */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x10u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdb46 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fdb47 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006fdb48 RET 0xc */
}
__attribute__((noinline)) void fn_006fdb50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006fdb50 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006fdb54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 006fdb55 MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 006fdb58 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdb5au; recomp_jump(c, 0x6fdb93u); return; }  /* 006fdb5a JE 0x6fdb93 */
    c->eip = 0x6fdb5au; recomp_jump(c, 0x6fdb5cu); return;
}
__attribute__((noinline)) void fn_006fdb5c(X86 *RECOMP_CTX c) {
    {   /* 006fdb5c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 006fdb5d MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 006fdb61 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 006fdb62 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 006fdb66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fdb66u; recomp_jump(c, 0x6fdb67u); return;
}
__attribute__((noinline)) void fn_006fdb67(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 006fdb67 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 006fdb6a MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[7] + 0x8u);  /* 006fdb6c LEA EAX,dword ptr [EDI + 0x8] */
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 006fdb6f MOV EDI,dword ptr [EDI + 0x4] */
    c->r[1] = c->r[6];  /* 006fdb72 MOV ECX,ESI */
    {   /* 006fdb74 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fdb77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdb74u; recomp_jump(c, 0x6fdb77u); return;
}
__attribute__((noinline)) void fn_006fdb77(X86 *RECOMP_CTX c) {
    {   /* 006fdb77 CMP EAX,0xa */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6fdb7au; recomp_jump(c, 0x6fdb8cu); return; }  /* 006fdb7a JGE 0x6fdb8c */
    c->eip = 0x6fdb7au; recomp_jump(c, 0x6fdb7cu); return;
}
__attribute__((noinline)) void fn_006fdb7c(X86 *RECOMP_CTX c) {
    {   /* 006fdb7c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fdb7d MOV ECX,ESI */
    {   /* 006fdb7f CALL 0x6f11c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdb84u);
        recomp_call(c, 0x6f11c0u);
    }
    c->eip = 0x6fdb7fu; recomp_jump(c, 0x6fdb84u); return;
}
__attribute__((noinline)) void fn_006fdb84(X86 *RECOMP_CTX c) {
    {   /* 006fdb84 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006fdb85 MOV ECX,EBP */
    {   /* 006fdb87 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdb8cu);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x6fdb87u; recomp_jump(c, 0x6fdb8cu); return;
}
__attribute__((noinline)) void fn_006fdb8c(X86 *RECOMP_CTX c) {
    {   /* 006fdb8c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdb8eu; recomp_jump(c, 0x6fdb67u); return; }  /* 006fdb8e JNE 0x6fdb67 */
    c->eip = 0x6fdb8eu; recomp_jump(c, 0x6fdb90u); return;
}
__attribute__((noinline)) void fn_006fdb90(X86 *RECOMP_CTX c) {
    {   /* 006fdb90 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fdb91 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fdb92 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6fdb92u; recomp_jump(c, 0x6fdb93u); return;
}
__attribute__((noinline)) void fn_006fdb93(X86 *RECOMP_CTX c) {
    {   /* 006fdb93 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006fdb94 RET 0xc */
}
__attribute__((noinline)) void fn_006fdba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006fdba0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006fdba4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdba5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006fdba6 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006fdbaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdbab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdbac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdbad PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006fdbae MOV EBX,ECX */
    {   /* 006fdbb0 CALL 0x6f2460 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdbb5u);
        recomp_call(c, 0x6f2460u);
    }
    c->eip = 0x6fdbb0u; recomp_jump(c, 0x6fdbb5u); return;
}
__attribute__((noinline)) void fn_006fdbb5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[3] + 0x100u))) & 0xffffu);  /* 006fdbb5 MOV CX,word ptr [EBX + 0x100] */
    wr16((c->r[5] + 0x100u), (uint16_t)((uint16_t)c->r[1]));  /* 006fdbbc MOV word ptr [EBP + 0x100],CX */
    c->r[6] = (c->r[3] + 0x118u);  /* 006fdbc3 LEA ESI,dword ptr [EBX + 0x118] */
    c->r[7] = (c->r[5] + 0x118u);  /* 006fdbc9 LEA EDI,dword ptr [EBP + 0x118] */
    c->r[1] = 0xdu;  /* 006fdbcf MOV ECX,0xd */
    rep_movsd(c);  /* 006fdbd4 MOVSD.REP */
    c->r[0] = rd32((c->r[3] + 0x18cu));  /* 006fdbd6 MOV EAX,dword ptr [EBX + 0x18c] */
    {   /* 006fdbdc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdbdeu; recomp_jump(c, 0x6fdbf4u); return; }  /* 006fdbde JE 0x6fdbf4 */
    c->eip = 0x6fdbdeu; recomp_jump(c, 0x6fdbe0u); return;
}
__attribute__((noinline)) void fn_006fdbe0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 006fdbe0 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 006fdbe4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x180u);  /* 006fdbe5 LEA EAX,dword ptr [EBX + 0x180] */
    {   /* 006fdbeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdbec PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006fdbed MOV ECX,EBX */
    {   /* 006fdbef CALL 0x6fdb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdbf4u);
        recomp_call(c, 0x6fdb50u);
    }
    c->eip = 0x6fdbefu; recomp_jump(c, 0x6fdbf4u); return;
}
__attribute__((noinline)) void fn_006fdbf4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x190u));  /* 006fdbf4 MOV EBX,dword ptr [EBX + 0x190] */
    {   /* 006fdbfa TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdbfcu; recomp_jump(c, 0x6fdc12u); return; }  /* 006fdbfc JE 0x6fdc12 */
    c->eip = 0x6fdbfcu; recomp_jump(c, 0x6fdbfeu); return;
}
__attribute__((noinline)) void fn_006fdbfe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006fdbfe MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 006fdc02 MOV EDX,dword ptr [EBX] */
    {   /* 006fdc04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006fdc05 MOV ECX,EBX */
    {   /* 006fdc07 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fdc0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdc07u; recomp_jump(c, 0x6fdc0au); return;
}
__attribute__((noinline)) void fn_006fdc0a(X86 *RECOMP_CTX c) {
    {   /* 006fdc0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006fdc0b MOV ECX,EBP */
    {   /* 006fdc0d CALL 0x432a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdc12u);
        recomp_call(c, 0x432a60u);
    }
    c->eip = 0x6fdc0du; recomp_jump(c, 0x6fdc12u); return;
}
__attribute__((noinline)) void fn_006fdc12(X86 *RECOMP_CTX c) {
    {   /* 006fdc12 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fdc13 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fdc14 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fdc15 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fdc16 RET 0x8 */
}
__attribute__((noinline)) void fn_006fdc20(X86 *RECOMP_CTX c) {
    {   /* 006fdc20 SUB ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    {   /* 006fdc23 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x34u));  /* 006fdc24 MOV EBX,dword ptr [ESP + 0x34] */
    {   /* 006fdc28 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdc29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fdc2a MOV ESI,ECX */
    {   /* 006fdc2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006fdc2d MOV dword ptr [ESP + 0x10],ESI */
    {   /* 006fdc31 CALL 0x6f1d30 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdc36u);
        recomp_call(c, 0x6f1d30u);
    }
    c->eip = 0x6fdc31u; recomp_jump(c, 0x6fdc36u); return;
}
__attribute__((noinline)) void fn_006fdc36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 006fdc36 MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 006fdc3c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 006fdc3e LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 006fdc42 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdc43 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x100u);  /* 006fdc45 LEA EBP,dword ptr [ESI + 0x100] */
    {   /* 006fdc4b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdc4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(0x2u));  /* 006fdc4d MOV dword ptr [ESP + 0x50],0x2 */
    {   /* 006fdc55 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fdc58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdc55u; recomp_jump(c, 0x6fdc58u); return;
}
__attribute__((noinline)) void fn_006fdc58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xd8u));  /* 006fdc58 MOV EAX,dword ptr [EBX + 0xd8] */
    {   /* 006fdc5e ADD ESP,0x14 */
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
    {   /* 006fdc61 CMP EAX,0x401000b */
        uint32_t a_ = c->r[0], b_ = 0x401000bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdc66u; recomp_jump(c, 0x6fdc81u); return; }  /* 006fdc66 JAE 0x6fdc81 */
    c->eip = 0x6fdc66u; recomp_jump(c, 0x6fdc68u); return;
}
__attribute__((noinline)) void fn_006fdc68(X86 *RECOMP_CTX c) {
    {   /* 006fdc68 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[5])) & 0xffffu);  /* 006fdc6a MOV AX,word ptr [EBP] */
    c->r[2] = c->r[0];  /* 006fdc6e MOV EDX,EAX */
    {   /* 006fdc70 AND EDX,0xfff8 */
        uint32_t r_ = (c->r[2] & 0xfff8u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x1u);  /* 006fdc76 SHL EDX,0x1 */
    {   /* 006fdc78 AND EAX,0x7 */
        uint32_t r_ = (c->r[0] & 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdc7b OR EDX,EAX */
        uint32_t r_ = (c->r[2] | c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[5], (uint16_t)((uint16_t)c->r[2]));  /* 006fdc7d MOV word ptr [EBP],DX */
    c->eip = 0x6fdc7du; recomp_jump(c, 0x6fdc81u); return;
}
__attribute__((noinline)) void fn_006fdc81(X86 *RECOMP_CTX c) {
    {   /* 006fdc81 CMP dword ptr [EBX + 0xd8],0x401000c */
        uint32_t ad_ = (c->r[3] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x401000cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdc8bu; recomp_jump(c, 0x6fdcadu); return; }  /* 006fdc8b JAE 0x6fdcad */
    c->eip = 0x6fdc8bu; recomp_jump(c, 0x6fdc8du); return;
}
__attribute__((noinline)) void fn_006fdc8d(X86 *RECOMP_CTX c) {
    {   /* 006fdc8d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[5])) & 0xffffu);  /* 006fdc8f MOV AX,word ptr [EBP] */
    {   /* 006fdc93 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | (((uint16_t)c->r[0]) & 0xffffu);  /* 006fdc95 MOV CX,AX */
    {   /* 006fdc98 AND EAX,0xf */
        uint32_t r_ = (c->r[0] & 0xfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdc9b AND ECX,0xfff7 */
        uint32_t r_ = (c->r[1] & 0xfff7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdca1 OR ECX,0x7 */
        uint32_t r_ = (c->r[1] | 0x7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006fdca4 SHL ECX,0x4 */
    {   /* 006fdca7 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[5], (uint16_t)((uint16_t)c->r[1]));  /* 006fdca9 MOV word ptr [EBP],CX */
    c->eip = 0x6fdca9u; recomp_jump(c, 0x6fdcadu); return;
}
__attribute__((noinline)) void fn_006fdcad(X86 *RECOMP_CTX c) {
    {   /* 006fdcad CMP dword ptr [EBX + 0xd8],0x5000001 */
        uint32_t ad_ = (c->r[3] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x5000001u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdcb7u; recomp_jump(c, 0x6fdcd4u); return; }  /* 006fdcb7 JAE 0x6fdcd4 */
    c->eip = 0x6fdcb7u; recomp_jump(c, 0x6fdcb9u); return;
}
__attribute__((noinline)) void fn_006fdcb9(X86 *RECOMP_CTX c) {
    {   /* 006fdcb9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[5])) & 0xffffu);  /* 006fdcbb MOV AX,word ptr [EBP] */
    c->r[2] = c->r[0];  /* 006fdcbf MOV EDX,EAX */
    {   /* 006fdcc1 AND EDX,0xff00 */
        uint32_t r_ = (c->r[2] & 0xff00u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x1u);  /* 006fdcc7 SHL EDX,0x1 */
    {   /* 006fdcc9 AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdcce OR EDX,EAX */
        uint32_t r_ = (c->r[2] | c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[5], (uint16_t)((uint16_t)c->r[2]));  /* 006fdcd0 MOV word ptr [EBP],DX */
    c->eip = 0x6fdcd0u; recomp_jump(c, 0x6fdcd4u); return;
}
__attribute__((noinline)) void fn_006fdcd4(X86 *RECOMP_CTX c) {
    {   /* 006fdcd4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdcd5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x13cu);  /* 006fdcd6 LEA ECX,dword ptr [ESI + 0x13c] */
    {   /* 006fdcdc CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdce1u);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x6fdcdcu; recomp_jump(c, 0x6fdce1u); return;
}
__attribute__((noinline)) void fn_006fdce1(X86 *RECOMP_CTX c) {
    {   /* 006fdce1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x118u);  /* 006fdce2 LEA ECX,dword ptr [ESI + 0x118] */
    {   /* 006fdce8 CALL 0x718810 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdcedu);
        recomp_call(c, 0x718810u);
    }
    c->eip = 0x6fdce8u; recomp_jump(c, 0x6fdcedu); return;
}
__attribute__((noinline)) void fn_006fdced(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 006fdced MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 006fdcf3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 006fdcf5 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 006fdcf9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x4u;  /* 006fdcfa MOV EDI,0x4 */
    {   /* 006fdcff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x148u);  /* 006fdd00 LEA EDX,dword ptr [ESI + 0x148] */
    {   /* 006fdd06 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdd07 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[7]));  /* 006fdd08 MOV dword ptr [ESP + 0x54],EDI */
    {   /* 006fdd0c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fdd0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdd0cu; recomp_jump(c, 0x6fdd0fu); return;
}
__attribute__((noinline)) void fn_006fdd0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xd8u));  /* 006fdd0f MOV EAX,dword ptr [EBX + 0xd8] */
    {   /* 006fdd15 ADD ESP,0x14 */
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
    {   /* 006fdd18 CMP EAX,0x5000013 */
        uint32_t a_ = c->r[0], b_ = 0x5000013u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdd1du; recomp_jump(c, 0x6fdec2u); return; }  /* 006fdd1d JAE 0x6fdec2 */
    c->eip = 0x6fdd1du; recomp_jump(c, 0x6fdd23u); return;
}
__attribute__((noinline)) void fn_006fdd23(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[5])) & 0xffffu);  /* 006fdd23 MOV AX,word ptr [EBP] */
    {   /* 006fdd27 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdd29 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 006fdd2b MOV DL,AL */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 006fdd2d MOV CL,AL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[2], 0x3u)) & 0xffu);  /* 006fdd2f SHR DL,0x3 */
    {   /* 006fdd32 XOR DL,AL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[1], 0x1u)) & 0xffu);  /* 006fdd34 SHR CL,0x1 */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((shr16_f(c, (uint16_t)c->r[0], 0x3u)) & 0xffffu);  /* 006fdd36 SHR AX,0x3 */
    {   /* 006fdd3a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 006fdd3b MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 006fdd43 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 006fdd4b MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 006fdd53 AND EDX,0x1 */
        uint32_t r_ = (c->r[2] & 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdd56 AND ECX,0x7 */
        uint32_t r_ = (c->r[1] & 0x7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 006fdd59 MOV dword ptr [ESP + 0x18],ECX */
    {   /* 006fdd5d XOR EDX,EAX */
        uint32_t r_ = (c->r[2] ^ c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006fdd5f LEA ECX,dword ptr [ESP + 0x24] */
    wr16(c->r[5], (uint16_t)((uint16_t)c->r[2]));  /* 006fdd63 MOV word ptr [EBP],DX */
    {   /* 006fdd67 CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdd6cu);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x6fdd67u; recomp_jump(c, 0x6fdd6cu); return;
}
__attribute__((noinline)) void fn_006fdd6c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006fdd6c MOV ECX,EBX */
    {   /* 006fdd6e CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdd73u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x6fdd6eu; recomp_jump(c, 0x6fdd73u); return;
}
__attribute__((noinline)) void fn_006fdd73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xd8u));  /* 006fdd73 MOV EAX,dword ptr [EBX + 0xd8] */
    c->r[1] = (c->r[4] + 0x18u);  /* 006fdd79 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 006fdd7d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdd7f CMP EAX,0x4010000 */
        uint32_t a_ = c->r[0], b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 006fdd84 MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 006fdd8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdd8bu; recomp_jump(c, 0x6fddabu); return; }  /* 006fdd8b JAE 0x6fddab */
    c->eip = 0x6fdd8bu; recomp_jump(c, 0x6fdd8du); return;
}
__attribute__((noinline)) void fn_006fdd8d(X86 *RECOMP_CTX c) {
    {   /* 006fdd8d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 006fdd8e LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 006fdd92 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdd93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 006fdd94 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 006fdd98 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fdd9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdd98u; recomp_jump(c, 0x6fdd9bu); return;
}
__attribute__((noinline)) void fn_006fdd9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006fdd9b MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 006fdd9f ADD ESP,0x14 */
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
    {   /* 006fdda2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x40u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 006fdda4 SETNE byte ptr [ESP + 0x40] */
    c->eip = 0x6fdda9u; recomp_jump(c, 0x6fddc1u); return;  /* 006fdda9 JMP 0x6fddc1 */
}
__attribute__((noinline)) void fn_006fddab(X86 *RECOMP_CTX c) {
    {   /* 006fddab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x4cu);  /* 006fddad LEA EDX,dword ptr [ESP + 0x4c] */
    {   /* 006fddb1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fddb2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 006fddb3 MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 006fddbb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fddbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fddbbu; recomp_jump(c, 0x6fddbeu); return;
}
__attribute__((noinline)) void fn_006fddbe(X86 *RECOMP_CTX c) {
    {   /* 006fddbe ADD ESP,0x14 */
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
    c->eip = 0x6fddbeu; recomp_jump(c, 0x6fddc1u); return;
}
__attribute__((noinline)) void fn_006fddc1(X86 *RECOMP_CTX c) {
    c->r[7] = 0xa3aaa4u;  /* 006fddc1 MOV EDI,0xa3aaa4 */
    c->r[6] = (c->r[3] + 0x384u);  /* 006fddc6 LEA ESI,dword ptr [EBX + 0x384] */
    c->r[1] = 0x12u;  /* 006fddcc MOV ECX,0x12 */
    {   /* 006fddd1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 006fddd3 CMPSB.REPE */
    if (!c->eflags_zf) { c->eip = 0x6fddd5u; recomp_jump(c, 0x6fddeau); return; }  /* 006fddd5 JNE 0x6fddea */
    c->eip = 0x6fddd5u; recomp_jump(c, 0x6fddd7u); return;
}
__attribute__((noinline)) void fn_006fddd7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[5])) & 0xffu);  /* 006fddd7 MOV CL,byte ptr [EBP] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[1], 0x3u)) & 0xffu);  /* 006fddda SHR CL,0x3 */
    {   /* 006fdddd TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdde0u; recomp_jump(c, 0x6fddeau); return; }  /* 006fdde0 JNE 0x6fddea */
    c->eip = 0x6fdde0u; recomp_jump(c, 0x6fdde2u); return;
}
__attribute__((noinline)) void fn_006fdde2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x4u));  /* 006fdde2 MOV dword ptr [ESP + 0x14],0x4 */
    c->eip = 0x6fdde2u; recomp_jump(c, 0x6fddeau); return;
}
__attribute__((noinline)) void fn_006fddea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 006fddea MOV AL,byte ptr [ESP + 0x40] */
    {   /* 006fddee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fddf0u; recomp_jump(c, 0x6fde0cu); return; }  /* 006fddf0 JNE 0x6fde0c */
    c->eip = 0x6fddf0u; recomp_jump(c, 0x6fddf2u); return;
}
__attribute__((noinline)) void fn_006fddf2(X86 *RECOMP_CTX c) {
    {   /* 006fddf2 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006fddf7 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006fddfb CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fde00u);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x6fddfbu; recomp_jump(c, 0x6fde00u); return;
}
__attribute__((noinline)) void fn_006fde00(X86 *RECOMP_CTX c) {
    {   /* 006fde00 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fde02u; recomp_jump(c, 0x6fde0cu); return; }  /* 006fde02 JNE 0x6fde0c */
    c->eip = 0x6fde02u; recomp_jump(c, 0x6fde04u); return;
}
__attribute__((noinline)) void fn_006fde04(X86 *RECOMP_CTX c) {
    {   /* 006fde04 CMP word ptr [ESP + 0x14],0x2 */
        uint32_t ad_ = (c->r[4] + 0x14u);
        uint32_t a_ = rd16(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fde0au; recomp_jump(c, 0x6fde55u); return; }  /* 006fde0a JE 0x6fde55 */
    c->eip = 0x6fde0au; recomp_jump(c, 0x6fde0cu); return;
}
__attribute__((noinline)) void fn_006fde0c(X86 *RECOMP_CTX c) {
    {   /* 006fde0c PUSH 0xa35c78 */
        uint32_t v_ = 0xa35c78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fde11 CALL 0x70d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fde16u);
        recomp_call(c, 0x70d9f0u);
    }
    c->eip = 0x6fde11u; recomp_jump(c, 0x6fde16u); return;
}
__attribute__((noinline)) void fn_006fde16(X86 *RECOMP_CTX c) {
    {   /* 006fde16 ADD ESP,0x4 */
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
    {   /* 006fde19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fde1bu; recomp_jump(c, 0x6fde55u); return; }  /* 006fde1b JE 0x6fde55 */
    c->eip = 0x6fde1bu; recomp_jump(c, 0x6fde1du); return;
}
__attribute__((noinline)) void fn_006fde1d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006fde1d MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = (c->r[7] + 0x190u);  /* 006fde21 LEA ESI,dword ptr [EDI + 0x190] */
    {   /* 006fde27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fde28 MOV ECX,ESI */
    {   /* 006fde2a CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fde2fu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x6fde2au; recomp_jump(c, 0x6fde2fu); return;
}
__attribute__((noinline)) void fn_006fde2f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x40u)));  /* 006fde2f MOVZX EAX,byte ptr [ESP + 0x40] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 006fde34 MOVZX EDX,word ptr [ESP + 0x14] */
    c->r[1] = rd32(c->r[6]);  /* 006fde39 MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006fde3b MOV dword ptr [ESP + 0x34],EAX */
    c->r[0] = (c->r[4] + 0x2cu);  /* 006fde3f LEA EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 006fde43 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006fde47 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 006fde4b MOV dword ptr [ESP + 0x38],EBX */
    c->r[2] = rd32(c->r[1]);  /* 006fde4f MOV EDX,dword ptr [ECX] */
    {   /* 006fde51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fde52 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fde55u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fde52u; recomp_jump(c, 0x6fde55u); return;
}
__attribute__((noinline)) void fn_006fde55(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006fde55 MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x6fde55u; recomp_jump(c, 0x6fde59u); return;
}
__attribute__((noinline)) void fn_006fde59(X86 *RECOMP_CTX c) {
    {   /* 006fde59 CMP dword ptr [EBX + 0xd8],0xa000102 */
        uint32_t ad_ = (c->r[3] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa000102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fde63 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (!c->eflags_cf) { c->eip = 0x6fde64u; recomp_jump(c, 0x6fde76u); return; }  /* 006fde64 JAE 0x6fde76 */
    c->eip = 0x6fde64u; recomp_jump(c, 0x6fde66u); return;
}
__attribute__((noinline)) void fn_006fde66(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16(c->r[5])) & 0xffffu);  /* 006fde66 MOV CX,word ptr [EBP] */
    wr16((c->r[3] + 0x258u), (uint16_t)((uint16_t)c->r[1]));  /* 006fde6a MOV word ptr [EBX + 0x258],CX */
    {   /* 006fde71 AND word ptr [EBP],0x3f */
        uint32_t ad_ = c->r[5];
        uint32_t r_ = (rd16(ad_) & 0x3fu) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fde71u; recomp_jump(c, 0x6fde76u); return;
}
__attribute__((noinline)) void fn_006fde76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xd8u));  /* 006fde76 MOV EAX,dword ptr [EBX + 0xd8] */
    {   /* 006fde7c CMP EAX,0xa000106 */
        uint32_t a_ = c->r[0], b_ = 0xa000106u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fde81u; recomp_jump(c, 0x6fde97u); return; }  /* 006fde81 JAE 0x6fde97 */
    c->eip = 0x6fde81u; recomp_jump(c, 0x6fde83u); return;
}
__attribute__((noinline)) void fn_006fde83(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x190u));  /* 006fde83 MOV ESI,dword ptr [ESI + 0x190] */
    {   /* 006fde89 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fde8bu; recomp_jump(c, 0x6fde97u); return; }  /* 006fde8b JE 0x6fde97 */
    c->eip = 0x6fde8bu; recomp_jump(c, 0x6fde8du); return;
}
__attribute__((noinline)) void fn_006fde8d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fde8d MOV EDX,dword ptr [ESI] */
    {   /* 006fde8f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fde91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fde92 MOV ECX,ESI */
    {   /* 006fde94 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fde97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fde94u; recomp_jump(c, 0x6fde97u); return;
}
__attribute__((noinline)) void fn_006fde97(X86 *RECOMP_CTX c) {
    {   /* 006fde97 CMP dword ptr [EBX + 0xd8],0x14000004 */
        uint32_t ad_ = (c->r[3] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x14000004u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdea1u; recomp_jump(c, 0x6fdea7u); return; }  /* 006fdea1 JAE 0x6fdea7 */
    c->eip = 0x6fdea1u; recomp_jump(c, 0x6fdea3u); return;
}
__attribute__((noinline)) void fn_006fdea3(X86 *RECOMP_CTX c) {
    {   /* 006fdea3 AND byte ptr [EBP],0xbf */
        uint32_t ad_ = c->r[5];
        uint32_t r_ = (rd8(ad_) & 0xbfu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fdea3u; recomp_jump(c, 0x6fdea7u); return;
}
__attribute__((noinline)) void fn_006fdea7(X86 *RECOMP_CTX c) {
    {   /* 006fdea7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[5])) & 0xffffu);  /* 006fdea9 MOV AX,word ptr [EBP] */
    {   /* 006fdead POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fdeae AND EAX,0xffef */
        uint32_t r_ = (c->r[0] & 0xffefu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fdeb3 OR EAX,0xe */
        uint32_t r_ = (c->r[0] | 0xeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[5], (uint16_t)((uint16_t)c->r[0]));  /* 006fdeb6 MOV word ptr [EBP],AX */
    {   /* 006fdeba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fdebb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fdebc ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fdebf RET 0x4 */
}
__attribute__((noinline)) void fn_006fdec2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006fdec2 MOV ECX,EBX */
    {   /* 006fdec4 CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdec9u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x6fdec4u; recomp_jump(c, 0x6fdec9u); return;
}
__attribute__((noinline)) void fn_006fdec9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006fdec9 MOV ECX,EBX */
    {   /* 006fdecb CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fded0u);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x6fdecbu; recomp_jump(c, 0x6fded0u); return;
}
__attribute__((noinline)) void fn_006fded0(X86 *RECOMP_CTX c) {
    c->eip = 0x6fded0u; recomp_jump(c, 0x6fde59u); return;  /* 006fded0 JMP 0x6fde59 */
}
__attribute__((noinline)) void fn_006fdee0(X86 *RECOMP_CTX c) {
    {   /* 006fdee0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdee2 PUSH 0x987820 */
        uint32_t v_ = 0x987820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fdee7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fdeed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fdeee MOV dword ptr FS:[0x0],ESP */
    {   /* 006fdef5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdef6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdef7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 006fdef8 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 006fdefc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdefd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdefe PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006fdeff MOV EBX,ECX */
    {   /* 006fdf01 CALL 0x6f2160 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf06u);
        recomp_call(c, 0x6f2160u);
    }
    c->eip = 0x6fdf01u; recomp_jump(c, 0x6fdf06u); return;
}
__attribute__((noinline)) void fn_006fdf06(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fdf06 MOV ECX,EBP */
    {   /* 006fdf08 CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf0du);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x6fdf08u; recomp_jump(c, 0x6fdf0du); return;
}
__attribute__((noinline)) void fn_006fdf0d(X86 *RECOMP_CTX c) {
    {   /* 006fdf0d CMP dword ptr [EBP + 0xd8],0x4010008 */
        uint32_t ad_ = (c->r[5] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010008u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fdf17u; recomp_jump(c, 0x6fdf9du); return; }  /* 006fdf17 JAE 0x6fdf9d */
    c->eip = 0x6fdf17u; recomp_jump(c, 0x6fdf1du); return;
}
__attribute__((noinline)) void fn_006fdf1d(X86 *RECOMP_CTX c) {
    {   /* 006fdf1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdf1fu; recomp_jump(c, 0x6fe03cu); return; }  /* 006fdf1f JE 0x6fe03c */
    c->eip = 0x6fdf1fu; recomp_jump(c, 0x6fdf25u); return;
}
__attribute__((noinline)) void fn_006fdf25(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + 0x180u);  /* 006fdf25 LEA EDI,dword ptr [EBX + 0x180] */
    c->r[3] = rd32(0x9eb078u);  /* 006fdf2b MOV EBX,dword ptr [0x9eb078] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006fdf31 MOV dword ptr [ESP + 0x24],EAX */
    c->eip = 0x6fdf31u; recomp_jump(c, 0x6fdf35u); return;
}
__attribute__((noinline)) void fn_006fdf35(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fdf35 MOV ECX,EBP */
    {   /* 006fdf37 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf3cu);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x6fdf37u; recomp_jump(c, 0x6fdf3cu); return;
}
__attribute__((noinline)) void fn_006fdf3c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006fdf3c MOV ESI,EAX */
    {   /* 006fdf3e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006fdf40 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x6fdf44u; recomp_jump(c, 0x6fdf4cu); return; }  /* 006fdf44 JE 0x6fdf4c */
    c->eip = 0x6fdf44u; recomp_jump(c, 0x6fdf46u); return;
}
__attribute__((noinline)) void fn_006fdf46(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fdf46 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fdf49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdf4a CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdf4au; recomp_jump(c, 0x6fdf4cu); return;
}
__attribute__((noinline)) void fn_006fdf4c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 006fdf4c LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006fdf50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fdf51 MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 006fdf53 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 006fdf5b CALL 0x6cd4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf60u);
        recomp_call(c, 0x6cd4c0u);
    }
    c->eip = 0x6fdf5bu; recomp_jump(c, 0x6fdf60u); return;
}
__attribute__((noinline)) void fn_006fdf60(X86 *RECOMP_CTX c) {
    {   /* 006fdf60 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006fdf62 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fdf6au; recomp_jump(c, 0x6fdf82u); return; }  /* 006fdf6a JE 0x6fdf82 */
    c->eip = 0x6fdf6au; recomp_jump(c, 0x6fdf6cu); return;
}
__attribute__((noinline)) void fn_006fdf6c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006fdf6c LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006fdf6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdf70 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdf70u; recomp_jump(c, 0x6fdf76u); return;
}
__attribute__((noinline)) void fn_006fdf76(X86 *RECOMP_CTX c) {
    {   /* 006fdf76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdf78u; recomp_jump(c, 0x6fdf82u); return; }  /* 006fdf78 JNE 0x6fdf82 */
    c->eip = 0x6fdf78u; recomp_jump(c, 0x6fdf7au); return;
}
__attribute__((noinline)) void fn_006fdf7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fdf7a MOV EAX,dword ptr [ESI] */
    {   /* 006fdf7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fdf7e MOV ECX,ESI */
    {   /* 006fdf80 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fdf82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdf80u; recomp_jump(c, 0x6fdf82u); return;
}
__attribute__((noinline)) void fn_006fdf82(X86 *RECOMP_CTX c) {
    {   /* 006fdf82 DEC dword ptr [ESP + 0x24] */
        uint32_t ad_ = (c->r[4] + 0x24u);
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
    if (!c->eflags_zf) { c->eip = 0x6fdf86u; recomp_jump(c, 0x6fdf35u); return; }  /* 006fdf86 JNE 0x6fdf35 */
    c->eip = 0x6fdf86u; recomp_jump(c, 0x6fdf88u); return;
}
__attribute__((noinline)) void fn_006fdf88(X86 *RECOMP_CTX c) {
    {   /* 006fdf88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fdf89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fdf8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fdf8b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006fdf8c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fdf90 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fdf97 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fdf9a RET 0x4 */
}
__attribute__((noinline)) void fn_006fdf9d(X86 *RECOMP_CTX c) {
    {   /* 006fdf9d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fdf9fu; recomp_jump(c, 0x6fe007u); return; }  /* 006fdf9f JE 0x6fe007 */
    c->eip = 0x6fdf9fu; recomp_jump(c, 0x6fdfa1u); return;
}
__attribute__((noinline)) void fn_006fdfa1(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + 0x180u);  /* 006fdfa1 LEA EDI,dword ptr [EBX + 0x180] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006fdfa7 MOV dword ptr [ESP + 0x24],EAX */
    c->eip = 0x6fdfabu; recomp_jump(c, 0x6fdfb0u); return;  /* 006fdfab JMP 0x6fdfb0 */
}
__attribute__((noinline)) void fn_006fdfb0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fdfb0 MOV ECX,EBP */
    {   /* 006fdfb2 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdfb7u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x6fdfb2u; recomp_jump(c, 0x6fdfb7u); return;
}
__attribute__((noinline)) void fn_006fdfb7(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006fdfb7 MOV ESI,EAX */
    {   /* 006fdfb9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006fdfbb MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x6fdfbfu; recomp_jump(c, 0x6fdfcbu); return; }  /* 006fdfbf JE 0x6fdfcb */
    c->eip = 0x6fdfbfu; recomp_jump(c, 0x6fdfc1u); return;
}
__attribute__((noinline)) void fn_006fdfc1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fdfc1 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fdfc4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdfc5 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fdfcbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdfc5u; recomp_jump(c, 0x6fdfcbu); return;
}
__attribute__((noinline)) void fn_006fdfcb(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 006fdfcb LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 006fdfcf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fdfd0 MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 006fdfd2 MOV dword ptr [ESP + 0x20],0x1 */
    {   /* 006fdfda CALL 0x86a3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fdfdfu);
        recomp_call(c, 0x86a3a0u);
    }
    c->eip = 0x6fdfdau; recomp_jump(c, 0x6fdfdfu); return;
}
__attribute__((noinline)) void fn_006fdfdf(X86 *RECOMP_CTX c) {
    {   /* 006fdfdf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006fdfe1 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fdfe9u; recomp_jump(c, 0x6fe001u); return; }  /* 006fdfe9 JE 0x6fe001 */
    c->eip = 0x6fdfe9u; recomp_jump(c, 0x6fdfebu); return;
}
__attribute__((noinline)) void fn_006fdfeb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fdfeb LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fdfee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fdfef CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fdff5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdfefu; recomp_jump(c, 0x6fdff5u); return;
}
__attribute__((noinline)) void fn_006fdff5(X86 *RECOMP_CTX c) {
    {   /* 006fdff5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fdff7u; recomp_jump(c, 0x6fe001u); return; }  /* 006fdff7 JNE 0x6fe001 */
    c->eip = 0x6fdff7u; recomp_jump(c, 0x6fdff9u); return;
}
__attribute__((noinline)) void fn_006fdff9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fdff9 MOV EDX,dword ptr [ESI] */
    {   /* 006fdffb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fdffd MOV ECX,ESI */
    {   /* 006fdfff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe001u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fdfffu; recomp_jump(c, 0x6fe001u); return;
}
__attribute__((noinline)) void fn_006fe001(X86 *RECOMP_CTX c) {
    {   /* 006fe001 DEC dword ptr [ESP + 0x24] */
        uint32_t ad_ = (c->r[4] + 0x24u);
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
    if (!c->eflags_zf) { c->eip = 0x6fe005u; recomp_jump(c, 0x6fdfb0u); return; }  /* 006fe005 JNE 0x6fdfb0 */
    c->eip = 0x6fe005u; recomp_jump(c, 0x6fe007u); return;
}
__attribute__((noinline)) void fn_006fe007(X86 *RECOMP_CTX c) {
    {   /* 006fe007 CMP dword ptr [EBP + 0xd8],0x5000013 */
        uint32_t ad_ = (c->r[5] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x5000013u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fe011u; recomp_jump(c, 0x6fe03cu); return; }  /* 006fe011 JB 0x6fe03c */
    c->eip = 0x6fe011u; recomp_jump(c, 0x6fe013u); return;
}
__attribute__((noinline)) void fn_006fe013(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fe013 MOV ECX,EBP */
    c->r[6] = (c->r[3] + 0x190u);  /* 006fe015 LEA ESI,dword ptr [EBX + 0x190] */
    {   /* 006fe01b CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe020u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x6fe01bu; recomp_jump(c, 0x6fe020u); return;
}
__attribute__((noinline)) void fn_006fe020(X86 *RECOMP_CTX c) {
    {   /* 006fe020 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe021 MOV ECX,ESI */
    {   /* 006fe023 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe028u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x6fe023u; recomp_jump(c, 0x6fe028u); return;
}
__attribute__((noinline)) void fn_006fe028(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 006fe028 MOV ECX,dword ptr [ESI] */
    {   /* 006fe02a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe02cu; recomp_jump(c, 0x6fe03cu); return; }  /* 006fe02c JE 0x6fe03c */
    c->eip = 0x6fe02cu; recomp_jump(c, 0x6fe02eu); return;
}
__attribute__((noinline)) void fn_006fe02e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xd8u));  /* 006fe02e MOV EDX,dword ptr [EBP + 0xd8] */
    c->r[0] = rd32(c->r[1]);  /* 006fe034 MOV EAX,dword ptr [ECX] */
    {   /* 006fe036 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe038 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe039 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe03cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe039u; recomp_jump(c, 0x6fe03cu); return;
}
__attribute__((noinline)) void fn_006fe03c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006fe03c MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006fe040 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe041 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe042 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fe043 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fe044 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fe04b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fe04e RET 0x4 */
}
__attribute__((noinline)) void fn_006fe060(X86 *RECOMP_CTX c) {
    {   /* 006fe060 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe061 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe062 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe063 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 006fe064 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 006fe068 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fe069 MOV ESI,ECX */
    {   /* 006fe06b CALL 0x6f2580 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe070u);
        recomp_call(c, 0x6f2580u);
    }
    c->eip = 0x6fe06bu; recomp_jump(c, 0x6fe070u); return;
}
__attribute__((noinline)) void fn_006fe070(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fe070 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006fe076 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006fe078 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006fe07c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe07d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x100u);  /* 006fe07f LEA EDX,dword ptr [ESI + 0x100] */
    {   /* 006fe085 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe086 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 006fe087 MOV dword ptr [ESP + 0x20],0x2 */
    {   /* 006fe08f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe092u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe08fu; recomp_jump(c, 0x6fe092u); return;
}
__attribute__((noinline)) void fn_006fe092(X86 *RECOMP_CTX c) {
    {   /* 006fe092 ADD ESP,0x14 */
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
    {   /* 006fe095 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x13cu);  /* 006fe096 LEA ECX,dword ptr [ESI + 0x13c] */
    {   /* 006fe09c CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe0a1u);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x6fe09cu; recomp_jump(c, 0x6fe0a1u); return;
}
__attribute__((noinline)) void fn_006fe0a1(X86 *RECOMP_CTX c) {
    {   /* 006fe0a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x118u);  /* 006fe0a2 LEA ECX,dword ptr [ESI + 0x118] */
    {   /* 006fe0a8 CALL 0x718870 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe0adu);
        recomp_call(c, 0x718870u);
    }
    c->eip = 0x6fe0a8u; recomp_jump(c, 0x6fe0adu); return;
}
__attribute__((noinline)) void fn_006fe0ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fe0ad MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006fe0b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006fe0b5 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006fe0b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4u;  /* 006fe0ba MOV EBX,0x4 */
    {   /* 006fe0bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x148u);  /* 006fe0c0 LEA EDX,dword ptr [ESI + 0x148] */
    {   /* 006fe0c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe0c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 006fe0c8 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 006fe0cc CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe0cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe0ccu; recomp_jump(c, 0x6fe0cfu); return;
}
__attribute__((noinline)) void fn_006fe0cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 006fe0cf MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 006fe0d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006fe0d7 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006fe0db PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe0dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 006fe0dd LEA EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006fe0e1 MOV dword ptr [ESP + 0x34],EAX */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fe0e5 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006fe0eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe0ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 006fe0ed MOV dword ptr [ESP + 0x34],EBX */
    {   /* 006fe0f1 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe0f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe0f1u; recomp_jump(c, 0x6fe0f4u); return;
}
__attribute__((noinline)) void fn_006fe0f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 006fe0f4 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 006fe0f8 ADD ESP,0x28 */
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
    {   /* 006fe0fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x6fe0fdu; recomp_jump(c, 0x6fe14fu); return; }  /* 006fe0fd JLE 0x6fe14f */
    c->eip = 0x6fe0fdu; recomp_jump(c, 0x6fe0ffu); return;
}
__attribute__((noinline)) void fn_006fe0ff(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 006fe0ff SHL EAX,0x2 */
    {   /* 006fe102 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe103 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe104 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe109u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fe104u; recomp_jump(c, 0x6fe109u); return;
}
__attribute__((noinline)) void fn_006fe109(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006fe109 MOV EBP,EAX */
    c->r[0] = rd32((c->r[6] + 0x184u));  /* 006fe10b MOV EAX,dword ptr [ESI + 0x184] */
    {   /* 006fe111 ADD ESP,0x4 */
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
    {   /* 006fe114 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe116u; recomp_jump(c, 0x6fe12fu); return; }  /* 006fe116 JE 0x6fe12f */
    c->eip = 0x6fe116u; recomp_jump(c, 0x6fe118u); return;
}
__attribute__((noinline)) void fn_006fe118(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fe118 MOV ECX,EBP */
    c->r[3] = c->r[3];  /* 006fe11a LEA EBX,dword ptr [EBX] */
    c->eip = 0x6fe11au; recomp_jump(c, 0x6fe120u); return;
}
__attribute__((noinline)) void fn_006fe120(X86 *RECOMP_CTX c) {
L_006fe120: ;
    c->r[2] = (c->r[0] + 0x8u);  /* 006fe120 LEA EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 006fe123 MOV EAX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[2]);  /* 006fe125 MOV EDX,dword ptr [EDX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006fe127 MOV dword ptr [ECX],EDX */
    {   /* 006fe129 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006fe12b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x006fe120u); }  /* 006fe12d JNE 0x6fe120 */
    c->eip = 0x6fe12du; recomp_jump(c, 0x6fe12fu); return;
}
__attribute__((noinline)) void fn_006fe12f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 006fe12f MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 006fe133 DEC EBX */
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
    if (c->eflags_sf) { c->eip = 0x6fe134u; recomp_jump(c, 0x6fe145u); return; }  /* 006fe134 JS 0x6fe145 */
    c->eip = 0x6fe134u; recomp_jump(c, 0x6fe136u); return;
}
__attribute__((noinline)) void fn_006fe136(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + c->r[3] * 4u));  /* 006fe136 MOV ECX,dword ptr [EBP + EBX*0x4] */
    c->r[0] = rd32(c->r[7]);  /* 006fe13a MOV EAX,dword ptr [EDI] */
    {   /* 006fe13c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fe13d MOV ECX,EDI */
    {   /* 006fe13f CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe142u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe13fu; recomp_jump(c, 0x6fe142u); return;
}
__attribute__((noinline)) void fn_006fe142(X86 *RECOMP_CTX c) {
    {   /* 006fe142 DEC EBX */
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
    if (!c->eflags_sf) { c->eip = 0x6fe143u; recomp_jump(c, 0x6fe136u); return; }  /* 006fe143 JNS 0x6fe136 */
    c->eip = 0x6fe143u; recomp_jump(c, 0x6fe145u); return;
}
__attribute__((noinline)) void fn_006fe145(X86 *RECOMP_CTX c) {
    {   /* 006fe145 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe146 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe14bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6fe146u; recomp_jump(c, 0x6fe14bu); return;
}
__attribute__((noinline)) void fn_006fe14b(X86 *RECOMP_CTX c) {
    {   /* 006fe14b ADD ESP,0x4 */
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
    {   /* 006fe14e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6fe14eu; recomp_jump(c, 0x6fe14fu); return;
}
__attribute__((noinline)) void fn_006fe14f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x190u));  /* 006fe14f MOV EAX,dword ptr [ESI + 0x190] */
    c->r[2] = rd32(c->r[7]);  /* 006fe155 MOV EDX,dword ptr [EDI] */
    {   /* 006fe157 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fe158 MOV ECX,EDI */
    {   /* 006fe15a CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe15du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe15au; recomp_jump(c, 0x6fe15du); return;
}
__attribute__((noinline)) void fn_006fe15d(X86 *RECOMP_CTX c) {
    {   /* 006fe15d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe15e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe15f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fe160 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fe161 RET 0x4 */
}
__attribute__((noinline)) void fn_006fe170(X86 *RECOMP_CTX c) {
    {   /* 006fe170 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe172 PUSH 0x987854 */
        uint32_t v_ = 0x987854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fe177 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fe17d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fe17e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fe185 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe186 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe187 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fe188 MOV ESI,ECX */
    {   /* 006fe18a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006fe18b MOV dword ptr [ESP + 0xc],ESI */
    {   /* 006fe18f CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe194u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x6fe18fu; recomp_jump(c, 0x6fe194u); return;
}
__attribute__((noinline)) void fn_006fe194(X86 *RECOMP_CTX c) {
    {   /* 006fe194 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa3aa20u));  /* 006fe196 MOV dword ptr [ESI],0xa3aa20 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 006fe19c MOV dword ptr [ESP + 0x18],EDI */
    wr32((c->r[6] + 0x18cu), (uint32_t)(c->r[7]));  /* 006fe1a0 MOV dword ptr [ESI + 0x18c],EDI */
    wr32((c->r[6] + 0x184u), (uint32_t)(c->r[7]));  /* 006fe1a6 MOV dword ptr [ESI + 0x184],EDI */
    wr32((c->r[6] + 0x188u), (uint32_t)(c->r[7]));  /* 006fe1ac MOV dword ptr [ESI + 0x188],EDI */
    wr32((c->r[6] + 0x180u), (uint32_t)(0xa3aa10u));  /* 006fe1b2 MOV dword ptr [ESI + 0x180],0xa3aa10 */
    wr32((c->r[6] + 0x190u), (uint32_t)(c->r[7]));  /* 006fe1bc MOV dword ptr [ESI + 0x190],EDI */
    c->r[1] = (c->r[6] + 0x118u);  /* 006fe1c2 LEA ECX,dword ptr [ESI + 0x118] */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x2u));  /* 006fe1c8 MOV byte ptr [ESP + 0x18],0x2 */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[7]));  /* 006fe1cd MOV dword ptr [ESI + 0x104],EDI */
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[7]));  /* 006fe1d3 MOV word ptr [ESI + 0x100],DI */
    {   /* 006fe1da CALL 0x730590 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe1dfu);
        recomp_call(c, 0x730590u);
    }
    c->eip = 0x6fe1dau; recomp_jump(c, 0x6fe1dfu); return;
}
__attribute__((noinline)) void fn_006fe1df(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x14cu);  /* 006fe1df LEA ECX,dword ptr [ESI + 0x14c] */
    {   /* 006fe1e5 CALL 0x730590 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe1eau);
        recomp_call(c, 0x730590u);
    }
    c->eip = 0x6fe1e5u; recomp_jump(c, 0x6fe1eau); return;
}
__attribute__((noinline)) void fn_006fe1ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d0u);  /* 006fe1ea MOV EDX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x108u);  /* 006fe1f0 LEA EAX,dword ptr [ESI + 0x108] */
    c->r[1] = c->r[0];  /* 006fe1f6 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006fe1f8 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 006fe1fa MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006fe200 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 006fe203 MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 006fe209 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 006fe20c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006fe20e MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x100u))) & 0xffffu);  /* 006fe211 MOV AX,word ptr [ESI + 0x100] */
    {   /* 006fe218 AND EAX,0xffef */
        uint32_t r_ = (c->r[0] & 0xffefu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe21d OR EAX,0xe */
        uint32_t r_ = (c->r[0] | 0xeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 006fe220 MOV word ptr [ESI + 0x100],AX */
    c->r[3] = rd32((c->r[6] + 0x190u));  /* 006fe227 MOV EBX,dword ptr [ESI + 0x190] */
    {   /* 006fe22d CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6fe22fu; recomp_jump(c, 0x6fe251u); return; }  /* 006fe22f JE 0x6fe251 */
    c->eip = 0x6fe22fu; recomp_jump(c, 0x6fe231u); return;
}
__attribute__((noinline)) void fn_006fe231(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 006fe231 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 006fe234 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe235 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe23bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe235u; recomp_jump(c, 0x6fe23bu); return;
}
__attribute__((noinline)) void fn_006fe23b(X86 *RECOMP_CTX c) {
    {   /* 006fe23b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe23du; recomp_jump(c, 0x6fe24bu); return; }  /* 006fe23d JNE 0x6fe24b */
    c->eip = 0x6fe23du; recomp_jump(c, 0x6fe23fu); return;
}
__attribute__((noinline)) void fn_006fe23f(X86 *RECOMP_CTX c) {
    {   /* 006fe23f CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6fe241u; recomp_jump(c, 0x6fe24bu); return; }  /* 006fe241 JE 0x6fe24b */
    c->eip = 0x6fe241u; recomp_jump(c, 0x6fe243u); return;
}
__attribute__((noinline)) void fn_006fe243(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 006fe243 MOV EDX,dword ptr [EBX] */
    {   /* 006fe245 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006fe247 MOV ECX,EBX */
    {   /* 006fe249 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe24bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe249u; recomp_jump(c, 0x6fe24bu); return;
}
__attribute__((noinline)) void fn_006fe24b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x190u), (uint32_t)(c->r[7]));  /* 006fe24b MOV dword ptr [ESI + 0x190],EDI */
    c->eip = 0x6fe24bu; recomp_jump(c, 0x6fe251u); return;
}
__attribute__((noinline)) void fn_006fe251(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006fe251 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006fe255 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 006fe256 MOV EAX,ESI */
    {   /* 006fe258 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe259 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fe25a MOV dword ptr FS:[0x0],ECX */
    {   /* 006fe261 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fe264 RET */
}
__attribute__((noinline)) void fn_006fe270(X86 *RECOMP_CTX c) {
    {   /* 006fe270 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe272 PUSH 0x987868 */
        uint32_t v_ = 0x987868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fe277 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fe27d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fe27e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fe285 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[4], (uint32_t)(0x0u));  /* 006fe286 MOV dword ptr [ESP],0x0 */
    {   /* 006fe28d CMP dword ptr [ESP + 0x18],0xa */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe292 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 006fe293 MOV EBP,ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6fe295u; recomp_jump(c, 0x6fe2b3u); return; }  /* 006fe295 JL 0x6fe2b3 */
    c->eip = 0x6fe295u; recomp_jump(c, 0x6fe297u); return;
}
__attribute__((noinline)) void fn_006fe297(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006fe297 MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 006fe29b MOV dword ptr [EAX],0x0 */
    {   /* 006fe2a1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006fe2a2 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fe2a6 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fe2ad ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fe2b0 RET 0x8 */
}
__attribute__((noinline)) void fn_006fe2b3(X86 *RECOMP_CTX c) {
    {   /* 006fe2b3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe2b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x184u));  /* 006fe2b5 MOV EDI,dword ptr [EBP + 0x184] */
    {   /* 006fe2bb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe2bdu; recomp_jump(c, 0x6fe319u); return; }  /* 006fe2bd JE 0x6fe319 */
    c->eip = 0x6fe2bdu; recomp_jump(c, 0x6fe2bfu); return;
}
__attribute__((noinline)) void fn_006fe2bf(X86 *RECOMP_CTX c) {
    ;  /* 006fe2bf NOP */
    c->eip = 0x6fe2bfu; recomp_jump(c, 0x6fe2c0u); return;
}
__attribute__((noinline)) void fn_006fe2c0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 006fe2c0 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 006fe2c3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[7] + 0x8u);  /* 006fe2c5 LEA EAX,dword ptr [EDI + 0x8] */
    c->r[7] = rd32(c->r[7]);  /* 006fe2c8 MOV EDI,dword ptr [EDI] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006fe2ca MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x6fe2ceu; recomp_jump(c, 0x6fe2dau); return; }  /* 006fe2ce JE 0x6fe2da */
    c->eip = 0x6fe2ceu; recomp_jump(c, 0x6fe2d0u); return;
}
__attribute__((noinline)) void fn_006fe2d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fe2d0 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fe2d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe2d4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe2dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe2d4u; recomp_jump(c, 0x6fe2dau); return;
}
__attribute__((noinline)) void fn_006fe2da(X86 *RECOMP_CTX c) {
    {   /* 006fe2da TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006fe2dc MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fe2e4u; recomp_jump(c, 0x6fe2f3u); return; }  /* 006fe2e4 JE 0x6fe2f3 */
    c->eip = 0x6fe2e4u; recomp_jump(c, 0x6fe2e6u); return;
}
__attribute__((noinline)) void fn_006fe2e6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fe2e6 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006fe2e8 MOV ECX,ESI */
    {   /* 006fe2ea CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe2edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe2eau; recomp_jump(c, 0x6fe2edu); return;
}
__attribute__((noinline)) void fn_006fe2ed(X86 *RECOMP_CTX c) {
    {   /* 006fe2ed CMP EAX,dword ptr [ESP + 0x24] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe2f1u; recomp_jump(c, 0x6fe337u); return; }  /* 006fe2f1 JE 0x6fe337 */
    c->eip = 0x6fe2f1u; recomp_jump(c, 0x6fe2f3u); return;
}
__attribute__((noinline)) void fn_006fe2f3(X86 *RECOMP_CTX c) {
    {   /* 006fe2f3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006fe2f5 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fe2fdu; recomp_jump(c, 0x6fe315u); return; }  /* 006fe2fd JE 0x6fe315 */
    c->eip = 0x6fe2fdu; recomp_jump(c, 0x6fe2ffu); return;
}
__attribute__((noinline)) void fn_006fe2ff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006fe2ff LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006fe302 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe303 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe309u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe303u; recomp_jump(c, 0x6fe309u); return;
}
__attribute__((noinline)) void fn_006fe309(X86 *RECOMP_CTX c) {
    {   /* 006fe309 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe30bu; recomp_jump(c, 0x6fe315u); return; }  /* 006fe30b JNE 0x6fe315 */
    c->eip = 0x6fe30bu; recomp_jump(c, 0x6fe30du); return;
}
__attribute__((noinline)) void fn_006fe30d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fe30d MOV EDX,dword ptr [ESI] */
    {   /* 006fe30f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe311 MOV ECX,ESI */
    {   /* 006fe313 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe315u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe313u; recomp_jump(c, 0x6fe315u); return;
}
__attribute__((noinline)) void fn_006fe315(X86 *RECOMP_CTX c) {
    {   /* 006fe315 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe317u; recomp_jump(c, 0x6fe2c0u); return; }  /* 006fe317 JNE 0x6fe2c0 */
    c->eip = 0x6fe317u; recomp_jump(c, 0x6fe319u); return;
}
__attribute__((noinline)) void fn_006fe319(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006fe319 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 006fe31d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe31e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x0u));  /* 006fe31f MOV dword ptr [EAX],0x0 */
    {   /* 006fe325 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006fe326 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fe32a MOV dword ptr FS:[0x0],ECX */
    {   /* 006fe331 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fe334 RET 0x8 */
}
__attribute__((noinline)) void fn_006fe337(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 006fe337 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 006fe33b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 006fe33c LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 006fe340 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x180u);  /* 006fe341 LEA ECX,dword ptr [EBP + 0x180] */
    {   /* 006fe347 CALL 0x499410 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe34cu);
        recomp_call(c, 0x499410u);
    }
    c->eip = 0x6fe347u; recomp_jump(c, 0x6fe34cu); return;
}
__attribute__((noinline)) void fn_006fe34c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 006fe34c MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 006fe350 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe352u; recomp_jump(c, 0x6fe36eu); return; }  /* 006fe352 JE 0x6fe36e */
    c->eip = 0x6fe352u; recomp_jump(c, 0x6fe354u); return;
}
__attribute__((noinline)) void fn_006fe354(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006fe354 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006fe357 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe358 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe35eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe358u; recomp_jump(c, 0x6fe35eu); return;
}
__attribute__((noinline)) void fn_006fe35e(X86 *RECOMP_CTX c) {
    {   /* 006fe35e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe360u; recomp_jump(c, 0x6fe36eu); return; }  /* 006fe360 JNE 0x6fe36e */
    c->eip = 0x6fe360u; recomp_jump(c, 0x6fe362u); return;
}
__attribute__((noinline)) void fn_006fe362(X86 *RECOMP_CTX c) {
    {   /* 006fe362 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe364u; recomp_jump(c, 0x6fe36eu); return; }  /* 006fe364 JE 0x6fe36e */
    c->eip = 0x6fe364u; recomp_jump(c, 0x6fe366u); return;
}
__attribute__((noinline)) void fn_006fe366(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fe366 MOV EAX,dword ptr [ESI] */
    {   /* 006fe368 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe36a MOV ECX,ESI */
    {   /* 006fe36c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe36eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe36cu; recomp_jump(c, 0x6fe36eu); return;
}
__attribute__((noinline)) void fn_006fe36e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006fe36e MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 006fe372 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 006fe374 MOV EDI,dword ptr [ESP + 0x20] */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 006fe378 MOV dword ptr [EDI],ESI */
    if (c->eflags_zf) { c->eip = 0x6fe37au; recomp_jump(c, 0x6fe386u); return; }  /* 006fe37a JE 0x6fe386 */
    c->eip = 0x6fe37au; recomp_jump(c, 0x6fe37cu); return;
}
__attribute__((noinline)) void fn_006fe37c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006fe37c LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006fe37f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe380 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe386u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe380u; recomp_jump(c, 0x6fe386u); return;
}
__attribute__((noinline)) void fn_006fe386(X86 *RECOMP_CTX c) {
    {   /* 006fe386 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006fe388 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6fe390u; recomp_jump(c, 0x6fe3a8u); return; }  /* 006fe390 JE 0x6fe3a8 */
    c->eip = 0x6fe390u; recomp_jump(c, 0x6fe392u); return;
}
__attribute__((noinline)) void fn_006fe392(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006fe392 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006fe395 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe396 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe39cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe396u; recomp_jump(c, 0x6fe39cu); return;
}
__attribute__((noinline)) void fn_006fe39c(X86 *RECOMP_CTX c) {
    {   /* 006fe39c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe39eu; recomp_jump(c, 0x6fe3a8u); return; }  /* 006fe39e JNE 0x6fe3a8 */
    c->eip = 0x6fe39eu; recomp_jump(c, 0x6fe3a0u); return;
}
__attribute__((noinline)) void fn_006fe3a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fe3a0 MOV EAX,dword ptr [ESI] */
    {   /* 006fe3a2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe3a4 MOV ECX,ESI */
    {   /* 006fe3a6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6fe3a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe3a6u; recomp_jump(c, 0x6fe3a8u); return;
}
__attribute__((noinline)) void fn_006fe3a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006fe3a8 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[7];  /* 006fe3ac MOV EAX,EDI */
    {   /* 006fe3ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe3af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe3b0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fe3b1 MOV dword ptr FS:[0x0],ECX */
    {   /* 006fe3b8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fe3bb RET 0x8 */
}
__attribute__((noinline)) void fn_006fe3c0(X86 *RECOMP_CTX c) {
    {   /* 006fe3c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe3c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe3c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006fe3c3 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 006fe3c7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fe3c8 MOV EDI,ECX */
    {   /* 006fe3ca PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 006fe3cb MOV dword ptr [ESP + 0x10],EDI */
    {   /* 006fe3cf CALL 0x6f2650 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe3d4u);
        recomp_call(c, 0x6f2650u);
    }
    c->eip = 0x6fe3cfu; recomp_jump(c, 0x6fe3d4u); return;
}
__attribute__((noinline)) void fn_006fe3d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48380u);  /* 006fe3d4 MOV EAX,dword ptr [0xb48380] */
    {   /* 006fe3d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe3da CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe3dfu);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x6fe3dau; recomp_jump(c, 0x6fe3dfu); return;
}
__attribute__((noinline)) void fn_006fe3df(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe3df MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe3e3 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fe3e7 ADD ESP,0x4 */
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
    {   /* 006fe3ea CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe3ec MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe3f0u; recomp_jump(c, 0x6fe400u); return; }  /* 006fe3f0 JB 0x6fe400 */
    c->eip = 0x6fe3f0u; recomp_jump(c, 0x6fe3f2u); return;
}
__attribute__((noinline)) void fn_006fe3f2(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe3f2 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fe3f6 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 006fe3f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe3f9 MOV ECX,ESI */
    {   /* 006fe3fb CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe400u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe3fbu; recomp_jump(c, 0x6fe400u); return;
}
__attribute__((noinline)) void fn_006fe400(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 006fe400 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fe404 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe405 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe406 MOV ECX,ESI */
    {   /* 006fe408 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe40du);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe408u; recomp_jump(c, 0x6fe40du); return;
}
__attribute__((noinline)) void fn_006fe40d(X86 *RECOMP_CTX c) {
    {   /* 006fe40d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x100u))) & 0xffu);  /* 006fe40f MOV CL,byte ptr [EDI + 0x100] */
    {   /* 006fe415 AND ECX,0xffffff01 */
        uint32_t r_ = (c->r[1] & 0xffffff01u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe41b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe41c PUSH 0xa3ab90 */
        uint32_t v_ = 0xa3ab90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe421 CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe426u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fe421u; recomp_jump(c, 0x6fe426u); return;
}
__attribute__((noinline)) void fn_006fe426(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe426 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe42a MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fe42e ADD ESP,0x8 */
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
    {   /* 006fe431 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe433 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe437u; recomp_jump(c, 0x6fe447u); return; }  /* 006fe437 JB 0x6fe447 */
    c->eip = 0x6fe437u; recomp_jump(c, 0x6fe439u); return;
}
__attribute__((noinline)) void fn_006fe439(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe439 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fe43d ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 006fe43f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe440 MOV ECX,ESI */
    {   /* 006fe442 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe447u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe442u; recomp_jump(c, 0x6fe447u); return;
}
__attribute__((noinline)) void fn_006fe447(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006fe447 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fe44b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe44c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe44d MOV ECX,ESI */
    {   /* 006fe44f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe454u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe44fu; recomp_jump(c, 0x6fe454u); return;
}
__attribute__((noinline)) void fn_006fe454(X86 *RECOMP_CTX c) {
    {   /* 006fe454 PUSH 0xa3ab7c */
        uint32_t v_ = 0xa3ab7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x13cu);  /* 006fe459 LEA ECX,dword ptr [EDI + 0x13c] */
    {   /* 006fe45f CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe464u);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x6fe45fu; recomp_jump(c, 0x6fe464u); return;
}
__attribute__((noinline)) void fn_006fe464(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe464 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe468 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fe46c CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe46e MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe472u; recomp_jump(c, 0x6fe482u); return; }  /* 006fe472 JB 0x6fe482 */
    c->eip = 0x6fe472u; recomp_jump(c, 0x6fe474u); return;
}
__attribute__((noinline)) void fn_006fe474(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe474 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fe478 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 006fe47a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe47b MOV ECX,ESI */
    {   /* 006fe47d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe482u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe47du; recomp_jump(c, 0x6fe482u); return;
}
__attribute__((noinline)) void fn_006fe482(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006fe482 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fe486 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe487 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe488 MOV ECX,ESI */
    {   /* 006fe48a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe48fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe48au; recomp_jump(c, 0x6fe48fu); return;
}
__attribute__((noinline)) void fn_006fe48f(X86 *RECOMP_CTX c) {
    {   /* 006fe48f PUSH 0xa3ab6c */
        uint32_t v_ = 0xa3ab6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x118u);  /* 006fe494 LEA ECX,dword ptr [EDI + 0x118] */
    {   /* 006fe49a CALL 0x7186d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe49fu);
        recomp_call(c, 0x7186d0u);
    }
    c->eip = 0x6fe49au; recomp_jump(c, 0x6fe49fu); return;
}
__attribute__((noinline)) void fn_006fe49f(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe49f MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe4a3 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fe4a7 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe4a9 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe4adu; recomp_jump(c, 0x6fe4bdu); return; }  /* 006fe4ad JB 0x6fe4bd */
    c->eip = 0x6fe4adu; recomp_jump(c, 0x6fe4afu); return;
}
__attribute__((noinline)) void fn_006fe4af(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe4af MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fe4b3 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 006fe4b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe4b6 MOV ECX,ESI */
    {   /* 006fe4b8 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe4bdu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe4b8u; recomp_jump(c, 0x6fe4bdu); return;
}
__attribute__((noinline)) void fn_006fe4bd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006fe4bd LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fe4c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe4c2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe4c3 MOV ECX,ESI */
    {   /* 006fe4c5 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe4cau);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe4c5u; recomp_jump(c, 0x6fe4cau); return;
}
__attribute__((noinline)) void fn_006fe4ca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x148u));  /* 006fe4ca MOV EDX,dword ptr [EDI + 0x148] */
    {   /* 006fe4d0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe4d1 PUSH 0xa3ab5c */
        uint32_t v_ = 0xa3ab5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe4d6 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe4dbu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x6fe4d6u; recomp_jump(c, 0x6fe4dbu); return;
}
__attribute__((noinline)) void fn_006fe4db(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe4db MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 006fe4df MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe4e3 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 006fe4e7 ADD ESP,0x8 */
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
    {   /* 006fe4ea CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fe4ecu; recomp_jump(c, 0x6fe4fcu); return; }  /* 006fe4ec JB 0x6fe4fc */
    c->eip = 0x6fe4ecu; recomp_jump(c, 0x6fe4eeu); return;
}
__attribute__((noinline)) void fn_006fe4ee(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe4ee MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 006fe4f2 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006fe4f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe4f5 MOV ECX,ESI */
    {   /* 006fe4f7 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe4fcu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe4f7u; recomp_jump(c, 0x6fe4fcu); return;
}
__attribute__((noinline)) void fn_006fe4fc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 006fe4fc LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006fe500 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe501 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe502 MOV ECX,ESI */
    {   /* 006fe504 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe509u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe504u; recomp_jump(c, 0x6fe509u); return;
}
__attribute__((noinline)) void fn_006fe509(X86 *RECOMP_CTX c) {
    {   /* 006fe509 PUSH 0xa3ab48 */
        uint32_t v_ = 0xa3ab48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x170u);  /* 006fe50e LEA ECX,dword ptr [EDI + 0x170] */
    {   /* 006fe514 CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe519u);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x6fe514u; recomp_jump(c, 0x6fe519u); return;
}
__attribute__((noinline)) void fn_006fe519(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe519 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe51d MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe521 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 006fe525 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fe527u; recomp_jump(c, 0x6fe537u); return; }  /* 006fe527 JB 0x6fe537 */
    c->eip = 0x6fe527u; recomp_jump(c, 0x6fe529u); return;
}
__attribute__((noinline)) void fn_006fe529(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe529 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 006fe52d ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006fe52f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe530 MOV ECX,ESI */
    {   /* 006fe532 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe537u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe532u; recomp_jump(c, 0x6fe537u); return;
}
__attribute__((noinline)) void fn_006fe537(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 006fe537 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006fe53b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe53c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe53d MOV ECX,ESI */
    {   /* 006fe53f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe544u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe53fu; recomp_jump(c, 0x6fe544u); return;
}
__attribute__((noinline)) void fn_006fe544(X86 *RECOMP_CTX c) {
    {   /* 006fe544 PUSH 0xa3ab38 */
        uint32_t v_ = 0xa3ab38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x14cu);  /* 006fe549 LEA ECX,dword ptr [EDI + 0x14c] */
    {   /* 006fe54f CALL 0x7186d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe554u);
        recomp_call(c, 0x7186d0u);
    }
    c->eip = 0x6fe54fu; recomp_jump(c, 0x6fe554u); return;
}
__attribute__((noinline)) void fn_006fe554(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe554 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe558 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe55c MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 006fe560 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fe562u; recomp_jump(c, 0x6fe572u); return; }  /* 006fe562 JB 0x6fe572 */
    c->eip = 0x6fe562u; recomp_jump(c, 0x6fe564u); return;
}
__attribute__((noinline)) void fn_006fe564(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe564 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 006fe568 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006fe56a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe56b MOV ECX,ESI */
    {   /* 006fe56d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe572u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe56du; recomp_jump(c, 0x6fe572u); return;
}
__attribute__((noinline)) void fn_006fe572(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 006fe572 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006fe576 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe577 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe578 MOV ECX,ESI */
    {   /* 006fe57a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe57fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe57au; recomp_jump(c, 0x6fe57fu); return;
}
__attribute__((noinline)) void fn_006fe57f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x17cu));  /* 006fe57f MOV EAX,dword ptr [EDI + 0x17c] */
    {   /* 006fe585 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe586 PUSH 0xa3ab28 */
        uint32_t v_ = 0xa3ab28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe58b CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe590u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x6fe58bu; recomp_jump(c, 0x6fe590u); return;
}
__attribute__((noinline)) void fn_006fe590(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe590 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe594 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fe598 ADD ESP,0x8 */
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
    {   /* 006fe59b CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe59d MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe5a1u; recomp_jump(c, 0x6fe5b1u); return; }  /* 006fe5a1 JB 0x6fe5b1 */
    c->eip = 0x6fe5a1u; recomp_jump(c, 0x6fe5a3u); return;
}
__attribute__((noinline)) void fn_006fe5a3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe5a3 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fe5a7 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 006fe5a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe5aa MOV ECX,ESI */
    {   /* 006fe5ac CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe5b1u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe5acu; recomp_jump(c, 0x6fe5b1u); return;
}
__attribute__((noinline)) void fn_006fe5b1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 006fe5b1 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fe5b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe5b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe5b7 MOV ECX,ESI */
    {   /* 006fe5b9 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe5beu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe5b9u; recomp_jump(c, 0x6fe5beu); return;
}
__attribute__((noinline)) void fn_006fe5be(X86 *RECOMP_CTX c) {
    {   /* 006fe5be PUSH 0xa3ab18 */
        uint32_t v_ = 0xa3ab18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x108u);  /* 006fe5c3 LEA ECX,dword ptr [EDI + 0x108] */
    {   /* 006fe5c9 CALL 0x749590 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe5ceu);
        recomp_call(c, 0x749590u);
    }
    c->eip = 0x6fe5c9u; recomp_jump(c, 0x6fe5ceu); return;
}
__attribute__((noinline)) void fn_006fe5ce(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe5ce MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe5d2 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fe5d6 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe5d8 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe5dcu; recomp_jump(c, 0x6fe5ecu); return; }  /* 006fe5dc JB 0x6fe5ec */
    c->eip = 0x6fe5dcu; recomp_jump(c, 0x6fe5deu); return;
}
__attribute__((noinline)) void fn_006fe5de(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe5de MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fe5e2 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 006fe5e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe5e5 MOV ECX,ESI */
    {   /* 006fe5e7 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe5ecu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe5e7u; recomp_jump(c, 0x6fe5ecu); return;
}
__attribute__((noinline)) void fn_006fe5ec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 006fe5ec LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fe5f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe5f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe5f2 MOV ECX,ESI */
    {   /* 006fe5f4 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe5f9u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe5f4u; recomp_jump(c, 0x6fe5f9u); return;
}
__attribute__((noinline)) void fn_006fe5f9(X86 *RECOMP_CTX c) {
    {   /* 006fe5f9 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x100u))) & 0xffu);  /* 006fe5fb MOV CL,byte ptr [EDI + 0x100] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[1], 0x1u)) & 0xffu);  /* 006fe601 SHR CL,0x1 */
    {   /* 006fe603 AND ECX,0xffffff01 */
        uint32_t r_ = (c->r[1] & 0xffffff01u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe609 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe60a PUSH 0xa3ab0c */
        uint32_t v_ = 0xa3ab0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe60f CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe614u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fe60fu; recomp_jump(c, 0x6fe614u); return;
}
__attribute__((noinline)) void fn_006fe614(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe614 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe618 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fe61c ADD ESP,0x8 */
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
    {   /* 006fe61f CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe621 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe625u; recomp_jump(c, 0x6fe635u); return; }  /* 006fe625 JB 0x6fe635 */
    c->eip = 0x6fe625u; recomp_jump(c, 0x6fe627u); return;
}
__attribute__((noinline)) void fn_006fe627(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe627 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fe62b ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 006fe62d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe62e MOV ECX,ESI */
    {   /* 006fe630 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe635u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe630u; recomp_jump(c, 0x6fe635u); return;
}
__attribute__((noinline)) void fn_006fe635(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006fe635 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fe639 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe63a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe63b MOV ECX,ESI */
    {   /* 006fe63d CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe642u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe63du; recomp_jump(c, 0x6fe642u); return;
}
__attribute__((noinline)) void fn_006fe642(X86 *RECOMP_CTX c) {
    {   /* 006fe642 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x100u))) & 0xffu);  /* 006fe644 MOV DL,byte ptr [EDI + 0x100] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[2], 0x2u)) & 0xffu);  /* 006fe64a SHR DL,0x2 */
    {   /* 006fe64d AND EDX,0xffffff01 */
        uint32_t r_ = (c->r[2] & 0xffffff01u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe653 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe654 PUSH 0xa3aaf8 */
        uint32_t v_ = 0xa3aaf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe659 CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe65eu);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fe659u; recomp_jump(c, 0x6fe65eu); return;
}
__attribute__((noinline)) void fn_006fe65e(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe65e MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 006fe662 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe666 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 006fe66a ADD ESP,0x8 */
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
    {   /* 006fe66d CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fe66fu; recomp_jump(c, 0x6fe67fu); return; }  /* 006fe66f JB 0x6fe67f */
    c->eip = 0x6fe66fu; recomp_jump(c, 0x6fe671u); return;
}
__attribute__((noinline)) void fn_006fe671(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe671 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 006fe675 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006fe677 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe678 MOV ECX,ESI */
    {   /* 006fe67a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe67fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe67au; recomp_jump(c, 0x6fe67fu); return;
}
__attribute__((noinline)) void fn_006fe67f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 006fe67f LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006fe683 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe684 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe685 MOV ECX,ESI */
    {   /* 006fe687 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe68cu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe687u; recomp_jump(c, 0x6fe68cu); return;
}
__attribute__((noinline)) void fn_006fe68c(X86 *RECOMP_CTX c) {
    {   /* 006fe68c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x100u))) & 0xffu);  /* 006fe68e MOV AL,byte ptr [EDI + 0x100] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x4u)) & 0xffu);  /* 006fe694 SHR AL,0x4 */
    {   /* 006fe697 AND EAX,0xffffff01 */
        uint32_t r_ = (c->r[0] & 0xffffff01u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe69c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe69d PUSH 0xa3aae8 */
        uint32_t v_ = 0xa3aae8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe6a2 CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe6a7u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fe6a2u; recomp_jump(c, 0x6fe6a7u); return;
}
__attribute__((noinline)) void fn_006fe6a7(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe6a7 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe6ab MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fe6af ADD ESP,0x8 */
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
    {   /* 006fe6b2 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe6b4 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe6b8u; recomp_jump(c, 0x6fe6c8u); return; }  /* 006fe6b8 JB 0x6fe6c8 */
    c->eip = 0x6fe6b8u; recomp_jump(c, 0x6fe6bau); return;
}
__attribute__((noinline)) void fn_006fe6ba(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe6ba MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fe6be ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 006fe6c0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe6c1 MOV ECX,ESI */
    {   /* 006fe6c3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe6c8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe6c3u; recomp_jump(c, 0x6fe6c8u); return;
}
__attribute__((noinline)) void fn_006fe6c8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 006fe6c8 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fe6cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe6cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe6ce MOV ECX,ESI */
    {   /* 006fe6d0 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe6d5u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe6d0u; recomp_jump(c, 0x6fe6d5u); return;
}
__attribute__((noinline)) void fn_006fe6d5(X86 *RECOMP_CTX c) {
    {   /* 006fe6d5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x100u))) & 0xffu);  /* 006fe6d7 MOV CL,byte ptr [EDI + 0x100] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[1], 0x3u)) & 0xffu);  /* 006fe6dd SHR CL,0x3 */
    {   /* 006fe6e0 AND ECX,0xffffff01 */
        uint32_t r_ = (c->r[1] & 0xffffff01u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe6e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe6e7 PUSH 0xa3aacc */
        uint32_t v_ = 0xa3aaccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe6ec CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe6f1u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x6fe6ecu; recomp_jump(c, 0x6fe6f1u); return;
}
__attribute__((noinline)) void fn_006fe6f1(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe6f1 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe6f5 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006fe6f9 ADD ESP,0x8 */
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
    {   /* 006fe6fc CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe6fe MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe702u; recomp_jump(c, 0x6fe712u); return; }  /* 006fe702 JB 0x6fe712 */
    c->eip = 0x6fe702u; recomp_jump(c, 0x6fe704u); return;
}
__attribute__((noinline)) void fn_006fe704(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe704 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006fe708 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 006fe70a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe70b MOV ECX,ESI */
    {   /* 006fe70d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe712u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe70du; recomp_jump(c, 0x6fe712u); return;
}
__attribute__((noinline)) void fn_006fe712(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006fe712 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006fe716 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe717 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe718 MOV ECX,ESI */
    {   /* 006fe71a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe71fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe71au; recomp_jump(c, 0x6fe71fu); return;
}
__attribute__((noinline)) void fn_006fe71f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18cu));  /* 006fe71f MOV EAX,dword ptr [EDI + 0x18c] */
    {   /* 006fe725 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe727u; recomp_jump(c, 0x6fe7bfu); return; }  /* 006fe727 JE 0x6fe7bf */
    c->eip = 0x6fe727u; recomp_jump(c, 0x6fe72du); return;
}
__attribute__((noinline)) void fn_006fe72d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x184u));  /* 006fe72d MOV EBX,dword ptr [EDI + 0x184] */
    {   /* 006fe733 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe735u; recomp_jump(c, 0x6fe7bfu); return; }  /* 006fe735 JE 0x6fe7bf */
    c->eip = 0x6fe735u; recomp_jump(c, 0x6fe73bu); return;
}
__attribute__((noinline)) void fn_006fe73b(X86 *RECOMP_CTX c) {
    {   /* 006fe73b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 006fe73c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6fe73cu; recomp_jump(c, 0x6fe740u); return;
}
__attribute__((noinline)) void fn_006fe740(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 006fe740 MOV EDI,dword ptr [EBX + 0x8] */
    c->r[2] = rd32(c->r[7]);  /* 006fe743 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[3] + 0x8u);  /* 006fe745 LEA EAX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32(c->r[3]);  /* 006fe748 MOV EBX,dword ptr [EBX] */
    c->r[1] = c->r[7];  /* 006fe74a MOV ECX,EDI */
    {   /* 006fe74c CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe74fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe74cu; recomp_jump(c, 0x6fe74fu); return;
}
__attribute__((noinline)) void fn_006fe74f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 006fe74f MOV EAX,dword ptr [EAX] */
    {   /* 006fe751 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe752 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe753 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe758u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x6fe753u; recomp_jump(c, 0x6fe758u); return;
}
__attribute__((noinline)) void fn_006fe758(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe758 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[5] = c->r[0];  /* 006fe75c MOV EBP,EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe75e MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 006fe762 ADD ESP,0x8 */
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
    {   /* 006fe765 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6fe767u; recomp_jump(c, 0x6fe777u); return; }  /* 006fe767 JB 0x6fe777 */
    c->eip = 0x6fe767u; recomp_jump(c, 0x6fe769u); return;
}
__attribute__((noinline)) void fn_006fe769(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe769 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 006fe76d ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 006fe76f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe770 MOV ECX,ESI */
    {   /* 006fe772 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe777u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe772u; recomp_jump(c, 0x6fe777u); return;
}
__attribute__((noinline)) void fn_006fe777(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe777 MOVZX EDX,word ptr [ESI + 0xa] */
    {   /* 006fe77b CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x6fe77du; recomp_jump(c, 0x6fe790u); return; }  /* 006fe77d JB 0x6fe790 */
    c->eip = 0x6fe77du; recomp_jump(c, 0x6fe77fu); return;
}
__attribute__((noinline)) void fn_006fe77f(X86 *RECOMP_CTX c) {
    {   /* 006fe77f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[7] + 0x1u);  /* 006fe781 LEA EAX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 006fe784 MOV word ptr [ESI + 0xa],AX */
    if (c->eflags_zf) { c->eip = 0x6fe788u; recomp_jump(c, 0x6fe7b0u); return; }  /* 006fe788 JE 0x6fe7b0 */
    c->eip = 0x6fe788u; recomp_jump(c, 0x6fe78au); return;
}
__attribute__((noinline)) void fn_006fe78a(X86 *RECOMP_CTX c) {
    {   /* 006fe78a INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x6fe78eu; recomp_jump(c, 0x6fe7b0u); return;  /* 006fe78e JMP 0x6fe7b0 */
}
__attribute__((noinline)) void fn_006fe790(X86 *RECOMP_CTX c) {
    {   /* 006fe790 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe792u; recomp_jump(c, 0x6fe7a3u); return; }  /* 006fe792 JE 0x6fe7a3 */
    c->eip = 0x6fe792u; recomp_jump(c, 0x6fe794u); return;
}
__attribute__((noinline)) void fn_006fe794(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006fe794 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 006fe797 CMP dword ptr [ECX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[7] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x6fe79bu; recomp_jump(c, 0x6fe7b0u); return; }  /* 006fe79b JNE 0x6fe7b0 */
    c->eip = 0x6fe79bu; recomp_jump(c, 0x6fe79du); return;
}
__attribute__((noinline)) void fn_006fe79d(X86 *RECOMP_CTX c) {
    {   /* 006fe79d INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x6fe7a1u; recomp_jump(c, 0x6fe7b0u); return;  /* 006fe7a1 JMP 0x6fe7b0 */
}
__attribute__((noinline)) void fn_006fe7a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 006fe7a3 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 006fe7a6 CMP dword ptr [EDX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[2] + c->r[7] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x6fe7aau; recomp_jump(c, 0x6fe7b0u); return; }  /* 006fe7aa JE 0x6fe7b0 */
    c->eip = 0x6fe7aau; recomp_jump(c, 0x6fe7acu); return;
}
__attribute__((noinline)) void fn_006fe7ac(X86 *RECOMP_CTX c) {
    {   /* 006fe7ac DEC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fe7acu; recomp_jump(c, 0x6fe7b0u); return;
}
__attribute__((noinline)) void fn_006fe7b0(X86 *RECOMP_CTX c) {
    {   /* 006fe7b0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006fe7b2 MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + c->r[7] * 4u), (uint32_t)(c->r[5]));  /* 006fe7b5 MOV dword ptr [EAX + EDI*0x4],EBP */
    if (!c->eflags_zf) { c->eip = 0x6fe7b8u; recomp_jump(c, 0x6fe740u); return; }  /* 006fe7b8 JNE 0x6fe740 */
    c->eip = 0x6fe7b8u; recomp_jump(c, 0x6fe7bau); return;
}
__attribute__((noinline)) void fn_006fe7ba(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006fe7ba MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 006fe7be POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6fe7beu; recomp_jump(c, 0x6fe7bfu); return;
}
__attribute__((noinline)) void fn_006fe7bf(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x190u));  /* 006fe7bf MOV EDI,dword ptr [EDI + 0x190] */
    {   /* 006fe7c5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe7c7u; recomp_jump(c, 0x6fe802u); return; }  /* 006fe7c7 JE 0x6fe802 */
    c->eip = 0x6fe7c7u; recomp_jump(c, 0x6fe7c9u); return;
}
__attribute__((noinline)) void fn_006fe7c9(X86 *RECOMP_CTX c) {
    {   /* 006fe7c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe7ca PUSH 0xa3aab8 */
        uint32_t v_ = 0xa3aab8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe7cf CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe7d4u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x6fe7cfu; recomp_jump(c, 0x6fe7d4u); return;
}
__attribute__((noinline)) void fn_006fe7d4(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fe7d4 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fe7d8 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fe7dc ADD ESP,0x8 */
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
    {   /* 006fe7df CMP EDI,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006fe7e1 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x6fe7e5u; recomp_jump(c, 0x6fe7f5u); return; }  /* 006fe7e5 JB 0x6fe7f5 */
    c->eip = 0x6fe7e5u; recomp_jump(c, 0x6fe7e7u); return;
}
__attribute__((noinline)) void fn_006fe7e7(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fe7e7 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fe7eb ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 006fe7ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe7ee MOV ECX,ESI */
    {   /* 006fe7f0 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe7f5u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fe7f0u; recomp_jump(c, 0x6fe7f5u); return;
}
__attribute__((noinline)) void fn_006fe7f5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 006fe7f5 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006fe7f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe7fa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe7fb MOV ECX,ESI */
    {   /* 006fe7fd CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe802u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6fe7fdu; recomp_jump(c, 0x6fe802u); return;
}
__attribute__((noinline)) void fn_006fe802(X86 *RECOMP_CTX c) {
    {   /* 006fe802 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe803 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe804 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fe805 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fe806 RET 0x4 */
}
__attribute__((noinline)) void fn_006fe810(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006fe810 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006fe814 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe815 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006fe816 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006fe81a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe81b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fe81c MOV ESI,ECX */
    {   /* 006fe81e CALL 0x6fdba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe823u);
        recomp_call(c, 0x6fdba0u);
    }
    c->eip = 0x6fe81eu; recomp_jump(c, 0x6fe823u); return;
}
__attribute__((noinline)) void fn_006fe823(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 006fe823 MOV ECX,dword ptr [ESI + 0x208] */
    wr32((c->r[7] + 0x208u), (uint32_t)(c->r[1]));  /* 006fe829 MOV dword ptr [EDI + 0x208],ECX */
    c->r[2] = rd32((c->r[6] + 0x20cu));  /* 006fe82f MOV EDX,dword ptr [ESI + 0x20c] */
    wr32((c->r[7] + 0x20cu), (uint32_t)(c->r[2]));  /* 006fe835 MOV dword ptr [EDI + 0x20c],EDX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x200u))) & 0xffu);  /* 006fe83b MOV AL,byte ptr [ESI + 0x200] */
    wr8((c->r[7] + 0x200u), (uint8_t)((uint8_t)c->r[0]));  /* 006fe841 MOV byte ptr [EDI + 0x200],AL */
    {   /* 006fe847 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe848 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fe849 RET 0x8 */
}
__attribute__((noinline)) void fn_006fe850(X86 *RECOMP_CTX c) {
    c->eip = 0x6fe850u; recomp_jump(c, 0x6fd920u); return;  /* 006fe850 JMP 0x6fd920 */
}
__attribute__((noinline)) void fn_006fe890(X86 *RECOMP_CTX c) {
    {   /* 006fe890 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe891 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fe892 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006fe894 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006fe89a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe89c CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x6fe89eu; recomp_jump(c, 0x6fe8eeu); return; }  /* 006fe89e JE 0x6fe8ee */
    c->eip = 0x6fe89eu; recomp_jump(c, 0x6fe8a0u); return;
}
__attribute__((noinline)) void fn_006fe8a0(X86 *RECOMP_CTX c) {
    {   /* 006fe8a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe8a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x210u);  /* 006fe8a2 LEA ESI,dword ptr [EDI + 0x210] */
    c->eip = 0x6fe8a8u; recomp_jump(c, 0x6fe8b0u); return;  /* 006fe8a8 JMP 0x6fe8b0 */
}
__attribute__((noinline)) void fn_006fe8b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x214u));  /* 006fe8b0 MOV EAX,dword ptr [EDI + 0x214] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006fe8b6 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 006fe8b9 MOV EBX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 006fe8bc MOV EAX,dword ptr [ECX] */
    {   /* 006fe8be CMP EAX,EBP */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 006fe8c0 MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x6fe8c3u; recomp_jump(c, 0x6fe8cau); return; }  /* 006fe8c3 JE 0x6fe8ca */
    c->eip = 0x6fe8c3u; recomp_jump(c, 0x6fe8c5u); return;
}
__attribute__((noinline)) void fn_006fe8c5(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 006fe8c5 MOV dword ptr [EAX + 0x4],EBP */
    c->eip = 0x6fe8c8u; recomp_jump(c, 0x6fe8cdu); return;  /* 006fe8c8 JMP 0x6fe8cd */
}
__attribute__((noinline)) void fn_006fe8ca(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 006fe8ca MOV dword ptr [ESI + 0x8],EBP */
    c->eip = 0x6fe8cau; recomp_jump(c, 0x6fe8cdu); return;
}
__attribute__((noinline)) void fn_006fe8cd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006fe8cd MOV EDX,dword ptr [ESI] */
    {   /* 006fe8cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe8d0 MOV ECX,ESI */
    {   /* 006fe8d2 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe8d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe8d2u; recomp_jump(c, 0x6fe8d5u); return;
}
__attribute__((noinline)) void fn_006fe8d5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 006fe8d5 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 006fe8d8 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe8d9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006fe8da MOV ECX,EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 006fe8dc MOV dword ptr [ESI + 0xc],EDX */
    {   /* 006fe8df CALL 0x702790 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe8e4u);
        recomp_call(c, 0x702790u);
    }
    c->eip = 0x6fe8dfu; recomp_jump(c, 0x6fe8e4u); return;
}
__attribute__((noinline)) void fn_006fe8e4(X86 *RECOMP_CTX c) {
    {   /* 006fe8e4 CMP dword ptr [EDI + 0x21c],EBP */
        uint32_t ad_ = (c->r[7] + 0x21cu);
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
    if (!c->eflags_zf) { c->eip = 0x6fe8eau; recomp_jump(c, 0x6fe8b0u); return; }  /* 006fe8ea JNE 0x6fe8b0 */
    c->eip = 0x6fe8eau; recomp_jump(c, 0x6fe8ecu); return;
}
__attribute__((noinline)) void fn_006fe8ec(X86 *RECOMP_CTX c) {
    {   /* 006fe8ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe8ed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6fe8edu; recomp_jump(c, 0x6fe8eeu); return;
}
__attribute__((noinline)) void fn_006fe8ee(X86 *RECOMP_CTX c) {
    {   /* 006fe8ee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe8ef POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fe8f0 RET */
}
__attribute__((noinline)) void fn_006fe900(X86 *RECOMP_CTX c) {
    {   /* 006fe900 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe901 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fe902 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x22cu));  /* 006fe904 MOV EAX,dword ptr [EDI + 0x22c] */
    {   /* 006fe90a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe90c CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6fe90eu; recomp_jump(c, 0x6fe93fu); return; }  /* 006fe90e JE 0x6fe93f */
    c->eip = 0x6fe90eu; recomp_jump(c, 0x6fe910u); return;
}
__attribute__((noinline)) void fn_006fe910(X86 *RECOMP_CTX c) {
    {   /* 006fe910 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x220u);  /* 006fe911 LEA ESI,dword ptr [EDI + 0x220] */
    c->eip = 0x6fe911u; recomp_jump(c, 0x6fe917u); return;
}
__attribute__((noinline)) void fn_006fe917(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006fe917 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 006fe91a MOV EAX,dword ptr [ECX] */
    {   /* 006fe91c CMP EAX,EBX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 006fe91e MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x6fe921u; recomp_jump(c, 0x6fe928u); return; }  /* 006fe921 JE 0x6fe928 */
    c->eip = 0x6fe921u; recomp_jump(c, 0x6fe923u); return;
}
__attribute__((noinline)) void fn_006fe923(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 006fe923 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x6fe926u; recomp_jump(c, 0x6fe92bu); return;  /* 006fe926 JMP 0x6fe92b */
}
__attribute__((noinline)) void fn_006fe928(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 006fe928 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x6fe928u; recomp_jump(c, 0x6fe92bu); return;
}
__attribute__((noinline)) void fn_006fe92b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006fe92b MOV EAX,dword ptr [ESI] */
    {   /* 006fe92d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fe92e MOV ECX,ESI */
    {   /* 006fe930 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fe933u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fe930u; recomp_jump(c, 0x6fe933u); return;
}
__attribute__((noinline)) void fn_006fe933(X86 *RECOMP_CTX c) {
    {   /* 006fe933 DEC dword ptr [ESI + 0xc] */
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
    {   /* 006fe936 CMP dword ptr [EDI + 0x22c],EBX */
        uint32_t ad_ = (c->r[7] + 0x22cu);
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
    if (!c->eflags_zf) { c->eip = 0x6fe93cu; recomp_jump(c, 0x6fe917u); return; }  /* 006fe93c JNE 0x6fe917 */
    c->eip = 0x6fe93cu; recomp_jump(c, 0x6fe93eu); return;
}
__attribute__((noinline)) void fn_006fe93e(X86 *RECOMP_CTX c) {
    {   /* 006fe93e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6fe93eu; recomp_jump(c, 0x6fe93fu); return;
}
__attribute__((noinline)) void fn_006fe93f(X86 *RECOMP_CTX c) {
    {   /* 006fe93f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe940 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fe941 RET */
}
__attribute__((noinline)) void fn_006fe950(X86 *RECOMP_CTX c) {
    {   /* 006fe950 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006fe951 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006fe955 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fe956 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fe957 MOV EDI,ECX */
    {   /* 006fe959 CALL 0x6fd970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fe95eu);
        recomp_call(c, 0x6fd970u);
    }
    c->eip = 0x6fe959u; recomp_jump(c, 0x6fe95eu); return;
}
__attribute__((noinline)) void fn_006fe95e(X86 *RECOMP_CTX c) {
    {   /* 006fe95e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe960u; recomp_jump(c, 0x6fe970u); return; }  /* 006fe960 JE 0x6fe970 */
    c->eip = 0x6fe960u; recomp_jump(c, 0x6fe962u); return;
}
__attribute__((noinline)) void fn_006fe962(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006fe962 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006fe968 CMP EAX,dword ptr [EBX + 0x21c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[3] + 0x21cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe96eu; recomp_jump(c, 0x6fe977u); return; }  /* 006fe96e JE 0x6fe977 */
    c->eip = 0x6fe96eu; recomp_jump(c, 0x6fe970u); return;
}
__attribute__((noinline)) void fn_006fe970(X86 *RECOMP_CTX c) {
    {   /* 006fe970 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe971 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe973 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fe974 RET 0x4 */
}
__attribute__((noinline)) void fn_006fe977(X86 *RECOMP_CTX c) {
    {   /* 006fe977 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe979 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6fe97au; recomp_jump(c, 0x6fe9b6u); return; }  /* 006fe97a JBE 0x6fe9b6 */
    c->eip = 0x6fe97au; recomp_jump(c, 0x6fe97cu); return;
}
__attribute__((noinline)) void fn_006fe97c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x214u));  /* 006fe97c MOV EAX,dword ptr [EDI + 0x214] */
    {   /* 006fe982 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[3] + 0x214u));  /* 006fe984 MOV ECX,dword ptr [EBX + 0x214] */
    if (c->eflags_zf) { c->eip = 0x6fe98au; recomp_jump(c, 0x6fe9b6u); return; }  /* 006fe98a JE 0x6fe9b6 */
    c->eip = 0x6fe98au; recomp_jump(c, 0x6fe98cu); return;
}
__attribute__((noinline)) void fn_006fe98c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 006fe98c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6fe98cu; recomp_jump(c, 0x6fe990u); return;
}
__attribute__((noinline)) void fn_006fe990(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x8u);  /* 006fe990 LEA EDX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32(c->r[2]);  /* 006fe993 MOV EDX,dword ptr [EDX] */
    {   /* 006fe995 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 006fe997 MOV EAX,dword ptr [EAX] */
    c->r[6] = (c->r[1] + 0x8u);  /* 006fe999 LEA ESI,dword ptr [ECX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 006fe99c MOV ECX,dword ptr [ECX] */
    c->r[6] = rd32(c->r[6]);  /* 006fe99e MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x6fe9a0u; recomp_jump(c, 0x6fe9aeu); return; }  /* 006fe9a0 JE 0x6fe9ae */
    c->eip = 0x6fe9a0u; recomp_jump(c, 0x6fe9a2u); return;
}
__attribute__((noinline)) void fn_006fe9a2(X86 *RECOMP_CTX c) {
    {   /* 006fe9a2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe9a4u; recomp_jump(c, 0x6fe9b2u); return; }  /* 006fe9a4 JNE 0x6fe9b2 */
    c->eip = 0x6fe9a4u; recomp_jump(c, 0x6fe9a6u); return;
}
__attribute__((noinline)) void fn_006fe9a6(X86 *RECOMP_CTX c) {
    {   /* 006fe9a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe9a7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fe9a8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fe9aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fe9ab RET 0x4 */
}
__attribute__((noinline)) void fn_006fe9ae(X86 *RECOMP_CTX c) {
    {   /* 006fe9ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe9b0u; recomp_jump(c, 0x6fe9a6u); return; }  /* 006fe9b0 JNE 0x6fe9a6 */
    c->eip = 0x6fe9b0u; recomp_jump(c, 0x6fe9b2u); return;
}
__attribute__((noinline)) void fn_006fe9b2(X86 *RECOMP_CTX c) {
    {   /* 006fe9b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe9b4u; recomp_jump(c, 0x6fe990u); return; }  /* 006fe9b4 JNE 0x6fe990 */
    c->eip = 0x6fe9b4u; recomp_jump(c, 0x6fe9b6u); return;
}
__attribute__((noinline)) void fn_006fe9b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x22cu));  /* 006fe9b6 MOV EAX,dword ptr [EDI + 0x22c] */
    {   /* 006fe9bc CMP EAX,dword ptr [EBX + 0x22c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[3] + 0x22cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe9c2u; recomp_jump(c, 0x6fe9a6u); return; }  /* 006fe9c2 JNE 0x6fe9a6 */
    c->eip = 0x6fe9c2u; recomp_jump(c, 0x6fe9c4u); return;
}
__attribute__((noinline)) void fn_006fe9c4(X86 *RECOMP_CTX c) {
    {   /* 006fe9c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6fe9c6u; recomp_jump(c, 0x6fe9f8u); return; }  /* 006fe9c6 JBE 0x6fe9f8 */
    c->eip = 0x6fe9c6u; recomp_jump(c, 0x6fe9c8u); return;
}
__attribute__((noinline)) void fn_006fe9c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x224u));  /* 006fe9c8 MOV EAX,dword ptr [EDI + 0x224] */
    {   /* 006fe9ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[3] + 0x224u));  /* 006fe9d0 MOV ECX,dword ptr [EBX + 0x224] */
    if (c->eflags_zf) { c->eip = 0x6fe9d6u; recomp_jump(c, 0x6fe9f8u); return; }  /* 006fe9d6 JE 0x6fe9f8 */
    c->eip = 0x6fe9d6u; recomp_jump(c, 0x6fe9d8u); return;
}
__attribute__((noinline)) void fn_006fe9d8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x8u);  /* 006fe9d8 LEA EDX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32(c->r[2]);  /* 006fe9db MOV EDX,dword ptr [EDX] */
    {   /* 006fe9dd TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 006fe9df MOV EAX,dword ptr [EAX] */
    c->r[6] = (c->r[1] + 0x8u);  /* 006fe9e1 LEA ESI,dword ptr [ECX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 006fe9e4 MOV ECX,dword ptr [ECX] */
    c->r[6] = rd32(c->r[6]);  /* 006fe9e6 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x6fe9e8u; recomp_jump(c, 0x6fe9f0u); return; }  /* 006fe9e8 JE 0x6fe9f0 */
    c->eip = 0x6fe9e8u; recomp_jump(c, 0x6fe9eau); return;
}
__attribute__((noinline)) void fn_006fe9ea(X86 *RECOMP_CTX c) {
    {   /* 006fe9ea TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fe9ecu; recomp_jump(c, 0x6fe9a6u); return; }  /* 006fe9ec JE 0x6fe9a6 */
    c->eip = 0x6fe9ecu; recomp_jump(c, 0x6fe9eeu); return;
}
__attribute__((noinline)) void fn_006fe9ee(X86 *RECOMP_CTX c) {
    c->eip = 0x6fe9eeu; recomp_jump(c, 0x6fe9f4u); return;  /* 006fe9ee JMP 0x6fe9f4 */
}
__attribute__((noinline)) void fn_006fe9f0(X86 *RECOMP_CTX c) {
    {   /* 006fe9f0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe9f2u; recomp_jump(c, 0x6fe9a6u); return; }  /* 006fe9f2 JNE 0x6fe9a6 */
    c->eip = 0x6fe9f2u; recomp_jump(c, 0x6fe9f4u); return;
}
__attribute__((noinline)) void fn_006fe9f4(X86 *RECOMP_CTX c) {
    {   /* 006fe9f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fe9f6u; recomp_jump(c, 0x6fe9d8u); return; }  /* 006fe9f6 JNE 0x6fe9d8 */
    c->eip = 0x6fe9f6u; recomp_jump(c, 0x6fe9f8u); return;
}
__attribute__((noinline)) void fn_006fe9f8(X86 *RECOMP_CTX c) {
    {   /* 006fe9f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fe9f9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fe9fa MOV AL,0x1 */
    {   /* 006fe9fc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fe9fd RET 0x4 */
}
__attribute__((noinline)) void fn_006fea00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x224u));  /* 006fea00 MOV EAX,dword ptr [ECX + 0x224] */
    {   /* 006fea06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fea08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6fea09u; recomp_jump(c, 0x6fea20u); return; }  /* 006fea09 JE 0x6fea20 */
    c->eip = 0x6fea09u; recomp_jump(c, 0x6fea0bu); return;
}
__attribute__((noinline)) void fn_006fea0b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006fea0b MOV EDX,dword ptr [ESP + 0x8] */
    ;  /* 006fea0f NOP */
    c->eip = 0x6fea0fu; recomp_jump(c, 0x6fea10u); return;
}
__attribute__((noinline)) void fn_006fea10(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 006fea10 MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 006fea13 CMP ESI,EDX */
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
    c->r[1] = (c->r[0] + 0x8u);  /* 006fea15 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 006fea18 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6fea1au; recomp_jump(c, 0x6fea26u); return; }  /* 006fea1a JE 0x6fea26 */
    c->eip = 0x6fea1au; recomp_jump(c, 0x6fea1cu); return;
}
__attribute__((noinline)) void fn_006fea1c(X86 *RECOMP_CTX c) {
    {   /* 006fea1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fea1eu; recomp_jump(c, 0x6fea10u); return; }  /* 006fea1e JNE 0x6fea10 */
    c->eip = 0x6fea1eu; recomp_jump(c, 0x6fea20u); return;
}
__attribute__((noinline)) void fn_006fea20(X86 *RECOMP_CTX c) {
    {   /* 006fea20 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fea22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fea23 RET 0x4 */
}
__attribute__((noinline)) void fn_006fea26(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006fea26 MOV AL,0x1 */
    {   /* 006fea28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fea29 RET 0x4 */
}
__attribute__((noinline)) void fn_006fea30(X86 *RECOMP_CTX c) {
    {   /* 006fea30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fea32 PUSH 0x987888 */
        uint32_t v_ = 0x987888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fea37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fea3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fea3e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fea45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fea46 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fea47 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006fea49 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa3abb8u));  /* 006fea4d MOV dword ptr [ESI],0xa3abb8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 006fea53 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 006fea5b CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fea60u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6fea5bu; recomp_jump(c, 0x6fea60u); return;
}
__attribute__((noinline)) void fn_006fea60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006fea60 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa3abacu));  /* 006fea64 MOV dword ptr [ESI],0xa3abac */
    {   /* 006fea6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fea6b MOV dword ptr FS:[0x0],ECX */
    {   /* 006fea72 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fea75 RET */
}
__attribute__((noinline)) void fn_006fea80(X86 *RECOMP_CTX c) {
    {   /* 006fea80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fea81 MOV ESI,ECX */
    {   /* 006fea83 CALL 0x6fea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fea88u);
        recomp_call(c, 0x6fea30u);
    }
    c->eip = 0x6fea83u; recomp_jump(c, 0x6fea88u); return;
}
__attribute__((noinline)) void fn_006fea88(X86 *RECOMP_CTX c) {
    {   /* 006fea88 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fea8du; recomp_jump(c, 0x6fea98u); return; }  /* 006fea8d JE 0x6fea98 */
    c->eip = 0x6fea8du; recomp_jump(c, 0x6fea8fu); return;
}
__attribute__((noinline)) void fn_006fea8f(X86 *RECOMP_CTX c) {
    {   /* 006fea8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fea90 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fea95u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6fea90u; recomp_jump(c, 0x6fea95u); return;
}
__attribute__((noinline)) void fn_006fea95(X86 *RECOMP_CTX c) {
    {   /* 006fea95 ADD ESP,0x4 */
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
    c->eip = 0x6fea95u; recomp_jump(c, 0x6fea98u); return;
}
__attribute__((noinline)) void fn_006fea98(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006fea98 MOV EAX,ESI */
    {   /* 006fea9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fea9b RET 0x4 */
}
__attribute__((noinline)) void fn_006feaa0(X86 *RECOMP_CTX c) {
    {   /* 006feaa0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feaa2 PUSH 0x9878d4 */
        uint32_t v_ = 0x9878d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006feaa7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006feaad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006feaae MOV dword ptr FS:[0x0],ESP */
    {   /* 006feab5 SUB ESP,0x8 */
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
    {   /* 006feab8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006feab9 MOV ESI,ECX */
    {   /* 006feabb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 006feabc MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa3abc8u));  /* 006feac0 MOV dword ptr [ESI],0xa3abc8 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 006feac6 MOV dword ptr [ESP + 0x18],0x2 */
    {   /* 006feace CALL 0x6fe890 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fead3u);
        recomp_call(c, 0x6fe890u);
    }
    c->eip = 0x6feaceu; recomp_jump(c, 0x6fead3u); return;
}
__attribute__((noinline)) void fn_006fead3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006fead3 MOV ECX,ESI */
    {   /* 006fead5 CALL 0x6fe900 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feadau);
        recomp_call(c, 0x6fe900u);
    }
    c->eip = 0x6fead5u; recomp_jump(c, 0x6feadau); return;
}
__attribute__((noinline)) void fn_006feada(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x220u);  /* 006feada LEA EDI,dword ptr [ESI + 0x220] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 006feae0 MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa3abb8u));  /* 006feae4 MOV dword ptr [EDI],0xa3abb8 */
    c->r[1] = c->r[7];  /* 006feaea MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x3u));  /* 006feaec MOV byte ptr [ESP + 0x18],0x3 */
    {   /* 006feaf1 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feaf6u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6feaf1u; recomp_jump(c, 0x6feaf6u); return;
}
__attribute__((noinline)) void fn_006feaf6(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0xa3abacu));  /* 006feaf6 MOV dword ptr [EDI],0xa3abac */
    c->r[7] = (c->r[6] + 0x210u);  /* 006feafc LEA EDI,dword ptr [ESI + 0x210] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 006feb02 MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa3abb8u));  /* 006feb06 MOV dword ptr [EDI],0xa3abb8 */
    c->r[1] = c->r[7];  /* 006feb0c MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x4u));  /* 006feb0e MOV byte ptr [ESP + 0x18],0x4 */
    {   /* 006feb13 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feb18u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6feb13u; recomp_jump(c, 0x6feb18u); return;
}
__attribute__((noinline)) void fn_006feb18(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006feb18 MOV ECX,ESI */
    wr32(c->r[7], (uint32_t)(0xa3abacu));  /* 006feb1a MOV dword ptr [EDI],0xa3abac */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006feb20 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 006feb28 CALL 0x6fd1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feb2du);
        recomp_call(c, 0x6fd1e0u);
    }
    c->eip = 0x6feb28u; recomp_jump(c, 0x6feb2du); return;
}
__attribute__((noinline)) void fn_006feb2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006feb2d MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006feb31 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006feb32 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006feb33 MOV dword ptr FS:[0x0],ECX */
    {   /* 006feb3a ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006feb3d RET */
}
__attribute__((noinline)) void fn_006feb40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48388u;  /* 006feb40 MOV EAX,0xb48388 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006feb45 RET */
}
__attribute__((noinline)) void fn_006feb50(X86 *RECOMP_CTX c) {
    {   /* 006feb50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006feb51 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x214u));  /* 006feb53 MOV EAX,dword ptr [EBX + 0x214] */
    {   /* 006feb59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006feb5b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feb5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006feb5d MOV EDI,dword ptr [ESP + 0x10] */
    if (c->eflags_zf) { c->eip = 0x6feb61u; recomp_jump(c, 0x6feb7bu); return; }  /* 006feb61 JE 0x6feb7b */
    c->eip = 0x6feb61u; recomp_jump(c, 0x6feb63u); return;
}
__attribute__((noinline)) void fn_006feb63(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 006feb63 MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 006feb66 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[0] + 0x8u);  /* 006feb68 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 006feb6b MOV EDX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 006feb6d MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6feb6fu; recomp_jump(c, 0x6feb77u); return; }  /* 006feb6f JE 0x6feb77 */
    c->eip = 0x6feb6fu; recomp_jump(c, 0x6feb71u); return;
}
__attribute__((noinline)) void fn_006feb71(X86 *RECOMP_CTX c) {
    {   /* 006feb71 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6feb73u; recomp_jump(c, 0x6feb63u); return; }  /* 006feb73 JNE 0x6feb63 */
    c->eip = 0x6feb73u; recomp_jump(c, 0x6feb75u); return;
}
__attribute__((noinline)) void fn_006feb75(X86 *RECOMP_CTX c) {
    c->eip = 0x6feb75u; recomp_jump(c, 0x6feb7bu); return;  /* 006feb75 JMP 0x6feb7b */
}
__attribute__((noinline)) void fn_006feb77(X86 *RECOMP_CTX c) {
    {   /* 006feb77 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6feb79u; recomp_jump(c, 0x6febb8u); return; }  /* 006feb79 JNE 0x6febb8 */
    c->eip = 0x6feb79u; recomp_jump(c, 0x6feb7bu); return;
}
__attribute__((noinline)) void fn_006feb7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x210u));  /* 006feb7b MOV EAX,dword ptr [EBX + 0x210] */
    c->r[6] = (c->r[3] + 0x210u);  /* 006feb81 LEA ESI,dword ptr [EBX + 0x210] */
    c->r[1] = c->r[6];  /* 006feb87 MOV ECX,ESI */
    {   /* 006feb89 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6feb8cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6feb89u; recomp_jump(c, 0x6feb8cu); return;
}
__attribute__((noinline)) void fn_006feb8c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 006feb8c MOV dword ptr [EAX + 0x8],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 006feb8f MOV dword ptr [EAX + 0x4],0x0 */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006feb96 MOV ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006feb99 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006feb9b MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 006feb9e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6feba0u; recomp_jump(c, 0x6feba7u); return; }  /* 006feba0 JE 0x6feba7 */
    c->eip = 0x6feba0u; recomp_jump(c, 0x6feba2u); return;
}
__attribute__((noinline)) void fn_006feba2(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 006feba2 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x6feba5u; recomp_jump(c, 0x6febaau); return;  /* 006feba5 JMP 0x6febaa */
}
__attribute__((noinline)) void fn_006feba7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 006feba7 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x6feba7u; recomp_jump(c, 0x6febaau); return;
}
__attribute__((noinline)) void fn_006febaa(X86 *RECOMP_CTX c) {
    {   /* 006febaa INC dword ptr [ESI + 0xc] */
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
    {   /* 006febad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006febae MOV ECX,EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 006febb0 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 006febb3 CALL 0x7022f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6febb8u);
        recomp_call(c, 0x7022f0u);
    }
    c->eip = 0x6febb3u; recomp_jump(c, 0x6febb8u); return;
}
__attribute__((noinline)) void fn_006febb8(X86 *RECOMP_CTX c) {
    {   /* 006febb8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006febb9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006febba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006febbb RET 0x4 */
}
__attribute__((noinline)) void fn_006febc0(X86 *RECOMP_CTX c) {
    {   /* 006febc0 SUB ESP,0x8 */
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
    {   /* 006febc3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006febc4 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 006febc8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006febc9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006febca MOV EDI,ECX */
    {   /* 006febcc CALL 0x6fdc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6febd1u);
        recomp_call(c, 0x6fdc20u);
    }
    c->eip = 0x6febccu; recomp_jump(c, 0x6febd1u); return;
}
__attribute__((noinline)) void fn_006febd1(X86 *RECOMP_CTX c) {
    {   /* 006febd1 CMP dword ptr [ESI + 0xd8],0xa010066 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa010066u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6febdbu; recomp_jump(c, 0x6fec0fu); return; }  /* 006febdb JB 0x6fec0f */
    c->eip = 0x6febdbu; recomp_jump(c, 0x6febddu); return;
}
__attribute__((noinline)) void fn_006febdd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 006febdd MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 006febe3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 006febe5 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 006febe9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006febea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 006febec LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 006febf0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006febf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 006febf2 MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 006febfa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6febfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6febfau; recomp_jump(c, 0x6febfdu); return;
}
__attribute__((noinline)) void fn_006febfd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 006febfd MOV AL,byte ptr [ESP + 0x28] */
    {   /* 006fec01 ADD ESP,0x14 */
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
    {   /* 006fec04 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006fec06 SETNE AL */
    wr8((c->r[7] + 0x200u), (uint8_t)((uint8_t)c->r[0]));  /* 006fec09 MOV byte ptr [EDI + 0x200],AL */
    c->eip = 0x6fec09u; recomp_jump(c, 0x6fec0fu); return;
}
__attribute__((noinline)) void fn_006fec0f(X86 *RECOMP_CTX c) {
    {   /* 006fec0f CMP dword ptr [ESI + 0xd8],0x4010000 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6fec19u; recomp_jump(c, 0x6fec7cu); return; }  /* 006fec19 JAE 0x6fec7c */
    c->eip = 0x6fec19u; recomp_jump(c, 0x6fec1bu); return;
}
__attribute__((noinline)) void fn_006fec1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 006fec1b MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 006fec21 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 006fec23 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 006fec27 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fec28 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 006fec2a LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 006fec2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fec2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 006fec30 MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 006fec38 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fec3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fec38u; recomp_jump(c, 0x6fec3bu); return;
}
__attribute__((noinline)) void fn_006fec3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006fec3b MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 006fec3f ADD ESP,0x14 */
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
    {   /* 006fec42 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fec44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x6fec46u; recomp_jump(c, 0x6fec7cu); return; }  /* 006fec46 JLE 0x6fec7c */
    c->eip = 0x6fec46u; recomp_jump(c, 0x6fec48u); return;
}
__attribute__((noinline)) void fn_006fec48(X86 *RECOMP_CTX c) {
    c->eip = 0x6fec48u; recomp_jump(c, 0x6fec50u); return;  /* 006fec48 JMP 0x6fec50 */
}
__attribute__((noinline)) void fn_006fec50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 006fec50 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 006fec56 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 006fec58 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 006fec5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fec5d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 006fec5f LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 006fec63 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fec64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 006fec65 MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 006fec6d CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fec70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fec6du; recomp_jump(c, 0x6fec70u); return;
}
__attribute__((noinline)) void fn_006fec70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006fec70 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 006fec74 ADD ESP,0x14 */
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
    {   /* 006fec77 INC EDI */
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
    {   /* 006fec78 CMP EDI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6fec7au; recomp_jump(c, 0x6fec50u); return; }  /* 006fec7a JL 0x6fec50 */
    c->eip = 0x6fec7au; recomp_jump(c, 0x6fec7cu); return;
}
__attribute__((noinline)) void fn_006fec7c(X86 *RECOMP_CTX c) {
    {   /* 006fec7c CMP dword ptr [ESI + 0xd8],0xa00010e */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa00010eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fec86u; recomp_jump(c, 0x6fec8fu); return; }  /* 006fec86 JB 0x6fec8f */
    c->eip = 0x6fec86u; recomp_jump(c, 0x6fec88u); return;
}
__attribute__((noinline)) void fn_006fec88(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006fec88 MOV ECX,ESI */
    {   /* 006fec8a CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fec8fu);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x6fec8au; recomp_jump(c, 0x6fec8fu); return;
}
__attribute__((noinline)) void fn_006fec8f(X86 *RECOMP_CTX c) {
    {   /* 006fec8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fec90 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fec91 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fec94 RET 0x4 */
}
__attribute__((noinline)) void fn_006feca0(X86 *RECOMP_CTX c) {
    {   /* 006feca0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feca1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006feca2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006feca6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006feca7 MOV EBX,ECX */
    {   /* 006feca9 CALL 0x6fdee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fecaeu);
        recomp_call(c, 0x6fdee0u);
    }
    c->eip = 0x6feca9u; recomp_jump(c, 0x6fecaeu); return;
}
__attribute__((noinline)) void fn_006fecae(X86 *RECOMP_CTX c) {
    {   /* 006fecae CMP dword ptr [EBP + 0xd8],0xa00010e */
        uint32_t ad_ = (c->r[5] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa00010eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6fecb8u; recomp_jump(c, 0x6fed1au); return; }  /* 006fecb8 JB 0x6fed1a */
    c->eip = 0x6fecb8u; recomp_jump(c, 0x6fecbau); return;
}
__attribute__((noinline)) void fn_006fecba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fecba MOV ECX,EBP */
    {   /* 006fecbc CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fecc1u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x6fecbcu; recomp_jump(c, 0x6fecc1u); return;
}
__attribute__((noinline)) void fn_006fecc1(X86 *RECOMP_CTX c) {
    {   /* 006fecc1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fecc3u; recomp_jump(c, 0x6fed1au); return; }  /* 006fecc3 JE 0x6fed1a */
    c->eip = 0x6fecc3u; recomp_jump(c, 0x6fecc5u); return;
}
__attribute__((noinline)) void fn_006fecc5(X86 *RECOMP_CTX c) {
    {   /* 006fecc5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006fecc6 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 006fecca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6feccbu; recomp_jump(c, 0x6fecd0u); return;  /* 006feccb JMP 0x6fecd0 */
}
__attribute__((noinline)) void fn_006fecd0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006fecd0 MOV ECX,EBP */
    {   /* 006fecd2 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fecd7u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x6fecd2u; recomp_jump(c, 0x6fecd7u); return;
}
__attribute__((noinline)) void fn_006fecd7(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006fecd7 MOV EDI,EAX */
    {   /* 006fecd9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fecdbu; recomp_jump(c, 0x6fed12u); return; }  /* 006fecdb JE 0x6fed12 */
    c->eip = 0x6fecdbu; recomp_jump(c, 0x6fecddu); return;
}
__attribute__((noinline)) void fn_006fecdd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x220u));  /* 006fecdd MOV EAX,dword ptr [EBX + 0x220] */
    c->r[6] = (c->r[3] + 0x220u);  /* 006fece3 LEA ESI,dword ptr [EBX + 0x220] */
    c->r[1] = c->r[6];  /* 006fece9 MOV ECX,ESI */
    {   /* 006feceb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6feceeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fecebu; recomp_jump(c, 0x6feceeu); return;
}
__attribute__((noinline)) void fn_006fecee(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 006fecee MOV dword ptr [EAX + 0x8],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 006fecf1 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006fecf8 MOV ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006fecfb MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006fecfd MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 006fed00 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fed02u; recomp_jump(c, 0x6fed09u); return; }  /* 006fed02 JE 0x6fed09 */
    c->eip = 0x6fed02u; recomp_jump(c, 0x6fed04u); return;
}
__attribute__((noinline)) void fn_006fed04(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 006fed04 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x6fed07u; recomp_jump(c, 0x6fed0cu); return;  /* 006fed07 JMP 0x6fed0c */
}
__attribute__((noinline)) void fn_006fed09(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 006fed09 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x6fed09u; recomp_jump(c, 0x6fed0cu); return;
}
__attribute__((noinline)) void fn_006fed0c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 006fed0c MOV dword ptr [ESI + 0x4],EAX */
    {   /* 006fed0f INC dword ptr [ESI + 0xc] */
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
    c->eip = 0x6fed0fu; recomp_jump(c, 0x6fed12u); return;
}
__attribute__((noinline)) void fn_006fed12(X86 *RECOMP_CTX c) {
    {   /* 006fed12 DEC dword ptr [ESP + 0x14] */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x6fed16u; recomp_jump(c, 0x6fecd0u); return; }  /* 006fed16 JNE 0x6fecd0 */
    c->eip = 0x6fed16u; recomp_jump(c, 0x6fed18u); return;
}
__attribute__((noinline)) void fn_006fed18(X86 *RECOMP_CTX c) {
    {   /* 006fed18 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fed19 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6fed19u; recomp_jump(c, 0x6fed1au); return;
}
__attribute__((noinline)) void fn_006fed1a(X86 *RECOMP_CTX c) {
    {   /* 006fed1a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006fed1b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fed1c RET 0x4 */
}
__attribute__((noinline)) void fn_006fed20(X86 *RECOMP_CTX c) {
    {   /* 006fed20 SUB ESP,0x8 */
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
    {   /* 006fed23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fed24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 006fed25 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 006fed29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fed2a MOV ESI,ECX */
    {   /* 006fed2c CALL 0x6fe060 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fed31u);
        recomp_call(c, 0x6fe060u);
    }
    c->eip = 0x6fed2cu; recomp_jump(c, 0x6fed31u); return;
}
__attribute__((noinline)) void fn_006fed31(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x200u))) & 0xffu);  /* 006fed31 MOV AL,byte ptr [ESI + 0x200] */
    {   /* 006fed37 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006fed39 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006fed3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fed3e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 006fed40 LEA EDX,dword ptr [ESP + 0x20] */
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[0]));  /* 006fed44 MOV byte ptr [ESP + 0x20],AL */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fed48 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006fed4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fed4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 006fed50 MOV dword ptr [ESP + 0x20],0x1 */
    {   /* 006fed58 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fed5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fed58u; recomp_jump(c, 0x6fed5bu); return;
}
__attribute__((noinline)) void fn_006fed5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x22cu));  /* 006fed5b MOV EAX,dword ptr [ESI + 0x22c] */
    {   /* 006fed61 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006fed63 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006fed67 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fed68 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 006fed6a LEA EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 006fed6e MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006fed72 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006fed78 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fed79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 006fed7a MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 006fed82 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6fed85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fed82u; recomp_jump(c, 0x6fed85u); return;
}
__attribute__((noinline)) void fn_006fed85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006fed85 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 006fed89 ADD ESP,0x28 */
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
    {   /* 006fed8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x6fed8eu; recomp_jump(c, 0x6fedb4u); return; }  /* 006fed8e JLE 0x6fedb4 */
    c->eip = 0x6fed8eu; recomp_jump(c, 0x6fed90u); return;
}
__attribute__((noinline)) void fn_006fed90(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x228u));  /* 006fed90 MOV ESI,dword ptr [ESI + 0x228] */
    {   /* 006fed96 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fed98u; recomp_jump(c, 0x6fedb4u); return; }  /* 006fed98 JE 0x6fedb4 */
    c->eip = 0x6fed98u; recomp_jump(c, 0x6fed9au); return;
}
__attribute__((noinline)) void fn_006fed9a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 006fed9a LEA EBX,dword ptr [EBX] */
    c->eip = 0x6fed9au; recomp_jump(c, 0x6feda0u); return;
}
__attribute__((noinline)) void fn_006feda0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006feda0 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[6] + 0x8u);  /* 006feda2 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 006feda5 MOV EAX,dword ptr [EAX] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 006feda7 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 006fedaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006fedab MOV ECX,EDI */
    {   /* 006fedad CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6fedb0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fedadu; recomp_jump(c, 0x6fedb0u); return;
}
__attribute__((noinline)) void fn_006fedb0(X86 *RECOMP_CTX c) {
    {   /* 006fedb0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fedb2u; recomp_jump(c, 0x6feda0u); return; }  /* 006fedb2 JNE 0x6feda0 */
    c->eip = 0x6fedb2u; recomp_jump(c, 0x6fedb4u); return;
}
__attribute__((noinline)) void fn_006fedb4(X86 *RECOMP_CTX c) {
    {   /* 006fedb4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fedb5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fedb6 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fedb9 RET 0x4 */
}
__attribute__((noinline)) void fn_006fedc0(X86 *RECOMP_CTX c) {
    {   /* 006fedc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fedc1 MOV ESI,ECX */
    {   /* 006fedc3 CALL 0x6fe170 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fedc8u);
        recomp_call(c, 0x6fe170u);
    }
    c->eip = 0x6fedc3u; recomp_jump(c, 0x6fedc8u); return;
}
__attribute__((noinline)) void fn_006fedc8(X86 *RECOMP_CTX c) {
    {   /* 006fedc8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa3abc8u));  /* 006fedca MOV dword ptr [ESI],0xa3abc8 */
    wr32((c->r[6] + 0x208u), (uint32_t)(c->r[0]));  /* 006fedd0 MOV dword ptr [ESI + 0x208],EAX */
    c->r[1] = 0x1u;  /* 006fedd6 MOV ECX,0x1 */
    wr8((c->r[6] + 0x200u), (uint8_t)((uint8_t)c->r[1]));  /* 006feddb MOV byte ptr [ESI + 0x200],CL */
    wr32((c->r[6] + 0x20cu), (uint32_t)(c->r[1]));  /* 006fede1 MOV dword ptr [ESI + 0x20c],ECX */
    wr32((c->r[6] + 0x21cu), (uint32_t)(c->r[0]));  /* 006fede7 MOV dword ptr [ESI + 0x21c],EAX */
    wr32((c->r[6] + 0x214u), (uint32_t)(c->r[0]));  /* 006feded MOV dword ptr [ESI + 0x214],EAX */
    wr32((c->r[6] + 0x218u), (uint32_t)(c->r[0]));  /* 006fedf3 MOV dword ptr [ESI + 0x218],EAX */
    c->r[1] = 0xa3abb8u;  /* 006fedf9 MOV ECX,0xa3abb8 */
    wr32((c->r[6] + 0x210u), (uint32_t)(c->r[1]));  /* 006fedfe MOV dword ptr [ESI + 0x210],ECX */
    {   /* 006fee04 PUSH 0xacf810 */
        uint32_t v_ = 0xacf810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x22cu), (uint32_t)(c->r[0]));  /* 006fee09 MOV dword ptr [ESI + 0x22c],EAX */
    wr32((c->r[6] + 0x224u), (uint32_t)(c->r[0]));  /* 006fee0f MOV dword ptr [ESI + 0x224],EAX */
    wr32((c->r[6] + 0x228u), (uint32_t)(c->r[0]));  /* 006fee15 MOV dword ptr [ESI + 0x228],EAX */
    wr32((c->r[6] + 0x220u), (uint32_t)(c->r[1]));  /* 006fee1b MOV dword ptr [ESI + 0x220],ECX */
    {   /* 006fee21 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6fee27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6fee21u; recomp_jump(c, 0x6fee27u); return;
}
__attribute__((noinline)) void fn_006fee27(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x204u), (uint32_t)(c->r[0]));  /* 006fee27 MOV dword ptr [ESI + 0x204],EAX */
    c->r[0] = c->r[6];  /* 006fee2d MOV EAX,ESI */
    {   /* 006fee2f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fee30 RET */
}
__attribute__((noinline)) void fn_006fee40(X86 *RECOMP_CTX c) {
    {   /* 006fee40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fee41 MOV ESI,ECX */
    {   /* 006fee43 CALL 0x6feaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fee48u);
        recomp_call(c, 0x6feaa0u);
    }
    c->eip = 0x6fee43u; recomp_jump(c, 0x6fee48u); return;
}
__attribute__((noinline)) void fn_006fee48(X86 *RECOMP_CTX c) {
    {   /* 006fee48 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fee4du; recomp_jump(c, 0x6fee58u); return; }  /* 006fee4d JE 0x6fee58 */
    c->eip = 0x6fee4du; recomp_jump(c, 0x6fee4fu); return;
}
__attribute__((noinline)) void fn_006fee4f(X86 *RECOMP_CTX c) {
    {   /* 006fee4f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fee50 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fee55u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6fee50u; recomp_jump(c, 0x6fee55u); return;
}
__attribute__((noinline)) void fn_006fee55(X86 *RECOMP_CTX c) {
    {   /* 006fee55 ADD ESP,0x4 */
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
    c->eip = 0x6fee55u; recomp_jump(c, 0x6fee58u); return;
}
__attribute__((noinline)) void fn_006fee58(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006fee58 MOV EAX,ESI */
    {   /* 006fee5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fee5b RET 0x4 */
}
__attribute__((noinline)) void fn_006fee60(X86 *RECOMP_CTX c) {
    {   /* 006fee60 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006fee61 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x214u));  /* 006fee63 MOV EAX,dword ptr [EDI + 0x214] */
    {   /* 006fee69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fee6bu; recomp_jump(c, 0x6feea9u); return; }  /* 006fee6b JE 0x6feea9 */
    c->eip = 0x6fee6bu; recomp_jump(c, 0x6fee6du); return;
}
__attribute__((noinline)) void fn_006fee6d(X86 *RECOMP_CTX c) {
    {   /* 006fee6d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006fee6e MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 006fee72 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6fee72u; recomp_jump(c, 0x6fee73u); return;
}
__attribute__((noinline)) void fn_006fee73(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 006fee73 MOV EBX,dword ptr [EAX + 0x8] */
    {   /* 006fee76 CMP ESI,EBX */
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
    c->r[1] = (c->r[0] + 0x8u);  /* 006fee78 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 006fee7b MOV EDX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 006fee7d MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6fee7fu; recomp_jump(c, 0x6fee8bu); return; }  /* 006fee7f JE 0x6fee8b */
    c->eip = 0x6fee7fu; recomp_jump(c, 0x6fee81u); return;
}
__attribute__((noinline)) void fn_006fee81(X86 *RECOMP_CTX c) {
    {   /* 006fee81 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6fee83u; recomp_jump(c, 0x6fee73u); return; }  /* 006fee83 JNE 0x6fee73 */
    c->eip = 0x6fee83u; recomp_jump(c, 0x6fee85u); return;
}
__attribute__((noinline)) void fn_006fee85(X86 *RECOMP_CTX c) {
    {   /* 006fee85 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006fee86 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006fee87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fee88 RET 0x4 */
}
__attribute__((noinline)) void fn_006fee8b(X86 *RECOMP_CTX c) {
    {   /* 006fee8b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fee8du; recomp_jump(c, 0x6feea7u); return; }  /* 006fee8d JE 0x6feea7 */
    c->eip = 0x6fee8du; recomp_jump(c, 0x6fee8fu); return;
}
__attribute__((noinline)) void fn_006fee8f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 006fee8f LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 006fee93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x210u);  /* 006fee94 LEA ECX,dword ptr [EDI + 0x210] */
    {   /* 006fee9a CALL 0x5b2cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fee9fu);
        recomp_call(c, 0x5b2cb0u);
    }
    c->eip = 0x6fee9au; recomp_jump(c, 0x6fee9fu); return;
}
__attribute__((noinline)) void fn_006fee9f(X86 *RECOMP_CTX c) {
    {   /* 006fee9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006feea0 MOV ECX,ESI */
    {   /* 006feea2 CALL 0x702790 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feea7u);
        recomp_call(c, 0x702790u);
    }
    c->eip = 0x6feea2u; recomp_jump(c, 0x6feea7u); return;
}
__attribute__((noinline)) void fn_006feea7(X86 *RECOMP_CTX c) {
    {   /* 006feea7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006feea8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6feea8u; recomp_jump(c, 0x6feea9u); return;
}
__attribute__((noinline)) void fn_006feea9(X86 *RECOMP_CTX c) {
    {   /* 006feea9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006feeaa RET 0x4 */
}
__attribute__((noinline)) void fn_006feeb0(X86 *RECOMP_CTX c) {
    {   /* 006feeb0 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 006feeb3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feeb4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 006feeb5 MOV ESI,dword ptr [ESP + 0x50] */
    {   /* 006feeb9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006feeba MOV EDI,ECX */
    {   /* 006feebc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 006feebd MOV dword ptr [ESP + 0x10],EDI */
    {   /* 006feec1 CALL 0x6fe3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feec6u);
        recomp_call(c, 0x6fe3c0u);
    }
    c->eip = 0x6feec1u; recomp_jump(c, 0x6feec6u); return;
}
__attribute__((noinline)) void fn_006feec6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48388u);  /* 006feec6 MOV EAX,dword ptr [0xb48388] */
    {   /* 006feecb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feecc CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feed1u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x6feeccu; recomp_jump(c, 0x6feed1u); return;
}
__attribute__((noinline)) void fn_006feed1(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006feed1 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006feed5 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006feed9 ADD ESP,0x4 */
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
    {   /* 006feedc CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 006feede MOV dword ptr [ESP + 0x54],EAX */
    if (c->eflags_cf) { c->eip = 0x6feee2u; recomp_jump(c, 0x6feef2u); return; }  /* 006feee2 JB 0x6feef2 */
    c->eip = 0x6feee2u; recomp_jump(c, 0x6feee4u); return;
}
__attribute__((noinline)) void fn_006feee4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006feee4 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006feee8 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 006feeea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006feeeb MOV ECX,ESI */
    {   /* 006feeed CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feef2u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6feeedu; recomp_jump(c, 0x6feef2u); return;
}
__attribute__((noinline)) void fn_006feef2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x54u);  /* 006feef2 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 006feef6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feef7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006feef8 MOV ECX,ESI */
    {   /* 006feefa CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feeffu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6feefau; recomp_jump(c, 0x6feeffu); return;
}
__attribute__((noinline)) void fn_006feeff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006feeff MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006fef05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fef07u; recomp_jump(c, 0x6ff069u); return; }  /* 006fef07 JE 0x6ff069 */
    c->eip = 0x6fef07u; recomp_jump(c, 0x6fef0du); return;
}
__attribute__((noinline)) void fn_006fef0d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x214u));  /* 006fef0d MOV EBX,dword ptr [EDI + 0x214] */
    {   /* 006fef13 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006fef15 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x58u), (uint32_t)(0x0u));  /* 006fef16 MOV dword ptr [ESP + 0x58],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fef1eu; recomp_jump(c, 0x6fefc0u); return; }  /* 006fef1e JE 0x6fefc0 */
    c->eip = 0x6fef1eu; recomp_jump(c, 0x6fef24u); return;
}
__attribute__((noinline)) void fn_006fef24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 006fef24 MOV ECX,dword ptr [ESP + 0x58] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 006fef28 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 006fef2b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fef2c PUSH 0xa3ac64 */
        uint32_t v_ = 0xa3ac64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x8u);  /* 006fef31 LEA EAX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32(c->r[3]);  /* 006fef34 MOV EBX,dword ptr [EBX] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 006fef36 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 006fef3a PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fef3c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fef3d CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fef42u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x6fef3du; recomp_jump(c, 0x6fef42u); return;
}
__attribute__((noinline)) void fn_006fef42(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x24u);  /* 006fef42 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 006fef46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fef47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fef48 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fef4du);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x6fef48u; recomp_jump(c, 0x6fef4du); return;
}
__attribute__((noinline)) void fn_006fef4d(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fef4d MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006fef51 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 006fef55 ADD ESP,0x18 */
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
    {   /* 006fef58 CMP EDI,ECX */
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
    c->r[5] = c->r[0];  /* 006fef5a MOV EBP,EAX */
    if (c->eflags_cf) { c->eip = 0x6fef5cu; recomp_jump(c, 0x6fef6cu); return; }  /* 006fef5c JB 0x6fef6c */
    c->eip = 0x6fef5cu; recomp_jump(c, 0x6fef5eu); return;
}
__attribute__((noinline)) void fn_006fef5e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006fef5e MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 006fef62 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 006fef64 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006fef65 MOV ECX,ESI */
    {   /* 006fef67 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fef6cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6fef67u; recomp_jump(c, 0x6fef6cu); return;
}
__attribute__((noinline)) void fn_006fef6c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006fef6c MOVZX EAX,word ptr [ESI + 0xa] */
    {   /* 006fef70 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6fef72u; recomp_jump(c, 0x6fef85u); return; }  /* 006fef72 JB 0x6fef85 */
    c->eip = 0x6fef72u; recomp_jump(c, 0x6fef74u); return;
}
__attribute__((noinline)) void fn_006fef74(X86 *RECOMP_CTX c) {
    {   /* 006fef74 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0x1u);  /* 006fef76 LEA ECX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 006fef79 MOV word ptr [ESI + 0xa],CX */
    if (c->eflags_zf) { c->eip = 0x6fef7du; recomp_jump(c, 0x6fefa5u); return; }  /* 006fef7d JE 0x6fefa5 */
    c->eip = 0x6fef7du; recomp_jump(c, 0x6fef7fu); return;
}
__attribute__((noinline)) void fn_006fef7f(X86 *RECOMP_CTX c) {
    {   /* 006fef7f INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x6fef83u; recomp_jump(c, 0x6fefa5u); return;  /* 006fef83 JMP 0x6fefa5 */
}
__attribute__((noinline)) void fn_006fef85(X86 *RECOMP_CTX c) {
    {   /* 006fef85 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fef87u; recomp_jump(c, 0x6fef98u); return; }  /* 006fef87 JE 0x6fef98 */
    c->eip = 0x6fef87u; recomp_jump(c, 0x6fef89u); return;
}
__attribute__((noinline)) void fn_006fef89(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 006fef89 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 006fef8c CMP dword ptr [EDX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[2] + c->r[7] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x6fef90u; recomp_jump(c, 0x6fefa5u); return; }  /* 006fef90 JNE 0x6fefa5 */
    c->eip = 0x6fef90u; recomp_jump(c, 0x6fef92u); return;
}
__attribute__((noinline)) void fn_006fef92(X86 *RECOMP_CTX c) {
    {   /* 006fef92 INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x6fef96u; recomp_jump(c, 0x6fefa5u); return;  /* 006fef96 JMP 0x6fefa5 */
}
__attribute__((noinline)) void fn_006fef98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006fef98 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 006fef9b CMP dword ptr [EAX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[7] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x6fef9fu; recomp_jump(c, 0x6fefa5u); return; }  /* 006fef9f JE 0x6fefa5 */
    c->eip = 0x6fef9fu; recomp_jump(c, 0x6fefa1u); return;
}
__attribute__((noinline)) void fn_006fefa1(X86 *RECOMP_CTX c) {
    {   /* 006fefa1 DEC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6fefa1u; recomp_jump(c, 0x6fefa5u); return;
}
__attribute__((noinline)) void fn_006fefa5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006fefa5 MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[1] + c->r[7] * 4u), (uint32_t)(c->r[5]));  /* 006fefa8 MOV dword ptr [ECX + EDI*0x4],EBP */
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 006fefab MOV ECX,dword ptr [ESP + 0x58] */
    {   /* 006fefaf INC ECX */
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
    {   /* 006fefb0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 006fefb2 MOV dword ptr [ESP + 0x58],ECX */
    if (!c->eflags_zf) { c->eip = 0x6fefb6u; recomp_jump(c, 0x6fef24u); return; }  /* 006fefb6 JNE 0x6fef24 */
    c->eip = 0x6fefb6u; recomp_jump(c, 0x6fefbcu); return;
}
__attribute__((noinline)) void fn_006fefbc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006fefbc MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x6fefbcu; recomp_jump(c, 0x6fefc0u); return;
}
__attribute__((noinline)) void fn_006fefc0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x224u));  /* 006fefc0 MOV EBX,dword ptr [EDI + 0x224] */
    {   /* 006fefc6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fefc8u; recomp_jump(c, 0x6ff068u); return; }  /* 006fefc8 JE 0x6ff068 */
    c->eip = 0x6fefc8u; recomp_jump(c, 0x6fefceu); return;
}
__attribute__((noinline)) void fn_006fefce(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 006fefce MOV EDI,EDI */
    c->eip = 0x6fefceu; recomp_jump(c, 0x6fefd0u); return;
}
__attribute__((noinline)) void fn_006fefd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 006fefd0 MOV EDX,dword ptr [ESP + 0x58] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 006fefd4 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 006fefd7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x8u);  /* 006fefd8 LEA EAX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32(c->r[3]);  /* 006fefdb MOV EBX,dword ptr [EBX] */
    {   /* 006fefdd PUSH 0xa3ac50 */
        uint32_t v_ = 0xa3ac50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 006fefe2 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 006fefe6 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fefe8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fefe9 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fefeeu);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x6fefe9u; recomp_jump(c, 0x6fefeeu); return;
}
__attribute__((noinline)) void fn_006fefee(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 006fefee LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006feff2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feff3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006feff4 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6feff9u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x6feff4u; recomp_jump(c, 0x6feff9u); return;
}
__attribute__((noinline)) void fn_006feff9(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006feff9 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 006feffd MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 006ff001 ADD ESP,0x18 */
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
    {   /* 006ff004 CMP EDI,EDX */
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
    c->r[5] = c->r[0];  /* 006ff006 MOV EBP,EAX */
    if (c->eflags_cf) { c->eip = 0x6ff008u; recomp_jump(c, 0x6ff018u); return; }  /* 006ff008 JB 0x6ff018 */
    c->eip = 0x6ff008u; recomp_jump(c, 0x6ff00au); return;
}
__attribute__((noinline)) void fn_006ff00a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 006ff00a MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 006ff00e ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 006ff010 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff011 MOV ECX,ESI */
    {   /* 006ff013 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff018u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x6ff013u; recomp_jump(c, 0x6ff018u); return;
}
__attribute__((noinline)) void fn_006ff018(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 006ff018 MOVZX ECX,word ptr [ESI + 0xa] */
    {   /* 006ff01c CMP EDI,ECX */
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
    if (c->eflags_cf) { c->eip = 0x6ff01eu; recomp_jump(c, 0x6ff031u); return; }  /* 006ff01e JB 0x6ff031 */
    c->eip = 0x6ff01eu; recomp_jump(c, 0x6ff020u); return;
}
__attribute__((noinline)) void fn_006ff020(X86 *RECOMP_CTX c) {
    {   /* 006ff020 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[7] + 0x1u);  /* 006ff022 LEA EDX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 006ff025 MOV word ptr [ESI + 0xa],DX */
    if (c->eflags_zf) { c->eip = 0x6ff029u; recomp_jump(c, 0x6ff051u); return; }  /* 006ff029 JE 0x6ff051 */
    c->eip = 0x6ff029u; recomp_jump(c, 0x6ff02bu); return;
}
__attribute__((noinline)) void fn_006ff02b(X86 *RECOMP_CTX c) {
    {   /* 006ff02b INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x6ff02fu; recomp_jump(c, 0x6ff051u); return;  /* 006ff02f JMP 0x6ff051 */
}
__attribute__((noinline)) void fn_006ff031(X86 *RECOMP_CTX c) {
    {   /* 006ff031 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff033u; recomp_jump(c, 0x6ff044u); return; }  /* 006ff033 JE 0x6ff044 */
    c->eip = 0x6ff033u; recomp_jump(c, 0x6ff035u); return;
}
__attribute__((noinline)) void fn_006ff035(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006ff035 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 006ff038 CMP dword ptr [EAX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[7] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x6ff03cu; recomp_jump(c, 0x6ff051u); return; }  /* 006ff03c JNE 0x6ff051 */
    c->eip = 0x6ff03cu; recomp_jump(c, 0x6ff03eu); return;
}
__attribute__((noinline)) void fn_006ff03e(X86 *RECOMP_CTX c) {
    {   /* 006ff03e INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x6ff042u; recomp_jump(c, 0x6ff051u); return;  /* 006ff042 JMP 0x6ff051 */
}
__attribute__((noinline)) void fn_006ff044(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006ff044 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 006ff047 CMP dword ptr [ECX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[7] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x6ff04bu; recomp_jump(c, 0x6ff051u); return; }  /* 006ff04b JE 0x6ff051 */
    c->eip = 0x6ff04bu; recomp_jump(c, 0x6ff04du); return;
}
__attribute__((noinline)) void fn_006ff04d(X86 *RECOMP_CTX c) {
    {   /* 006ff04d DEC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ff04du; recomp_jump(c, 0x6ff051u); return;
}
__attribute__((noinline)) void fn_006ff051(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 006ff051 MOV ECX,dword ptr [ESP + 0x58] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 006ff055 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 006ff058 INC ECX */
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
    {   /* 006ff059 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[2] + c->r[7] * 4u), (uint32_t)(c->r[5]));  /* 006ff05b MOV dword ptr [EDX + EDI*0x4],EBP */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 006ff05e MOV dword ptr [ESP + 0x58],ECX */
    if (!c->eflags_zf) { c->eip = 0x6ff062u; recomp_jump(c, 0x6fefd0u); return; }  /* 006ff062 JNE 0x6fefd0 */
    c->eip = 0x6ff062u; recomp_jump(c, 0x6ff068u); return;
}
__attribute__((noinline)) void fn_006ff068(X86 *RECOMP_CTX c) {
    {   /* 006ff068 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6ff068u; recomp_jump(c, 0x6ff069u); return;
}
__attribute__((noinline)) void fn_006ff069(X86 *RECOMP_CTX c) {
    {   /* 006ff069 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff06a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ff06b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ff06c ADD ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff06f RET 0x4 */
}
__attribute__((noinline)) void fn_006ff080(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff080 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff086 FCHS */
    {   /* 006ff088 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff08a FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff090 FCHS */
    {   /* 006ff092 FSTP float ptr [ECX + 0x10] */
        wrf32((c->r[1] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff095 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff09b FCHS */
    {   /* 006ff09d FSTP float ptr [ECX + 0x1c] */
        wrf32((c->r[1] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ff0a0 RET */
}
__attribute__((noinline)) void fn_006ff0b0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0b0 FLD float ptr [0xa3a9dc] */
    {   /* 006ff0b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, -(ST(c, 0)));  /* 006ff0b7 FCHS */
    {   /* 006ff0b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff0ba FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (c->r[1] + 0x44u);  /* 006ff0bc LEA EDI,dword ptr [ECX + 0x44] */
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0bf FLD float ptr [0xa3a9dc] */
    c->r[6] = 0xad0b10u;  /* 006ff0c5 MOV ESI,0xad0b10 */
    fset(c, 0, -(ST(c, 0)));  /* 006ff0ca FCHS */
    {   /* 006ff0cc FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0cf FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff0d5 FCHS */
    {   /* 006ff0d7 FSTP float ptr [ECX + 0x14] */
        wrf32((c->r[1] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0da FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff0e0 FCHS */
    {   /* 006ff0e2 FSTP float ptr [ECX + 0x20] */
        wrf32((c->r[1] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0e5 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff0eb FCHS */
    {   /* 006ff0ed FSTP float ptr [ECX + 0x24] */
        wrf32((c->r[1] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0f0 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff0f6 FCHS */
    {   /* 006ff0f8 FSTP float ptr [ECX + 0x34] */
        wrf32((c->r[1] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff0fb FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff101 FCHS */
    {   /* 006ff103 FSTP float ptr [ECX + 0x40] */
        wrf32((c->r[1] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = 0x9u;  /* 006ff106 MOV ECX,0x9 */
    rep_movsd(c);  /* 006ff10b MOVSD.REP */
    {   /* 006ff10d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff10e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ff10f RET */
}
__attribute__((noinline)) void fn_006ff110(X86 *RECOMP_CTX c) {
    {   /* 006ff110 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff112 PUSH 0x9878eb */
        uint32_t v_ = 0x9878ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ff117 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ff11d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ff11e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ff125 SUB ESP,0x34 */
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
    {   /* 006ff128 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x30u));  /* 006ff129 MOV ESI,dword ptr [ECX + 0x30] */
    {   /* 006ff12c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x118u);  /* 006ff12d LEA EAX,dword ptr [ESI + 0x118] */
    {   /* 006ff133 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006ff134 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006ff138 CALL 0x7248c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff13du);
        recomp_call(c, 0x7248c0u);
    }
    c->eip = 0x6ff138u; recomp_jump(c, 0x6ff13du); return;
}
__attribute__((noinline)) void fn_006ff13d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x148u)));  /* 006ff13d FLD float ptr [ESI + 0x148] */
    {   /* 006ff143 ADD ESI,0x13c */
        uint32_t a_ = c->r[6], b_ = 0x13cu;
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
    {   /* 006ff149 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[6]);  /* 006ff14d MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 006ff14f MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006ff152 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 006ff155 MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006ff159 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 006ff15d MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006ff161 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ff165 MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006ff169 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 006ff16d MOV dword ptr [ESP + 0x28],ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006ff171 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 006ff175 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006ff177 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006ff17b MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 006ff17f MOV dword ptr [ESP + 0x38],ECX */
    {   /* 006ff183 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff188u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ff183u; recomp_jump(c, 0x6ff188u); return;
}
__attribute__((noinline)) void fn_006ff188(X86 *RECOMP_CTX c) {
    {   /* 006ff188 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 006ff18b MOV dword ptr [ESP + 0x8],EAX */
    {   /* 006ff18f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 006ff191 MOV dword ptr [ESP + 0x44],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ff199u; recomp_jump(c, 0x6ff1c5u); return; }  /* 006ff199 JE 0x6ff1c5 */
    c->eip = 0x6ff199u; recomp_jump(c, 0x6ff19bu); return;
}
__attribute__((noinline)) void fn_006ff19b(X86 *RECOMP_CTX c) {
    {   /* 006ff19b SUB ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    c->r[7] = c->r[4];  /* 006ff19e MOV EDI,ESP */
    c->r[1] = 0x8u;  /* 006ff1a0 MOV ECX,0x8 */
    c->r[6] = (c->r[4] + 0x3cu);  /* 006ff1a5 LEA ESI,dword ptr [ESP + 0x3c] */
    rep_movsd(c);  /* 006ff1a9 MOVSD.REP */
    c->r[1] = c->r[0];  /* 006ff1ab MOV ECX,EAX */
    {   /* 006ff1ad CALL 0x776010 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff1b2u);
        recomp_call(c, 0x776010u);
    }
    c->eip = 0x6ff1adu; recomp_jump(c, 0x6ff1b2u); return;
}
__attribute__((noinline)) void fn_006ff1b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 006ff1b2 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff1b6 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff1bd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff1be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ff1bf ADD ESP,0x40 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff1c2 RET 0x4 */
}
__attribute__((noinline)) void fn_006ff1c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 006ff1c5 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 006ff1c9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff1ca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff1cc MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff1d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ff1d4 ADD ESP,0x40 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff1d7 RET 0x4 */
}
__attribute__((noinline)) void fn_006ff1e0(X86 *RECOMP_CTX c) {
    {   /* 006ff1e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 006ff1e1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 006ff1e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff1e6 CALL 0x727850 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff1ebu);
        recomp_call(c, 0x727850u);
    }
    c->eip = 0x6ff1e6u; recomp_jump(c, 0x6ff1ebu); return;
}
__attribute__((noinline)) void fn_006ff1eb(X86 *RECOMP_CTX c) {
    {   /* 006ff1eb CMP dword ptr [ESI + 0xd8],0xa010068 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa010068u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6ff1f5u; recomp_jump(c, 0x6ff1feu); return; }  /* 006ff1f5 JAE 0x6ff1fe */
    c->eip = 0x6ff1f5u; recomp_jump(c, 0x6ff1f7u); return;
}
__attribute__((noinline)) void fn_006ff1f7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006ff1f7 MOV ECX,ESI */
    {   /* 006ff1f9 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff1feu);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x6ff1f9u; recomp_jump(c, 0x6ff1feu); return;
}
__attribute__((noinline)) void fn_006ff1fe(X86 *RECOMP_CTX c) {
    {   /* 006ff1fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff1ff RET 0x4 */
}
__attribute__((noinline)) void fn_006ff210(X86 *RECOMP_CTX c) {
    c->eip = 0x6ff210u; recomp_jump(c, 0x7278b0u); return;  /* 006ff210 JMP 0x7278b0 */
}
__attribute__((noinline)) void fn_006ff220(X86 *RECOMP_CTX c) {
    c->eip = 0x6ff220u; recomp_jump(c, 0x7278e0u); return;  /* 006ff220 JMP 0x7278e0 */
}
__attribute__((noinline)) void fn_006ff250(X86 *RECOMP_CTX c) {
    {   /* 006ff250 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006ff251 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006ff255 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff256 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006ff257 MOV EDI,ECX */
    c->r[6] = rd32(c->r[7]);  /* 006ff259 MOV ESI,dword ptr [EDI] */
    {   /* 006ff25b CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6ff25du; recomp_jump(c, 0x6ff28du); return; }  /* 006ff25d JE 0x6ff28d */
    c->eip = 0x6ff25du; recomp_jump(c, 0x6ff25fu); return;
}
__attribute__((noinline)) void fn_006ff25f(X86 *RECOMP_CTX c) {
    {   /* 006ff25f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff261u; recomp_jump(c, 0x6ff27du); return; }  /* 006ff261 JE 0x6ff27d */
    c->eip = 0x6ff261u; recomp_jump(c, 0x6ff263u); return;
}
__attribute__((noinline)) void fn_006ff263(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006ff263 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006ff266 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff267 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff26du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff267u; recomp_jump(c, 0x6ff26du); return;
}
__attribute__((noinline)) void fn_006ff26d(X86 *RECOMP_CTX c) {
    {   /* 006ff26d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ff26fu; recomp_jump(c, 0x6ff27du); return; }  /* 006ff26f JNE 0x6ff27d */
    c->eip = 0x6ff26fu; recomp_jump(c, 0x6ff271u); return;
}
__attribute__((noinline)) void fn_006ff271(X86 *RECOMP_CTX c) {
    {   /* 006ff271 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff273u; recomp_jump(c, 0x6ff27du); return; }  /* 006ff273 JE 0x6ff27d */
    c->eip = 0x6ff273u; recomp_jump(c, 0x6ff275u); return;
}
__attribute__((noinline)) void fn_006ff275(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006ff275 MOV EDX,dword ptr [ESI] */
    {   /* 006ff277 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff279 MOV ECX,ESI */
    {   /* 006ff27b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff27du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff27bu; recomp_jump(c, 0x6ff27du); return;
}
__attribute__((noinline)) void fn_006ff27d(X86 *RECOMP_CTX c) {
    {   /* 006ff27d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 006ff27f MOV dword ptr [EDI],EBX */
    if (c->eflags_zf) { c->eip = 0x6ff281u; recomp_jump(c, 0x6ff28du); return; }  /* 006ff281 JE 0x6ff28d */
    c->eip = 0x6ff281u; recomp_jump(c, 0x6ff283u); return;
}
__attribute__((noinline)) void fn_006ff283(X86 *RECOMP_CTX c) {
    {   /* 006ff283 ADD EBX,0x4 */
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
    {   /* 006ff286 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff287 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff28du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff287u; recomp_jump(c, 0x6ff28du); return;
}
__attribute__((noinline)) void fn_006ff28d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006ff28d MOV EAX,EDI */
    {   /* 006ff28f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff290 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ff291 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff292 RET 0x4 */
}
__attribute__((noinline)) void fn_006ff2a0(X86 *RECOMP_CTX c) {
    {   /* 006ff2a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ff2a1 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 006ff2a3 MOV AL,byte ptr [ESI + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x3u)) & 0xffu);  /* 006ff2a6 SHR AL,0x3 */
    {   /* 006ff2a9 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff2abu; recomp_jump(c, 0x6ff2eeu); return; }  /* 006ff2ab JE 0x6ff2ee */
    c->eip = 0x6ff2abu; recomp_jump(c, 0x6ff2adu); return;
}
__attribute__((noinline)) void fn_006ff2ad(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006ff2ad FLD float ptr [ESP + 0x8] */
    fpush(c, (double)rdf32((c->r[6] + 0x20u)));  /* 006ff2b1 FLD float ptr [ESI + 0x20] */
    {   /* 006ff2b4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ff2b6 FNSTSW AX */
    {   /* 006ff2b8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ff2bbu; recomp_jump(c, 0x6ff2c4u); return; }  /* 006ff2bb JP 0x6ff2c4 */
    c->eip = 0x6ff2bbu; recomp_jump(c, 0x6ff2bdu); return;
}
__attribute__((noinline)) void fn_006ff2bd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x38u))) & 0xffu);  /* 006ff2bd MOV AL,byte ptr [ESI + 0x38] */
    {   /* 006ff2c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff2c2u; recomp_jump(c, 0x6ff2eeu); return; }  /* 006ff2c2 JE 0x6ff2ee */
    c->eip = 0x6ff2c2u; recomp_jump(c, 0x6ff2c4u); return;
}
__attribute__((noinline)) void fn_006ff2c4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x2cu))) & 0xffu);  /* 006ff2c4 MOV AL,byte ptr [ESI + 0x2c] */
    {   /* 006ff2c7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff2c9u; recomp_jump(c, 0x6ff2f7u); return; }  /* 006ff2c9 JE 0x6ff2f7 */
    c->eip = 0x6ff2c9u; recomp_jump(c, 0x6ff2cbu); return;
}
__attribute__((noinline)) void fn_006ff2cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ff2cb MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 006ff2cf MOV EDX,dword ptr [ESI] */
    {   /* 006ff2d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff2d2 MOV ECX,ESI */
    {   /* 006ff2d4 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ff2d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff2d4u; recomp_jump(c, 0x6ff2d7u); return;
}
__attribute__((noinline)) void fn_006ff2d7(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 006ff2d7 FLD ST0 */
    fpush(c, (double)rdf32((c->r[6] + 0x28u)));  /* 006ff2d9 FLD float ptr [ESI + 0x28] */
    {   /* 006ff2dc FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ff2de FNSTSW AX */
    {   /* 006ff2e0 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ff2e3u; recomp_jump(c, 0x6ff2f4u); return; }  /* 006ff2e3 JP 0x6ff2f4 */
    c->eip = 0x6ff2e3u; recomp_jump(c, 0x6ff2e5u); return;
}
__attribute__((noinline)) void fn_006ff2e5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x38u))) & 0xffu);  /* 006ff2e5 MOV AL,byte ptr [ESI + 0x38] */
    {   /* 006ff2e8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ff2eau; recomp_jump(c, 0x6ff2f4u); return; }  /* 006ff2ea JNE 0x6ff2f4 */
    c->eip = 0x6ff2eau; recomp_jump(c, 0x6ff2ecu); return;
}
__attribute__((noinline)) void fn_006ff2ec(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006ff2ec FSTP ST0 */
    c->eip = 0x6ff2ecu; recomp_jump(c, 0x6ff2eeu); return;
}
__attribute__((noinline)) void fn_006ff2ee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006ff2ee MOV AL,0x1 */
    {   /* 006ff2f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff2f1 RET 0x4 */
}
__attribute__((noinline)) void fn_006ff2f4(X86 *RECOMP_CTX c) {
    {   /* 006ff2f4 FSTP float ptr [ESI + 0x28] */
        wrf32((c->r[6] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x6ff2f4u; recomp_jump(c, 0x6ff2f7u); return;
}
__attribute__((noinline)) void fn_006ff2f7(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x38u), (uint8_t)(0x0u));  /* 006ff2f7 MOV byte ptr [ESI + 0x38],0x0 */
    {   /* 006ff2fb XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ff2fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff2fe RET 0x4 */
}
__attribute__((noinline)) void fn_006ff310(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad0ba4u);  /* 006ff310 MOV EDX,dword ptr [0xad0ba4] */
    {   /* 006ff316 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ff317 MOV ESI,ECX */
    c->r[0] = (c->r[6] + 0x4u);  /* 006ff319 LEA EAX,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[0];  /* 006ff31c MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ff31e MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xad0ba8u);  /* 006ff320 MOV EDX,dword ptr [0xad0ba8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ff326 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xad0bacu);  /* 006ff329 MOV EDX,dword ptr [0xad0bac] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ff32f MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(0xb48974u);  /* 006ff332 MOV EDX,dword ptr [0xb48974] */
    c->r[1] = (c->r[0] + 0xcu);  /* 006ff338 LEA ECX,dword ptr [EAX + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ff33b MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb48978u);  /* 006ff33d MOV EDX,dword ptr [0xb48978] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ff343 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb4897cu);  /* 006ff346 MOV EDX,dword ptr [0xb4897c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ff34c MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(0xb48980u);  /* 006ff34f MOV EDX,dword ptr [0xb48980] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 006ff355 MOV dword ptr [ECX + 0xc],EDX */
    c->r[1] = rd32(0xa3d870u);  /* 006ff358 MOV ECX,dword ptr [0xa3d870] */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[1]));  /* 006ff35e MOV dword ptr [EAX + 0x1c],ECX */
    c->r[1] = rd32(0xad0ba4u);  /* 006ff361 MOV ECX,dword ptr [0xad0ba4] */
    c->r[0] = (c->r[6] + 0x24u);  /* 006ff367 LEA EAX,dword ptr [ESI + 0x24] */
    c->r[2] = c->r[0];  /* 006ff36a MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006ff36c MOV dword ptr [EDX],ECX */
    c->r[1] = rd32(0xad0ba8u);  /* 006ff36e MOV ECX,dword ptr [0xad0ba8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006ff374 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32(0xad0bacu);  /* 006ff377 MOV ECX,dword ptr [0xad0bac] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006ff37d MOV dword ptr [EDX + 0x8],ECX */
    c->r[1] = rd32(0xb48974u);  /* 006ff380 MOV ECX,dword ptr [0xb48974] */
    c->r[2] = (c->r[0] + 0xcu);  /* 006ff386 LEA EDX,dword ptr [EAX + 0xc] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006ff389 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32(0xb48978u);  /* 006ff38b MOV ECX,dword ptr [0xb48978] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006ff391 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32(0xb4897cu);  /* 006ff394 MOV ECX,dword ptr [0xb4897c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006ff39a MOV dword ptr [EDX + 0x8],ECX */
    c->r[1] = rd32(0xb48980u);  /* 006ff39d MOV ECX,dword ptr [0xb48980] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 006ff3a3 MOV dword ptr [EDX + 0xc],ECX */
    c->r[2] = rd32(0xa3d870u);  /* 006ff3a6 MOV EDX,dword ptr [0xa3d870] */
    c->r[1] = c->r[6];  /* 006ff3ac MOV ECX,ESI */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[2]));  /* 006ff3ae MOV dword ptr [EAX + 0x1c],EDX */
    {   /* 006ff3b1 CALL 0x6ff0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff3b6u);
        recomp_call(c, 0x6ff0b0u);
    }
    c->eip = 0x6ff3b1u; recomp_jump(c, 0x6ff3b6u); return;
}
__attribute__((noinline)) void fn_006ff3b6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006ff3b6 MOV EAX,ESI */
    {   /* 006ff3b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ff3b9 RET */
}
__attribute__((noinline)) void fn_006ff3c0(X86 *RECOMP_CTX c) {
    {   /* 006ff3c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff3c2 PUSH 0x987913 */
        uint32_t v_ = 0x987913u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ff3c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ff3cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ff3ce MOV dword ptr FS:[0x0],ESP */
    {   /* 006ff3d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006ff3d6 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 006ff3da MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 006ff3de PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ff3df MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006ff3e1 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006ff3e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff3e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff3e7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff3e8 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006ff3ea MOV dword ptr [ESP + 0x10],ESI */
    {   /* 006ff3ee CALL 0x726440 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff3f3u);
        recomp_call(c, 0x726440u);
    }
    c->eip = 0x6ff3eeu; recomp_jump(c, 0x6ff3f3u); return;
}
__attribute__((noinline)) void fn_006ff3f3(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3ac88u));  /* 006ff3f3 MOV dword ptr [ESI],0xa3ac88 */
    c->r[2] = rd32(0xad0ba4u);  /* 006ff3f9 MOV EDX,dword ptr [0xad0ba4] */
    c->r[0] = (c->r[6] + 0x30u);  /* 006ff3ff LEA EAX,dword ptr [ESI + 0x30] */
    c->r[1] = c->r[0];  /* 006ff402 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ff404 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xad0ba8u);  /* 006ff406 MOV EDX,dword ptr [0xad0ba8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ff40c MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xad0bacu);  /* 006ff40f MOV EDX,dword ptr [0xad0bac] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ff415 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(0xb48974u);  /* 006ff418 MOV EDX,dword ptr [0xb48974] */
    c->r[1] = (c->r[0] + 0xcu);  /* 006ff41e LEA ECX,dword ptr [EAX + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ff421 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb48978u);  /* 006ff423 MOV EDX,dword ptr [0xb48978] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ff429 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb4897cu);  /* 006ff42c MOV EDX,dword ptr [0xb4897c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ff432 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(0xb48980u);  /* 006ff435 MOV EDX,dword ptr [0xb48980] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 006ff43b MOV dword ptr [ECX + 0xc],EDX */
    c->r[1] = rd32(0xa3d870u);  /* 006ff43e MOV ECX,dword ptr [0xa3d870] */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[1]));  /* 006ff444 MOV dword ptr [EAX + 0x1c],ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xdu))) & 0xffu);  /* 006ff447 MOV AL,byte ptr [ESI + 0xd] */
    {   /* 006ff44a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 006ff44c MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[6] + 0x50u), (uint32_t)(0x0u));  /* 006ff454 MOV dword ptr [ESI + 0x50],0x0 */
    wr8((c->r[6] + 0x54u), (uint8_t)(0x0u));  /* 006ff45b MOV byte ptr [ESI + 0x54],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ff45fu; recomp_jump(c, 0x6ff49au); return; }  /* 006ff45f JBE 0x6ff49a */
    c->eip = 0x6ff45fu; recomp_jump(c, 0x6ff461u); return;
}
__attribute__((noinline)) void fn_006ff461(X86 *RECOMP_CTX c) {
    {   /* 006ff461 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (uint32_t)((uint8_t)c->r[0]);  /* 006ff462 MOVZX EBP,AL */
    c->r[2] = c->r[5];  /* 006ff465 MOV EDX,EBP */
    c->r[2] = imul2_32_f(c, c->r[2], 0x68u);  /* 006ff467 IMUL EDX,EDX,0x68 */
    {   /* 006ff46a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff46b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff46c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff471u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ff46cu; recomp_jump(c, 0x6ff471u); return;
}
__attribute__((noinline)) void fn_006ff471(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006ff471 MOV EDI,EAX */
    {   /* 006ff473 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 006ff476 MOV dword ptr [ESP + 0x28],EDI */
    {   /* 006ff47a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 006ff47c MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x6ff481u; recomp_jump(c, 0x6ff493u); return; }  /* 006ff481 JE 0x6ff493 */
    c->eip = 0x6ff481u; recomp_jump(c, 0x6ff483u); return;
}
__attribute__((noinline)) void fn_006ff483(X86 *RECOMP_CTX c) {
    {   /* 006ff483 PUSH 0x6ff310 */
        uint32_t v_ = 0x6ff310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff488 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff489 PUSH 0x68 */
        uint32_t v_ = 0x68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff48b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff48c CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff491u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x6ff48cu; recomp_jump(c, 0x6ff491u); return;
}
__attribute__((noinline)) void fn_006ff491(X86 *RECOMP_CTX c) {
    c->eip = 0x6ff491u; recomp_jump(c, 0x6ff495u); return;  /* 006ff491 JMP 0x6ff495 */
}
__attribute__((noinline)) void fn_006ff493(X86 *RECOMP_CTX c) {
    {   /* 006ff493 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ff493u; recomp_jump(c, 0x6ff495u); return;
}
__attribute__((noinline)) void fn_006ff495(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[7]));  /* 006ff495 MOV dword ptr [ESI + 0x50],EDI */
    {   /* 006ff498 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff499 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6ff499u; recomp_jump(c, 0x6ff49au); return;
}
__attribute__((noinline)) void fn_006ff49a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ff49a MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 006ff49e MOV EAX,ESI */
    {   /* 006ff4a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff4a1 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff4a8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006ff4ab RET 0xc */
}
__attribute__((noinline)) void fn_006ff4b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48b1cu;  /* 006ff4b0 MOV EAX,0xb48b1c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ff4b5 RET */
}
__attribute__((noinline)) void fn_006ff4c0(X86 *RECOMP_CTX c) {
    {   /* 006ff4c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ff4c1 MOV ESI,ECX */
    {   /* 006ff4c3 CALL 0x727ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff4c8u);
        recomp_call(c, 0x727ab0u);
    }
    c->eip = 0x6ff4c3u; recomp_jump(c, 0x6ff4c8u); return;
}
__attribute__((noinline)) void fn_006ff4c8(X86 *RECOMP_CTX c) {
    {   /* 006ff4c8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff4cdu; recomp_jump(c, 0x6ff4d8u); return; }  /* 006ff4cd JE 0x6ff4d8 */
    c->eip = 0x6ff4cdu; recomp_jump(c, 0x6ff4cfu); return;
}
__attribute__((noinline)) void fn_006ff4cf(X86 *RECOMP_CTX c) {
    {   /* 006ff4cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff4d0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff4d5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6ff4d0u; recomp_jump(c, 0x6ff4d5u); return;
}
__attribute__((noinline)) void fn_006ff4d5(X86 *RECOMP_CTX c) {
    {   /* 006ff4d5 ADD ESP,0x4 */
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
    c->eip = 0x6ff4d5u; recomp_jump(c, 0x6ff4d8u); return;
}
__attribute__((noinline)) void fn_006ff4d8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006ff4d8 MOV EAX,ESI */
    {   /* 006ff4da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff4db RET 0x4 */
}
__attribute__((noinline)) void fn_006ff600(X86 *RECOMP_CTX c) {
    {   /* 006ff600 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff602 PUSH 0x987928 */
        uint32_t v_ = 0x987928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ff607 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ff60d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ff60e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ff615 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff616 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff617 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006ff618 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 006ff61a MOV dword ptr [ESP + 0x8],EDI */
    c->r[6] = rd32((c->r[7] + 0x3cu));  /* 006ff61e MOV ESI,dword ptr [EDI + 0x3c] */
    {   /* 006ff621 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 006ff623 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ff62bu; recomp_jump(c, 0x6ff647u); return; }  /* 006ff62b JE 0x6ff647 */
    c->eip = 0x6ff62bu; recomp_jump(c, 0x6ff62du); return;
}
__attribute__((noinline)) void fn_006ff62d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006ff62d LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006ff630 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff631 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff637u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff631u; recomp_jump(c, 0x6ff637u); return;
}
__attribute__((noinline)) void fn_006ff637(X86 *RECOMP_CTX c) {
    {   /* 006ff637 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ff639u; recomp_jump(c, 0x6ff647u); return; }  /* 006ff639 JNE 0x6ff647 */
    c->eip = 0x6ff639u; recomp_jump(c, 0x6ff63bu); return;
}
__attribute__((noinline)) void fn_006ff63b(X86 *RECOMP_CTX c) {
    {   /* 006ff63b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff63du; recomp_jump(c, 0x6ff647u); return; }  /* 006ff63d JE 0x6ff647 */
    c->eip = 0x6ff63du; recomp_jump(c, 0x6ff63fu); return;
}
__attribute__((noinline)) void fn_006ff63f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006ff63f MOV EDX,dword ptr [ESI] */
    {   /* 006ff641 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff643 MOV ECX,ESI */
    {   /* 006ff645 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff647u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff645u; recomp_jump(c, 0x6ff647u); return;
}
__attribute__((noinline)) void fn_006ff647(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006ff647 MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 006ff649 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 006ff651 CALL 0x725190 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff656u);
        recomp_call(c, 0x725190u);
    }
    c->eip = 0x6ff651u; recomp_jump(c, 0x6ff656u); return;
}
__attribute__((noinline)) void fn_006ff656(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006ff656 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006ff65a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff65b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff65c MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff663 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ff666 RET */
}
__attribute__((noinline)) void fn_006ff730(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ff730 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ff736 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff738 PUSH 0x987956 */
        uint32_t v_ = 0x987956u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff73d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 006ff73e MOV AL,byte ptr [ESP + 0x18] */
    {   /* 006ff742 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ff744 MOV dword ptr FS:[0x0],ESP */
    if (c->eflags_zf) { c->eip = 0x6ff74bu; recomp_jump(c, 0x6ff78du); return; }  /* 006ff74b JE 0x6ff78d */
    c->eip = 0x6ff74bu; recomp_jump(c, 0x6ff74du); return;
}
__attribute__((noinline)) void fn_006ff74d(X86 *RECOMP_CTX c) {
    {   /* 006ff74d PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff74f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff754u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ff74fu; recomp_jump(c, 0x6ff754u); return;
}
__attribute__((noinline)) void fn_006ff754(X86 *RECOMP_CTX c) {
    {   /* 006ff754 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006ff757 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 006ff75b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 006ff75d MOV dword ptr [ESP + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ff765u; recomp_jump(c, 0x6ff7cdu); return; }  /* 006ff765 JE 0x6ff7cd */
    c->eip = 0x6ff765u; recomp_jump(c, 0x6ff767u); return;
}
__attribute__((noinline)) void fn_006ff767(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006ff767 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006ff76b MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 006ff76f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006ff770 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 006ff774 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff775 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006ff776 MOV ECX,EAX */
    {   /* 006ff778 CALL 0x6ff3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff77du);
        recomp_call(c, 0x6ff3c0u);
    }
    c->eip = 0x6ff778u; recomp_jump(c, 0x6ff77du); return;
}
__attribute__((noinline)) void fn_006ff77d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 006ff77d MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff780 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff787 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 006ff78a RET 0x14 */
}
__attribute__((noinline)) void fn_006ff78d(X86 *RECOMP_CTX c) {
    {   /* 006ff78d PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff78f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff794u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ff78fu; recomp_jump(c, 0x6ff794u); return;
}
__attribute__((noinline)) void fn_006ff794(X86 *RECOMP_CTX c) {
    {   /* 006ff794 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006ff797 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 006ff79b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x1u));  /* 006ff79d MOV dword ptr [ESP + 0x8],0x1 */
    if (c->eflags_zf) { c->eip = 0x6ff7a5u; recomp_jump(c, 0x6ff7cdu); return; }  /* 006ff7a5 JE 0x6ff7cd */
    c->eip = 0x6ff7a5u; recomp_jump(c, 0x6ff7a7u); return;
}
__attribute__((noinline)) void fn_006ff7a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006ff7a7 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006ff7ab MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006ff7af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 006ff7b0 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 006ff7b4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff7b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006ff7b6 MOV ECX,EAX */
    {   /* 006ff7b8 CALL 0x723c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff7bdu);
        recomp_call(c, 0x723c40u);
    }
    c->eip = 0x6ff7b8u; recomp_jump(c, 0x6ff7bdu); return;
}
__attribute__((noinline)) void fn_006ff7bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 006ff7bd MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff7c0 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff7c7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 006ff7ca RET 0x14 */
}
__attribute__((noinline)) void fn_006ff7cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 006ff7cd MOV ECX,dword ptr [ESP] */
    {   /* 006ff7d0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff7d2 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ff7d9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 006ff7dc RET 0x14 */
}
__attribute__((noinline)) void fn_006ff7e0(X86 *RECOMP_CTX c) {
    {   /* 006ff7e0 SUB ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    {   /* 006ff7e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ff7e4 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 006ff7e6 MOV AL,byte ptr [ESI + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x5u)) & 0xffu);  /* 006ff7e9 SHR AL,0x5 */
    {   /* 006ff7ec TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff7eeu; recomp_jump(c, 0x6ff7fbu); return; }  /* 006ff7ee JE 0x6ff7fb */
    c->eip = 0x6ff7eeu; recomp_jump(c, 0x6ff7f0u); return;
}
__attribute__((noinline)) void fn_006ff7f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa3dde0u);  /* 006ff7f0 MOV ECX,dword ptr [0xa3dde0] */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[1]));  /* 006ff7f6 MOV dword ptr [ESI + 0x28],ECX */
    c->eip = 0x6ff7f9u; recomp_jump(c, 0x6ff826u); return;  /* 006ff7f9 JMP 0x6ff826 */
}
__attribute__((noinline)) void fn_006ff7fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 006ff7fb MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 006ff7ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff800 MOV ECX,ESI */
    {   /* 006ff802 CALL 0x6ff2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff807u);
        recomp_call(c, 0x6ff2a0u);
    }
    c->eip = 0x6ff802u; recomp_jump(c, 0x6ff807u); return;
}
__attribute__((noinline)) void fn_006ff807(X86 *RECOMP_CTX c) {
    {   /* 006ff807 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff809u; recomp_jump(c, 0x6ff826u); return; }  /* 006ff809 JE 0x6ff826 */
    c->eip = 0x6ff809u; recomp_jump(c, 0x6ff80bu); return;
}
__attribute__((noinline)) void fn_006ff80b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006ff80b MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006ff80e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff810u; recomp_jump(c, 0x6ff90bu); return; }  /* 006ff810 JE 0x6ff90b */
    c->eip = 0x6ff810u; recomp_jump(c, 0x6ff816u); return;
}
__attribute__((noinline)) void fn_006ff816(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006ff816 MOV EAX,dword ptr [ECX] */
    {   /* 006ff818 CALL dword ptr [EAX + 0x94] */
        uint32_t t_ = rd32((c->r[0] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ff81eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff818u; recomp_jump(c, 0x6ff81eu); return;
}
__attribute__((noinline)) void fn_006ff81e(X86 *RECOMP_CTX c) {
    {   /* 006ff81e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff820u; recomp_jump(c, 0x6ff90bu); return; }  /* 006ff820 JE 0x6ff90b */
    c->eip = 0x6ff820u; recomp_jump(c, 0x6ff826u); return;
}
__attribute__((noinline)) void fn_006ff826(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006ff826 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006ff829 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff82bu; recomp_jump(c, 0x6ff90bu); return; }  /* 006ff82b JE 0x6ff90b */
    c->eip = 0x6ff82bu; recomp_jump(c, 0x6ff831u); return;
}
__attribute__((noinline)) void fn_006ff831(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad0ba8u);  /* 006ff831 MOV EAX,dword ptr [0xad0ba8] */
    c->r[2] = rd32(0xad0ba4u);  /* 006ff836 MOV EDX,dword ptr [0xad0ba4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 006ff83c MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32(0xb48974u);  /* 006ff840 MOV EAX,dword ptr [0xb48974] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006ff845 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32(0xb4897cu);  /* 006ff849 MOV EAX,dword ptr [0xb4897c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006ff84e MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32(0xa3d870u);  /* 006ff852 MOV EAX,dword ptr [0xa3d870] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 006ff857 MOV dword ptr [ESP + 0x4],EDX */
    c->r[2] = rd32(0xad0bacu);  /* 006ff85b MOV EDX,dword ptr [0xad0bac] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 006ff861 MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 006ff865 MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = rd32(0xb48978u);  /* 006ff869 MOV EDX,dword ptr [0xb48978] */
    c->r[0] = (c->r[4] + 0x4u);  /* 006ff86f LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 006ff873 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 006ff874 MOV EAX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 006ff877 MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32(0xb48980u);  /* 006ff87b MOV EDX,dword ptr [0xb48980] */
    {   /* 006ff881 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 006ff882 MOV EAX,dword ptr [ESI + 0x28] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 006ff885 MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32(c->r[1]);  /* 006ff889 MOV EDX,dword ptr [ECX] */
    {   /* 006ff88b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff88c CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6ff88fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff88cu; recomp_jump(c, 0x6ff88fu); return;
}
__attribute__((noinline)) void fn_006ff88f(X86 *RECOMP_CTX c) {
    {   /* 006ff88f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff891u; recomp_jump(c, 0x6ff90bu); return; }  /* 006ff891 JE 0x6ff90b */
    c->eip = 0x6ff891u; recomp_jump(c, 0x6ff893u); return;
}
__attribute__((noinline)) void fn_006ff893(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff893 FLD float ptr [0xa3a9dc] */
    c->r[6] = rd32((c->r[6] + 0x30u));  /* 006ff899 MOV ESI,dword ptr [ESI + 0x30] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff89c FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006ff89e FLD float ptr [ESP + 0x4] */
    {   /* 006ff8a2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ff8a4 FNSTSW AX */
    {   /* 006ff8a6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6ff8a9u; recomp_jump(c, 0x6ff8c5u); return; }  /* 006ff8a9 JNP 0x6ff8c5 */
    c->eip = 0x6ff8a9u; recomp_jump(c, 0x6ff8abu); return;
}
__attribute__((noinline)) void fn_006ff8ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ff8ab MOV EDX,dword ptr [ESP + 0x4] */
    c->r[1] = (c->r[6] + 0x13cu);  /* 006ff8af LEA ECX,dword ptr [ESI + 0x13c] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ff8b5 MOV dword ptr [ECX],EDX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ff8b7 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 006ff8bb MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006ff8be MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ff8c2 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x6ff8c2u; recomp_jump(c, 0x6ff8c5u); return;
}
__attribute__((noinline)) void fn_006ff8c5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff8c5 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff8cb FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006ff8cd FLD float ptr [ESP + 0x14] */
    {   /* 006ff8d1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ff8d3 FNSTSW AX */
    {   /* 006ff8d5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6ff8d8u; recomp_jump(c, 0x6ff8eau); return; }  /* 006ff8d8 JNP 0x6ff8ea */
    c->eip = 0x6ff8d8u; recomp_jump(c, 0x6ff8dau); return;
}
__attribute__((noinline)) void fn_006ff8da(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x118u);  /* 006ff8da LEA EAX,dword ptr [ESI + 0x118] */
    {   /* 006ff8e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006ff8e1 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006ff8e5 CALL 0x475480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff8eau);
        recomp_call(c, 0x475480u);
    }
    c->eip = 0x6ff8e5u; recomp_jump(c, 0x6ff8eau); return;
}
__attribute__((noinline)) void fn_006ff8ea(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006ff8ea FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006ff8f0 FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006ff8f2 FLD float ptr [ESP + 0x20] */
    {   /* 006ff8f6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ff8f8 FNSTSW AX */
    {   /* 006ff8fa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6ff8fdu; recomp_jump(c, 0x6ff90bu); return; }  /* 006ff8fd JNP 0x6ff90b */
    c->eip = 0x6ff8fdu; recomp_jump(c, 0x6ff8ffu); return;
}
__attribute__((noinline)) void fn_006ff8ff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006ff8ff FLD float ptr [ESP + 0x20] */
    fset(c, 0, fabs(ST(c, 0)));  /* 006ff903 FABS */
    {   /* 006ff905 FSTP float ptr [ESI + 0x148] */
        wrf32((c->r[6] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x6ff905u; recomp_jump(c, 0x6ff90bu); return;
}
__attribute__((noinline)) void fn_006ff90b(X86 *RECOMP_CTX c) {
    {   /* 006ff90b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ff90c ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ff90f RET 0x4 */
}
__attribute__((noinline)) void fn_006ff950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ff950 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ff956 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff958 PUSH 0x98796b */
        uint32_t v_ = 0x98796bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff95d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ff95e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ff965 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff966 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 006ff967 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 006ff96b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff96c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006ff96d MOV EBX,ECX */
    {   /* 006ff96f CALL 0x7276e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff974u);
        recomp_call(c, 0x7276e0u);
    }
    c->eip = 0x6ff96fu; recomp_jump(c, 0x6ff974u); return;
}
__attribute__((noinline)) void fn_006ff974(X86 *RECOMP_CTX c) {
    {   /* 006ff974 CMP dword ptr [ESI + 0xd8],0xa010068 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa010068u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6ff97eu; recomp_jump(c, 0x6ff9f7u); return; }  /* 006ff97e JAE 0x6ff9f7 */
    c->eip = 0x6ff97eu; recomp_jump(c, 0x6ff980u); return;
}
__attribute__((noinline)) void fn_006ff980(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006ff980 MOV ECX,ESI */
    {   /* 006ff982 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff987u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x6ff982u; recomp_jump(c, 0x6ff987u); return;
}
__attribute__((noinline)) void fn_006ff987(X86 *RECOMP_CTX c) {
    {   /* 006ff987 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 006ff989 MOV ESI,EAX */
    {   /* 006ff98b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff990u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ff98bu; recomp_jump(c, 0x6ff990u); return;
}
__attribute__((noinline)) void fn_006ff990(X86 *RECOMP_CTX c) {
    {   /* 006ff990 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 006ff993 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 006ff997 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 006ff999 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ff9a1u; recomp_jump(c, 0x6ff9afu); return; }  /* 006ff9a1 JE 0x6ff9af */
    c->eip = 0x6ff9a1u; recomp_jump(c, 0x6ff9a3u); return;
}
__attribute__((noinline)) void fn_006ff9a3(X86 *RECOMP_CTX c) {
    {   /* 006ff9a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006ff9a4 MOV ECX,EAX */
    {   /* 006ff9a6 CALL 0x775f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ff9abu);
        recomp_call(c, 0x775f70u);
    }
    c->eip = 0x6ff9a6u; recomp_jump(c, 0x6ff9abu); return;
}
__attribute__((noinline)) void fn_006ff9ab(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006ff9ab MOV EDI,EAX */
    c->eip = 0x6ff9adu; recomp_jump(c, 0x6ff9b1u); return;  /* 006ff9ad JMP 0x6ff9b1 */
}
__attribute__((noinline)) void fn_006ff9af(X86 *RECOMP_CTX c) {
    {   /* 006ff9af XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ff9afu; recomp_jump(c, 0x6ff9b1u); return;
}
__attribute__((noinline)) void fn_006ff9b1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x3cu));  /* 006ff9b1 MOV ESI,dword ptr [EBX + 0x3c] */
    {   /* 006ff9b4 CMP ESI,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 006ff9b6 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6ff9beu; recomp_jump(c, 0x6ff9efu); return; }  /* 006ff9be JE 0x6ff9ef */
    c->eip = 0x6ff9beu; recomp_jump(c, 0x6ff9c0u); return;
}
__attribute__((noinline)) void fn_006ff9c0(X86 *RECOMP_CTX c) {
    {   /* 006ff9c0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff9c2u; recomp_jump(c, 0x6ff9deu); return; }  /* 006ff9c2 JE 0x6ff9de */
    c->eip = 0x6ff9c2u; recomp_jump(c, 0x6ff9c4u); return;
}
__attribute__((noinline)) void fn_006ff9c4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006ff9c4 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006ff9c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff9c8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff9ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff9c8u; recomp_jump(c, 0x6ff9ceu); return;
}
__attribute__((noinline)) void fn_006ff9ce(X86 *RECOMP_CTX c) {
    {   /* 006ff9ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ff9d0u; recomp_jump(c, 0x6ff9deu); return; }  /* 006ff9d0 JNE 0x6ff9de */
    c->eip = 0x6ff9d0u; recomp_jump(c, 0x6ff9d2u); return;
}
__attribute__((noinline)) void fn_006ff9d2(X86 *RECOMP_CTX c) {
    {   /* 006ff9d2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ff9d4u; recomp_jump(c, 0x6ff9deu); return; }  /* 006ff9d4 JE 0x6ff9de */
    c->eip = 0x6ff9d4u; recomp_jump(c, 0x6ff9d6u); return;
}
__attribute__((noinline)) void fn_006ff9d6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006ff9d6 MOV EDX,dword ptr [ESI] */
    {   /* 006ff9d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ff9da MOV ECX,ESI */
    {   /* 006ff9dc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff9deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff9dcu; recomp_jump(c, 0x6ff9deu); return;
}
__attribute__((noinline)) void fn_006ff9de(X86 *RECOMP_CTX c) {
    {   /* 006ff9de TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x3cu), (uint32_t)(c->r[7]));  /* 006ff9e0 MOV dword ptr [EBX + 0x3c],EDI */
    if (c->eflags_zf) { c->eip = 0x6ff9e3u; recomp_jump(c, 0x6ff9efu); return; }  /* 006ff9e3 JE 0x6ff9ef */
    c->eip = 0x6ff9e3u; recomp_jump(c, 0x6ff9e5u); return;
}
__attribute__((noinline)) void fn_006ff9e5(X86 *RECOMP_CTX c) {
    {   /* 006ff9e5 ADD EDI,0x4 */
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
    {   /* 006ff9e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ff9e9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6ff9efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff9e9u; recomp_jump(c, 0x6ff9efu); return;
}
__attribute__((noinline)) void fn_006ff9ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x3cu));  /* 006ff9ef MOV ECX,dword ptr [EBX + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 006ff9f2 MOV EAX,dword ptr [ECX] */
    {   /* 006ff9f4 CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6ff9f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ff9f4u; recomp_jump(c, 0x6ff9f7u); return;
}
__attribute__((noinline)) void fn_006ff9f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006ff9f7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006ff9fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ff9fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ff9fd MOV dword ptr FS:[0x0],ECX */
    {   /* 006ffa04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ffa05 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ffa08 RET 0x4 */
}
__attribute__((noinline)) void fn_006ffa10(X86 *RECOMP_CTX c) {
    {   /* 006ffa10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ffa11 MOV ESI,ECX */
    {   /* 006ffa13 CALL 0x7276f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffa18u);
        recomp_call(c, 0x7276f0u);
    }
    c->eip = 0x6ffa13u; recomp_jump(c, 0x6ffa18u); return;
}
__attribute__((noinline)) void fn_006ffa18(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3ad38u));  /* 006ffa18 MOV dword ptr [ESI],0xa3ad38 */
    c->r[0] = c->r[6];  /* 006ffa1e MOV EAX,ESI */
    {   /* 006ffa20 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffa21 RET */
}
__attribute__((noinline)) void fn_006ffa30(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48390u;  /* 006ffa30 MOV EAX,0xb48390 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffa35 RET */
}
__attribute__((noinline)) void fn_006ffa40(X86 *RECOMP_CTX c) {
    c->eip = 0x6ffa40u; recomp_jump(c, 0x6ff600u); return;  /* 006ffa40 JMP 0x6ff600 */
}
__attribute__((noinline)) void fn_006ffa50(X86 *RECOMP_CTX c) {
    {   /* 006ffa50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffa52 PUSH 0x98798b */
        uint32_t v_ = 0x98798bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ffa57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ffa5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ffa5e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ffa65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffa66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffa67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffa68 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006ffa6a MOV EDI,ECX */
    {   /* 006ffa6c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffa71u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ffa6cu; recomp_jump(c, 0x6ffa71u); return;
}
__attribute__((noinline)) void fn_006ffa71(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006ffa71 MOV ESI,EAX */
    {   /* 006ffa73 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 006ffa76 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 006ffa7a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 006ffa7c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ffa84u; recomp_jump(c, 0x6ffa95u); return; }  /* 006ffa84 JE 0x6ffa95 */
    c->eip = 0x6ffa84u; recomp_jump(c, 0x6ffa86u); return;
}
__attribute__((noinline)) void fn_006ffa86(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006ffa86 MOV ECX,ESI */
    {   /* 006ffa88 CALL 0x7276f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffa8du);
        recomp_call(c, 0x7276f0u);
    }
    c->eip = 0x6ffa88u; recomp_jump(c, 0x6ffa8du); return;
}
__attribute__((noinline)) void fn_006ffa8d(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3ad38u));  /* 006ffa8d MOV dword ptr [ESI],0xa3ad38 */
    c->eip = 0x6ffa93u; recomp_jump(c, 0x6ffa97u); return;  /* 006ffa93 JMP 0x6ffa97 */
}
__attribute__((noinline)) void fn_006ffa95(X86 *RECOMP_CTX c) {
    {   /* 006ffa95 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ffa95u; recomp_jump(c, 0x6ffa97u); return;
}
__attribute__((noinline)) void fn_006ffa97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006ffa97 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006ffa9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffa9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ffa9d MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006ffa9f MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 006ffaa7 CALL 0x7277d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffaacu);
        recomp_call(c, 0x7277d0u);
    }
    c->eip = 0x6ffaa7u; recomp_jump(c, 0x6ffaacu); return;
}
__attribute__((noinline)) void fn_006ffaac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006ffaac MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006ffab0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 006ffab1 MOV EAX,ESI */
    {   /* 006ffab3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ffab4 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ffabb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ffabe RET 0x4 */
}
__attribute__((noinline)) void fn_006ffad0(X86 *RECOMP_CTX c) {
    {   /* 006ffad0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffad2 PUSH 0x98798b */
        uint32_t v_ = 0x98798bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ffad7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ffadd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ffade MOV dword ptr FS:[0x0],ESP */
    {   /* 006ffae5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffae6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffae7 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffae9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffaeeu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ffae9u; recomp_jump(c, 0x6ffaeeu); return;
}
__attribute__((noinline)) void fn_006ffaee(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006ffaee MOV ESI,EAX */
    {   /* 006ffaf0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006ffaf3 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 006ffaf7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ffaf9 CMP ESI,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006ffafb MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x6ffaffu; recomp_jump(c, 0x6ffb10u); return; }  /* 006ffaff JE 0x6ffb10 */
    c->eip = 0x6ffaffu; recomp_jump(c, 0x6ffb01u); return;
}
__attribute__((noinline)) void fn_006ffb01(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006ffb01 MOV ECX,ESI */
    {   /* 006ffb03 CALL 0x7276f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffb08u);
        recomp_call(c, 0x7276f0u);
    }
    c->eip = 0x6ffb03u; recomp_jump(c, 0x6ffb08u); return;
}
__attribute__((noinline)) void fn_006ffb08(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3ad38u));  /* 006ffb08 MOV dword ptr [ESI],0xa3ad38 */
    c->r[0] = c->r[6];  /* 006ffb0e MOV EAX,ESI */
    c->eip = 0x6ffb0eu; recomp_jump(c, 0x6ffb10u); return;
}
__attribute__((noinline)) void fn_006ffb10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ffb10 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006ffb14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ffb15 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ffb1c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffb1f RET */
}
__attribute__((noinline)) void fn_006ffb70(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 006ffb70 FLD float ptr [ECX] */
    c->r[2] = 0x3f800000u;  /* 006ffb72 MOV EDX,0x3f800000 */
    {   /* 006ffb77 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ffb7d FNSTSW AX */
    {   /* 006ffb7f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ffb82u; recomp_jump(c, 0x6ffb86u); return; }  /* 006ffb82 JNE 0x6ffb86 */
    c->eip = 0x6ffb82u; recomp_jump(c, 0x6ffb84u); return;
}
__attribute__((noinline)) void fn_006ffb84(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ffb84 MOV dword ptr [ECX],EDX */
    c->eip = 0x6ffb84u; recomp_jump(c, 0x6ffb86u); return;
}
__attribute__((noinline)) void fn_006ffb86(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006ffb86 FLD float ptr [ECX + 0x4] */
    {   /* 006ffb89 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ffb8f FNSTSW AX */
    {   /* 006ffb91 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ffb94u; recomp_jump(c, 0x6ffb99u); return; }  /* 006ffb94 JNE 0x6ffb99 */
    c->eip = 0x6ffb94u; recomp_jump(c, 0x6ffb96u); return;
}
__attribute__((noinline)) void fn_006ffb96(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ffb96 MOV dword ptr [ECX + 0x4],EDX */
    c->eip = 0x6ffb96u; recomp_jump(c, 0x6ffb99u); return;
}
__attribute__((noinline)) void fn_006ffb99(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 006ffb99 FLD float ptr [ECX + 0x8] */
    {   /* 006ffb9c FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ffba2 FNSTSW AX */
    {   /* 006ffba4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ffba7u; recomp_jump(c, 0x6ffbacu); return; }  /* 006ffba7 JNE 0x6ffbac */
    c->eip = 0x6ffba7u; recomp_jump(c, 0x6ffba9u); return;
}
__attribute__((noinline)) void fn_006ffba9(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ffba9 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x6ffba9u; recomp_jump(c, 0x6ffbacu); return;
}
__attribute__((noinline)) void fn_006ffbac(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffbac RET */
}
__attribute__((noinline)) void fn_006ffbb0(X86 *RECOMP_CTX c) {
    {   /* 006ffbb0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffbb1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006ffbb2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006ffbb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 006ffbb7 MOV EAX,EBP */
    {   /* 006ffbb9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ffbba MOV ESI,ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 006ffbbc LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 006ffbbf NOP */
    c->eip = 0x6ffbbfu; recomp_jump(c, 0x6ffbc0u); return;
}
__attribute__((noinline)) void fn_006ffbc0(X86 *RECOMP_CTX c) {
L_006ffbc0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 006ffbc0 MOV CL,byte ptr [EAX] */
    {   /* 006ffbc2 INC EAX */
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
    {   /* 006ffbc3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x006ffbc0u); }  /* 006ffbc5 JNE 0x6ffbc0 */
    c->eip = 0x6ffbc5u; recomp_jump(c, 0x6ffbc7u); return;
}
__attribute__((noinline)) void fn_006ffbc7(X86 *RECOMP_CTX c) {
    {   /* 006ffbc7 SUB EAX,EDX */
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
    c->r[7] = (c->r[0] + 0x1cu);  /* 006ffbc9 LEA EDI,dword ptr [EAX + 0x1c] */
    {   /* 006ffbcc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffbcd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffbd2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ffbcdu; recomp_jump(c, 0x6ffbd2u); return;
}
__attribute__((noinline)) void fn_006ffbd2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 006ffbd2 FLD float ptr [ESI + 0x8] */
    {   /* 006ffbd5 SUB ESP,0x14 */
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
    {   /* 006ffbd8 FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    c->r[3] = c->r[0];  /* 006ffbdc MOV EBX,EAX */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 006ffbde FLD float ptr [ESI + 0x4] */
    {   /* 006ffbe1 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[6]));  /* 006ffbe5 FLD float ptr [ESI] */
    {   /* 006ffbe7 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 006ffbea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffbeb PUSH 0xa3ade0 */
        uint32_t v_ = 0xa3ade0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffbf0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffbf1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffbf2 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffbf7u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x6ffbf2u; recomp_jump(c, 0x6ffbf7u); return;
}
__attribute__((noinline)) void fn_006ffbf7(X86 *RECOMP_CTX c) {
    {   /* 006ffbf7 ADD ESP,0x28 */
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
    {   /* 006ffbfa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ffbfb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ffbfc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 006ffbfd MOV EAX,EBX */
    {   /* 006ffbff POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ffc00 RET 0x4 */
}
__attribute__((noinline)) void fn_006ffc10(X86 *RECOMP_CTX c) {
    {   /* 006ffc10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006ffc12 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006ffc16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 006ffc17 MOV EAX,EBP */
    {   /* 006ffc19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ffc1a MOV ESI,ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 006ffc1c LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 006ffc1f NOP */
    c->eip = 0x6ffc1fu; recomp_jump(c, 0x6ffc20u); return;
}
__attribute__((noinline)) void fn_006ffc20(X86 *RECOMP_CTX c) {
L_006ffc20: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 006ffc20 MOV CL,byte ptr [EAX] */
    {   /* 006ffc22 INC EAX */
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
    {   /* 006ffc23 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x006ffc20u); }  /* 006ffc25 JNE 0x6ffc20 */
    c->eip = 0x6ffc25u; recomp_jump(c, 0x6ffc27u); return;
}
__attribute__((noinline)) void fn_006ffc27(X86 *RECOMP_CTX c) {
    {   /* 006ffc27 SUB EAX,EDX */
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
    c->r[7] = (c->r[0] + 0x24u);  /* 006ffc29 LEA EDI,dword ptr [EAX + 0x24] */
    {   /* 006ffc2c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc2d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffc32u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ffc2du; recomp_jump(c, 0x6ffc32u); return;
}
__attribute__((noinline)) void fn_006ffc32(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 006ffc32 FLD float ptr [ESI + 0xc] */
    {   /* 006ffc35 SUB ESP,0x1c */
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
    {   /* 006ffc38 FSTP double ptr [ESP + 0x18] */
        wrf64((c->r[4] + 0x18u), ST(c, 0));
        fdrop(c);
    }
    c->r[3] = c->r[0];  /* 006ffc3c MOV EBX,EAX */
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 006ffc3e FLD float ptr [ESI + 0x8] */
    {   /* 006ffc41 FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 006ffc45 FLD float ptr [ESI + 0x4] */
    {   /* 006ffc48 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[6]));  /* 006ffc4c FLD float ptr [ESI] */
    {   /* 006ffc4e FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 006ffc51 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc52 PUSH 0xa3adfc */
        uint32_t v_ = 0xa3adfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc57 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc59 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffc5eu);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x6ffc59u; recomp_jump(c, 0x6ffc5eu); return;
}
__attribute__((noinline)) void fn_006ffc5e(X86 *RECOMP_CTX c) {
    {   /* 006ffc5e ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ffc61 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ffc62 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ffc63 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 006ffc64 MOV EAX,EBX */
    {   /* 006ffc66 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ffc67 RET 0x4 */
}
__attribute__((noinline)) void fn_006ffc70(X86 *RECOMP_CTX c) {
    {   /* 006ffc70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006ffc72 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ffc76 MOV EAX,dword ptr [EDI + 0x21c] */
    c->r[6] = c->r[1];  /* 006ffc7c MOV ESI,ECX */
    {   /* 006ffc7e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006ffc80 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006ffc84 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc85 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc87 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffc88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 006ffc89 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 006ffc91 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffc94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffc91u; recomp_jump(c, 0x6ffc94u); return;
}
__attribute__((noinline)) void fn_006ffc94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ffc94 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006ffc9a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 006ffc9c LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 006ffca0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffca1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 006ffca3 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006ffca6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffca7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 006ffca8 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 006ffcb0 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffcb3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffcb0u; recomp_jump(c, 0x6ffcb3u); return;
}
__attribute__((noinline)) void fn_006ffcb3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 006ffcb3 MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 006ffcb9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 006ffcbb LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 006ffcbf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffcc0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffcc2 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 006ffcc5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffcc6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 006ffcc7 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 006ffccf CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffcd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffccfu; recomp_jump(c, 0x6ffcd2u); return;
}
__attribute__((noinline)) void fn_006ffcd2(X86 *RECOMP_CTX c) {
    {   /* 006ffcd2 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ffcd5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ffcd6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ffcd7 RET 0x4 */
}
__attribute__((noinline)) void fn_006ffce0(X86 *RECOMP_CTX c) {
    {   /* 006ffce0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffce1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffce2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006ffce3 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006ffce7 MOV EAX,dword ptr [EDI + 0x220] */
    c->r[6] = c->r[1];  /* 006ffced MOV ESI,ECX */
    {   /* 006ffcef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006ffcf1 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006ffcf5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4u;  /* 006ffcf6 MOV EBX,0x4 */
    {   /* 006ffcfb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffcfc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffcfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 006ffcfe MOV dword ptr [ESP + 0x24],EBX */
    {   /* 006ffd02 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffd05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffd02u; recomp_jump(c, 0x6ffd05u); return;
}
__attribute__((noinline)) void fn_006ffd05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006ffd05 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006ffd0b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 006ffd0d LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 006ffd11 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd12 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 006ffd13 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006ffd16 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 006ffd18 MOV dword ptr [ESP + 0x38],EBX */
    {   /* 006ffd1c CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffd1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffd1cu; recomp_jump(c, 0x6ffd1fu); return;
}
__attribute__((noinline)) void fn_006ffd1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 006ffd1f MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 006ffd25 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 006ffd27 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 006ffd2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 006ffd2d LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 006ffd30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd31 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 006ffd32 MOV dword ptr [ESP + 0x4c],EBX */
    {   /* 006ffd36 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffd39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffd36u; recomp_jump(c, 0x6ffd39u); return;
}
__attribute__((noinline)) void fn_006ffd39(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x220u));  /* 006ffd39 MOV EDI,dword ptr [EDI + 0x220] */
    {   /* 006ffd3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x50u);  /* 006ffd41 LEA EDX,dword ptr [ESP + 0x50] */
    {   /* 006ffd45 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd47 ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    {   /* 006ffd4a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd4b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[3]));  /* 006ffd4c MOV dword ptr [ESP + 0x60],EBX */
    {   /* 006ffd50 CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ffd53u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffd50u; recomp_jump(c, 0x6ffd53u); return;
}
__attribute__((noinline)) void fn_006ffd53(X86 *RECOMP_CTX c) {
    {   /* 006ffd53 ADD ESP,0x50 */
        uint32_t a_ = c->r[4], b_ = 0x50u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ffd56 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ffd57 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ffd58 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ffd59 RET 0x4 */
}
__attribute__((noinline)) void fn_006ffd60(X86 *RECOMP_CTX c) {
    {   /* 006ffd60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffd61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ffd62 MOV ESI,ECX */
    {   /* 006ffd64 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffd69u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x6ffd64u; recomp_jump(c, 0x6ffd69u); return;
}
__attribute__((noinline)) void fn_006ffd69(X86 *RECOMP_CTX c) {
    {   /* 006ffd69 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa3ae20u));  /* 006ffd6b MOV dword ptr [ESI],0xa3ae20 */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[7]));  /* 006ffd71 MOV dword ptr [ESI + 0x104],EDI */
    wr32((c->r[6] + 0x108u), (uint32_t)(c->r[7]));  /* 006ffd77 MOV dword ptr [ESI + 0x108],EDI */
    wr32((c->r[6] + 0x10cu), (uint32_t)(c->r[7]));  /* 006ffd7d MOV dword ptr [ESI + 0x10c],EDI */
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[7]));  /* 006ffd83 MOV dword ptr [ESI + 0x110],EDI */
    wr32((c->r[6] + 0x114u), (uint32_t)(c->r[7]));  /* 006ffd89 MOV dword ptr [ESI + 0x114],EDI */
    wr32((c->r[6] + 0x118u), (uint32_t)(c->r[7]));  /* 006ffd8f MOV dword ptr [ESI + 0x118],EDI */
    wr32((c->r[6] + 0x11cu), (uint32_t)(c->r[7]));  /* 006ffd95 MOV dword ptr [ESI + 0x11c],EDI */
    wr32((c->r[6] + 0x120u), (uint32_t)(c->r[7]));  /* 006ffd9b MOV dword ptr [ESI + 0x120],EDI */
    wr32((c->r[6] + 0x124u), (uint32_t)(c->r[7]));  /* 006ffda1 MOV dword ptr [ESI + 0x124],EDI */
    wr32((c->r[6] + 0x128u), (uint32_t)(c->r[7]));  /* 006ffda7 MOV dword ptr [ESI + 0x128],EDI */
    wr32((c->r[6] + 0x12cu), (uint32_t)(c->r[7]));  /* 006ffdad MOV dword ptr [ESI + 0x12c],EDI */
    wr32((c->r[6] + 0x130u), (uint32_t)(c->r[7]));  /* 006ffdb3 MOV dword ptr [ESI + 0x130],EDI */
    c->r[0] = 0x3f000000u;  /* 006ffdb9 MOV EAX,0x3f000000 */
    {   /* 006ffdbe PUSH 0xacf840 */
        uint32_t v_ = 0xacf840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x10cu), (uint32_t)(c->r[0]));  /* 006ffdc3 MOV dword ptr [ESI + 0x10c],EAX */
    wr32((c->r[6] + 0x108u), (uint32_t)(c->r[0]));  /* 006ffdc9 MOV dword ptr [ESI + 0x108],EAX */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[0]));  /* 006ffdcf MOV dword ptr [ESI + 0x104],EAX */
    wr32((c->r[6] + 0x118u), (uint32_t)(c->r[0]));  /* 006ffdd5 MOV dword ptr [ESI + 0x118],EAX */
    wr32((c->r[6] + 0x114u), (uint32_t)(c->r[0]));  /* 006ffddb MOV dword ptr [ESI + 0x114],EAX */
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[0]));  /* 006ffde1 MOV dword ptr [ESI + 0x110],EAX */
    wr32((c->r[6] + 0x124u), (uint32_t)(c->r[7]));  /* 006ffde7 MOV dword ptr [ESI + 0x124],EDI */
    wr32((c->r[6] + 0x120u), (uint32_t)(c->r[7]));  /* 006ffded MOV dword ptr [ESI + 0x120],EDI */
    wr32((c->r[6] + 0x11cu), (uint32_t)(c->r[7]));  /* 006ffdf3 MOV dword ptr [ESI + 0x11c],EDI */
    wr32((c->r[6] + 0x130u), (uint32_t)(c->r[7]));  /* 006ffdf9 MOV dword ptr [ESI + 0x130],EDI */
    wr32((c->r[6] + 0x12cu), (uint32_t)(c->r[7]));  /* 006ffdff MOV dword ptr [ESI + 0x12c],EDI */
    wr32((c->r[6] + 0x128u), (uint32_t)(c->r[7]));  /* 006ffe05 MOV dword ptr [ESI + 0x128],EDI */
    wr32((c->r[6] + 0x134u), (uint32_t)(0x40800000u));  /* 006ffe0b MOV dword ptr [ESI + 0x134],0x40800000 */
    wr32((c->r[6] + 0x138u), (uint32_t)(0x3f800000u));  /* 006ffe15 MOV dword ptr [ESI + 0x138],0x3f800000 */
    {   /* 006ffe1f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6ffe25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ffe1fu; recomp_jump(c, 0x6ffe25u); return;
}
__attribute__((noinline)) void fn_006ffe25(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x140u), (uint32_t)(c->r[7]));  /* 006ffe25 MOV dword ptr [ESI + 0x140],EDI */
    wr32((c->r[6] + 0x100u), (uint32_t)(c->r[0]));  /* 006ffe2b MOV dword ptr [ESI + 0x100],EAX */
    {   /* 006ffe31 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x13cu), (uint32_t)(0x1u));  /* 006ffe32 MOV dword ptr [ESI + 0x13c],0x1 */
    c->r[0] = c->r[6];  /* 006ffe3c MOV EAX,ESI */
    {   /* 006ffe3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffe3f RET */
}
__attribute__((noinline)) void fn_006ffe40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48400u;  /* 006ffe40 MOV EAX,0xb48400 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffe45 RET */
}
__attribute__((noinline)) void fn_006ffe50(X86 *RECOMP_CTX c) {
    {   /* 006ffe50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffe52 PUSH 0x9879a8 */
        uint32_t v_ = 0x9879a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ffe57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ffe5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ffe5e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ffe65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffe66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ffe67 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006ffe69 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa3ae20u));  /* 006ffe6d MOV dword ptr [ESI],0xa3ae20 */
    {   /* 006ffe73 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 006ffe74 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 006ffe7c CALL 0x6f2f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffe81u);
        recomp_call(c, 0x6f2f50u);
    }
    c->eip = 0x6ffe7cu; recomp_jump(c, 0x6ffe81u); return;
}
__attribute__((noinline)) void fn_006ffe81(X86 *RECOMP_CTX c) {
    {   /* 006ffe81 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 006ffe84 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 006ffe86 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 006ffe8e CALL 0x6f1e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffe93u);
        recomp_call(c, 0x6f1e20u);
    }
    c->eip = 0x6ffe8eu; recomp_jump(c, 0x6ffe93u); return;
}
__attribute__((noinline)) void fn_006ffe93(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ffe93 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006ffe97 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ffe98 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ffe9f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ffea2 RET */
}
__attribute__((noinline)) void fn_006ffeb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ffeb0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006ffeb4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffeb5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006ffeb6 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006ffeba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffebb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ffebc MOV ESI,ECX */
    {   /* 006ffebe CALL 0x6f0fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ffec3u);
        recomp_call(c, 0x6f0fa0u);
    }
    c->eip = 0x6ffebeu; recomp_jump(c, 0x6ffec3u); return;
}
__attribute__((noinline)) void fn_006ffec3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x104u);  /* 006ffec3 LEA ECX,dword ptr [ESI + 0x104] */
    c->r[0] = rd32(c->r[1]);  /* 006ffec9 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[7] + 0x104u);  /* 006ffecb LEA EDX,dword ptr [EDI + 0x104] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006ffed1 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006ffed3 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 006ffed6 MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006ffed9 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006ffedc MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x110u);  /* 006ffedf LEA EDX,dword ptr [ESI + 0x110] */
    c->r[1] = rd32(c->r[2]);  /* 006ffee5 MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[7] + 0x110u);  /* 006ffee7 LEA EAX,dword ptr [EDI + 0x110] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006ffeed MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006ffeef MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 006ffef2 MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006ffef5 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 006ffef8 MOV dword ptr [EAX + 0x8],EDX */
    c->r[0] = (c->r[6] + 0x11cu);  /* 006ffefb LEA EAX,dword ptr [ESI + 0x11c] */
    c->r[2] = rd32(c->r[0]);  /* 006fff01 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[7] + 0x11cu);  /* 006fff03 LEA ECX,dword ptr [EDI + 0x11c] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006fff09 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006fff0b MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006fff0e MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006fff11 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 006fff14 MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = (c->r[6] + 0x128u);  /* 006fff17 LEA ECX,dword ptr [ESI + 0x128] */
    c->r[0] = rd32(c->r[1]);  /* 006fff1d MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[7] + 0x128u);  /* 006fff1f LEA EDX,dword ptr [EDI + 0x128] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006fff25 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006fff27 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 006fff2a MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006fff2d MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006fff30 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = rd32((c->r[6] + 0x134u));  /* 006fff33 MOV EDX,dword ptr [ESI + 0x134] */
    wr32((c->r[7] + 0x134u), (uint32_t)(c->r[2]));  /* 006fff39 MOV dword ptr [EDI + 0x134],EDX */
    c->r[0] = rd32((c->r[6] + 0x138u));  /* 006fff3f MOV EAX,dword ptr [ESI + 0x138] */
    wr32((c->r[7] + 0x138u), (uint32_t)(c->r[0]));  /* 006fff45 MOV dword ptr [EDI + 0x138],EAX */
    {   /* 006fff4b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006fff4c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006fff4d RET 0x8 */
}
__attribute__((noinline)) void fn_006fff50(X86 *RECOMP_CTX c) {
    {   /* 006fff50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fff52 PUSH 0x9879cb */
        uint32_t v_ = 0x9879cbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006fff57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006fff5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006fff5e MOV dword ptr FS:[0x0],ESP */
    {   /* 006fff65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fff66 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fff6b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fff70u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6fff6bu; recomp_jump(c, 0x6fff70u); return;
}
__attribute__((noinline)) void fn_006fff70(X86 *RECOMP_CTX c) {
    {   /* 006fff70 ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 006fff73 MOV dword ptr [ESP],EAX */
    {   /* 006fff76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 006fff78 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x6fff80u; recomp_jump(c, 0x6fff98u); return; }  /* 006fff80 JE 0x6fff98 */
    c->eip = 0x6fff80u; recomp_jump(c, 0x6fff82u); return;
}
__attribute__((noinline)) void fn_006fff82(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006fff82 MOV ECX,EAX */
    {   /* 006fff84 CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fff89u);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x6fff84u; recomp_jump(c, 0x6fff89u); return;
}
__attribute__((noinline)) void fn_006fff89(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006fff89 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fff8d MOV dword ptr FS:[0x0],ECX */
    {   /* 006fff94 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fff97 RET */
}
__attribute__((noinline)) void fn_006fff98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006fff98 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 006fff9c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006fff9e MOV dword ptr FS:[0x0],ECX */
    {   /* 006fffa5 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006fffa8 RET */
}
__attribute__((noinline)) void fn_006fffb0(X86 *RECOMP_CTX c) {
    c->eip = 0x6fffb0u; recomp_jump(c, 0x7780e0u); return;  /* 006fffb0 JMP 0x7780e0 */
}
__attribute__((noinline)) void fn_006fffc0(X86 *RECOMP_CTX c) {
    c->eip = 0x6fffc0u; recomp_jump(c, 0x7780f0u); return;  /* 006fffc0 JMP 0x7780f0 */
}
__attribute__((noinline)) void fn_006fffd0(X86 *RECOMP_CTX c) {
    {   /* 006fffd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006fffd1 MOV ESI,ECX */
    {   /* 006fffd3 CALL 0x6ffe50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fffd8u);
        recomp_call(c, 0x6ffe50u);
    }
    c->eip = 0x6fffd3u; recomp_jump(c, 0x6fffd8u); return;
}
__attribute__((noinline)) void fn_006fffd8(X86 *RECOMP_CTX c) {
    {   /* 006fffd8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6fffddu; recomp_jump(c, 0x6fffe8u); return; }  /* 006fffdd JE 0x6fffe8 */
    c->eip = 0x6fffddu; recomp_jump(c, 0x6fffdfu); return;
}
__attribute__((noinline)) void fn_006fffdf(X86 *RECOMP_CTX c) {
    {   /* 006fffdf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006fffe0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6fffe5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6fffe0u; recomp_jump(c, 0x6fffe5u); return;
}
__attribute__((noinline)) void fn_006fffe5(X86 *RECOMP_CTX c) {
    {   /* 006fffe5 ADD ESP,0x4 */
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
    c->eip = 0x6fffe5u; recomp_jump(c, 0x6fffe8u); return;
}
__attribute__((noinline)) void fn_006fffe8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006fffe8 MOV EAX,ESI */
    {   /* 006fffea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006fffeb RET 0x4 */
}
__attribute__((noinline)) void fn_006ffff0(X86 *RECOMP_CTX c) {
    {   /* 006ffff0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ffff2 PUSH 0x9879cb */
        uint32_t v_ = 0x9879cbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006ffff7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ffffd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ffffe MOV dword ptr FS:[0x0],ESP */
    {   /* 00700005 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700006 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700007 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700008 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070000d MOV EDI,ECX */
    {   /* 0070000f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700014u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70000fu; recomp_jump(c, 0x700014u); return;
}
bool unit_006fc7ea(X86* c, uint32_t va) {
    switch (va) {
    case 0x6fc7ea: fn_006fc7ea(c); return true;
    case 0x6fc7fd: fn_006fc7fd(c); return true;
    case 0x6fc80b: fn_006fc80b(c); return true;
    case 0x6fc818: fn_006fc818(c); return true;
    case 0x6fc831: fn_006fc831(c); return true;
    case 0x6fc844: fn_006fc844(c); return true;
    case 0x6fc852: fn_006fc852(c); return true;
    case 0x6fc85f: fn_006fc85f(c); return true;
    case 0x6fc870: fn_006fc870(c); return true;
    case 0x6fc87e: fn_006fc87e(c); return true;
    case 0x6fc882: fn_006fc882(c); return true;
    case 0x6fc892: fn_006fc892(c); return true;
    case 0x6fc8b1: fn_006fc8b1(c); return true;
    case 0x6fc8b7: fn_006fc8b7(c); return true;
    case 0x6fc8be: fn_006fc8be(c); return true;
    case 0x6fc8d0: fn_006fc8d0(c); return true;
    case 0x6fc8f4: fn_006fc8f4(c); return true;
    case 0x6fc909: fn_006fc909(c); return true;
    case 0x6fc910: fn_006fc910(c); return true;
    case 0x6fc921: fn_006fc921(c); return true;
    case 0x6fc923: fn_006fc923(c); return true;
    case 0x6fc938: fn_006fc938(c); return true;
    case 0x6fc960: fn_006fc960(c); return true;
    case 0x6fc981: fn_006fc981(c); return true;
    case 0x6fc994: fn_006fc994(c); return true;
    case 0x6fc99b: fn_006fc99b(c); return true;
    case 0x6fc9ac: fn_006fc9ac(c); return true;
    case 0x6fc9c0: fn_006fc9c0(c); return true;
    case 0x6fc9e1: fn_006fc9e1(c); return true;
    case 0x6fc9f6: fn_006fc9f6(c); return true;
    case 0x6fc9fd: fn_006fc9fd(c); return true;
    case 0x6fca0e: fn_006fca0e(c); return true;
    case 0x6fca10: fn_006fca10(c); return true;
    case 0x6fca21: fn_006fca21(c); return true;
    case 0x6fca25: fn_006fca25(c); return true;
    case 0x6fca32: fn_006fca32(c); return true;
    case 0x6fca36: fn_006fca36(c); return true;
    case 0x6fca3a: fn_006fca3a(c); return true;
    case 0x6fca42: fn_006fca42(c); return true;
    case 0x6fca43: fn_006fca43(c); return true;
    case 0x6fca4d: fn_006fca4d(c); return true;
    case 0x6fca57: fn_006fca57(c); return true;
    case 0x6fca70: fn_006fca70(c); return true;
    case 0x6fca7b: fn_006fca7b(c); return true;
    case 0x6fca85: fn_006fca85(c); return true;
    case 0x6fca89: fn_006fca89(c); return true;
    case 0x6fca8d: fn_006fca8d(c); return true;
    case 0x6fca95: fn_006fca95(c); return true;
    case 0x6fca9f: fn_006fca9f(c); return true;
    case 0x6fcab0: fn_006fcab0(c); return true;
    case 0x6fcabf: fn_006fcabf(c); return true;
    case 0x6fcad2: fn_006fcad2(c); return true;
    case 0x6fcae2: fn_006fcae2(c); return true;
    case 0x6fcafe: fn_006fcafe(c); return true;
    case 0x6fcb01: fn_006fcb01(c); return true;
    case 0x6fcb0e: fn_006fcb0e(c); return true;
    case 0x6fcb15: fn_006fcb15(c); return true;
    case 0x6fcb35: fn_006fcb35(c); return true;
    case 0x6fcb53: fn_006fcb53(c); return true;
    case 0x6fcb60: fn_006fcb60(c); return true;
    case 0x6fcb6f: fn_006fcb6f(c); return true;
    case 0x6fcb91: fn_006fcb91(c); return true;
    case 0x6fcba1: fn_006fcba1(c); return true;
    case 0x6fcba8: fn_006fcba8(c); return true;
    case 0x6fcbd6: fn_006fcbd6(c); return true;
    case 0x6fcbd9: fn_006fcbd9(c); return true;
    case 0x6fcbe0: fn_006fcbe0(c); return true;
    case 0x6fcbf2: fn_006fcbf2(c); return true;
    case 0x6fcbfd: fn_006fcbfd(c); return true;
    case 0x6fcc10: fn_006fcc10(c); return true;
    case 0x6fcc1e: fn_006fcc1e(c); return true;
    case 0x6fcc2b: fn_006fcc2b(c); return true;
    case 0x6fcc44: fn_006fcc44(c); return true;
    case 0x6fcc57: fn_006fcc57(c); return true;
    case 0x6fcc65: fn_006fcc65(c); return true;
    case 0x6fcc72: fn_006fcc72(c); return true;
    case 0x6fcc8d: fn_006fcc8d(c); return true;
    case 0x6fcca0: fn_006fcca0(c); return true;
    case 0x6fccae: fn_006fccae(c); return true;
    case 0x6fccbb: fn_006fccbb(c); return true;
    case 0x6fcd18: fn_006fcd18(c); return true;
    case 0x6fcd2b: fn_006fcd2b(c); return true;
    case 0x6fcd39: fn_006fcd39(c); return true;
    case 0x6fcd46: fn_006fcd46(c); return true;
    case 0x6fcd50: fn_006fcd50(c); return true;
    case 0x6fcd64: fn_006fcd64(c); return true;
    case 0x6fcd77: fn_006fcd77(c); return true;
    case 0x6fcd7f: fn_006fcd7f(c); return true;
    case 0x6fcda3: fn_006fcda3(c); return true;
    case 0x6fcdbc: fn_006fcdbc(c); return true;
    case 0x6fcdc4: fn_006fcdc4(c); return true;
    case 0x6fce04: fn_006fce04(c); return true;
    case 0x6fce07: fn_006fce07(c); return true;
    case 0x6fce18: fn_006fce18(c); return true;
    case 0x6fce29: fn_006fce29(c); return true;
    case 0x6fce2f: fn_006fce2f(c); return true;
    case 0x6fce40: fn_006fce40(c); return true;
    case 0x6fce51: fn_006fce51(c); return true;
    case 0x6fce57: fn_006fce57(c); return true;
    case 0x6fce59: fn_006fce59(c); return true;
    case 0x6fce66: fn_006fce66(c); return true;
    case 0x6fce76: fn_006fce76(c); return true;
    case 0x6fce8f: fn_006fce8f(c); return true;
    case 0x6fce93: fn_006fce93(c); return true;
    case 0x6fceb0: fn_006fceb0(c); return true;
    case 0x6fcec3: fn_006fcec3(c); return true;
    case 0x6fcecb: fn_006fcecb(c); return true;
    case 0x6fcee0: fn_006fcee0(c); return true;
    case 0x6fcef0: fn_006fcef0(c); return true;
    case 0x6fcef7: fn_006fcef7(c); return true;
    case 0x6fcf02: fn_006fcf02(c); return true;
    case 0x6fcf27: fn_006fcf27(c); return true;
    case 0x6fcf40: fn_006fcf40(c); return true;
    case 0x6fcf4b: fn_006fcf4b(c); return true;
    case 0x6fcf50: fn_006fcf50(c); return true;
    case 0x6fcfa1: fn_006fcfa1(c); return true;
    case 0x6fcfb0: fn_006fcfb0(c); return true;
    case 0x6fcfd4: fn_006fcfd4(c); return true;
    case 0x6fcff3: fn_006fcff3(c); return true;
    case 0x6fd012: fn_006fd012(c); return true;
    case 0x6fd020: fn_006fd020(c); return true;
    case 0x6fd034: fn_006fd034(c); return true;
    case 0x6fd03e: fn_006fd03e(c); return true;
    case 0x6fd048: fn_006fd048(c); return true;
    case 0x6fd050: fn_006fd050(c); return true;
    case 0x6fd05f: fn_006fd05f(c); return true;
    case 0x6fd069: fn_006fd069(c); return true;
    case 0x6fd073: fn_006fd073(c); return true;
    case 0x6fd080: fn_006fd080(c); return true;
    case 0x6fd089: fn_006fd089(c); return true;
    case 0x6fd098: fn_006fd098(c); return true;
    case 0x6fd0a0: fn_006fd0a0(c); return true;
    case 0x6fd0ac: fn_006fd0ac(c); return true;
    case 0x6fd0b3: fn_006fd0b3(c); return true;
    case 0x6fd0b4: fn_006fd0b4(c); return true;
    case 0x6fd0be: fn_006fd0be(c); return true;
    case 0x6fd0c2: fn_006fd0c2(c); return true;
    case 0x6fd0ce: fn_006fd0ce(c); return true;
    case 0x6fd0d8: fn_006fd0d8(c); return true;
    case 0x6fd0ec: fn_006fd0ec(c); return true;
    case 0x6fd103: fn_006fd103(c); return true;
    case 0x6fd120: fn_006fd120(c); return true;
    case 0x6fd131: fn_006fd131(c); return true;
    case 0x6fd135: fn_006fd135(c); return true;
    case 0x6fd13f: fn_006fd13f(c); return true;
    case 0x6fd143: fn_006fd143(c); return true;
    case 0x6fd147: fn_006fd147(c); return true;
    case 0x6fd14f: fn_006fd14f(c); return true;
    case 0x6fd157: fn_006fd157(c); return true;
    case 0x6fd161: fn_006fd161(c); return true;
    case 0x6fd190: fn_006fd190(c); return true;
    case 0x6fd1c0: fn_006fd1c0(c); return true;
    case 0x6fd1e0: fn_006fd1e0(c); return true;
    case 0x6fd21d: fn_006fd21d(c); return true;
    case 0x6fd22d: fn_006fd22d(c); return true;
    case 0x6fd233: fn_006fd233(c); return true;
    case 0x6fd237: fn_006fd237(c); return true;
    case 0x6fd23b: fn_006fd23b(c); return true;
    case 0x6fd243: fn_006fd243(c); return true;
    case 0x6fd24d: fn_006fd24d(c); return true;
    case 0x6fd25c: fn_006fd25c(c); return true;
    case 0x6fd262: fn_006fd262(c); return true;
    case 0x6fd266: fn_006fd266(c); return true;
    case 0x6fd26a: fn_006fd26a(c); return true;
    case 0x6fd272: fn_006fd272(c); return true;
    case 0x6fd28a: fn_006fd28a(c); return true;
    case 0x6fd29f: fn_006fd29f(c); return true;
    case 0x6fd2c0: fn_006fd2c0(c); return true;
    case 0x6fd2d0: fn_006fd2d0(c); return true;
    case 0x6fd2de: fn_006fd2de(c); return true;
    case 0x6fd2ed: fn_006fd2ed(c); return true;
    case 0x6fd2f5: fn_006fd2f5(c); return true;
    case 0x6fd2ff: fn_006fd2ff(c); return true;
    case 0x6fd303: fn_006fd303(c); return true;
    case 0x6fd307: fn_006fd307(c); return true;
    case 0x6fd30f: fn_006fd30f(c); return true;
    case 0x6fd31f: fn_006fd31f(c); return true;
    case 0x6fd32e: fn_006fd32e(c); return true;
    case 0x6fd340: fn_006fd340(c); return true;
    case 0x6fd34a: fn_006fd34a(c); return true;
    case 0x6fd350: fn_006fd350(c); return true;
    case 0x6fd35c: fn_006fd35c(c); return true;
    case 0x6fd360: fn_006fd360(c); return true;
    case 0x6fd36c: fn_006fd36c(c); return true;
    case 0x6fd373: fn_006fd373(c); return true;
    case 0x6fd377: fn_006fd377(c); return true;
    case 0x6fd37b: fn_006fd37b(c); return true;
    case 0x6fd383: fn_006fd383(c); return true;
    case 0x6fd390: fn_006fd390(c); return true;
    case 0x6fd39b: fn_006fd39b(c); return true;
    case 0x6fd3a7: fn_006fd3a7(c); return true;
    case 0x6fd3ae: fn_006fd3ae(c); return true;
    case 0x6fd3b5: fn_006fd3b5(c); return true;
    case 0x6fd3c0: fn_006fd3c0(c); return true;
    case 0x6fd3e0: fn_006fd3e0(c); return true;
    case 0x6fd3ee: fn_006fd3ee(c); return true;
    case 0x6fd3f5: fn_006fd3f5(c); return true;
    case 0x6fd3fc: fn_006fd3fc(c); return true;
    case 0x6fd400: fn_006fd400(c); return true;
    case 0x6fd40c: fn_006fd40c(c); return true;
    case 0x6fd410: fn_006fd410(c); return true;
    case 0x6fd445: fn_006fd445(c); return true;
    case 0x6fd44b: fn_006fd44b(c); return true;
    case 0x6fd471: fn_006fd471(c); return true;
    case 0x6fd47b: fn_006fd47b(c); return true;
    case 0x6fd48a: fn_006fd48a(c); return true;
    case 0x6fd496: fn_006fd496(c); return true;
    case 0x6fd49c: fn_006fd49c(c); return true;
    case 0x6fd4a0: fn_006fd4a0(c); return true;
    case 0x6fd4a4: fn_006fd4a4(c); return true;
    case 0x6fd4ac: fn_006fd4ac(c); return true;
    case 0x6fd4b0: fn_006fd4b0(c); return true;
    case 0x6fd4b8: fn_006fd4b8(c); return true;
    case 0x6fd4bc: fn_006fd4bc(c); return true;
    case 0x6fd4c2: fn_006fd4c2(c); return true;
    case 0x6fd4c6: fn_006fd4c6(c); return true;
    case 0x6fd4ce: fn_006fd4ce(c); return true;
    case 0x6fd4d0: fn_006fd4d0(c); return true;
    case 0x6fd4d8: fn_006fd4d8(c); return true;
    case 0x6fd4de: fn_006fd4de(c); return true;
    case 0x6fd4e9: fn_006fd4e9(c); return true;
    case 0x6fd4f5: fn_006fd4f5(c); return true;
    case 0x6fd4fb: fn_006fd4fb(c); return true;
    case 0x6fd4ff: fn_006fd4ff(c); return true;
    case 0x6fd507: fn_006fd507(c); return true;
    case 0x6fd51a: fn_006fd51a(c); return true;
    case 0x6fd521: fn_006fd521(c); return true;
    case 0x6fd531: fn_006fd531(c); return true;
    case 0x6fd538: fn_006fd538(c); return true;
    case 0x6fd53a: fn_006fd53a(c); return true;
    case 0x6fd53c: fn_006fd53c(c); return true;
    case 0x6fd548: fn_006fd548(c); return true;
    case 0x6fd558: fn_006fd558(c); return true;
    case 0x6fd560: fn_006fd560(c); return true;
    case 0x6fd568: fn_006fd568(c); return true;
    case 0x6fd56f: fn_006fd56f(c); return true;
    case 0x6fd573: fn_006fd573(c); return true;
    case 0x6fd57a: fn_006fd57a(c); return true;
    case 0x6fd57e: fn_006fd57e(c); return true;
    case 0x6fd590: fn_006fd590(c); return true;
    case 0x6fd59a: fn_006fd59a(c); return true;
    case 0x6fd5a0: fn_006fd5a0(c); return true;
    case 0x6fd5ab: fn_006fd5ab(c); return true;
    case 0x6fd5b2: fn_006fd5b2(c); return true;
    case 0x6fd5b6: fn_006fd5b6(c); return true;
    case 0x6fd5b9: fn_006fd5b9(c); return true;
    case 0x6fd5c0: fn_006fd5c0(c); return true;
    case 0x6fd5ed: fn_006fd5ed(c); return true;
    case 0x6fd5fb: fn_006fd5fb(c); return true;
    case 0x6fd605: fn_006fd605(c); return true;
    case 0x6fd619: fn_006fd619(c); return true;
    case 0x6fd634: fn_006fd634(c); return true;
    case 0x6fd63a: fn_006fd63a(c); return true;
    case 0x6fd654: fn_006fd654(c); return true;
    case 0x6fd65b: fn_006fd65b(c); return true;
    case 0x6fd66b: fn_006fd66b(c); return true;
    case 0x6fd677: fn_006fd677(c); return true;
    case 0x6fd67f: fn_006fd67f(c); return true;
    case 0x6fd689: fn_006fd689(c); return true;
    case 0x6fd68e: fn_006fd68e(c); return true;
    case 0x6fd697: fn_006fd697(c); return true;
    case 0x6fd6a3: fn_006fd6a3(c); return true;
    case 0x6fd6a4: fn_006fd6a4(c); return true;
    case 0x6fd6b1: fn_006fd6b1(c); return true;
    case 0x6fd6b8: fn_006fd6b8(c); return true;
    case 0x6fd6bd: fn_006fd6bd(c); return true;
    case 0x6fd6c4: fn_006fd6c4(c); return true;
    case 0x6fd6d4: fn_006fd6d4(c); return true;
    case 0x6fd6d8: fn_006fd6d8(c); return true;
    case 0x6fd6e2: fn_006fd6e2(c); return true;
    case 0x6fd6e6: fn_006fd6e6(c); return true;
    case 0x6fd6ea: fn_006fd6ea(c); return true;
    case 0x6fd6f2: fn_006fd6f2(c); return true;
    case 0x6fd6fe: fn_006fd6fe(c); return true;
    case 0x6fd702: fn_006fd702(c); return true;
    case 0x6fd703: fn_006fd703(c); return true;
    case 0x6fd70b: fn_006fd70b(c); return true;
    case 0x6fd715: fn_006fd715(c); return true;
    case 0x6fd720: fn_006fd720(c); return true;
    case 0x6fd72e: fn_006fd72e(c); return true;
    case 0x6fd738: fn_006fd738(c); return true;
    case 0x6fd749: fn_006fd749(c); return true;
    case 0x6fd753: fn_006fd753(c); return true;
    case 0x6fd757: fn_006fd757(c); return true;
    case 0x6fd75f: fn_006fd75f(c); return true;
    case 0x6fd780: fn_006fd780(c); return true;
    case 0x6fd7b7: fn_006fd7b7(c); return true;
    case 0x6fd7c1: fn_006fd7c1(c); return true;
    case 0x6fd7d0: fn_006fd7d0(c); return true;
    case 0x6fd7dd: fn_006fd7dd(c); return true;
    case 0x6fd7e3: fn_006fd7e3(c); return true;
    case 0x6fd7e7: fn_006fd7e7(c); return true;
    case 0x6fd7eb: fn_006fd7eb(c); return true;
    case 0x6fd7f3: fn_006fd7f3(c); return true;
    case 0x6fd7f7: fn_006fd7f7(c); return true;
    case 0x6fd7ff: fn_006fd7ff(c); return true;
    case 0x6fd80b: fn_006fd80b(c); return true;
    case 0x6fd811: fn_006fd811(c); return true;
    case 0x6fd815: fn_006fd815(c); return true;
    case 0x6fd81d: fn_006fd81d(c); return true;
    case 0x6fd830: fn_006fd830(c); return true;
    case 0x6fd83b: fn_006fd83b(c); return true;
    case 0x6fd840: fn_006fd840(c); return true;
    case 0x6fd84c: fn_006fd84c(c); return true;
    case 0x6fd853: fn_006fd853(c); return true;
    case 0x6fd858: fn_006fd858(c); return true;
    case 0x6fd85c: fn_006fd85c(c); return true;
    case 0x6fd861: fn_006fd861(c); return true;
    case 0x6fd86e: fn_006fd86e(c); return true;
    case 0x6fd86f: fn_006fd86f(c); return true;
    case 0x6fd880: fn_006fd880(c); return true;
    case 0x6fd88c: fn_006fd88c(c); return true;
    case 0x6fd890: fn_006fd890(c); return true;
    case 0x6fd8a8: fn_006fd8a8(c); return true;
    case 0x6fd8b2: fn_006fd8b2(c); return true;
    case 0x6fd8be: fn_006fd8be(c); return true;
    case 0x6fd8c2: fn_006fd8c2(c); return true;
    case 0x6fd8c8: fn_006fd8c8(c); return true;
    case 0x6fd8d4: fn_006fd8d4(c); return true;
    case 0x6fd8d8: fn_006fd8d8(c); return true;
    case 0x6fd8db: fn_006fd8db(c); return true;
    case 0x6fd8e0: fn_006fd8e0(c); return true;
    case 0x6fd8ee: fn_006fd8ee(c); return true;
    case 0x6fd8f8: fn_006fd8f8(c); return true;
    case 0x6fd907: fn_006fd907(c); return true;
    case 0x6fd911: fn_006fd911(c); return true;
    case 0x6fd917: fn_006fd917(c); return true;
    case 0x6fd920: fn_006fd920(c); return true;
    case 0x6fd92e: fn_006fd92e(c); return true;
    case 0x6fd932: fn_006fd932(c); return true;
    case 0x6fd937: fn_006fd937(c); return true;
    case 0x6fd942: fn_006fd942(c); return true;
    case 0x6fd94e: fn_006fd94e(c); return true;
    case 0x6fd954: fn_006fd954(c); return true;
    case 0x6fd958: fn_006fd958(c); return true;
    case 0x6fd963: fn_006fd963(c); return true;
    case 0x6fd969: fn_006fd969(c); return true;
    case 0x6fd970: fn_006fd970(c); return true;
    case 0x6fd97e: fn_006fd97e(c); return true;
    case 0x6fd982: fn_006fd982(c); return true;
    case 0x6fd992: fn_006fd992(c); return true;
    case 0x6fd9a4: fn_006fd9a4(c); return true;
    case 0x6fd9a8: fn_006fd9a8(c); return true;
    case 0x6fd9b6: fn_006fd9b6(c); return true;
    case 0x6fd9bd: fn_006fd9bd(c); return true;
    case 0x6fd9c3: fn_006fd9c3(c); return true;
    case 0x6fd9d3: fn_006fd9d3(c); return true;
    case 0x6fd9e6: fn_006fd9e6(c); return true;
    case 0x6fd9ea: fn_006fd9ea(c); return true;
    case 0x6fd9f0: fn_006fd9f0(c); return true;
    case 0x6fd9f4: fn_006fd9f4(c); return true;
    case 0x6fd9f8: fn_006fd9f8(c); return true;
    case 0x6fda08: fn_006fda08(c); return true;
    case 0x6fda0c: fn_006fda0c(c); return true;
    case 0x6fda12: fn_006fda12(c); return true;
    case 0x6fda16: fn_006fda16(c); return true;
    case 0x6fda1f: fn_006fda1f(c); return true;
    case 0x6fda23: fn_006fda23(c); return true;
    case 0x6fda25: fn_006fda25(c); return true;
    case 0x6fda29: fn_006fda29(c); return true;
    case 0x6fda40: fn_006fda40(c); return true;
    case 0x6fda48: fn_006fda48(c); return true;
    case 0x6fda4f: fn_006fda4f(c); return true;
    case 0x6fda55: fn_006fda55(c); return true;
    case 0x6fda58: fn_006fda58(c); return true;
    case 0x6fda60: fn_006fda60(c); return true;
    case 0x6fda68: fn_006fda68(c); return true;
    case 0x6fda6f: fn_006fda6f(c); return true;
    case 0x6fda75: fn_006fda75(c); return true;
    case 0x6fda78: fn_006fda78(c); return true;
    case 0x6fda80: fn_006fda80(c); return true;
    case 0x6fda8b: fn_006fda8b(c); return true;
    case 0x6fda90: fn_006fda90(c); return true;
    case 0x6fda97: fn_006fda97(c); return true;
    case 0x6fda9b: fn_006fda9b(c); return true;
    case 0x6fdaa2: fn_006fdaa2(c); return true;
    case 0x6fdaa4: fn_006fdaa4(c); return true;
    case 0x6fdab7: fn_006fdab7(c); return true;
    case 0x6fdabc: fn_006fdabc(c); return true;
    case 0x6fdac6: fn_006fdac6(c); return true;
    case 0x6fdad1: fn_006fdad1(c); return true;
    case 0x6fdad8: fn_006fdad8(c); return true;
    case 0x6fdadc: fn_006fdadc(c); return true;
    case 0x6fdae2: fn_006fdae2(c); return true;
    case 0x6fdae9: fn_006fdae9(c); return true;
    case 0x6fdaf6: fn_006fdaf6(c); return true;
    case 0x6fdafd: fn_006fdafd(c); return true;
    case 0x6fdb01: fn_006fdb01(c); return true;
    case 0x6fdb0d: fn_006fdb0d(c); return true;
    case 0x6fdb11: fn_006fdb11(c); return true;
    case 0x6fdb13: fn_006fdb13(c); return true;
    case 0x6fdb2c: fn_006fdb2c(c); return true;
    case 0x6fdb38: fn_006fdb38(c); return true;
    case 0x6fdb50: fn_006fdb50(c); return true;
    case 0x6fdb5c: fn_006fdb5c(c); return true;
    case 0x6fdb67: fn_006fdb67(c); return true;
    case 0x6fdb77: fn_006fdb77(c); return true;
    case 0x6fdb7c: fn_006fdb7c(c); return true;
    case 0x6fdb84: fn_006fdb84(c); return true;
    case 0x6fdb8c: fn_006fdb8c(c); return true;
    case 0x6fdb90: fn_006fdb90(c); return true;
    case 0x6fdb93: fn_006fdb93(c); return true;
    case 0x6fdba0: fn_006fdba0(c); return true;
    case 0x6fdbb5: fn_006fdbb5(c); return true;
    case 0x6fdbe0: fn_006fdbe0(c); return true;
    case 0x6fdbf4: fn_006fdbf4(c); return true;
    case 0x6fdbfe: fn_006fdbfe(c); return true;
    case 0x6fdc0a: fn_006fdc0a(c); return true;
    case 0x6fdc12: fn_006fdc12(c); return true;
    case 0x6fdc20: fn_006fdc20(c); return true;
    case 0x6fdc36: fn_006fdc36(c); return true;
    case 0x6fdc58: fn_006fdc58(c); return true;
    case 0x6fdc68: fn_006fdc68(c); return true;
    case 0x6fdc81: fn_006fdc81(c); return true;
    case 0x6fdc8d: fn_006fdc8d(c); return true;
    case 0x6fdcad: fn_006fdcad(c); return true;
    case 0x6fdcb9: fn_006fdcb9(c); return true;
    case 0x6fdcd4: fn_006fdcd4(c); return true;
    case 0x6fdce1: fn_006fdce1(c); return true;
    case 0x6fdced: fn_006fdced(c); return true;
    case 0x6fdd0f: fn_006fdd0f(c); return true;
    case 0x6fdd23: fn_006fdd23(c); return true;
    case 0x6fdd6c: fn_006fdd6c(c); return true;
    case 0x6fdd73: fn_006fdd73(c); return true;
    case 0x6fdd8d: fn_006fdd8d(c); return true;
    case 0x6fdd9b: fn_006fdd9b(c); return true;
    case 0x6fddab: fn_006fddab(c); return true;
    case 0x6fddbe: fn_006fddbe(c); return true;
    case 0x6fddc1: fn_006fddc1(c); return true;
    case 0x6fddd7: fn_006fddd7(c); return true;
    case 0x6fdde2: fn_006fdde2(c); return true;
    case 0x6fddea: fn_006fddea(c); return true;
    case 0x6fddf2: fn_006fddf2(c); return true;
    case 0x6fde00: fn_006fde00(c); return true;
    case 0x6fde04: fn_006fde04(c); return true;
    case 0x6fde0c: fn_006fde0c(c); return true;
    case 0x6fde16: fn_006fde16(c); return true;
    case 0x6fde1d: fn_006fde1d(c); return true;
    case 0x6fde2f: fn_006fde2f(c); return true;
    case 0x6fde55: fn_006fde55(c); return true;
    case 0x6fde59: fn_006fde59(c); return true;
    case 0x6fde66: fn_006fde66(c); return true;
    case 0x6fde76: fn_006fde76(c); return true;
    case 0x6fde83: fn_006fde83(c); return true;
    case 0x6fde8d: fn_006fde8d(c); return true;
    case 0x6fde97: fn_006fde97(c); return true;
    case 0x6fdea3: fn_006fdea3(c); return true;
    case 0x6fdea7: fn_006fdea7(c); return true;
    case 0x6fdec2: fn_006fdec2(c); return true;
    case 0x6fdec9: fn_006fdec9(c); return true;
    case 0x6fded0: fn_006fded0(c); return true;
    case 0x6fdee0: fn_006fdee0(c); return true;
    case 0x6fdf06: fn_006fdf06(c); return true;
    case 0x6fdf0d: fn_006fdf0d(c); return true;
    case 0x6fdf1d: fn_006fdf1d(c); return true;
    case 0x6fdf25: fn_006fdf25(c); return true;
    case 0x6fdf35: fn_006fdf35(c); return true;
    case 0x6fdf3c: fn_006fdf3c(c); return true;
    case 0x6fdf46: fn_006fdf46(c); return true;
    case 0x6fdf4c: fn_006fdf4c(c); return true;
    case 0x6fdf60: fn_006fdf60(c); return true;
    case 0x6fdf6c: fn_006fdf6c(c); return true;
    case 0x6fdf76: fn_006fdf76(c); return true;
    case 0x6fdf7a: fn_006fdf7a(c); return true;
    case 0x6fdf82: fn_006fdf82(c); return true;
    case 0x6fdf88: fn_006fdf88(c); return true;
    case 0x6fdf9d: fn_006fdf9d(c); return true;
    case 0x6fdfa1: fn_006fdfa1(c); return true;
    case 0x6fdfb0: fn_006fdfb0(c); return true;
    case 0x6fdfb7: fn_006fdfb7(c); return true;
    case 0x6fdfc1: fn_006fdfc1(c); return true;
    case 0x6fdfcb: fn_006fdfcb(c); return true;
    case 0x6fdfdf: fn_006fdfdf(c); return true;
    case 0x6fdfeb: fn_006fdfeb(c); return true;
    case 0x6fdff5: fn_006fdff5(c); return true;
    case 0x6fdff9: fn_006fdff9(c); return true;
    case 0x6fe001: fn_006fe001(c); return true;
    case 0x6fe007: fn_006fe007(c); return true;
    case 0x6fe013: fn_006fe013(c); return true;
    case 0x6fe020: fn_006fe020(c); return true;
    case 0x6fe028: fn_006fe028(c); return true;
    case 0x6fe02e: fn_006fe02e(c); return true;
    case 0x6fe03c: fn_006fe03c(c); return true;
    case 0x6fe060: fn_006fe060(c); return true;
    case 0x6fe070: fn_006fe070(c); return true;
    case 0x6fe092: fn_006fe092(c); return true;
    case 0x6fe0a1: fn_006fe0a1(c); return true;
    case 0x6fe0ad: fn_006fe0ad(c); return true;
    case 0x6fe0cf: fn_006fe0cf(c); return true;
    case 0x6fe0f4: fn_006fe0f4(c); return true;
    case 0x6fe0ff: fn_006fe0ff(c); return true;
    case 0x6fe109: fn_006fe109(c); return true;
    case 0x6fe118: fn_006fe118(c); return true;
    case 0x6fe120: fn_006fe120(c); return true;
    case 0x6fe12f: fn_006fe12f(c); return true;
    case 0x6fe136: fn_006fe136(c); return true;
    case 0x6fe142: fn_006fe142(c); return true;
    case 0x6fe145: fn_006fe145(c); return true;
    case 0x6fe14b: fn_006fe14b(c); return true;
    case 0x6fe14f: fn_006fe14f(c); return true;
    case 0x6fe15d: fn_006fe15d(c); return true;
    case 0x6fe170: fn_006fe170(c); return true;
    case 0x6fe194: fn_006fe194(c); return true;
    case 0x6fe1df: fn_006fe1df(c); return true;
    case 0x6fe1ea: fn_006fe1ea(c); return true;
    case 0x6fe231: fn_006fe231(c); return true;
    case 0x6fe23b: fn_006fe23b(c); return true;
    case 0x6fe23f: fn_006fe23f(c); return true;
    case 0x6fe243: fn_006fe243(c); return true;
    case 0x6fe24b: fn_006fe24b(c); return true;
    case 0x6fe251: fn_006fe251(c); return true;
    case 0x6fe270: fn_006fe270(c); return true;
    case 0x6fe297: fn_006fe297(c); return true;
    case 0x6fe2b3: fn_006fe2b3(c); return true;
    case 0x6fe2bf: fn_006fe2bf(c); return true;
    case 0x6fe2c0: fn_006fe2c0(c); return true;
    case 0x6fe2d0: fn_006fe2d0(c); return true;
    case 0x6fe2da: fn_006fe2da(c); return true;
    case 0x6fe2e6: fn_006fe2e6(c); return true;
    case 0x6fe2ed: fn_006fe2ed(c); return true;
    case 0x6fe2f3: fn_006fe2f3(c); return true;
    case 0x6fe2ff: fn_006fe2ff(c); return true;
    case 0x6fe309: fn_006fe309(c); return true;
    case 0x6fe30d: fn_006fe30d(c); return true;
    case 0x6fe315: fn_006fe315(c); return true;
    case 0x6fe319: fn_006fe319(c); return true;
    case 0x6fe337: fn_006fe337(c); return true;
    case 0x6fe34c: fn_006fe34c(c); return true;
    case 0x6fe354: fn_006fe354(c); return true;
    case 0x6fe35e: fn_006fe35e(c); return true;
    case 0x6fe362: fn_006fe362(c); return true;
    case 0x6fe366: fn_006fe366(c); return true;
    case 0x6fe36e: fn_006fe36e(c); return true;
    case 0x6fe37c: fn_006fe37c(c); return true;
    case 0x6fe386: fn_006fe386(c); return true;
    case 0x6fe392: fn_006fe392(c); return true;
    case 0x6fe39c: fn_006fe39c(c); return true;
    case 0x6fe3a0: fn_006fe3a0(c); return true;
    case 0x6fe3a8: fn_006fe3a8(c); return true;
    case 0x6fe3c0: fn_006fe3c0(c); return true;
    case 0x6fe3d4: fn_006fe3d4(c); return true;
    case 0x6fe3df: fn_006fe3df(c); return true;
    case 0x6fe3f2: fn_006fe3f2(c); return true;
    case 0x6fe400: fn_006fe400(c); return true;
    case 0x6fe40d: fn_006fe40d(c); return true;
    case 0x6fe426: fn_006fe426(c); return true;
    case 0x6fe439: fn_006fe439(c); return true;
    case 0x6fe447: fn_006fe447(c); return true;
    case 0x6fe454: fn_006fe454(c); return true;
    case 0x6fe464: fn_006fe464(c); return true;
    case 0x6fe474: fn_006fe474(c); return true;
    case 0x6fe482: fn_006fe482(c); return true;
    case 0x6fe48f: fn_006fe48f(c); return true;
    case 0x6fe49f: fn_006fe49f(c); return true;
    case 0x6fe4af: fn_006fe4af(c); return true;
    case 0x6fe4bd: fn_006fe4bd(c); return true;
    case 0x6fe4ca: fn_006fe4ca(c); return true;
    case 0x6fe4db: fn_006fe4db(c); return true;
    case 0x6fe4ee: fn_006fe4ee(c); return true;
    case 0x6fe4fc: fn_006fe4fc(c); return true;
    case 0x6fe509: fn_006fe509(c); return true;
    case 0x6fe519: fn_006fe519(c); return true;
    case 0x6fe529: fn_006fe529(c); return true;
    case 0x6fe537: fn_006fe537(c); return true;
    case 0x6fe544: fn_006fe544(c); return true;
    case 0x6fe554: fn_006fe554(c); return true;
    case 0x6fe564: fn_006fe564(c); return true;
    case 0x6fe572: fn_006fe572(c); return true;
    case 0x6fe57f: fn_006fe57f(c); return true;
    case 0x6fe590: fn_006fe590(c); return true;
    case 0x6fe5a3: fn_006fe5a3(c); return true;
    case 0x6fe5b1: fn_006fe5b1(c); return true;
    case 0x6fe5be: fn_006fe5be(c); return true;
    case 0x6fe5ce: fn_006fe5ce(c); return true;
    case 0x6fe5de: fn_006fe5de(c); return true;
    case 0x6fe5ec: fn_006fe5ec(c); return true;
    case 0x6fe5f9: fn_006fe5f9(c); return true;
    case 0x6fe614: fn_006fe614(c); return true;
    case 0x6fe627: fn_006fe627(c); return true;
    case 0x6fe635: fn_006fe635(c); return true;
    case 0x6fe642: fn_006fe642(c); return true;
    case 0x6fe65e: fn_006fe65e(c); return true;
    case 0x6fe671: fn_006fe671(c); return true;
    case 0x6fe67f: fn_006fe67f(c); return true;
    case 0x6fe68c: fn_006fe68c(c); return true;
    case 0x6fe6a7: fn_006fe6a7(c); return true;
    case 0x6fe6ba: fn_006fe6ba(c); return true;
    case 0x6fe6c8: fn_006fe6c8(c); return true;
    case 0x6fe6d5: fn_006fe6d5(c); return true;
    case 0x6fe6f1: fn_006fe6f1(c); return true;
    case 0x6fe704: fn_006fe704(c); return true;
    case 0x6fe712: fn_006fe712(c); return true;
    case 0x6fe71f: fn_006fe71f(c); return true;
    case 0x6fe72d: fn_006fe72d(c); return true;
    case 0x6fe73b: fn_006fe73b(c); return true;
    case 0x6fe740: fn_006fe740(c); return true;
    case 0x6fe74f: fn_006fe74f(c); return true;
    case 0x6fe758: fn_006fe758(c); return true;
    case 0x6fe769: fn_006fe769(c); return true;
    case 0x6fe777: fn_006fe777(c); return true;
    case 0x6fe77f: fn_006fe77f(c); return true;
    case 0x6fe78a: fn_006fe78a(c); return true;
    case 0x6fe790: fn_006fe790(c); return true;
    case 0x6fe794: fn_006fe794(c); return true;
    case 0x6fe79d: fn_006fe79d(c); return true;
    case 0x6fe7a3: fn_006fe7a3(c); return true;
    case 0x6fe7ac: fn_006fe7ac(c); return true;
    case 0x6fe7b0: fn_006fe7b0(c); return true;
    case 0x6fe7ba: fn_006fe7ba(c); return true;
    case 0x6fe7bf: fn_006fe7bf(c); return true;
    case 0x6fe7c9: fn_006fe7c9(c); return true;
    case 0x6fe7d4: fn_006fe7d4(c); return true;
    case 0x6fe7e7: fn_006fe7e7(c); return true;
    case 0x6fe7f5: fn_006fe7f5(c); return true;
    case 0x6fe802: fn_006fe802(c); return true;
    case 0x6fe810: fn_006fe810(c); return true;
    case 0x6fe823: fn_006fe823(c); return true;
    case 0x6fe850: fn_006fe850(c); return true;
    case 0x6fe890: fn_006fe890(c); return true;
    case 0x6fe8a0: fn_006fe8a0(c); return true;
    case 0x6fe8b0: fn_006fe8b0(c); return true;
    case 0x6fe8c5: fn_006fe8c5(c); return true;
    case 0x6fe8ca: fn_006fe8ca(c); return true;
    case 0x6fe8cd: fn_006fe8cd(c); return true;
    case 0x6fe8d5: fn_006fe8d5(c); return true;
    case 0x6fe8e4: fn_006fe8e4(c); return true;
    case 0x6fe8ec: fn_006fe8ec(c); return true;
    case 0x6fe8ee: fn_006fe8ee(c); return true;
    case 0x6fe900: fn_006fe900(c); return true;
    case 0x6fe910: fn_006fe910(c); return true;
    case 0x6fe917: fn_006fe917(c); return true;
    case 0x6fe923: fn_006fe923(c); return true;
    case 0x6fe928: fn_006fe928(c); return true;
    case 0x6fe92b: fn_006fe92b(c); return true;
    case 0x6fe933: fn_006fe933(c); return true;
    case 0x6fe93e: fn_006fe93e(c); return true;
    case 0x6fe93f: fn_006fe93f(c); return true;
    case 0x6fe950: fn_006fe950(c); return true;
    case 0x6fe95e: fn_006fe95e(c); return true;
    case 0x6fe962: fn_006fe962(c); return true;
    case 0x6fe970: fn_006fe970(c); return true;
    case 0x6fe977: fn_006fe977(c); return true;
    case 0x6fe97c: fn_006fe97c(c); return true;
    case 0x6fe98c: fn_006fe98c(c); return true;
    case 0x6fe990: fn_006fe990(c); return true;
    case 0x6fe9a2: fn_006fe9a2(c); return true;
    case 0x6fe9a6: fn_006fe9a6(c); return true;
    case 0x6fe9ae: fn_006fe9ae(c); return true;
    case 0x6fe9b2: fn_006fe9b2(c); return true;
    case 0x6fe9b6: fn_006fe9b6(c); return true;
    case 0x6fe9c4: fn_006fe9c4(c); return true;
    case 0x6fe9c8: fn_006fe9c8(c); return true;
    case 0x6fe9d8: fn_006fe9d8(c); return true;
    case 0x6fe9ea: fn_006fe9ea(c); return true;
    case 0x6fe9ee: fn_006fe9ee(c); return true;
    case 0x6fe9f0: fn_006fe9f0(c); return true;
    case 0x6fe9f4: fn_006fe9f4(c); return true;
    case 0x6fe9f8: fn_006fe9f8(c); return true;
    case 0x6fea00: fn_006fea00(c); return true;
    case 0x6fea0b: fn_006fea0b(c); return true;
    case 0x6fea10: fn_006fea10(c); return true;
    case 0x6fea1c: fn_006fea1c(c); return true;
    case 0x6fea20: fn_006fea20(c); return true;
    case 0x6fea26: fn_006fea26(c); return true;
    case 0x6fea30: fn_006fea30(c); return true;
    case 0x6fea60: fn_006fea60(c); return true;
    case 0x6fea80: fn_006fea80(c); return true;
    case 0x6fea88: fn_006fea88(c); return true;
    case 0x6fea8f: fn_006fea8f(c); return true;
    case 0x6fea95: fn_006fea95(c); return true;
    case 0x6fea98: fn_006fea98(c); return true;
    case 0x6feaa0: fn_006feaa0(c); return true;
    case 0x6fead3: fn_006fead3(c); return true;
    case 0x6feada: fn_006feada(c); return true;
    case 0x6feaf6: fn_006feaf6(c); return true;
    case 0x6feb18: fn_006feb18(c); return true;
    case 0x6feb2d: fn_006feb2d(c); return true;
    case 0x6feb40: fn_006feb40(c); return true;
    case 0x6feb50: fn_006feb50(c); return true;
    case 0x6feb63: fn_006feb63(c); return true;
    case 0x6feb71: fn_006feb71(c); return true;
    case 0x6feb75: fn_006feb75(c); return true;
    case 0x6feb77: fn_006feb77(c); return true;
    case 0x6feb7b: fn_006feb7b(c); return true;
    case 0x6feb8c: fn_006feb8c(c); return true;
    case 0x6feba2: fn_006feba2(c); return true;
    case 0x6feba7: fn_006feba7(c); return true;
    case 0x6febaa: fn_006febaa(c); return true;
    case 0x6febb8: fn_006febb8(c); return true;
    case 0x6febc0: fn_006febc0(c); return true;
    case 0x6febd1: fn_006febd1(c); return true;
    case 0x6febdd: fn_006febdd(c); return true;
    case 0x6febfd: fn_006febfd(c); return true;
    case 0x6fec0f: fn_006fec0f(c); return true;
    case 0x6fec1b: fn_006fec1b(c); return true;
    case 0x6fec3b: fn_006fec3b(c); return true;
    case 0x6fec48: fn_006fec48(c); return true;
    case 0x6fec50: fn_006fec50(c); return true;
    case 0x6fec70: fn_006fec70(c); return true;
    case 0x6fec7c: fn_006fec7c(c); return true;
    case 0x6fec88: fn_006fec88(c); return true;
    case 0x6fec8f: fn_006fec8f(c); return true;
    case 0x6feca0: fn_006feca0(c); return true;
    case 0x6fecae: fn_006fecae(c); return true;
    case 0x6fecba: fn_006fecba(c); return true;
    case 0x6fecc1: fn_006fecc1(c); return true;
    case 0x6fecc5: fn_006fecc5(c); return true;
    case 0x6fecd0: fn_006fecd0(c); return true;
    case 0x6fecd7: fn_006fecd7(c); return true;
    case 0x6fecdd: fn_006fecdd(c); return true;
    case 0x6fecee: fn_006fecee(c); return true;
    case 0x6fed04: fn_006fed04(c); return true;
    case 0x6fed09: fn_006fed09(c); return true;
    case 0x6fed0c: fn_006fed0c(c); return true;
    case 0x6fed12: fn_006fed12(c); return true;
    case 0x6fed18: fn_006fed18(c); return true;
    case 0x6fed1a: fn_006fed1a(c); return true;
    case 0x6fed20: fn_006fed20(c); return true;
    case 0x6fed31: fn_006fed31(c); return true;
    case 0x6fed5b: fn_006fed5b(c); return true;
    case 0x6fed85: fn_006fed85(c); return true;
    case 0x6fed90: fn_006fed90(c); return true;
    case 0x6fed9a: fn_006fed9a(c); return true;
    case 0x6feda0: fn_006feda0(c); return true;
    case 0x6fedb0: fn_006fedb0(c); return true;
    case 0x6fedb4: fn_006fedb4(c); return true;
    case 0x6fedc0: fn_006fedc0(c); return true;
    case 0x6fedc8: fn_006fedc8(c); return true;
    case 0x6fee27: fn_006fee27(c); return true;
    case 0x6fee40: fn_006fee40(c); return true;
    case 0x6fee48: fn_006fee48(c); return true;
    case 0x6fee4f: fn_006fee4f(c); return true;
    case 0x6fee55: fn_006fee55(c); return true;
    case 0x6fee58: fn_006fee58(c); return true;
    case 0x6fee60: fn_006fee60(c); return true;
    case 0x6fee6d: fn_006fee6d(c); return true;
    case 0x6fee73: fn_006fee73(c); return true;
    case 0x6fee81: fn_006fee81(c); return true;
    case 0x6fee85: fn_006fee85(c); return true;
    case 0x6fee8b: fn_006fee8b(c); return true;
    case 0x6fee8f: fn_006fee8f(c); return true;
    case 0x6fee9f: fn_006fee9f(c); return true;
    case 0x6feea7: fn_006feea7(c); return true;
    case 0x6feea9: fn_006feea9(c); return true;
    case 0x6feeb0: fn_006feeb0(c); return true;
    case 0x6feec6: fn_006feec6(c); return true;
    case 0x6feed1: fn_006feed1(c); return true;
    case 0x6feee4: fn_006feee4(c); return true;
    case 0x6feef2: fn_006feef2(c); return true;
    case 0x6feeff: fn_006feeff(c); return true;
    case 0x6fef0d: fn_006fef0d(c); return true;
    case 0x6fef24: fn_006fef24(c); return true;
    case 0x6fef42: fn_006fef42(c); return true;
    case 0x6fef4d: fn_006fef4d(c); return true;
    case 0x6fef5e: fn_006fef5e(c); return true;
    case 0x6fef6c: fn_006fef6c(c); return true;
    case 0x6fef74: fn_006fef74(c); return true;
    case 0x6fef7f: fn_006fef7f(c); return true;
    case 0x6fef85: fn_006fef85(c); return true;
    case 0x6fef89: fn_006fef89(c); return true;
    case 0x6fef92: fn_006fef92(c); return true;
    case 0x6fef98: fn_006fef98(c); return true;
    case 0x6fefa1: fn_006fefa1(c); return true;
    case 0x6fefa5: fn_006fefa5(c); return true;
    case 0x6fefbc: fn_006fefbc(c); return true;
    case 0x6fefc0: fn_006fefc0(c); return true;
    case 0x6fefce: fn_006fefce(c); return true;
    case 0x6fefd0: fn_006fefd0(c); return true;
    case 0x6fefee: fn_006fefee(c); return true;
    case 0x6feff9: fn_006feff9(c); return true;
    case 0x6ff00a: fn_006ff00a(c); return true;
    case 0x6ff018: fn_006ff018(c); return true;
    case 0x6ff020: fn_006ff020(c); return true;
    case 0x6ff02b: fn_006ff02b(c); return true;
    case 0x6ff031: fn_006ff031(c); return true;
    case 0x6ff035: fn_006ff035(c); return true;
    case 0x6ff03e: fn_006ff03e(c); return true;
    case 0x6ff044: fn_006ff044(c); return true;
    case 0x6ff04d: fn_006ff04d(c); return true;
    case 0x6ff051: fn_006ff051(c); return true;
    case 0x6ff068: fn_006ff068(c); return true;
    case 0x6ff069: fn_006ff069(c); return true;
    case 0x6ff080: fn_006ff080(c); return true;
    case 0x6ff0b0: fn_006ff0b0(c); return true;
    case 0x6ff110: fn_006ff110(c); return true;
    case 0x6ff13d: fn_006ff13d(c); return true;
    case 0x6ff188: fn_006ff188(c); return true;
    case 0x6ff19b: fn_006ff19b(c); return true;
    case 0x6ff1b2: fn_006ff1b2(c); return true;
    case 0x6ff1c5: fn_006ff1c5(c); return true;
    case 0x6ff1e0: fn_006ff1e0(c); return true;
    case 0x6ff1eb: fn_006ff1eb(c); return true;
    case 0x6ff1f7: fn_006ff1f7(c); return true;
    case 0x6ff1fe: fn_006ff1fe(c); return true;
    case 0x6ff210: fn_006ff210(c); return true;
    case 0x6ff220: fn_006ff220(c); return true;
    case 0x6ff250: fn_006ff250(c); return true;
    case 0x6ff25f: fn_006ff25f(c); return true;
    case 0x6ff263: fn_006ff263(c); return true;
    case 0x6ff26d: fn_006ff26d(c); return true;
    case 0x6ff271: fn_006ff271(c); return true;
    case 0x6ff275: fn_006ff275(c); return true;
    case 0x6ff27d: fn_006ff27d(c); return true;
    case 0x6ff283: fn_006ff283(c); return true;
    case 0x6ff28d: fn_006ff28d(c); return true;
    case 0x6ff2a0: fn_006ff2a0(c); return true;
    case 0x6ff2ad: fn_006ff2ad(c); return true;
    case 0x6ff2bd: fn_006ff2bd(c); return true;
    case 0x6ff2c4: fn_006ff2c4(c); return true;
    case 0x6ff2cb: fn_006ff2cb(c); return true;
    case 0x6ff2d7: fn_006ff2d7(c); return true;
    case 0x6ff2e5: fn_006ff2e5(c); return true;
    case 0x6ff2ec: fn_006ff2ec(c); return true;
    case 0x6ff2ee: fn_006ff2ee(c); return true;
    case 0x6ff2f4: fn_006ff2f4(c); return true;
    case 0x6ff2f7: fn_006ff2f7(c); return true;
    case 0x6ff310: fn_006ff310(c); return true;
    case 0x6ff3b6: fn_006ff3b6(c); return true;
    case 0x6ff3c0: fn_006ff3c0(c); return true;
    case 0x6ff3f3: fn_006ff3f3(c); return true;
    case 0x6ff461: fn_006ff461(c); return true;
    case 0x6ff471: fn_006ff471(c); return true;
    case 0x6ff483: fn_006ff483(c); return true;
    case 0x6ff491: fn_006ff491(c); return true;
    case 0x6ff493: fn_006ff493(c); return true;
    case 0x6ff495: fn_006ff495(c); return true;
    case 0x6ff49a: fn_006ff49a(c); return true;
    case 0x6ff4b0: fn_006ff4b0(c); return true;
    case 0x6ff4c0: fn_006ff4c0(c); return true;
    case 0x6ff4c8: fn_006ff4c8(c); return true;
    case 0x6ff4cf: fn_006ff4cf(c); return true;
    case 0x6ff4d5: fn_006ff4d5(c); return true;
    case 0x6ff4d8: fn_006ff4d8(c); return true;
    case 0x6ff600: fn_006ff600(c); return true;
    case 0x6ff62d: fn_006ff62d(c); return true;
    case 0x6ff637: fn_006ff637(c); return true;
    case 0x6ff63b: fn_006ff63b(c); return true;
    case 0x6ff63f: fn_006ff63f(c); return true;
    case 0x6ff647: fn_006ff647(c); return true;
    case 0x6ff656: fn_006ff656(c); return true;
    case 0x6ff730: fn_006ff730(c); return true;
    case 0x6ff74d: fn_006ff74d(c); return true;
    case 0x6ff754: fn_006ff754(c); return true;
    case 0x6ff767: fn_006ff767(c); return true;
    case 0x6ff77d: fn_006ff77d(c); return true;
    case 0x6ff78d: fn_006ff78d(c); return true;
    case 0x6ff794: fn_006ff794(c); return true;
    case 0x6ff7a7: fn_006ff7a7(c); return true;
    case 0x6ff7bd: fn_006ff7bd(c); return true;
    case 0x6ff7cd: fn_006ff7cd(c); return true;
    case 0x6ff7e0: fn_006ff7e0(c); return true;
    case 0x6ff7f0: fn_006ff7f0(c); return true;
    case 0x6ff7fb: fn_006ff7fb(c); return true;
    case 0x6ff807: fn_006ff807(c); return true;
    case 0x6ff80b: fn_006ff80b(c); return true;
    case 0x6ff816: fn_006ff816(c); return true;
    case 0x6ff81e: fn_006ff81e(c); return true;
    case 0x6ff826: fn_006ff826(c); return true;
    case 0x6ff831: fn_006ff831(c); return true;
    case 0x6ff88f: fn_006ff88f(c); return true;
    case 0x6ff893: fn_006ff893(c); return true;
    case 0x6ff8ab: fn_006ff8ab(c); return true;
    case 0x6ff8c5: fn_006ff8c5(c); return true;
    case 0x6ff8da: fn_006ff8da(c); return true;
    case 0x6ff8ea: fn_006ff8ea(c); return true;
    case 0x6ff8ff: fn_006ff8ff(c); return true;
    case 0x6ff90b: fn_006ff90b(c); return true;
    case 0x6ff950: fn_006ff950(c); return true;
    case 0x6ff974: fn_006ff974(c); return true;
    case 0x6ff980: fn_006ff980(c); return true;
    case 0x6ff987: fn_006ff987(c); return true;
    case 0x6ff990: fn_006ff990(c); return true;
    case 0x6ff9a3: fn_006ff9a3(c); return true;
    case 0x6ff9ab: fn_006ff9ab(c); return true;
    case 0x6ff9af: fn_006ff9af(c); return true;
    case 0x6ff9b1: fn_006ff9b1(c); return true;
    case 0x6ff9c0: fn_006ff9c0(c); return true;
    case 0x6ff9c4: fn_006ff9c4(c); return true;
    case 0x6ff9ce: fn_006ff9ce(c); return true;
    case 0x6ff9d2: fn_006ff9d2(c); return true;
    case 0x6ff9d6: fn_006ff9d6(c); return true;
    case 0x6ff9de: fn_006ff9de(c); return true;
    case 0x6ff9e5: fn_006ff9e5(c); return true;
    case 0x6ff9ef: fn_006ff9ef(c); return true;
    case 0x6ff9f7: fn_006ff9f7(c); return true;
    case 0x6ffa10: fn_006ffa10(c); return true;
    case 0x6ffa18: fn_006ffa18(c); return true;
    case 0x6ffa30: fn_006ffa30(c); return true;
    case 0x6ffa40: fn_006ffa40(c); return true;
    case 0x6ffa50: fn_006ffa50(c); return true;
    case 0x6ffa71: fn_006ffa71(c); return true;
    case 0x6ffa86: fn_006ffa86(c); return true;
    case 0x6ffa8d: fn_006ffa8d(c); return true;
    case 0x6ffa95: fn_006ffa95(c); return true;
    case 0x6ffa97: fn_006ffa97(c); return true;
    case 0x6ffaac: fn_006ffaac(c); return true;
    case 0x6ffad0: fn_006ffad0(c); return true;
    case 0x6ffaee: fn_006ffaee(c); return true;
    case 0x6ffb01: fn_006ffb01(c); return true;
    case 0x6ffb08: fn_006ffb08(c); return true;
    case 0x6ffb10: fn_006ffb10(c); return true;
    case 0x6ffb70: fn_006ffb70(c); return true;
    case 0x6ffb84: fn_006ffb84(c); return true;
    case 0x6ffb86: fn_006ffb86(c); return true;
    case 0x6ffb96: fn_006ffb96(c); return true;
    case 0x6ffb99: fn_006ffb99(c); return true;
    case 0x6ffba9: fn_006ffba9(c); return true;
    case 0x6ffbac: fn_006ffbac(c); return true;
    case 0x6ffbb0: fn_006ffbb0(c); return true;
    case 0x6ffbc0: fn_006ffbc0(c); return true;
    case 0x6ffbc7: fn_006ffbc7(c); return true;
    case 0x6ffbd2: fn_006ffbd2(c); return true;
    case 0x6ffbf7: fn_006ffbf7(c); return true;
    case 0x6ffc10: fn_006ffc10(c); return true;
    case 0x6ffc20: fn_006ffc20(c); return true;
    case 0x6ffc27: fn_006ffc27(c); return true;
    case 0x6ffc32: fn_006ffc32(c); return true;
    case 0x6ffc5e: fn_006ffc5e(c); return true;
    case 0x6ffc70: fn_006ffc70(c); return true;
    case 0x6ffc94: fn_006ffc94(c); return true;
    case 0x6ffcb3: fn_006ffcb3(c); return true;
    case 0x6ffcd2: fn_006ffcd2(c); return true;
    case 0x6ffce0: fn_006ffce0(c); return true;
    case 0x6ffd05: fn_006ffd05(c); return true;
    case 0x6ffd1f: fn_006ffd1f(c); return true;
    case 0x6ffd39: fn_006ffd39(c); return true;
    case 0x6ffd53: fn_006ffd53(c); return true;
    case 0x6ffd60: fn_006ffd60(c); return true;
    case 0x6ffd69: fn_006ffd69(c); return true;
    case 0x6ffe25: fn_006ffe25(c); return true;
    case 0x6ffe40: fn_006ffe40(c); return true;
    case 0x6ffe50: fn_006ffe50(c); return true;
    case 0x6ffe81: fn_006ffe81(c); return true;
    case 0x6ffe93: fn_006ffe93(c); return true;
    case 0x6ffeb0: fn_006ffeb0(c); return true;
    case 0x6ffec3: fn_006ffec3(c); return true;
    case 0x6fff50: fn_006fff50(c); return true;
    case 0x6fff70: fn_006fff70(c); return true;
    case 0x6fff82: fn_006fff82(c); return true;
    case 0x6fff89: fn_006fff89(c); return true;
    case 0x6fff98: fn_006fff98(c); return true;
    case 0x6fffb0: fn_006fffb0(c); return true;
    case 0x6fffc0: fn_006fffc0(c); return true;
    case 0x6fffd0: fn_006fffd0(c); return true;
    case 0x6fffd8: fn_006fffd8(c); return true;
    case 0x6fffdf: fn_006fffdf(c); return true;
    case 0x6fffe5: fn_006fffe5(c); return true;
    case 0x6fffe8: fn_006fffe8(c); return true;
    case 0x6ffff0: fn_006ffff0(c); return true;
    default: return false;
    }
}
