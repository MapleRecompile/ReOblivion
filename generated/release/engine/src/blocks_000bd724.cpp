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
__attribute__((noinline)) void fn_004bd724(X86 *RECOMP_CTX c) {
L_004bd724: ;
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bd724 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[1] = rd32((c->r[1] + c->r[5] + 0x40u));  /* 004bd727 MOV ECX,dword ptr [ECX + EBP*0x1 + 0x40] */
    wr32((c->r[0] + c->r[1]), (uint32_t)(c->r[2]));  /* 004bd72b MOV dword ptr [EAX + ECX*0x1],EDX */
    {   /* 004bd72e ADD EAX,0x4 */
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
    {   /* 004bd731 ADD EDX,0x20 */
        uint32_t a_ = c->r[2], b_ = 0x20u;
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
    {   /* 004bd734 CMP EAX,0x484 */
        uint32_t a_ = c->r[0], b_ = 0x484u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x004bd724u); }  /* 004bd739 JL 0x4bd724 */
    c->eip = 0x4bd739u; recomp_jump(c, 0x4bd73bu); return;
}
__attribute__((noinline)) void fn_004bd73b(X86 *RECOMP_CTX c) {
    {   /* 004bd73b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd73d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd742u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4bd73du; recomp_jump(c, 0x4bd742u); return;
}
__attribute__((noinline)) void fn_004bd742(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bd742 MOV EDX,dword ptr [EBX + 0x24] */
    wr32((c->r[2] + c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 004bd745 MOV dword ptr [EDX + EBP*0x1 + 0x30],EAX */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bd749 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[5] + 0x30u));  /* 004bd74c MOV EDX,dword ptr [ECX + EBP*0x1 + 0x30] */
    {   /* 004bd750 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 004bd752 MOV dword ptr [EDX],EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 004bd754 MOV dword ptr [EDX + 0x4],EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 004bd757 MOV dword ptr [EDX + 0x8],EAX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 004bd75a MOV dword ptr [EDX + 0xc],EAX */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 004bd75d MOV dword ptr [EDX + 0x10],EAX */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[0]));  /* 004bd760 MOV dword ptr [EDX + 0x14],EAX */
    {   /* 004bd763 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 004bd766 ADD ESP,0x4 */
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
    {   /* 004bd769 CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[2] + 0x18u), (uint32_t)(c->r[0]));  /* 004bd76c MOV dword ptr [EDX + 0x18],EAX */
    wr32((c->r[2] + 0x1cu), (uint32_t)(c->r[0]));  /* 004bd76f MOV dword ptr [EDX + 0x1c],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bd772u; recomp_jump(c, 0x4bd623u); return; }  /* 004bd772 JL 0x4bd623 */
    c->eip = 0x4bd772u; recomp_jump(c, 0x4bd778u); return;
}
__attribute__((noinline)) void fn_004bd778(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bd778 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004bd77c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bd77d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bd77e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004bd77f MOV AL,0x1 */
    {   /* 004bd781 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004bd782 MOV dword ptr FS:[0x0],ECX */
    {   /* 004bd789 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bd78c RET */
}
__attribute__((noinline)) void fn_004bd790(X86 *RECOMP_CTX c) {
    {   /* 004bd790 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd792 PUSH 0x97ac44 */
        uint32_t v_ = 0x97ac44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004bd797 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004bd79d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004bd79e MOV dword ptr FS:[0x0],ESP */
    {   /* 004bd7a5 SUB ESP,0x78 */
        uint32_t a_ = c->r[4], b_ = 0x78u;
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
    {   /* 004bd7a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd7a9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bd7ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004bd7ac MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 004bd7ae MOV dword ptr [ESP + 0x8],EBX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004bd7b2 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004bd7b5 CMP dword ptr [EAX],0x0 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004bd7b8 MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x4bd7bcu; recomp_jump(c, 0x4bdf4cu); return; }  /* 004bd7bc JE 0x4bdf4c */
    c->eip = 0x4bd7bcu; recomp_jump(c, 0x4bd7c2u); return;
}
__attribute__((noinline)) void fn_004bd7c2(X86 *RECOMP_CTX c) {
    {   /* 004bd7c2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd7c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd7c4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 004bd7c6 MOV dword ptr [ESP + 0x18],EDI */
    c->r[3] = c->r[3];  /* 004bd7ca LEA EBX,dword ptr [EBX] */
    c->eip = 0x4bd7cau; recomp_jump(c, 0x4bd7d0u); return;
}
__attribute__((noinline)) void fn_004bd7d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bd7d0 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 004bd7d4 MOV ECX,dword ptr [ECX + 0x20] */
    {   /* 004bd7d7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd7d9u; recomp_jump(c, 0x4bdf1bu); return; }  /* 004bd7d9 JE 0x4bdf1b */
    c->eip = 0x4bd7d9u; recomp_jump(c, 0x4bd7dfu); return;
}
__attribute__((noinline)) void fn_004bd7df(X86 *RECOMP_CTX c) {
    {   /* 004bd7df CMP EDI,0x4 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4bd7e2u; recomp_jump(c, 0x4bdf1bu); return; }  /* 004bd7e2 JGE 0x4bdf1b */
    c->eip = 0x4bd7e2u; recomp_jump(c, 0x4bd7e8u); return;
}
__attribute__((noinline)) void fn_004bd7e8(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x2u);  /* 004bd7e8 LEA ESI,dword ptr [EDI + 0x2] */
    {   /* 004bd7eb CALL 0x4e5490 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd7f0u);
        recomp_call(c, 0x4e5490u);
    }
    c->eip = 0x4bd7ebu; recomp_jump(c, 0x4bd7f0u); return;
}
__attribute__((noinline)) void fn_004bd7f0(X86 *RECOMP_CTX c) {
    {   /* 004bd7f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd7f2u; recomp_jump(c, 0x4bd820u); return; }  /* 004bd7f2 JE 0x4bd820 */
    c->eip = 0x4bd7f2u; recomp_jump(c, 0x4bd7f4u); return;
}
__attribute__((noinline)) void fn_004bd7f4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 004bd7f4 MOVZX EDX,word ptr [EAX + 0x20a] */
    {   /* 004bd7fb CMP EDX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4bd7fdu; recomp_jump(c, 0x4bd820u); return; }  /* 004bd7fd JBE 0x4bd820 */
    c->eip = 0x4bd7fdu; recomp_jump(c, 0x4bd7ffu); return;
}
__attribute__((noinline)) void fn_004bd7ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x204u));  /* 004bd7ff MOV EAX,dword ptr [EAX + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 004bd805 MOV EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 004bd808 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd80au; recomp_jump(c, 0x4bd820u); return; }  /* 004bd80a JE 0x4bd820 */
    c->eip = 0x4bd80au; recomp_jump(c, 0x4bd80cu); return;
}
__attribute__((noinline)) void fn_004bd80c(X86 *RECOMP_CTX c) {
    {   /* 004bd80c CMP word ptr [EAX + 0x20a],0x0 */
        uint32_t ad_ = (c->r[0] + 0x20au);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4bd814u; recomp_jump(c, 0x4bd820u); return; }  /* 004bd814 JBE 0x4bd820 */
    c->eip = 0x4bd814u; recomp_jump(c, 0x4bd816u); return;
}
__attribute__((noinline)) void fn_004bd816(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x204u));  /* 004bd816 MOV ECX,dword ptr [EAX + 0x204] */
    c->r[5] = rd32(c->r[1]);  /* 004bd81c MOV EBP,dword ptr [ECX] */
    c->eip = 0x4bd81eu; recomp_jump(c, 0x4bd822u); return;  /* 004bd81e JMP 0x4bd822 */
}
__attribute__((noinline)) void fn_004bd820(X86 *RECOMP_CTX c) {
    {   /* 004bd820 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd820u; recomp_jump(c, 0x4bd822u); return;
}
__attribute__((noinline)) void fn_004bd822(X86 *RECOMP_CTX c) {
    {   /* 004bd822 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 004bd824 MOV dword ptr [ESP + 0x20],EBP */
    if (c->eflags_zf) { c->eip = 0x4bd828u; recomp_jump(c, 0x4bdf1bu); return; }  /* 004bd828 JE 0x4bdf1b */
    c->eip = 0x4bd828u; recomp_jump(c, 0x4bd82eu); return;
}
__attribute__((noinline)) void fn_004bd82e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x98u))) & 0xffu);  /* 004bd82e MOV AL,byte ptr [ESP + 0x98] */
    {   /* 004bd835 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd837u; recomp_jump(c, 0x4bdef7u); return; }  /* 004bd837 JE 0x4bdef7 */
    c->eip = 0x4bd837u; recomp_jump(c, 0x4bd83du); return;
}
__attribute__((noinline)) void fn_004bd83d(X86 *RECOMP_CTX c) {
    {   /* 004bd83d CMP word ptr [EBP + 0x20a],0x0 */
        uint32_t ad_ = (c->r[5] + 0x20au);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4bd845u; recomp_jump(c, 0x4bdef7u); return; }  /* 004bd845 JBE 0x4bdef7 */
    c->eip = 0x4bd845u; recomp_jump(c, 0x4bd84bu); return;
}
__attribute__((noinline)) void fn_004bd84b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x204u));  /* 004bd84b MOV EDX,dword ptr [EBP + 0x204] */
    c->r[1] = rd32(c->r[2]);  /* 004bd851 MOV ECX,dword ptr [EDX] */
    {   /* 004bd853 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd855u; recomp_jump(c, 0x4bdef7u); return; }  /* 004bd855 JE 0x4bdef7 */
    c->eip = 0x4bd855u; recomp_jump(c, 0x4bd85bu); return;
}
__attribute__((noinline)) void fn_004bd85b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004bd85b MOV EAX,dword ptr [ECX] */
    {   /* 004bd85d CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x4bd860u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bd85du; recomp_jump(c, 0x4bd860u); return;
}
__attribute__((noinline)) void fn_004bd860(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bd860 MOV ESI,EAX */
    {   /* 004bd862 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd864u; recomp_jump(c, 0x4bdef7u); return; }  /* 004bd864 JE 0x4bdef7 */
    c->eip = 0x4bd864u; recomp_jump(c, 0x4bd86au); return;
}
__attribute__((noinline)) void fn_004bd86a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 004bd86a MOV EAX,dword ptr [ESI + 0x208] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 004bd870 MOV CX,word ptr [EAX + 0x8] */
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 004bd874 MOV EDX,dword ptr [EAX + 0x1c] */
    c->r[1] = (uint32_t)((uint16_t)c->r[1]);  /* 004bd877 MOVZX ECX,CX */
    {   /* 004bd87a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd87b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0xcu);  /* 004bd87c LEA ECX,dword ptr [EAX + 0xc] */
    {   /* 004bd87f CALL 0x749860 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd884u);
        recomp_call(c, 0x749860u);
    }
    c->eip = 0x4bd87fu; recomp_jump(c, 0x4bd884u); return;
}
__attribute__((noinline)) void fn_004bd884(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 004bd884 MOV EAX,dword ptr [ESI + 0x208] */
    {   /* 004bd88a OR byte ptr [EAX + 0x2e],0xf */
        uint32_t ad_ = (c->r[0] + 0x2eu);
        uint32_t r_ = (rd8(ad_) | 0xfu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bd88e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004bd890 MOV ECX,ESI */
    {   /* 004bd892 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd897u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x4bd892u; recomp_jump(c, 0x4bd897u); return;
}
__attribute__((noinline)) void fn_004bd897(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bd897 MOV ESI,EAX */
    {   /* 004bd899 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd89bu; recomp_jump(c, 0x4bd8bcu); return; }  /* 004bd89b JE 0x4bd8bc */
    c->eip = 0x4bd89bu; recomp_jump(c, 0x4bd89du); return;
}
__attribute__((noinline)) void fn_004bd89d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004bd89d MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004bd89f MOV ECX,ESI */
    {   /* 004bd8a1 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x4bd8a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bd8a1u; recomp_jump(c, 0x4bd8a4u); return;
}
__attribute__((noinline)) void fn_004bd8a4(X86 *RECOMP_CTX c) {
    {   /* 004bd8a4 CMP EAX,0x5 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bd8a7u; recomp_jump(c, 0x4bd8bcu); return; }  /* 004bd8a7 JL 0x4bd8bc */
    c->eip = 0x4bd8a7u; recomp_jump(c, 0x4bd8a9u); return;
}
__attribute__((noinline)) void fn_004bd8a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004bd8a9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004bd8ab MOV ECX,ESI */
    {   /* 004bd8ad CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x4bd8b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bd8adu; recomp_jump(c, 0x4bd8b0u); return;
}
__attribute__((noinline)) void fn_004bd8b0(X86 *RECOMP_CTX c) {
    {   /* 004bd8b0 CMP EAX,0xa */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4bd8b3u; recomp_jump(c, 0x4bd8bcu); return; }  /* 004bd8b3 JG 0x4bd8bc */
    c->eip = 0x4bd8b3u; recomp_jump(c, 0x4bd8b5u); return;
}
__attribute__((noinline)) void fn_004bd8b5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 004bd8b5 MOV EAX,0x1 */
    c->eip = 0x4bd8bau; recomp_jump(c, 0x4bd8beu); return;  /* 004bd8ba JMP 0x4bd8be */
}
__attribute__((noinline)) void fn_004bd8bc(X86 *RECOMP_CTX c) {
    {   /* 004bd8bc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd8bcu; recomp_jump(c, 0x4bd8beu); return;
}
bool unit_004bd724(X86* c, uint32_t va) {
    switch (va) {
    case 0x4bd724: fn_004bd724(c); return true;
    case 0x4bd73b: fn_004bd73b(c); return true;
    case 0x4bd742: fn_004bd742(c); return true;
    case 0x4bd778: fn_004bd778(c); return true;
    case 0x4bd790: fn_004bd790(c); return true;
    case 0x4bd7c2: fn_004bd7c2(c); return true;
    case 0x4bd7d0: fn_004bd7d0(c); return true;
    case 0x4bd7df: fn_004bd7df(c); return true;
    case 0x4bd7e8: fn_004bd7e8(c); return true;
    case 0x4bd7f0: fn_004bd7f0(c); return true;
    case 0x4bd7f4: fn_004bd7f4(c); return true;
    case 0x4bd7ff: fn_004bd7ff(c); return true;
    case 0x4bd80c: fn_004bd80c(c); return true;
    case 0x4bd816: fn_004bd816(c); return true;
    case 0x4bd820: fn_004bd820(c); return true;
    case 0x4bd822: fn_004bd822(c); return true;
    case 0x4bd82e: fn_004bd82e(c); return true;
    case 0x4bd83d: fn_004bd83d(c); return true;
    case 0x4bd84b: fn_004bd84b(c); return true;
    case 0x4bd85b: fn_004bd85b(c); return true;
    case 0x4bd860: fn_004bd860(c); return true;
    case 0x4bd86a: fn_004bd86a(c); return true;
    case 0x4bd884: fn_004bd884(c); return true;
    case 0x4bd897: fn_004bd897(c); return true;
    case 0x4bd89d: fn_004bd89d(c); return true;
    case 0x4bd8a4: fn_004bd8a4(c); return true;
    case 0x4bd8a9: fn_004bd8a9(c); return true;
    case 0x4bd8b0: fn_004bd8b0(c); return true;
    case 0x4bd8b5: fn_004bd8b5(c); return true;
    case 0x4bd8bc: fn_004bd8bc(c); return true;
    default: return false;
    }
}
