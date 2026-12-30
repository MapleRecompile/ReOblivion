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
__attribute__((noinline)) void fn_004e670d(X86 *RECOMP_CTX c) {
    {   /* 004e670d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[7];  /* 004e670e MOV EAX,EDI */
    {   /* 004e6710 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e6711 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004e6712 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004e6715 RET 0x4 */
}
__attribute__((noinline)) void fn_004e6718(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 004e6718 MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x4e671bu; recomp_jump(c, 0x4e66b6u); return;  /* 004e671b JMP 0x4e66b6 */
}
__attribute__((noinline)) void fn_004e671d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 004e671d MOV EAX,EDI */
    {   /* 004e671f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e6720 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004e6721 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004e6724 RET 0x4 */
}
__attribute__((noinline)) void fn_004e6730(X86 *RECOMP_CTX c) {
    {   /* 004e6730 SUB ESP,0x14 */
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
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004e6733 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 004e6737 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 004e6739 MOV dword ptr [ESP + 0x8],ECX */
    if (c->eflags_zf) { c->eip = 0x4e673du; recomp_jump(c, 0x4e6c68u); return; }  /* 004e673d JE 0x4e6c68 */
    c->eip = 0x4e673du; recomp_jump(c, 0x4e6743u); return;
}
__attribute__((noinline)) void fn_004e6743(X86 *RECOMP_CTX c) {
    {   /* 004e6743 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e6744 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e6745 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e6746 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 004e6747 MOV EDI,dword ptr [ESP + 0x28] */
    fpush(c, (double)rdf32(c->r[7]));  /* 004e674b FLD float ptr [EDI] */
    {   /* 004e674d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e674f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e6754u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4e674fu; recomp_jump(c, 0x4e6754u); return;
}
__attribute__((noinline)) void fn_004e6754(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 004e6754 FLD float ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 004e6757 MOV EBX,EAX */
    c->r[3] = sar32_f(c, c->r[3], 0xcu);  /* 004e6759 SAR EBX,0xc */
    {   /* 004e675c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e6761u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4e675cu; recomp_jump(c, 0x4e6761u); return;
}
__attribute__((noinline)) void fn_004e6761(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004e6761 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[5] = c->r[0];  /* 004e6765 MOV EBP,EAX */
    c->r[5] = sar32_f(c, c->r[5], 0xcu);  /* 004e6767 SAR EBP,0xc */
    {   /* 004e676a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e676b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e676c CALL 0x4e5e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e6771u);
        recomp_call(c, 0x4e5e90u);
    }
    c->eip = 0x4e676cu; recomp_jump(c, 0x4e6771u); return;
}
__attribute__((noinline)) void fn_004e6771(X86 *RECOMP_CTX c) {
    {   /* 004e6771 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e6773u; recomp_jump(c, 0x4e67a0u); return; }  /* 004e6773 JE 0x4e67a0 */
    c->eip = 0x4e6773u; recomp_jump(c, 0x4e6775u); return;
}
__attribute__((noinline)) void fn_004e6775(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 004e6775 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 004e6779 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 004e677d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 004e677e MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 004e6782 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 004e6783 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 004e6787 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 004e6788 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 004e678c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e678d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e678e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004e678f MOV ECX,EAX */
    {   /* 004e6791 CALL 0x4c4040 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e6796u);
        recomp_call(c, 0x4c4040u);
    }
    c->eip = 0x4e6791u; recomp_jump(c, 0x4e6796u); return;
}
bool unit_004e670d(X86* c, uint32_t va) {
    switch (va) {
    case 0x4e670d: fn_004e670d(c); return true;
    case 0x4e6718: fn_004e6718(c); return true;
    case 0x4e671d: fn_004e671d(c); return true;
    case 0x4e6730: fn_004e6730(c); return true;
    case 0x4e6743: fn_004e6743(c); return true;
    case 0x4e6754: fn_004e6754(c); return true;
    case 0x4e6761: fn_004e6761(c); return true;
    case 0x4e6771: fn_004e6771(c); return true;
    case 0x4e6775: fn_004e6775(c); return true;
    default: return false;
    }
}
