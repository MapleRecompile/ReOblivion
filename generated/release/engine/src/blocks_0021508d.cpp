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
__attribute__((noinline)) void fn_0061508d(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x24u)));  /* 0061508d MOVZX ECX,word ptr [ESP + 0x24] */
    {   /* 00615092 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 00615093 MOV EAX,dword ptr [EDI] */
    {   /* 00615095 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615096 PUSH 0x1d4 */
        uint32_t v_ = 0x1d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061509b SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    {   /* 0061509d PUSH 0xa2dec8 */
        uint32_t v_ = 0xa2dec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150a2 ADD ECX,EBX */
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
    {   /* 006150a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150a5 PUSH 0x9eeeb8 */
        uint32_t v_ = 0x9eeeb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150aa CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6150afu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x6150aau; recomp_jump(c, 0x6150afu); return;
}
__attribute__((noinline)) void fn_006150af(X86 *RECOMP_CTX c) {
    {   /* 006150af ADD ESP,0x20 */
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
    {   /* 006150b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006150b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006150b4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006150b5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006150b6 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006150ba MOV dword ptr FS:[0x0],ECX */
    {   /* 006150c1 ADD ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006150c4 RET */
}
__attribute__((noinline)) void fn_006150c5(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 006150c5 MOVZX EAX,word ptr [ESP + 0x1c] */
    c->r[2] = (c->r[0] + c->r[3]);  /* 006150ca LEA EDX,dword ptr [EAX + EBX*0x1] */
    {   /* 006150cd CMP ESI,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6150cfu; recomp_jump(c, 0x6150efu); return; }  /* 006150cf JBE 0x6150ef */
    c->eip = 0x6150cfu; recomp_jump(c, 0x6150d1u); return;
}
__attribute__((noinline)) void fn_006150d1(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 006150d1 MOVZX EDX,byte ptr [ECX + 0x80] */
    {   /* 006150d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150d9 PUSH 0x1d4 */
        uint32_t v_ = 0x1d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150de SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 006150e0 PUSH 0xa2dec8 */
        uint32_t v_ = 0xa2dec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150e5 SUB ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 006150e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150e8 PUSH 0x9eee60 */
        uint32_t v_ = 0x9eee60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6150edu; recomp_jump(c, 0x61510du); return;  /* 006150ed JMP 0x61510d */
}
__attribute__((noinline)) void fn_006150ef(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x6150efu; recomp_jump(c, 0x615115u); return; }  /* 006150ef JAE 0x615115 */
    c->eip = 0x6150efu; recomp_jump(c, 0x6150f1u); return;
}
__attribute__((noinline)) void fn_006150f1(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 006150f1 MOVZX ECX,byte ptr [ECX + 0x80] */
    {   /* 006150f8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150f9 PUSH 0x1d4 */
        uint32_t v_ = 0x1d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006150fe SUB EAX,ESI */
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
    {   /* 00615100 PUSH 0xa2dec8 */
        uint32_t v_ = 0xa2dec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615105 ADD EAX,EBX */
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
    {   /* 00615107 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615108 PUSH 0x9eee08 */
        uint32_t v_ = 0x9eee08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x615108u; recomp_jump(c, 0x61510du); return;
}
__attribute__((noinline)) void fn_0061510d(X86 *RECOMP_CTX c) {
    {   /* 0061510d CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x615112u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x61510du; recomp_jump(c, 0x615112u); return;
}
__attribute__((noinline)) void fn_00615112(X86 *RECOMP_CTX c) {
    {   /* 00615112 ADD ESP,0x14 */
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
    c->eip = 0x615112u; recomp_jump(c, 0x615115u); return;
}
__attribute__((noinline)) void fn_00615115(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00615115 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 00615119 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0061511a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0061511b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0061511c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0061511d MOV dword ptr FS:[0x0],ECX */
    {   /* 00615124 ADD ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00615127 RET */
}
__attribute__((noinline)) void fn_00615130(X86 *RECOMP_CTX c) {
    {   /* 00615130 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615132 PUSH 0x98467b */
        uint32_t v_ = 0x98467bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00615137 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0061513d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0061513e MOV dword ptr FS:[0x0],ESP */
    {   /* 00615145 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615146 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00615147 MOV ESI,ECX */
    {   /* 00615149 CALL 0x55bb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x61514eu);
        recomp_call(c, 0x55bb70u);
    }
    c->eip = 0x615149u; recomp_jump(c, 0x61514eu); return;
}
__attribute__((noinline)) void fn_0061514e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0061514e MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 00615151 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615153 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615158 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061515d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061515f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615160 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x615165u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x615160u; recomp_jump(c, 0x615165u); return;
}
__attribute__((noinline)) void fn_00615165(X86 *RECOMP_CTX c) {
    {   /* 00615165 ADD ESP,0x4 */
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
    {   /* 00615168 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615169 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x61516eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x615169u; recomp_jump(c, 0x61516eu); return;
}
__attribute__((noinline)) void fn_0061516e(X86 *RECOMP_CTX c) {
    {   /* 0061516e ADD ESP,0x14 */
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
    {   /* 00615171 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615173 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615178 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0061517d MOV dword ptr [ESI + 0x48],EAX */
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 00615180 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 00615183 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615185 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615186 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x61518bu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x615186u; recomp_jump(c, 0x61518bu); return;
}
__attribute__((noinline)) void fn_0061518b(X86 *RECOMP_CTX c) {
    {   /* 0061518b ADD ESP,0x4 */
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
    {   /* 0061518e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061518f CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x615194u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x61518fu; recomp_jump(c, 0x615194u); return;
}
__attribute__((noinline)) void fn_00615194(X86 *RECOMP_CTX c) {
    {   /* 00615194 ADD ESP,0x14 */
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
    {   /* 00615197 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00615199 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061519e PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 006151a3 MOV dword ptr [ESI + 0x5c],EAX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 006151a6 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 006151a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006151ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006151ac CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6151b1u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x6151acu; recomp_jump(c, 0x6151b1u); return;
}
bool unit_0061508d(X86* c, uint32_t va) {
    switch (va) {
    case 0x61508d: fn_0061508d(c); return true;
    case 0x6150af: fn_006150af(c); return true;
    case 0x6150c5: fn_006150c5(c); return true;
    case 0x6150d1: fn_006150d1(c); return true;
    case 0x6150ef: fn_006150ef(c); return true;
    case 0x6150f1: fn_006150f1(c); return true;
    case 0x61510d: fn_0061510d(c); return true;
    case 0x615112: fn_00615112(c); return true;
    case 0x615115: fn_00615115(c); return true;
    case 0x615130: fn_00615130(c); return true;
    case 0x61514e: fn_0061514e(c); return true;
    case 0x615165: fn_00615165(c); return true;
    case 0x61516e: fn_0061516e(c); return true;
    case 0x61518b: fn_0061518b(c); return true;
    case 0x615194: fn_00615194(c); return true;
    default: return false;
    }
}
