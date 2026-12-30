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
__attribute__((noinline)) void fn_007cf517(X86 *RECOMP_CTX c) {
    {   /* 007cf517 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007cf518 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007cf519 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007cf51a MOV ESP,EBP */
    {   /* 007cf51c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007cf51d RET */
}
__attribute__((noinline)) void fn_007cfae0(X86 *RECOMP_CTX c) {
    {   /* 007cfae0 SUB ESP,0x8 */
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
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007cfae3 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 007cfae7 MOV EAX,dword ptr [ECX + 0x48] */
    {   /* 007cfaea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 007cfaeb MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 007cfaef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfaf0 CMP EAX,dword ptr [EBX + 0x48] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[3] + 0x48u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((c->eflags_zf || c->eflags_sf != c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 007cfaf3 SETLE AL */
    {   /* 007cfaf6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfaf8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 007cfaf9 MOV byte ptr [ESP + 0x10],AL */
    if (c->eflags_zf) { c->eip = 0x7cfafdu; recomp_jump(c, 0x7cfb01u); return; }  /* 007cfafd JE 0x7cfb01 */
    c->eip = 0x7cfafdu; recomp_jump(c, 0x7cfaffu); return;
}
__attribute__((noinline)) void fn_007cfaff(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[1];  /* 007cfaff MOV EBX,ECX */
    c->eip = 0x7cfaffu; recomp_jump(c, 0x7cfb01u); return;
}
__attribute__((noinline)) void fn_007cfb01(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x48u));  /* 007cfb01 MOV EDI,dword ptr [EBX + 0x48] */
    {   /* 007cfb04 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfb06 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfb08 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 007cfb0a MOV byte ptr [ESP + 0xc],AL */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7cfb0eu; recomp_jump(c, 0x7cfb39u); return; }  /* 007cfb0e JLE 0x7cfb39 */
    c->eip = 0x7cfb0eu; recomp_jump(c, 0x7cfb10u); return;
}
__attribute__((noinline)) void fn_007cfb10(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x44u));  /* 007cfb10 MOV ESI,dword ptr [EBX + 0x44] */
    {   /* 007cfb13 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 007cfb14 MOV EBP,dword ptr [ESP + 0x1c] */
    c->eip = 0x7cfb14u; recomp_jump(c, 0x7cfb18u); return;
}
__attribute__((noinline)) void fn_007cfb18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 007cfb18 MOV ECX,dword ptr [ESI] */
    {   /* 007cfb1a CMP ECX,EBP */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7cfb1cu; recomp_jump(c, 0x7cfb28u); return; }  /* 007cfb1c JA 0x7cfb28 */
    c->eip = 0x7cfb1cu; recomp_jump(c, 0x7cfb1eu); return;
}
__attribute__((noinline)) void fn_007cfb1e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x5au)));  /* 007cfb1e MOVZX EAX,word ptr [EBX + 0x5a] */
    {   /* 007cfb22 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    {   /* 007cfb24 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7cfb26u; recomp_jump(c, 0x7cfb36u); return; }  /* 007cfb26 JB 0x7cfb36 */
    c->eip = 0x7cfb26u; recomp_jump(c, 0x7cfb28u); return;
}
__attribute__((noinline)) void fn_007cfb28(X86 *RECOMP_CTX c) {
    {   /* 007cfb28 INC EDX */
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
    {   /* 007cfb29 ADD ESI,0x4 */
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
    {   /* 007cfb2c CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7cfb2eu; recomp_jump(c, 0x7cfb18u); return; }  /* 007cfb2e JL 0x7cfb18 */
    c->eip = 0x7cfb2eu; recomp_jump(c, 0x7cfb30u); return;
}
__attribute__((noinline)) void fn_007cfb30(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 007cfb30 MOV AL,byte ptr [ESP + 0x10] */
    c->eip = 0x7cfb34u; recomp_jump(c, 0x7cfb38u); return;  /* 007cfb34 JMP 0x7cfb38 */
}
__attribute__((noinline)) void fn_007cfb36(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007cfb36 MOV AL,0x1 */
    c->eip = 0x7cfb36u; recomp_jump(c, 0x7cfb38u); return;
}
__attribute__((noinline)) void fn_007cfb38(X86 *RECOMP_CTX c) {
    {   /* 007cfb38 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x7cfb38u; recomp_jump(c, 0x7cfb39u); return;
}
__attribute__((noinline)) void fn_007cfb39(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 007cfb39 MOV DL,byte ptr [ESP + 0x10] */
    {   /* 007cfb3d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 007cfb3f MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007cfb43 SETNE CL */
    {   /* 007cfb46 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfb48 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007cfb49 SETNE DL */
    {   /* 007cfb4c XOR CL,DL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfb4e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007cfb4f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x7cfb50u; recomp_jump(c, 0x7cfb56u); return; }  /* 007cfb50 JNE 0x7cfb56 */
    c->eip = 0x7cfb50u; recomp_jump(c, 0x7cfb52u); return;
}
__attribute__((noinline)) void fn_007cfb52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007cfb52 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x7cfb52u; recomp_jump(c, 0x7cfb56u); return;
}
__attribute__((noinline)) void fn_007cfb56(X86 *RECOMP_CTX c) {
    {   /* 007cfb56 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007cfb59 RET */
}
__attribute__((noinline)) void fn_007cfb60(X86 *RECOMP_CTX c) {
    {   /* 007cfb60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfb61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007cfb62 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 007cfb66 MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 007cfb69 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfb6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7cfb6du; recomp_jump(c, 0x7cfb8du); return; }  /* 007cfb6d JLE 0x7cfb8d */
    c->eip = 0x7cfb6du; recomp_jump(c, 0x7cfb6fu); return;
}
__attribute__((noinline)) void fn_007cfb6f(X86 *RECOMP_CTX c) {
    {   /* 007cfb6f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 007cfb70 MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x7cfb70u; recomp_jump(c, 0x7cfb74u); return;
}
__attribute__((noinline)) void fn_007cfb74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 007cfb74 MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 8u));  /* 007cfb77 MOV ECX,dword ptr [EAX + ESI*0x8] */
    {   /* 007cfb7a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfb7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfb7c CALL 0x7cea20 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfb81u);
        recomp_call(c, 0x7cea20u);
    }
    c->eip = 0x7cfb7cu; recomp_jump(c, 0x7cfb81u); return;
}
__attribute__((noinline)) void fn_007cfb81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 007cfb81 MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 007cfb84 ADD ESP,0x8 */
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
    {   /* 007cfb87 INC ESI */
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
    {   /* 007cfb88 CMP ESI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7cfb8au; recomp_jump(c, 0x7cfb74u); return; }  /* 007cfb8a JL 0x7cfb74 */
    c->eip = 0x7cfb8au; recomp_jump(c, 0x7cfb8cu); return;
}
__attribute__((noinline)) void fn_007cfb8c(X86 *RECOMP_CTX c) {
    {   /* 007cfb8c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7cfb8cu; recomp_jump(c, 0x7cfb8du); return;
}
__attribute__((noinline)) void fn_007cfb8d(X86 *RECOMP_CTX c) {
    {   /* 007cfb8d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007cfb8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007cfb8f RET */
}
__attribute__((noinline)) void fn_007cfb90(X86 *RECOMP_CTX c) {
    {   /* 007cfb90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 007cfb91 MOV EBX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[3] + 0x48u));  /* 007cfb95 MOV EAX,dword ptr [EBX + 0x48] */
    {   /* 007cfb98 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfb99 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfb9b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7cfb9du; recomp_jump(c, 0x7cfbebu); return; }  /* 007cfb9d JLE 0x7cfbeb */
    c->eip = 0x7cfb9du; recomp_jump(c, 0x7cfb9fu); return;
}
__attribute__((noinline)) void fn_007cfb9f(X86 *RECOMP_CTX c) {
    {   /* 007cfb9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfba0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7cfba0u; recomp_jump(c, 0x7cfba1u); return;
}
__attribute__((noinline)) void fn_007cfba1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x44u));  /* 007cfba1 MOV ECX,dword ptr [EBX + 0x44] */
    c->r[6] = rd32((c->r[1] + c->r[5] * 4u));  /* 007cfba4 MOV ESI,dword ptr [ECX + EBP*0x4] */
    {   /* 007cfba7 INC EBP */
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
    {   /* 007cfba8 CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x7cfbaau; recomp_jump(c, 0x7cfbb1u); return; }  /* 007cfbaa JNE 0x7cfbb1 */
    c->eip = 0x7cfbaau; recomp_jump(c, 0x7cfbacu); return;
}
__attribute__((noinline)) void fn_007cfbac(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x54u));  /* 007cfbac MOV EDI,dword ptr [EBX + 0x54] */
    c->eip = 0x7cfbafu; recomp_jump(c, 0x7cfbb5u); return;  /* 007cfbaf JMP 0x7cfbb5 */
}
__attribute__((noinline)) void fn_007cfbb1(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[3] + 0x5au)));  /* 007cfbb1 MOVZX EDI,word ptr [EBX + 0x5a] */
    c->eip = 0x7cfbb1u; recomp_jump(c, 0x7cfbb5u); return;
}
__attribute__((noinline)) void fn_007cfbb5(X86 *RECOMP_CTX c) {
    {   /* 007cfbb5 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 007cfbb7 CMP ESI,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x7cfbb9u; recomp_jump(c, 0x7cfbe2u); return; }  /* 007cfbb9 JAE 0x7cfbe2 */
    c->eip = 0x7cfbb9u; recomp_jump(c, 0x7cfbbbu); return;
}
__attribute__((noinline)) void fn_007cfbbb(X86 *RECOMP_CTX c) {
    c->eip = 0x7cfbbbu; recomp_jump(c, 0x7cfbc0u); return;  /* 007cfbbb JMP 0x7cfbc0 */
}
__attribute__((noinline)) void fn_007cfbc0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007cfbc0 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007cfbc4 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007cfbc8 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007cfbcc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfbcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfbce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfbcf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfbd0 CALL 0x7ceaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfbd5u);
        recomp_call(c, 0x7ceaa0u);
    }
    c->eip = 0x7cfbd0u; recomp_jump(c, 0x7cfbd5u); return;
}
__attribute__((noinline)) void fn_007cfbd5(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[6] + 0x3u)));  /* 007cfbd5 MOVZX EDX,byte ptr [ESI + 0x3] */
    {   /* 007cfbd9 ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 007cfbdb ADD ESP,0x10 */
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
    {   /* 007cfbde CMP ESI,EDI */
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
    if (c->eflags_cf) { c->eip = 0x7cfbe0u; recomp_jump(c, 0x7cfbc0u); return; }  /* 007cfbe0 JB 0x7cfbc0 */
    c->eip = 0x7cfbe0u; recomp_jump(c, 0x7cfbe2u); return;
}
__attribute__((noinline)) void fn_007cfbe2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x48u));  /* 007cfbe2 MOV EAX,dword ptr [EBX + 0x48] */
    {   /* 007cfbe5 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7cfbe7u; recomp_jump(c, 0x7cfba1u); return; }  /* 007cfbe7 JL 0x7cfba1 */
    c->eip = 0x7cfbe7u; recomp_jump(c, 0x7cfbe9u); return;
}
__attribute__((noinline)) void fn_007cfbe9(X86 *RECOMP_CTX c) {
    {   /* 007cfbe9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007cfbea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x7cfbeau; recomp_jump(c, 0x7cfbebu); return;
}
__attribute__((noinline)) void fn_007cfbeb(X86 *RECOMP_CTX c) {
    {   /* 007cfbeb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007cfbec POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007cfbed RET */
}
__attribute__((noinline)) void fn_007cfbf0(X86 *RECOMP_CTX c) {
    {   /* 007cfbf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfbf1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 007cfbf2 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 007cfbf6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 007cfbf7 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 007cfbfb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x10u));  /* 007cfbfc MOV ESI,dword ptr [EBX + 0x10] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + c->r[3] + 0x91u))) & 0xffu);  /* 007cfbff MOV AL,byte ptr [ESI + EBX*0x1 + 0x91] */
    {   /* 007cfc06 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 007cfc07 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 007cfc0a ADD ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 007cfc0c ADD EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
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
    {   /* 007cfc0e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7cfc10u; recomp_jump(c, 0x7cfc32u); return; }  /* 007cfc10 JNE 0x7cfc32 */
    c->eip = 0x7cfc10u; recomp_jump(c, 0x7cfc12u); return;
}
__attribute__((noinline)) void fn_007cfc12(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x91u))) & 0xffu);  /* 007cfc12 MOV AL,byte ptr [EDI + 0x91] */
    {   /* 007cfc18 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7cfc1au; recomp_jump(c, 0x7cfc32u); return; }  /* 007cfc1a JNE 0x7cfc32 */
    c->eip = 0x7cfc1au; recomp_jump(c, 0x7cfc1cu); return;
}
__attribute__((noinline)) void fn_007cfc1c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x54u));  /* 007cfc1c MOV EAX,dword ptr [ESI + 0x54] */
    {   /* 007cfc1f CMP EAX,dword ptr [EDI + 0x54] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0x54u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7cfc22u; recomp_jump(c, 0x7cfc32u); return; }  /* 007cfc22 JE 0x7cfc32 */
    c->eip = 0x7cfc22u; recomp_jump(c, 0x7cfc24u); return;
}
__attribute__((noinline)) void fn_007cfc24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007cfc24 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007cfc27 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc28 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc29 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc2a CALL 0x79e210 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfc2fu);
        recomp_call(c, 0x79e210u);
    }
    c->eip = 0x7cfc2au; recomp_jump(c, 0x7cfc2fu); return;
}
__attribute__((noinline)) void fn_007cfc2f(X86 *RECOMP_CTX c) {
    {   /* 007cfc2f ADD ESP,0xc */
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
    c->eip = 0x7cfc2fu; recomp_jump(c, 0x7cfc32u); return;
}
__attribute__((noinline)) void fn_007cfc32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x54u));  /* 007cfc32 MOV EAX,dword ptr [ESI + 0x54] */
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 007cfc35 MOV ECX,dword ptr [EDI + 0x54] */
    c->r[2] = 0xffffu;  /* 007cfc38 MOV EDX,0xffff */
    {   /* 007cfc3d CMP word ptr [EAX + 0x20],DX */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7cfc41u; recomp_jump(c, 0x7cfc4du); return; }  /* 007cfc41 JNE 0x7cfc4d */
    c->eip = 0x7cfc41u; recomp_jump(c, 0x7cfc43u); return;
}
__attribute__((noinline)) void fn_007cfc43(X86 *RECOMP_CTX c) {
    {   /* 007cfc43 CMP word ptr [ECX + 0x20],DX */
        uint32_t ad_ = (c->r[1] + 0x20u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 007cfc47 MOV dword ptr [ESP + 0x18],ECX */
    if (!c->eflags_zf) { c->eip = 0x7cfc4bu; recomp_jump(c, 0x7cfc51u); return; }  /* 007cfc4b JNE 0x7cfc51 */
    c->eip = 0x7cfc4bu; recomp_jump(c, 0x7cfc4du); return;
}
__attribute__((noinline)) void fn_007cfc4d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007cfc4d MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x7cfc4du; recomp_jump(c, 0x7cfc51u); return;
}
__attribute__((noinline)) void fn_007cfc51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 007cfc51 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 007cfc55 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007cfc59 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 007cfc5a LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 007cfc5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc61 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc62 CALL 0x7ce900 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfc67u);
        recomp_call(c, 0x7ce900u);
    }
    c->eip = 0x7cfc62u; recomp_jump(c, 0x7cfc67u); return;
}
__attribute__((noinline)) void fn_007cfc67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 007cfc67 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 007cfc6b ADD ESP,0x14 */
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
    {   /* 007cfc6e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7cfc70u; recomp_jump(c, 0x7cfc78u); return; }  /* 007cfc70 JE 0x7cfc78 */
    c->eip = 0x7cfc70u; recomp_jump(c, 0x7cfc72u); return;
}
__attribute__((noinline)) void fn_007cfc72(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 007cfc72 MOV EAX,EBX */
    c->r[3] = c->r[5];  /* 007cfc74 MOV EBX,EBP */
    c->r[5] = c->r[0];  /* 007cfc76 MOV EBP,EAX */
    c->eip = 0x7cfc76u; recomp_jump(c, 0x7cfc78u); return;
}
__attribute__((noinline)) void fn_007cfc78(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[6] + 0x58u)));  /* 007cfc78 MOVSX EDX,byte ptr [ESI + 0x58] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[7] + 0x58u)));  /* 007cfc7c MOVSX EAX,byte ptr [EDI + 0x58] */
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 007cfc80 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[0] + c->r[2] * 8u);  /* 007cfc84 LEA ECX,dword ptr [EAX + EDX*0x8] */
    c->r[2] = rd32(c->r[6]);  /* 007cfc87 MOV EDX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u + 0xcu));  /* 007cfc89 MOV ECX,dword ptr [EDX + ECX*0x4 + 0xc] */
    c->r[0] = rd32(c->r[1]);  /* 007cfc8d MOV EAX,dword ptr [ECX] */
    {   /* 007cfc8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc92 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7cfc95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7cfc92u; recomp_jump(c, 0x7cfc95u); return;
}
__attribute__((noinline)) void fn_007cfc95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007cfc95 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007cfc99 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 007cfc9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc9e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfc9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfca0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfca1 ADD EDX,0x44 */
        uint32_t a_ = c->r[2], b_ = 0x44u;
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
    {   /* 007cfca4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfca5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfca6 CALL 0x7cecf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfcabu);
        recomp_call(c, 0x7cecf0u);
    }
    c->eip = 0x7cfca6u; recomp_jump(c, 0x7cfcabu); return;
}
__attribute__((noinline)) void fn_007cfcab(X86 *RECOMP_CTX c) {
    {   /* 007cfcab ADD ESP,0x18 */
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
    {   /* 007cfcae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007cfcaf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007cfcb0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007cfcb1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007cfcb2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007cfcb3 RET */
}
__attribute__((noinline)) void fn_007cfcc0(X86 *RECOMP_CTX c) {
    {   /* 007cfcc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 007cfcc1 MOV EBX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[3] + 0x14u));  /* 007cfcc5 MOV ECX,dword ptr [EBX + 0x14] */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 007cfcc8 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 007cfccb ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32((c->r[3] + 0x18u));  /* 007cfccd MOV ECX,dword ptr [EBX + 0x18] */
    {   /* 007cfcd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x10u));  /* 007cfcd1 MOV ESI,dword ptr [ECX + 0x10] */
    {   /* 007cfcd4 ADD ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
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
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 007cfcd6 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 007cfcd9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x54u));  /* 007cfcda MOV EDI,dword ptr [EAX + 0x54] */
    {   /* 007cfcdd CMP EDI,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x7cfcdfu; recomp_jump(c, 0x7cfce9u); return; }  /* 007cfcdf JNE 0x7cfce9 */
    c->eip = 0x7cfcdfu; recomp_jump(c, 0x7cfce1u); return;
}
__attribute__((noinline)) void fn_007cfce1(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 007cfce1 MOV EAX,EDI */
    wr8((c->r[7] + 0x26u), (uint8_t)(0x1u));  /* 007cfce3 MOV byte ptr [EDI + 0x26],0x1 */
    c->eip = 0x7cfce7u; recomp_jump(c, 0x7cfd1bu); return;  /* 007cfce7 JMP 0x7cfd1b */
}
__attribute__((noinline)) void fn_007cfce9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x91u))) & 0xffu);  /* 007cfce9 MOV AL,byte ptr [EAX + 0x91] */
    {   /* 007cfcef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7cfcf1u; recomp_jump(c, 0x7cfcf7u); return; }  /* 007cfcf1 JE 0x7cfcf7 */
    c->eip = 0x7cfcf1u; recomp_jump(c, 0x7cfcf3u); return;
}
__attribute__((noinline)) void fn_007cfcf3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007cfcf3 MOV EAX,ECX */
    c->eip = 0x7cfcf5u; recomp_jump(c, 0x7cfd1bu); return;  /* 007cfcf5 JMP 0x7cfd1b */
}
__attribute__((noinline)) void fn_007cfcf7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x91u))) & 0xffu);  /* 007cfcf7 MOV AL,byte ptr [ESI + 0x91] */
    {   /* 007cfcfd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7cfcffu; recomp_jump(c, 0x7cfd05u); return; }  /* 007cfcff JE 0x7cfd05 */
    c->eip = 0x7cfcffu; recomp_jump(c, 0x7cfd01u); return;
}
__attribute__((noinline)) void fn_007cfd01(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 007cfd01 MOV EAX,EDI */
    c->eip = 0x7cfd03u; recomp_jump(c, 0x7cfd1bu); return;  /* 007cfd03 JMP 0x7cfd1b */
}
__attribute__((noinline)) void fn_007cfd05(X86 *RECOMP_CTX c) {
    {   /* 007cfd05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfd06 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfd07 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfd08 CALL 0x7cfae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfd0du);
        recomp_call(c, 0x7cfae0u);
    }
    c->eip = 0x7cfd08u; recomp_jump(c, 0x7cfd0du); return;
}
__attribute__((noinline)) void fn_007cfd0d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007cfd0d MOV CL,0x1 */
    wr8((c->r[7] + 0x26u), (uint8_t)((uint8_t)c->r[1]));  /* 007cfd0f MOV byte ptr [EDI + 0x26],CL */
    c->r[2] = rd32((c->r[6] + 0x54u));  /* 007cfd12 MOV EDX,dword ptr [ESI + 0x54] */
    {   /* 007cfd15 ADD ESP,0xc */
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
    wr8((c->r[2] + 0x26u), (uint8_t)((uint8_t)c->r[1]));  /* 007cfd18 MOV byte ptr [EDX + 0x26],CL */
    c->eip = 0x7cfd18u; recomp_jump(c, 0x7cfd1bu); return;
}
__attribute__((noinline)) void fn_007cfd1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 007cfd1b MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[2] = rd32((c->r[1] + 0x7cu));  /* 007cfd1e MOV EDX,dword ptr [ECX + 0x7c] */
    c->r[6] = rd32((c->r[3] + 0x10u));  /* 007cfd21 MOV ESI,dword ptr [EBX + 0x10] */
    {   /* 007cfd24 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfd25 ADD EAX,0x44 */
        uint32_t a_ = c->r[0], b_ = 0x44u;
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
    {   /* 007cfd28 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfd29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cfd2a CALL 0x7ceec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7cfd2fu);
        recomp_call(c, 0x7ceec0u);
    }
    c->eip = 0x7cfd2au; recomp_jump(c, 0x7cfd2fu); return;
}
__attribute__((noinline)) void fn_007cfd2f(X86 *RECOMP_CTX c) {
L_007cfd2f: ;
    c->r[0] = rd32(c->r[6]);  /* 007cfd2f MOV EAX,dword ptr [ESI] */
L_007cfd31: ;
    {   /* 007cfd31 ADD ESP,0xc */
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
L_007cfd34: ;
    {   /* 007cfd34 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
L_007cfd35: ;
    c->r[1] = c->r[6];  /* 007cfd35 MOV ECX,ESI */
L_007cfd37: ;
    {   /* 007cfd37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_007cfd38: ;
    {   /* 007cfd38 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
L_007cfd39: ;
    {   /* 007cfd39 JMP dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_007cfd40(X86 *RECOMP_CTX c) {
    {   /* 007cfd40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007cfd41 MOV EBP,ESP */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 007cfd43 FLD float ptr [0x9eb4e0] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007cfd49 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007cfd4c FDIV float ptr [ECX + 0xc4] */
        double v_ = (double)rdf32((c->r[1] + 0xc4u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 007cfd52 XORPS XMM0,XMM0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 007cfd55 MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 007cfd58 MOVAPS xmmword ptr [EAX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    {   /* 007cfd5c MOVAPS xmmword ptr [EAX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x20u) + 0u, s0_);
        wr32((c->r[0] + 0x20u) + 4u, s1_);
        wr32((c->r[0] + 0x20u) + 8u, s2_);
        wr32((c->r[0] + 0x20u) + 12u, s3_);
    }
    {   /* 007cfd60 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wrf32(c->r[0], fto_float(c, ST(c, 0)));  /* 007cfd63 FST float ptr [EAX] */
    wrf32((c->r[0] + 0x14u), fto_float(c, ST(c, 0)));  /* 007cfd65 FST float ptr [EAX + 0x14] */
    {   /* 007cfd68 FSTP float ptr [EAX + 0x28] */
        wrf32((c->r[0] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[4] = c->r[5];  /* 007cfd6b MOV ESP,EBP */
    {   /* 007cfd6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cfd6e RET 0x4 */
}
__attribute__((noinline)) void fn_007cfd80(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007cfd80 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[2] + 0x14u)));  /* 007cfd84 FLD float ptr [EDX + 0x14] */
    fpush(c, (double)rdf32(c->r[2]));  /* 007cfd87 FLD float ptr [EDX] */
    wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));  /* 007cfd89 FST float ptr [ESP + 0x4] */
    {   /* 007cfd8d FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007cfd8f FNSTSW AX */
    {   /* 007cfd91 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7cfd94u; recomp_jump(c, 0x7cfd9cu); return; }  /* 007cfd94 JNE 0x7cfd9c */
    c->eip = 0x7cfd94u; recomp_jump(c, 0x7cfd96u); return;
}
__attribute__((noinline)) void fn_007cfd96(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007cfd96 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 007cfd98 FLD float ptr [ESP + 0x4] */
    c->eip = 0x7cfd98u; recomp_jump(c, 0x7cfd9cu); return;
}
__attribute__((noinline)) void fn_007cfd9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 007cfd9c MOV EAX,dword ptr [EDX + 0x28] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 007cfd9f MOV dword ptr [ESP + 0x4],EAX */
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));  /* 007cfda3 FCOM float ptr [ESP + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007cfda7 FNSTSW AX */
    {   /* 007cfda9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7cfdacu; recomp_jump(c, 0x7cfdb4u); return; }  /* 007cfdac JE 0x7cfdb4 */
    c->eip = 0x7cfdacu; recomp_jump(c, 0x7cfdaeu); return;
}
__attribute__((noinline)) void fn_007cfdae(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007cfdae FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 007cfdb0 FLD float ptr [ESP + 0x4] */
    c->eip = 0x7cfdb0u; recomp_jump(c, 0x7cfdb4u); return;
}
__attribute__((noinline)) void fn_007cfdb4(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 007cfdb4 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007cfdba FNSTSW AX */
    {   /* 007cfdbc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7cfdbfu; recomp_jump(c, 0x7cfdd4u); return; }  /* 007cfdbf JNE 0x7cfdd4 */
    c->eip = 0x7cfdbfu; recomp_jump(c, 0x7cfdc1u); return;
}
__attribute__((noinline)) void fn_007cfdc1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 007cfdc1 FLD float ptr [0x9eb4e0] */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 007cfdc7 FDIV ST1 */
    {   /* 007cfdc9 FSTP float ptr [ECX + 0xc4] */
        wrf32((c->r[1] + 0xc4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 007cfdcf FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cfdd1 RET 0x4 */
}
__attribute__((noinline)) void fn_007cfdd4(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0xc4u), (uint32_t)(0x0u));  /* 007cfdd4 MOV dword ptr [ECX + 0xc4],0x0 */
    fdrop(c);  /* 007cfdde FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cfde0 RET 0x4 */
}
__attribute__((noinline)) void fn_007cfdf0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007cfdf0 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[2] + 0x14u)));  /* 007cfdf4 FLD float ptr [EDX + 0x14] */
    fpush(c, (double)rdf32(c->r[2]));  /* 007cfdf7 FLD float ptr [EDX] */
    wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));  /* 007cfdf9 FST float ptr [ESP + 0x4] */
    {   /* 007cfdfd FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007cfdff FNSTSW AX */
    {   /* 007cfe01 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7cfe04u; recomp_jump(c, 0x7cfe0cu); return; }  /* 007cfe04 JP 0x7cfe0c */
    c->eip = 0x7cfe04u; recomp_jump(c, 0x7cfe06u); return;
}
__attribute__((noinline)) void fn_007cfe06(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007cfe06 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 007cfe08 FLD float ptr [ESP + 0x4] */
    c->eip = 0x7cfe08u; recomp_jump(c, 0x7cfe0cu); return;
}
__attribute__((noinline)) void fn_007cfe0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 007cfe0c MOV EAX,dword ptr [EDX + 0x28] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 007cfe0f MOV dword ptr [ESP + 0x4],EAX */
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));  /* 007cfe13 FCOM float ptr [ESP + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007cfe17 FNSTSW AX */
    {   /* 007cfe19 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7cfe1cu; recomp_jump(c, 0x7cfe27u); return; }  /* 007cfe1c JP 0x7cfe27 */
    c->eip = 0x7cfe1cu; recomp_jump(c, 0x7cfe1eu); return;
}
__attribute__((noinline)) void fn_007cfe1e(X86 *RECOMP_CTX c) {
    {   /* 007cfe1e FSTP float ptr [ECX + 0xc4] */
        wrf32((c->r[1] + 0xc4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cfe24 RET 0x4 */
}
__attribute__((noinline)) void fn_007cfe27(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007cfe27 MOV EDX,dword ptr [ESP + 0x4] */
    fdrop(c);  /* 007cfe2b FSTP ST0 */
    wr32((c->r[1] + 0xc4u), (uint32_t)(c->r[2]));  /* 007cfe2d MOV dword ptr [ECX + 0xc4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cfe33 RET 0x4 */
}
__attribute__((noinline)) void fn_007cfe40(X86 *RECOMP_CTX c) {
    {   /* 007cfe40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007cfe41 MOV EBP,ESP */
    fpush(c, (double)rdf32((c->r[1] + 0xc4u)));  /* 007cfe43 FLD float ptr [ECX + 0xc4] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007cfe49 MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0xc4u)));  /* 007cfe4c FLD float ptr [ECX + 0xc4] */
    {   /* 007cfe52 XORPS XMM0,XMM0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    fpush(c, (double)rdf32((c->r[1] + 0xc4u)));  /* 007cfe55 FLD float ptr [ECX + 0xc4] */
    {   /* 007cfe5b MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 007cfe5e MOVAPS xmmword ptr [EAX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    {   /* 007cfe62 MOVAPS xmmword ptr [EAX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x20u) + 0u, s0_);
        wr32((c->r[0] + 0x20u) + 4u, s1_);
        wr32((c->r[0] + 0x20u) + 8u, s2_);
        wr32((c->r[0] + 0x20u) + 12u, s3_);
    }
    {   /* 007cfe66 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007cfe68 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfe6b FSTP float ptr [EAX + 0x14] */
        wrf32((c->r[0] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007cfe6e FSTP float ptr [EAX + 0x28] */
        wrf32((c->r[0] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[4] = c->r[5];  /* 007cfe71 MOV ESP,EBP */
    {   /* 007cfe73 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cfe74 RET 0x4 */
}
__attribute__((noinline)) void fn_007cfe80(X86 *RECOMP_CTX c) {
    {   /* 007cfe80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007cfe81 MOV EBP,ESP */
    {   /* 007cfe83 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cfe86 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[1] + 0xc0u));  /* 007cfe89 MOV EAX,dword ptr [ECX + 0xc0] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007cfe8f MOV EDX,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007cfe92 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 007cfe96 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007cfe9c MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007cfe9f MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007cfea2 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007cfea5 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007cfea9 MOVAPS XMM0,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007cfeb0 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cfeb3 ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007cfeb6 MOVAPS xmmword ptr [ECX + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    {   /* 007cfebd MOVAPS XMM1,xmmword ptr [ECX + 0x60] */
        uint32_t s0_ = rd32((c->r[1] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x60u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007cfec1 MOVAPS XMM0,xmmword ptr [EDX] */
        uint32_t s0_ = rd32(c->r[2] + 0u);
        uint32_t s1_ = rd32(c->r[2] + 4u);
        uint32_t s2_ = rd32(c->r[2] + 8u);
        uint32_t s3_ = rd32(c->r[2] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = rd32((c->r[1] + 0xc4u));  /* 007cfec4 MOV EDX,dword ptr [ECX + 0xc4] */
    {   /* 007cfeca SUBPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007cfecd MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007cfed0 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007cfed3 SHUFPS XMM3,XMM1,0xc9 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d1_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s0_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007cfed7 MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007cfeda SHUFPS XMM4,XMM0,0xd2 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d2_;
        c->xmm[4][1] = d0_;
        c->xmm[4][2] = s1_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007cfede MULPS XMM4,XMM3 */
        float a0_ = sse_float(c->xmm[4][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[4][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[4][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[4][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[4][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[4][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[4][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[4][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cfee1 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007cfee4 SHUFPS XMM3,XMM1,0xd2 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d0_;
        c->xmm[3][2] = s1_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007cfee8 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007cfeeb SHUFPS XMM1,XMM0,0xc9 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d2_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 007cfeef MOV dword ptr [ESP + 0xc],EDX */
    {   /* 007cfef3 MOVSS XMM2,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 2, rdf32((c->r[4] + 0xcu)));
        c->xmm[2][1] = 0u;
        c->xmm[2][2] = 0u;
        c->xmm[2][3] = 0u;
    }
    {   /* 007cfef9 MULPS XMM1,XMM3 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cfefc SUBPS XMM1,XMM4 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007cfeff MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007cff02 SHUFPS XMM0,XMM2,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 007cff06 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cff09 MOVAPS XMM1,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007cff10 ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007cff13 MOVAPS xmmword ptr [ECX + 0xe0],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    c->r[4] = c->r[5];  /* 007cff1a MOV ESP,EBP */
    {   /* 007cff1c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007cff1d RET 0x8 */
}
__attribute__((noinline)) void fn_007cff20(X86 *RECOMP_CTX c) {
    {   /* 007cff20 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007cff21 MOV EBP,ESP */
    {   /* 007cff23 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cff26 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[1] + 0xc4u));  /* 007cff29 MOV EAX,dword ptr [ECX + 0xc4] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007cff2f MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 007cff32 MOVAPS XMM1,xmmword ptr [EDX] */
        uint32_t s0_ = rd32(c->r[2] + 0u);
        uint32_t s1_ = rd32(c->r[2] + 4u);
        uint32_t s2_ = rd32(c->r[2] + 8u);
        uint32_t s3_ = rd32(c->r[2] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007cff35 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 007cff39 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007cff3f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007cff42 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007cff46 MOVAPS XMM0,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007cff4d MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cff50 ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007cff53 MOVAPS xmmword ptr [ECX + 0xe0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    c->r[4] = c->r[5];  /* 007cff5a MOV ESP,EBP */
    {   /* 007cff5c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007cff5d RET 0x4 */
}
__attribute__((noinline)) void fn_007cff60(X86 *RECOMP_CTX c) {
    {   /* 007cff60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007cff61 MOV EBP,ESP */
    {   /* 007cff63 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cff66 SUB ESP,0x20 */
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
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007cff69 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 007cff6c MOVAPS XMM1,xmmword ptr [EDX] */
        uint32_t s0_ = rd32(c->r[2] + 0u);
        uint32_t s1_ = rd32(c->r[2] + 4u);
        uint32_t s2_ = rd32(c->r[2] + 8u);
        uint32_t s3_ = rd32(c->r[2] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007cff6f MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007cff72 MOV EDX,dword ptr [EBP + 0x10] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007cff75 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 007cff79 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    c->r[0] = rd32(c->r[1]);  /* 007cff7f MOV EAX,dword ptr [ECX] */
    {   /* 007cff81 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cff82 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 007cff85 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007cff89 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007cff8d MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cff90 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007cff91 MOVAPS xmmword ptr [ESP + 0x18],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x18u) + 0u, s0_);
        wr32((c->r[4] + 0x18u) + 4u, s1_);
        wr32((c->r[4] + 0x18u) + 8u, s2_);
        wr32((c->r[4] + 0x18u) + 12u, s3_);
    }
    {   /* 007cff96 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x7cff99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7cff96u; recomp_jump(c, 0x7cff99u); return;
}
__attribute__((noinline)) void fn_007cff99(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 007cff99 MOV ESP,EBP */
    {   /* 007cff9b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007cff9c RET 0xc */
}
__attribute__((noinline)) void fn_007cffa0(X86 *RECOMP_CTX c) {
    {   /* 007cffa0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007cffa1 MOV EBP,ESP */
    {   /* 007cffa3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007cffa6 SUB ESP,0xc */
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
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007cffa9 MOV EDX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 007cffac FLD float ptr [EDX + 0x8] */
    {   /* 007cffaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_st(c, 0);  /* 007cffb0 FLD ST0 */
    {   /* 007cffb2 FMUL float ptr [ECX + 0xc8] */
        double v_ = (double)rdf32((c->r[1] + 0xc8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007cffb8 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007cffbe FLD float ptr [0xa60f94] */
    {   /* 007cffc4 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007cffc6 FNSTSW AX */
    {   /* 007cffc8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7cffcbu; recomp_jump(c, 0x7cffd5u); return; }  /* 007cffcb JNE 0x7cffd5 */
    c->eip = 0x7cffcbu; recomp_jump(c, 0x7cffcdu); return;
}
__attribute__((noinline)) void fn_007cffcd(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007cffcd FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 007cffcf FLD float ptr [0xa60f94] */
    c->eip = 0x7cffcfu; recomp_jump(c, 0x7cffd5u); return;
}
__attribute__((noinline)) void fn_007cffd5(X86 *RECOMP_CTX c) {
    {   /* 007cffd5 MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007cffdc FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007cffe0 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007cffe6 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007cffe9 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007cffed MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007cfff0 MOVAPS xmmword ptr [ECX + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    {   /* 007cfff7 FMUL float ptr [ECX + 0xcc] */
        double v_ = (double)rdf32((c->r[1] + 0xccu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007cfffd FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007d0003 FLD float ptr [0xa60f94] */
    {   /* 007d0009 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d000b FNSTSW AX */
    {   /* 007d000d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7d0010u; recomp_jump(c, 0x7d001au); return; }  /* 007d0010 JNE 0x7d001a */
    c->eip = 0x7d0010u; recomp_jump(c, 0x7d0012u); return;
}
bool unit_007cf517(X86* c, uint32_t va) {
    switch (va) {
    case 0x7cf517: fn_007cf517(c); return true;
    case 0x7cfae0: fn_007cfae0(c); return true;
    case 0x7cfaff: fn_007cfaff(c); return true;
    case 0x7cfb01: fn_007cfb01(c); return true;
    case 0x7cfb10: fn_007cfb10(c); return true;
    case 0x7cfb18: fn_007cfb18(c); return true;
    case 0x7cfb1e: fn_007cfb1e(c); return true;
    case 0x7cfb28: fn_007cfb28(c); return true;
    case 0x7cfb30: fn_007cfb30(c); return true;
    case 0x7cfb36: fn_007cfb36(c); return true;
    case 0x7cfb38: fn_007cfb38(c); return true;
    case 0x7cfb39: fn_007cfb39(c); return true;
    case 0x7cfb52: fn_007cfb52(c); return true;
    case 0x7cfb56: fn_007cfb56(c); return true;
    case 0x7cfb60: fn_007cfb60(c); return true;
    case 0x7cfb6f: fn_007cfb6f(c); return true;
    case 0x7cfb74: fn_007cfb74(c); return true;
    case 0x7cfb81: fn_007cfb81(c); return true;
    case 0x7cfb8c: fn_007cfb8c(c); return true;
    case 0x7cfb8d: fn_007cfb8d(c); return true;
    case 0x7cfb90: fn_007cfb90(c); return true;
    case 0x7cfb9f: fn_007cfb9f(c); return true;
    case 0x7cfba1: fn_007cfba1(c); return true;
    case 0x7cfbac: fn_007cfbac(c); return true;
    case 0x7cfbb1: fn_007cfbb1(c); return true;
    case 0x7cfbb5: fn_007cfbb5(c); return true;
    case 0x7cfbbb: fn_007cfbbb(c); return true;
    case 0x7cfbc0: fn_007cfbc0(c); return true;
    case 0x7cfbd5: fn_007cfbd5(c); return true;
    case 0x7cfbe2: fn_007cfbe2(c); return true;
    case 0x7cfbe9: fn_007cfbe9(c); return true;
    case 0x7cfbeb: fn_007cfbeb(c); return true;
    case 0x7cfbf0: fn_007cfbf0(c); return true;
    case 0x7cfc12: fn_007cfc12(c); return true;
    case 0x7cfc1c: fn_007cfc1c(c); return true;
    case 0x7cfc24: fn_007cfc24(c); return true;
    case 0x7cfc2f: fn_007cfc2f(c); return true;
    case 0x7cfc32: fn_007cfc32(c); return true;
    case 0x7cfc43: fn_007cfc43(c); return true;
    case 0x7cfc4d: fn_007cfc4d(c); return true;
    case 0x7cfc51: fn_007cfc51(c); return true;
    case 0x7cfc67: fn_007cfc67(c); return true;
    case 0x7cfc72: fn_007cfc72(c); return true;
    case 0x7cfc78: fn_007cfc78(c); return true;
    case 0x7cfc95: fn_007cfc95(c); return true;
    case 0x7cfcab: fn_007cfcab(c); return true;
    case 0x7cfcc0: fn_007cfcc0(c); return true;
    case 0x7cfce1: fn_007cfce1(c); return true;
    case 0x7cfce9: fn_007cfce9(c); return true;
    case 0x7cfcf3: fn_007cfcf3(c); return true;
    case 0x7cfcf7: fn_007cfcf7(c); return true;
    case 0x7cfd01: fn_007cfd01(c); return true;
    case 0x7cfd05: fn_007cfd05(c); return true;
    case 0x7cfd0d: fn_007cfd0d(c); return true;
    case 0x7cfd1b: fn_007cfd1b(c); return true;
    case 0x7cfd2f: fn_007cfd2f(c); return true;
    case 0x7cfd40: fn_007cfd40(c); return true;
    case 0x7cfd80: fn_007cfd80(c); return true;
    case 0x7cfd96: fn_007cfd96(c); return true;
    case 0x7cfd9c: fn_007cfd9c(c); return true;
    case 0x7cfdae: fn_007cfdae(c); return true;
    case 0x7cfdb4: fn_007cfdb4(c); return true;
    case 0x7cfdc1: fn_007cfdc1(c); return true;
    case 0x7cfdd4: fn_007cfdd4(c); return true;
    case 0x7cfdf0: fn_007cfdf0(c); return true;
    case 0x7cfe06: fn_007cfe06(c); return true;
    case 0x7cfe0c: fn_007cfe0c(c); return true;
    case 0x7cfe1e: fn_007cfe1e(c); return true;
    case 0x7cfe27: fn_007cfe27(c); return true;
    case 0x7cfe40: fn_007cfe40(c); return true;
    case 0x7cfe80: fn_007cfe80(c); return true;
    case 0x7cff20: fn_007cff20(c); return true;
    case 0x7cff60: fn_007cff60(c); return true;
    case 0x7cff99: fn_007cff99(c); return true;
    case 0x7cffa0: fn_007cffa0(c); return true;
    case 0x7cffcd: fn_007cffcd(c); return true;
    case 0x7cffd5: fn_007cffd5(c); return true;
    default: return false;
    }
}
