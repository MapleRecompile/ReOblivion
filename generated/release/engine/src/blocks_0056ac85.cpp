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
__attribute__((noinline)) void fn_0096ac85(X86 *RECOMP_CTX c) {
L_0096ac85: ;
    wr8((c->r[5] + c->r[0] + 0xfffffee8u), (uint8_t)((uint8_t)c->r[0]));  /* 0096ac85 MOV byte ptr [EBP + EAX*0x1 + -0x118],AL */
    {   /* 0096ac8c INC EAX */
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
    {   /* 0096ac8d CMP EAX,ESI */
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
    if (c->eflags_cf) { recomp_jump(c, 0x0096ac85u); }  /* 0096ac8f JB 0x96ac85 */
    c->eip = 0x96ac8fu; recomp_jump(c, 0x96ac91u); return;
}
__attribute__((noinline)) void fn_0096ac91(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xffffffeeu))) & 0xffu);  /* 0096ac91 MOV AL,byte ptr [EBP + -0x12] */
    {   /* 0096ac94 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xfffffee8u), (uint8_t)(0x20u));  /* 0096ac96 MOV byte ptr [EBP + -0x118],0x20 */
    if (c->eflags_zf) { c->eip = 0x96ac9du; recomp_jump(c, 0x96acd5u); return; }  /* 0096ac9d JE 0x96acd5 */
    c->eip = 0x96ac9du; recomp_jump(c, 0x96ac9fu); return;
}
__attribute__((noinline)) void fn_0096ac9f(X86 *RECOMP_CTX c) {
    {   /* 0096ac9f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffefu);  /* 0096aca0 LEA EDX,dword ptr [EBP + -0x11] */
    {   /* 0096aca3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96aca3u; recomp_jump(c, 0x96aca4u); return;
}
__attribute__((noinline)) void fn_0096aca4(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8(c->r[2]));  /* 0096aca4 MOVZX ECX,byte ptr [EDX] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0096aca7 MOVZX EAX,AL */
    {   /* 0096acaa CMP EAX,ECX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x96acacu; recomp_jump(c, 0x96accbu); return; }  /* 0096acac JA 0x96accb */
    c->eip = 0x96acacu; recomp_jump(c, 0x96acaeu); return;
}
__attribute__((noinline)) void fn_0096acae(X86 *RECOMP_CTX c) {
    {   /* 0096acae SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0096acb0 INC ECX */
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
    c->r[3] = c->r[1];  /* 0096acb1 MOV EBX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0096acb3 SHR ECX,0x2 */
    c->r[7] = (c->r[5] + c->r[0] + 0xfffffee8u);  /* 0096acb6 LEA EDI,dword ptr [EBP + EAX*0x1 + -0x118] */
    c->r[0] = 0x20202020u;  /* 0096acbd MOV EAX,0x20202020 */
    rep_stosd(c);  /* 0096acc2 STOSD.REP */
    c->r[1] = c->r[3];  /* 0096acc4 MOV ECX,EBX */
    {   /* 0096acc6 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0096acc9 STOSB.REP */
    c->eip = 0x96acc9u; recomp_jump(c, 0x96accbu); return;
}
__attribute__((noinline)) void fn_0096accb(X86 *RECOMP_CTX c) {
    {   /* 0096accb INC EDX */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 0096accc MOV AL,byte ptr [EDX] */
    {   /* 0096acce INC EDX */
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
    {   /* 0096accf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96acd1u; recomp_jump(c, 0x96aca4u); return; }  /* 0096acd1 JNE 0x96aca4 */
    c->eip = 0x96acd1u; recomp_jump(c, 0x96acd3u); return;
}
__attribute__((noinline)) void fn_0096acd3(X86 *RECOMP_CTX c) {
    {   /* 0096acd3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0096acd4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x96acd4u; recomp_jump(c, 0x96acd5u); return;
}
__attribute__((noinline)) void fn_0096acd5(X86 *RECOMP_CTX c) {
    {   /* 0096acd5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096acd7 PUSH dword ptr [0xb54a80] */
        uint32_t v_ = rd32(0xb54a80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffae8u);  /* 0096acdd LEA EAX,dword ptr [EBP + -0x518] */
    {   /* 0096ace3 PUSH dword ptr [0xb54ba4] */
        uint32_t v_ = rd32(0xb54ba4u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ace9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096acea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffee8u);  /* 0096aceb LEA EAX,dword ptr [EBP + -0x118] */
    {   /* 0096acf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096acf2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096acf4 CALL 0x96fd11 */
        c->r[4] -= 4; wr32(c->r[4], 0x96acf9u);
        recomp_call(c, 0x96fd11u);
    }
    c->eip = 0x96acf4u; recomp_jump(c, 0x96acf9u); return;
}
__attribute__((noinline)) void fn_0096acf9(X86 *RECOMP_CTX c) {
    {   /* 0096acf9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096acfb PUSH dword ptr [0xb54ba4] */
        uint32_t v_ = rd32(0xb54ba4u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffde8u);  /* 0096ad01 LEA EAX,dword ptr [EBP + -0x218] */
    {   /* 0096ad07 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffee8u);  /* 0096ad0a LEA EAX,dword ptr [EBP + -0x118] */
    {   /* 0096ad10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad12 PUSH dword ptr [0xb54a80] */
        uint32_t v_ = rd32(0xb54a80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad18 CALL 0x967007 */
        c->r[4] -= 4; wr32(c->r[4], 0x96ad1du);
        recomp_call(c, 0x967007u);
    }
    c->eip = 0x96ad18u; recomp_jump(c, 0x96ad1du); return;
}
__attribute__((noinline)) void fn_0096ad1d(X86 *RECOMP_CTX c) {
    {   /* 0096ad1d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad1f PUSH dword ptr [0xb54ba4] */
        uint32_t v_ = rd32(0xb54ba4u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffce8u);  /* 0096ad25 LEA EAX,dword ptr [EBP + -0x318] */
    {   /* 0096ad2b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad2d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffee8u);  /* 0096ad2e LEA EAX,dword ptr [EBP + -0x118] */
    {   /* 0096ad34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad35 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad3a PUSH dword ptr [0xb54a80] */
        uint32_t v_ = rd32(0xb54a80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ad40 CALL 0x967007 */
        c->r[4] -= 4; wr32(c->r[4], 0x96ad45u);
        recomp_call(c, 0x967007u);
    }
    c->eip = 0x96ad40u; recomp_jump(c, 0x96ad45u); return;
}
__attribute__((noinline)) void fn_0096ad45(X86 *RECOMP_CTX c) {
    {   /* 0096ad45 ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ad48 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ad48u; recomp_jump(c, 0x96ad4au); return;
}
__attribute__((noinline)) void fn_0096ad4a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + c->r[0] * 2u + 0xfffffae8u))) & 0xffffu);  /* 0096ad4a MOV CX,word ptr [EBP + EAX*0x2 + -0x518] */
    {   /* 0096ad52 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ad55u; recomp_jump(c, 0x96ad6du); return; }  /* 0096ad55 JE 0x96ad6d */
    c->eip = 0x96ad55u; recomp_jump(c, 0x96ad57u); return;
}
__attribute__((noinline)) void fn_0096ad57(X86 *RECOMP_CTX c) {
    {   /* 0096ad57 OR byte ptr [EAX + 0xb54aa1],0x10 */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | 0x10u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[5] + c->r[0] + 0xfffffde8u))) & 0xffu);  /* 0096ad5e MOV CL,byte ptr [EBP + EAX*0x1 + -0x218] */
    c->eip = 0x96ad5eu; recomp_jump(c, 0x96ad65u); return;
}
__attribute__((noinline)) void fn_0096ad65(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0xb54bc0u), (uint8_t)((uint8_t)c->r[1]));  /* 0096ad65 MOV byte ptr [EAX + 0xb54bc0],CL */
    c->eip = 0x96ad6bu; recomp_jump(c, 0x96ad89u); return;  /* 0096ad6b JMP 0x96ad89 */
}
__attribute__((noinline)) void fn_0096ad6d(X86 *RECOMP_CTX c) {
    {   /* 0096ad6d TEST CL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ad70u; recomp_jump(c, 0x96ad82u); return; }  /* 0096ad70 JE 0x96ad82 */
    c->eip = 0x96ad70u; recomp_jump(c, 0x96ad72u); return;
}
__attribute__((noinline)) void fn_0096ad72(X86 *RECOMP_CTX c) {
    {   /* 0096ad72 OR byte ptr [EAX + 0xb54aa1],0x20 */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | 0x20u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[5] + c->r[0] + 0xfffffce8u))) & 0xffu);  /* 0096ad79 MOV CL,byte ptr [EBP + EAX*0x1 + -0x318] */
    c->eip = 0x96ad80u; recomp_jump(c, 0x96ad65u); return;  /* 0096ad80 JMP 0x96ad65 */
}
__attribute__((noinline)) void fn_0096ad82(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0xb54bc0u), (uint8_t)(0x0u));  /* 0096ad82 MOV byte ptr [EAX + 0xb54bc0],0x0 */
    c->eip = 0x96ad82u; recomp_jump(c, 0x96ad89u); return;
}
__attribute__((noinline)) void fn_0096ad89(X86 *RECOMP_CTX c) {
    {   /* 0096ad89 INC EAX */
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
    {   /* 0096ad8a CMP EAX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x96ad8cu; recomp_jump(c, 0x96ad4au); return; }  /* 0096ad8c JB 0x96ad4a */
    c->eip = 0x96ad8cu; recomp_jump(c, 0x96ad8eu); return;
}
__attribute__((noinline)) void fn_0096ad8e(X86 *RECOMP_CTX c) {
    c->eip = 0x96ad8eu; recomp_jump(c, 0x96add4u); return;  /* 0096ad8e JMP 0x96add4 */
}
__attribute__((noinline)) void fn_0096ad90(X86 *RECOMP_CTX c) {
    {   /* 0096ad90 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ad90u; recomp_jump(c, 0x96ad92u); return;
}
__attribute__((noinline)) void fn_0096ad92(X86 *RECOMP_CTX c) {
    {   /* 0096ad92 CMP EAX,0x41 */
        uint32_t a_ = c->r[0], b_ = 0x41u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x96ad95u; recomp_jump(c, 0x96adb0u); return; }  /* 0096ad95 JB 0x96adb0 */
    c->eip = 0x96ad95u; recomp_jump(c, 0x96ad97u); return;
}
__attribute__((noinline)) void fn_0096ad97(X86 *RECOMP_CTX c) {
    {   /* 0096ad97 CMP EAX,0x5a */
        uint32_t a_ = c->r[0], b_ = 0x5au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x96ad9au; recomp_jump(c, 0x96adb0u); return; }  /* 0096ad9a JA 0x96adb0 */
    c->eip = 0x96ad9au; recomp_jump(c, 0x96ad9cu); return;
}
__attribute__((noinline)) void fn_0096ad9c(X86 *RECOMP_CTX c) {
    {   /* 0096ad9c OR byte ptr [EAX + 0xb54aa1],0x10 */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | 0x10u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0096ada3 MOV CL,AL */
    {   /* 0096ada5 ADD CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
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
    c->eip = 0x96ada5u; recomp_jump(c, 0x96ada8u); return;
}
__attribute__((noinline)) void fn_0096ada8(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0xb54bc0u), (uint8_t)((uint8_t)c->r[1]));  /* 0096ada8 MOV byte ptr [EAX + 0xb54bc0],CL */
    c->eip = 0x96adaeu; recomp_jump(c, 0x96adcfu); return;  /* 0096adae JMP 0x96adcf */
}
__attribute__((noinline)) void fn_0096adb0(X86 *RECOMP_CTX c) {
    {   /* 0096adb0 CMP EAX,0x61 */
        uint32_t a_ = c->r[0], b_ = 0x61u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x96adb3u; recomp_jump(c, 0x96adc8u); return; }  /* 0096adb3 JB 0x96adc8 */
    c->eip = 0x96adb3u; recomp_jump(c, 0x96adb5u); return;
}
__attribute__((noinline)) void fn_0096adb5(X86 *RECOMP_CTX c) {
    {   /* 0096adb5 CMP EAX,0x7a */
        uint32_t a_ = c->r[0], b_ = 0x7au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x96adb8u; recomp_jump(c, 0x96adc8u); return; }  /* 0096adb8 JA 0x96adc8 */
    c->eip = 0x96adb8u; recomp_jump(c, 0x96adbau); return;
}
__attribute__((noinline)) void fn_0096adba(X86 *RECOMP_CTX c) {
    {   /* 0096adba OR byte ptr [EAX + 0xb54aa1],0x20 */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | 0x20u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0096adc1 MOV CL,AL */
    {   /* 0096adc3 SUB CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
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
    c->eip = 0x96adc6u; recomp_jump(c, 0x96ada8u); return;  /* 0096adc6 JMP 0x96ada8 */
}
__attribute__((noinline)) void fn_0096adc8(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0xb54bc0u), (uint8_t)(0x0u));  /* 0096adc8 MOV byte ptr [EAX + 0xb54bc0],0x0 */
    c->eip = 0x96adc8u; recomp_jump(c, 0x96adcfu); return;
}
__attribute__((noinline)) void fn_0096adcf(X86 *RECOMP_CTX c) {
    {   /* 0096adcf INC EAX */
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
    {   /* 0096add0 CMP EAX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x96add2u; recomp_jump(c, 0x96ad92u); return; }  /* 0096add2 JB 0x96ad92 */
    c->eip = 0x96add2u; recomp_jump(c, 0x96add4u); return;
}
__attribute__((noinline)) void fn_0096add4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffffcu));  /* 0096add4 MOV ECX,dword ptr [EBP + -0x4] */
    {   /* 0096add7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0096add8 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x96adddu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x96add8u; recomp_jump(c, 0x96adddu); return;
}
__attribute__((noinline)) void fn_0096addd(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096addd LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096adde RET */
}
__attribute__((noinline)) void fn_0096addf(X86 *RECOMP_CTX c) {
    {   /* 0096addf PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ade1 PUSH 0xa61850 */
        uint32_t v_ = 0xa61850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ade6 CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x96adebu);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x96ade6u; recomp_jump(c, 0x96adebu); return;
}
__attribute__((noinline)) void fn_0096adeb(X86 *RECOMP_CTX c) {
    {   /* 0096adeb PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096aded CALL 0x96593e */
        c->r[4] -= 4; wr32(c->r[4], 0x96adf2u);
        recomp_call(c, 0x96593eu);
    }
    c->eip = 0x96adedu; recomp_jump(c, 0x96adf2u); return;
}
__attribute__((noinline)) void fn_0096adf2(X86 *RECOMP_CTX c) {
    {   /* 0096adf2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0096adf3 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096adf7 CALL 0x968038 */
        c->r[4] -= 4; wr32(c->r[4], 0x96adfcu);
        recomp_call(c, 0x968038u);
    }
    c->eip = 0x96adf7u; recomp_jump(c, 0x96adfcu); return;
}
__attribute__((noinline)) void fn_0096adfc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0096adfc MOV EDI,EAX */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[7]));  /* 0096adfe MOV dword ptr [EBP + -0x20],EDI */
    c->r[6] = rd32((c->r[7] + 0x60u));  /* 0096ae01 MOV ESI,dword ptr [EDI + 0x60] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 0096ae04 MOV dword ptr [EBP + -0x1c],ESI */
    {   /* 0096ae07 CMP ESI,dword ptr [0xb54a84] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb54a84u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ae0du; recomp_jump(c, 0x96ae31u); return; }  /* 0096ae0d JE 0x96ae31 */
    c->eip = 0x96ae0du; recomp_jump(c, 0x96ae0fu); return;
}
__attribute__((noinline)) void fn_0096ae0f(X86 *RECOMP_CTX c) {
    {   /* 0096ae0f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ae11u; recomp_jump(c, 0x96ae1eu); return; }  /* 0096ae11 JE 0x96ae1e */
    c->eip = 0x96ae11u; recomp_jump(c, 0x96ae13u); return;
}
__attribute__((noinline)) void fn_0096ae13(X86 *RECOMP_CTX c) {
    {   /* 0096ae13 DEC dword ptr [ESI] */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x96ae15u; recomp_jump(c, 0x96ae1eu); return; }  /* 0096ae15 JNE 0x96ae1e */
    c->eip = 0x96ae15u; recomp_jump(c, 0x96ae17u); return;
}
__attribute__((noinline)) void fn_0096ae17(X86 *RECOMP_CTX c) {
    {   /* 0096ae17 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ae18 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x96ae1du);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x96ae18u; recomp_jump(c, 0x96ae1du); return;
}
__attribute__((noinline)) void fn_0096ae1d(X86 *RECOMP_CTX c) {
    {   /* 0096ae1d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96ae1du; recomp_jump(c, 0x96ae1eu); return;
}
__attribute__((noinline)) void fn_0096ae1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb54a84u);  /* 0096ae1e MOV EAX,dword ptr [0xb54a84] */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 0096ae23 MOV dword ptr [EDI + 0x60],EAX */
    c->r[6] = rd32(0xb54a84u);  /* 0096ae26 MOV ESI,dword ptr [0xb54a84] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 0096ae2c MOV dword ptr [EBP + -0x1c],ESI */
    {   /* 0096ae2f INC dword ptr [ESI] */
        uint32_t ad_ = c->r[6];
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
    c->eip = 0x96ae2fu; recomp_jump(c, 0x96ae31u); return;
}
__attribute__((noinline)) void fn_0096ae31(X86 *RECOMP_CTX c) {
    {   /* 0096ae31 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ae35 CALL 0x96ae45 */
        c->r[4] -= 4; wr32(c->r[4], 0x96ae3au);
        recomp_call(c, 0x96ae45u);
    }
    c->eip = 0x96ae35u; recomp_jump(c, 0x96ae3au); return;
}
__attribute__((noinline)) void fn_0096ae3a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0096ae3a MOV EAX,ESI */
    {   /* 0096ae3c CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x96ae41u);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x96ae3cu; recomp_jump(c, 0x96ae41u); return;
}
__attribute__((noinline)) void fn_0096ae41(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096ae41 RET */
}
__attribute__((noinline)) void fn_0096ae45(X86 *RECOMP_CTX c) {
    {   /* 0096ae45 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ae47 CALL 0x965889 */
        c->r[4] -= 4; wr32(c->r[4], 0x96ae4cu);
        recomp_call(c, 0x965889u);
    }
    c->eip = 0x96ae47u; recomp_jump(c, 0x96ae4cu); return;
}
__attribute__((noinline)) void fn_0096ae4c(X86 *RECOMP_CTX c) {
    {   /* 0096ae4c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096ae4d RET */
}
__attribute__((noinline)) void fn_0096ae4e(X86 *RECOMP_CTX c) {
    {   /* 0096ae4e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096ae4f MOV EBP,ESP */
    {   /* 0096ae51 SUB ESP,0x1c */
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
    c->r[0] = rd32(0xad3404u);  /* 0096ae54 MOV EAX,dword ptr [0xad3404] */
    {   /* 0096ae59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ae5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0096ae5b MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0096ae5e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ae60 CMP ESI,EBX */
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
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0096ae62 MOV dword ptr [EBP + -0x4],EAX */
    {   /* 0096ae65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x96ae66u; recomp_jump(c, 0x96afc0u); return; }  /* 0096ae66 JE 0x96afc0 */
    c->eip = 0x96ae66u; recomp_jump(c, 0x96ae6cu); return;
}
__attribute__((noinline)) void fn_0096ae6c(X86 *RECOMP_CTX c) {
    {   /* 0096ae6c XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ae6e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ae6eu; recomp_jump(c, 0x96ae70u); return;
}
__attribute__((noinline)) void fn_0096ae70(X86 *RECOMP_CTX c) {
    {   /* 0096ae70 CMP dword ptr [EAX + 0xad3e28],ESI */
        uint32_t ad_ = (c->r[0] + 0xad3e28u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ae76u; recomp_jump(c, 0x96aeddu); return; }  /* 0096ae76 JE 0x96aedd */
    c->eip = 0x96ae76u; recomp_jump(c, 0x96ae78u); return;
}
__attribute__((noinline)) void fn_0096ae78(X86 *RECOMP_CTX c) {
    {   /* 0096ae78 ADD EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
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
    {   /* 0096ae7b INC EDX */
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
    {   /* 0096ae7c CMP EAX,0xf0 */
        uint32_t a_ = c->r[0], b_ = 0xf0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x96ae81u; recomp_jump(c, 0x96ae70u); return; }  /* 0096ae81 JB 0x96ae70 */
    c->eip = 0x96ae81u; recomp_jump(c, 0x96ae83u); return;
}
__attribute__((noinline)) void fn_0096ae83(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffe8u);  /* 0096ae83 LEA EAX,dword ptr [EBP + -0x18] */
    {   /* 0096ae86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ae87 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ae88 CALL dword ptr [0x9eb1b4] */
        uint32_t t_ = rd32(0x9eb1b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x96ae8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96ae88u; recomp_jump(c, 0x96ae8eu); return;
}
__attribute__((noinline)) void fn_0096ae8e(X86 *RECOMP_CTX c) {
    {   /* 0096ae8e CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x96ae91u; recomp_jump(c, 0x96afb8u); return; }  /* 0096ae91 JNE 0x96afb8 */
    c->eip = 0x96ae91u; recomp_jump(c, 0x96ae97u); return;
}
__attribute__((noinline)) void fn_0096ae97(X86 *RECOMP_CTX c) {
    {   /* 0096ae97 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096ae99 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ae9b CMP dword ptr [EBP + -0x18],0x1 */
        uint32_t ad_ = (c->r[5] + 0xffffffe8u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ae9f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[7] = 0xb54aa0u;  /* 0096aea0 MOV EDI,0xb54aa0 */
    rep_stosd(c);  /* 0096aea5 STOSD.REP */
    stosb(c);  /* 0096aea7 STOSB */
    wr32(0xb54ba4u, (uint32_t)(c->r[6]));  /* 0096aea8 MOV dword ptr [0xb54ba4],ESI */
    wr32(0xb54a80u, (uint32_t)(c->r[3]));  /* 0096aeae MOV dword ptr [0xb54a80],EBX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x96aeb4u; recomp_jump(c, 0x96afa6u); return; }  /* 0096aeb4 JBE 0x96afa6 */
    c->eip = 0x96aeb4u; recomp_jump(c, 0x96aebau); return;
}
__attribute__((noinline)) void fn_0096aeba(X86 *RECOMP_CTX c) {
    {   /* 0096aeba CMP byte ptr [EBP + -0x12],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffeeu);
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
    if (c->eflags_zf) { c->eip = 0x96aebeu; recomp_jump(c, 0x96af7eu); return; }  /* 0096aebe JE 0x96af7e */
    c->eip = 0x96aebeu; recomp_jump(c, 0x96aec4u); return;
}
__attribute__((noinline)) void fn_0096aec4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffefu);  /* 0096aec4 LEA ECX,dword ptr [EBP + -0x11] */
    c->eip = 0x96aec4u; recomp_jump(c, 0x96aec7u); return;
}
__attribute__((noinline)) void fn_0096aec7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0096aec7 MOV DL,byte ptr [ECX] */
    {   /* 0096aec9 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96aecbu; recomp_jump(c, 0x96af7eu); return; }  /* 0096aecb JE 0x96af7e */
    c->eip = 0x96aecbu; recomp_jump(c, 0x96aed1u); return;
}
__attribute__((noinline)) void fn_0096aed1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[1] + 0xffffffffu)));  /* 0096aed1 MOVZX EAX,byte ptr [ECX + -0x1] */
    c->r[2] = (uint32_t)((uint8_t)c->r[2]);  /* 0096aed5 MOVZX EDX,DL */
    c->eip = 0x96aed8u; recomp_jump(c, 0x96af6eu); return;  /* 0096aed8 JMP 0x96af6e */
}
__attribute__((noinline)) void fn_0096aedd(X86 *RECOMP_CTX c) {
    {   /* 0096aedd PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096aedf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096aee1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[7] = 0xb54aa0u;  /* 0096aee2 MOV EDI,0xb54aa0 */
    rep_stosd(c);  /* 0096aee7 STOSD.REP */
    c->r[1] = (c->r[2] + c->r[2] * 2u);  /* 0096aee9 LEA ECX,dword ptr [EDX + EDX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0096aeec SHL ECX,0x4 */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[3]));  /* 0096aeef MOV dword ptr [EBP + -0x1c],EBX */
    stosb(c);  /* 0096aef2 STOSB */
    c->r[3] = (c->r[1] + 0xad3e38u);  /* 0096aef3 LEA EBX,dword ptr [ECX + 0xad3e38] */
    c->eip = 0x96aef3u; recomp_jump(c, 0x96aef9u); return;
}
__attribute__((noinline)) void fn_0096aef9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[3])) & 0xffu);  /* 0096aef9 MOV AL,byte ptr [EBX] */
    c->r[6] = c->r[3];  /* 0096aefb MOV ESI,EBX */
    c->eip = 0x96aefdu; recomp_jump(c, 0x96af28u); return;  /* 0096aefd JMP 0x96af28 */
}
__attribute__((noinline)) void fn_0096aeff(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x1u))) & 0xffu);  /* 0096aeff MOV DL,byte ptr [ESI + 0x1] */
    {   /* 0096af02 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96af04u; recomp_jump(c, 0x96af2cu); return; }  /* 0096af04 JE 0x96af2c */
    c->eip = 0x96af04u; recomp_jump(c, 0x96af06u); return;
}
__attribute__((noinline)) void fn_0096af06(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0096af06 MOVZX EAX,AL */
    c->r[7] = (uint32_t)((uint8_t)c->r[2]);  /* 0096af09 MOVZX EDI,DL */
    {   /* 0096af0c CMP EAX,EDI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x96af0eu; recomp_jump(c, 0x96af24u); return; }  /* 0096af0e JA 0x96af24 */
    c->eip = 0x96af0eu; recomp_jump(c, 0x96af10u); return;
}
__attribute__((noinline)) void fn_0096af10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffe4u));  /* 0096af10 MOV EDX,dword ptr [EBP + -0x1c] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[2] + 0xad3e20u))) & 0xffu);  /* 0096af13 MOV DL,byte ptr [EDX + 0xad3e20] */
    c->eip = 0x96af13u; recomp_jump(c, 0x96af19u); return;
}
__attribute__((noinline)) void fn_0096af19(X86 *RECOMP_CTX c) {
L_0096af19: ;
    {   /* 0096af19 OR byte ptr [EAX + 0xb54aa1],DL */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | (uint8_t)c->r[2]) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096af1f INC EAX */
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
    {   /* 0096af20 CMP EAX,EDI */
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
    if ((c->eflags_cf || c->eflags_zf)) { recomp_jump(c, 0x0096af19u); }  /* 0096af22 JBE 0x96af19 */
    c->eip = 0x96af22u; recomp_jump(c, 0x96af24u); return;
}
__attribute__((noinline)) void fn_0096af24(X86 *RECOMP_CTX c) {
    {   /* 0096af24 INC ESI */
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
    {   /* 0096af25 INC ESI */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0096af26 MOV AL,byte ptr [ESI] */
    c->eip = 0x96af26u; recomp_jump(c, 0x96af28u); return;
}
__attribute__((noinline)) void fn_0096af28(X86 *RECOMP_CTX c) {
    {   /* 0096af28 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96af2au; recomp_jump(c, 0x96aeffu); return; }  /* 0096af2a JNE 0x96aeff */
    c->eip = 0x96af2au; recomp_jump(c, 0x96af2cu); return;
}
__attribute__((noinline)) void fn_0096af2c(X86 *RECOMP_CTX c) {
    {   /* 0096af2c INC dword ptr [EBP + -0x1c] */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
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
    {   /* 0096af2f ADD EBX,0x8 */
        uint32_t a_ = c->r[3], b_ = 0x8u;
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
    {   /* 0096af32 CMP dword ptr [EBP + -0x1c],0x4 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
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
    if (c->eflags_cf) { c->eip = 0x96af36u; recomp_jump(c, 0x96aef9u); return; }  /* 0096af36 JB 0x96aef9 */
    c->eip = 0x96af36u; recomp_jump(c, 0x96af38u); return;
}
__attribute__((noinline)) void fn_0096af38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096af38 MOV EAX,dword ptr [EBP + 0x8] */
    wr32(0xb54ba4u, (uint32_t)(c->r[0]));  /* 0096af3b MOV dword ptr [0xb54ba4],EAX */
    wr32(0xb54a88u, (uint32_t)(0x1u));  /* 0096af40 MOV dword ptr [0xb54a88],0x1 */
    {   /* 0096af4a CALL 0x96abfb */
        c->r[4] -= 4; wr32(c->r[4], 0x96af4fu);
        recomp_call(c, 0x96abfbu);
    }
    c->eip = 0x96af4au; recomp_jump(c, 0x96af4fu); return;
}
__attribute__((noinline)) void fn_0096af4f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] + 0xad3e2cu);  /* 0096af4f LEA ECX,dword ptr [ECX + 0xad3e2c] */
    c->r[6] = c->r[1];  /* 0096af55 MOV ESI,ECX */
    c->r[7] = 0xb54bb0u;  /* 0096af57 MOV EDI,0xb54bb0 */
    movsd(c);  /* 0096af5c MOVSD */
    movsd(c);  /* 0096af5d MOVSD */
    wr32(0xb54a80u, (uint32_t)(c->r[0]));  /* 0096af5e MOV dword ptr [0xb54a80],EAX */
    movsd(c);  /* 0096af63 MOVSD */
    c->eip = 0x96af64u; recomp_jump(c, 0x96afc5u); return;  /* 0096af64 JMP 0x96afc5 */
}
__attribute__((noinline)) void fn_0096af66(X86 *RECOMP_CTX c) {
    {   /* 0096af66 OR byte ptr [EAX + 0xb54aa1],0x4 */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | 0x4u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096af6d INC EAX */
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
    c->eip = 0x96af6du; recomp_jump(c, 0x96af6eu); return;
}
__attribute__((noinline)) void fn_0096af6e(X86 *RECOMP_CTX c) {
    {   /* 0096af6e CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x96af70u; recomp_jump(c, 0x96af66u); return; }  /* 0096af70 JBE 0x96af66 */
    c->eip = 0x96af70u; recomp_jump(c, 0x96af72u); return;
}
__attribute__((noinline)) void fn_0096af72(X86 *RECOMP_CTX c) {
    {   /* 0096af72 INC ECX */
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
    {   /* 0096af73 INC ECX */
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
    {   /* 0096af74 CMP byte ptr [ECX + -0x1],0x0 */
        uint32_t ad_ = (c->r[1] + 0xffffffffu);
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
    if (!c->eflags_zf) { c->eip = 0x96af78u; recomp_jump(c, 0x96aec7u); return; }  /* 0096af78 JNE 0x96aec7 */
    c->eip = 0x96af78u; recomp_jump(c, 0x96af7eu); return;
}
__attribute__((noinline)) void fn_0096af7e(X86 *RECOMP_CTX c) {
    {   /* 0096af7e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096af80 INC ECX */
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
    c->r[0] = c->r[1];  /* 0096af81 MOV EAX,ECX */
    c->eip = 0x96af81u; recomp_jump(c, 0x96af83u); return;
}
__attribute__((noinline)) void fn_0096af83(X86 *RECOMP_CTX c) {
L_0096af83: ;
    {   /* 0096af83 OR byte ptr [EAX + 0xb54aa1],0x8 */
        uint32_t ad_ = (c->r[0] + 0xb54aa1u);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096af8a INC EAX */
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
    {   /* 0096af8b CMP EAX,0xff */
        uint32_t a_ = c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0096af83u); }  /* 0096af90 JB 0x96af83 */
    c->eip = 0x96af90u; recomp_jump(c, 0x96af92u); return;
}
__attribute__((noinline)) void fn_0096af92(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0096af92 MOV EAX,ESI */
    {   /* 0096af94 CALL 0x96abfb */
        c->r[4] -= 4; wr32(c->r[4], 0x96af99u);
        recomp_call(c, 0x96abfbu);
    }
    c->eip = 0x96af94u; recomp_jump(c, 0x96af99u); return;
}
__attribute__((noinline)) void fn_0096af99(X86 *RECOMP_CTX c) {
    wr32(0xb54a80u, (uint32_t)(c->r[0]));  /* 0096af99 MOV dword ptr [0xb54a80],EAX */
    wr32(0xb54a88u, (uint32_t)(c->r[1]));  /* 0096af9e MOV dword ptr [0xb54a88],ECX */
    c->eip = 0x96afa4u; recomp_jump(c, 0x96afacu); return;  /* 0096afa4 JMP 0x96afac */
}
__attribute__((noinline)) void fn_0096afa6(X86 *RECOMP_CTX c) {
    wr32(0xb54a88u, (uint32_t)(c->r[3]));  /* 0096afa6 MOV dword ptr [0xb54a88],EBX */
    c->eip = 0x96afa6u; recomp_jump(c, 0x96afacu); return;
}
__attribute__((noinline)) void fn_0096afac(X86 *RECOMP_CTX c) {
    {   /* 0096afac XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = 0xb54bb0u;  /* 0096afae MOV EDI,0xb54bb0 */
    stosd(c);  /* 0096afb3 STOSD */
    stosd(c);  /* 0096afb4 STOSD */
    stosd(c);  /* 0096afb5 STOSD */
    c->eip = 0x96afb6u; recomp_jump(c, 0x96afc5u); return;  /* 0096afb6 JMP 0x96afc5 */
}
__attribute__((noinline)) void fn_0096afb8(X86 *RECOMP_CTX c) {
    {   /* 0096afb8 CMP dword ptr [0xb54670],EBX */
        uint32_t ad_ = 0xb54670u;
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
    if (c->eflags_zf) { c->eip = 0x96afbeu; recomp_jump(c, 0x96afceu); return; }  /* 0096afbe JE 0x96afce */
    c->eip = 0x96afbeu; recomp_jump(c, 0x96afc0u); return;
}
__attribute__((noinline)) void fn_0096afc0(X86 *RECOMP_CTX c) {
    {   /* 0096afc0 CALL 0x96ac2a */
        c->r[4] -= 4; wr32(c->r[4], 0x96afc5u);
        recomp_call(c, 0x96ac2au);
    }
    c->eip = 0x96afc0u; recomp_jump(c, 0x96afc5u); return;
}
__attribute__((noinline)) void fn_0096afc5(X86 *RECOMP_CTX c) {
    {   /* 0096afc5 CALL 0x96ac53 */
        c->r[4] -= 4; wr32(c->r[4], 0x96afcau);
        recomp_call(c, 0x96ac53u);
    }
    c->eip = 0x96afc5u; recomp_jump(c, 0x96afcau); return;
}
__attribute__((noinline)) void fn_0096afca(X86 *RECOMP_CTX c) {
    {   /* 0096afca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96afccu; recomp_jump(c, 0x96afd1u); return;  /* 0096afcc JMP 0x96afd1 */
}
__attribute__((noinline)) void fn_0096afce(X86 *RECOMP_CTX c) {
    {   /* 0096afce OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96afceu; recomp_jump(c, 0x96afd1u); return;
}
__attribute__((noinline)) void fn_0096afd1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffffcu));  /* 0096afd1 MOV ECX,dword ptr [EBP + -0x4] */
    {   /* 0096afd4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0096afd5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0096afd6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0096afd7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x96afdcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x96afd7u; recomp_jump(c, 0x96afdcu); return;
}
__attribute__((noinline)) void fn_0096afdc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096afdc LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096afdd RET */
}
__attribute__((noinline)) void fn_0096afde(X86 *RECOMP_CTX c) {
    {   /* 0096afde PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096afe0 PUSH 0xa61860 */
        uint32_t v_ = 0xa61860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096afe5 CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x96afeau);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x96afe5u; recomp_jump(c, 0x96afeau); return;
}
__attribute__((noinline)) void fn_0096afea(X86 *RECOMP_CTX c) {
    {   /* 0096afea OR dword ptr [EBP + -0x20],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096afee PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096aff0 CALL 0x96593e */
        c->r[4] -= 4; wr32(c->r[4], 0x96aff5u);
        recomp_call(c, 0x96593eu);
    }
    c->eip = 0x96aff0u; recomp_jump(c, 0x96aff5u); return;
}
__attribute__((noinline)) void fn_0096aff5(X86 *RECOMP_CTX c) {
    {   /* 0096aff5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0096aff6 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 0096aff8 MOV dword ptr [EBP + -0x4],EDI */
    wr32(0xb54670u, (uint32_t)(c->r[7]));  /* 0096affb MOV dword ptr [0xb54670],EDI */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b001 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096b004 CMP EAX,-0x2 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b007u; recomp_jump(c, 0x96b01bu); return; }  /* 0096b007 JNE 0x96b01b */
    c->eip = 0x96b007u; recomp_jump(c, 0x96b009u); return;
}
__attribute__((noinline)) void fn_0096b009(X86 *RECOMP_CTX c) {
    wr32(0xb54670u, (uint32_t)(0x1u));  /* 0096b009 MOV dword ptr [0xb54670],0x1 */
    {   /* 0096b013 CALL dword ptr [0x9eb1e8] */
        uint32_t t_ = rd32(0x9eb1e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x96b019u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b013u; recomp_jump(c, 0x96b019u); return;
}
__attribute__((noinline)) void fn_0096b019(X86 *RECOMP_CTX c) {
    c->eip = 0x96b019u; recomp_jump(c, 0x96b046u); return;  /* 0096b019 JMP 0x96b046 */
}
__attribute__((noinline)) void fn_0096b01b(X86 *RECOMP_CTX c) {
    {   /* 0096b01b CMP EAX,-0x3 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b01eu; recomp_jump(c, 0x96b032u); return; }  /* 0096b01e JNE 0x96b032 */
    c->eip = 0x96b01eu; recomp_jump(c, 0x96b020u); return;
}
__attribute__((noinline)) void fn_0096b020(X86 *RECOMP_CTX c) {
    wr32(0xb54670u, (uint32_t)(0x1u));  /* 0096b020 MOV dword ptr [0xb54670],0x1 */
    {   /* 0096b02a CALL dword ptr [0x9eb1e4] */
        uint32_t t_ = rd32(0x9eb1e4u);
        c->r[4] -= 4; wr32(c->r[4], 0x96b030u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b02au; recomp_jump(c, 0x96b030u); return;
}
__attribute__((noinline)) void fn_0096b030(X86 *RECOMP_CTX c) {
    c->eip = 0x96b030u; recomp_jump(c, 0x96b046u); return;  /* 0096b030 JMP 0x96b046 */
}
__attribute__((noinline)) void fn_0096b032(X86 *RECOMP_CTX c) {
    {   /* 0096b032 CMP EAX,-0x4 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b035u; recomp_jump(c, 0x96b046u); return; }  /* 0096b035 JNE 0x96b046 */
    c->eip = 0x96b035u; recomp_jump(c, 0x96b037u); return;
}
__attribute__((noinline)) void fn_0096b037(X86 *RECOMP_CTX c) {
    wr32(0xb54670u, (uint32_t)(0x1u));  /* 0096b037 MOV dword ptr [0xb54670],0x1 */
    c->r[0] = rd32(0xb54824u);  /* 0096b041 MOV EAX,dword ptr [0xb54824] */
    c->eip = 0x96b041u; recomp_jump(c, 0x96b046u); return;
}
__attribute__((noinline)) void fn_0096b046(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0096b046 MOV dword ptr [EBP + 0x8],EAX */
    {   /* 0096b049 CMP EAX,dword ptr [0xb54ba4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb54ba4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b04fu; recomp_jump(c, 0x96b110u); return; }  /* 0096b04f JE 0x96b110 */
    c->eip = 0x96b04fu; recomp_jump(c, 0x96b055u); return;
}
__attribute__((noinline)) void fn_0096b055(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb54a84u);  /* 0096b055 MOV ESI,dword ptr [0xb54a84] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[6]));  /* 0096b05b MOV dword ptr [EBP + -0x24],ESI */
    {   /* 0096b05e CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x96b060u; recomp_jump(c, 0x96b066u); return; }  /* 0096b060 JE 0x96b066 */
    c->eip = 0x96b060u; recomp_jump(c, 0x96b062u); return;
}
__attribute__((noinline)) void fn_0096b062(X86 *RECOMP_CTX c) {
    {   /* 0096b062 CMP dword ptr [ESI],EDI */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x96b064u; recomp_jump(c, 0x96b076u); return; }  /* 0096b064 JE 0x96b076 */
    c->eip = 0x96b064u; recomp_jump(c, 0x96b066u); return;
}
__attribute__((noinline)) void fn_0096b066(X86 *RECOMP_CTX c) {
    {   /* 0096b066 PUSH 0x220 */
        uint32_t v_ = 0x220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b06b CALL 0x9600a7 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b070u);
        recomp_call(c, 0x9600a7u);
    }
    c->eip = 0x96b06bu; recomp_jump(c, 0x96b070u); return;
}
__attribute__((noinline)) void fn_0096b070(X86 *RECOMP_CTX c) {
    {   /* 0096b070 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[6] = c->r[0];  /* 0096b071 MOV ESI,EAX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[6]));  /* 0096b073 MOV dword ptr [EBP + -0x24],ESI */
    c->eip = 0x96b073u; recomp_jump(c, 0x96b076u); return;
}
__attribute__((noinline)) void fn_0096b076(X86 *RECOMP_CTX c) {
    {   /* 0096b076 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x96b078u; recomp_jump(c, 0x96b0f9u); return; }  /* 0096b078 JE 0x96b0f9 */
    c->eip = 0x96b078u; recomp_jump(c, 0x96b07au); return;
}
__attribute__((noinline)) void fn_0096b07a(X86 *RECOMP_CTX c) {
    {   /* 0096b07a PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b07d CALL 0x96ae4e */
        c->r[4] -= 4; wr32(c->r[4], 0x96b082u);
        recomp_call(c, 0x96ae4eu);
    }
    c->eip = 0x96b07du; recomp_jump(c, 0x96b082u); return;
}
__attribute__((noinline)) void fn_0096b082(X86 *RECOMP_CTX c) {
    {   /* 0096b082 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 0096b083 MOV dword ptr [EBP + -0x20],EAX */
    {   /* 0096b086 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x96b088u; recomp_jump(c, 0x96b0f9u); return; }  /* 0096b088 JNE 0x96b0f9 */
    c->eip = 0x96b088u; recomp_jump(c, 0x96b08au); return;
}
__attribute__((noinline)) void fn_0096b08a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0096b08a MOV dword ptr [ESI],EDI */
    c->r[0] = rd32(0xb54ba4u);  /* 0096b08c MOV EAX,dword ptr [0xb54ba4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0096b091 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = rd32(0xb54a88u);  /* 0096b094 MOV EAX,dword ptr [0xb54a88] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0096b099 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32(0xb54a80u);  /* 0096b09c MOV EAX,dword ptr [0xb54a80] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0096b0a1 MOV dword ptr [ESI + 0xc],EAX */
    {   /* 0096b0a4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b0a4u; recomp_jump(c, 0x96b0a6u); return;
}
__attribute__((noinline)) void fn_0096b0a6(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0096b0a6 MOV dword ptr [EBP + -0x1c],EAX */
    {   /* 0096b0a9 CMP EAX,0x5 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x96b0acu; recomp_jump(c, 0x96b0beu); return; }  /* 0096b0ac JGE 0x96b0be */
    c->eip = 0x96b0acu; recomp_jump(c, 0x96b0aeu); return;
}
__attribute__((noinline)) void fn_0096b0ae(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] * 2u + 0xb54bb0u))) & 0xffffu);  /* 0096b0ae MOV CX,word ptr [EAX*0x2 + 0xb54bb0] */
    wr16((c->r[6] + c->r[0] * 2u + 0x10u), (uint16_t)((uint16_t)c->r[1]));  /* 0096b0b6 MOV word ptr [ESI + EAX*0x2 + 0x10],CX */
    {   /* 0096b0bb INC EAX */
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
    c->eip = 0x96b0bcu; recomp_jump(c, 0x96b0a6u); return;  /* 0096b0bc JMP 0x96b0a6 */
}
__attribute__((noinline)) void fn_0096b0be(X86 *RECOMP_CTX c) {
    {   /* 0096b0be XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b0beu; recomp_jump(c, 0x96b0c0u); return;
}
__attribute__((noinline)) void fn_0096b0c0(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0096b0c0 MOV dword ptr [EBP + -0x1c],EAX */
    {   /* 0096b0c3 CMP EAX,0x101 */
        uint32_t a_ = c->r[0], b_ = 0x101u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x96b0c8u; recomp_jump(c, 0x96b0d7u); return; }  /* 0096b0c8 JGE 0x96b0d7 */
    c->eip = 0x96b0c8u; recomp_jump(c, 0x96b0cau); return;
}
__attribute__((noinline)) void fn_0096b0ca(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xb54aa0u))) & 0xffu);  /* 0096b0ca MOV CL,byte ptr [EAX + 0xb54aa0] */
    wr8((c->r[0] + c->r[6] + 0x1cu), (uint8_t)((uint8_t)c->r[1]));  /* 0096b0d0 MOV byte ptr [EAX + ESI*0x1 + 0x1c],CL */
    {   /* 0096b0d4 INC EAX */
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
    c->eip = 0x96b0d5u; recomp_jump(c, 0x96b0c0u); return;  /* 0096b0d5 JMP 0x96b0c0 */
}
__attribute__((noinline)) void fn_0096b0d7(X86 *RECOMP_CTX c) {
    {   /* 0096b0d7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b0d7u; recomp_jump(c, 0x96b0d9u); return;
}
__attribute__((noinline)) void fn_0096b0d9(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0096b0d9 MOV dword ptr [EBP + -0x1c],EAX */
    {   /* 0096b0dc CMP EAX,0x100 */
        uint32_t a_ = c->r[0], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x96b0e1u; recomp_jump(c, 0x96b0f3u); return; }  /* 0096b0e1 JGE 0x96b0f3 */
    c->eip = 0x96b0e1u; recomp_jump(c, 0x96b0e3u); return;
}
__attribute__((noinline)) void fn_0096b0e3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xb54bc0u))) & 0xffu);  /* 0096b0e3 MOV CL,byte ptr [EAX + 0xb54bc0] */
    wr8((c->r[0] + c->r[6] + 0x11du), (uint8_t)((uint8_t)c->r[1]));  /* 0096b0e9 MOV byte ptr [EAX + ESI*0x1 + 0x11d],CL */
    {   /* 0096b0f0 INC EAX */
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
    c->eip = 0x96b0f1u; recomp_jump(c, 0x96b0d9u); return;  /* 0096b0f1 JMP 0x96b0d9 */
}
__attribute__((noinline)) void fn_0096b0f3(X86 *RECOMP_CTX c) {
    wr32(0xb54a84u, (uint32_t)(c->r[6]));  /* 0096b0f3 MOV dword ptr [0xb54a84],ESI */
    c->eip = 0x96b0f3u; recomp_jump(c, 0x96b0f9u); return;
}
__attribute__((noinline)) void fn_0096b0f9(X86 *RECOMP_CTX c) {
    {   /* 0096b0f9 CMP dword ptr [EBP + -0x20],-0x1 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b0fdu; recomp_jump(c, 0x96b113u); return; }  /* 0096b0fd JNE 0x96b113 */
    c->eip = 0x96b0fdu; recomp_jump(c, 0x96b0ffu); return;
}
__attribute__((noinline)) void fn_0096b0ff(X86 *RECOMP_CTX c) {
    {   /* 0096b0ff CMP ESI,dword ptr [0xb54a84] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb54a84u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b105u; recomp_jump(c, 0x96b113u); return; }  /* 0096b105 JE 0x96b113 */
    c->eip = 0x96b105u; recomp_jump(c, 0x96b107u); return;
}
__attribute__((noinline)) void fn_0096b107(X86 *RECOMP_CTX c) {
    {   /* 0096b107 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b108 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b10du);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x96b108u; recomp_jump(c, 0x96b10du); return;
}
__attribute__((noinline)) void fn_0096b10d(X86 *RECOMP_CTX c) {
    {   /* 0096b10d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b10eu; recomp_jump(c, 0x96b113u); return;  /* 0096b10e JMP 0x96b113 */
}
__attribute__((noinline)) void fn_0096b110(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[7]));  /* 0096b110 MOV dword ptr [EBP + -0x20],EDI */
    c->eip = 0x96b110u; recomp_jump(c, 0x96b113u); return;
}
__attribute__((noinline)) void fn_0096b113(X86 *RECOMP_CTX c) {
    {   /* 0096b113 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b117 CALL 0x96b125 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b11cu);
        recomp_call(c, 0x96b125u);
    }
    c->eip = 0x96b117u; recomp_jump(c, 0x96b11cu); return;
}
__attribute__((noinline)) void fn_0096b11c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 0096b11c MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 0096b11f CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b124u);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x96b11fu; recomp_jump(c, 0x96b124u); return;
}
__attribute__((noinline)) void fn_0096b124(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b124 RET */
}
__attribute__((noinline)) void fn_0096b125(X86 *RECOMP_CTX c) {
    {   /* 0096b125 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b127 CALL 0x965889 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b12cu);
        recomp_call(c, 0x965889u);
    }
    c->eip = 0x96b127u; recomp_jump(c, 0x96b12cu); return;
}
__attribute__((noinline)) void fn_0096b12c(X86 *RECOMP_CTX c) {
    {   /* 0096b12c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b12d RET */
}
bool unit_0096ac85(X86* c, uint32_t va) {
    switch (va) {
    case 0x96ac85: fn_0096ac85(c); return true;
    case 0x96ac91: fn_0096ac91(c); return true;
    case 0x96ac9f: fn_0096ac9f(c); return true;
    case 0x96aca4: fn_0096aca4(c); return true;
    case 0x96acae: fn_0096acae(c); return true;
    case 0x96accb: fn_0096accb(c); return true;
    case 0x96acd3: fn_0096acd3(c); return true;
    case 0x96acd5: fn_0096acd5(c); return true;
    case 0x96acf9: fn_0096acf9(c); return true;
    case 0x96ad1d: fn_0096ad1d(c); return true;
    case 0x96ad45: fn_0096ad45(c); return true;
    case 0x96ad4a: fn_0096ad4a(c); return true;
    case 0x96ad57: fn_0096ad57(c); return true;
    case 0x96ad65: fn_0096ad65(c); return true;
    case 0x96ad6d: fn_0096ad6d(c); return true;
    case 0x96ad72: fn_0096ad72(c); return true;
    case 0x96ad82: fn_0096ad82(c); return true;
    case 0x96ad89: fn_0096ad89(c); return true;
    case 0x96ad8e: fn_0096ad8e(c); return true;
    case 0x96ad90: fn_0096ad90(c); return true;
    case 0x96ad92: fn_0096ad92(c); return true;
    case 0x96ad97: fn_0096ad97(c); return true;
    case 0x96ad9c: fn_0096ad9c(c); return true;
    case 0x96ada8: fn_0096ada8(c); return true;
    case 0x96adb0: fn_0096adb0(c); return true;
    case 0x96adb5: fn_0096adb5(c); return true;
    case 0x96adba: fn_0096adba(c); return true;
    case 0x96adc8: fn_0096adc8(c); return true;
    case 0x96adcf: fn_0096adcf(c); return true;
    case 0x96add4: fn_0096add4(c); return true;
    case 0x96addd: fn_0096addd(c); return true;
    case 0x96addf: fn_0096addf(c); return true;
    case 0x96adeb: fn_0096adeb(c); return true;
    case 0x96adf2: fn_0096adf2(c); return true;
    case 0x96adfc: fn_0096adfc(c); return true;
    case 0x96ae0f: fn_0096ae0f(c); return true;
    case 0x96ae13: fn_0096ae13(c); return true;
    case 0x96ae17: fn_0096ae17(c); return true;
    case 0x96ae1d: fn_0096ae1d(c); return true;
    case 0x96ae1e: fn_0096ae1e(c); return true;
    case 0x96ae31: fn_0096ae31(c); return true;
    case 0x96ae3a: fn_0096ae3a(c); return true;
    case 0x96ae41: fn_0096ae41(c); return true;
    case 0x96ae45: fn_0096ae45(c); return true;
    case 0x96ae4c: fn_0096ae4c(c); return true;
    case 0x96ae4e: fn_0096ae4e(c); return true;
    case 0x96ae6c: fn_0096ae6c(c); return true;
    case 0x96ae70: fn_0096ae70(c); return true;
    case 0x96ae78: fn_0096ae78(c); return true;
    case 0x96ae83: fn_0096ae83(c); return true;
    case 0x96ae8e: fn_0096ae8e(c); return true;
    case 0x96ae97: fn_0096ae97(c); return true;
    case 0x96aeba: fn_0096aeba(c); return true;
    case 0x96aec4: fn_0096aec4(c); return true;
    case 0x96aec7: fn_0096aec7(c); return true;
    case 0x96aed1: fn_0096aed1(c); return true;
    case 0x96aedd: fn_0096aedd(c); return true;
    case 0x96aef9: fn_0096aef9(c); return true;
    case 0x96aeff: fn_0096aeff(c); return true;
    case 0x96af06: fn_0096af06(c); return true;
    case 0x96af10: fn_0096af10(c); return true;
    case 0x96af19: fn_0096af19(c); return true;
    case 0x96af24: fn_0096af24(c); return true;
    case 0x96af28: fn_0096af28(c); return true;
    case 0x96af2c: fn_0096af2c(c); return true;
    case 0x96af38: fn_0096af38(c); return true;
    case 0x96af4f: fn_0096af4f(c); return true;
    case 0x96af66: fn_0096af66(c); return true;
    case 0x96af6e: fn_0096af6e(c); return true;
    case 0x96af72: fn_0096af72(c); return true;
    case 0x96af7e: fn_0096af7e(c); return true;
    case 0x96af83: fn_0096af83(c); return true;
    case 0x96af92: fn_0096af92(c); return true;
    case 0x96af99: fn_0096af99(c); return true;
    case 0x96afa6: fn_0096afa6(c); return true;
    case 0x96afac: fn_0096afac(c); return true;
    case 0x96afb8: fn_0096afb8(c); return true;
    case 0x96afc0: fn_0096afc0(c); return true;
    case 0x96afc5: fn_0096afc5(c); return true;
    case 0x96afca: fn_0096afca(c); return true;
    case 0x96afce: fn_0096afce(c); return true;
    case 0x96afd1: fn_0096afd1(c); return true;
    case 0x96afdc: fn_0096afdc(c); return true;
    case 0x96afde: fn_0096afde(c); return true;
    case 0x96afea: fn_0096afea(c); return true;
    case 0x96aff5: fn_0096aff5(c); return true;
    case 0x96b009: fn_0096b009(c); return true;
    case 0x96b019: fn_0096b019(c); return true;
    case 0x96b01b: fn_0096b01b(c); return true;
    case 0x96b020: fn_0096b020(c); return true;
    case 0x96b030: fn_0096b030(c); return true;
    case 0x96b032: fn_0096b032(c); return true;
    case 0x96b037: fn_0096b037(c); return true;
    case 0x96b046: fn_0096b046(c); return true;
    case 0x96b055: fn_0096b055(c); return true;
    case 0x96b062: fn_0096b062(c); return true;
    case 0x96b066: fn_0096b066(c); return true;
    case 0x96b070: fn_0096b070(c); return true;
    case 0x96b076: fn_0096b076(c); return true;
    case 0x96b07a: fn_0096b07a(c); return true;
    case 0x96b082: fn_0096b082(c); return true;
    case 0x96b08a: fn_0096b08a(c); return true;
    case 0x96b0a6: fn_0096b0a6(c); return true;
    case 0x96b0ae: fn_0096b0ae(c); return true;
    case 0x96b0be: fn_0096b0be(c); return true;
    case 0x96b0c0: fn_0096b0c0(c); return true;
    case 0x96b0ca: fn_0096b0ca(c); return true;
    case 0x96b0d7: fn_0096b0d7(c); return true;
    case 0x96b0d9: fn_0096b0d9(c); return true;
    case 0x96b0e3: fn_0096b0e3(c); return true;
    case 0x96b0f3: fn_0096b0f3(c); return true;
    case 0x96b0f9: fn_0096b0f9(c); return true;
    case 0x96b0ff: fn_0096b0ff(c); return true;
    case 0x96b107: fn_0096b107(c); return true;
    case 0x96b10d: fn_0096b10d(c); return true;
    case 0x96b110: fn_0096b110(c); return true;
    case 0x96b113: fn_0096b113(c); return true;
    case 0x96b11c: fn_0096b11c(c); return true;
    case 0x96b124: fn_0096b124(c); return true;
    case 0x96b125: fn_0096b125(c); return true;
    case 0x96b12c: fn_0096b12c(c); return true;
    default: return false;
    }
}
