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
__attribute__((noinline)) void fn_0070c0c0(X86 *RECOMP_CTX c) {
    {   /* 0070c0c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c0c1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c0c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c0c6 MOV EAX,EBX */
    {   /* 0070c0c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c0c9 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c0cc LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c0ccu; recomp_jump(c, 0x70c0d0u); return;
}
__attribute__((noinline)) void fn_0070c0d0(X86 *RECOMP_CTX c) {
L_0070c0d0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c0d0 MOV CL,byte ptr [EAX] */
    {   /* 0070c0d2 INC EAX */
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
    {   /* 0070c0d3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c0d0u); }  /* 0070c0d5 JNE 0x70c0d0 */
    c->eip = 0x70c0d5u; recomp_jump(c, 0x70c0d7u); return;
}
__attribute__((noinline)) void fn_0070c0d7(X86 *RECOMP_CTX c) {
    {   /* 0070c0d7 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x9u);  /* 0070c0d9 LEA ESI,dword ptr [EAX + 0x9] */
    {   /* 0070c0dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c0dd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c0e2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c0ddu; recomp_jump(c, 0x70c0e2u); return;
}
__attribute__((noinline)) void fn_0070c0e2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c0e2 MOV EDI,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0070c0e4 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0070c0e8 ADD ESP,0x4 */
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
    {   /* 0070c0eb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c0ed PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x70c0eeu; recomp_jump(c, 0x70c105u); return; }  /* 0070c0ee JE 0x70c105 */
    c->eip = 0x70c0eeu; recomp_jump(c, 0x70c0f0u); return;
}
__attribute__((noinline)) void fn_0070c0f0(X86 *RECOMP_CTX c) {
    {   /* 0070c0f0 PUSH 0xa3c1a8 */
        uint32_t v_ = 0xa3c1a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c0f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c0f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c0f7 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c0fcu);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c0f7u; recomp_jump(c, 0x70c0fcu); return;
}
__attribute__((noinline)) void fn_0070c0fc(X86 *RECOMP_CTX c) {
    {   /* 0070c0fc ADD ESP,0x10 */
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
    c->r[0] = c->r[7];  /* 0070c0ff MOV EAX,EDI */
    {   /* 0070c101 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c102 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c103 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c104 RET */
}
__attribute__((noinline)) void fn_0070c105(X86 *RECOMP_CTX c) {
    {   /* 0070c105 PUSH 0xa3c19c */
        uint32_t v_ = 0xa3c19cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c10a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c10b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c10c CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c111u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c10cu; recomp_jump(c, 0x70c111u); return;
}
__attribute__((noinline)) void fn_0070c111(X86 *RECOMP_CTX c) {
    {   /* 0070c111 ADD ESP,0x10 */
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
    c->r[0] = c->r[7];  /* 0070c114 MOV EAX,EDI */
    {   /* 0070c116 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c117 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c118 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c119 RET */
}
__attribute__((noinline)) void fn_0070c160(X86 *RECOMP_CTX c) {
    {   /* 0070c160 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c161 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c165 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c166 MOV EAX,EBX */
    {   /* 0070c168 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c169 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c16c LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c16cu; recomp_jump(c, 0x70c170u); return;
}
__attribute__((noinline)) void fn_0070c170(X86 *RECOMP_CTX c) {
L_0070c170: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c170 MOV CL,byte ptr [EAX] */
    {   /* 0070c172 INC EAX */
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
    {   /* 0070c173 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c170u); }  /* 0070c175 JNE 0x70c170 */
    c->eip = 0x70c175u; recomp_jump(c, 0x70c177u); return;
}
__attribute__((noinline)) void fn_0070c177(X86 *RECOMP_CTX c) {
    {   /* 0070c177 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x7u);  /* 0070c179 LEA ESI,dword ptr [EAX + 0x7] */
    {   /* 0070c17c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c17d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c182u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c17du; recomp_jump(c, 0x70c182u); return;
}
__attribute__((noinline)) void fn_0070c182(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c182 MOV EDI,EAX */
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x18u)));  /* 0070c184 MOVZX EAX,byte ptr [ESP + 0x18] */
    {   /* 0070c189 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c18a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c18b PUSH 0xa3c1bc */
        uint32_t v_ = 0xa3c1bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c190 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c191 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c192 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c197u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c192u; recomp_jump(c, 0x70c197u); return;
}
__attribute__((noinline)) void fn_0070c197(X86 *RECOMP_CTX c) {
    {   /* 0070c197 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c19a MOV EAX,EDI */
    {   /* 0070c19c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c19d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c19e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c19f RET */
}
__attribute__((noinline)) void fn_0070c1a0(X86 *RECOMP_CTX c) {
    {   /* 0070c1a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c1a1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c1a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c1a6 MOV EAX,EBX */
    {   /* 0070c1a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c1a9 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c1ac LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c1acu; recomp_jump(c, 0x70c1b0u); return;
}
__attribute__((noinline)) void fn_0070c1b0(X86 *RECOMP_CTX c) {
L_0070c1b0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c1b0 MOV CL,byte ptr [EAX] */
    {   /* 0070c1b2 INC EAX */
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
    {   /* 0070c1b3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c1b0u); }  /* 0070c1b5 JNE 0x70c1b0 */
    c->eip = 0x70c1b5u; recomp_jump(c, 0x70c1b7u); return;
}
__attribute__((noinline)) void fn_0070c1b7(X86 *RECOMP_CTX c) {
    {   /* 0070c1b7 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0xau);  /* 0070c1b9 LEA ESI,dword ptr [EAX + 0xa] */
    {   /* 0070c1bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1bd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c1c2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c1bdu; recomp_jump(c, 0x70c1c2u); return;
}
__attribute__((noinline)) void fn_0070c1c2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c1c2 MOV EDI,EAX */
    c->r[0] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[4] + 0x18u)));  /* 0070c1c4 MOVSX EAX,word ptr [ESP + 0x18] */
    {   /* 0070c1c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1cb PUSH 0xa3c1c4 */
        uint32_t v_ = 0xa3c1c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1d2 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c1d7u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c1d2u; recomp_jump(c, 0x70c1d7u); return;
}
__attribute__((noinline)) void fn_0070c1d7(X86 *RECOMP_CTX c) {
    {   /* 0070c1d7 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c1da MOV EAX,EDI */
    {   /* 0070c1dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c1dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c1de POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c1df RET */
}
__attribute__((noinline)) void fn_0070c1e0(X86 *RECOMP_CTX c) {
    {   /* 0070c1e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c1e1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c1e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c1e6 MOV EAX,EBX */
    {   /* 0070c1e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c1e9 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c1ec LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c1ecu; recomp_jump(c, 0x70c1f0u); return;
}
__attribute__((noinline)) void fn_0070c1f0(X86 *RECOMP_CTX c) {
L_0070c1f0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c1f0 MOV CL,byte ptr [EAX] */
    {   /* 0070c1f2 INC EAX */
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
    {   /* 0070c1f3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c1f0u); }  /* 0070c1f5 JNE 0x70c1f0 */
    c->eip = 0x70c1f5u; recomp_jump(c, 0x70c1f7u); return;
}
__attribute__((noinline)) void fn_0070c1f7(X86 *RECOMP_CTX c) {
    {   /* 0070c1f7 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x9u);  /* 0070c1f9 LEA ESI,dword ptr [EAX + 0x9] */
    {   /* 0070c1fc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c1fd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c202u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c1fdu; recomp_jump(c, 0x70c202u); return;
}
__attribute__((noinline)) void fn_0070c202(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c202 MOV EDI,EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0070c204 MOVZX EAX,word ptr [ESP + 0x18] */
    {   /* 0070c209 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c20a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c20b PUSH 0xa3c1d0 */
        uint32_t v_ = 0xa3c1d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c210 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c211 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c212 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c217u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c212u; recomp_jump(c, 0x70c217u); return;
}
__attribute__((noinline)) void fn_0070c217(X86 *RECOMP_CTX c) {
    {   /* 0070c217 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c21a MOV EAX,EDI */
    {   /* 0070c21c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c21d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c21e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c21f RET */
}
__attribute__((noinline)) void fn_0070c220(X86 *RECOMP_CTX c) {
    {   /* 0070c220 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c221 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c225 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c226 MOV EAX,EBX */
    {   /* 0070c228 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c229 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c22c LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c22cu; recomp_jump(c, 0x70c230u); return;
}
__attribute__((noinline)) void fn_0070c230(X86 *RECOMP_CTX c) {
L_0070c230: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c230 MOV CL,byte ptr [EAX] */
    {   /* 0070c232 INC EAX */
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
    {   /* 0070c233 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c230u); }  /* 0070c235 JNE 0x70c230 */
    c->eip = 0x70c235u; recomp_jump(c, 0x70c237u); return;
}
__attribute__((noinline)) void fn_0070c237(X86 *RECOMP_CTX c) {
    {   /* 0070c237 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0xfu);  /* 0070c239 LEA ESI,dword ptr [EAX + 0xf] */
    {   /* 0070c23c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c23d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c242u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c23du; recomp_jump(c, 0x70c242u); return;
}
__attribute__((noinline)) void fn_0070c242(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c242 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070c244 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0070c248 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c249 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c24a PUSH 0xa0911c */
        uint32_t v_ = 0xa0911cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c24f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c250 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c251 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c256u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c251u; recomp_jump(c, 0x70c256u); return;
}
__attribute__((noinline)) void fn_0070c256(X86 *RECOMP_CTX c) {
    {   /* 0070c256 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c259 MOV EAX,EDI */
    {   /* 0070c25b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c25c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c25d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c25e RET */
}
__attribute__((noinline)) void fn_0070c260(X86 *RECOMP_CTX c) {
    {   /* 0070c260 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c261 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c265 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c266 MOV EAX,EBX */
    {   /* 0070c268 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c269 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c26c LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c26cu; recomp_jump(c, 0x70c270u); return;
}
__attribute__((noinline)) void fn_0070c270(X86 *RECOMP_CTX c) {
L_0070c270: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c270 MOV CL,byte ptr [EAX] */
    {   /* 0070c272 INC EAX */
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
    {   /* 0070c273 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c270u); }  /* 0070c275 JNE 0x70c270 */
    c->eip = 0x70c275u; recomp_jump(c, 0x70c277u); return;
}
__attribute__((noinline)) void fn_0070c277(X86 *RECOMP_CTX c) {
    {   /* 0070c277 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0xeu);  /* 0070c279 LEA ESI,dword ptr [EAX + 0xe] */
    {   /* 0070c27c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c27d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c282u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c27du; recomp_jump(c, 0x70c282u); return;
}
__attribute__((noinline)) void fn_0070c282(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c282 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070c284 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0070c288 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c289 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c28a PUSH 0xa3c1bc */
        uint32_t v_ = 0xa3c1bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c28f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c290 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c291 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c296u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c291u; recomp_jump(c, 0x70c296u); return;
}
__attribute__((noinline)) void fn_0070c296(X86 *RECOMP_CTX c) {
    {   /* 0070c296 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c299 MOV EAX,EDI */
    {   /* 0070c29b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c29c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c29d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c29e RET */
}
__attribute__((noinline)) void fn_0070c2a0(X86 *RECOMP_CTX c) {
    {   /* 0070c2a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c2a1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c2a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c2a6 MOV EAX,EBX */
    {   /* 0070c2a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c2a9 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c2ac LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c2acu; recomp_jump(c, 0x70c2b0u); return;
}
__attribute__((noinline)) void fn_0070c2b0(X86 *RECOMP_CTX c) {
L_0070c2b0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c2b0 MOV CL,byte ptr [EAX] */
    {   /* 0070c2b2 INC EAX */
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
    {   /* 0070c2b3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c2b0u); }  /* 0070c2b5 JNE 0x70c2b0 */
    c->eip = 0x70c2b5u; recomp_jump(c, 0x70c2b7u); return;
}
__attribute__((noinline)) void fn_0070c2b7(X86 *RECOMP_CTX c) {
    {   /* 0070c2b7 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x14u);  /* 0070c2b9 LEA ESI,dword ptr [EAX + 0x14] */
    {   /* 0070c2bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c2bd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c2c2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c2bdu; recomp_jump(c, 0x70c2c2u); return;
}
__attribute__((noinline)) void fn_0070c2c2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0070c2c2 FLD float ptr [ESP + 0x18] */
    {   /* 0070c2c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c2c7 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0070c2ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c2cb PUSH 0xa3c1dc */
        uint32_t v_ = 0xa3c1dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0070c2d0 MOV EDI,EAX */
    {   /* 0070c2d2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c2d3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c2d4 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c2d9u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c2d4u; recomp_jump(c, 0x70c2d9u); return;
}
__attribute__((noinline)) void fn_0070c2d9(X86 *RECOMP_CTX c) {
    {   /* 0070c2d9 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c2dc MOV EAX,EDI */
    {   /* 0070c2de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c2df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c2e0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c2e1 RET */
}
__attribute__((noinline)) void fn_0070c2f0(X86 *RECOMP_CTX c) {
    {   /* 0070c2f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070c2f1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070c2f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070c2f6 MOV EAX,EBX */
    {   /* 0070c2f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c2f9 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070c2fc LEA ESP,dword ptr [ESP] */
    c->eip = 0x70c2fcu; recomp_jump(c, 0x70c300u); return;
}
__attribute__((noinline)) void fn_0070c300(X86 *RECOMP_CTX c) {
L_0070c300: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c300 MOV CL,byte ptr [EAX] */
    {   /* 0070c302 INC EAX */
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
    {   /* 0070c303 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c300u); }  /* 0070c305 JNE 0x70c300 */
    c->eip = 0x70c305u; recomp_jump(c, 0x70c307u); return;
}
__attribute__((noinline)) void fn_0070c307(X86 *RECOMP_CTX c) {
    {   /* 0070c307 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x10u);  /* 0070c309 LEA ESI,dword ptr [EAX + 0x10] */
    {   /* 0070c30c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c30d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c312u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c30du; recomp_jump(c, 0x70c312u); return;
}
__attribute__((noinline)) void fn_0070c312(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070c312 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070c314 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0070c318 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c319 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c31a PUSH 0xa3c1e4 */
        uint32_t v_ = 0xa3c1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c31f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c320 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c321 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c326u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c321u; recomp_jump(c, 0x70c326u); return;
}
__attribute__((noinline)) void fn_0070c326(X86 *RECOMP_CTX c) {
    {   /* 0070c326 ADD ESP,0x18 */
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
    c->r[0] = c->r[7];  /* 0070c329 MOV EAX,EDI */
    {   /* 0070c32b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c32c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c32d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c32e RET */
}
__attribute__((noinline)) void fn_0070c330(X86 *RECOMP_CTX c) {
    {   /* 0070c330 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0070c331 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0070c335 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c337 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c338 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x70c339u; recomp_jump(c, 0x70c382u); return; }  /* 0070c339 JE 0x70c382 */
    c->eip = 0x70c339u; recomp_jump(c, 0x70c33bu); return;
}
__attribute__((noinline)) void fn_0070c33b(X86 *RECOMP_CTX c) {
    {   /* 0070c33b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0070c33c MOV EBP,dword ptr [ESP + 0x14] */
    c->r[0] = c->r[5];  /* 0070c340 MOV EAX,EBP */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c342 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x70c342u; recomp_jump(c, 0x70c345u); return;
}
__attribute__((noinline)) void fn_0070c345(X86 *RECOMP_CTX c) {
L_0070c345: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c345 MOV CL,byte ptr [EAX] */
    {   /* 0070c347 INC EAX */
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
    {   /* 0070c348 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c345u); }  /* 0070c34a JNE 0x70c345 */
    c->eip = 0x70c34au; recomp_jump(c, 0x70c34cu); return;
}
__attribute__((noinline)) void fn_0070c34c(X86 *RECOMP_CTX c) {
    {   /* 0070c34c SUB EAX,EDX */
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
    c->r[2] = c->r[0];  /* 0070c34e MOV EDX,EAX */
    c->r[0] = c->r[3];  /* 0070c350 MOV EAX,EBX */
    c->r[6] = (c->r[0] + 0x1u);  /* 0070c352 LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x70c352u; recomp_jump(c, 0x70c355u); return;
}
__attribute__((noinline)) void fn_0070c355(X86 *RECOMP_CTX c) {
L_0070c355: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c355 MOV CL,byte ptr [EAX] */
    {   /* 0070c357 INC EAX */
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
    {   /* 0070c358 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c355u); }  /* 0070c35a JNE 0x70c355 */
    c->eip = 0x70c35au; recomp_jump(c, 0x70c35cu); return;
}
__attribute__((noinline)) void fn_0070c35c(X86 *RECOMP_CTX c) {
    {   /* 0070c35c SUB EAX,ESI */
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
    c->r[6] = (c->r[0] + c->r[2] + 0x4u);  /* 0070c35e LEA ESI,dword ptr [EAX + EDX*0x1 + 0x4] */
    {   /* 0070c362 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c363 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c368u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c363u; recomp_jump(c, 0x70c368u); return;
}
__attribute__((noinline)) void fn_0070c368(X86 *RECOMP_CTX c) {
    {   /* 0070c368 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c369 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c36a PUSH 0xa3c1f8 */
        uint32_t v_ = 0xa3c1f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0070c36f MOV EDI,EAX */
    {   /* 0070c371 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c372 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c373 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c378u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c373u; recomp_jump(c, 0x70c378u); return;
}
__attribute__((noinline)) void fn_0070c378(X86 *RECOMP_CTX c) {
    {   /* 0070c378 ADD ESP,0x18 */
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
    {   /* 0070c37b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[7];  /* 0070c37c MOV EAX,EDI */
    {   /* 0070c37e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c37f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c380 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c381 RET */
}
__attribute__((noinline)) void fn_0070c382(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0070c382 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[3];  /* 0070c386 MOV EAX,EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070c388 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x70c38bu; recomp_jump(c, 0x70c390u); return;  /* 0070c38b JMP 0x70c390 */
}
__attribute__((noinline)) void fn_0070c390(X86 *RECOMP_CTX c) {
L_0070c390: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070c390 MOV CL,byte ptr [EAX] */
    {   /* 0070c392 INC EAX */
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
    {   /* 0070c393 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070c390u); }  /* 0070c395 JNE 0x70c390 */
    c->eip = 0x70c395u; recomp_jump(c, 0x70c397u); return;
}
__attribute__((noinline)) void fn_0070c397(X86 *RECOMP_CTX c) {
    {   /* 0070c397 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x8u);  /* 0070c399 LEA ESI,dword ptr [EAX + 0x8] */
    {   /* 0070c39c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c39d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c3a2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c39du; recomp_jump(c, 0x70c3a2u); return;
}
__attribute__((noinline)) void fn_0070c3a2(X86 *RECOMP_CTX c) {
    {   /* 0070c3a2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c3a3 PUSH 0xa3c1ec */
        uint32_t v_ = 0xa3c1ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0070c3a8 MOV EDI,EAX */
    {   /* 0070c3aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c3ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c3ac CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c3b1u);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70c3acu; recomp_jump(c, 0x70c3b1u); return;
}
__attribute__((noinline)) void fn_0070c3b1(X86 *RECOMP_CTX c) {
    {   /* 0070c3b1 ADD ESP,0x14 */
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
    c->r[0] = c->r[7];  /* 0070c3b4 MOV EAX,EDI */
    {   /* 0070c3b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c3b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c3b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c3b9 RET */
}
__attribute__((noinline)) void fn_0070c3c0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0070c3c0 MOV EAX,ECX */
    {   /* 0070c3c2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(0xa3c200u));  /* 0070c3c4 MOV dword ptr [EAX],0xa3c200 */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0070c3ca MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0070c3cd MOV dword ptr [EAX + 0x8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c3d0 RET */
}
__attribute__((noinline)) void fn_0070c3e0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa3c200u));  /* 0070c3e0 MOV dword ptr [ECX],0xa3c200 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c3e6 RET */
}
__attribute__((noinline)) void fn_0070c3f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb48548u)) & 0xffu);  /* 0070c3f0 MOV AL,byte ptr [0xb48548] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c3f5 RET */
}
__attribute__((noinline)) void fn_0070c4f0(X86 *RECOMP_CTX c) {
    {   /* 0070c4f0 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0070c4f3 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0070c4f7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c4f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c4f9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x1u;  /* 0070c4fa MOV EBX,0x1 */
    {   /* 0070c4ff XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c501 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c503 CMP EAX,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0070c505 MOV dword ptr [ESP + 0xc],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70c509u; recomp_jump(c, 0x70c562u); return; }  /* 0070c509 JBE 0x70c562 */
    c->eip = 0x70c509u; recomp_jump(c, 0x70c50bu); return;
}
__attribute__((noinline)) void fn_0070c50b(X86 *RECOMP_CTX c) {
    {   /* 0070c50b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0070c50c MOV EBP,dword ptr [ESP + 0x1c] */
    c->eip = 0x70c510u; recomp_jump(c, 0x70c516u); return;  /* 0070c510 JMP 0x70c516 */
}
__attribute__((noinline)) void fn_0070c512(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0070c512 MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x70c512u; recomp_jump(c, 0x70c516u); return;
}
__attribute__((noinline)) void fn_0070c516(X86 *RECOMP_CTX c) {
    {   /* 0070c516 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0070c518 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0070c51c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c51d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 0070c51f LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0070c523 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c524 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 0070c525 MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0070c52d CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70c530u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70c52du; recomp_jump(c, 0x70c530u); return;
}
__attribute__((noinline)) void fn_0070c530(X86 *RECOMP_CTX c) {
    {   /* 0070c530 ADD ESP,0x14 */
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
    {   /* 0070c533 ADD EDI,EAX */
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
    {   /* 0070c535 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x70c538u; recomp_jump(c, 0x70c552u); return; }  /* 0070c538 JNE 0x70c552 */
    c->eip = 0x70c538u; recomp_jump(c, 0x70c53au); return;
}
__attribute__((noinline)) void fn_0070c53a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0070c53a MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0070c53e CMP AL,0xa */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70c540u; recomp_jump(c, 0x70c552u); return; }  /* 0070c540 JE 0x70c552 */
    c->eip = 0x70c540u; recomp_jump(c, 0x70c542u); return;
}
__attribute__((noinline)) void fn_0070c542(X86 *RECOMP_CTX c) {
    {   /* 0070c542 CMP AL,0xd */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70c544u; recomp_jump(c, 0x70c54cu); return; }  /* 0070c544 JE 0x70c54c */
    c->eip = 0x70c544u; recomp_jump(c, 0x70c546u); return;
}
__attribute__((noinline)) void fn_0070c546(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + c->r[5] + 0xffffffffu), (uint8_t)((uint8_t)c->r[0]));  /* 0070c546 MOV byte ptr [EBX + EBP*0x1 + -0x1],AL */
    {   /* 0070c54a INC ESI */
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
    {   /* 0070c54b INC EBX */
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
    c->eip = 0x70c54bu; recomp_jump(c, 0x70c54cu); return;
}
__attribute__((noinline)) void fn_0070c54c(X86 *RECOMP_CTX c) {
    {   /* 0070c54c CMP EBX,dword ptr [ESP + 0x20] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70c550u; recomp_jump(c, 0x70c512u); return; }  /* 0070c550 JB 0x70c512 */
    c->eip = 0x70c550u; recomp_jump(c, 0x70c552u); return;
}
__attribute__((noinline)) void fn_0070c552(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + c->r[5]), (uint8_t)(0x0u));  /* 0070c552 MOV byte ptr [ESI + EBP*0x1],0x0 */
    {   /* 0070c556 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[7];  /* 0070c557 MOV EAX,EDI */
    {   /* 0070c559 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c55a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c55b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070c55c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070c55f RET 0x8 */
}
__attribute__((noinline)) void fn_0070c562(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070c562 MOV EAX,dword ptr [ESP + 0x18] */
    wr8((c->r[6] + c->r[0]), (uint8_t)(0x0u));  /* 0070c566 MOV byte ptr [ESI + EAX*0x1],0x0 */
    c->r[0] = c->r[7];  /* 0070c56a MOV EAX,EDI */
    {   /* 0070c56c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c56d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c56e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070c56f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070c572 RET 0x8 */
}
__attribute__((noinline)) void fn_0070c580(X86 *RECOMP_CTX c) {
    {   /* 0070c580 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c581 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0070c582 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0070c586 MOV AL,byte ptr [ESI] */
    {   /* 0070c588 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c58a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c58c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070c58d MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x70c58fu; recomp_jump(c, 0x70c5b7u); return; }  /* 0070c58f JE 0x70c5b7 */
    c->eip = 0x70c58fu; recomp_jump(c, 0x70c591u); return;
}
__attribute__((noinline)) void fn_0070c591(X86 *RECOMP_CTX c) {
    {   /* 0070c591 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0070c593 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0070c597 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c598 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c59a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c59b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x1u));  /* 0070c59c MOV dword ptr [ESP + 0x24],0x1 */
    {   /* 0070c5a4 CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70c5a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70c5a4u; recomp_jump(c, 0x70c5a7u); return;
}
__attribute__((noinline)) void fn_0070c5a7(X86 *RECOMP_CTX c) {
    {   /* 0070c5a7 ADD ESP,0x14 */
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
    {   /* 0070c5aa INC ESI */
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
    {   /* 0070c5ab CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x70c5aeu; recomp_jump(c, 0x70c5b7u); return; }  /* 0070c5ae JNE 0x70c5b7 */
    c->eip = 0x70c5aeu; recomp_jump(c, 0x70c5b0u); return;
}
__attribute__((noinline)) void fn_0070c5b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0070c5b0 MOV AL,byte ptr [ESI] */
    {   /* 0070c5b2 INC EBX */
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
    {   /* 0070c5b3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70c5b5u; recomp_jump(c, 0x70c591u); return; }  /* 0070c5b5 JNE 0x70c591 */
    c->eip = 0x70c5b5u; recomp_jump(c, 0x70c5b7u); return;
}
__attribute__((noinline)) void fn_0070c5b7(X86 *RECOMP_CTX c) {
    {   /* 0070c5b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c5b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0070c5b9 MOV EAX,EBX */
    {   /* 0070c5bb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070c5bc RET 0x4 */
}
__attribute__((noinline)) void fn_0070c5c0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0070c5c0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0xa3c20cu));  /* 0070c5c2 MOV dword ptr [EAX],0xa3c20c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c5c8 RET */
}
__attribute__((noinline)) void fn_0070c5d0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa3c20cu));  /* 0070c5d0 MOV dword ptr [ECX],0xa3c20c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c5d6 RET */
}
__attribute__((noinline)) void fn_0070c600(X86 *RECOMP_CTX c) {
    {   /* 0070c600 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c601 PUSH 0x2c */
        uint32_t v_ = 0x2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c603 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c608u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c603u; recomp_jump(c, 0x70c608u); return;
}
__attribute__((noinline)) void fn_0070c608(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070c608 MOV ESI,EAX */
    {   /* 0070c60a ADD ESP,0x4 */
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
    {   /* 0070c60d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70c60fu; recomp_jump(c, 0x70c66au); return; }  /* 0070c60f JE 0x70c66a */
    c->eip = 0x70c60fu; recomp_jump(c, 0x70c611u); return;
}
__attribute__((noinline)) void fn_0070c611(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0070c611 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0070c615 OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c618 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c61a CMP EAX,ECX */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0070c61c SETE DL */
    wr32(c->r[6], (uint32_t)(0xa3c214u));  /* 0070c61f MOV dword ptr [ESI],0xa3c214 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0070c625 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0070c628 MOV dword ptr [ESI + 0xc],ECX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x1u));  /* 0070c62b MOV dword ptr [ESI + 0x1c],0x1 */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 0070c632 MOV dword ptr [ESI + 0x20],ECX */
    c->r[1] = c->r[6];  /* 0070c635 MOV ECX,ESI */
    {   /* 0070c637 DEC EDX */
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
    {   /* 0070c638 AND EDX,EAX */
        uint32_t r_ = (c->r[2] & c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070c63a MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 0070c63e MOV dword ptr [ESI + 0x24],0x0 */
    wr32((c->r[6] + 0x28u), (uint32_t)(0x0u));  /* 0070c645 MOV dword ptr [ESI + 0x28],0x0 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0070c64c MOV dword ptr [ESI + 0x4],0x0 */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[2]));  /* 0070c653 MOV dword ptr [ESI + 0x10],EDX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0070c656 MOV dword ptr [ESI + 0x14],EAX */
    {   /* 0070c659 CALL 0x6f85b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c65eu);
        recomp_call(c, 0x6f85b0u);
    }
    c->eip = 0x70c659u; recomp_jump(c, 0x70c65eu); return;
}
__attribute__((noinline)) void fn_0070c65e(X86 *RECOMP_CTX c) {
    {   /* 0070c65e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70c660u; recomp_jump(c, 0x70c66eu); return; }  /* 0070c660 JNE 0x70c66e */
    c->eip = 0x70c660u; recomp_jump(c, 0x70c662u); return;
}
__attribute__((noinline)) void fn_0070c662(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070c662 MOV EDX,dword ptr [ESI] */
    {   /* 0070c664 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070c666 MOV ECX,ESI */
    {   /* 0070c668 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70c66au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70c668u; recomp_jump(c, 0x70c66au); return;
}
__attribute__((noinline)) void fn_0070c66a(X86 *RECOMP_CTX c) {
    {   /* 0070c66a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c66c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c66d RET */
}
__attribute__((noinline)) void fn_0070c66e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070c66e MOV EAX,ESI */
    {   /* 0070c670 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c671 RET */
}
__attribute__((noinline)) void fn_0070c680(X86 *RECOMP_CTX c) {
    c->eip = 0x70c680u; recomp_jump(c, 0x6f85f0u); return;  /* 0070c680 JMP 0x6f85f0 */
}
__attribute__((noinline)) void fn_0070c690(X86 *RECOMP_CTX c) {
    c->eip = 0x70c690u; recomp_jump(c, 0x6f86a0u); return;  /* 0070c690 JMP 0x6f86a0 */
}
__attribute__((noinline)) void fn_0070c6a0(X86 *RECOMP_CTX c) {
    c->eip = 0x70c6a0u; recomp_jump(c, 0x6f86d0u); return;  /* 0070c6a0 JMP 0x6f86d0 */
}
__attribute__((noinline)) void fn_0070c720(X86 *RECOMP_CTX c) {
    {   /* 0070c720 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070c721 MOV ESI,ECX */
    {   /* 0070c723 CALL 0x7a2070 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c728u);
        recomp_call(c, 0x7a2070u);
    }
    c->eip = 0x70c723u; recomp_jump(c, 0x70c728u); return;
}
__attribute__((noinline)) void fn_0070c728(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3c218u));  /* 0070c728 MOV dword ptr [ESI],0xa3c218 */
    c->r[1] = rd32(0xb482d0u);  /* 0070c72e MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0070c734 LEA EAX,dword ptr [ESI + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0070c737 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 0070c739 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0070c73f MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 0070c742 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0070c748 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0070c74b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 0070c74d MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0070c750 MOV dword ptr [ESI + 0x24],EAX */
    c->r[0] = c->r[6];  /* 0070c753 MOV EAX,ESI */
    {   /* 0070c755 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c756 RET */
}
__attribute__((noinline)) void fn_0070c760(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4854cu;  /* 0070c760 MOV EAX,0xb4854c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c765 RET */
}
__attribute__((noinline)) void fn_0070c770(X86 *RECOMP_CTX c) {
    {   /* 0070c770 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070c771 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0070c773 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0070c776 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa3c218u));  /* 0070c777 MOV dword ptr [ESI],0xa3c218 */
    {   /* 0070c77d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c782u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70c77du; recomp_jump(c, 0x70c782u); return;
}
__attribute__((noinline)) void fn_0070c782(X86 *RECOMP_CTX c) {
    {   /* 0070c782 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0070c785 MOV ECX,ESI */
    {   /* 0070c787 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70c788u; recomp_jump(c, 0x7a20a0u); return;  /* 0070c788 JMP 0x7a20a0 */
}
__attribute__((noinline)) void fn_0070c790(X86 *RECOMP_CTX c) {
    {   /* 0070c790 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    {   /* 0070c793 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c794 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 0070c795 MOV EDI,dword ptr [ESP + 0x30] */
    fpush(c, (double)rdf32((c->r[7] + 0x17cu)));  /* 0070c799 FLD float ptr [EDI + 0x17c] */
    c->r[6] = c->r[1];  /* 0070c79f MOV ESI,ECX */
    fpush_st(c, 0);  /* 0070c7a1 FLD ST0 */
    {   /* 0070c7a3 ADD EDI,0x14c */
        uint32_t a_ = c->r[7], b_ = 0x14cu;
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
    {   /* 0070c7a9 FMUL float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0070c7ac LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0070c7b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0070c7b1 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0070c7b5 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0070c7b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070c7ba MOV ECX,EDI */
    fpush_st(c, 0);  /* 0070c7bc FLD ST0 */
    {   /* 0070c7be FMUL float ptr [ESI + 0xc] */
        double v_ = (double)rdf32((c->r[6] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0070c7c1 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0070c7c5 FMUL float ptr [ESI + 0x10] */
        double v_ = (double)rdf32((c->r[6] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0070c7c8 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0070c7cc CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c7d1u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x70c7ccu; recomp_jump(c, 0x70c7d1u); return;
}
__attribute__((noinline)) void fn_0070c7d1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x24u)));  /* 0070c7d1 FLD float ptr [EDI + 0x24] */
    c->r[2] = (c->r[6] + 0x14u);  /* 0070c7d4 LEA EDX,dword ptr [ESI + 0x14] */
    {   /* 0070c7d7 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0070c7d9 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[7] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0070c7e3 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070c7e7 MOV ECX,dword ptr [ESP + 0xc] */
    { const uint32_t left_ = rd32((c->r[7] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070c7f1 MOV EAX,dword ptr [ESP + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0070c7f5 MOV dword ptr [EDX],EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0070c7f7 MOV dword ptr [EDX + 0x4],ECX */
    {   /* 0070c7fa FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0070c7fe MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0070c802 MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0070c805 MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0070c808 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c80a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70c80cu; recomp_jump(c, 0x70c838u); return; }  /* 0070c80c JBE 0x70c838 */
    c->eip = 0x70c80cu; recomp_jump(c, 0x70c80eu); return;
}
__attribute__((noinline)) void fn_0070c80e(X86 *RECOMP_CTX c) {
    {   /* 0070c80e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70c80eu; recomp_jump(c, 0x70c810u); return;
}
__attribute__((noinline)) void fn_0070c810(X86 *RECOMP_CTX c) {
L_0070c810: ;
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0070c810 MOV ECX,dword ptr [ESI + 0x24] */
    { const uint32_t left_ = rd32((c->r[7] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + c->r[0]));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0070c819 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0070c81b FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0070c81e MOV ECX,dword ptr [ESI + 0x24] */
    fpush(c, (double)rdf32((c->r[1] + c->r[0] + 0x4u)));  /* 0070c821 FLD float ptr [ECX + EAX*0x1 + 0x4] */
    {   /* 0070c825 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0070c827 FMUL float ptr [EDI + 0x30] */
        double v_ = (double)rdf32((c->r[7] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0070c82a INC EDX */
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
    {   /* 0070c82b ADD EAX,0x10 */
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
    {   /* 0070c82e FSTP float ptr [ECX + 0xc] */
        wrf32((c->r[1] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0070c831 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0070c834 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0070c810u); }  /* 0070c836 JB 0x70c810 */
    c->eip = 0x70c836u; recomp_jump(c, 0x70c838u); return;
}
__attribute__((noinline)) void fn_0070c838(X86 *RECOMP_CTX c) {
    {   /* 0070c838 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070c839 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c83a ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070c83d RET 0x4 */
}
__attribute__((noinline)) void fn_0070c840(X86 *RECOMP_CTX c) {
    {   /* 0070c840 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0070c841 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x20u));  /* 0070c843 MOV EAX,dword ptr [EBX + 0x20] */
    {   /* 0070c846 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0070c847 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0070c84b CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x70c84du; recomp_jump(c, 0x70c8beu); return; }  /* 0070c84d JE 0x70c8be */
    c->eip = 0x70c84du; recomp_jump(c, 0x70c84fu); return;
}
__attribute__((noinline)) void fn_0070c84f(X86 *RECOMP_CTX c) {
    {   /* 0070c84f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c850 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c852 CMP EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70c854u; recomp_jump(c, 0x70c86eu); return; }  /* 0070c854 JNE 0x70c86e */
    c->eip = 0x70c854u; recomp_jump(c, 0x70c856u); return;
}
__attribute__((noinline)) void fn_0070c856(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0070c856 MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 0070c859 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c85a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c85fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70c85au; recomp_jump(c, 0x70c85fu); return;
}
__attribute__((noinline)) void fn_0070c85f(X86 *RECOMP_CTX c) {
    {   /* 0070c85f ADD ESP,0x4 */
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
    wr32((c->r[3] + 0x24u), (uint32_t)(c->r[6]));  /* 0070c862 MOV dword ptr [EBX + 0x24],ESI */
    wr32((c->r[3] + 0x20u), (uint32_t)(c->r[6]));  /* 0070c865 MOV dword ptr [EBX + 0x20],ESI */
    {   /* 0070c868 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c869 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070c86a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070c86b RET 0x4 */
}
__attribute__((noinline)) void fn_0070c86e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0070c86e MOV ECX,EBP */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0070c870 SHL ECX,0x4 */
    {   /* 0070c873 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c874 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c875 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c87au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70c875u; recomp_jump(c, 0x70c87au); return;
}
__attribute__((noinline)) void fn_0070c87a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x24u));  /* 0070c87a MOV ESI,dword ptr [EBX + 0x24] */
    {   /* 0070c87d ADD ESP,0x4 */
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
    {   /* 0070c880 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0070c882 MOV EDI,EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0070c884 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x70c888u; recomp_jump(c, 0x70c8aau); return; }  /* 0070c888 JE 0x70c8aa */
    c->eip = 0x70c888u; recomp_jump(c, 0x70c88au); return;
}
__attribute__((noinline)) void fn_0070c88a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x20u));  /* 0070c88a MOV EAX,dword ptr [EBX + 0x20] */
    {   /* 0070c88d CMP EAX,EBP */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x70c88fu; recomp_jump(c, 0x70c893u); return; }  /* 0070c88f JL 0x70c893 */
    c->eip = 0x70c88fu; recomp_jump(c, 0x70c891u); return;
}
__attribute__((noinline)) void fn_0070c891(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0070c891 MOV EAX,EBP */
    c->eip = 0x70c891u; recomp_jump(c, 0x70c893u); return;
}
__attribute__((noinline)) void fn_0070c893(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0070c893 MOV ECX,EAX */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0070c895 SHL ECX,0x4 */
    c->r[2] = c->r[1];  /* 0070c898 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0070c89a SHR ECX,0x2 */
    rep_movsd(c);  /* 0070c89d MOVSD.REP */
    c->r[1] = c->r[2];  /* 0070c89f MOV ECX,EDX */
    {   /* 0070c8a1 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0070c8a4 MOVSB.REP */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0070c8a6 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x70c8a6u; recomp_jump(c, 0x70c8aau); return;
}
__attribute__((noinline)) void fn_0070c8aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0070c8aa MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 0070c8ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c8ae CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70c8b3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70c8aeu; recomp_jump(c, 0x70c8b3u); return;
}
__attribute__((noinline)) void fn_0070c8b3(X86 *RECOMP_CTX c) {
    {   /* 0070c8b3 ADD ESP,0x4 */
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
    wr32((c->r[3] + 0x24u), (uint32_t)(c->r[7]));  /* 0070c8b6 MOV dword ptr [EBX + 0x24],EDI */
    {   /* 0070c8b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[3] + 0x20u), (uint32_t)(c->r[5]));  /* 0070c8ba MOV dword ptr [EBX + 0x20],EBP */
    {   /* 0070c8bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70c8bdu; recomp_jump(c, 0x70c8beu); return;
}
__attribute__((noinline)) void fn_0070c8be(X86 *RECOMP_CTX c) {
    {   /* 0070c8be POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070c8bf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070c8c0 RET 0x4 */
}
__attribute__((noinline)) void fn_0070c8d0(X86 *RECOMP_CTX c) {
    {   /* 0070c8d0 SUB ESP,0x18 */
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070c8d3 MOV EAX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0070c8d7 FLD float ptr [ECX + 0x14] */
    {   /* 0070c8da FSUB float ptr [EAX + 0x170] */
        double v_ = (double)rdf32((c->r[0] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32((c->r[0] + 0x14cu));  /* 0070c8e0 MOV EDX,dword ptr [EAX + 0x14c] */
    fpush(c, (double)rdf32((c->r[1] + 0x18u)));  /* 0070c8e6 FLD float ptr [ECX + 0x18] */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 0070c8e9 MOV dword ptr [ESP],EDX */
    {   /* 0070c8ec FSUB float ptr [EAX + 0x174] */
        double v_ = (double)rdf32((c->r[0] + 0x174u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32((c->r[0] + 0x158u));  /* 0070c8f2 MOV EDX,dword ptr [EAX + 0x158] */
    fpush(c, (double)rdf32((c->r[1] + 0x1cu)));  /* 0070c8f8 FLD float ptr [ECX + 0x1c] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0070c8fb MOV dword ptr [ESP + 0x4],EDX */
    {   /* 0070c8ff FSUB float ptr [EAX + 0x178] */
        double v_ = (double)rdf32((c->r[0] + 0x178u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32((c->r[0] + 0x164u));  /* 0070c905 MOV EDX,dword ptr [EAX + 0x164] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0070c90b MOV dword ptr [ESP + 0x8],EDX */
    c->r[2] = rd32(c->r[4]);  /* 0070c90f MOV EDX,dword ptr [ESP] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 0070c912 MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0070c916 MOV EDX,dword ptr [ESP + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0070c91a MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0070c91e MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0070c922 MOV dword ptr [ESP + 0x14],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0070c926 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0070c92a FMUL ST1 */
    {   /* 0070c92c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0070c92d FLD float ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[1] + 0x20u));  /* 0070c931 MOV ESI,dword ptr [ECX + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0070c934 FMUL ST3 */
    {   /* 0070c936 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c938 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c93a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0070c93c FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0070c940 FMUL ST4 */
    {   /* 0070c942 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0070c944 FMUL float ptr [EAX + 0x274] */
        double v_ = (double)rdf32((c->r[0] + 0x274u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0070c94a FABS */
    {   /* 0070c94c FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0070c94e FSTP ST0 */
    fdrop(c);  /* 0070c950 FSTP ST0 */
    {   /* 0070c952 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70c956u; recomp_jump(c, 0x70c983u); return; }  /* 0070c956 JBE 0x70c983 */
    c->eip = 0x70c956u; recomp_jump(c, 0x70c958u); return;
}
__attribute__((noinline)) void fn_0070c958(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 0070c958 MOV ECX,dword ptr [ECX + 0x24] */
    {   /* 0070c95b ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    c->r[7] = c->r[7];  /* 0070c95e MOV EDI,EDI */
    c->eip = 0x70c95eu; recomp_jump(c, 0x70c960u); return;
}
__attribute__((noinline)) void fn_0070c960(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0070c960 FLD float ptr [ESP + 0x20] */
    {   /* 0070c964 FCOMP float ptr [ECX + -0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0xfffffffcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070c967 FNSTSW AX */
    {   /* 0070c969 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70c96cu; recomp_jump(c, 0x70c97bu); return; }  /* 0070c96c JNE 0x70c97b */
    c->eip = 0x70c96cu; recomp_jump(c, 0x70c96eu); return;
}
__attribute__((noinline)) void fn_0070c96e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0070c96e FLD float ptr [ESP + 0x20] */
    {   /* 0070c972 FCOMP float ptr [ECX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[1]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070c974 FNSTSW AX */
    {   /* 0070c976 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x70c979u; recomp_jump(c, 0x70c98du); return; }  /* 0070c979 JNP 0x70c98d */
    c->eip = 0x70c979u; recomp_jump(c, 0x70c97bu); return;
}
__attribute__((noinline)) void fn_0070c97b(X86 *RECOMP_CTX c) {
    {   /* 0070c97b INC EDX */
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
    {   /* 0070c97c ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 0070c97f CMP EDX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x70c981u; recomp_jump(c, 0x70c960u); return; }  /* 0070c981 JB 0x70c960 */
    c->eip = 0x70c981u; recomp_jump(c, 0x70c983u); return;
}
__attribute__((noinline)) void fn_0070c983(X86 *RECOMP_CTX c) {
    {   /* 0070c983 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c986 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c987 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070c98a RET 0x8 */
}
__attribute__((noinline)) void fn_0070c98d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0070c98d MOV EAX,EDX */
    {   /* 0070c98f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070c990 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070c993 RET 0x8 */
}
__attribute__((noinline)) void fn_0070c9a0(X86 *RECOMP_CTX c) {
    {   /* 0070c9a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070c9a1 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0070c9a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x70c9a7u; recomp_jump(c, 0x70c9abu); return; }  /* 0070c9a7 JG 0x70c9ab */
    c->eip = 0x70c9a7u; recomp_jump(c, 0x70c9a9u); return;
}
__attribute__((noinline)) void fn_0070c9a9(X86 *RECOMP_CTX c) {
    {   /* 0070c9a9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70c9a9u; recomp_jump(c, 0x70c9abu); return;
}
__attribute__((noinline)) void fn_0070c9ab(X86 *RECOMP_CTX c) {
    {   /* 0070c9ab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070c9ac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[1] + 0x20u));  /* 0070c9ad MOV EBP,dword ptr [ECX + 0x20] */
    c->r[2] = (c->r[5] + 0xffffffffu);  /* 0070c9b0 LEA EDX,dword ptr [EBP + -0x1] */
    {   /* 0070c9b3 CMP EAX,EDX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x70c9b5u; recomp_jump(c, 0x70c9b9u); return; }  /* 0070c9b5 JL 0x70c9b9 */
    c->eip = 0x70c9b5u; recomp_jump(c, 0x70c9b7u); return;
}
__attribute__((noinline)) void fn_0070c9b7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0070c9b7 MOV EAX,EDX */
    c->eip = 0x70c9b7u; recomp_jump(c, 0x70c9b9u); return;
}
__attribute__((noinline)) void fn_0070c9b9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 0070c9b9 FLD float ptr [0xa3a9dc] */
    {   /* 0070c9bf OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c9c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fset(c, 0, -(ST(c, 0)));  /* 0070c9c4 FCHS */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x70c9c6u; recomp_jump(c, 0x70cb03u); return; }  /* 0070c9c6 JL 0x70cb03 */
    c->eip = 0x70c9c6u; recomp_jump(c, 0x70c9ccu); return;
}
__attribute__((noinline)) void fn_0070c9cc(X86 *RECOMP_CTX c) {
    {   /* 0070c9cc INC EAX */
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
    {   /* 0070c9cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0070c9ce MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0070c9d2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x70c9d2u; recomp_jump(c, 0x70c9d3u); return;
}
__attribute__((noinline)) void fn_0070c9d3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 0070c9d3 FLD float ptr [0xa3a9dc] */
    {   /* 0070c9d9 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c9db CMP EBP,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x70c9deu; recomp_jump(c, 0x70cab4u); return; }  /* 0070c9de JL 0x70cab4 */
    c->eip = 0x70c9deu; recomp_jump(c, 0x70c9e4u); return;
}
__attribute__((noinline)) void fn_0070c9e4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 0070c9e4 MOV EDI,dword ptr [ECX + 0x24] */
    {   /* 0070c9e7 ADD EBP,-0x3 */
        uint32_t a_ = c->r[5], b_ = 0xfffffffdu;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0070c9ea MOV dword ptr [ESP + 0x10],EBP */
    c->r[6] = (c->r[7] + 0x20u);  /* 0070c9ee LEA ESI,dword ptr [EDI + 0x20] */
    c->r[5] = 0x20u;  /* 0070c9f1 MOV EBP,0x20 */
    {   /* 0070c9f6 NEG EDI */
        uint32_t b_ = c->r[7], a_ = 0u;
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
    c->eip = 0x70c9f6u; recomp_jump(c, 0x70c9f8u); return;
}
__attribute__((noinline)) void fn_0070c9f8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xffffffe0u)));  /* 0070c9f8 FLD float ptr [ESI + -0x20] */
    {   /* 0070c9fb FCOMP ST2 */
        fcom(c, ST(c, 0), ST(c, 2));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070c9fd FNSTSW AX */
    {   /* 0070c9ff TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca02u; recomp_jump(c, 0x70ca22u); return; }  /* 0070ca02 JNE 0x70ca22 */
    c->eip = 0x70ca02u; recomp_jump(c, 0x70ca04u); return;
}
__attribute__((noinline)) void fn_0070ca04(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xffffffe0u)));  /* 0070ca04 FCOM float ptr [ESI + -0x20] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca07 FNSTSW AX */
    {   /* 0070ca09 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca0cu; recomp_jump(c, 0x70ca22u); return; }  /* 0070ca0c JNE 0x70ca22 */
    c->eip = 0x70ca0cu; recomp_jump(c, 0x70ca0eu); return;
}
__attribute__((noinline)) void fn_0070ca0e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[1] + 0x24u));  /* 0070ca0e MOV EBX,dword ptr [ECX + 0x24] */
    fdrop(c);  /* 0070ca11 FSTP ST0 */
    c->r[0] = (c->r[7] + c->r[6] + 0xffffffe0u);  /* 0070ca13 LEA EAX,dword ptr [EDI + ESI*0x1 + -0x20] */
    fdrop(c);  /* 0070ca17 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[0] + c->r[3])));  /* 0070ca19 FLD float ptr [EAX + EBX*0x1] */
    {   /* 0070ca1c ADD EAX,EBX */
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
    fpush(c, (double)rdf32(c->r[0]));  /* 0070ca1e FLD float ptr [EAX] */
    c->r[3] = c->r[2];  /* 0070ca20 MOV EBX,EDX */
    c->eip = 0x70ca20u; recomp_jump(c, 0x70ca22u); return;
}
__attribute__((noinline)) void fn_0070ca22(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xfffffff0u)));  /* 0070ca22 FLD float ptr [ESI + -0x10] */
    {   /* 0070ca25 FCOMP ST2 */
        fcom(c, ST(c, 0), ST(c, 2));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca27 FNSTSW AX */
    {   /* 0070ca29 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca2cu; recomp_jump(c, 0x70ca50u); return; }  /* 0070ca2c JNE 0x70ca50 */
    c->eip = 0x70ca2cu; recomp_jump(c, 0x70ca2eu); return;
}
__attribute__((noinline)) void fn_0070ca2e(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xfffffff0u)));  /* 0070ca2e FCOM float ptr [ESI + -0x10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca31 FNSTSW AX */
    {   /* 0070ca33 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca36u; recomp_jump(c, 0x70ca50u); return; }  /* 0070ca36 JNE 0x70ca50 */
    c->eip = 0x70ca36u; recomp_jump(c, 0x70ca38u); return;
}
__attribute__((noinline)) void fn_0070ca38(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[1] + 0x24u));  /* 0070ca38 MOV EBX,dword ptr [ECX + 0x24] */
    fdrop(c);  /* 0070ca3b FSTP ST0 */
    c->r[0] = (c->r[7] + c->r[6] + 0xffffffe0u);  /* 0070ca3d LEA EAX,dword ptr [EDI + ESI*0x1 + -0x20] */
    fdrop(c);  /* 0070ca41 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[0] + c->r[3] + 0x10u)));  /* 0070ca43 FLD float ptr [EAX + EBX*0x1 + 0x10] */
    c->r[0] = (c->r[0] + c->r[3] + 0x10u);  /* 0070ca47 LEA EAX,dword ptr [EAX + EBX*0x1 + 0x10] */
    fpush(c, (double)rdf32(c->r[0]));  /* 0070ca4b FLD float ptr [EAX] */
    c->r[3] = (c->r[2] + 0x1u);  /* 0070ca4d LEA EBX,dword ptr [EDX + 0x1] */
    c->eip = 0x70ca4du; recomp_jump(c, 0x70ca50u); return;
}
__attribute__((noinline)) void fn_0070ca50(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[6]));  /* 0070ca50 FLD float ptr [ESI] */
    {   /* 0070ca52 FCOMP ST2 */
        fcom(c, ST(c, 0), ST(c, 2));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca54 FNSTSW AX */
    {   /* 0070ca56 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca59u; recomp_jump(c, 0x70ca74u); return; }  /* 0070ca59 JNE 0x70ca74 */
    c->eip = 0x70ca59u; recomp_jump(c, 0x70ca5bu); return;
}
__attribute__((noinline)) void fn_0070ca5b(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(c->r[6]));  /* 0070ca5b FCOM float ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca5d FNSTSW AX */
    {   /* 0070ca5f TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca62u; recomp_jump(c, 0x70ca74u); return; }  /* 0070ca62 JNE 0x70ca74 */
    c->eip = 0x70ca62u; recomp_jump(c, 0x70ca64u); return;
}
__attribute__((noinline)) void fn_0070ca64(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 0070ca64 MOV EAX,dword ptr [ECX + 0x24] */
    fdrop(c);  /* 0070ca67 FSTP ST0 */
    {   /* 0070ca69 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    fdrop(c);  /* 0070ca6b FSTP ST0 */
    fpush(c, (double)rdf32(c->r[0]));  /* 0070ca6d FLD float ptr [EAX] */
    c->r[3] = (c->r[2] + 0x2u);  /* 0070ca6f LEA EBX,dword ptr [EDX + 0x2] */
    fpush(c, (double)rdf32(c->r[0]));  /* 0070ca72 FLD float ptr [EAX] */
    c->eip = 0x70ca72u; recomp_jump(c, 0x70ca74u); return;
}
__attribute__((noinline)) void fn_0070ca74(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x10u)));  /* 0070ca74 FLD float ptr [ESI + 0x10] */
    {   /* 0070ca77 FCOMP ST2 */
        fcom(c, ST(c, 0), ST(c, 2));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca79 FNSTSW AX */
    {   /* 0070ca7b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca7eu; recomp_jump(c, 0x70ca9fu); return; }  /* 0070ca7e JNE 0x70ca9f */
    c->eip = 0x70ca7eu; recomp_jump(c, 0x70ca80u); return;
}
__attribute__((noinline)) void fn_0070ca80(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x10u)));  /* 0070ca80 FCOM float ptr [ESI + 0x10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070ca83 FNSTSW AX */
    {   /* 0070ca85 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ca88u; recomp_jump(c, 0x70ca9fu); return; }  /* 0070ca88 JNE 0x70ca9f */
    c->eip = 0x70ca88u; recomp_jump(c, 0x70ca8au); return;
}
__attribute__((noinline)) void fn_0070ca8a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[1] + 0x24u));  /* 0070ca8a MOV EBX,dword ptr [ECX + 0x24] */
    fdrop(c);  /* 0070ca8d FSTP ST0 */
    c->r[0] = (c->r[7] + c->r[6] + 0x10u);  /* 0070ca8f LEA EAX,dword ptr [EDI + ESI*0x1 + 0x10] */
    fdrop(c);  /* 0070ca93 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[0] + c->r[3])));  /* 0070ca95 FLD float ptr [EAX + EBX*0x1] */
    {   /* 0070ca98 ADD EAX,EBX */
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
    fpush(c, (double)rdf32(c->r[0]));  /* 0070ca9a FLD float ptr [EAX] */
    c->r[3] = (c->r[2] + 0x3u);  /* 0070ca9c LEA EBX,dword ptr [EDX + 0x3] */
    c->eip = 0x70ca9cu; recomp_jump(c, 0x70ca9fu); return;
}
__attribute__((noinline)) void fn_0070ca9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0070ca9f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0070caa3 ADD EDX,0x4 */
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
    {   /* 0070caa6 ADD EBP,0x40 */
        uint32_t a_ = c->r[5], b_ = 0x40u;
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
    {   /* 0070caa9 ADD ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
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
    {   /* 0070caac CMP EDX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x70caaeu; recomp_jump(c, 0x70c9f8u); return; }  /* 0070caae JL 0x70c9f8 */
    c->eip = 0x70caaeu; recomp_jump(c, 0x70cab4u); return;
}
__attribute__((noinline)) void fn_0070cab4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[1] + 0x20u));  /* 0070cab4 MOV EBP,dword ptr [ECX + 0x20] */
    {   /* 0070cab7 CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x70cab9u; recomp_jump(c, 0x70caf0u); return; }  /* 0070cab9 JGE 0x70caf0 */
    c->eip = 0x70cab9u; recomp_jump(c, 0x70cabbu); return;
}
__attribute__((noinline)) void fn_0070cabb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 0070cabb MOV EDI,dword ptr [ECX + 0x24] */
    c->r[6] = c->r[2];  /* 0070cabe MOV ESI,EDX */
    c->r[6] = shl32_f(c, c->r[6], 0x4u);  /* 0070cac0 SHL ESI,0x4 */
    c->eip = 0x70cac0u; recomp_jump(c, 0x70cac3u); return;
}
__attribute__((noinline)) void fn_0070cac3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[7])));  /* 0070cac3 FLD float ptr [ESI + EDI*0x1] */
    {   /* 0070cac6 FCOMP ST2 */
        fcom(c, ST(c, 0), ST(c, 2));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070cac8 FNSTSW AX */
    {   /* 0070caca TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70cacdu; recomp_jump(c, 0x70cae8u); return; }  /* 0070cacd JNE 0x70cae8 */
    c->eip = 0x70cacdu; recomp_jump(c, 0x70cacfu); return;
}
__attribute__((noinline)) void fn_0070cacf(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + c->r[7])));  /* 0070cacf FCOM float ptr [ESI + EDI*0x1] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070cad2 FNSTSW AX */
    {   /* 0070cad4 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70cad7u; recomp_jump(c, 0x70cae8u); return; }  /* 0070cad7 JNE 0x70cae8 */
    c->eip = 0x70cad7u; recomp_jump(c, 0x70cad9u); return;
}
__attribute__((noinline)) void fn_0070cad9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 0070cad9 MOV EAX,dword ptr [ECX + 0x24] */
    fdrop(c);  /* 0070cadc FSTP ST0 */
    {   /* 0070cade ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    fdrop(c);  /* 0070cae0 FSTP ST0 */
    fpush(c, (double)rdf32(c->r[0]));  /* 0070cae2 FLD float ptr [EAX] */
    c->r[3] = c->r[2];  /* 0070cae4 MOV EBX,EDX */
    fpush(c, (double)rdf32(c->r[0]));  /* 0070cae6 FLD float ptr [EAX] */
    c->eip = 0x70cae6u; recomp_jump(c, 0x70cae8u); return;
}
__attribute__((noinline)) void fn_0070cae8(X86 *RECOMP_CTX c) {
    {   /* 0070cae8 INC EDX */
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
    {   /* 0070cae9 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 0070caec CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x70caeeu; recomp_jump(c, 0x70cac3u); return; }  /* 0070caee JL 0x70cac3 */
    c->eip = 0x70caeeu; recomp_jump(c, 0x70caf0u); return;
}
__attribute__((noinline)) void fn_0070caf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070caf0 MOV EAX,dword ptr [ESP + 0x18] */
    fdrop(c);  /* 0070caf4 FSTP ST0 */
    {   /* 0070caf6 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0070caf7 MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x70cafbu; recomp_jump(c, 0x70c9d3u); return; }  /* 0070cafb JNE 0x70c9d3 */
    c->eip = 0x70cafbu; recomp_jump(c, 0x70cb01u); return;
}
__attribute__((noinline)) void fn_0070cb01(X86 *RECOMP_CTX c) {
    {   /* 0070cb01 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070cb02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70cb02u; recomp_jump(c, 0x70cb03u); return;
}
__attribute__((noinline)) void fn_0070cb03(X86 *RECOMP_CTX c) {
    {   /* 0070cb03 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    fdrop(c);  /* 0070cb04 FSTP ST0 */
    c->r[0] = c->r[3];  /* 0070cb06 MOV EAX,EBX */
    {   /* 0070cb08 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070cb09 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cb0a RET 0x4 */
}
__attribute__((noinline)) void fn_0070cb10(X86 *RECOMP_CTX c) {
    {   /* 0070cb10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070cb11 MOV ESI,ECX */
    {   /* 0070cb13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070cb14 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0070cb18 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[0]);  /* 0070cb1b MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[7] + 0x8u);  /* 0070cb1d LEA ECX,dword ptr [EDI + 0x8] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0070cb20 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0070cb22 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0070cb25 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0070cb28 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0070cb2b MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = (c->r[6] + 0x14u);  /* 0070cb2e LEA ECX,dword ptr [ESI + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0070cb31 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[7] + 0x14u);  /* 0070cb33 LEA EDX,dword ptr [EDI + 0x14] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0070cb36 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0070cb38 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 0070cb3b MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0070cb3e MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0070cb41 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 0070cb44 MOV EDX,dword ptr [ESI + 0x20] */
    {   /* 0070cb47 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070cb48 MOV ECX,EDI */
    {   /* 0070cb4a CALL 0x70c840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cb4fu);
        recomp_call(c, 0x70c840u);
    }
    c->eip = 0x70cb4au; recomp_jump(c, 0x70cb4fu); return;
}
__attribute__((noinline)) void fn_0070cb4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0070cb4f MOV ECX,dword ptr [ESI + 0x20] */
    c->r[6] = rd32((c->r[6] + 0x24u));  /* 0070cb52 MOV ESI,dword ptr [ESI + 0x24] */
    c->r[7] = rd32((c->r[7] + 0x24u));  /* 0070cb55 MOV EDI,dword ptr [EDI + 0x24] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0070cb58 SHL ECX,0x4 */
    c->r[0] = c->r[1];  /* 0070cb5b MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0070cb5d SHR ECX,0x2 */
    rep_movsd(c);  /* 0070cb60 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0070cb62 MOV ECX,EAX */
    {   /* 0070cb64 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0070cb67 MOVSB.REP */
    {   /* 0070cb69 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070cb6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070cb6b RET 0x8 */
}
__attribute__((noinline)) void fn_0070cc00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070cc00 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[0] + 0x20u));  /* 0070cc04 MOV EDX,dword ptr [EAX + 0x20] */
    {   /* 0070cc07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x20u));  /* 0070cc08 MOV EDI,dword ptr [ECX + 0x20] */
    {   /* 0070cc0b CMP EDI,EDX */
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
    if (c->eflags_zf) { c->eip = 0x70cc0du; recomp_jump(c, 0x70cc15u); return; }  /* 0070cc0d JE 0x70cc15 */
    c->eip = 0x70cc0du; recomp_jump(c, 0x70cc0fu); return;
}
__attribute__((noinline)) void fn_0070cc0f(X86 *RECOMP_CTX c) {
    {   /* 0070cc0f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070cc11 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cc12 RET 0x4 */
}
__attribute__((noinline)) void fn_0070cc15(X86 *RECOMP_CTX c) {
    {   /* 0070cc15 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cc16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cc17 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070cc19 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70cc1bu; recomp_jump(c, 0x70cc57u); return; }  /* 0070cc1b JBE 0x70cc57 */
    c->eip = 0x70cc1bu; recomp_jump(c, 0x70cc1du); return;
}
__attribute__((noinline)) void fn_0070cc1d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 0070cc1d MOV EAX,dword ptr [EAX + 0x24] */
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 0070cc20 MOV ECX,dword ptr [ECX + 0x24] */
    c->r[3] = c->r[0];  /* 0070cc23 MOV EBX,EAX */
    c->r[2] = (c->r[0] + 0x4u);  /* 0070cc25 LEA EDX,dword ptr [EAX + 0x4] */
    {   /* 0070cc28 SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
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
    c->r[3] = c->r[3];  /* 0070cc2a LEA EBX,dword ptr [EBX] */
    c->eip = 0x70cc2au; recomp_jump(c, 0x70cc30u); return;
}
__attribute__((noinline)) void fn_0070cc30(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0070cc30 FLD float ptr [ECX] */
    fpush(c, (double)rdf32((c->r[3] + c->r[1])));  /* 0070cc32 FLD float ptr [EBX + ECX*0x1] */
    {   /* 0070cc35 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070cc37 FNSTSW AX */
    {   /* 0070cc39 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x70cc3cu; recomp_jump(c, 0x70cc5fu); return; }  /* 0070cc3c JP 0x70cc5f */
    c->eip = 0x70cc3cu; recomp_jump(c, 0x70cc3eu); return;
}
__attribute__((noinline)) void fn_0070cc3e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0070cc3e FLD float ptr [ECX + 0x4] */
    fpush(c, (double)rdf32(c->r[2]));  /* 0070cc41 FLD float ptr [EDX] */
    {   /* 0070cc43 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0070cc45 FNSTSW AX */
    {   /* 0070cc47 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x70cc4au; recomp_jump(c, 0x70cc5fu); return; }  /* 0070cc4a JP 0x70cc5f */
    c->eip = 0x70cc4au; recomp_jump(c, 0x70cc4cu); return;
}
__attribute__((noinline)) void fn_0070cc4c(X86 *RECOMP_CTX c) {
    {   /* 0070cc4c INC ESI */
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
    {   /* 0070cc4d ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0070cc50 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 0070cc53 CMP ESI,EDI */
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
    if (c->eflags_cf) { c->eip = 0x70cc55u; recomp_jump(c, 0x70cc30u); return; }  /* 0070cc55 JB 0x70cc30 */
    c->eip = 0x70cc55u; recomp_jump(c, 0x70cc57u); return;
}
__attribute__((noinline)) void fn_0070cc57(X86 *RECOMP_CTX c) {
    {   /* 0070cc57 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070cc58 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070cc59 MOV AL,0x1 */
    {   /* 0070cc5b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cc5c RET 0x4 */
}
__attribute__((noinline)) void fn_0070cc5f(X86 *RECOMP_CTX c) {
    {   /* 0070cc5f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070cc60 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070cc61 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070cc63 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cc64 RET 0x4 */
}
__attribute__((noinline)) void fn_0070cc70(X86 *RECOMP_CTX c) {
    {   /* 0070cc70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070cc71 MOV ESI,ECX */
    {   /* 0070cc73 CALL 0x70c770 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cc78u);
        recomp_call(c, 0x70c770u);
    }
    c->eip = 0x70cc73u; recomp_jump(c, 0x70cc78u); return;
}
__attribute__((noinline)) void fn_0070cc78(X86 *RECOMP_CTX c) {
    {   /* 0070cc78 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70cc7du; recomp_jump(c, 0x70cc88u); return; }  /* 0070cc7d JE 0x70cc88 */
    c->eip = 0x70cc7du; recomp_jump(c, 0x70cc7fu); return;
}
__attribute__((noinline)) void fn_0070cc7f(X86 *RECOMP_CTX c) {
    {   /* 0070cc7f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cc80 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cc85u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70cc80u; recomp_jump(c, 0x70cc85u); return;
}
__attribute__((noinline)) void fn_0070cc85(X86 *RECOMP_CTX c) {
    {   /* 0070cc85 ADD ESP,0x4 */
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
    c->eip = 0x70cc85u; recomp_jump(c, 0x70cc88u); return;
}
__attribute__((noinline)) void fn_0070cc88(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070cc88 MOV EAX,ESI */
    {   /* 0070cc8a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cc8b RET 0x4 */
}
__attribute__((noinline)) void fn_0070cc90(X86 *RECOMP_CTX c) {
    {   /* 0070cc90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cc92 PUSH 0x98826b */
        uint32_t v_ = 0x98826bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070cc97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070cc9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070cc9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070cca5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cca6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cca7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cca8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cca9 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070ccab MOV EDI,ECX */
    {   /* 0070ccad CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ccb2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70ccadu; recomp_jump(c, 0x70ccb2u); return;
}
__attribute__((noinline)) void fn_0070ccb2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070ccb2 MOV ESI,EAX */
    {   /* 0070ccb4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0070ccb7 MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0070ccbb XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ccbd CMP ESI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0070ccbf MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x70ccc3u; recomp_jump(c, 0x70ccf7u); return; }  /* 0070ccc3 JE 0x70ccf7 */
    c->eip = 0x70ccc3u; recomp_jump(c, 0x70ccc5u); return;
}
__attribute__((noinline)) void fn_0070ccc5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070ccc5 MOV ECX,ESI */
    {   /* 0070ccc7 CALL 0x7a2070 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ccccu);
        recomp_call(c, 0x7a2070u);
    }
    c->eip = 0x70ccc7u; recomp_jump(c, 0x70ccccu); return;
}
__attribute__((noinline)) void fn_0070cccc(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3c218u));  /* 0070cccc MOV dword ptr [ESI],0xa3c218 */
    c->r[1] = rd32(0xb482d0u);  /* 0070ccd2 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0070ccd8 LEA EAX,dword ptr [ESI + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0070ccdb MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 0070ccdd MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0070cce3 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 0070cce6 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 0070ccec MOV dword ptr [ESI + 0x20],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 0070ccef MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0070ccf2 MOV dword ptr [EAX + 0x8],ECX */
    c->r[3] = c->r[6];  /* 0070ccf5 MOV EBX,ESI */
    c->eip = 0x70ccf5u; recomp_jump(c, 0x70ccf7u); return;
}
__attribute__((noinline)) void fn_0070ccf7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x8u);  /* 0070ccf7 LEA EDX,dword ptr [EDI + 0x8] */
    c->r[1] = rd32(c->r[2]);  /* 0070ccfa MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[3] + 0x8u);  /* 0070ccfc LEA EAX,dword ptr [EBX + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0070ccff MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0070cd01 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0070cd04 MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0070cd07 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0070cd0a MOV dword ptr [EAX + 0x8],EDX */
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 0070cd0d MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 0070cd10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070cd11 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0070cd13 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0070cd1b CALL 0x70c840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cd20u);
        recomp_call(c, 0x70c840u);
    }
    c->eip = 0x70cd1bu; recomp_jump(c, 0x70cd20u); return;
}
__attribute__((noinline)) void fn_0070cd20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 0070cd20 MOV ECX,dword ptr [EDI + 0x20] */
    c->r[6] = rd32((c->r[7] + 0x24u));  /* 0070cd23 MOV ESI,dword ptr [EDI + 0x24] */
    c->r[7] = rd32((c->r[3] + 0x24u));  /* 0070cd26 MOV EDI,dword ptr [EBX + 0x24] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0070cd29 SHL ECX,0x4 */
    c->r[2] = c->r[1];  /* 0070cd2c MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0070cd2e SHR ECX,0x2 */
    rep_movsd(c);  /* 0070cd31 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0070cd33 MOV ECX,EDX */
    {   /* 0070cd35 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0070cd38 MOVSB.REP */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0070cd3a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0070cd3e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070cd3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0070cd40 MOV EAX,EBX */
    {   /* 0070cd42 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070cd43 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070cd4a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070cd4d RET */
}
__attribute__((noinline)) void fn_0070cd50(X86 *RECOMP_CTX c) {
    {   /* 0070cd50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cd52 PUSH 0x98826b */
        uint32_t v_ = 0x98826bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070cd57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070cd5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070cd5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070cd65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cd66 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cd67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cd68 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0070cd6a MOV EBX,ECX */
    {   /* 0070cd6c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cd71u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70cd6cu; recomp_jump(c, 0x70cd71u); return;
}
__attribute__((noinline)) void fn_0070cd71(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070cd71 MOV ESI,EAX */
    {   /* 0070cd73 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0070cd76 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0070cd7a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0070cd7c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x70cd84u; recomp_jump(c, 0x70cdc0u); return; }  /* 0070cd84 JE 0x70cdc0 */
    c->eip = 0x70cd84u; recomp_jump(c, 0x70cd86u); return;
}
__attribute__((noinline)) void fn_0070cd86(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070cd86 MOV ECX,ESI */
    {   /* 0070cd88 CALL 0x7a2070 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cd8du);
        recomp_call(c, 0x7a2070u);
    }
    c->eip = 0x70cd88u; recomp_jump(c, 0x70cd8du); return;
}
__attribute__((noinline)) void fn_0070cd8d(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3c218u));  /* 0070cd8d MOV dword ptr [ESI],0xa3c218 */
    c->r[1] = rd32(0xb482d0u);  /* 0070cd93 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0070cd99 LEA EAX,dword ptr [ESI + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0070cd9c MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 0070cd9e MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0070cda4 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 0070cda7 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0070cdad MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[6] + 0x20u), (uint32_t)(0x0u));  /* 0070cdb0 MOV dword ptr [ESI + 0x20],0x0 */
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 0070cdb7 MOV dword ptr [ESI + 0x24],0x0 */
    c->eip = 0x70cdbeu; recomp_jump(c, 0x70cdc2u); return;  /* 0070cdbe JMP 0x70cdc2 */
}
__attribute__((noinline)) void fn_0070cdc0(X86 *RECOMP_CTX c) {
    {   /* 0070cdc0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70cdc0u; recomp_jump(c, 0x70cdc2u); return;
}
__attribute__((noinline)) void fn_0070cdc2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0070cdc2 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0070cdc6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cdc7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070cdc8 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0070cdca MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0070cdd2 CALL 0x70cb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cdd7u);
        recomp_call(c, 0x70cb10u);
    }
    c->eip = 0x70cdd2u; recomp_jump(c, 0x70cdd7u); return;
}
__attribute__((noinline)) void fn_0070cdd7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070cdd7 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 0070cddb MOV EAX,ESI */
    {   /* 0070cddd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070cdde POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070cddf MOV dword ptr FS:[0x0],ECX */
    {   /* 0070cde6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cde9 RET 0x4 */
}
__attribute__((noinline)) void fn_0070cdf0(X86 *RECOMP_CTX c) {
    {   /* 0070cdf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cdf1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0070cdf2 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0070cdf6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cdf7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cdf8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070cdf9 MOV ESI,ECX */
    {   /* 0070cdfb CALL 0x771f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ce00u);
        recomp_call(c, 0x771f60u);
    }
    c->eip = 0x70cdfbu; recomp_jump(c, 0x70ce00u); return;
}
__attribute__((noinline)) void fn_0070ce00(X86 *RECOMP_CTX c) {
    {   /* 0070ce00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0070ce01 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0070ce04 CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ce09u);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x70ce04u; recomp_jump(c, 0x70ce09u); return;
}
__attribute__((noinline)) void fn_0070ce09(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0070ce09 MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 0070ce0f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0070ce11 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070ce15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce16 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0070ce18 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0070ce1c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 0070ce1e MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0070ce26 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ce29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ce26u; recomp_jump(c, 0x70ce29u); return;
}
__attribute__((noinline)) void fn_0070ce29(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0070ce29 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0070ce2d ADD ESP,0x14 */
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
    {   /* 0070ce30 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070ce31 MOV ECX,ESI */
    {   /* 0070ce33 CALL 0x70c840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ce38u);
        recomp_call(c, 0x70c840u);
    }
    c->eip = 0x70ce33u; recomp_jump(c, 0x70ce38u); return;
}
__attribute__((noinline)) void fn_0070ce38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0070ce38 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0070ce3c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ce3e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ce40u; recomp_jump(c, 0x70ce99u); return; }  /* 0070ce40 JBE 0x70ce99 */
    c->eip = 0x70ce40u; recomp_jump(c, 0x70ce42u); return;
}
__attribute__((noinline)) void fn_0070ce42(X86 *RECOMP_CTX c) {
    {   /* 0070ce42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce43 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70ce43u; recomp_jump(c, 0x70ce45u); return;
}
__attribute__((noinline)) void fn_0070ce45(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0070ce45 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0070ce48 MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 0070ce4e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0070ce50 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070ce54 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce55 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce57 ADD EDX,EDI */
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
    {   /* 0070ce59 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0070ce5b MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0070ce63 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ce66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ce63u; recomp_jump(c, 0x70ce66u); return;
}
__attribute__((noinline)) void fn_0070ce66(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0070ce66 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0070ce69 MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 0070ce6f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0070ce71 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0070ce75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce76 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + c->r[2] + 0x4u);  /* 0070ce78 LEA ECX,dword ptr [EDI + EDX*0x1 + 0x4] */
    {   /* 0070ce7c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ce7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x4u));  /* 0070ce7e MOV dword ptr [ESP + 0x38],0x4 */
    {   /* 0070ce86 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ce89u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ce86u; recomp_jump(c, 0x70ce89u); return;
}
__attribute__((noinline)) void fn_0070ce89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0070ce89 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0070ce8d ADD ESP,0x28 */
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
    {   /* 0070ce90 INC EBP */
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
    {   /* 0070ce91 ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    {   /* 0070ce94 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70ce96u; recomp_jump(c, 0x70ce45u); return; }  /* 0070ce96 JB 0x70ce45 */
    c->eip = 0x70ce96u; recomp_jump(c, 0x70ce98u); return;
}
__attribute__((noinline)) void fn_0070ce98(X86 *RECOMP_CTX c) {
    {   /* 0070ce98 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x70ce98u; recomp_jump(c, 0x70ce99u); return;
}
__attribute__((noinline)) void fn_0070ce99(X86 *RECOMP_CTX c) {
    {   /* 0070ce99 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070ce9a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070ce9b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070ce9c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070ce9d RET 0x4 */
}
__attribute__((noinline)) void fn_0070cea0(X86 *RECOMP_CTX c) {
    {   /* 0070cea0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cea1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cea2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cea3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0070cea4 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0070cea8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070cea9 MOV ESI,ECX */
    {   /* 0070ceab CALL 0x68f0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ceb0u);
        recomp_call(c, 0x68f0d0u);
    }
    c->eip = 0x70ceabu; recomp_jump(c, 0x70ceb0u); return;
}
__attribute__((noinline)) void fn_0070ceb0(X86 *RECOMP_CTX c) {
    {   /* 0070ceb0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0070ceb1 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0070ceb4 CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ceb9u);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x70ceb4u; recomp_jump(c, 0x70ceb9u); return;
}
__attribute__((noinline)) void fn_0070ceb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 0070ceb9 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 0070cebf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0070cec1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0070cec5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cec6 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x20u);  /* 0070cec8 LEA EBX,dword ptr [ESI + 0x20] */
    {   /* 0070cecb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cecc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 0070cecd MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 0070ced5 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ced8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ced5u; recomp_jump(c, 0x70ced8u); return;
}
__attribute__((noinline)) void fn_0070ced8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0070ced8 MOV EAX,dword ptr [EBX] */
    {   /* 0070ceda ADD ESP,0x14 */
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
    {   /* 0070cedd XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070cedf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70cee1u; recomp_jump(c, 0x70cf37u); return; }  /* 0070cee1 JBE 0x70cf37 */
    c->eip = 0x70cee1u; recomp_jump(c, 0x70cee3u); return;
}
__attribute__((noinline)) void fn_0070cee3(X86 *RECOMP_CTX c) {
    {   /* 0070cee3 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70cee3u; recomp_jump(c, 0x70cee5u); return;
}
__attribute__((noinline)) void fn_0070cee5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0070cee5 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 0070cee8 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 0070ceee PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0070cef0 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0070cef4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cef5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cef7 ADD ECX,EBX */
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
    {   /* 0070cef9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cefa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 0070cefb MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 0070cf03 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70cf06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70cf03u; recomp_jump(c, 0x70cf06u); return;
}
__attribute__((noinline)) void fn_0070cf06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0070cf06 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 0070cf09 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 0070cf0f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0070cf11 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0070cf15 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cf16 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[1] + c->r[3] + 0x4u);  /* 0070cf18 LEA EDX,dword ptr [ECX + EBX*0x1 + 0x4] */
    {   /* 0070cf1c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cf1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x4u));  /* 0070cf1e MOV dword ptr [ESP + 0x3c],0x4 */
    {   /* 0070cf26 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70cf29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70cf26u; recomp_jump(c, 0x70cf29u); return;
}
__attribute__((noinline)) void fn_0070cf29(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0070cf29 MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0070cf2c ADD ESP,0x28 */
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
    {   /* 0070cf2f INC EBP */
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
    {   /* 0070cf30 ADD EBX,0x10 */
        uint32_t a_ = c->r[3], b_ = 0x10u;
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
    {   /* 0070cf33 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70cf35u; recomp_jump(c, 0x70cee5u); return; }  /* 0070cf35 JB 0x70cee5 */
    c->eip = 0x70cf35u; recomp_jump(c, 0x70cf37u); return;
}
__attribute__((noinline)) void fn_0070cf37(X86 *RECOMP_CTX c) {
    {   /* 0070cf37 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070cf38 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070cf39 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070cf3a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070cf3b RET 0x4 */
}
__attribute__((noinline)) void fn_0070cf40(X86 *RECOMP_CTX c) {
    {   /* 0070cf40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0070cf41 MOV EBP,ESP */
    {   /* 0070cf43 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070cf46 SUB ESP,0xc */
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
    c->r[0] = rd32(0xb4854cu);  /* 0070cf49 MOV EAX,dword ptr [0xb4854c] */
    {   /* 0070cf4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cf4f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cf50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070cf51 MOV EDI,ECX */
    {   /* 0070cf53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0070cf54 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 0070cf58 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cf5du);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x70cf58u; recomp_jump(c, 0x70cf5du); return;
}
__attribute__((noinline)) void fn_0070cf5d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0070cf5d MOV ESI,dword ptr [EBP + 0x8] */
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070cf60 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070cf64 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0070cf68 ADD ESP,0x4 */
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
    {   /* 0070cf6b CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070cf6d MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x70cf71u; recomp_jump(c, 0x70cf81u); return; }  /* 0070cf71 JB 0x70cf81 */
    c->eip = 0x70cf71u; recomp_jump(c, 0x70cf73u); return;
}
__attribute__((noinline)) void fn_0070cf73(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070cf73 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070cf77 ADD EDX,EBX */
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
    {   /* 0070cf79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070cf7a MOV ECX,ESI */
    {   /* 0070cf7c CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cf81u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70cf7cu; recomp_jump(c, 0x70cf81u); return;
}
__attribute__((noinline)) void fn_0070cf81(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070cf81 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070cf85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cf86 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070cf87 MOV ECX,ESI */
    {   /* 0070cf89 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cf8eu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70cf89u; recomp_jump(c, 0x70cf8eu); return;
}
__attribute__((noinline)) void fn_0070cf8e(X86 *RECOMP_CTX c) {
    {   /* 0070cf8e PUSH 0xa3c298 */
        uint32_t v_ = 0xa3c298u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x8u);  /* 0070cf93 LEA ECX,dword ptr [EDI + 0x8] */
    {   /* 0070cf96 CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cf9bu);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x70cf96u; recomp_jump(c, 0x70cf9bu); return;
}
__attribute__((noinline)) void fn_0070cf9b(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070cf9b MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070cf9f MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0070cfa3 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070cfa5 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x70cfa9u; recomp_jump(c, 0x70cfb9u); return; }  /* 0070cfa9 JB 0x70cfb9 */
    c->eip = 0x70cfa9u; recomp_jump(c, 0x70cfabu); return;
}
__attribute__((noinline)) void fn_0070cfab(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070cfab MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070cfaf ADD EDX,EBX */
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
    {   /* 0070cfb1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070cfb2 MOV ECX,ESI */
    {   /* 0070cfb4 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cfb9u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70cfb4u; recomp_jump(c, 0x70cfb9u); return;
}
__attribute__((noinline)) void fn_0070cfb9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070cfb9 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070cfbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cfbe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070cfbf MOV ECX,ESI */
    {   /* 0070cfc1 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cfc6u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70cfc1u; recomp_jump(c, 0x70cfc6u); return;
}
__attribute__((noinline)) void fn_0070cfc6(X86 *RECOMP_CTX c) {
    {   /* 0070cfc6 PUSH 0xa3c288 */
        uint32_t v_ = 0xa3c288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x14u);  /* 0070cfcb LEA ECX,dword ptr [EDI + 0x14] */
    {   /* 0070cfce CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cfd3u);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x70cfceu; recomp_jump(c, 0x70cfd3u); return;
}
__attribute__((noinline)) void fn_0070cfd3(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070cfd3 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070cfd7 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0070cfdb CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070cfdd MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x70cfe1u; recomp_jump(c, 0x70cff1u); return; }  /* 0070cfe1 JB 0x70cff1 */
    c->eip = 0x70cfe1u; recomp_jump(c, 0x70cfe3u); return;
}
__attribute__((noinline)) void fn_0070cfe3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070cfe3 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070cfe7 ADD EDX,EBX */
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
    {   /* 0070cfe9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070cfea MOV ECX,ESI */
    {   /* 0070cfec CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cff1u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70cfecu; recomp_jump(c, 0x70cff1u); return;
}
__attribute__((noinline)) void fn_0070cff1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070cff1 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070cff5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070cff6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070cff7 MOV ECX,ESI */
    {   /* 0070cff9 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70cffeu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70cff9u; recomp_jump(c, 0x70cffeu); return;
}
__attribute__((noinline)) void fn_0070cffe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 0070cffe MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 0070d001 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d003 CMP ECX,EAX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0070d005 MOV dword ptr [ESP + 0xc],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70d009u; recomp_jump(c, 0x70d0dau); return; }  /* 0070d009 JBE 0x70d0da */
    c->eip = 0x70d009u; recomp_jump(c, 0x70d00fu); return;
}
__attribute__((noinline)) void fn_0070d00f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070d00f MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x70d013u; recomp_jump(c, 0x70d020u); return;  /* 0070d013 JMP 0x70d020 */
}
__attribute__((noinline)) void fn_0070d015(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0070d015 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[4] = c->r[4];  /* 0070d019 LEA ESP,dword ptr [ESP] */
    c->eip = 0x70d019u; recomp_jump(c, 0x70d020u); return;
}
__attribute__((noinline)) void fn_0070d020(X86 *RECOMP_CTX c) {
    {   /* 0070d020 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d025 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d02au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70d025u; recomp_jump(c, 0x70d02au); return;
}
__attribute__((noinline)) void fn_0070d02a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0070d02a MOV ECX,dword ptr [EDI + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0070d02d MOV EDX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[2] + c->r[1] + 0x4u)));  /* 0070d031 FLD float ptr [EDX + ECX*0x1 + 0x4] */
    c->r[3] = c->r[0];  /* 0070d035 MOV EBX,EAX */
    c->r[0] = (c->r[2] + c->r[1]);  /* 0070d037 LEA EAX,dword ptr [EDX + ECX*0x1] */
    {   /* 0070d03a SUB ESP,0xc */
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
    {   /* 0070d03d FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 0070d041 FLD float ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070d043 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070d047 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0070d04a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d04b PUSH 0xa3c274 */
        uint32_t v_ = 0xa3c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d050 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d055 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d056 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d05bu);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x70d056u; recomp_jump(c, 0x70d05bu); return;
}
__attribute__((noinline)) void fn_0070d05b(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070d05b MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070d05f MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0070d063 ADD ESP,0x20 */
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
    {   /* 0070d066 CMP EDI,ECX */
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
    if (c->eflags_cf) { c->eip = 0x70d068u; recomp_jump(c, 0x70d078u); return; }  /* 0070d068 JB 0x70d078 */
    c->eip = 0x70d068u; recomp_jump(c, 0x70d06au); return;
}
__attribute__((noinline)) void fn_0070d06a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070d06a MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070d06e ADD EDX,EDI */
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
    {   /* 0070d070 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d071 MOV ECX,ESI */
    {   /* 0070d073 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d078u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70d073u; recomp_jump(c, 0x70d078u); return;
}
__attribute__((noinline)) void fn_0070d078(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070d078 MOVZX EAX,word ptr [ESI + 0xa] */
    {   /* 0070d07c CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70d07eu; recomp_jump(c, 0x70d091u); return; }  /* 0070d07e JB 0x70d091 */
    c->eip = 0x70d07eu; recomp_jump(c, 0x70d080u); return;
}
__attribute__((noinline)) void fn_0070d080(X86 *RECOMP_CTX c) {
    {   /* 0070d080 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0x1u);  /* 0070d082 LEA ECX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 0070d085 MOV word ptr [ESI + 0xa],CX */
    if (c->eflags_zf) { c->eip = 0x70d089u; recomp_jump(c, 0x70d0b1u); return; }  /* 0070d089 JE 0x70d0b1 */
    c->eip = 0x70d089u; recomp_jump(c, 0x70d08bu); return;
}
__attribute__((noinline)) void fn_0070d08b(X86 *RECOMP_CTX c) {
    {   /* 0070d08b INC word ptr [ESI + 0xc] */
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
    c->eip = 0x70d08fu; recomp_jump(c, 0x70d0b1u); return;  /* 0070d08f JMP 0x70d0b1 */
}
__attribute__((noinline)) void fn_0070d091(X86 *RECOMP_CTX c) {
    {   /* 0070d091 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d093u; recomp_jump(c, 0x70d0a4u); return; }  /* 0070d093 JE 0x70d0a4 */
    c->eip = 0x70d093u; recomp_jump(c, 0x70d095u); return;
}
__attribute__((noinline)) void fn_0070d095(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0070d095 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0070d098 CMP dword ptr [EDX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x70d09cu; recomp_jump(c, 0x70d0b1u); return; }  /* 0070d09c JNE 0x70d0b1 */
    c->eip = 0x70d09cu; recomp_jump(c, 0x70d09eu); return;
}
__attribute__((noinline)) void fn_0070d09e(X86 *RECOMP_CTX c) {
    {   /* 0070d09e INC word ptr [ESI + 0xc] */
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
    c->eip = 0x70d0a2u; recomp_jump(c, 0x70d0b1u); return;  /* 0070d0a2 JMP 0x70d0b1 */
}
__attribute__((noinline)) void fn_0070d0a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0070d0a4 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0070d0a7 CMP dword ptr [EAX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x70d0abu; recomp_jump(c, 0x70d0b1u); return; }  /* 0070d0ab JE 0x70d0b1 */
    c->eip = 0x70d0abu; recomp_jump(c, 0x70d0adu); return;
}
__attribute__((noinline)) void fn_0070d0ad(X86 *RECOMP_CTX c) {
    {   /* 0070d0ad DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x70d0adu; recomp_jump(c, 0x70d0b1u); return;
}
__attribute__((noinline)) void fn_0070d0b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0070d0b1 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0070d0b5 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0070d0b8 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0070d0bc ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0070d0bf MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0070d0c3 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 0070d0c7 MOV dword ptr [ECX + EDI*0x4],EBX */
    c->r[1] = rd32((c->r[2] + 0x20u));  /* 0070d0ca MOV ECX,dword ptr [EDX + 0x20] */
    {   /* 0070d0cd INC EAX */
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
    {   /* 0070d0ce CMP EAX,ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0070d0d0 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x70d0d4u; recomp_jump(c, 0x70d015u); return; }  /* 0070d0d4 JB 0x70d015 */
    c->eip = 0x70d0d4u; recomp_jump(c, 0x70d0dau); return;
}
__attribute__((noinline)) void fn_0070d0da(X86 *RECOMP_CTX c) {
    {   /* 0070d0da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d0db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d0dc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0070d0dd MOV ESP,EBP */
    {   /* 0070d0df POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d0e0 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d0f0(X86 *RECOMP_CTX c) {
    {   /* 0070d0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d0f1 MOV ESI,ECX */
    {   /* 0070d0f3 CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d0f8u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x70d0f3u; recomp_jump(c, 0x70d0f8u); return;
}
__attribute__((noinline)) void fn_0070d0f8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3c2b8u));  /* 0070d0f8 MOV dword ptr [ESI],0xa3c2b8 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0070d0fe MOV dword ptr [ESI + 0x8],0x0 */
    c->r[0] = c->r[6];  /* 0070d105 MOV EAX,ESI */
    {   /* 0070d107 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d108 RET */
}
__attribute__((noinline)) void fn_0070d110(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48554u;  /* 0070d110 MOV EAX,0xb48554 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d115 RET */
}
__attribute__((noinline)) void fn_0070d120(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa3c2b8u));  /* 0070d120 MOV dword ptr [ECX],0xa3c2b8 */
    c->eip = 0x70d126u; recomp_jump(c, 0x54f970u); return;  /* 0070d126 JMP 0x54f970 */
}
__attribute__((noinline)) void fn_0070d130(X86 *RECOMP_CTX c) {
    {   /* 0070d130 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0070d131 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0070d135 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d136 CALL 0x6f1330 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d13bu);
        recomp_call(c, 0x6f1330u);
    }
    c->eip = 0x70d136u; recomp_jump(c, 0x70d13bu); return;
}
__attribute__((noinline)) void fn_0070d13b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070d13b MOV ECX,ESI */
    {   /* 0070d13d CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d142u);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x70d13du; recomp_jump(c, 0x70d142u); return;
}
__attribute__((noinline)) void fn_0070d142(X86 *RECOMP_CTX c) {
    {   /* 0070d142 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d143 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d150(X86 *RECOMP_CTX c) {
    {   /* 0070d150 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d151 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070d152 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0070d156 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d157 MOV ESI,ECX */
    {   /* 0070d159 CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d15eu);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x70d159u; recomp_jump(c, 0x70d15eu); return;
}
__attribute__((noinline)) void fn_0070d15e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0070d15e MOV ECX,EDI */
    {   /* 0070d160 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d165u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x70d160u; recomp_jump(c, 0x70d165u); return;
}
__attribute__((noinline)) void fn_0070d165(X86 *RECOMP_CTX c) {
    {   /* 0070d165 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0070d166 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0070d169 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d16a RET 0x4 */
}
__attribute__((noinline)) void fn_0070d170(X86 *RECOMP_CTX c) {
    {   /* 0070d170 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d171 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070d172 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0070d176 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d177 MOV ESI,ECX */
    {   /* 0070d179 CALL 0x6f1120 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d17eu);
        recomp_call(c, 0x6f1120u);
    }
    c->eip = 0x70d179u; recomp_jump(c, 0x70d17eu); return;
}
__attribute__((noinline)) void fn_0070d17e(X86 *RECOMP_CTX c) {
    {   /* 0070d17e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d180u; recomp_jump(c, 0x70d187u); return; }  /* 0070d180 JNE 0x70d187 */
    c->eip = 0x70d180u; recomp_jump(c, 0x70d182u); return;
}
__attribute__((noinline)) void fn_0070d182(X86 *RECOMP_CTX c) {
    {   /* 0070d182 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d183 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d184 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d187(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070d187 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070d18a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d18cu; recomp_jump(c, 0x70d196u); return; }  /* 0070d18c JE 0x70d196 */
    c->eip = 0x70d18cu; recomp_jump(c, 0x70d18eu); return;
}
__attribute__((noinline)) void fn_0070d18e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0070d18e MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0070d190 MOV EAX,dword ptr [ECX] */
    {   /* 0070d192 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d193 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d196u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d193u; recomp_jump(c, 0x70d196u); return;
}
__attribute__((noinline)) void fn_0070d196(X86 *RECOMP_CTX c) {
    {   /* 0070d196 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070d197 MOV AL,0x1 */
    {   /* 0070d199 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d19a RET 0x4 */
}
__attribute__((noinline)) void fn_0070d1a0(X86 *RECOMP_CTX c) {
    {   /* 0070d1a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d1a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070d1a2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0070d1a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d1a7 MOV ESI,ECX */
    {   /* 0070d1a9 CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d1aeu);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x70d1a9u; recomp_jump(c, 0x70d1aeu); return;
}
__attribute__((noinline)) void fn_0070d1ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0070d1ae MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[7]);  /* 0070d1b1 MOV EAX,dword ptr [EDI] */
    {   /* 0070d1b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070d1b4 MOV ECX,EDI */
    {   /* 0070d1b6 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x70d1b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d1b6u; recomp_jump(c, 0x70d1b9u); return;
}
__attribute__((noinline)) void fn_0070d1b9(X86 *RECOMP_CTX c) {
    {   /* 0070d1b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d1ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d1bb RET 0x4 */
}
__attribute__((noinline)) void fn_0070d1c0(X86 *RECOMP_CTX c) {
    {   /* 0070d1c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d1c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070d1c2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0070d1c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d1c7 MOV ESI,ECX */
    {   /* 0070d1c9 CALL 0x6f1130 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d1ceu);
        recomp_call(c, 0x6f1130u);
    }
    c->eip = 0x70d1c9u; recomp_jump(c, 0x70d1ceu); return;
}
__attribute__((noinline)) void fn_0070d1ce(X86 *RECOMP_CTX c) {
    {   /* 0070d1ce TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d1d0u; recomp_jump(c, 0x70d1e5u); return; }  /* 0070d1d0 JE 0x70d1e5 */
    c->eip = 0x70d1d0u; recomp_jump(c, 0x70d1d2u); return;
}
__attribute__((noinline)) void fn_0070d1d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070d1d2 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070d1d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d1d7u; recomp_jump(c, 0x70d1e1u); return; }  /* 0070d1d7 JE 0x70d1e1 */
    c->eip = 0x70d1d7u; recomp_jump(c, 0x70d1d9u); return;
}
__attribute__((noinline)) void fn_0070d1d9(X86 *RECOMP_CTX c) {
    {   /* 0070d1d9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d1dbu; recomp_jump(c, 0x70d1e5u); return; }  /* 0070d1db JE 0x70d1e5 */
    c->eip = 0x70d1dbu; recomp_jump(c, 0x70d1ddu); return;
}
__attribute__((noinline)) void fn_0070d1dd(X86 *RECOMP_CTX c) {
    {   /* 0070d1dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d1dfu; recomp_jump(c, 0x70d1ecu); return; }  /* 0070d1df JNE 0x70d1ec */
    c->eip = 0x70d1dfu; recomp_jump(c, 0x70d1e1u); return;
}
__attribute__((noinline)) void fn_0070d1e1(X86 *RECOMP_CTX c) {
    {   /* 0070d1e1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d1e3u; recomp_jump(c, 0x70d1ecu); return; }  /* 0070d1e3 JE 0x70d1ec */
    c->eip = 0x70d1e3u; recomp_jump(c, 0x70d1e5u); return;
}
__attribute__((noinline)) void fn_0070d1e5(X86 *RECOMP_CTX c) {
    {   /* 0070d1e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d1e6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d1e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d1e9 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d1ec(X86 *RECOMP_CTX c) {
    {   /* 0070d1ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070d1ed MOV AL,0x1 */
    {   /* 0070d1ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d1f0 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d200(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0070d200 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0070d202 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0070d206 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0070d208 MOV dword ptr [EAX + 0x8],ECX */
    if (c->eflags_zf) { c->eip = 0x70d20bu; recomp_jump(c, 0x70d21eu); return; }  /* 0070d20b JE 0x70d21e */
    c->eip = 0x70d20bu; recomp_jump(c, 0x70d20du); return;
}
__attribute__((noinline)) void fn_0070d20d(X86 *RECOMP_CTX c) {
    {   /* 0070d20d CMP dword ptr [ECX + 0x190],EAX */
        uint32_t ad_ = (c->r[1] + 0x190u);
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
    if (c->eflags_zf) { c->eip = 0x70d213u; recomp_jump(c, 0x70d21eu); return; }  /* 0070d213 JE 0x70d21e */
    c->eip = 0x70d213u; recomp_jump(c, 0x70d215u); return;
}
__attribute__((noinline)) void fn_0070d215(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0070d215 MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x70d219u; recomp_jump(c, 0x432a60u); return;  /* 0070d219 JMP 0x432a60 */
}
__attribute__((noinline)) void fn_0070d21e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d21e RET 0x4 */
}
__attribute__((noinline)) void fn_0070d230(X86 *RECOMP_CTX c) {
    {   /* 0070d230 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d232 PUSH 0x988288 */
        uint32_t v_ = 0x988288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070d237 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070d23d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070d23e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070d245 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d246 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d247 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0070d249 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0070d24d CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d252u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x70d24du; recomp_jump(c, 0x70d252u); return;
}
__attribute__((noinline)) void fn_0070d252(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0070d252 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0070d256 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0070d258 MOV dword ptr [ESP + 0x10],0x0 */
    wr32(c->r[6], (uint32_t)(0xa3c2b8u));  /* 0070d260 MOV dword ptr [ESI],0xa3c2b8 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0070d266 MOV dword ptr [ESI + 0x8],ECX */
    if (c->eflags_zf) { c->eip = 0x70d269u; recomp_jump(c, 0x70d279u); return; }  /* 0070d269 JE 0x70d279 */
    c->eip = 0x70d269u; recomp_jump(c, 0x70d26bu); return;
}
__attribute__((noinline)) void fn_0070d26b(X86 *RECOMP_CTX c) {
    {   /* 0070d26b CMP dword ptr [ECX + 0x190],ESI */
        uint32_t ad_ = (c->r[1] + 0x190u);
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
    if (c->eflags_zf) { c->eip = 0x70d271u; recomp_jump(c, 0x70d279u); return; }  /* 0070d271 JE 0x70d279 */
    c->eip = 0x70d271u; recomp_jump(c, 0x70d273u); return;
}
__attribute__((noinline)) void fn_0070d273(X86 *RECOMP_CTX c) {
    {   /* 0070d273 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d274 CALL 0x432a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d279u);
        recomp_call(c, 0x432a60u);
    }
    c->eip = 0x70d274u; recomp_jump(c, 0x70d279u); return;
}
__attribute__((noinline)) void fn_0070d279(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0070d279 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0070d27d MOV EAX,ESI */
    {   /* 0070d27f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070d280 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070d287 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d28a RET 0x4 */
}
__attribute__((noinline)) void fn_0070d290(X86 *RECOMP_CTX c) {
    {   /* 0070d290 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d291 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0070d292 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0070d296 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d297 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070d298 MOV EDI,ECX */
    {   /* 0070d29a CALL 0x6f1410 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d29fu);
        recomp_call(c, 0x6f1410u);
    }
    c->eip = 0x70d29au; recomp_jump(c, 0x70d29fu); return;
}
__attribute__((noinline)) void fn_0070d29f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48554u);  /* 0070d29f MOV EAX,dword ptr [0xb48554] */
    {   /* 0070d2a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d2a5 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d2aau);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x70d2a5u; recomp_jump(c, 0x70d2aau); return;
}
__attribute__((noinline)) void fn_0070d2aa(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070d2aa MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070d2ae MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0070d2b2 ADD ESP,0x4 */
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
    {   /* 0070d2b5 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070d2b7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x70d2bbu; recomp_jump(c, 0x70d2cbu); return; }  /* 0070d2bb JB 0x70d2cb */
    c->eip = 0x70d2bbu; recomp_jump(c, 0x70d2bdu); return;
}
__attribute__((noinline)) void fn_0070d2bd(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070d2bd MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070d2c1 ADD EDX,EBX */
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
    {   /* 0070d2c3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d2c4 MOV ECX,ESI */
    {   /* 0070d2c6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d2cbu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70d2c6u; recomp_jump(c, 0x70d2cbu); return;
}
__attribute__((noinline)) void fn_0070d2cb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070d2cb LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070d2cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d2d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d2d1 MOV ECX,ESI */
    {   /* 0070d2d3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d2d8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70d2d3u; recomp_jump(c, 0x70d2d8u); return;
}
__attribute__((noinline)) void fn_0070d2d8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070d2d8 MOV EDX,dword ptr [EDI] */
    {   /* 0070d2da PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070d2db MOV ECX,EDI */
    {   /* 0070d2dd CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d2e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d2ddu; recomp_jump(c, 0x70d2e0u); return;
}
__attribute__((noinline)) void fn_0070d2e0(X86 *RECOMP_CTX c) {
    {   /* 0070d2e0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d2e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d2e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d2e3 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d2f0(X86 *RECOMP_CTX c) {
    {   /* 0070d2f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb48554u);  /* 0070d2f1 MOV EAX,dword ptr [0xb48554] */
    {   /* 0070d2f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d2f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d2f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d2f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0070d2fa MOV EBX,ECX */
    {   /* 0070d2fc CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d301u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x70d2fcu; recomp_jump(c, 0x70d301u); return;
}
__attribute__((noinline)) void fn_0070d301(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0070d301 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070d305 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070d309 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0070d30d ADD ESP,0x4 */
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
    {   /* 0070d310 CMP EDI,ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0070d312 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x70d316u; recomp_jump(c, 0x70d326u); return; }  /* 0070d316 JB 0x70d326 */
    c->eip = 0x70d316u; recomp_jump(c, 0x70d318u); return;
}
__attribute__((noinline)) void fn_0070d318(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070d318 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070d31c ADD EDX,EDI */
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
    {   /* 0070d31e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d31f MOV ECX,ESI */
    {   /* 0070d321 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d326u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70d321u; recomp_jump(c, 0x70d326u); return;
}
__attribute__((noinline)) void fn_0070d326(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0070d326 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0070d32a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d32b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d32c MOV ECX,ESI */
    {   /* 0070d32e CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d333u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70d32eu; recomp_jump(c, 0x70d333u); return;
}
__attribute__((noinline)) void fn_0070d333(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0070d333 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0070d336 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d337 PUSH 0xa3c31c */
        uint32_t v_ = 0xa3c31cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d33c CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d341u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x70d33cu; recomp_jump(c, 0x70d341u); return;
}
__attribute__((noinline)) void fn_0070d341(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070d341 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070d345 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0070d349 ADD ESP,0x8 */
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
    {   /* 0070d34c CMP EDI,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0070d34e MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x70d352u; recomp_jump(c, 0x70d362u); return; }  /* 0070d352 JB 0x70d362 */
    c->eip = 0x70d352u; recomp_jump(c, 0x70d354u); return;
}
__attribute__((noinline)) void fn_0070d354(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070d354 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0070d358 ADD EAX,EDI */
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
    {   /* 0070d35a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d35b MOV ECX,ESI */
    {   /* 0070d35d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d362u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70d35du; recomp_jump(c, 0x70d362u); return;
}
__attribute__((noinline)) void fn_0070d362(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0070d362 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070d366 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d367 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d368 MOV ECX,ESI */
    {   /* 0070d36a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d36fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70d36au; recomp_jump(c, 0x70d36fu); return;
}
__attribute__((noinline)) void fn_0070d36f(X86 *RECOMP_CTX c) {
    {   /* 0070d36f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d370 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d371 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070d372 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d373 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d380(X86 *RECOMP_CTX c) {
    {   /* 0070d380 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d382 PUSH 0x9882ab */
        uint32_t v_ = 0x9882abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070d387 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070d38d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070d38e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070d395 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb48284u);  /* 0070d396 MOV EAX,dword ptr [0xb48284] */
    {   /* 0070d39b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d39du; recomp_jump(c, 0x70d3b0u); return; }  /* 0070d39d JE 0x70d3b0 */
    c->eip = 0x70d39du; recomp_jump(c, 0x70d39fu); return;
}
__attribute__((noinline)) void fn_0070d39f(X86 *RECOMP_CTX c) {
    {   /* 0070d39f CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x70d3a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d39fu; recomp_jump(c, 0x70d3a1u); return;
}
__attribute__((noinline)) void fn_0070d3a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0070d3a1 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070d3a5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070d3ac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d3af RET */
}
__attribute__((noinline)) void fn_0070d3b0(X86 *RECOMP_CTX c) {
    {   /* 0070d3b0 PUSH 0x210 */
        uint32_t v_ = 0x210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d3b5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d3bau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70d3b5u; recomp_jump(c, 0x70d3bau); return;
}
__attribute__((noinline)) void fn_0070d3ba(X86 *RECOMP_CTX c) {
    {   /* 0070d3ba ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0070d3bd MOV dword ptr [ESP],EAX */
    {   /* 0070d3c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0070d3c2 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x70d3cau; recomp_jump(c, 0x70d3e2u); return; }  /* 0070d3ca JE 0x70d3e2 */
    c->eip = 0x70d3cau; recomp_jump(c, 0x70d3ccu); return;
}
__attribute__((noinline)) void fn_0070d3cc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0070d3cc MOV ECX,EAX */
    {   /* 0070d3ce CALL 0x6f8250 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d3d3u);
        recomp_call(c, 0x6f8250u);
    }
    c->eip = 0x70d3ceu; recomp_jump(c, 0x70d3d3u); return;
}
__attribute__((noinline)) void fn_0070d3d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0070d3d3 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070d3d7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070d3de ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d3e1 RET */
}
__attribute__((noinline)) void fn_0070d3e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0070d3e2 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0070d3e6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070d3e8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070d3ef ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d3f2 RET */
}
__attribute__((noinline)) void fn_0070d400(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb48580u);  /* 0070d400 MOV ECX,dword ptr [0xb48580] */
    {   /* 0070d406 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d408u; recomp_jump(c, 0x70d410u); return; }  /* 0070d408 JE 0x70d410 */
    c->eip = 0x70d408u; recomp_jump(c, 0x70d40au); return;
}
__attribute__((noinline)) void fn_0070d40a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0070d40a MOV EAX,dword ptr [ECX] */
    {   /* 0070d40c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d40e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70d410u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d40eu; recomp_jump(c, 0x70d410u); return;
}
__attribute__((noinline)) void fn_0070d410(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb48584u);  /* 0070d410 MOV ECX,dword ptr [0xb48584] */
    {   /* 0070d416 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d418u; recomp_jump(c, 0x70d420u); return; }  /* 0070d418 JE 0x70d420 */
    c->eip = 0x70d418u; recomp_jump(c, 0x70d41au); return;
}
__attribute__((noinline)) void fn_0070d41a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0070d41a MOV EDX,dword ptr [ECX] */
    {   /* 0070d41c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d41e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70d420u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d41eu; recomp_jump(c, 0x70d420u); return;
}
__attribute__((noinline)) void fn_0070d420(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d420 RET */
}
__attribute__((noinline)) void fn_0070d430(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070d430 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x380u), (uint32_t)(c->r[0]));  /* 0070d434 MOV dword ptr [ECX + 0x380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d43a RET 0x4 */
}
__attribute__((noinline)) void fn_0070d440(X86 *RECOMP_CTX c) {
    {   /* 0070d440 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d441 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070d442 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0070d446 MOV EAX,EDI */
    wr32((c->r[1] + 0x380u), (uint32_t)(0x5u));  /* 0070d448 MOV dword ptr [ECX + 0x380],0x5 */
    c->r[6] = (c->r[0] + 0x1u);  /* 0070d452 LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x70d452u; recomp_jump(c, 0x70d455u); return;
}
__attribute__((noinline)) void fn_0070d455(X86 *RECOMP_CTX c) {
L_0070d455: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070d455 MOV DL,byte ptr [EAX] */
    {   /* 0070d457 INC EAX */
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
    {   /* 0070d458 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070d455u); }  /* 0070d45a JNE 0x70d455 */
    c->eip = 0x70d45au; recomp_jump(c, 0x70d45cu); return;
}
__attribute__((noinline)) void fn_0070d45c(X86 *RECOMP_CTX c) {
    {   /* 0070d45c SUB EAX,ESI */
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
    {   /* 0070d45e CMP EAX,0x104 */
        uint32_t a_ = c->r[0], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70d463u; recomp_jump(c, 0x70d46cu); return; }  /* 0070d463 JB 0x70d46c */
    c->eip = 0x70d463u; recomp_jump(c, 0x70d465u); return;
}
__attribute__((noinline)) void fn_0070d465(X86 *RECOMP_CTX c) {
    c->r[0] = 0x104u;  /* 0070d465 MOV EAX,0x104 */
    c->eip = 0x70d46au; recomp_jump(c, 0x70d46du); return;  /* 0070d46a JMP 0x70d46d */
}
__attribute__((noinline)) void fn_0070d46c(X86 *RECOMP_CTX c) {
    {   /* 0070d46c INC EAX */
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
    c->eip = 0x70d46cu; recomp_jump(c, 0x70d46du); return;
}
__attribute__((noinline)) void fn_0070d46d(X86 *RECOMP_CTX c) {
    {   /* 0070d46d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x384u);  /* 0070d46e LEA ESI,dword ptr [ECX + 0x384] */
    {   /* 0070d474 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d475 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d476 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d47bu);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70d476u; recomp_jump(c, 0x70d47bu); return;
}
__attribute__((noinline)) void fn_0070d47b(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 0070d47b MOV byte ptr [EAX + 0x103],0x0 */
    c->r[0] = c->r[6];  /* 0070d482 MOV EAX,ESI */
    {   /* 0070d484 ADD ESP,0xc */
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
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d487 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[3] = c->r[3];  /* 0070d48a LEA EBX,dword ptr [EBX] */
    c->eip = 0x70d48au; recomp_jump(c, 0x70d490u); return;
}
__attribute__((noinline)) void fn_0070d490(X86 *RECOMP_CTX c) {
L_0070d490: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070d490 MOV CL,byte ptr [EAX] */
    {   /* 0070d492 INC EAX */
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
    {   /* 0070d493 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070d490u); }  /* 0070d495 JNE 0x70d490 */
    c->eip = 0x70d495u; recomp_jump(c, 0x70d497u); return;
}
__attribute__((noinline)) void fn_0070d497(X86 *RECOMP_CTX c) {
    {   /* 0070d497 SUB EAX,EDX */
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
    c->r[1] = 0x103u;  /* 0070d499 MOV ECX,0x103 */
    {   /* 0070d49e SUB ECX,EAX */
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
    {   /* 0070d4a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d4a1 PUSH 0xa3c344 */
        uint32_t v_ = 0xa3c344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d4a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d4a7 CALL 0x9643f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d4acu);
        recomp_call(c, 0x9643f0u);
    }
    c->eip = 0x70d4a7u; recomp_jump(c, 0x70d4acu); return;
}
__attribute__((noinline)) void fn_0070d4ac(X86 *RECOMP_CTX c) {
    {   /* 0070d4ac ADD ESP,0xc */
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
    {   /* 0070d4af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 0070d4b0 MOV byte ptr [EAX + 0x103],0x0 */
    {   /* 0070d4b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d4b8 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d4c0(X86 *RECOMP_CTX c) {
    {   /* 0070d4c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d4c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0070d4c2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0070d4c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 0070d4c7 MOV EAX,EBP */
    {   /* 0070d4c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070d4ca MOV EDI,ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d4cc LEA EDX,dword ptr [EAX + 0x1] */
    {   /* 0070d4cf XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70d4cfu; recomp_jump(c, 0x70d4d1u); return;
}
__attribute__((noinline)) void fn_0070d4d1(X86 *RECOMP_CTX c) {
L_0070d4d1: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070d4d1 MOV CL,byte ptr [EAX] */
    {   /* 0070d4d3 INC EAX */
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
    {   /* 0070d4d4 CMP CL,BL */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0070d4d1u); }  /* 0070d4d6 JNE 0x70d4d1 */
    c->eip = 0x70d4d6u; recomp_jump(c, 0x70d4d8u); return;
}
__attribute__((noinline)) void fn_0070d4d8(X86 *RECOMP_CTX c) {
    {   /* 0070d4d8 SUB EAX,EDX */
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
    {   /* 0070d4da CMP EAX,0x104 */
        uint32_t a_ = c->r[0], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70d4dfu; recomp_jump(c, 0x70d4e8u); return; }  /* 0070d4df JB 0x70d4e8 */
    c->eip = 0x70d4dfu; recomp_jump(c, 0x70d4e1u); return;
}
__attribute__((noinline)) void fn_0070d4e1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x104u;  /* 0070d4e1 MOV EAX,0x104 */
    c->eip = 0x70d4e6u; recomp_jump(c, 0x70d4e9u); return;  /* 0070d4e6 JMP 0x70d4e9 */
}
__attribute__((noinline)) void fn_0070d4e8(X86 *RECOMP_CTX c) {
    {   /* 0070d4e8 INC EAX */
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
    c->eip = 0x70d4e8u; recomp_jump(c, 0x70d4e9u); return;
}
__attribute__((noinline)) void fn_0070d4e9(X86 *RECOMP_CTX c) {
    {   /* 0070d4e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0xe0u);  /* 0070d4ea LEA ESI,dword ptr [EDI + 0xe0] */
    {   /* 0070d4f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d4f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d4f2 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d4f7u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70d4f2u; recomp_jump(c, 0x70d4f7u); return;
}
__attribute__((noinline)) void fn_0070d4f7(X86 *RECOMP_CTX c) {
    {   /* 0070d4f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[0] + 0x103u), (uint8_t)((uint8_t)c->r[3]));  /* 0070d4f8 MOV byte ptr [EAX + 0x103],BL */
    {   /* 0070d4fe CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d503u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x70d4feu; recomp_jump(c, 0x70d503u); return;
}
__attribute__((noinline)) void fn_0070d503(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1e8u));  /* 0070d503 MOV ECX,dword ptr [EDI + 0x1e8] */
    {   /* 0070d509 ADD ESP,0x10 */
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
    {   /* 0070d50c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d50d CALL 0x6f82c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d512u);
        recomp_call(c, 0x6f82c0u);
    }
    c->eip = 0x70d50du; recomp_jump(c, 0x70d512u); return;
}
__attribute__((noinline)) void fn_0070d512(X86 *RECOMP_CTX c) {
    {   /* 0070d512 PUSH 0x8000 */
        uint32_t v_ = 0x8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d517 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d518 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d519 CALL 0x70bfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d51eu);
        recomp_call(c, 0x70bfb0u);
    }
    c->eip = 0x70d519u; recomp_jump(c, 0x70d51eu); return;
}
__attribute__((noinline)) void fn_0070d51e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070d51e MOV ESI,EAX */
    {   /* 0070d520 ADD ESP,0xc */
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
    {   /* 0070d523 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x70d525u; recomp_jump(c, 0x70d555u); return; }  /* 0070d525 JE 0x70d555 */
    c->eip = 0x70d525u; recomp_jump(c, 0x70d527u); return;
}
__attribute__((noinline)) void fn_0070d527(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0070d527 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070d529 MOV ECX,ESI */
    {   /* 0070d52b CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d52eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d52bu; recomp_jump(c, 0x70d52eu); return;
}
__attribute__((noinline)) void fn_0070d52e(X86 *RECOMP_CTX c) {
    {   /* 0070d52e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d530u; recomp_jump(c, 0x70d54du); return; }  /* 0070d530 JE 0x70d54d */
    c->eip = 0x70d530u; recomp_jump(c, 0x70d532u); return;
}
__attribute__((noinline)) void fn_0070d532(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070d532 MOV EDX,dword ptr [EDI] */
    {   /* 0070d534 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070d535 MOV ECX,EDI */
    {   /* 0070d537 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d53au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d537u; recomp_jump(c, 0x70d53au); return;
}
__attribute__((noinline)) void fn_0070d53a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0070d53a MOV BL,AL */
    c->r[0] = rd32(c->r[6]);  /* 0070d53c MOV EAX,dword ptr [ESI] */
    {   /* 0070d53e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d540 MOV ECX,ESI */
    {   /* 0070d542 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70d544u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d542u; recomp_jump(c, 0x70d544u); return;
}
__attribute__((noinline)) void fn_0070d544(X86 *RECOMP_CTX c) {
    {   /* 0070d544 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d545 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d546 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0070d547 MOV AL,BL */
    {   /* 0070d549 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d54a RET 0x4 */
}
__attribute__((noinline)) void fn_0070d54d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070d54d MOV EDX,dword ptr [ESI] */
    {   /* 0070d54f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d551 MOV ECX,ESI */
    {   /* 0070d553 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70d555u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d553u; recomp_jump(c, 0x70d555u); return;
}
__attribute__((noinline)) void fn_0070d555(X86 *RECOMP_CTX c) {
    {   /* 0070d555 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x380u), (uint32_t)(0x1u));  /* 0070d557 MOV dword ptr [EDI + 0x380],0x1 */
    {   /* 0070d561 PUSH 0xa3c364 */
        uint32_t v_ = 0xa3c364u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d566 ADD EDI,0x384 */
        uint32_t a_ = c->r[7], b_ = 0x384u;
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
    {   /* 0070d56c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d56d CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d572u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70d56du; recomp_jump(c, 0x70d572u); return;
}
__attribute__((noinline)) void fn_0070d572(X86 *RECOMP_CTX c) {
    {   /* 0070d572 ADD ESP,0xc */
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
    {   /* 0070d575 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d576 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[0] + 0x103u), (uint8_t)((uint8_t)c->r[3]));  /* 0070d577 MOV byte ptr [EAX + 0x103],BL */
    {   /* 0070d57d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070d57e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d580 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d581 RET 0x4 */
}
__attribute__((noinline)) void fn_0070d590(X86 *RECOMP_CTX c) {
    {   /* 0070d590 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d592 PUSH 0x9882c8 */
        uint32_t v_ = 0x9882c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070d597 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070d59d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070d59e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070d5a5 SUB ESP,0x20 */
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
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0070d5a8 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0070d5ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d5ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d5ae MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0070d5b0 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 0070d5b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d5b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0070d5b6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070d5ba CALL 0x7a20d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d5bfu);
        recomp_call(c, 0x7a20d0u);
    }
    c->eip = 0x70d5bau; recomp_jump(c, 0x70d5bfu); return;
}
__attribute__((noinline)) void fn_0070d5bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070d5bf MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0x8u);  /* 0070d5c1 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0070d5c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d5c6 MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0070d5c8 MOV dword ptr [ESP + 0x34],0x0 */
    {   /* 0070d5d0 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d5d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d5d0u; recomp_jump(c, 0x70d5d3u); return;
}
__attribute__((noinline)) void fn_0070d5d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0070d5d3 LEA ECX,dword ptr [ESP + 0x8] */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0070d5d7 MOV BL,AL */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 0070d5d9 MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 0070d5e1 CALL 0x7a2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d5e6u);
        recomp_call(c, 0x7a2150u);
    }
    c->eip = 0x70d5e1u; recomp_jump(c, 0x70d5e6u); return;
}
__attribute__((noinline)) void fn_0070d5e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0070d5e6 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0070d5ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0070d5eb MOV AL,BL */
    {   /* 0070d5ed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070d5ee MOV dword ptr FS:[0x0],ECX */
    {   /* 0070d5f5 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d5f8 RET 0x8 */
}
__attribute__((noinline)) void fn_0070d600(X86 *RECOMP_CTX c) {
    {   /* 0070d600 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d601 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0070d602 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32(c->r[7]);  /* 0070d606 MOV EAX,dword ptr [EDI] */
    c->r[6] = c->r[1];  /* 0070d608 MOV ESI,ECX */
    c->r[1] = c->r[7];  /* 0070d60a MOV ECX,EDI */
    {   /* 0070d60c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d60fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d60cu; recomp_jump(c, 0x70d60fu); return;
}
__attribute__((noinline)) void fn_0070d60f(X86 *RECOMP_CTX c) {
    {   /* 0070d60f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d611u; recomp_jump(c, 0x70d622u); return; }  /* 0070d611 JNE 0x70d622 */
    c->eip = 0x70d611u; recomp_jump(c, 0x70d613u); return;
}
__attribute__((noinline)) void fn_0070d613(X86 *RECOMP_CTX c) {
    {   /* 0070d613 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x21cu), (uint32_t)(0x0u));  /* 0070d614 MOV dword ptr [ESI + 0x21c],0x0 */
    {   /* 0070d61e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d61f RET 0x4 */
}
__attribute__((noinline)) void fn_0070d622(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070d622 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070d624 MOV ECX,ESI */
    wr32((c->r[6] + 0x21cu), (uint32_t)(c->r[7]));  /* 0070d626 MOV dword ptr [ESI + 0x21c],EDI */
    {   /* 0070d62c CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x70d62fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d62cu; recomp_jump(c, 0x70d62fu); return;
}
__attribute__((noinline)) void fn_0070d62f(X86 *RECOMP_CTX c) {
    {   /* 0070d62f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x21cu), (uint32_t)(0x0u));  /* 0070d630 MOV dword ptr [ESI + 0x21c],0x0 */
    {   /* 0070d63a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d63b RET 0x4 */
}
__attribute__((noinline)) void fn_0070d640(X86 *RECOMP_CTX c) {
    {   /* 0070d640 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070d641 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070d645 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0070d646 MOV EAX,EBX */
    {   /* 0070d648 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070d649 MOV EDI,ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d64b LEA EDX,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0070d64e MOV EDI,EDI */
    c->eip = 0x70d64eu; recomp_jump(c, 0x70d650u); return;
}
__attribute__((noinline)) void fn_0070d650(X86 *RECOMP_CTX c) {
L_0070d650: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070d650 MOV CL,byte ptr [EAX] */
    {   /* 0070d652 INC EAX */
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
    {   /* 0070d653 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070d650u); }  /* 0070d655 JNE 0x70d650 */
    c->eip = 0x70d655u; recomp_jump(c, 0x70d657u); return;
}
__attribute__((noinline)) void fn_0070d657(X86 *RECOMP_CTX c) {
    {   /* 0070d657 SUB EAX,EDX */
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
    {   /* 0070d659 CMP EAX,0x104 */
        uint32_t a_ = c->r[0], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70d65eu; recomp_jump(c, 0x70d667u); return; }  /* 0070d65e JB 0x70d667 */
    c->eip = 0x70d65eu; recomp_jump(c, 0x70d660u); return;
}
__attribute__((noinline)) void fn_0070d660(X86 *RECOMP_CTX c) {
    c->r[0] = 0x104u;  /* 0070d660 MOV EAX,0x104 */
    c->eip = 0x70d665u; recomp_jump(c, 0x70d668u); return;  /* 0070d665 JMP 0x70d668 */
}
__attribute__((noinline)) void fn_0070d667(X86 *RECOMP_CTX c) {
    {   /* 0070d667 INC EAX */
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
    c->eip = 0x70d667u; recomp_jump(c, 0x70d668u); return;
}
__attribute__((noinline)) void fn_0070d668(X86 *RECOMP_CTX c) {
    {   /* 0070d668 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0xe0u);  /* 0070d669 LEA ESI,dword ptr [EDI + 0xe0] */
    {   /* 0070d66f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d670 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d671 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d676u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70d671u; recomp_jump(c, 0x70d676u); return;
}
__attribute__((noinline)) void fn_0070d676(X86 *RECOMP_CTX c) {
    {   /* 0070d676 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 0070d677 MOV byte ptr [EAX + 0x103],0x0 */
    {   /* 0070d67e CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d683u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x70d67eu; recomp_jump(c, 0x70d683u); return;
}
__attribute__((noinline)) void fn_0070d683(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1e8u));  /* 0070d683 MOV ECX,dword ptr [EDI + 0x1e8] */
    {   /* 0070d689 ADD ESP,0x10 */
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
    {   /* 0070d68c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d68d CALL 0x6f82c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d692u);
        recomp_call(c, 0x6f82c0u);
    }
    c->eip = 0x70d68du; recomp_jump(c, 0x70d692u); return;
}
__attribute__((noinline)) void fn_0070d692(X86 *RECOMP_CTX c) {
    {   /* 0070d692 PUSH 0x8000 */
        uint32_t v_ = 0x8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d697 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d699 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d69a CALL 0x70bfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d69fu);
        recomp_call(c, 0x70bfb0u);
    }
    c->eip = 0x70d69au; recomp_jump(c, 0x70d69fu); return;
}
__attribute__((noinline)) void fn_0070d69f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070d69f MOV ESI,EAX */
    {   /* 0070d6a1 ADD ESP,0xc */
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
    {   /* 0070d6a4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d6a6u; recomp_jump(c, 0x70d6d5u); return; }  /* 0070d6a6 JE 0x70d6d5 */
    c->eip = 0x70d6a6u; recomp_jump(c, 0x70d6a8u); return;
}
__attribute__((noinline)) void fn_0070d6a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0070d6a8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070d6aa MOV ECX,ESI */
    {   /* 0070d6ac CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d6afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d6acu; recomp_jump(c, 0x70d6afu); return;
}
__attribute__((noinline)) void fn_0070d6af(X86 *RECOMP_CTX c) {
    {   /* 0070d6af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d6b1u; recomp_jump(c, 0x70d6cdu); return; }  /* 0070d6b1 JE 0x70d6cd */
    c->eip = 0x70d6b1u; recomp_jump(c, 0x70d6b3u); return;
}
__attribute__((noinline)) void fn_0070d6b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070d6b3 MOV EDX,dword ptr [EDI] */
    {   /* 0070d6b5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070d6b6 MOV ECX,EDI */
    {   /* 0070d6b8 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d6bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d6b8u; recomp_jump(c, 0x70d6bbu); return;
}
__attribute__((noinline)) void fn_0070d6bb(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0070d6bb MOV BL,AL */
    c->r[0] = rd32(c->r[6]);  /* 0070d6bd MOV EAX,dword ptr [ESI] */
    {   /* 0070d6bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d6c1 MOV ECX,ESI */
    {   /* 0070d6c3 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70d6c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d6c3u; recomp_jump(c, 0x70d6c5u); return;
}
__attribute__((noinline)) void fn_0070d6c5(X86 *RECOMP_CTX c) {
    {   /* 0070d6c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d6c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0070d6c7 MOV AL,BL */
    {   /* 0070d6c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d6ca RET 0x4 */
}
__attribute__((noinline)) void fn_0070d6cd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070d6cd MOV EDX,dword ptr [ESI] */
    {   /* 0070d6cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d6d1 MOV ECX,ESI */
    {   /* 0070d6d3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70d6d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d6d3u; recomp_jump(c, 0x70d6d5u); return;
}
__attribute__((noinline)) void fn_0070d6d5(X86 *RECOMP_CTX c) {
    {   /* 0070d6d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d6d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d6d7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d6d9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d6da RET 0x4 */
}
__attribute__((noinline)) void fn_0070d6e0(X86 *RECOMP_CTX c) {
    {   /* 0070d6e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d6e2 PUSH 0x9882c8 */
        uint32_t v_ = 0x9882c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070d6e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070d6ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070d6ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0070d6f5 SUB ESP,0x20 */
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
    {   /* 0070d6f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d6f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d6fa MOV ESI,ECX */
    c->r[1] = (c->r[4] + 0x8u);  /* 0070d6fc LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0070d700 CALL 0x7a2110 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d705u);
        recomp_call(c, 0x7a2110u);
    }
    c->eip = 0x70d700u; recomp_jump(c, 0x70d705u); return;
}
__attribute__((noinline)) void fn_0070d705(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0070d705 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x8u);  /* 0070d707 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0070d70b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d70c MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0070d70e MOV dword ptr [ESP + 0x34],0x0 */
    {   /* 0070d716 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d719u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d716u; recomp_jump(c, 0x70d719u); return;
}
__attribute__((noinline)) void fn_0070d719(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0070d719 MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0070d71d MOV BL,AL */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070d71f MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[4] + 0x8u);  /* 0070d723 LEA ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0070d727 MOV dword ptr [EDX],EAX */
    {   /* 0070d729 CALL 0x7a2260 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d72eu);
        recomp_call(c, 0x7a2260u);
    }
    c->eip = 0x70d729u; recomp_jump(c, 0x70d72eu); return;
}
__attribute__((noinline)) void fn_0070d72e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0070d72e MOV ECX,dword ptr [ESP + 0x38] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0070d732 MOV dword ptr [ECX],EAX */
    c->r[1] = (c->r[4] + 0x8u);  /* 0070d734 LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 0070d738 MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 0070d740 CALL 0x7a2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d745u);
        recomp_call(c, 0x7a2150u);
    }
    c->eip = 0x70d740u; recomp_jump(c, 0x70d745u); return;
}
__attribute__((noinline)) void fn_0070d745(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0070d745 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0070d749 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0070d74a MOV AL,BL */
    {   /* 0070d74c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070d74d MOV dword ptr FS:[0x0],ECX */
    {   /* 0070d754 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d757 RET 0x8 */
}
__attribute__((noinline)) void fn_0070d760(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070d760 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0070d764 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d765 MOV ESI,ECX */
    c->r[2] = rd32(c->r[6]);  /* 0070d767 MOV EDX,dword ptr [ESI] */
    wr32((c->r[6] + 0x220u), (uint32_t)(c->r[0]));  /* 0070d769 MOV dword ptr [ESI + 0x220],EAX */
    {   /* 0070d76f CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d772u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d76fu; recomp_jump(c, 0x70d772u); return;
}
__attribute__((noinline)) void fn_0070d772(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x220u), (uint32_t)(0x0u));  /* 0070d772 MOV dword ptr [ESI + 0x220],0x0 */
    {   /* 0070d77c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d77d RET 0x4 */
}
__attribute__((noinline)) void fn_0070d780(X86 *RECOMP_CTX c) {
    {   /* 0070d780 SUB ESP,0x10 */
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
    {   /* 0070d783 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0070d784 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[6];  /* 0070d788 MOV EAX,ESI */
    {   /* 0070d78a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d78b LEA EDX,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0070d78e MOV EDI,EDI */
    c->eip = 0x70d78eu; recomp_jump(c, 0x70d790u); return;
}
__attribute__((noinline)) void fn_0070d790(X86 *RECOMP_CTX c) {
L_0070d790: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070d790 MOV CL,byte ptr [EAX] */
    {   /* 0070d792 INC EAX */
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
    {   /* 0070d793 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070d790u); }  /* 0070d795 JNE 0x70d790 */
    c->eip = 0x70d795u; recomp_jump(c, 0x70d797u); return;
}
__attribute__((noinline)) void fn_0070d797(X86 *RECOMP_CTX c) {
    {   /* 0070d797 SUB EAX,EDX */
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
    {   /* 0070d799 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70d79cu; recomp_jump(c, 0x70d7a5u); return; }  /* 0070d79c JB 0x70d7a5 */
    c->eip = 0x70d79cu; recomp_jump(c, 0x70d79eu); return;
}
__attribute__((noinline)) void fn_0070d79e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x10u;  /* 0070d79e MOV EAX,0x10 */
    c->eip = 0x70d7a3u; recomp_jump(c, 0x70d7a6u); return;  /* 0070d7a3 JMP 0x70d7a6 */
}
__attribute__((noinline)) void fn_0070d7a5(X86 *RECOMP_CTX c) {
    {   /* 0070d7a5 INC EAX */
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
    c->eip = 0x70d7a5u; recomp_jump(c, 0x70d7a6u); return;
}
__attribute__((noinline)) void fn_0070d7a6(X86 *RECOMP_CTX c) {
    {   /* 0070d7a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 0070d7a7 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0070d7ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d7ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d7ad CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d7b2u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70d7adu; recomp_jump(c, 0x70d7b2u); return;
}
__attribute__((noinline)) void fn_0070d7b2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0070d7b2 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070d7b6 PUSH 0xa0dae4 */
        uint32_t v_ = 0xa0dae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d7bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[0] + 0xfu), (uint8_t)(0x0u));  /* 0070d7bc MOV byte ptr [EAX + 0xf],0x0 */
    c->r[6] = 0x18u;  /* 0070d7c0 MOV ESI,0x18 */
    {   /* 0070d7c5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d7c7 CALL 0x9648b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d7ccu);
        recomp_call(c, 0x9648b9u);
    }
    c->eip = 0x70d7c7u; recomp_jump(c, 0x70d7ccu); return;
}
__attribute__((noinline)) void fn_0070d7cc(X86 *RECOMP_CTX c) {
    {   /* 0070d7cc ADD ESP,0x14 */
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
    {   /* 0070d7cf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d7d1u; recomp_jump(c, 0x70d7f5u); return; }  /* 0070d7d1 JE 0x70d7f5 */
    c->eip = 0x70d7d1u; recomp_jump(c, 0x70d7d3u); return;
}
__attribute__((noinline)) void fn_0070d7d3(X86 *RECOMP_CTX c) {
    {   /* 0070d7d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d7d4 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x70d7d9u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x70d7d4u; recomp_jump(c, 0x70d7d9u); return;
}
__attribute__((noinline)) void fn_0070d7d9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070d7d9 MOV ECX,ESI */
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0070d7db SHL EAX,CL */
    {   /* 0070d7dd PUSH 0xa0dae4 */
        uint32_t v_ = 0xa0dae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d7e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d7e4 SUB ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 0070d7e7 OR EDI,EAX */
        uint32_t r_ = (c->r[7] | c->r[0]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d7e9 CALL 0x9648b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d7eeu);
        recomp_call(c, 0x9648b9u);
    }
    c->eip = 0x70d7e9u; recomp_jump(c, 0x70d7eeu); return;
}
__attribute__((noinline)) void fn_0070d7ee(X86 *RECOMP_CTX c) {
    {   /* 0070d7ee ADD ESP,0xc */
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
    {   /* 0070d7f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d7f3u; recomp_jump(c, 0x70d7d3u); return; }  /* 0070d7f3 JNE 0x70d7d3 */
    c->eip = 0x70d7f3u; recomp_jump(c, 0x70d7f5u); return;
}
__attribute__((noinline)) void fn_0070d7f5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0070d7f5 MOV EAX,EDI */
    {   /* 0070d7f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d7f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d7f9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d7fc RET */
}
__attribute__((noinline)) void fn_0070d820(X86 *RECOMP_CTX c) {
    {   /* 0070d820 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0070d821 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0070d825 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d826 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070d827 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0070d829 MOV EAX,dword ptr [ESI] */
    {   /* 0070d82b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d82c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d82fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d82cu; recomp_jump(c, 0x70d82fu); return;
}
__attribute__((noinline)) void fn_0070d82f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0070d82f MOV ECX,dword ptr [ESI + 0x8] */
    c->r[7] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070d832 MOV EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 0070d835 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d837u; recomp_jump(c, 0x70d856u); return; }  /* 0070d837 JE 0x70d856 */
    c->eip = 0x70d837u; recomp_jump(c, 0x70d839u); return;
}
__attribute__((noinline)) void fn_0070d839(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0070d839 LEA ESP,dword ptr [ESP] */
    c->eip = 0x70d839u; recomp_jump(c, 0x70d840u); return;
}
__attribute__((noinline)) void fn_0070d840(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0070d840 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0070d843 MOV EDX,dword ptr [ESI] */
    {   /* 0070d845 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d846 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070d847 MOV ECX,ESI */
    {   /* 0070d849 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70d84cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70d849u; recomp_jump(c, 0x70d84cu); return;
}
__attribute__((noinline)) void fn_0070d84c(X86 *RECOMP_CTX c) {
    {   /* 0070d84c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d84eu; recomp_jump(c, 0x70d85eu); return; }  /* 0070d84e JNE 0x70d85e */
    c->eip = 0x70d84eu; recomp_jump(c, 0x70d850u); return;
}
__attribute__((noinline)) void fn_0070d850(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0070d850 MOV EDI,dword ptr [EDI] */
    {   /* 0070d852 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d854u; recomp_jump(c, 0x70d840u); return; }  /* 0070d854 JNE 0x70d840 */
    c->eip = 0x70d854u; recomp_jump(c, 0x70d856u); return;
}
__attribute__((noinline)) void fn_0070d856(X86 *RECOMP_CTX c) {
    {   /* 0070d856 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d857 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070d858 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070d85a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d85b RET 0x8 */
}
__attribute__((noinline)) void fn_0070d85e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x8u))) & 0xffffu);  /* 0070d85e MOV CX,word ptr [EDI + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0070d862 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0070d866 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070d867 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr16(c->r[2], (uint16_t)((uint16_t)c->r[1]));  /* 0070d868 MOV word ptr [EDX],CX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070d86b MOV AL,0x1 */
    {   /* 0070d86d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d86e RET 0x8 */
}
__attribute__((noinline)) void fn_0070d8e0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0xau)));  /* 0070d8e0 MOVZX EDX,word ptr [ECX + 0xa] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070d8e4 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0070d8e8 CMP EAX,EDX */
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
    {   /* 0070d8ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_cf) { c->eip = 0x70d8ebu; recomp_jump(c, 0x70d90du); return; }  /* 0070d8eb JB 0x70d90d */
    c->eip = 0x70d8ebu; recomp_jump(c, 0x70d8edu); return;
}
__attribute__((noinline)) void fn_0070d8ed(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d8ed LEA EDX,dword ptr [EAX + 0x1] */
    wr16((c->r[1] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 0070d8f0 MOV word ptr [ECX + 0xa],DX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0070d8f4 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0070d8f8 CMP dword ptr [EDX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x70d8fbu; recomp_jump(c, 0x70d93au); return; }  /* 0070d8fb JE 0x70d93a */
    c->eip = 0x70d8fbu; recomp_jump(c, 0x70d8fdu); return;
}
__attribute__((noinline)) void fn_0070d8fd(X86 *RECOMP_CTX c) {
    {   /* 0070d8fd INC word ptr [ECX + 0xc] */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0070d901 MOV ECX,dword ptr [ECX + 0x4] */
    c->r[2] = rd32(c->r[2]);  /* 0070d904 MOV EDX,dword ptr [EDX] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0070d906 MOV dword ptr [ECX + EAX*0x4],EDX */
    {   /* 0070d909 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d90a RET 0x8 */
}
__attribute__((noinline)) void fn_0070d90d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0070d90d MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0070d911 CMP dword ptr [EDX],0x0 */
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
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0070d914 MOV ESI,dword ptr [ECX + 0x4] */
    {   /* 0070d917 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + c->r[0] * 4u));  /* 0070d918 MOV EDI,dword ptr [ESI + EAX*0x4] */
    if (c->eflags_zf) { c->eip = 0x70d91bu; recomp_jump(c, 0x70d931u); return; }  /* 0070d91b JE 0x70d931 */
    c->eip = 0x70d91bu; recomp_jump(c, 0x70d91du); return;
}
__attribute__((noinline)) void fn_0070d91d(X86 *RECOMP_CTX c) {
    {   /* 0070d91d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d91fu; recomp_jump(c, 0x70d939u); return; }  /* 0070d91f JNE 0x70d939 */
    c->eip = 0x70d91fu; recomp_jump(c, 0x70d921u); return;
}
__attribute__((noinline)) void fn_0070d921(X86 *RECOMP_CTX c) {
    {   /* 0070d921 INC word ptr [ECX + 0xc] */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    c->r[2] = rd32(c->r[2]);  /* 0070d925 MOV EDX,dword ptr [EDX] */
    c->r[1] = c->r[6];  /* 0070d927 MOV ECX,ESI */
    {   /* 0070d929 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0070d92a MOV dword ptr [ECX + EAX*0x4],EDX */
    {   /* 0070d92d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d92e RET 0x8 */
}
__attribute__((noinline)) void fn_0070d931(X86 *RECOMP_CTX c) {
    {   /* 0070d931 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70d933u; recomp_jump(c, 0x70d939u); return; }  /* 0070d933 JE 0x70d939 */
    c->eip = 0x70d933u; recomp_jump(c, 0x70d935u); return;
}
__attribute__((noinline)) void fn_0070d935(X86 *RECOMP_CTX c) {
    {   /* 0070d935 DEC word ptr [ECX + 0xc] */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    c->eip = 0x70d935u; recomp_jump(c, 0x70d939u); return;
}
__attribute__((noinline)) void fn_0070d939(X86 *RECOMP_CTX c) {
    {   /* 0070d939 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x70d939u; recomp_jump(c, 0x70d93au); return;
}
__attribute__((noinline)) void fn_0070d93a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0070d93a MOV ECX,dword ptr [ECX + 0x4] */
    c->r[2] = rd32(c->r[2]);  /* 0070d93d MOV EDX,dword ptr [EDX] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0070d93f MOV dword ptr [ECX + EAX*0x4],EDX */
    {   /* 0070d942 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070d943 RET 0x8 */
}
__attribute__((noinline)) void fn_0070d970(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x230u));  /* 0070d970 MOV EAX,dword ptr [ECX + 0x230] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d976 LEA EDX,dword ptr [EAX + 0x1] */
    wr32((c->r[1] + 0x230u), (uint32_t)(c->r[2]));  /* 0070d979 MOV dword ptr [ECX + 0x230],EDX */
    c->r[2] = rd32((c->r[1] + 0x224u));  /* 0070d97f MOV EDX,dword ptr [ECX + 0x224] */
    c->r[0] = rd32((c->r[2] + c->r[0] * 4u));  /* 0070d985 MOV EAX,dword ptr [EDX + EAX*0x4] */
    {   /* 0070d988 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x70d98bu; recomp_jump(c, 0x70d990u); return; }  /* 0070d98b JNE 0x70d990 */
    c->eip = 0x70d98bu; recomp_jump(c, 0x70d98du); return;
}
__attribute__((noinline)) void fn_0070d98d(X86 *RECOMP_CTX c) {
    {   /* 0070d98d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d98f RET */
}
__attribute__((noinline)) void fn_0070d990(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x1f0u));  /* 0070d990 MOV ECX,dword ptr [ECX + 0x1f0] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070d996 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d999 RET */
}
__attribute__((noinline)) void fn_0070d9a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x240u));  /* 0070d9a0 MOV EAX,dword ptr [ECX + 0x240] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070d9a6 LEA EDX,dword ptr [EAX + 0x1] */
    wr32((c->r[1] + 0x240u), (uint32_t)(c->r[2]));  /* 0070d9a9 MOV dword ptr [ECX + 0x240],EDX */
    c->r[1] = rd32((c->r[1] + 0x234u));  /* 0070d9af MOV ECX,dword ptr [ECX + 0x234] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070d9b5 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070d9b8 RET */
}
__attribute__((noinline)) void fn_0070d9c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070d9c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0070d9c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70d9c6u; recomp_jump(c, 0x70d9ceu); return; }  /* 0070d9c6 JNE 0x70d9ce */
    c->eip = 0x70d9c6u; recomp_jump(c, 0x70d9c8u); return;
}
__attribute__((noinline)) void fn_0070d9c8(X86 *RECOMP_CTX c) {
    {   /* 0070d9c8 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d9cb RET 0x4 */
}
__attribute__((noinline)) void fn_0070d9ce(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x4u);  /* 0070d9ce LEA EDX,dword ptr [ESP + 0x4] */
    {   /* 0070d9d2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d9d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d9d4 ADD ECX,0x244 */
        uint32_t a_ = c->r[1], b_ = 0x244u;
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
    wr32((c->r[4] + 0xcu), (uint32_t)(0xffffffffu));  /* 0070d9da MOV dword ptr [ESP + 0xc],0xffffffff */
    {   /* 0070d9e2 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70d9e7u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x70d9e2u; recomp_jump(c, 0x70d9e7u); return;
}
__attribute__((noinline)) void fn_0070d9e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070d9e7 MOV EAX,dword ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070d9eb RET 0x4 */
}
__attribute__((noinline)) void fn_0070d9f0(X86 *RECOMP_CTX c) {
    {   /* 0070d9f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0070d9f1 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[4];  /* 0070d9f5 LEA EAX,dword ptr [ESP] */
    {   /* 0070d9f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070d9f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb48580u);  /* 0070d9fa MOV ECX,dword ptr [0xb48580] */
    {   /* 0070da00 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70da05u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x70da00u; recomp_jump(c, 0x70da05u); return;
}
__attribute__((noinline)) void fn_0070da05(X86 *RECOMP_CTX c) {
    {   /* 0070da05 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70da07u; recomp_jump(c, 0x70da0du); return; }  /* 0070da07 JNE 0x70da0d */
    c->eip = 0x70da07u; recomp_jump(c, 0x70da09u); return;
}
__attribute__((noinline)) void fn_0070da09(X86 *RECOMP_CTX c) {
    {   /* 0070da09 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070da0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070da0c RET */
}
__attribute__((noinline)) void fn_0070da0d(X86 *RECOMP_CTX c) {
    {   /* 0070da0d CALL dword ptr [ESP] */
        uint32_t t_ = rd32(c->r[4]);
        c->r[4] -= 4; wr32(c->r[4], 0x70da10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70da0du; recomp_jump(c, 0x70da10u); return;
}
__attribute__((noinline)) void fn_0070da10(X86 *RECOMP_CTX c) {
    {   /* 0070da10 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070da11 RET */
}
__attribute__((noinline)) void fn_0070da20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xccu));  /* 0070da20 MOV EAX,dword ptr [ECX + 0xcc] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0070da26 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0070da2a MOV EAX,dword ptr [EAX + ECX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070da2d RET 0x4 */
}
__attribute__((noinline)) void fn_0070da30(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0xd2u)));  /* 0070da30 MOVZX EDX,word ptr [ECX + 0xd2] */
    {   /* 0070da37 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070da38 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070da3a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70da3cu; recomp_jump(c, 0x70da54u); return; }  /* 0070da3c JBE 0x70da54 */
    c->eip = 0x70da3cu; recomp_jump(c, 0x70da3eu); return;
}
__attribute__((noinline)) void fn_0070da3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xccu));  /* 0070da3e MOV ECX,dword ptr [ECX + 0xcc] */
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0070da44 MOV ESI,dword ptr [ESP + 0x8] */
    c->eip = 0x70da44u; recomp_jump(c, 0x70da48u); return;
}
__attribute__((noinline)) void fn_0070da48(X86 *RECOMP_CTX c) {
    {   /* 0070da48 CMP ESI,dword ptr [ECX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70da4au; recomp_jump(c, 0x70da56u); return; }  /* 0070da4a JE 0x70da56 */
    c->eip = 0x70da4au; recomp_jump(c, 0x70da4cu); return;
}
__attribute__((noinline)) void fn_0070da4c(X86 *RECOMP_CTX c) {
    {   /* 0070da4c INC EAX */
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
    {   /* 0070da4d ADD ECX,0x4 */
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
    {   /* 0070da50 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x70da52u; recomp_jump(c, 0x70da48u); return; }  /* 0070da52 JB 0x70da48 */
    c->eip = 0x70da52u; recomp_jump(c, 0x70da54u); return;
}
__attribute__((noinline)) void fn_0070da54(X86 *RECOMP_CTX c) {
    {   /* 0070da54 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70da54u; recomp_jump(c, 0x70da56u); return;
}
__attribute__((noinline)) void fn_0070da56(X86 *RECOMP_CTX c) {
    {   /* 0070da56 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070da57 RET 0x4 */
}
__attribute__((noinline)) void fn_0070da60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070da60 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0070da64 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0070da68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070da69 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb48580u);  /* 0070da6a MOV ECX,dword ptr [0xb48580] */
    {   /* 0070da70 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x70da75u);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x70da70u; recomp_jump(c, 0x70da75u); return;
}
__attribute__((noinline)) void fn_0070da75(X86 *RECOMP_CTX c) {
    {   /* 0070da75 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070da77 RET */
}
__attribute__((noinline)) void fn_0070da80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070da80 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32(0xb48580u);  /* 0070da84 MOV ECX,dword ptr [0xb48580] */
    {   /* 0070da8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070da8b CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70da90u);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x70da8bu; recomp_jump(c, 0x70da90u); return;
}
__attribute__((noinline)) void fn_0070da90(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070da90 RET */
}
__attribute__((noinline)) void fn_0070db10(X86 *RECOMP_CTX c) {
    {   /* 0070db10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0070db11 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0070db13 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0070db17 MOV EDX,dword ptr [ECX] */
    {   /* 0070db19 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[1] + 0x100u))) & 0xffffu);  /* 0070db1b MOV AX,word ptr [ECX + 0x100] */
    {   /* 0070db22 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070db23 AND EAX,0xffef */
        uint32_t r_ = (c->r[0] & 0xffefu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070db28 OR EAX,0xe */
        uint32_t r_ = (c->r[0] | 0xeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[1] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 0070db2b MOV word ptr [ECX + 0x100],AX */
    {   /* 0070db32 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70db35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70db32u; recomp_jump(c, 0x70db35u); return;
}
__attribute__((noinline)) void fn_0070db35(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070db35 MOV EDI,EAX */
    {   /* 0070db37 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70db39u; recomp_jump(c, 0x70db6fu); return; }  /* 0070db39 JE 0x70db6f */
    c->eip = 0x70db39u; recomp_jump(c, 0x70db3bu); return;
}
__attribute__((noinline)) void fn_0070db3b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 0070db3b MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 0070db42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070db43 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070db45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70db47u; recomp_jump(c, 0x70db6eu); return; }  /* 0070db47 JBE 0x70db6e */
    c->eip = 0x70db47u; recomp_jump(c, 0x70db49u); return;
}
__attribute__((noinline)) void fn_0070db49(X86 *RECOMP_CTX c) {
    {   /* 0070db49 CMP EAX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70db4bu; recomp_jump(c, 0x70db62u); return; }  /* 0070db4b JBE 0x70db62 */
    c->eip = 0x70db4bu; recomp_jump(c, 0x70db4du); return;
}
__attribute__((noinline)) void fn_0070db4d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x204u));  /* 0070db4d MOV EAX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 0070db53 MOV EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 0070db56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70db58u; recomp_jump(c, 0x70db62u); return; }  /* 0070db58 JE 0x70db62 */
    c->eip = 0x70db58u; recomp_jump(c, 0x70db5au); return;
}
__attribute__((noinline)) void fn_0070db5a(X86 *RECOMP_CTX c) {
    {   /* 0070db5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070db5b MOV ECX,EBX */
    {   /* 0070db5d CALL 0x70db10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70db62u);
        recomp_call(c, 0x70db10u);
    }
    c->eip = 0x70db5du; recomp_jump(c, 0x70db62u); return;
}
__attribute__((noinline)) void fn_0070db62(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 0070db62 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 0070db69 INC ESI */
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
    {   /* 0070db6a CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x70db6cu; recomp_jump(c, 0x70db4du); return; }  /* 0070db6c JA 0x70db4d */
    c->eip = 0x70db6cu; recomp_jump(c, 0x70db6eu); return;
}
__attribute__((noinline)) void fn_0070db6e(X86 *RECOMP_CTX c) {
    {   /* 0070db6e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70db6eu; recomp_jump(c, 0x70db6fu); return;
}
__attribute__((noinline)) void fn_0070db6f(X86 *RECOMP_CTX c) {
    {   /* 0070db6f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070db70 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070db71 RET 0x4 */
}
__attribute__((noinline)) void fn_0070db80(X86 *RECOMP_CTX c) {
    {   /* 0070db80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070db81 MOV EDI,ECX */
    {   /* 0070db83 CMP dword ptr [EDI + 0xd8],0x401000c */
        uint32_t ad_ = (c->r[7] + 0xd8u);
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
    if (!c->eflags_cf) { c->eip = 0x70db8du; recomp_jump(c, 0x70dbe7u); return; }  /* 0070db8d JAE 0x70dbe7 */
    c->eip = 0x70db8du; recomp_jump(c, 0x70db8fu); return;
}
__attribute__((noinline)) void fn_0070db8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1f8u));  /* 0070db8f MOV EAX,dword ptr [EDI + 0x1f8] */
    {   /* 0070db95 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070db96 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070db98 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70db9au; recomp_jump(c, 0x70dbe6u); return; }  /* 0070db9a JBE 0x70dbe6 */
    c->eip = 0x70db9au; recomp_jump(c, 0x70db9cu); return;
}
__attribute__((noinline)) void fn_0070db9c(X86 *RECOMP_CTX c) {
    {   /* 0070db9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 0070db9d LEA ECX,dword ptr [ECX] */
    c->eip = 0x70db9du; recomp_jump(c, 0x70dba0u); return;
}
__attribute__((noinline)) void fn_0070dba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1f0u));  /* 0070dba0 MOV EAX,dword ptr [EDI + 0x1f0] */
    c->r[6] = rd32((c->r[0] + c->r[3] * 4u));  /* 0070dba6 MOV ESI,dword ptr [EAX + EBX*0x4] */
    {   /* 0070dba9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dbabu; recomp_jump(c, 0x70dbdau); return; }  /* 0070dbab JE 0x70dbda */
    c->eip = 0x70dbabu; recomp_jump(c, 0x70dbadu); return;
}
__attribute__((noinline)) void fn_0070dbad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070dbad MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070dbaf MOV ECX,ESI */
    {   /* 0070dbb1 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70dbb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dbb1u; recomp_jump(c, 0x70dbb4u); return;
}
__attribute__((noinline)) void fn_0070dbb4(X86 *RECOMP_CTX c) {
    {   /* 0070dbb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dbb6u; recomp_jump(c, 0x70dbdau); return; }  /* 0070dbb6 JE 0x70dbda */
    c->eip = 0x70dbb6u; recomp_jump(c, 0x70dbb8u); return;
}
__attribute__((noinline)) void fn_0070dbb8(X86 *RECOMP_CTX c) {
    {   /* 0070dbb8 CMP EAX,0xb48380 */
        uint32_t a_ = c->r[0], b_ = 0xb48380u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dbbdu; recomp_jump(c, 0x70dbc8u); return; }  /* 0070dbbd JE 0x70dbc8 */
    c->eip = 0x70dbbdu; recomp_jump(c, 0x70dbbfu); return;
}
__attribute__((noinline)) void fn_0070dbbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0070dbbf MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0070dbc2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70dbc4u; recomp_jump(c, 0x70dbb8u); return; }  /* 0070dbc4 JNE 0x70dbb8 */
    c->eip = 0x70dbc4u; recomp_jump(c, 0x70dbc6u); return;
}
__attribute__((noinline)) void fn_0070dbc6(X86 *RECOMP_CTX c) {
    c->eip = 0x70dbc6u; recomp_jump(c, 0x70dbdau); return;  /* 0070dbc6 JMP 0x70dbda */
}
__attribute__((noinline)) void fn_0070dbc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x104u));  /* 0070dbc8 MOV EAX,dword ptr [ESI + 0x104] */
    {   /* 0070dbce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70dbd0u; recomp_jump(c, 0x70dbdau); return; }  /* 0070dbd0 JNE 0x70dbda */
    c->eip = 0x70dbd0u; recomp_jump(c, 0x70dbd2u); return;
}
__attribute__((noinline)) void fn_0070dbd2(X86 *RECOMP_CTX c) {
    {   /* 0070dbd2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070dbd3 MOV ECX,EDI */
    {   /* 0070dbd5 CALL 0x70db10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70dbdau);
        recomp_call(c, 0x70db10u);
    }
    c->eip = 0x70dbd5u; recomp_jump(c, 0x70dbdau); return;
}
__attribute__((noinline)) void fn_0070dbda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1f8u));  /* 0070dbda MOV EAX,dword ptr [EDI + 0x1f8] */
    {   /* 0070dbe0 INC EBX */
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
    {   /* 0070dbe1 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70dbe3u; recomp_jump(c, 0x70dba0u); return; }  /* 0070dbe3 JB 0x70dba0 */
    c->eip = 0x70dbe3u; recomp_jump(c, 0x70dbe5u); return;
}
__attribute__((noinline)) void fn_0070dbe5(X86 *RECOMP_CTX c) {
    {   /* 0070dbe5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70dbe5u; recomp_jump(c, 0x70dbe6u); return;
}
__attribute__((noinline)) void fn_0070dbe6(X86 *RECOMP_CTX c) {
    {   /* 0070dbe6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x70dbe6u; recomp_jump(c, 0x70dbe7u); return;
}
__attribute__((noinline)) void fn_0070dbe7(X86 *RECOMP_CTX c) {
    {   /* 0070dbe7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070dbe8 RET */
}
__attribute__((noinline)) void fn_0070dbf0(X86 *RECOMP_CTX c) {
    {   /* 0070dbf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070dbf1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x210u));  /* 0070dbf3 MOV EAX,dword ptr [ESI + 0x210] */
    {   /* 0070dbf9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dbfa XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070dbfc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70dbfeu; recomp_jump(c, 0x70dc1au); return; }  /* 0070dbfe JBE 0x70dc1a */
    c->eip = 0x70dbfeu; recomp_jump(c, 0x70dc00u); return;
}
__attribute__((noinline)) void fn_0070dc00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 0070dc00 MOV EAX,dword ptr [ESI + 0x208] */
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 0070dc06 MOV ECX,dword ptr [EAX + EDI*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070dc09 MOV EDX,dword ptr [ECX] */
    {   /* 0070dc0b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dc0c CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x70dc0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dc0cu; recomp_jump(c, 0x70dc0fu); return;
}
__attribute__((noinline)) void fn_0070dc0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x210u));  /* 0070dc0f MOV EAX,dword ptr [ESI + 0x210] */
    {   /* 0070dc15 INC EDI */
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
    {   /* 0070dc16 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70dc18u; recomp_jump(c, 0x70dc00u); return; }  /* 0070dc18 JB 0x70dc00 */
    c->eip = 0x70dc18u; recomp_jump(c, 0x70dc1au); return;
}
__attribute__((noinline)) void fn_0070dc1a(X86 *RECOMP_CTX c) {
    {   /* 0070dc1a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070dc1b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070dc1c RET */
}
__attribute__((noinline)) void fn_0070dc20(X86 *RECOMP_CTX c) {
    {   /* 0070dc20 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dc21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dc22 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dc23 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070dc28 MOV EDI,ECX */
    {   /* 0070dc2a CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70dc30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dc2au; recomp_jump(c, 0x70dc30u); return;
}
__attribute__((noinline)) void fn_0070dc30(X86 *RECOMP_CTX c) {
    {   /* 0070dc30 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x70dc36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dc30u; recomp_jump(c, 0x70dc36u); return;
}
__attribute__((noinline)) void fn_0070dc36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4867cu);  /* 0070dc36 MOV ECX,dword ptr [0xb4867c] */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0070dc3c MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0070dc40 INC ECX */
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
    wr32(0xb48678u, (uint32_t)(c->r[0]));  /* 0070dc41 MOV dword ptr [0xb48678],EAX */
    wr32(0xb4867cu, (uint32_t)(c->r[1]));  /* 0070dc46 MOV dword ptr [0xb4867c],ECX */
    c->r[6] = rd32((c->r[7] + 0x254u));  /* 0070dc4c MOV ESI,dword ptr [EDI + 0x254] */
    {   /* 0070dc52 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x70dc54u; recomp_jump(c, 0x70dc88u); return; }  /* 0070dc54 JE 0x70dc88 */
    c->eip = 0x70dc54u; recomp_jump(c, 0x70dc56u); return;
}
__attribute__((noinline)) void fn_0070dc56(X86 *RECOMP_CTX c) {
    {   /* 0070dc56 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dc58u; recomp_jump(c, 0x70dc74u); return; }  /* 0070dc58 JE 0x70dc74 */
    c->eip = 0x70dc58u; recomp_jump(c, 0x70dc5au); return;
}
__attribute__((noinline)) void fn_0070dc5a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0070dc5a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0070dc5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dc5e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70dc64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dc5eu; recomp_jump(c, 0x70dc64u); return;
}
__attribute__((noinline)) void fn_0070dc64(X86 *RECOMP_CTX c) {
    {   /* 0070dc64 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70dc66u; recomp_jump(c, 0x70dc74u); return; }  /* 0070dc66 JNE 0x70dc74 */
    c->eip = 0x70dc66u; recomp_jump(c, 0x70dc68u); return;
}
__attribute__((noinline)) void fn_0070dc68(X86 *RECOMP_CTX c) {
    {   /* 0070dc68 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dc6au; recomp_jump(c, 0x70dc74u); return; }  /* 0070dc6a JE 0x70dc74 */
    c->eip = 0x70dc6au; recomp_jump(c, 0x70dc6cu); return;
}
__attribute__((noinline)) void fn_0070dc6c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070dc6c MOV EDX,dword ptr [ESI] */
    {   /* 0070dc6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070dc70 MOV ECX,ESI */
    {   /* 0070dc72 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70dc74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dc72u; recomp_jump(c, 0x70dc74u); return;
}
__attribute__((noinline)) void fn_0070dc74(X86 *RECOMP_CTX c) {
    {   /* 0070dc74 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x254u), (uint32_t)(c->r[3]));  /* 0070dc76 MOV dword ptr [EDI + 0x254],EBX */
    if (c->eflags_zf) { c->eip = 0x70dc7cu; recomp_jump(c, 0x70dc88u); return; }  /* 0070dc7c JE 0x70dc88 */
    c->eip = 0x70dc7cu; recomp_jump(c, 0x70dc7eu); return;
}
__attribute__((noinline)) void fn_0070dc7e(X86 *RECOMP_CTX c) {
    {   /* 0070dc7e ADD EBX,0x4 */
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
    {   /* 0070dc81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dc82 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70dc88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dc82u; recomp_jump(c, 0x70dc88u); return;
}
__attribute__((noinline)) void fn_0070dc88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4867cu);  /* 0070dc88 MOV EAX,dword ptr [0xb4867c] */
    {   /* 0070dc8d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070dc8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070dc8f DEC EAX */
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
    {   /* 0070dc90 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(0xb4867cu, (uint32_t)(c->r[0]));  /* 0070dc91 MOV dword ptr [0xb4867c],EAX */
    if (!c->eflags_zf) { c->eip = 0x70dc96u; recomp_jump(c, 0x70dca2u); return; }  /* 0070dc96 JNE 0x70dca2 */
    c->eip = 0x70dc96u; recomp_jump(c, 0x70dc98u); return;
}
__attribute__((noinline)) void fn_0070dc98(X86 *RECOMP_CTX c) {
    wr32(0xb48678u, (uint32_t)(0x0u));  /* 0070dc98 MOV dword ptr [0xb48678],0x0 */
    c->eip = 0x70dc98u; recomp_jump(c, 0x70dca2u); return;
}
__attribute__((noinline)) void fn_0070dca2(X86 *RECOMP_CTX c) {
L_0070dca2: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(0xb48600u));  /* 0070dca2 MOV dword ptr [ESP + 0x4],0xb48600 */
L_0070dcaa: ;
    {   /* 0070dcaa JMP dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0070dcb0(X86 *RECOMP_CTX c) {
L_0070dcb0: ;
    c->r[1] = rd32((c->r[1] + 0x254u));  /* 0070dcb0 MOV ECX,dword ptr [ECX + 0x254] */
L_0070dcb6: ;
    c->r[0] = rd32(c->r[1]);  /* 0070dcb6 MOV EAX,dword ptr [ECX] */
L_0070dcb8: ;
    {   /* 0070dcb8 JMP dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0070dcc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x254u));  /* 0070dcc0 MOV ECX,dword ptr [ECX + 0x254] */
    {   /* 0070dcc6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dcc8u; recomp_jump(c, 0x70dccfu); return; }  /* 0070dcc8 JE 0x70dccf */
    c->eip = 0x70dcc8u; recomp_jump(c, 0x70dccau); return;
}
__attribute__((noinline)) void fn_0070dcca(X86 *RECOMP_CTX c) {
L_0070dcca: ;
    c->r[0] = rd32(c->r[1]);  /* 0070dcca MOV EAX,dword ptr [ECX] */
L_0070dccc: ;
    {   /* 0070dccc JMP dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0070dccf(X86 *RECOMP_CTX c) {
    {   /* 0070dccf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0070dcd1 RET 0x8 */
}
__attribute__((noinline)) void fn_0070dd10(X86 *RECOMP_CTX c) {
    {   /* 0070dd10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dd12 PUSH 0x9882e8 */
        uint32_t v_ = 0x9882e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070dd17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070dd1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070dd1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070dd25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dd26 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dd27 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070dd28 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0070dd2a MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0070dd2d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070dd2f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070dd31 CMP ECX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70dd33u; recomp_jump(c, 0x70dd85u); return; }  /* 0070dd33 JBE 0x70dd85 */
    c->eip = 0x70dd33u; recomp_jump(c, 0x70dd35u); return;
}
__attribute__((noinline)) void fn_0070dd35(X86 *RECOMP_CTX c) {
    {   /* 0070dd35 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0070dd36 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0070dd3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x70dd3bu; recomp_jump(c, 0x70dd40u); return;  /* 0070dd3b JMP 0x70dd40 */
}
__attribute__((noinline)) void fn_0070dd40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0070dd40 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[6] = rd32((c->r[1] + c->r[5] * 4u));  /* 0070dd43 MOV ESI,dword ptr [ECX + EBP*0x4] */
    {   /* 0070dd46 CMP ESI,EAX */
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
    c->r[3] = (c->r[1] + c->r[5] * 4u);  /* 0070dd48 LEA EBX,dword ptr [ECX + EBP*0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0070dd4b MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x70dd4fu; recomp_jump(c, 0x70dd73u); return; }  /* 0070dd4f JE 0x70dd73 */
    c->eip = 0x70dd4fu; recomp_jump(c, 0x70dd51u); return;
}
__attribute__((noinline)) void fn_0070dd51(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0070dd51 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0070dd54 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dd55 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70dd5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dd55u; recomp_jump(c, 0x70dd5bu); return;
}
__attribute__((noinline)) void fn_0070dd5b(X86 *RECOMP_CTX c) {
    {   /* 0070dd5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70dd5du; recomp_jump(c, 0x70dd6bu); return; }  /* 0070dd5d JNE 0x70dd6b */
    c->eip = 0x70dd5du; recomp_jump(c, 0x70dd5fu); return;
}
__attribute__((noinline)) void fn_0070dd5f(X86 *RECOMP_CTX c) {
    {   /* 0070dd5f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70dd61u; recomp_jump(c, 0x70dd6bu); return; }  /* 0070dd61 JE 0x70dd6b */
    c->eip = 0x70dd61u; recomp_jump(c, 0x70dd63u); return;
}
__attribute__((noinline)) void fn_0070dd63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0070dd63 MOV EAX,dword ptr [ESI] */
    {   /* 0070dd65 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070dd67 MOV ECX,ESI */
    {   /* 0070dd69 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70dd6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dd69u; recomp_jump(c, 0x70dd6bu); return;
}
__attribute__((noinline)) void fn_0070dd6b(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x0u));  /* 0070dd6b MOV dword ptr [EBX],0x0 */
    {   /* 0070dd71 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70dd71u; recomp_jump(c, 0x70dd73u); return;
}
__attribute__((noinline)) void fn_0070dd73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0070dd73 MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0070dd76 INC EBP */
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
    {   /* 0070dd77 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0070dd79 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_cf) { c->eip = 0x70dd81u; recomp_jump(c, 0x70dd40u); return; }  /* 0070dd81 JB 0x70dd40 */
    c->eip = 0x70dd81u; recomp_jump(c, 0x70dd83u); return;
}
__attribute__((noinline)) void fn_0070dd83(X86 *RECOMP_CTX c) {
    {   /* 0070dd83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070dd84 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x70dd84u; recomp_jump(c, 0x70dd85u); return;
}
__attribute__((noinline)) void fn_0070dd85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070dd85 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[0]));  /* 0070dd89 MOV dword ptr [EDI + 0xc],EAX */
    wr32((c->r[7] + 0x10u), (uint32_t)(c->r[0]));  /* 0070dd8c MOV dword ptr [EDI + 0x10],EAX */
    {   /* 0070dd8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070dd90 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070dd91 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070dd98 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070dd9b RET */
}
__attribute__((noinline)) void fn_0070ddc0(X86 *RECOMP_CTX c) {
    {   /* 0070ddc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ddc2 PUSH 0x988308 */
        uint32_t v_ = 0x988308u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070ddc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070ddcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070ddce MOV dword ptr FS:[0x0],ESP */
    {   /* 0070ddd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ddd6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070ddd7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0070ddd9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa3c3d8u));  /* 0070dddd MOV dword ptr [ESI],0xa3c3d8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0070dde3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0070ddeb CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ddf0u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70ddebu; recomp_jump(c, 0x70ddf0u); return;
}
__attribute__((noinline)) void fn_0070ddf0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070ddf0 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0070ddf2 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0xa3c37cu));  /* 0070ddfa MOV dword ptr [ESI],0xa3c37c */
    {   /* 0070de00 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70de05u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70de00u; recomp_jump(c, 0x70de05u); return;
}
__attribute__((noinline)) void fn_0070de05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070de05 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070de08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070de09 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70de0eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70de09u; recomp_jump(c, 0x70de0eu); return;
}
__attribute__((noinline)) void fn_0070de0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070de0e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0070de12 ADD ESP,0x4 */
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
    {   /* 0070de15 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070de16 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070de1d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070de20 RET */
}
__attribute__((noinline)) void fn_0070df70(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x10u))) & 0xffu);  /* 0070df70 MOV AL,byte ptr [ECX + 0x10] */
    {   /* 0070df73 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70df75u; recomp_jump(c, 0x70df85u); return; }  /* 0070df75 JE 0x70df85 */
    c->eip = 0x70df75u; recomp_jump(c, 0x70df77u); return;
}
__attribute__((noinline)) void fn_0070df77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070df77 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0070df7b MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0070df7e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070df7f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70df84u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70df7fu; recomp_jump(c, 0x70df84u); return;
}
__attribute__((noinline)) void fn_0070df84(X86 *RECOMP_CTX c) {
    {   /* 0070df84 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x70df84u; recomp_jump(c, 0x70df85u); return;
}
__attribute__((noinline)) void fn_0070df85(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070df85 RET 0x4 */
}
__attribute__((noinline)) void fn_0070df90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0070df90 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070df94 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x21cu));  /* 0070df98 MOV EAX,dword ptr [EAX + 0x21c] */
    {   /* 0070df9e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0070dfa0 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0070dfa4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0070dfa5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0070dfa9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dfaa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dfab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0070dfac MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 0070dfb4 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70dfb7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70dfb4u; recomp_jump(c, 0x70dfb7u); return;
}
__attribute__((noinline)) void fn_0070dfb7(X86 *RECOMP_CTX c) {
    {   /* 0070dfb7 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070dfba RET */
}
__attribute__((noinline)) void fn_0070dfe0(X86 *RECOMP_CTX c) {
    {   /* 0070dfe0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dfe2 PUSH 0x988348 */
        uint32_t v_ = 0x988348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070dfe7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070dfed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070dfee MOV dword ptr FS:[0x0],ESP */
    {   /* 0070dff5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070dff6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070dff7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0070dff9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa3c42cu));  /* 0070dffd MOV dword ptr [ESI],0xa3c42c */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0070e003 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0070e00b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e010u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e00bu; recomp_jump(c, 0x70e010u); return;
}
__attribute__((noinline)) void fn_0070e010(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070e010 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0070e012 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0xa3c3b8u));  /* 0070e01a MOV dword ptr [ESI],0xa3c3b8 */
    {   /* 0070e020 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e025u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e020u; recomp_jump(c, 0x70e025u); return;
}
__attribute__((noinline)) void fn_0070e025(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e025 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070e028 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e029 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e02eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e029u; recomp_jump(c, 0x70e02eu); return;
}
__attribute__((noinline)) void fn_0070e02e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070e02e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0070e032 ADD ESP,0x4 */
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
    {   /* 0070e035 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070e036 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070e03d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e040 RET */
}
__attribute__((noinline)) void fn_0070e050(X86 *RECOMP_CTX c) {
    {   /* 0070e050 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0070e051 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[1] = 0xad7f00u;  /* 0070e055 MOV ECX,0xad7f00 */
    wr16((c->r[6] + 0x8u), (uint16_t)(0x0u));  /* 0070e05a MOV word ptr [ESI + 0x8],0x0 */
    {   /* 0070e060 CALL 0x42f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e065u);
        recomp_call(c, 0x42f5f0u);
    }
    c->eip = 0x70e060u; recomp_jump(c, 0x70e065u); return;
}
__attribute__((noinline)) void fn_0070e065(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0070e065 MOV dword ptr [ESI + 0x4],0x0 */
    c->r[0] = rd32(0xad7ef0u);  /* 0070e06c MOV EAX,dword ptr [0xad7ef0] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0070e071 MOV dword ptr [ESI],EAX */
    c->r[1] = 0xad7f00u;  /* 0070e073 MOV ECX,0xad7f00 */
    wr32(0xad7ef0u, (uint32_t)(c->r[6]));  /* 0070e078 MOV dword ptr [0xad7ef0],ESI */
    {   /* 0070e07e CALL 0x42f610 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e083u);
        recomp_call(c, 0x42f610u);
    }
    c->eip = 0x70e07eu; recomp_jump(c, 0x70e083u); return;
}
__attribute__((noinline)) void fn_0070e083(X86 *RECOMP_CTX c) {
    {   /* 0070e083 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e084 RET 0x4 */
}
__attribute__((noinline)) void fn_0070e090(X86 *RECOMP_CTX c) {
    {   /* 0070e090 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e092 PUSH 0x988348 */
        uint32_t v_ = 0x988348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070e097 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070e09d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070e09e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070e0a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e0a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070e0a7 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x10u))) & 0xffu);  /* 0070e0a9 MOV AL,byte ptr [EDI + 0x10] */
    {   /* 0070e0ac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[7]));  /* 0070e0ae MOV dword ptr [ESP + 0x4],EDI */
    wr32(c->r[7], (uint32_t)(0xa3c448u));  /* 0070e0b2 MOV dword ptr [EDI],0xa3c448 */
    if (c->eflags_zf) { c->eip = 0x70e0b8u; recomp_jump(c, 0x70e0eeu); return; }  /* 0070e0b8 JE 0x70e0ee */
    c->eip = 0x70e0b8u; recomp_jump(c, 0x70e0bau); return;
}
__attribute__((noinline)) void fn_0070e0ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0070e0ba MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0070e0bd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e0be XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e0c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e0c2u; recomp_jump(c, 0x70e0edu); return; }  /* 0070e0c2 JBE 0x70e0ed */
    c->eip = 0x70e0c2u; recomp_jump(c, 0x70e0c4u); return;
}
__attribute__((noinline)) void fn_0070e0c4(X86 *RECOMP_CTX c) {
    {   /* 0070e0c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x70e0c4u; recomp_jump(c, 0x70e0c5u); return;
}
__attribute__((noinline)) void fn_0070e0c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0070e0c5 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[0] + c->r[3] * 4u));  /* 0070e0c8 MOV ESI,dword ptr [EAX + EBX*0x4] */
    {   /* 0070e0cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e0cdu; recomp_jump(c, 0x70e0e4u); return; }  /* 0070e0cd JE 0x70e0e4 */
    c->eip = 0x70e0cdu; recomp_jump(c, 0x70e0cfu); return;
}
__attribute__((noinline)) void fn_0070e0cf(X86 *RECOMP_CTX c) {
    ;  /* 0070e0cf NOP */
    c->eip = 0x70e0cfu; recomp_jump(c, 0x70e0d0u); return;
}
__attribute__((noinline)) void fn_0070e0d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070e0d0 MOV EAX,ESI */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0070e0d2 MOV EAX,dword ptr [EAX + 0x4] */
    c->r[6] = rd32(c->r[6]);  /* 0070e0d5 MOV ESI,dword ptr [ESI] */
    {   /* 0070e0d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e0d8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e0ddu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e0d8u; recomp_jump(c, 0x70e0ddu); return;
}
__attribute__((noinline)) void fn_0070e0dd(X86 *RECOMP_CTX c) {
    {   /* 0070e0dd ADD ESP,0x4 */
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
    {   /* 0070e0e0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70e0e2u; recomp_jump(c, 0x70e0d0u); return; }  /* 0070e0e2 JNE 0x70e0d0 */
    c->eip = 0x70e0e2u; recomp_jump(c, 0x70e0e4u); return;
}
__attribute__((noinline)) void fn_0070e0e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0070e0e4 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0070e0e7 INC EBX */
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
    {   /* 0070e0e8 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70e0eau; recomp_jump(c, 0x70e0c5u); return; }  /* 0070e0ea JB 0x70e0c5 */
    c->eip = 0x70e0eau; recomp_jump(c, 0x70e0ecu); return;
}
__attribute__((noinline)) void fn_0070e0ec(X86 *RECOMP_CTX c) {
    {   /* 0070e0ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70e0ecu; recomp_jump(c, 0x70e0edu); return;
}
__attribute__((noinline)) void fn_0070e0ed(X86 *RECOMP_CTX c) {
    {   /* 0070e0ed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x70e0edu; recomp_jump(c, 0x70e0eeu); return;
}
__attribute__((noinline)) void fn_0070e0ee(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0xa3c42cu));  /* 0070e0ee MOV dword ptr [EDI],0xa3c42c */
    c->r[1] = c->r[7];  /* 0070e0f4 MOV ECX,EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0070e0f6 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0070e0fe CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e103u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e0feu; recomp_jump(c, 0x70e103u); return;
}
__attribute__((noinline)) void fn_0070e103(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0070e103 MOV ECX,EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0070e105 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[7], (uint32_t)(0xa3c3b8u));  /* 0070e10d MOV dword ptr [EDI],0xa3c3b8 */
    {   /* 0070e113 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e118u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e113u; recomp_jump(c, 0x70e118u); return;
}
__attribute__((noinline)) void fn_0070e118(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0070e118 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0070e11b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e11c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e121u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e11cu; recomp_jump(c, 0x70e121u); return;
}
__attribute__((noinline)) void fn_0070e121(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070e121 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0070e125 ADD ESP,0x4 */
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
    {   /* 0070e128 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070e129 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070e130 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e133 RET */
}
__attribute__((noinline)) void fn_0070e140(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x10u))) & 0xffu);  /* 0070e140 MOV AL,byte ptr [ECX + 0x10] */
    {   /* 0070e143 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e145u; recomp_jump(c, 0x70e1a7u); return; }  /* 0070e145 JE 0x70e1a7 */
    c->eip = 0x70e145u; recomp_jump(c, 0x70e147u); return;
}
__attribute__((noinline)) void fn_0070e147(X86 *RECOMP_CTX c) {
    {   /* 0070e147 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e148 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0070e149 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0070e14d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 0070e14e MOV EAX,EBP */
    {   /* 0070e150 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x1u);  /* 0070e151 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x70e151u; recomp_jump(c, 0x70e154u); return;
}
__attribute__((noinline)) void fn_0070e154(X86 *RECOMP_CTX c) {
L_0070e154: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070e154 MOV CL,byte ptr [EAX] */
    {   /* 0070e156 INC EAX */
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
    {   /* 0070e157 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070e154u); }  /* 0070e159 JNE 0x70e154 */
    c->eip = 0x70e159u; recomp_jump(c, 0x70e15bu); return;
}
__attribute__((noinline)) void fn_0070e15b(X86 *RECOMP_CTX c) {
    {   /* 0070e15b SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x1u);  /* 0070e15d LEA ESI,dword ptr [EAX + 0x1] */
    {   /* 0070e160 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e161 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e166u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70e161u; recomp_jump(c, 0x70e166u); return;
}
__attribute__((noinline)) void fn_0070e166(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0070e166 MOV EBX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[5];  /* 0070e16a MOV ECX,EBP */
    {   /* 0070e16c ADD ESP,0x4 */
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
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0070e16f MOV dword ptr [EBX + 0x4],EAX */
    c->r[7] = (c->r[1] + 0x1u);  /* 0070e172 LEA EDI,dword ptr [ECX + 0x1] */
    c->eip = 0x70e172u; recomp_jump(c, 0x70e175u); return;
}
__attribute__((noinline)) void fn_0070e175(X86 *RECOMP_CTX c) {
L_0070e175: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0070e175 MOV DL,byte ptr [ECX] */
    {   /* 0070e177 INC ECX */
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
    {   /* 0070e178 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070e175u); }  /* 0070e17a JNE 0x70e175 */
    c->eip = 0x70e17au; recomp_jump(c, 0x70e17cu); return;
}
__attribute__((noinline)) void fn_0070e17c(X86 *RECOMP_CTX c) {
    {   /* 0070e17c SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0070e17e CMP ESI,ECX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x70e180u; recomp_jump(c, 0x70e186u); return; }  /* 0070e180 JA 0x70e186 */
    c->eip = 0x70e180u; recomp_jump(c, 0x70e182u); return;
}
__attribute__((noinline)) void fn_0070e182(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070e182 MOV ECX,ESI */
    c->eip = 0x70e184u; recomp_jump(c, 0x70e187u); return;  /* 0070e184 JMP 0x70e187 */
}
__attribute__((noinline)) void fn_0070e186(X86 *RECOMP_CTX c) {
    {   /* 0070e186 INC ECX */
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
    c->eip = 0x70e186u; recomp_jump(c, 0x70e187u); return;
}
__attribute__((noinline)) void fn_0070e187(X86 *RECOMP_CTX c) {
    {   /* 0070e187 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e188 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e189 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e18a CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e18fu);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70e18au; recomp_jump(c, 0x70e18fu); return;
}
__attribute__((noinline)) void fn_0070e18f(X86 *RECOMP_CTX c) {
    {   /* 0070e18f ADD ESP,0xc */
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
    {   /* 0070e192 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[0] + c->r[6] + 0xffffffffu), (uint8_t)(0x0u));  /* 0070e193 MOV byte ptr [EAX + ESI*0x1 + -0x1],0x0 */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x18u))) & 0xffffu);  /* 0070e198 MOV AX,word ptr [ESP + 0x18] */
    {   /* 0070e19d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e19e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr16((c->r[3] + 0x8u), (uint16_t)((uint16_t)c->r[0]));  /* 0070e19f MOV word ptr [EBX + 0x8],AX */
    {   /* 0070e1a3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0070e1a4 RET 0xc */
}
__attribute__((noinline)) void fn_0070e1a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0070e1a7 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0070e1ab MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0xcu))) & 0xffffu);  /* 0070e1af MOV DX,word ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0070e1b4 MOV dword ptr [EAX + 0x4],ECX */
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[2]));  /* 0070e1b7 MOV word ptr [EAX + 0x8],DX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0070e1bb RET 0xc */
}
__attribute__((noinline)) void fn_0070e210(X86 *RECOMP_CTX c) {
    {   /* 0070e210 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e211 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3c37cu));  /* 0070e213 MOV dword ptr [ESI],0xa3c37c */
    {   /* 0070e219 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e21eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e219u; recomp_jump(c, 0x70e21eu); return;
}
__attribute__((noinline)) void fn_0070e21e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e21e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070e221 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e222 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e227u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e222u; recomp_jump(c, 0x70e227u); return;
}
__attribute__((noinline)) void fn_0070e227(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0070e227 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0070e22b ADD ESP,0x4 */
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
    {   /* 0070e22e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e230u; recomp_jump(c, 0x70e23bu); return; }  /* 0070e230 JE 0x70e23b */
    c->eip = 0x70e230u; recomp_jump(c, 0x70e232u); return;
}
__attribute__((noinline)) void fn_0070e232(X86 *RECOMP_CTX c) {
    {   /* 0070e232 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e233 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e238u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e233u; recomp_jump(c, 0x70e238u); return;
}
__attribute__((noinline)) void fn_0070e238(X86 *RECOMP_CTX c) {
    {   /* 0070e238 ADD ESP,0x4 */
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
    c->eip = 0x70e238u; recomp_jump(c, 0x70e23bu); return;
}
__attribute__((noinline)) void fn_0070e23b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070e23b MOV EAX,ESI */
    {   /* 0070e23d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e23e RET 0x4 */
}
__attribute__((noinline)) void fn_0070e250(X86 *RECOMP_CTX c) {
    {   /* 0070e250 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e251 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3c39cu));  /* 0070e253 MOV dword ptr [ESI],0xa3c39c */
    {   /* 0070e259 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e25eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e259u; recomp_jump(c, 0x70e25eu); return;
}
__attribute__((noinline)) void fn_0070e25e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e25e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070e261 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e262 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e267u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e262u; recomp_jump(c, 0x70e267u); return;
}
__attribute__((noinline)) void fn_0070e267(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0070e267 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0070e26b ADD ESP,0x4 */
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
    {   /* 0070e26e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e270u; recomp_jump(c, 0x70e27bu); return; }  /* 0070e270 JE 0x70e27b */
    c->eip = 0x70e270u; recomp_jump(c, 0x70e272u); return;
}
__attribute__((noinline)) void fn_0070e272(X86 *RECOMP_CTX c) {
    {   /* 0070e272 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e273 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e278u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e273u; recomp_jump(c, 0x70e278u); return;
}
__attribute__((noinline)) void fn_0070e278(X86 *RECOMP_CTX c) {
    {   /* 0070e278 ADD ESP,0x4 */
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
    c->eip = 0x70e278u; recomp_jump(c, 0x70e27bu); return;
}
__attribute__((noinline)) void fn_0070e27b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070e27b MOV EAX,ESI */
    {   /* 0070e27d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e27e RET 0x4 */
}
__attribute__((noinline)) void fn_0070e2d0(X86 *RECOMP_CTX c) {
    {   /* 0070e2d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e2d1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3c3b8u));  /* 0070e2d3 MOV dword ptr [ESI],0xa3c3b8 */
    {   /* 0070e2d9 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e2deu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x70e2d9u; recomp_jump(c, 0x70e2deu); return;
}
__attribute__((noinline)) void fn_0070e2de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e2de MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0070e2e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e2e2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e2e7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e2e2u; recomp_jump(c, 0x70e2e7u); return;
}
__attribute__((noinline)) void fn_0070e2e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0070e2e7 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0070e2eb ADD ESP,0x4 */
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
    {   /* 0070e2ee TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e2f0u; recomp_jump(c, 0x70e2fbu); return; }  /* 0070e2f0 JE 0x70e2fb */
    c->eip = 0x70e2f0u; recomp_jump(c, 0x70e2f2u); return;
}
__attribute__((noinline)) void fn_0070e2f2(X86 *RECOMP_CTX c) {
    {   /* 0070e2f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e2f3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e2f8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e2f3u; recomp_jump(c, 0x70e2f8u); return;
}
__attribute__((noinline)) void fn_0070e2f8(X86 *RECOMP_CTX c) {
    {   /* 0070e2f8 ADD ESP,0x4 */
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
    c->eip = 0x70e2f8u; recomp_jump(c, 0x70e2fbu); return;
}
__attribute__((noinline)) void fn_0070e2fb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070e2fb MOV EAX,ESI */
    {   /* 0070e2fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e2fe RET 0x4 */
}
__attribute__((noinline)) void fn_0070e310(X86 *RECOMP_CTX c) {
    {   /* 0070e310 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e311 MOV ESI,ECX */
    {   /* 0070e313 CALL 0x70dfe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e318u);
        recomp_call(c, 0x70dfe0u);
    }
    c->eip = 0x70e313u; recomp_jump(c, 0x70e318u); return;
}
__attribute__((noinline)) void fn_0070e318(X86 *RECOMP_CTX c) {
    {   /* 0070e318 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e31du; recomp_jump(c, 0x70e328u); return; }  /* 0070e31d JE 0x70e328 */
    c->eip = 0x70e31du; recomp_jump(c, 0x70e31fu); return;
}
__attribute__((noinline)) void fn_0070e31f(X86 *RECOMP_CTX c) {
    {   /* 0070e31f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e320 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e325u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e320u; recomp_jump(c, 0x70e325u); return;
}
__attribute__((noinline)) void fn_0070e325(X86 *RECOMP_CTX c) {
    {   /* 0070e325 ADD ESP,0x4 */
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
    c->eip = 0x70e325u; recomp_jump(c, 0x70e328u); return;
}
__attribute__((noinline)) void fn_0070e328(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070e328 MOV EAX,ESI */
    {   /* 0070e32a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e32b RET 0x4 */
}
__attribute__((noinline)) void fn_0070e330(X86 *RECOMP_CTX c) {
    {   /* 0070e330 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e331 MOV ESI,ECX */
    {   /* 0070e333 CALL 0x70e090 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e338u);
        recomp_call(c, 0x70e090u);
    }
    c->eip = 0x70e333u; recomp_jump(c, 0x70e338u); return;
}
__attribute__((noinline)) void fn_0070e338(X86 *RECOMP_CTX c) {
    {   /* 0070e338 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e33du; recomp_jump(c, 0x70e348u); return; }  /* 0070e33d JE 0x70e348 */
    c->eip = 0x70e33du; recomp_jump(c, 0x70e33fu); return;
}
__attribute__((noinline)) void fn_0070e33f(X86 *RECOMP_CTX c) {
    {   /* 0070e33f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e340 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e345u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70e340u; recomp_jump(c, 0x70e345u); return;
}
__attribute__((noinline)) void fn_0070e345(X86 *RECOMP_CTX c) {
    {   /* 0070e345 ADD ESP,0x4 */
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
    c->eip = 0x70e345u; recomp_jump(c, 0x70e348u); return;
}
__attribute__((noinline)) void fn_0070e348(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070e348 MOV EAX,ESI */
    {   /* 0070e34a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e34b RET 0x4 */
}
__attribute__((noinline)) void fn_0070e350(X86 *RECOMP_CTX c) {
    {   /* 0070e350 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e351 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e356 MOV ESI,ECX */
    {   /* 0070e358 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70e35eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e358u; recomp_jump(c, 0x70e35eu); return;
}
__attribute__((noinline)) void fn_0070e35e(X86 *RECOMP_CTX c) {
    {   /* 0070e35e CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x70e364u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e35eu; recomp_jump(c, 0x70e364u); return;
}
__attribute__((noinline)) void fn_0070e364(X86 *RECOMP_CTX c) {
    {   /* 0070e364 INC dword ptr [0xb4867c] */
        uint32_t ad_ = 0xb4867cu;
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
    c->r[1] = (c->r[6] + 0x204u);  /* 0070e36a LEA ECX,dword ptr [ESI + 0x204] */
    wr32(0xb48678u, (uint32_t)(c->r[0]));  /* 0070e370 MOV dword ptr [0xb48678],EAX */
    {   /* 0070e375 CALL 0x70dd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e37au);
        recomp_call(c, 0x70dd10u);
    }
    c->eip = 0x70e375u; recomp_jump(c, 0x70e37au); return;
}
__attribute__((noinline)) void fn_0070e37a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4867cu);  /* 0070e37a MOV EAX,dword ptr [0xb4867c] */
    {   /* 0070e37f DEC EAX */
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
    {   /* 0070e380 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xb4867cu, (uint32_t)(c->r[0]));  /* 0070e381 MOV dword ptr [0xb4867c],EAX */
    if (!c->eflags_zf) { c->eip = 0x70e386u; recomp_jump(c, 0x70e392u); return; }  /* 0070e386 JNE 0x70e392 */
    c->eip = 0x70e386u; recomp_jump(c, 0x70e388u); return;
}
__attribute__((noinline)) void fn_0070e388(X86 *RECOMP_CTX c) {
    wr32(0xb48678u, (uint32_t)(0x0u));  /* 0070e388 MOV dword ptr [0xb48678],0x0 */
    c->eip = 0x70e388u; recomp_jump(c, 0x70e392u); return;
}
__attribute__((noinline)) void fn_0070e392(X86 *RECOMP_CTX c) {
    {   /* 0070e392 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e397 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x70e39du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e397u; recomp_jump(c, 0x70e39du); return;
}
__attribute__((noinline)) void fn_0070e39d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e39d RET */
}
__attribute__((noinline)) void fn_0070e3a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0070e3a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070e3a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e3a8 PUSH 0x988488 */
        uint32_t v_ = 0x988488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e3ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070e3ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0070e3b5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0070e3b6 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0070e3ba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e3bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070e3bd MOV EDI,ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0070e3bf MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x70e3c3u; recomp_jump(c, 0x70e3cfu); return; }  /* 0070e3c3 JE 0x70e3cf */
    c->eip = 0x70e3c3u; recomp_jump(c, 0x70e3c5u); return;
}
__attribute__((noinline)) void fn_0070e3c5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0070e3c5 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0070e3c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e3c9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70e3cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e3c9u; recomp_jump(c, 0x70e3cfu); return;
}
__attribute__((noinline)) void fn_0070e3cf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x268u));  /* 0070e3cf MOV EDX,dword ptr [EDI + 0x268] */
    c->r[1] = (c->r[4] + 0x18u);  /* 0070e3d5 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0070e3d9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e3da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x1ecu);  /* 0070e3db LEA ECX,dword ptr [EDI + 0x1ec] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0070e3e1 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 0070e3e9 CALL 0x78e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e3eeu);
        recomp_call(c, 0x78e590u);
    }
    c->eip = 0x70e3e9u; recomp_jump(c, 0x70e3eeu); return;
}
__attribute__((noinline)) void fn_0070e3ee(X86 *RECOMP_CTX c) {
    {   /* 0070e3ee TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0070e3f0 MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x70e3f8u; recomp_jump(c, 0x70e410u); return; }  /* 0070e3f8 JE 0x70e410 */
    c->eip = 0x70e3f8u; recomp_jump(c, 0x70e3fau); return;
}
__attribute__((noinline)) void fn_0070e3fa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0070e3fa LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0070e3fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e3fe CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70e404u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e3feu; recomp_jump(c, 0x70e404u); return;
}
__attribute__((noinline)) void fn_0070e404(X86 *RECOMP_CTX c) {
    {   /* 0070e404 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70e406u; recomp_jump(c, 0x70e410u); return; }  /* 0070e406 JNE 0x70e410 */
    c->eip = 0x70e406u; recomp_jump(c, 0x70e408u); return;
}
__attribute__((noinline)) void fn_0070e408(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070e408 MOV EDX,dword ptr [ESI] */
    {   /* 0070e40a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070e40c MOV ECX,ESI */
    {   /* 0070e40e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70e410u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e40eu; recomp_jump(c, 0x70e410u); return;
}
__attribute__((noinline)) void fn_0070e410(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0070e410 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0070e414 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070e415 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070e41c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e41d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e420 RET 0x4 */
}
__attribute__((noinline)) void fn_0070e430(X86 *RECOMP_CTX c) {
    {   /* 0070e430 SUB ESP,0x8 */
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
    {   /* 0070e433 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e434 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070e436 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070e43c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0070e43e LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0070e442 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e443 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070e445 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070e449 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e44a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x4u));  /* 0070e44b MOV dword ptr [ESP + 0x18],0x4 */
    {   /* 0070e453 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e456u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e453u; recomp_jump(c, 0x70e456u); return;
}
__attribute__((noinline)) void fn_0070e456(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x228u));  /* 0070e456 MOV EAX,dword ptr [ESI + 0x228] */
    c->r[1] = rd32((c->r[6] + 0x22cu));  /* 0070e45c MOV ECX,dword ptr [ESI + 0x22c] */
    {   /* 0070e462 ADD ESI,0x224 */
        uint32_t a_ = c->r[6], b_ = 0x224u;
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
    {   /* 0070e468 ADD ESP,0x14 */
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
    {   /* 0070e46b CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x70e46du; recomp_jump(c, 0x70e484u); return; }  /* 0070e46d JNE 0x70e484 */
    c->eip = 0x70e46du; recomp_jump(c, 0x70e46fu); return;
}
__attribute__((noinline)) void fn_0070e46f(X86 *RECOMP_CTX c) {
    {   /* 0070e46f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e471u; recomp_jump(c, 0x70e477u); return; }  /* 0070e471 JBE 0x70e477 */
    c->eip = 0x70e471u; recomp_jump(c, 0x70e473u); return;
}
__attribute__((noinline)) void fn_0070e473(X86 *RECOMP_CTX c) {
    {   /* 0070e473 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    c->eip = 0x70e475u; recomp_jump(c, 0x70e47cu); return;  /* 0070e475 JMP 0x70e47c */
}
__attribute__((noinline)) void fn_0070e477(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0070e477 MOV EAX,0x1 */
    c->eip = 0x70e477u; recomp_jump(c, 0x70e47cu); return;
}
__attribute__((noinline)) void fn_0070e47c(X86 *RECOMP_CTX c) {
    {   /* 0070e47c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070e47d MOV ECX,ESI */
    {   /* 0070e47f CALL 0x6c43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e484u);
        recomp_call(c, 0x6c43a0u);
    }
    c->eip = 0x70e47fu; recomp_jump(c, 0x70e484u); return;
}
__attribute__((noinline)) void fn_0070e484(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e484 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 0070e487 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0070e489 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0070e48d MOV dword ptr [ECX + EAX*0x4],EDX */
    {   /* 0070e490 INC dword ptr [ESI + 0x8] */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    {   /* 0070e493 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e494 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e497 RET */
}
__attribute__((noinline)) void fn_0070e4a0(X86 *RECOMP_CTX c) {
    {   /* 0070e4a0 SUB ESP,0x8 */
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
    {   /* 0070e4a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e4a4 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070e4a6 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070e4ac PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0070e4ae LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0070e4b2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e4b3 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070e4b5 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070e4b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e4ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x4u));  /* 0070e4bb MOV dword ptr [ESP + 0x18],0x4 */
    {   /* 0070e4c3 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e4c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e4c3u; recomp_jump(c, 0x70e4c6u); return;
}
__attribute__((noinline)) void fn_0070e4c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070e4c6 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070e4ca ADD ESP,0x14 */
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
    {   /* 0070e4cd CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x70e4d0u; recomp_jump(c, 0x70e4d9u); return; }  /* 0070e4d0 JNE 0x70e4d9 */
    c->eip = 0x70e4d0u; recomp_jump(c, 0x70e4d2u); return;
}
__attribute__((noinline)) void fn_0070e4d2(X86 *RECOMP_CTX c) {
    {   /* 0070e4d2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e4d4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e4d5 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e4d8 RET */
}
__attribute__((noinline)) void fn_0070e4d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1f0u));  /* 0070e4d9 MOV ECX,dword ptr [ESI + 0x1f0] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070e4df MOV EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 0070e4e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e4e3 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e4e6 RET */
}
__attribute__((noinline)) void fn_0070e4f0(X86 *RECOMP_CTX c) {
    {   /* 0070e4f0 SUB ESP,0x8 */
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
    {   /* 0070e4f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e4f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070e4f5 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0070e4f7 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 0070e4fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0070e4ff LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070e503 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e504 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070e506 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070e50a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e50b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 0070e50c MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0070e514 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e517u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e514u; recomp_jump(c, 0x70e517u); return;
}
__attribute__((noinline)) void fn_0070e517(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x238u));  /* 0070e517 MOV EAX,dword ptr [EDI + 0x238] */
    c->r[1] = rd32((c->r[7] + 0x23cu));  /* 0070e51d MOV ECX,dword ptr [EDI + 0x23c] */
    c->r[6] = (c->r[7] + 0x234u);  /* 0070e523 LEA ESI,dword ptr [EDI + 0x234] */
    {   /* 0070e529 ADD ESP,0x14 */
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
    {   /* 0070e52c CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x70e52eu; recomp_jump(c, 0x70e545u); return; }  /* 0070e52e JNE 0x70e545 */
    c->eip = 0x70e52eu; recomp_jump(c, 0x70e530u); return;
}
__attribute__((noinline)) void fn_0070e530(X86 *RECOMP_CTX c) {
    {   /* 0070e530 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e532u; recomp_jump(c, 0x70e538u); return; }  /* 0070e532 JBE 0x70e538 */
    c->eip = 0x70e532u; recomp_jump(c, 0x70e534u); return;
}
__attribute__((noinline)) void fn_0070e534(X86 *RECOMP_CTX c) {
    {   /* 0070e534 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    c->eip = 0x70e536u; recomp_jump(c, 0x70e53du); return;  /* 0070e536 JMP 0x70e53d */
}
__attribute__((noinline)) void fn_0070e538(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0070e538 MOV EAX,0x1 */
    c->eip = 0x70e538u; recomp_jump(c, 0x70e53du); return;
}
__attribute__((noinline)) void fn_0070e53d(X86 *RECOMP_CTX c) {
    {   /* 0070e53d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070e53e MOV ECX,ESI */
    {   /* 0070e540 CALL 0x6c43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e545u);
        recomp_call(c, 0x6c43a0u);
    }
    c->eip = 0x70e540u; recomp_jump(c, 0x70e545u); return;
}
__attribute__((noinline)) void fn_0070e545(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e545 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 0070e548 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0070e54a MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0070e54e MOV dword ptr [ECX + EAX*0x4],EDX */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0070e551 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070e554 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0070e558 INC EDX */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0070e559 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 0070e55c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e55e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e560u; recomp_jump(c, 0x70e572u); return; }  /* 0070e560 JBE 0x70e572 */
    c->eip = 0x70e560u; recomp_jump(c, 0x70e562u); return;
}
__attribute__((noinline)) void fn_0070e562(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0070e562 MOV ECX,EDI */
    {   /* 0070e564 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e569u);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x70e564u; recomp_jump(c, 0x70e569u); return;
}
__attribute__((noinline)) void fn_0070e569(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070e569 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0070e56d INC ESI */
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
    {   /* 0070e56e CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70e570u; recomp_jump(c, 0x70e562u); return; }  /* 0070e570 JB 0x70e562 */
    c->eip = 0x70e570u; recomp_jump(c, 0x70e572u); return;
}
__attribute__((noinline)) void fn_0070e572(X86 *RECOMP_CTX c) {
    {   /* 0070e572 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e573 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e574 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e577 RET */
}
__attribute__((noinline)) void fn_0070e580(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x238u));  /* 0070e580 MOV EAX,dword ptr [ECX + 0x238] */
    {   /* 0070e586 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x234u);  /* 0070e587 LEA ESI,dword ptr [ECX + 0x234] */
    {   /* 0070e58d CMP dword ptr [ESI + 0x8],EAX */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x70e590u; recomp_jump(c, 0x70e5a7u); return; }  /* 0070e590 JNE 0x70e5a7 */
    c->eip = 0x70e590u; recomp_jump(c, 0x70e592u); return;
}
__attribute__((noinline)) void fn_0070e592(X86 *RECOMP_CTX c) {
    {   /* 0070e592 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e594u; recomp_jump(c, 0x70e59au); return; }  /* 0070e594 JBE 0x70e59a */
    c->eip = 0x70e594u; recomp_jump(c, 0x70e596u); return;
}
__attribute__((noinline)) void fn_0070e596(X86 *RECOMP_CTX c) {
    {   /* 0070e596 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    c->eip = 0x70e598u; recomp_jump(c, 0x70e59fu); return;  /* 0070e598 JMP 0x70e59f */
}
__attribute__((noinline)) void fn_0070e59a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0070e59a MOV EAX,0x1 */
    c->eip = 0x70e59au; recomp_jump(c, 0x70e59fu); return;
}
__attribute__((noinline)) void fn_0070e59f(X86 *RECOMP_CTX c) {
    {   /* 0070e59f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070e5a0 MOV ECX,ESI */
    {   /* 0070e5a2 CALL 0x6c43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e5a7u);
        recomp_call(c, 0x6c43a0u);
    }
    c->eip = 0x70e5a2u; recomp_jump(c, 0x70e5a7u); return;
}
__attribute__((noinline)) void fn_0070e5a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0070e5a7 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 0070e5aa MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0070e5ac MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0070e5b0 MOV dword ptr [ECX + EAX*0x4],EDX */
    {   /* 0070e5b3 INC dword ptr [ESI + 0x8] */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    {   /* 0070e5b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070e5b7 RET 0x4 */
}
__attribute__((noinline)) void fn_0070e5c0(X86 *RECOMP_CTX c) {
    {   /* 0070e5c0 SUB ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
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
    {   /* 0070e5c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070e5c7 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x21cu));  /* 0070e5c9 MOV ECX,dword ptr [ESI + 0x21c] */
    {   /* 0070e5cf PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0070e5d4 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0070e5d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e5d9 CALL 0x70c4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e5deu);
        recomp_call(c, 0x70c4f0u);
    }
    c->eip = 0x70e5d9u; recomp_jump(c, 0x70e5deu); return;
}
__attribute__((noinline)) void fn_0070e5de(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0070e5de LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070e5e2 PUSH 0xa3c504 */
        uint32_t v_ = 0xa3c504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e5e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e5e8 CALL 0x9628f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e5edu);
        recomp_call(c, 0x9628f0u);
    }
    c->eip = 0x70e5e8u; recomp_jump(c, 0x70e5edu); return;
}
__attribute__((noinline)) void fn_0070e5ed(X86 *RECOMP_CTX c) {
    {   /* 0070e5ed ADD ESP,0x8 */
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
    {   /* 0070e5f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70e5f2u; recomp_jump(c, 0x70e625u); return; }  /* 0070e5f2 JNE 0x70e625 */
    c->eip = 0x70e5f2u; recomp_jump(c, 0x70e5f4u); return;
}
__attribute__((noinline)) void fn_0070e5f4(X86 *RECOMP_CTX c) {
    {   /* 0070e5f4 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x380u), (uint32_t)(0x2u));  /* 0070e5f6 MOV dword ptr [ESI + 0x380],0x2 */
    {   /* 0070e600 PUSH 0xa3c4f4 */
        uint32_t v_ = 0xa3c4f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e605 ADD ESI,0x384 */
        uint32_t a_ = c->r[6], b_ = 0x384u;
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
    {   /* 0070e60b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e60c CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e611u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70e60cu; recomp_jump(c, 0x70e611u); return;
}
__attribute__((noinline)) void fn_0070e611(X86 *RECOMP_CTX c) {
    {   /* 0070e611 ADD ESP,0xc */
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
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 0070e614 MOV byte ptr [EAX + 0x103],0x0 */
    {   /* 0070e61b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e61d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e61e ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e624 RET */
}
__attribute__((noinline)) void fn_0070e625(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x21cu));  /* 0070e625 MOV ECX,dword ptr [ESI + 0x21c] */
    c->r[2] = rd32(c->r[1]);  /* 0070e62b MOV EDX,dword ptr [ECX] */
    {   /* 0070e62d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e62e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e62f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e631 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e634u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e631u; recomp_jump(c, 0x70e634u); return;
}
__attribute__((noinline)) void fn_0070e634(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070e634 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070e63a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0070e63c LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070e640 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4u;  /* 0070e641 MOV EBX,0x4 */
    {   /* 0070e646 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0xd8u);  /* 0070e647 LEA EDI,dword ptr [ESI + 0xd8] */
    {   /* 0070e64d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e64e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0070e64f MOV dword ptr [ESP + 0x24],EBX */
    {   /* 0070e653 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e656u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e653u; recomp_jump(c, 0x70e656u); return;
}
__attribute__((noinline)) void fn_0070e656(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070e656 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(0xad09f0u);  /* 0070e658 MOV ECX,dword ptr [0xad09f0] */
    {   /* 0070e65e ADD ESP,0x14 */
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
    {   /* 0070e661 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x70e663u; recomp_jump(c, 0x70e698u); return; }  /* 0070e663 JAE 0x70e698 */
    c->eip = 0x70e663u; recomp_jump(c, 0x70e665u); return;
}
__attribute__((noinline)) void fn_0070e665(X86 *RECOMP_CTX c) {
    {   /* 0070e665 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x380u), (uint32_t)(0x3u));  /* 0070e667 MOV dword ptr [ESI + 0x380],0x3 */
    {   /* 0070e671 PUSH 0xa3c4dc */
        uint32_t v_ = 0xa3c4dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e676 ADD ESI,0x384 */
        uint32_t a_ = c->r[6], b_ = 0x384u;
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
    {   /* 0070e67c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e67d CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e682u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x70e67du; recomp_jump(c, 0x70e682u); return;
}
__attribute__((noinline)) void fn_0070e682(X86 *RECOMP_CTX c) {
    {   /* 0070e682 ADD ESP,0xc */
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
    {   /* 0070e685 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e686 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 0070e687 MOV byte ptr [EAX + 0x103],0x0 */
    {   /* 0070e68e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e690 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e691 ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e697 RET */
}
__attribute__((noinline)) void fn_0070e698(X86 *RECOMP_CTX c) {
    {   /* 0070e698 CMP EAX,dword ptr [0xad09f4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad09f4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e69eu; recomp_jump(c, 0x70e6cbu); return; }  /* 0070e69e JBE 0x70e6cb */
    c->eip = 0x70e69eu; recomp_jump(c, 0x70e6a0u); return;
}
__attribute__((noinline)) void fn_0070e6a0(X86 *RECOMP_CTX c) {
    {   /* 0070e6a0 PUSH 0xa3c4c4 */
        uint32_t v_ = 0xa3c4c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x380u), (uint32_t)(c->r[3]));  /* 0070e6a5 MOV dword ptr [ESI + 0x380],EBX */
    {   /* 0070e6ab PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e6b0 ADD ESI,0x384 */
        uint32_t a_ = c->r[6], b_ = 0x384u;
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
    {   /* 0070e6b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e6b7 CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e6bcu);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x70e6b7u; recomp_jump(c, 0x70e6bcu); return;
}
__attribute__((noinline)) void fn_0070e6bc(X86 *RECOMP_CTX c) {
    {   /* 0070e6bc ADD ESP,0xc */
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
    {   /* 0070e6bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e6c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070e6c1 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e6c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e6c4 ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e6ca RET */
}
__attribute__((noinline)) void fn_0070e6cb(X86 *RECOMP_CTX c) {
    {   /* 0070e6cb CMP EAX,0x14000003 */
        uint32_t a_ = c->r[0], b_ = 0x14000003u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e6d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x1e5u);  /* 0070e6d1 LEA EBP,dword ptr [ESI + 0x1e5] */
    wr8(c->r[5], (uint8_t)(0x1u));  /* 0070e6d7 MOV byte ptr [EBP],0x1 */
    if (c->eflags_cf) { c->eip = 0x70e6dbu; recomp_jump(c, 0x70e6e7u); return; }  /* 0070e6db JB 0x70e6e7 */
    c->eip = 0x70e6dbu; recomp_jump(c, 0x70e6ddu); return;
}
__attribute__((noinline)) void fn_0070e6dd(X86 *RECOMP_CTX c) {
    {   /* 0070e6dd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e6de PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e6df CALL 0x6b4840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e6e4u);
        recomp_call(c, 0x6b4840u);
    }
    c->eip = 0x70e6dfu; recomp_jump(c, 0x70e6e4u); return;
}
__attribute__((noinline)) void fn_0070e6e4(X86 *RECOMP_CTX c) {
    {   /* 0070e6e4 ADD ESP,0x8 */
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
    c->eip = 0x70e6e4u; recomp_jump(c, 0x70e6e7u); return;
}
__attribute__((noinline)) void fn_0070e6e7(X86 *RECOMP_CTX c) {
    {   /* 0070e6e7 CMP byte ptr [EBP],0x1 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x70e6ebu; recomp_jump(c, 0x70e726u); return; }  /* 0070e6eb JE 0x70e726 */
    c->eip = 0x70e6ebu; recomp_jump(c, 0x70e6edu); return;
}
__attribute__((noinline)) void fn_0070e6ed(X86 *RECOMP_CTX c) {
    {   /* 0070e6ed CALL 0x70c3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e6f2u);
        recomp_call(c, 0x70c3f0u);
    }
    c->eip = 0x70e6edu; recomp_jump(c, 0x70e6f2u); return;
}
__attribute__((noinline)) void fn_0070e6f2(X86 *RECOMP_CTX c) {
    {   /* 0070e6f2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e6f4u; recomp_jump(c, 0x70e726u); return; }  /* 0070e6f4 JE 0x70e726 */
    c->eip = 0x70e6f4u; recomp_jump(c, 0x70e6f6u); return;
}
__attribute__((noinline)) void fn_0070e6f6(X86 *RECOMP_CTX c) {
    {   /* 0070e6f6 PUSH 0xa3c4b0 */
        uint32_t v_ = 0xa3c4b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x380u), (uint32_t)(0x6u));  /* 0070e6fb MOV dword ptr [ESI + 0x380],0x6 */
    {   /* 0070e705 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e70a ADD ESI,0x384 */
        uint32_t a_ = c->r[6], b_ = 0x384u;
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
    {   /* 0070e710 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e711 CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e716u);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x70e711u; recomp_jump(c, 0x70e716u); return;
}
__attribute__((noinline)) void fn_0070e716(X86 *RECOMP_CTX c) {
    {   /* 0070e716 ADD ESP,0xc */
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
    {   /* 0070e719 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070e71a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e71b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070e71c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e71e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e71f ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e725 RET */
}
__attribute__((noinline)) void fn_0070e726(X86 *RECOMP_CTX c) {
    {   /* 0070e726 CMP dword ptr [EDI],0xa000108 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd32(ad_), b_ = 0xa000108u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70e72cu; recomp_jump(c, 0x70e74du); return; }  /* 0070e72c JB 0x70e74d */
    c->eip = 0x70e72cu; recomp_jump(c, 0x70e72eu); return;
}
__attribute__((noinline)) void fn_0070e72e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0xdcu);  /* 0070e72e LEA EBX,dword ptr [ESI + 0xdc] */
    {   /* 0070e734 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e735 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e736 CALL 0x6a7910 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e73bu);
        recomp_call(c, 0x6a7910u);
    }
    c->eip = 0x70e736u; recomp_jump(c, 0x70e73bu); return;
}
__attribute__((noinline)) void fn_0070e73b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070e73b MOV EAX,dword ptr [EDI] */
    {   /* 0070e73d ADD ESP,0x8 */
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
    {   /* 0070e740 CMP EAX,0xa000165 */
        uint32_t a_ = c->r[0], b_ = 0xa000165u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70e745u; recomp_jump(c, 0x70e74du); return; }  /* 0070e745 JNE 0x70e74d */
    c->eip = 0x70e745u; recomp_jump(c, 0x70e747u); return;
}
__attribute__((noinline)) void fn_0070e747(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x1u));  /* 0070e747 MOV dword ptr [EBX],0x1 */
    c->eip = 0x70e747u; recomp_jump(c, 0x70e74du); return;
}
__attribute__((noinline)) void fn_0070e74d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xdcu));  /* 0070e74d MOV EAX,dword ptr [ESI + 0xdc] */
    {   /* 0070e753 CMP EAX,dword ptr [0xb48588] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb48588u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x70e759u; recomp_jump(c, 0x70e78bu); return; }  /* 0070e759 JAE 0x70e78b */
    c->eip = 0x70e759u; recomp_jump(c, 0x70e75bu); return;
}
__attribute__((noinline)) void fn_0070e75b(X86 *RECOMP_CTX c) {
    {   /* 0070e75b PUSH 0xa3c488 */
        uint32_t v_ = 0xa3c488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x380u), (uint32_t)(0x3u));  /* 0070e760 MOV dword ptr [ESI + 0x380],0x3 */
    {   /* 0070e76a PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e76f ADD ESI,0x384 */
        uint32_t a_ = c->r[6], b_ = 0x384u;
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
    {   /* 0070e775 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e776 CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e77bu);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x70e776u; recomp_jump(c, 0x70e77bu); return;
}
__attribute__((noinline)) void fn_0070e77b(X86 *RECOMP_CTX c) {
    {   /* 0070e77b ADD ESP,0xc */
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
    {   /* 0070e77e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070e77f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e780 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070e781 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e783 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e784 ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e78a RET */
}
__attribute__((noinline)) void fn_0070e78b(X86 *RECOMP_CTX c) {
    {   /* 0070e78b CMP EAX,dword ptr [0xad09f8] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad09f8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e791u; recomp_jump(c, 0x70e7c3u); return; }  /* 0070e791 JBE 0x70e7c3 */
    c->eip = 0x70e791u; recomp_jump(c, 0x70e793u); return;
}
__attribute__((noinline)) void fn_0070e793(X86 *RECOMP_CTX c) {
    {   /* 0070e793 PUSH 0xa3c464 */
        uint32_t v_ = 0xa3c464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x380u), (uint32_t)(0x4u));  /* 0070e798 MOV dword ptr [ESI + 0x380],0x4 */
    {   /* 0070e7a2 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e7a7 ADD ESI,0x384 */
        uint32_t a_ = c->r[6], b_ = 0x384u;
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
    {   /* 0070e7ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e7ae CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e7b3u);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x70e7aeu; recomp_jump(c, 0x70e7b3u); return;
}
__attribute__((noinline)) void fn_0070e7b3(X86 *RECOMP_CTX c) {
    {   /* 0070e7b3 ADD ESP,0xc */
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
    {   /* 0070e7b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070e7b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e7b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070e7b9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e7bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e7bc ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e7c2 RET */
}
__attribute__((noinline)) void fn_0070e7c3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 0070e7c3 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0070e7c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e7c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e7c9 CALL 0x6a7910 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e7ceu);
        recomp_call(c, 0x6a7910u);
    }
    c->eip = 0x70e7c9u; recomp_jump(c, 0x70e7ceu); return;
}
__attribute__((noinline)) void fn_0070e7ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0070e7ce MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0070e7d2 ADD ESP,0x8 */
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
    {   /* 0070e7d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x1ecu);  /* 0070e7d6 LEA ECX,dword ptr [ESI + 0x1ec] */
    {   /* 0070e7dc CALL 0x7066e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e7e1u);
        recomp_call(c, 0x7066e0u);
    }
    c->eip = 0x70e7dcu; recomp_jump(c, 0x70e7e1u); return;
}
__attribute__((noinline)) void fn_0070e7e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070e7e1 MOV EAX,dword ptr [EDI] */
    {   /* 0070e7e3 CMP EAX,0xa000100 */
        uint32_t a_ = c->r[0], b_ = 0xa000100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0070e7e8 LEA ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[1], (uint32_t)(0x0u));  /* 0070e7eb MOV dword ptr [ECX],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e7f1u; recomp_jump(c, 0x70e87fu); return; }  /* 0070e7f1 JBE 0x70e87f */
    c->eip = 0x70e7f1u; recomp_jump(c, 0x70e7f7u); return;
}
__attribute__((noinline)) void fn_0070e7f7(X86 *RECOMP_CTX c) {
    {   /* 0070e7f7 CMP EAX,0xa000108 */
        uint32_t a_ = c->r[0], b_ = 0xa000108u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e7fcu; recomp_jump(c, 0x70e808u); return; }  /* 0070e7fc JBE 0x70e808 */
    c->eip = 0x70e7fcu; recomp_jump(c, 0x70e7feu); return;
}
__attribute__((noinline)) void fn_0070e7fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xdcu));  /* 0070e7fe MOV EDX,dword ptr [ESI + 0xdc] */
    {   /* 0070e804 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70e806u; recomp_jump(c, 0x70e87fu); return; }  /* 0070e806 JE 0x70e87f */
    c->eip = 0x70e806u; recomp_jump(c, 0x70e808u); return;
}
__attribute__((noinline)) void fn_0070e808(X86 *RECOMP_CTX c) {
    {   /* 0070e808 CMP EAX,0xa000101 */
        uint32_t a_ = c->r[0], b_ = 0xa000101u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e80du; recomp_jump(c, 0x70e828u); return; }  /* 0070e80d JBE 0x70e828 */
    c->eip = 0x70e80du; recomp_jump(c, 0x70e80fu); return;
}
__attribute__((noinline)) void fn_0070e80f(X86 *RECOMP_CTX c) {
    {   /* 0070e80f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e811 CALL 0x6a7910 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e816u);
        recomp_call(c, 0x6a7910u);
    }
    c->eip = 0x70e811u; recomp_jump(c, 0x70e816u); return;
}
__attribute__((noinline)) void fn_0070e816(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070e816 MOV EAX,dword ptr [EDI] */
    {   /* 0070e818 ADD ESP,0x8 */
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
    {   /* 0070e81b CMP EAX,0xa000102 */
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
    if (!c->eflags_zf) { c->eip = 0x70e820u; recomp_jump(c, 0x70e828u); return; }  /* 0070e820 JNE 0x70e828 */
    c->eip = 0x70e820u; recomp_jump(c, 0x70e822u); return;
}
__attribute__((noinline)) void fn_0070e822(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0xa000101u));  /* 0070e822 MOV dword ptr [EDI],0xa000101 */
    c->eip = 0x70e822u; recomp_jump(c, 0x70e828u); return;
}
__attribute__((noinline)) void fn_0070e828(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x13u);  /* 0070e828 LEA ECX,dword ptr [ESP + 0x13] */
    {   /* 0070e82c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e82d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e82e CALL 0x6b4840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e833u);
        recomp_call(c, 0x6b4840u);
    }
    c->eip = 0x70e82eu; recomp_jump(c, 0x70e833u); return;
}
__attribute__((noinline)) void fn_0070e833(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x1bu)));  /* 0070e833 MOVZX EDX,byte ptr [ESP + 0x1b] */
    {   /* 0070e838 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0070e839 LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0070e83c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e83d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e83e CALL 0x70df90 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e843u);
        recomp_call(c, 0x70df90u);
    }
    c->eip = 0x70e83eu; recomp_jump(c, 0x70e843u); return;
}
__attribute__((noinline)) void fn_0070e843(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x27u);  /* 0070e843 LEA ECX,dword ptr [ESP + 0x27] */
    {   /* 0070e847 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e848 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e849 CALL 0x6b4840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e84eu);
        recomp_call(c, 0x6b4840u);
    }
    c->eip = 0x70e849u; recomp_jump(c, 0x70e84eu); return;
}
__attribute__((noinline)) void fn_0070e84e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x2fu)));  /* 0070e84e MOVZX EDX,byte ptr [ESP + 0x2f] */
    {   /* 0070e853 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x48u);  /* 0070e854 LEA EAX,dword ptr [ESI + 0x48] */
    {   /* 0070e857 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e858 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e859 CALL 0x70df90 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e85eu);
        recomp_call(c, 0x70df90u);
    }
    c->eip = 0x70e859u; recomp_jump(c, 0x70e85eu); return;
}
__attribute__((noinline)) void fn_0070e85e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x3bu);  /* 0070e85e LEA ECX,dword ptr [ESP + 0x3b] */
    {   /* 0070e862 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e863 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e864 CALL 0x6b4840 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e869u);
        recomp_call(c, 0x6b4840u);
    }
    c->eip = 0x70e864u; recomp_jump(c, 0x70e869u); return;
}
__attribute__((noinline)) void fn_0070e869(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x43u)));  /* 0070e869 MOVZX EDX,byte ptr [ESP + 0x43] */
    {   /* 0070e86e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x88u);  /* 0070e86f LEA EAX,dword ptr [ESI + 0x88] */
    {   /* 0070e875 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e876 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e877 CALL 0x70df90 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e87cu);
        recomp_call(c, 0x70df90u);
    }
    c->eip = 0x70e877u; recomp_jump(c, 0x70e87cu); return;
}
__attribute__((noinline)) void fn_0070e87c(X86 *RECOMP_CTX c) {
    {   /* 0070e87c ADD ESP,0x3c */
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
    c->eip = 0x70e87cu; recomp_jump(c, 0x70e87fu); return;
}
__attribute__((noinline)) void fn_0070e87f(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[5])) & 0xffu);  /* 0070e87f MOV BL,byte ptr [EBP] */
    c->r[1] = rd32((c->r[6] + 0x21cu));  /* 0070e882 MOV ECX,dword ptr [ESI + 0x21c] */
    c->r[2] = rd32(c->r[1]);  /* 0070e888 MOV EDX,dword ptr [ECX] */
    {   /* 0070e88a CMP BL,0x1 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0070e88d SETNE AL */
    {   /* 0070e890 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e891 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e894u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e891u; recomp_jump(c, 0x70e894u); return;
}
__attribute__((noinline)) void fn_0070e894(X86 *RECOMP_CTX c) {
    {   /* 0070e894 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070e895 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e896 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070e897 MOV AL,0x1 */
    {   /* 0070e899 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070e89a ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e8a0 RET */
}
__attribute__((noinline)) void fn_0070e8b0(X86 *RECOMP_CTX c) {
    {   /* 0070e8b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e8b2 PUSH 0x988368 */
        uint32_t v_ = 0x988368u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070e8b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070e8bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070e8be MOV dword ptr FS:[0x0],ESP */
    {   /* 0070e8c5 SUB ESP,0xc */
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
    {   /* 0070e8c8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e8c9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e8ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070e8cb MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0070e8cd MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 0070e8d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0070e8d5 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070e8d9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e8da PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0070e8dc LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0070e8e0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e8e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0070e8e2 MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0070e8ea CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e8edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e8eau; recomp_jump(c, 0x70e8edu); return;
}
__attribute__((noinline)) void fn_0070e8ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0070e8ed MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0070e8f1 ADD ESP,0x14 */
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
    c->r[3] = (c->r[7] + 0x204u);  /* 0070e8f4 LEA EBX,dword ptr [EDI + 0x204] */
    {   /* 0070e8fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070e8fb MOV ECX,EBX */
    {   /* 0070e8fd CALL 0x7066e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e902u);
        recomp_call(c, 0x7066e0u);
    }
    c->eip = 0x70e8fdu; recomp_jump(c, 0x70e902u); return;
}
__attribute__((noinline)) void fn_0070e902(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0070e902 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0070e906 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070e908 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70e90au; recomp_jump(c, 0x70e9a1u); return; }  /* 0070e90a JBE 0x70e9a1 */
    c->eip = 0x70e90au; recomp_jump(c, 0x70e910u); return;
}
__attribute__((noinline)) void fn_0070e910(X86 *RECOMP_CTX c) {
    {   /* 0070e910 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x70e910u; recomp_jump(c, 0x70e911u); return;
}
__attribute__((noinline)) void fn_0070e911(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0070e911 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 0070e917 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0070e919 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0070e91d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e91e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0070e920 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0070e924 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e925 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 0070e926 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 0070e92e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e931u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e92eu; recomp_jump(c, 0x70e931u); return;
}
__attribute__((noinline)) void fn_0070e931(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0070e931 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0070e935 ADD ESP,0x14 */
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
    {   /* 0070e938 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x70e93bu; recomp_jump(c, 0x70e941u); return; }  /* 0070e93b JNE 0x70e941 */
    c->eip = 0x70e93bu; recomp_jump(c, 0x70e93du); return;
}
__attribute__((noinline)) void fn_0070e93d(X86 *RECOMP_CTX c) {
    {   /* 0070e93d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70e93fu; recomp_jump(c, 0x70e94au); return;  /* 0070e93f JMP 0x70e94a */
}
__attribute__((noinline)) void fn_0070e941(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1f0u));  /* 0070e941 MOV ECX,dword ptr [EDI + 0x1f0] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070e947 MOV ESI,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x70e947u; recomp_jump(c, 0x70e94au); return;
}
__attribute__((noinline)) void fn_0070e94a(X86 *RECOMP_CTX c) {
    {   /* 0070e94a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0070e94c MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x70e950u; recomp_jump(c, 0x70e95cu); return; }  /* 0070e950 JE 0x70e95c */
    c->eip = 0x70e950u; recomp_jump(c, 0x70e952u); return;
}
__attribute__((noinline)) void fn_0070e952(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0070e952 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0070e955 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e956 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70e95cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e956u; recomp_jump(c, 0x70e95cu); return;
}
__attribute__((noinline)) void fn_0070e95c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0070e95c LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0070e960 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e961 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070e962 MOV ECX,EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0070e964 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 0070e96c CALL 0x78e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x70e971u);
        recomp_call(c, 0x78e590u);
    }
    c->eip = 0x70e96cu; recomp_jump(c, 0x70e971u); return;
}
__attribute__((noinline)) void fn_0070e971(X86 *RECOMP_CTX c) {
    {   /* 0070e971 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0070e973 MOV dword ptr [ESP + 0x24],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x70e97bu; recomp_jump(c, 0x70e993u); return; }  /* 0070e97b JE 0x70e993 */
    c->eip = 0x70e97bu; recomp_jump(c, 0x70e97du); return;
}
__attribute__((noinline)) void fn_0070e97d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0070e97d LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0070e980 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e981 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70e987u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e981u; recomp_jump(c, 0x70e987u); return;
}
__attribute__((noinline)) void fn_0070e987(X86 *RECOMP_CTX c) {
    {   /* 0070e987 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70e989u; recomp_jump(c, 0x70e993u); return; }  /* 0070e989 JNE 0x70e993 */
    c->eip = 0x70e989u; recomp_jump(c, 0x70e98bu); return;
}
__attribute__((noinline)) void fn_0070e98b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070e98b MOV EDX,dword ptr [ESI] */
    {   /* 0070e98d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070e98f MOV ECX,ESI */
    {   /* 0070e991 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70e993u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e991u; recomp_jump(c, 0x70e993u); return;
}
__attribute__((noinline)) void fn_0070e993(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0070e993 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0070e997 INC EBP */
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
    {   /* 0070e998 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70e99au; recomp_jump(c, 0x70e911u); return; }  /* 0070e99a JB 0x70e911 */
    c->eip = 0x70e99au; recomp_jump(c, 0x70e9a0u); return;
}
__attribute__((noinline)) void fn_0070e9a0(X86 *RECOMP_CTX c) {
    {   /* 0070e9a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x70e9a0u; recomp_jump(c, 0x70e9a1u); return;
}
__attribute__((noinline)) void fn_0070e9a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0070e9a1 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0070e9a5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070e9a6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070e9a7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070e9a8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070e9af ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070e9b2 RET */
}
__attribute__((noinline)) void fn_0070e9c0(X86 *RECOMP_CTX c) {
    {   /* 0070e9c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e9c2 PUSH 0x98838b */
        uint32_t v_ = 0x98838bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070e9c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070e9cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070e9ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0070e9d5 SUB ESP,0x10 */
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
    {   /* 0070e9d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e9d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e9da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0070e9db MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0070e9dd MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 0070e9e3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0070e9e5 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070e9e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e9ea PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0070e9ec LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0070e9f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070e9f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0070e9f2 MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0070e9fa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70e9fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70e9fau; recomp_jump(c, 0x70e9fdu); return;
}
__attribute__((noinline)) void fn_0070e9fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0070e9fd MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0070ea01 ADD ESP,0x14 */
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
    {   /* 0070ea04 INC EAX */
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
    c->r[6] = (c->r[3] + 0xc8u);  /* 0070ea05 LEA ESI,dword ptr [EBX + 0xc8] */
    {   /* 0070ea0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070ea0c MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070ea0e MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0070ea12 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ea17u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70ea12u; recomp_jump(c, 0x70ea17u); return;
}
__attribute__((noinline)) void fn_0070ea17(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070ea17 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070ea1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ea1c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070ea1e MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0070ea20 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 0070ea28 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ea2du);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70ea28u; recomp_jump(c, 0x70ea2du); return;
}
__attribute__((noinline)) void fn_0070ea2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0070ea2d MOV EAX,dword ptr [ESP + 0xc] */
    c->r[7] = 0x1u;  /* 0070ea31 MOV EDI,0x1 */
    {   /* 0070ea36 CMP EAX,EDI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ea38u; recomp_jump(c, 0x70eadeu); return; }  /* 0070ea38 JBE 0x70eade */
    c->eip = 0x70ea38u; recomp_jump(c, 0x70ea3eu); return;
}
__attribute__((noinline)) void fn_0070ea3e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0070ea3e MOV EDI,EDI */
    c->eip = 0x70ea3eu; recomp_jump(c, 0x70ea40u); return;
}
__attribute__((noinline)) void fn_0070ea40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0070ea40 MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 0070ea46 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0070ea48 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0070ea4c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ea4d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0070ea4f LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0070ea53 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ea54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 0070ea55 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 0070ea5d CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ea60u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ea5du; recomp_jump(c, 0x70ea60u); return;
}
__attribute__((noinline)) void fn_0070ea60(X86 *RECOMP_CTX c) {
    {   /* 0070ea60 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ea62 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ea67u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70ea62u; recomp_jump(c, 0x70ea67u); return;
}
__attribute__((noinline)) void fn_0070ea67(X86 *RECOMP_CTX c) {
    {   /* 0070ea67 ADD ESP,0x18 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0070ea6a MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0070ea6e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0070ea70 MOV dword ptr [ESP + 0x24],0x0 */
    if (c->eflags_zf) { c->eip = 0x70ea78u; recomp_jump(c, 0x70ea88u); return; }  /* 0070ea78 JE 0x70ea88 */
    c->eip = 0x70ea78u; recomp_jump(c, 0x70ea7au); return;
}
__attribute__((noinline)) void fn_0070ea7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0070ea7a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0070ea7e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0070ea7f MOV ECX,EAX */
    {   /* 0070ea81 CALL 0x7a22b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ea86u);
        recomp_call(c, 0x7a22b0u);
    }
    c->eip = 0x70ea81u; recomp_jump(c, 0x70ea86u); return;
}
__attribute__((noinline)) void fn_0070ea86(X86 *RECOMP_CTX c) {
    c->eip = 0x70ea86u; recomp_jump(c, 0x70ea8au); return;  /* 0070ea86 JMP 0x70ea8a */
}
__attribute__((noinline)) void fn_0070ea88(X86 *RECOMP_CTX c) {
    {   /* 0070ea88 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70ea88u; recomp_jump(c, 0x70ea8au); return;
}
__attribute__((noinline)) void fn_0070ea8a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070ea8a MOVZX EDX,word ptr [ESI + 0xa] */
    {   /* 0070ea8e CMP EDI,EDX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0070ea90 MOV dword ptr [ESP + 0x24],0xffffffff */
    if (c->eflags_cf) { c->eip = 0x70ea98u; recomp_jump(c, 0x70eaabu); return; }  /* 0070ea98 JB 0x70eaab */
    c->eip = 0x70ea98u; recomp_jump(c, 0x70ea9au); return;
}
__attribute__((noinline)) void fn_0070ea9a(X86 *RECOMP_CTX c) {
    {   /* 0070ea9a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0x1u);  /* 0070ea9c LEA ECX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 0070ea9f MOV word ptr [ESI + 0xa],CX */
    if (c->eflags_zf) { c->eip = 0x70eaa3u; recomp_jump(c, 0x70eacbu); return; }  /* 0070eaa3 JE 0x70eacb */
    c->eip = 0x70eaa3u; recomp_jump(c, 0x70eaa5u); return;
}
__attribute__((noinline)) void fn_0070eaa5(X86 *RECOMP_CTX c) {
    {   /* 0070eaa5 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x70eaa9u; recomp_jump(c, 0x70eacbu); return;  /* 0070eaa9 JMP 0x70eacb */
}
__attribute__((noinline)) void fn_0070eaab(X86 *RECOMP_CTX c) {
    {   /* 0070eaab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70eaadu; recomp_jump(c, 0x70eabeu); return; }  /* 0070eaad JE 0x70eabe */
    c->eip = 0x70eaadu; recomp_jump(c, 0x70eaafu); return;
}
__attribute__((noinline)) void fn_0070eaaf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0070eaaf MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0070eab2 CMP dword ptr [EDX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x70eab6u; recomp_jump(c, 0x70eacbu); return; }  /* 0070eab6 JNE 0x70eacb */
    c->eip = 0x70eab6u; recomp_jump(c, 0x70eab8u); return;
}
__attribute__((noinline)) void fn_0070eab8(X86 *RECOMP_CTX c) {
    {   /* 0070eab8 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x70eabcu; recomp_jump(c, 0x70eacbu); return;  /* 0070eabc JMP 0x70eacb */
}
__attribute__((noinline)) void fn_0070eabe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0070eabe MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0070eac1 CMP dword ptr [ECX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x70eac5u; recomp_jump(c, 0x70eacbu); return; }  /* 0070eac5 JE 0x70eacb */
    c->eip = 0x70eac5u; recomp_jump(c, 0x70eac7u); return;
}
__attribute__((noinline)) void fn_0070eac7(X86 *RECOMP_CTX c) {
    {   /* 0070eac7 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x70eac7u; recomp_jump(c, 0x70eacbu); return;
}
__attribute__((noinline)) void fn_0070eacb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0070eacb MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[2] + c->r[7] * 4u), (uint32_t)(c->r[0]));  /* 0070eace MOV dword ptr [EDX + EDI*0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0070ead1 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0070ead5 INC EDI */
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
    {   /* 0070ead6 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70ead8u; recomp_jump(c, 0x70ea40u); return; }  /* 0070ead8 JB 0x70ea40 */
    c->eip = 0x70ead8u; recomp_jump(c, 0x70eadeu); return;
}
__attribute__((noinline)) void fn_0070eade(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0070eade MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0070eae2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070eae3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070eae4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070eae5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070eaec ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070eaef RET */
}
__attribute__((noinline)) void fn_0070eaf0(X86 *RECOMP_CTX c) {
    {   /* 0070eaf0 SUB ESP,0x10 */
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
    {   /* 0070eaf3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eaf4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eaf5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070eaf6 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x220u));  /* 0070eaf8 MOV ECX,dword ptr [ESI + 0x220] */
    c->r[0] = rd32(c->r[1]);  /* 0070eafe MOV EAX,dword ptr [ECX] */
    {   /* 0070eb00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb03 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70eb06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eb03u; recomp_jump(c, 0x70eb06u); return;
}
__attribute__((noinline)) void fn_0070eb06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x220u));  /* 0070eb06 MOV ECX,dword ptr [ESI + 0x220] */
    {   /* 0070eb0c PUSH 0xa3c510 */
        uint32_t v_ = 0xa3c510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb11 CALL 0x70c580 */
        c->r[4] -= 4; wr32(c->r[4], 0x70eb16u);
        recomp_call(c, 0x70c580u);
    }
    c->eip = 0x70eb11u; recomp_jump(c, 0x70eb16u); return;
}
__attribute__((noinline)) void fn_0070eb16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eb16 MOV EAX,dword ptr [ESI + 0x220] */
    c->r[3] = 0x1u;  /* 0070eb1c MOV EBX,0x1 */
    {   /* 0070eb21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0070eb22 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0070eb26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = 0x4u;  /* 0070eb27 MOV EBP,0x4 */
    {   /* 0070eb2c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb2d PUSH 0xad09f4 */
        uint32_t v_ = 0xad09f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 0070eb33 MOV dword ptr [ESP + 0x28],EBP */
    {   /* 0070eb37 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70eb3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eb37u; recomp_jump(c, 0x70eb3au); return;
}
__attribute__((noinline)) void fn_0070eb3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eb3a MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070eb40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0070eb41 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0070eb45 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x1e4u);  /* 0070eb46 LEA EDI,dword ptr [ESI + 0x1e4] */
    {   /* 0070eb4c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 0070eb4f MOV dword ptr [ESP + 0x3c],EBX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 0070eb53 MOV dword ptr [ESP + 0x44],EDI */
    {   /* 0070eb57 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70eb5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eb57u; recomp_jump(c, 0x70eb5au); return;
}
__attribute__((noinline)) void fn_0070eb5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eb5a MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070eb60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 0070eb61 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0070eb65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb66 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb67 PUSH 0xad09f8 */
        uint32_t v_ = 0xad09f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[5]));  /* 0070eb6d MOV dword ptr [ESP + 0x50],EBP */
    {   /* 0070eb71 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70eb74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eb71u; recomp_jump(c, 0x70eb74u); return;
}
__attribute__((noinline)) void fn_0070eb74(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x1f8u));  /* 0070eb74 MOV EDX,dword ptr [ESI + 0x1f8] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eb7a MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070eb80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0070eb81 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0070eb85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[2]));  /* 0070eb86 MOV dword ptr [ESP + 0x5c],EDX */
    {   /* 0070eb8a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x60u);  /* 0070eb8b LEA EDX,dword ptr [ESP + 0x60] */
    {   /* 0070eb8f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eb90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[5]));  /* 0070eb91 MOV dword ptr [ESP + 0x64],EBP */
    {   /* 0070eb95 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70eb98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eb95u; recomp_jump(c, 0x70eb98u); return;
}
__attribute__((noinline)) void fn_0070eb98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad09f8u);  /* 0070eb98 MOV EAX,dword ptr [0xad09f8] */
    {   /* 0070eb9d ADD ESP,0x50 */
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
    {   /* 0070eba0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70eba2u; recomp_jump(c, 0x70ecbdu); return; }  /* 0070eba2 JE 0x70ecbd */
    c->eip = 0x70eba2u; recomp_jump(c, 0x70eba8u); return;
}
__attribute__((noinline)) void fn_0070eba8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eba8 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ebae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0070ebaf LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0070ebb3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ebb4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x4u);  /* 0070ebb5 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0070ebb8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ebb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0070ebba MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 0070ebbe CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ebc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ebbeu; recomp_jump(c, 0x70ebc1u); return;
}
__attribute__((noinline)) void fn_0070ebc1(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x8u);  /* 0070ebc1 LEA EDI,dword ptr [ESI + 0x8] */
    c->r[0] = c->r[7];  /* 0070ebc4 MOV EAX,EDI */
    {   /* 0070ebc6 ADD ESP,0x14 */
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
    c->r[5] = (c->r[0] + 0x1u);  /* 0070ebc9 LEA EBP,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0070ebcc LEA ESP,dword ptr [ESP] */
    c->eip = 0x70ebccu; recomp_jump(c, 0x70ebd0u); return;
}
__attribute__((noinline)) void fn_0070ebd0(X86 *RECOMP_CTX c) {
L_0070ebd0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070ebd0 MOV CL,byte ptr [EAX] */
    {   /* 0070ebd2 INC EAX */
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
    {   /* 0070ebd3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070ebd0u); }  /* 0070ebd5 JNE 0x70ebd0 */
    c->eip = 0x70ebd5u; recomp_jump(c, 0x70ebd7u); return;
}
__attribute__((noinline)) void fn_0070ebd7(X86 *RECOMP_CTX c) {
    {   /* 0070ebd7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ebd8 SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    c->r[1] = (c->r[4] + 0x1cu);  /* 0070ebda LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0070ebde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ebdf INC AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ebe1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1fu);  /* 0070ebe2 LEA EDX,dword ptr [ESP + 0x1f] */
    wr8((c->r[4] + 0x1fu), (uint8_t)((uint8_t)c->r[0]));  /* 0070ebe6 MOV byte ptr [ESP + 0x1f],AL */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ebea MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ebf0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ebf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0070ebf2 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0070ebf6 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ebf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ebf6u; recomp_jump(c, 0x70ebf9u); return;
}
__attribute__((noinline)) void fn_0070ebf9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x27u)));  /* 0070ebf9 MOVZX EDX,byte ptr [ESP + 0x27] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ebfe MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ec04 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0070ec05 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0070ec09 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec0a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec0b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0070ec0d MOV dword ptr [ESP + 0x40],EBX */
    {   /* 0070ec11 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ec14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ec11u; recomp_jump(c, 0x70ec14u); return;
}
__attribute__((noinline)) void fn_0070ec14(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x48u);  /* 0070ec14 LEA EDI,dword ptr [ESI + 0x48] */
    c->r[0] = c->r[7];  /* 0070ec17 MOV EAX,EDI */
    {   /* 0070ec19 ADD ESP,0x28 */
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
    c->r[5] = (c->r[0] + 0x1u);  /* 0070ec1c LEA EBP,dword ptr [EAX + 0x1] */
    ;  /* 0070ec1f NOP */
    c->eip = 0x70ec1fu; recomp_jump(c, 0x70ec20u); return;
}
__attribute__((noinline)) void fn_0070ec20(X86 *RECOMP_CTX c) {
L_0070ec20: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070ec20 MOV CL,byte ptr [EAX] */
    {   /* 0070ec22 INC EAX */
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
    {   /* 0070ec23 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070ec20u); }  /* 0070ec25 JNE 0x70ec20 */
    c->eip = 0x70ec25u; recomp_jump(c, 0x70ec27u); return;
}
__attribute__((noinline)) void fn_0070ec27(X86 *RECOMP_CTX c) {
    {   /* 0070ec27 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec28 SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    c->r[1] = (c->r[4] + 0x1cu);  /* 0070ec2a LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0070ec2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec2f INC AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ec31 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1fu);  /* 0070ec32 LEA EDX,dword ptr [ESP + 0x1f] */
    wr8((c->r[4] + 0x1fu), (uint8_t)((uint8_t)c->r[0]));  /* 0070ec36 MOV byte ptr [ESP + 0x1f],AL */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ec3a MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ec40 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0070ec42 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0070ec46 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ec49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ec46u; recomp_jump(c, 0x70ec49u); return;
}
__attribute__((noinline)) void fn_0070ec49(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x27u)));  /* 0070ec49 MOVZX EDX,byte ptr [ESP + 0x27] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ec4e MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ec54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0070ec55 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0070ec59 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0070ec5d MOV dword ptr [ESP + 0x40],EBX */
    {   /* 0070ec61 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ec64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ec61u; recomp_jump(c, 0x70ec64u); return;
}
__attribute__((noinline)) void fn_0070ec64(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x88u);  /* 0070ec64 LEA EDI,dword ptr [ESI + 0x88] */
    c->r[0] = c->r[7];  /* 0070ec6a MOV EAX,EDI */
    {   /* 0070ec6c ADD ESP,0x28 */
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
    c->r[5] = (c->r[0] + 0x1u);  /* 0070ec6f LEA EBP,dword ptr [EAX + 0x1] */
    c->eip = 0x70ec6fu; recomp_jump(c, 0x70ec72u); return;
}
__attribute__((noinline)) void fn_0070ec72(X86 *RECOMP_CTX c) {
L_0070ec72: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070ec72 MOV CL,byte ptr [EAX] */
    {   /* 0070ec74 INC EAX */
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
    {   /* 0070ec75 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070ec72u); }  /* 0070ec77 JNE 0x70ec72 */
    c->eip = 0x70ec77u; recomp_jump(c, 0x70ec79u); return;
}
__attribute__((noinline)) void fn_0070ec79(X86 *RECOMP_CTX c) {
    {   /* 0070ec79 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec7a SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    c->r[1] = (c->r[4] + 0x1cu);  /* 0070ec7c LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0070ec80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec81 INC AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ec83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1fu);  /* 0070ec84 LEA EDX,dword ptr [ESP + 0x1f] */
    wr8((c->r[4] + 0x1fu), (uint8_t)((uint8_t)c->r[0]));  /* 0070ec88 MOV byte ptr [ESP + 0x1f],AL */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ec8c MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ec92 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ec93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0070ec94 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0070ec98 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ec9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ec98u; recomp_jump(c, 0x70ec9bu); return;
}
__attribute__((noinline)) void fn_0070ec9b(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x27u)));  /* 0070ec9b MOVZX EDX,byte ptr [ESP + 0x27] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eca0 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070eca6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0070eca7 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0070ecab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ecac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ecad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ecae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0070ecaf MOV dword ptr [ESP + 0x40],EBX */
    {   /* 0070ecb3 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ecb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ecb3u; recomp_jump(c, 0x70ecb6u); return;
}
__attribute__((noinline)) void fn_0070ecb6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0070ecb6 MOV EDI,dword ptr [ESP + 0x44] */
    {   /* 0070ecba ADD ESP,0x28 */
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
    c->eip = 0x70ecbau; recomp_jump(c, 0x70ecbdu); return;
}
__attribute__((noinline)) void fn_0070ecbd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x220u));  /* 0070ecbd MOV ESI,dword ptr [ESI + 0x220] */
    c->r[0] = rd32(c->r[6]);  /* 0070ecc3 MOV EAX,dword ptr [ESI] */
    {   /* 0070ecc5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0070ecc7 MOV CL,byte ptr [EDI] */
    {   /* 0070ecc9 XOR CL,BL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070eccb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070eccc MOV ECX,ESI */
    {   /* 0070ecce CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ecd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ecceu; recomp_jump(c, 0x70ecd1u); return;
}
__attribute__((noinline)) void fn_0070ecd1(X86 *RECOMP_CTX c) {
    {   /* 0070ecd1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070ecd2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070ecd3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070ecd4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070ecd5 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070ecd8 RET */
}
__attribute__((noinline)) void fn_0070ece0(X86 *RECOMP_CTX c) {
    {   /* 0070ece0 SUB ESP,0x8 */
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
    {   /* 0070ece3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ece4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070ece5 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x210u));  /* 0070ece7 MOV EAX,dword ptr [ESI + 0x210] */
    {   /* 0070eced PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0070ecef LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070ecf3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ecf4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070ecf6 LEA EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0070ecfa MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ecfe MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ed04 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ed05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 0070ed06 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0070ed0e CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ed11u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ed0eu; recomp_jump(c, 0x70ed11u); return;
}
__attribute__((noinline)) void fn_0070ed11(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070ed11 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070ed15 ADD ESP,0x14 */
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
    {   /* 0070ed18 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ed1a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ed1cu; recomp_jump(c, 0x70ed3au); return; }  /* 0070ed1c JBE 0x70ed3a */
    c->eip = 0x70ed1cu; recomp_jump(c, 0x70ed1eu); return;
}
__attribute__((noinline)) void fn_0070ed1e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0070ed1e MOV EDI,EDI */
    c->eip = 0x70ed1eu; recomp_jump(c, 0x70ed20u); return;
}
__attribute__((noinline)) void fn_0070ed20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 0070ed20 MOV ECX,dword ptr [ESI + 0x208] */
    c->r[2] = rd32((c->r[1] + c->r[7] * 4u));  /* 0070ed26 MOV EDX,dword ptr [ECX + EDI*0x4] */
    c->r[0] = rd32(c->r[6]);  /* 0070ed29 MOV EAX,dword ptr [ESI] */
    {   /* 0070ed2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070ed2c MOV ECX,ESI */
    {   /* 0070ed2e CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x70ed31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ed2eu; recomp_jump(c, 0x70ed31u); return;
}
__attribute__((noinline)) void fn_0070ed31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0070ed31 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0070ed35 INC EDI */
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
    {   /* 0070ed36 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70ed38u; recomp_jump(c, 0x70ed20u); return; }  /* 0070ed38 JB 0x70ed20 */
    c->eip = 0x70ed38u; recomp_jump(c, 0x70ed3au); return;
}
__attribute__((noinline)) void fn_0070ed3a(X86 *RECOMP_CTX c) {
    {   /* 0070ed3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070ed3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070ed3c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070ed3f RET */
}
__attribute__((noinline)) void fn_0070ed50(X86 *RECOMP_CTX c) {
    {   /* 0070ed50 SUB ESP,0x8 */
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
    {   /* 0070ed53 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ed54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ed55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070ed56 MOV ESI,ECX */
    {   /* 0070ed58 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0xc8u);  /* 0070ed59 LEA EBP,dword ptr [ESI + 0xc8] */
    {   /* 0070ed5f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0070ed61 MOV ECX,EBP */
    {   /* 0070ed63 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ed68u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70ed63u; recomp_jump(c, 0x70ed68u); return;
}
__attribute__((noinline)) void fn_0070ed68(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070ed68 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070ed6c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ed6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ed6f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0070ed70 MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0070ed72 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 0070ed76 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ed7bu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70ed76u; recomp_jump(c, 0x70ed7bu); return;
}
__attribute__((noinline)) void fn_0070ed7b(X86 *RECOMP_CTX c) {
    {   /* 0070ed7b CMP dword ptr [ESI + 0x1f8],EDI */
        uint32_t ad_ = (c->r[6] + 0x1f8u);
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0070ed81 MOV dword ptr [ESP + 0x10],EDI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ed85u; recomp_jump(c, 0x70ee16u); return; }  /* 0070ed85 JBE 0x70ee16 */
    c->eip = 0x70ed85u; recomp_jump(c, 0x70ed8bu); return;
}
__attribute__((noinline)) void fn_0070ed8b(X86 *RECOMP_CTX c) {
    c->eip = 0x70ed8bu; recomp_jump(c, 0x70ed90u); return;  /* 0070ed8b JMP 0x70ed90 */
}
__attribute__((noinline)) void fn_0070ed90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1f0u));  /* 0070ed90 MOV ECX,dword ptr [ESI + 0x1f0] */
    c->r[1] = rd32((c->r[1] + c->r[7] * 4u));  /* 0070ed96 MOV ECX,dword ptr [ECX + EDI*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070ed99 MOV EDX,dword ptr [ECX] */
    {   /* 0070ed9b CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ed9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ed9bu; recomp_jump(c, 0x70ed9eu); return;
}
__attribute__((noinline)) void fn_0070ed9e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0070ed9e MOV EBX,EAX */
    {   /* 0070eda0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0070eda2 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x70eda6u; recomp_jump(c, 0x70ee03u); return; }  /* 0070eda6 JE 0x70ee03 */
    c->eip = 0x70eda6u; recomp_jump(c, 0x70eda8u); return;
}
__attribute__((noinline)) void fn_0070eda8(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xd2u)));  /* 0070eda8 MOVZX EDX,word ptr [ESI + 0xd2] */
    {   /* 0070edaf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070edb1 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70edb3u; recomp_jump(c, 0x70edd2u); return; }  /* 0070edb3 JBE 0x70edd2 */
    c->eip = 0x70edb3u; recomp_jump(c, 0x70edb5u); return;
}
__attribute__((noinline)) void fn_0070edb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xccu));  /* 0070edb5 MOV ECX,dword ptr [ESI + 0xcc] */
    c->eip = 0x70edbbu; recomp_jump(c, 0x70edc0u); return;  /* 0070edbb JMP 0x70edc0 */
}
__attribute__((noinline)) void fn_0070edc0(X86 *RECOMP_CTX c) {
    {   /* 0070edc0 CMP EBX,dword ptr [ECX] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70edc2u; recomp_jump(c, 0x70edceu); return; }  /* 0070edc2 JE 0x70edce */
    c->eip = 0x70edc2u; recomp_jump(c, 0x70edc4u); return;
}
__attribute__((noinline)) void fn_0070edc4(X86 *RECOMP_CTX c) {
    {   /* 0070edc4 INC EAX */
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
    {   /* 0070edc5 ADD ECX,0x4 */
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
    {   /* 0070edc8 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x70edcau; recomp_jump(c, 0x70edc0u); return; }  /* 0070edca JB 0x70edc0 */
    c->eip = 0x70edcau; recomp_jump(c, 0x70edccu); return;
}
__attribute__((noinline)) void fn_0070edcc(X86 *RECOMP_CTX c) {
    c->eip = 0x70edccu; recomp_jump(c, 0x70edd2u); return;  /* 0070edcc JMP 0x70edd2 */
}
__attribute__((noinline)) void fn_0070edce(X86 *RECOMP_CTX c) {
    {   /* 0070edce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70edd0u; recomp_jump(c, 0x70ee03u); return; }  /* 0070edd0 JNE 0x70ee03 */
    c->eip = 0x70edd0u; recomp_jump(c, 0x70edd2u); return;
}
__attribute__((noinline)) void fn_0070edd2(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[5] + 0xau)));  /* 0070edd2 MOVZX EDI,word ptr [EBP + 0xa] */
    c->r[0] = (uint32_t)(rd16((c->r[5] + 0x8u)));  /* 0070edd6 MOVZX EAX,word ptr [EBP + 0x8] */
    {   /* 0070edda CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70eddcu; recomp_jump(c, 0x70edecu); return; }  /* 0070eddc JB 0x70edec */
    c->eip = 0x70eddcu; recomp_jump(c, 0x70eddeu); return;
}
__attribute__((noinline)) void fn_0070edde(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[5] + 0xeu)));  /* 0070edde MOVZX ECX,word ptr [EBP + 0xe] */
    {   /* 0070ede2 ADD ECX,EDI */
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
    {   /* 0070ede4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0070ede5 MOV ECX,EBP */
    {   /* 0070ede7 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70edecu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x70ede7u; recomp_jump(c, 0x70edecu); return;
}
__attribute__((noinline)) void fn_0070edec(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 0070edec LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070edf0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070edf1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0070edf2 MOV ECX,EBP */
    {   /* 0070edf4 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70edf9u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70edf4u; recomp_jump(c, 0x70edf9u); return;
}
__attribute__((noinline)) void fn_0070edf9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0070edf9 MOV EDI,dword ptr [ESP + 0x10] */
    wr32(c->r[3], (uint32_t)(0x0u));  /* 0070edfd MOV dword ptr [EBX],0x0 */
    c->eip = 0x70edfdu; recomp_jump(c, 0x70ee03u); return;
}
__attribute__((noinline)) void fn_0070ee03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f8u));  /* 0070ee03 MOV EAX,dword ptr [ESI + 0x1f8] */
    {   /* 0070ee09 INC EDI */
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
    {   /* 0070ee0a CMP EDI,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0070ee0c MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_cf) { c->eip = 0x70ee10u; recomp_jump(c, 0x70ed90u); return; }  /* 0070ee10 JB 0x70ed90 */
    c->eip = 0x70ee10u; recomp_jump(c, 0x70ee16u); return;
}
__attribute__((noinline)) void fn_0070ee16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f8u));  /* 0070ee16 MOV EAX,dword ptr [ESI + 0x1f8] */
    {   /* 0070ee1c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ee1e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ee20u; recomp_jump(c, 0x70ee55u); return; }  /* 0070ee20 JBE 0x70ee55 */
    c->eip = 0x70ee20u; recomp_jump(c, 0x70ee22u); return;
}
__attribute__((noinline)) void fn_0070ee22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f0u));  /* 0070ee22 MOV EAX,dword ptr [ESI + 0x1f0] */
    c->r[1] = rd32((c->r[0] + c->r[3] * 4u));  /* 0070ee28 MOV ECX,dword ptr [EAX + EBX*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070ee2b MOV EDX,dword ptr [ECX] */
    {   /* 0070ee2d CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ee30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ee2du; recomp_jump(c, 0x70ee30u); return;
}
__attribute__((noinline)) void fn_0070ee30(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070ee30 MOV EDI,EAX */
    {   /* 0070ee32 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70ee34u; recomp_jump(c, 0x70ee4au); return; }  /* 0070ee34 JE 0x70ee4a */
    c->eip = 0x70ee34u; recomp_jump(c, 0x70ee36u); return;
}
__attribute__((noinline)) void fn_0070ee36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f0u));  /* 0070ee36 MOV EAX,dword ptr [ESI + 0x1f0] */
    c->r[1] = rd32((c->r[0] + c->r[3] * 4u));  /* 0070ee3c MOV ECX,dword ptr [EAX + EBX*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070ee3f MOV EDX,dword ptr [ECX] */
    c->r[5] = rd32(c->r[7]);  /* 0070ee41 MOV EBP,dword ptr [EDI] */
    {   /* 0070ee43 CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ee46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ee43u; recomp_jump(c, 0x70ee46u); return;
}
__attribute__((noinline)) void fn_0070ee46(X86 *RECOMP_CTX c) {
    {   /* 0070ee46 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0070ee48 MOV dword ptr [EDI],EAX */
    c->eip = 0x70ee48u; recomp_jump(c, 0x70ee4au); return;
}
__attribute__((noinline)) void fn_0070ee4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f8u));  /* 0070ee4a MOV EAX,dword ptr [ESI + 0x1f8] */
    {   /* 0070ee50 INC EBX */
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
    {   /* 0070ee51 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70ee53u; recomp_jump(c, 0x70ee22u); return; }  /* 0070ee53 JB 0x70ee22 */
    c->eip = 0x70ee53u; recomp_jump(c, 0x70ee55u); return;
}
__attribute__((noinline)) void fn_0070ee55(X86 *RECOMP_CTX c) {
    {   /* 0070ee55 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070ee56 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070ee57 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070ee58 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070ee59 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070ee5c RET */
}
__attribute__((noinline)) void fn_0070ee60(X86 *RECOMP_CTX c) {
    {   /* 0070ee60 SUB ESP,0x8 */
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
    {   /* 0070ee63 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ee64 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070ee65 MOV ESI,ECX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xd2u)));  /* 0070ee67 MOVZX EAX,word ptr [ESI + 0xd2] */
    {   /* 0070ee6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0070ee70 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0070ee74 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ee75 DEC EAX */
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
    {   /* 0070ee76 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0070ee78 LEA EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0070ee7c MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070ee80 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070ee86 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ee87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0070ee88 MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 0070ee90 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ee93u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ee90u; recomp_jump(c, 0x70ee93u); return;
}
__attribute__((noinline)) void fn_0070ee93(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 0070ee93 MOV EDI,0x1 */
    {   /* 0070ee98 ADD ESP,0x14 */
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
    {   /* 0070ee9b CMP word ptr [ESI + 0xd2],DI */
        uint32_t ad_ = (c->r[6] + 0xd2u);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70eea2u; recomp_jump(c, 0x70eee2u); return; }  /* 0070eea2 JBE 0x70eee2 */
    c->eip = 0x70eea2u; recomp_jump(c, 0x70eea4u); return;
}
__attribute__((noinline)) void fn_0070eea4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xccu));  /* 0070eea4 MOV EAX,dword ptr [ESI + 0xcc] */
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 0070eeaa MOV ECX,dword ptr [EAX + EDI*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070eead MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070eeaf MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070eeb5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0070eeb7 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070eebb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0070eebc MOV dword ptr [ESP + 0x10],EDX */
    {   /* 0070eec0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070eec2 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070eec6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eec7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 0070eec8 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0070eed0 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70eed3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eed0u; recomp_jump(c, 0x70eed3u); return;
}
__attribute__((noinline)) void fn_0070eed3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xd2u)));  /* 0070eed3 MOVZX EAX,word ptr [ESI + 0xd2] */
    {   /* 0070eeda ADD ESP,0x14 */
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
    {   /* 0070eedd INC EDI */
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
    {   /* 0070eede CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70eee0u; recomp_jump(c, 0x70eea4u); return; }  /* 0070eee0 JB 0x70eea4 */
    c->eip = 0x70eee0u; recomp_jump(c, 0x70eee2u); return;
}
__attribute__((noinline)) void fn_0070eee2(X86 *RECOMP_CTX c) {
    {   /* 0070eee2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070eee3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070eee4 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070eee7 RET */
}
__attribute__((noinline)) void fn_0070eef0(X86 *RECOMP_CTX c) {
    {   /* 0070eef0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eef1 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070eef6 MOV ESI,ECX */
    {   /* 0070eef8 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70eefeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eef8u; recomp_jump(c, 0x70eefeu); return;
}
__attribute__((noinline)) void fn_0070eefe(X86 *RECOMP_CTX c) {
    {   /* 0070eefe CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x70ef04u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70eefeu; recomp_jump(c, 0x70ef04u); return;
}
__attribute__((noinline)) void fn_0070ef04(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4867cu);  /* 0070ef04 MOV EDX,dword ptr [0xb4867c] */
    {   /* 0070ef0a INC EDX */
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
    c->r[1] = (c->r[6] + 0x1ecu);  /* 0070ef0b LEA ECX,dword ptr [ESI + 0x1ec] */
    wr32(0xb48678u, (uint32_t)(c->r[0]));  /* 0070ef11 MOV dword ptr [0xb48678],EAX */
    wr32(0xb4867cu, (uint32_t)(c->r[2]));  /* 0070ef16 MOV dword ptr [0xb4867c],EDX */
    {   /* 0070ef1c CALL 0x70dd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ef21u);
        recomp_call(c, 0x70dd10u);
    }
    c->eip = 0x70ef1cu; recomp_jump(c, 0x70ef21u); return;
}
__attribute__((noinline)) void fn_0070ef21(X86 *RECOMP_CTX c) {
    {   /* 0070ef21 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x22cu), (uint32_t)(c->r[0]));  /* 0070ef23 MOV dword ptr [ESI + 0x22c],EAX */
    wr32((c->r[6] + 0x23cu), (uint32_t)(c->r[0]));  /* 0070ef29 MOV dword ptr [ESI + 0x23c],EAX */
    wr32((c->r[6] + 0x230u), (uint32_t)(c->r[0]));  /* 0070ef2f MOV dword ptr [ESI + 0x230],EAX */
    wr32((c->r[6] + 0x240u), (uint32_t)(c->r[0]));  /* 0070ef35 MOV dword ptr [ESI + 0x240],EAX */
    c->r[1] = rd32(0xb4867cu);  /* 0070ef3b MOV ECX,dword ptr [0xb4867c] */
    {   /* 0070ef41 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ef42 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xb4867cu, (uint32_t)(c->r[1]));  /* 0070ef43 MOV dword ptr [0xb4867c],ECX */
    if (!c->eflags_zf) { c->eip = 0x70ef49u; recomp_jump(c, 0x70ef50u); return; }  /* 0070ef49 JNE 0x70ef50 */
    c->eip = 0x70ef49u; recomp_jump(c, 0x70ef4bu); return;
}
__attribute__((noinline)) void fn_0070ef4b(X86 *RECOMP_CTX c) {
    wr32(0xb48678u, (uint32_t)(c->r[0]));  /* 0070ef4b MOV dword ptr [0xb48678],EAX */
    c->eip = 0x70ef4bu; recomp_jump(c, 0x70ef50u); return;
}
__attribute__((noinline)) void fn_0070ef50(X86 *RECOMP_CTX c) {
    {   /* 0070ef50 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ef55 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x70ef5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ef55u; recomp_jump(c, 0x70ef5bu); return;
}
__attribute__((noinline)) void fn_0070ef5b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070ef5b RET */
}
__attribute__((noinline)) void fn_0070ef60(X86 *RECOMP_CTX c) {
    {   /* 0070ef60 SUB ESP,0x8 */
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
    {   /* 0070ef63 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070ef64 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070ef66 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070ef6c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0070ef6e LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0070ef72 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ef73 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 0070ef75 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0070ef79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ef7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0070ef7b MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 0070ef83 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ef86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ef83u; recomp_jump(c, 0x70ef86u); return;
}
__attribute__((noinline)) void fn_0070ef86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070ef86 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0070ef8a ADD ESP,0x14 */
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
    {   /* 0070ef8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x70ef8fu; recomp_jump(c, 0x70efd3u); return; }  /* 0070ef8f JLE 0x70efd3 */
    c->eip = 0x70ef8fu; recomp_jump(c, 0x70ef91u); return;
}
__attribute__((noinline)) void fn_0070ef91(X86 *RECOMP_CTX c) {
    {   /* 0070ef91 INC EAX */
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
    {   /* 0070ef92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ef93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ef94 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ef99u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70ef94u; recomp_jump(c, 0x70ef99u); return;
}
__attribute__((noinline)) void fn_0070ef99(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0070ef99 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0070ef9d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0070ef9f LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0070efa3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0070efa4 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0070efa8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0070efa9 MOV dword ptr [EDI],EAX */
    c->r[1] = rd32((c->r[6] + 0x21cu));  /* 0070efab MOV ECX,dword ptr [ESI + 0x21c] */
    {   /* 0070efb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070efb2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 0070efb3 MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 0070efbb CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70efbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70efbbu; recomp_jump(c, 0x70efbeu); return;
}
__attribute__((noinline)) void fn_0070efbe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070efbe MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0070efc0 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0070efc4 ADD ESP,0x18 */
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
    {   /* 0070efc7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[1] + c->r[0]), (uint8_t)(0x0u));  /* 0070efc8 MOV byte ptr [ECX + EAX*0x1],0x0 */
    {   /* 0070efcc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070efcd ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070efd0 RET 0x4 */
}
__attribute__((noinline)) void fn_0070efd3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0070efd3 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(c->r[2], (uint32_t)(0x0u));  /* 0070efd7 MOV dword ptr [EDX],0x0 */
    {   /* 0070efdd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070efde ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070efe1 RET 0x4 */
}
__attribute__((noinline)) void fn_0070eff0(X86 *RECOMP_CTX c) {
    {   /* 0070eff0 SUB ESP,0x8 */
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
    {   /* 0070eff3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070eff4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070eff5 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070eff7 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070effd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0070efff LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070f003 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f004 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070f006 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070f00a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f00b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 0070f00c MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0070f014 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f017u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f014u; recomp_jump(c, 0x70f017u); return;
}
__attribute__((noinline)) void fn_0070f017(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0070f017 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0070f01b MOV EDI,dword ptr [ESP + 0x28] */
    c->r[6] = rd32((c->r[6] + 0x21cu));  /* 0070f01f MOV ESI,dword ptr [ESI + 0x21c] */
    {   /* 0070f025 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0070f027 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0070f02b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f02c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f02d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f02e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1u));  /* 0070f02f MOV dword ptr [ESP + 0x34],0x1 */
    {   /* 0070f037 CALL dword ptr [ESI + 0x4] */
        uint32_t t_ = rd32((c->r[6] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f03au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f037u; recomp_jump(c, 0x70f03au); return;
}
__attribute__((noinline)) void fn_0070f03a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0070f03a MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0070f03e ADD ESP,0x28 */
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
    wr8((c->r[2] + c->r[7]), (uint8_t)(0x0u));  /* 0070f041 MOV byte ptr [EDX + EDI*0x1],0x0 */
    {   /* 0070f045 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f046 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070f047 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070f04a RET 0x4 */
}
__attribute__((noinline)) void fn_0070f050(X86 *RECOMP_CTX c) {
    {   /* 0070f050 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f051 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f052 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0070f053 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0070f057 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0070f059 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x70f05bu; recomp_jump(c, 0x70f071u); return; }  /* 0070f05b JE 0x70f071 */
    c->eip = 0x70f05bu; recomp_jump(c, 0x70f05du); return;
}
__attribute__((noinline)) void fn_0070f05d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0070f05d MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0070f05f LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x70f05fu; recomp_jump(c, 0x70f062u); return;
}
__attribute__((noinline)) void fn_0070f062(X86 *RECOMP_CTX c) {
L_0070f062: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0070f062 MOV CL,byte ptr [EAX] */
    {   /* 0070f064 INC EAX */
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
    {   /* 0070f065 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0070f062u); }  /* 0070f067 JNE 0x70f062 */
    c->eip = 0x70f067u; recomp_jump(c, 0x70f069u); return;
}
__attribute__((noinline)) void fn_0070f069(X86 *RECOMP_CTX c) {
    {   /* 0070f069 SUB EAX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0070f06b MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x70f06fu; recomp_jump(c, 0x70f079u); return;  /* 0070f06f JMP 0x70f079 */
}
__attribute__((noinline)) void fn_0070f071(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0070f071 MOV dword ptr [ESP + 0x10],0x0 */
    c->eip = 0x70f071u; recomp_jump(c, 0x70f079u); return;
}
__attribute__((noinline)) void fn_0070f079(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070f079 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070f07f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0070f081 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0070f085 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f086 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0070f088 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0070f08c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f08d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0070f08e MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 0070f096 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f099u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f096u; recomp_jump(c, 0x70f099u); return;
}
__attribute__((noinline)) void fn_0070f099(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0070f099 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0070f09d ADD ESP,0x14 */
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
    {   /* 0070f0a0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70f0a2u; recomp_jump(c, 0x70f0c2u); return; }  /* 0070f0a2 JBE 0x70f0c2 */
    c->eip = 0x70f0a2u; recomp_jump(c, 0x70f0a4u); return;
}
__attribute__((noinline)) void fn_0070f0a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0070f0a4 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0070f0aa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0070f0ac LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0070f0b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f0b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f0b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f0b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 0070f0b4 MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 0070f0bc CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f0bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f0bcu; recomp_jump(c, 0x70f0bfu); return;
}
__attribute__((noinline)) void fn_0070f0bf(X86 *RECOMP_CTX c) {
    {   /* 0070f0bf ADD ESP,0x14 */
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
    c->eip = 0x70f0bfu; recomp_jump(c, 0x70f0c2u); return;
}
__attribute__((noinline)) void fn_0070f0c2(X86 *RECOMP_CTX c) {
    {   /* 0070f0c2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f0c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070f0c4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070f0c5 RET 0x4 */
}
__attribute__((noinline)) void fn_0070f0d0(X86 *RECOMP_CTX c) {
    {   /* 0070f0d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070f0d1 MOV ESI,ECX */
    {   /* 0070f0d3 CALL 0x70ddc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f0d8u);
        recomp_call(c, 0x70ddc0u);
    }
    c->eip = 0x70f0d3u; recomp_jump(c, 0x70f0d8u); return;
}
__attribute__((noinline)) void fn_0070f0d8(X86 *RECOMP_CTX c) {
    {   /* 0070f0d8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f0ddu; recomp_jump(c, 0x70f0e8u); return; }  /* 0070f0dd JE 0x70f0e8 */
    c->eip = 0x70f0ddu; recomp_jump(c, 0x70f0dfu); return;
}
__attribute__((noinline)) void fn_0070f0df(X86 *RECOMP_CTX c) {
    {   /* 0070f0df PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f0e0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f0e5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f0e0u; recomp_jump(c, 0x70f0e5u); return;
}
__attribute__((noinline)) void fn_0070f0e5(X86 *RECOMP_CTX c) {
    {   /* 0070f0e5 ADD ESP,0x4 */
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
    c->eip = 0x70f0e5u; recomp_jump(c, 0x70f0e8u); return;
}
__attribute__((noinline)) void fn_0070f0e8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070f0e8 MOV EAX,ESI */
    {   /* 0070f0ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070f0eb RET 0x4 */
}
__attribute__((noinline)) void fn_0070f0f0(X86 *RECOMP_CTX c) {
    {   /* 0070f0f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f0f2 PUSH 0x988402 */
        uint32_t v_ = 0x988402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070f0f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070f0fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070f0fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0070f105 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f106 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f107 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070f109 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f10a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070f10b MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3c538u));  /* 0070f10d MOV dword ptr [ESI],0xa3c538 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0xbu));  /* 0070f113 MOV dword ptr [ESI + 0x4],0xb */
    wr8((c->r[6] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0070f11a MOV byte ptr [ESI + 0x8],BL */
    wr8((c->r[6] + 0x48u), (uint8_t)((uint8_t)c->r[3]));  /* 0070f11d MOV byte ptr [ESI + 0x48],BL */
    wr8((c->r[6] + 0x88u), (uint8_t)((uint8_t)c->r[3]));  /* 0070f120 MOV byte ptr [ESI + 0x88],BL */
    c->r[0] = 0x1u;  /* 0070f126 MOV EAX,0x1 */
    {   /* 0070f12b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0070f12c MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[6] + 0xc8u), (uint32_t)(0xa3c378u));  /* 0070f130 MOV dword ptr [ESI + 0xc8],0xa3c378 */
    wr16((c->r[6] + 0xd0u), (uint16_t)((uint16_t)c->r[3]));  /* 0070f13a MOV word ptr [ESI + 0xd0],BX */
    wr16((c->r[6] + 0xd6u), (uint16_t)((uint16_t)c->r[0]));  /* 0070f141 MOV word ptr [ESI + 0xd6],AX */
    wr16((c->r[6] + 0xd2u), (uint16_t)((uint16_t)c->r[3]));  /* 0070f148 MOV word ptr [ESI + 0xd2],BX */
    wr16((c->r[6] + 0xd4u), (uint16_t)((uint16_t)c->r[3]));  /* 0070f14f MOV word ptr [ESI + 0xd4],BX */
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[3]));  /* 0070f156 MOV dword ptr [ESI + 0xcc],EBX */
    c->r[1] = 0xa3c3d4u;  /* 0070f15c MOV ECX,0xa3c3d4 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0070f161 MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[6] + 0x1ecu), (uint32_t)(c->r[1]));  /* 0070f165 MOV dword ptr [ESI + 0x1ec],ECX */
    wr32((c->r[6] + 0x1f4u), (uint32_t)(c->r[3]));  /* 0070f16b MOV dword ptr [ESI + 0x1f4],EBX */
    wr32((c->r[6] + 0x200u), (uint32_t)(0x400u));  /* 0070f171 MOV dword ptr [ESI + 0x200],0x400 */
    wr32((c->r[6] + 0x1f8u), (uint32_t)(c->r[3]));  /* 0070f17b MOV dword ptr [ESI + 0x1f8],EBX */
    wr32((c->r[6] + 0x1fcu), (uint32_t)(c->r[3]));  /* 0070f181 MOV dword ptr [ESI + 0x1fc],EBX */
    wr32((c->r[6] + 0x1f0u), (uint32_t)(c->r[3]));  /* 0070f187 MOV dword ptr [ESI + 0x1f0],EBX */
    wr32((c->r[6] + 0x204u), (uint32_t)(c->r[1]));  /* 0070f18d MOV dword ptr [ESI + 0x204],ECX */
    wr32((c->r[6] + 0x20cu), (uint32_t)(c->r[3]));  /* 0070f193 MOV dword ptr [ESI + 0x20c],EBX */
    wr32((c->r[6] + 0x218u), (uint32_t)(c->r[0]));  /* 0070f199 MOV dword ptr [ESI + 0x218],EAX */
    wr32((c->r[6] + 0x210u), (uint32_t)(c->r[3]));  /* 0070f19f MOV dword ptr [ESI + 0x210],EBX */
    wr32((c->r[6] + 0x214u), (uint32_t)(c->r[3]));  /* 0070f1a5 MOV dword ptr [ESI + 0x214],EBX */
    wr32((c->r[6] + 0x208u), (uint32_t)(c->r[3]));  /* 0070f1ab MOV dword ptr [ESI + 0x208],EBX */
    wr32((c->r[6] + 0x224u), (uint32_t)(c->r[3]));  /* 0070f1b1 MOV dword ptr [ESI + 0x224],EBX */
    wr32((c->r[6] + 0x228u), (uint32_t)(c->r[3]));  /* 0070f1b7 MOV dword ptr [ESI + 0x228],EBX */
    wr32((c->r[6] + 0x22cu), (uint32_t)(c->r[3]));  /* 0070f1bd MOV dword ptr [ESI + 0x22c],EBX */
    wr32((c->r[6] + 0x234u), (uint32_t)(c->r[3]));  /* 0070f1c3 MOV dword ptr [ESI + 0x234],EBX */
    wr32((c->r[6] + 0x238u), (uint32_t)(c->r[3]));  /* 0070f1c9 MOV dword ptr [ESI + 0x238],EBX */
    wr32((c->r[6] + 0x23cu), (uint32_t)(c->r[3]));  /* 0070f1cf MOV dword ptr [ESI + 0x23c],EBX */
    {   /* 0070f1d5 PUSH 0x94 */
        uint32_t v_ = 0x94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x6u));  /* 0070f1da MOV byte ptr [ESP + 0x20],0x6 */
    wr32((c->r[6] + 0x244u), (uint32_t)(0xa3c37cu));  /* 0070f1df MOV dword ptr [ESI + 0x244],0xa3c37c */
    wr32((c->r[6] + 0x248u), (uint32_t)(0x25u));  /* 0070f1e9 MOV dword ptr [ESI + 0x248],0x25 */
    wr32((c->r[6] + 0x250u), (uint32_t)(c->r[3]));  /* 0070f1f3 MOV dword ptr [ESI + 0x250],EBX */
    {   /* 0070f1f9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f1feu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70f1f9u; recomp_jump(c, 0x70f1feu); return;
}
__attribute__((noinline)) void fn_0070f1fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x248u));  /* 0070f1fe MOV ECX,dword ptr [ESI + 0x248] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0070f204 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 0070f207 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 0070f209 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0070f20b SHR ECX,0x2 */
    {   /* 0070f20e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x24cu), (uint32_t)(c->r[7]));  /* 0070f210 MOV dword ptr [ESI + 0x24c],EDI */
    rep_stosd(c);  /* 0070f216 STOSD.REP */
    c->r[1] = c->r[2];  /* 0070f218 MOV ECX,EDX */
    {   /* 0070f21a ADD ESP,0x4 */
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
    {   /* 0070f21d AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0070f220 STOSB.REP */
    wr32((c->r[6] + 0x244u), (uint32_t)(0xa3c3d8u));  /* 0070f222 MOV dword ptr [ESI + 0x244],0xa3c3d8 */
    wr32((c->r[6] + 0x254u), (uint32_t)(c->r[3]));  /* 0070f22c MOV dword ptr [ESI + 0x254],EBX */
    wr32((c->r[6] + 0x274u), (uint32_t)(c->r[3]));  /* 0070f232 MOV dword ptr [ESI + 0x274],EBX */
    wr32((c->r[6] + 0x278u), (uint32_t)(c->r[3]));  /* 0070f238 MOV dword ptr [ESI + 0x278],EBX */
    wr32((c->r[6] + 0x380u), (uint32_t)(c->r[3]));  /* 0070f23e MOV dword ptr [ESI + 0x380],EBX */
    wr8((c->r[6] + 0x384u), (uint8_t)((uint8_t)c->r[3]));  /* 0070f244 MOV byte ptr [ESI + 0x384],BL */
    wr32((c->r[6] + 0x21cu), (uint32_t)(c->r[3]));  /* 0070f24a MOV dword ptr [ESI + 0x21c],EBX */
    wr32((c->r[6] + 0x220u), (uint32_t)(c->r[3]));  /* 0070f250 MOV dword ptr [ESI + 0x220],EBX */
    c->r[0] = rd32(0xad09f4u);  /* 0070f256 MOV EAX,dword ptr [0xad09f4] */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[0]));  /* 0070f25b MOV dword ptr [ESI + 0xd8],EAX */
    c->r[1] = rd32(0xad09f8u);  /* 0070f261 MOV ECX,dword ptr [0xad09f8] */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[1]));  /* 0070f267 MOV dword ptr [ESI + 0xdc],ECX */
    wr8((c->r[6] + 0x1e4u), (uint8_t)(0x1u));  /* 0070f26d MOV byte ptr [ESI + 0x1e4],0x1 */
    wr8((c->r[6] + 0x1e5u), (uint8_t)(0x1u));  /* 0070f274 MOV byte ptr [ESI + 0x1e5],0x1 */
    wr8((c->r[6] + 0xe0u), (uint8_t)((uint8_t)c->r[3]));  /* 0070f27b MOV byte ptr [ESI + 0xe0],BL */
    c->r[0] = rd32(0xb48534u);  /* 0070f281 MOV EAX,dword ptr [0xb48534] */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x8u));  /* 0070f286 MOV byte ptr [ESP + 0x1c],0x8 */
    c->r[7] = rd32((c->r[6] + 0x254u));  /* 0070f28b MOV EDI,dword ptr [ESI + 0x254] */
    {   /* 0070f291 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 0070f293 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x70f295u; recomp_jump(c, 0x70f2c9u); return; }  /* 0070f295 JE 0x70f2c9 */
    c->eip = 0x70f295u; recomp_jump(c, 0x70f297u); return;
}
__attribute__((noinline)) void fn_0070f297(X86 *RECOMP_CTX c) {
    {   /* 0070f297 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x70f299u; recomp_jump(c, 0x70f2b5u); return; }  /* 0070f299 JE 0x70f2b5 */
    c->eip = 0x70f299u; recomp_jump(c, 0x70f29bu); return;
}
__attribute__((noinline)) void fn_0070f29b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0070f29b LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0070f29e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f29f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70f2a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f29fu; recomp_jump(c, 0x70f2a5u); return;
}
__attribute__((noinline)) void fn_0070f2a5(X86 *RECOMP_CTX c) {
    {   /* 0070f2a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f2a7u; recomp_jump(c, 0x70f2b5u); return; }  /* 0070f2a7 JNE 0x70f2b5 */
    c->eip = 0x70f2a7u; recomp_jump(c, 0x70f2a9u); return;
}
__attribute__((noinline)) void fn_0070f2a9(X86 *RECOMP_CTX c) {
    {   /* 0070f2a9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x70f2abu; recomp_jump(c, 0x70f2b5u); return; }  /* 0070f2ab JE 0x70f2b5 */
    c->eip = 0x70f2abu; recomp_jump(c, 0x70f2adu); return;
}
__attribute__((noinline)) void fn_0070f2ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070f2ad MOV EAX,dword ptr [EDI] */
    {   /* 0070f2af PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f2b1 MOV ECX,EDI */
    {   /* 0070f2b3 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f2b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f2b3u; recomp_jump(c, 0x70f2b5u); return;
}
__attribute__((noinline)) void fn_0070f2b5(X86 *RECOMP_CTX c) {
    {   /* 0070f2b5 CMP EBP,EBX */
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
    wr32((c->r[6] + 0x254u), (uint32_t)(c->r[5]));  /* 0070f2b7 MOV dword ptr [ESI + 0x254],EBP */
    if (c->eflags_zf) { c->eip = 0x70f2bdu; recomp_jump(c, 0x70f2c9u); return; }  /* 0070f2bd JE 0x70f2c9 */
    c->eip = 0x70f2bdu; recomp_jump(c, 0x70f2bfu); return;
}
__attribute__((noinline)) void fn_0070f2bf(X86 *RECOMP_CTX c) {
    {   /* 0070f2bf ADD EBP,0x4 */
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
    {   /* 0070f2c2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f2c3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70f2c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f2c3u; recomp_jump(c, 0x70f2c9u); return;
}
__attribute__((noinline)) void fn_0070f2c9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x230u), (uint32_t)(c->r[3]));  /* 0070f2c9 MOV dword ptr [ESI + 0x230],EBX */
    wr32((c->r[6] + 0x240u), (uint32_t)(c->r[3]));  /* 0070f2cf MOV dword ptr [ESI + 0x240],EBX */
    {   /* 0070f2d5 CALL 0x70d380 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f2dau);
        recomp_call(c, 0x70d380u);
    }
    c->eip = 0x70f2d5u; recomp_jump(c, 0x70f2dau); return;
}
__attribute__((noinline)) void fn_0070f2da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0070f2da MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0x1e8u), (uint32_t)(c->r[0]));  /* 0070f2de MOV dword ptr [ESI + 0x1e8],EAX */
    {   /* 0070f2e4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x260u), (uint32_t)(c->r[3]));  /* 0070f2e5 MOV dword ptr [ESI + 0x260],EBX */
    wr32((c->r[6] + 0x380u), (uint32_t)(c->r[3]));  /* 0070f2eb MOV dword ptr [ESI + 0x380],EBX */
    wr8((c->r[6] + 0x384u), (uint8_t)((uint8_t)c->r[3]));  /* 0070f2f1 MOV byte ptr [ESI + 0x384],BL */
    c->r[0] = c->r[6];  /* 0070f2f7 MOV EAX,ESI */
    {   /* 0070f2f9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070f2fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070f2fb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f2fc MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f303 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f306 RET */
}
__attribute__((noinline)) void fn_0070f310(X86 *RECOMP_CTX c) {
    {   /* 0070f310 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f312 PUSH 0x988472 */
        uint32_t v_ = 0x988472u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070f317 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070f31d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070f31e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070f325 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f326 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070f327 MOV ESI,ECX */
    {   /* 0070f329 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0070f32a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa3c538u));  /* 0070f32e MOV dword ptr [ESI],0xa3c538 */
    c->r[1] = rd32((c->r[6] + 0x21cu));  /* 0070f334 MOV ECX,dword ptr [ESI + 0x21c] */
    {   /* 0070f33a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x6u));  /* 0070f33c MOV dword ptr [ESP + 0x14],0x6 */
    if (c->eflags_zf) { c->eip = 0x70f344u; recomp_jump(c, 0x70f34cu); return; }  /* 0070f344 JE 0x70f34c */
    c->eip = 0x70f344u; recomp_jump(c, 0x70f346u); return;
}
__attribute__((noinline)) void fn_0070f346(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0070f346 MOV EAX,dword ptr [ECX] */
    {   /* 0070f348 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f34a CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f34cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f34au; recomp_jump(c, 0x70f34cu); return;
}
__attribute__((noinline)) void fn_0070f34c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x220u));  /* 0070f34c MOV ECX,dword ptr [ESI + 0x220] */
    {   /* 0070f352 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f354u; recomp_jump(c, 0x70f35cu); return; }  /* 0070f354 JE 0x70f35c */
    c->eip = 0x70f354u; recomp_jump(c, 0x70f356u); return;
}
__attribute__((noinline)) void fn_0070f356(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0070f356 MOV EDX,dword ptr [ECX] */
    {   /* 0070f358 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f35a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f35cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f35au; recomp_jump(c, 0x70f35cu); return;
}
__attribute__((noinline)) void fn_0070f35c(X86 *RECOMP_CTX c) {
    {   /* 0070f35c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f35d MOV ECX,ESI */
    {   /* 0070f35f CALL 0x70e350 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f364u);
        recomp_call(c, 0x70e350u);
    }
    c->eip = 0x70f35fu; recomp_jump(c, 0x70f364u); return;
}
__attribute__((noinline)) void fn_0070f364(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x254u));  /* 0070f364 MOV EDI,dword ptr [ESI + 0x254] */
    {   /* 0070f36a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 0070f36c MOV EBP,dword ptr [0x9eb07c] */
    if (c->eflags_zf) { c->eip = 0x70f372u; recomp_jump(c, 0x70f394u); return; }  /* 0070f372 JE 0x70f394 */
    c->eip = 0x70f372u; recomp_jump(c, 0x70f374u); return;
}
__attribute__((noinline)) void fn_0070f374(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0070f374 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0070f377 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f378 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x70f37au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f378u; recomp_jump(c, 0x70f37au); return;
}
__attribute__((noinline)) void fn_0070f37a(X86 *RECOMP_CTX c) {
    {   /* 0070f37a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f37cu; recomp_jump(c, 0x70f38au); return; }  /* 0070f37c JNE 0x70f38a */
    c->eip = 0x70f37cu; recomp_jump(c, 0x70f37eu); return;
}
__attribute__((noinline)) void fn_0070f37e(X86 *RECOMP_CTX c) {
    {   /* 0070f37e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f380u; recomp_jump(c, 0x70f38au); return; }  /* 0070f380 JE 0x70f38a */
    c->eip = 0x70f380u; recomp_jump(c, 0x70f382u); return;
}
__attribute__((noinline)) void fn_0070f382(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070f382 MOV EDX,dword ptr [EDI] */
    {   /* 0070f384 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f386 MOV ECX,EDI */
    {   /* 0070f388 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f38au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f388u; recomp_jump(c, 0x70f38au); return;
}
__attribute__((noinline)) void fn_0070f38a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x254u), (uint32_t)(0x0u));  /* 0070f38a MOV dword ptr [ESI + 0x254],0x0 */
    c->eip = 0x70f38au; recomp_jump(c, 0x70f394u); return;
}
__attribute__((noinline)) void fn_0070f394(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1e8u));  /* 0070f394 MOV ECX,dword ptr [ESI + 0x1e8] */
    {   /* 0070f39a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f39cu; recomp_jump(c, 0x70f3a4u); return; }  /* 0070f39c JE 0x70f3a4 */
    c->eip = 0x70f39cu; recomp_jump(c, 0x70f39eu); return;
}
__attribute__((noinline)) void fn_0070f39e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0070f39e MOV EAX,dword ptr [ECX] */
    {   /* 0070f3a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f3a2 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f3a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f3a2u; recomp_jump(c, 0x70f3a4u); return;
}
__attribute__((noinline)) void fn_0070f3a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x278u));  /* 0070f3a4 MOV ECX,dword ptr [ESI + 0x278] */
    {   /* 0070f3aa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f3acu; recomp_jump(c, 0x70f3b4u); return; }  /* 0070f3ac JE 0x70f3b4 */
    c->eip = 0x70f3acu; recomp_jump(c, 0x70f3aeu); return;
}
__attribute__((noinline)) void fn_0070f3ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0070f3ae MOV EDX,dword ptr [ECX] */
    {   /* 0070f3b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f3b2 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f3b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f3b2u; recomp_jump(c, 0x70f3b4u); return;
}
__attribute__((noinline)) void fn_0070f3b4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x254u));  /* 0070f3b4 MOV EDI,dword ptr [ESI + 0x254] */
    {   /* 0070f3ba TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x5u));  /* 0070f3bc MOV byte ptr [ESP + 0x18],0x5 */
    if (c->eflags_zf) { c->eip = 0x70f3c1u; recomp_jump(c, 0x70f3d9u); return; }  /* 0070f3c1 JE 0x70f3d9 */
    c->eip = 0x70f3c1u; recomp_jump(c, 0x70f3c3u); return;
}
__attribute__((noinline)) void fn_0070f3c3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0070f3c3 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0070f3c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f3c7 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x70f3c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f3c7u; recomp_jump(c, 0x70f3c9u); return;
}
__attribute__((noinline)) void fn_0070f3c9(X86 *RECOMP_CTX c) {
    {   /* 0070f3c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f3cbu; recomp_jump(c, 0x70f3d9u); return; }  /* 0070f3cb JNE 0x70f3d9 */
    c->eip = 0x70f3cbu; recomp_jump(c, 0x70f3cdu); return;
}
__attribute__((noinline)) void fn_0070f3cd(X86 *RECOMP_CTX c) {
    {   /* 0070f3cd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f3cfu; recomp_jump(c, 0x70f3d9u); return; }  /* 0070f3cf JE 0x70f3d9 */
    c->eip = 0x70f3cfu; recomp_jump(c, 0x70f3d1u); return;
}
__attribute__((noinline)) void fn_0070f3d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070f3d1 MOV EDX,dword ptr [EDI] */
    {   /* 0070f3d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f3d5 MOV ECX,EDI */
    {   /* 0070f3d7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f3d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f3d7u; recomp_jump(c, 0x70f3d9u); return;
}
__attribute__((noinline)) void fn_0070f3d9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x244u);  /* 0070f3d9 LEA ECX,dword ptr [ESI + 0x244] */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x4u));  /* 0070f3df MOV byte ptr [ESP + 0x18],0x4 */
    {   /* 0070f3e4 CALL 0x70ddc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f3e9u);
        recomp_call(c, 0x70ddc0u);
    }
    c->eip = 0x70f3e4u; recomp_jump(c, 0x70f3e9u); return;
}
__attribute__((noinline)) void fn_0070f3e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x234u));  /* 0070f3e9 MOV EAX,dword ptr [ESI + 0x234] */
    {   /* 0070f3ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f3f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f3f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f3f0u; recomp_jump(c, 0x70f3f5u); return;
}
__attribute__((noinline)) void fn_0070f3f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x224u));  /* 0070f3f5 MOV EAX,dword ptr [ESI + 0x224] */
    {   /* 0070f3fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f3fc CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f401u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f3fcu; recomp_jump(c, 0x70f401u); return;
}
__attribute__((noinline)) void fn_0070f401(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 0070f401 MOV EAX,dword ptr [ESI + 0x208] */
    {   /* 0070f407 ADD ESP,0x8 */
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
    {   /* 0070f40a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = 0xa3c3d4u;  /* 0070f40c MOV EBP,0xa3c3d4 */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0070f411 MOV byte ptr [ESP + 0x18],0x1 */
    wr32((c->r[6] + 0x204u), (uint32_t)(c->r[5]));  /* 0070f416 MOV dword ptr [ESI + 0x204],EBP */
    if (c->eflags_zf) { c->eip = 0x70f41cu; recomp_jump(c, 0x70f43bu); return; }  /* 0070f41c JE 0x70f43b */
    c->eip = 0x70f41cu; recomp_jump(c, 0x70f41eu); return;
}
__attribute__((noinline)) void fn_0070f41e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0070f41e MOV ECX,dword ptr [EAX + -0x4] */
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 0070f421 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 0070f424 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f429 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f42a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f42c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f42d CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x70f432u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x70f42du; recomp_jump(c, 0x70f432u); return;
}
__attribute__((noinline)) void fn_0070f432(X86 *RECOMP_CTX c) {
    {   /* 0070f432 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f433 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f438u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f433u; recomp_jump(c, 0x70f438u); return;
}
__attribute__((noinline)) void fn_0070f438(X86 *RECOMP_CTX c) {
    {   /* 0070f438 ADD ESP,0x4 */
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
    c->eip = 0x70f438u; recomp_jump(c, 0x70f43bu); return;
}
__attribute__((noinline)) void fn_0070f43b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f0u));  /* 0070f43b MOV EAX,dword ptr [ESI + 0x1f0] */
    {   /* 0070f441 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x1ecu), (uint32_t)(c->r[5]));  /* 0070f443 MOV dword ptr [ESI + 0x1ec],EBP */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0070f449 MOV byte ptr [ESP + 0x18],0x0 */
    {   /* 0070f44e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x70f44fu; recomp_jump(c, 0x70f46eu); return; }  /* 0070f44f JE 0x70f46e */
    c->eip = 0x70f44fu; recomp_jump(c, 0x70f451u); return;
}
__attribute__((noinline)) void fn_0070f451(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xfffffffcu));  /* 0070f451 MOV EDX,dword ptr [EAX + -0x4] */
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 0070f454 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 0070f457 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f45c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f45d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f45f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f460 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x70f465u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x70f460u; recomp_jump(c, 0x70f465u); return;
}
__attribute__((noinline)) void fn_0070f465(X86 *RECOMP_CTX c) {
    {   /* 0070f465 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f466 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f46bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f466u; recomp_jump(c, 0x70f46bu); return;
}
__attribute__((noinline)) void fn_0070f46b(X86 *RECOMP_CTX c) {
    {   /* 0070f46b ADD ESP,0x4 */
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
    c->eip = 0x70f46bu; recomp_jump(c, 0x70f46eu); return;
}
__attribute__((noinline)) void fn_0070f46e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xccu));  /* 0070f46e MOV EAX,dword ptr [ESI + 0xcc] */
    {   /* 0070f474 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xc8u), (uint32_t)(0xa3c378u));  /* 0070f475 MOV dword ptr [ESI + 0xc8],0xa3c378 */
    {   /* 0070f47f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f484u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f47fu; recomp_jump(c, 0x70f484u); return;
}
__attribute__((noinline)) void fn_0070f484(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0070f484 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0070f488 ADD ESP,0x4 */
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
    {   /* 0070f48b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f48c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f48d MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f494 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f497 RET */
}
__attribute__((noinline)) void fn_0070f4a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0070f4a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070f4a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f4a8 PUSH 0x988488 */
        uint32_t v_ = 0x988488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f4ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070f4ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0070f4b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0070f4b6 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0070f4ba TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070f4bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f4bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070f4be MOV ESI,ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0070f4c0 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x70f4c4u; recomp_jump(c, 0x70f4d0u); return; }  /* 0070f4c4 JE 0x70f4d0 */
    c->eip = 0x70f4c4u; recomp_jump(c, 0x70f4c6u); return;
}
__attribute__((noinline)) void fn_0070f4c6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0070f4c6 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0070f4c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f4ca CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70f4d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f4cau; recomp_jump(c, 0x70f4d0u); return;
}
__attribute__((noinline)) void fn_0070f4d0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x210u));  /* 0070f4d0 MOV EDI,dword ptr [ESI + 0x210] */
    c->r[0] = rd32((c->r[6] + 0x20cu));  /* 0070f4d6 MOV EAX,dword ptr [ESI + 0x20c] */
    {   /* 0070f4dc ADD ESI,0x204 */
        uint32_t a_ = c->r[6], b_ = 0x204u;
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
    {   /* 0070f4e2 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0070f4e4 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_cf) { c->eip = 0x70f4ecu; recomp_jump(c, 0x70f4fbu); return; }  /* 0070f4ec JB 0x70f4fb */
    c->eip = 0x70f4ecu; recomp_jump(c, 0x70f4eeu); return;
}
__attribute__((noinline)) void fn_0070f4ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0070f4ee MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0070f4f1 ADD ECX,EDI */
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
    {   /* 0070f4f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f4f4 MOV ECX,ESI */
    {   /* 0070f4f6 CALL 0x7066e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f4fbu);
        recomp_call(c, 0x7066e0u);
    }
    c->eip = 0x70f4f6u; recomp_jump(c, 0x70f4fbu); return;
}
__attribute__((noinline)) void fn_0070f4fb(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0070f4fb LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0070f4ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f500 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f501 MOV ECX,ESI */
    {   /* 0070f503 CALL 0x78e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f508u);
        recomp_call(c, 0x78e590u);
    }
    c->eip = 0x70f503u; recomp_jump(c, 0x70f508u); return;
}
__attribute__((noinline)) void fn_0070f508(X86 *RECOMP_CTX c) {
    {   /* 0070f508 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0070f50a MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x70f512u; recomp_jump(c, 0x70f52au); return; }  /* 0070f512 JE 0x70f52a */
    c->eip = 0x70f512u; recomp_jump(c, 0x70f514u); return;
}
__attribute__((noinline)) void fn_0070f514(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0070f514 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0070f517 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f518 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70f51eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f518u; recomp_jump(c, 0x70f51eu); return;
}
__attribute__((noinline)) void fn_0070f51e(X86 *RECOMP_CTX c) {
    {   /* 0070f51e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f520u; recomp_jump(c, 0x70f52au); return; }  /* 0070f520 JNE 0x70f52a */
    c->eip = 0x70f520u; recomp_jump(c, 0x70f522u); return;
}
__attribute__((noinline)) void fn_0070f522(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0070f522 MOV EDX,dword ptr [EBX] */
    {   /* 0070f524 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070f526 MOV ECX,EBX */
    {   /* 0070f528 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f52au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f528u; recomp_jump(c, 0x70f52au); return;
}
__attribute__((noinline)) void fn_0070f52a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070f52a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0070f52e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f52f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f530 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f537 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070f538 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070f53b RET 0x4 */
}
__attribute__((noinline)) void fn_0070f540(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0070f540 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070f546 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f548 PUSH 0x988488 */
        uint32_t v_ = 0x988488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070f54e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070f555 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f556 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0070f557 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 0070f55b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0070f55c MOV EDI,ECX */
    c->r[0] = (c->r[4] + 0x1cu);  /* 0070f55e LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070f562 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[7] + 0x244u);  /* 0070f563 LEA EBX,dword ptr [EDI + 0x244] */
    {   /* 0070f569 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070f56a MOV ECX,EBX */
    {   /* 0070f56c CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f571u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x70f56cu; recomp_jump(c, 0x70f571u); return;
}
__attribute__((noinline)) void fn_0070f571(X86 *RECOMP_CTX c) {
    {   /* 0070f571 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f573u; recomp_jump(c, 0x70f58bu); return; }  /* 0070f573 JE 0x70f58b */
    c->eip = 0x70f573u; recomp_jump(c, 0x70f575u); return;
}
__attribute__((noinline)) void fn_0070f575(X86 *RECOMP_CTX c) {
    {   /* 0070f575 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070f577 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f57b MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f582 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f583 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070f584 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070f585 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070f588 RET 0x4 */
}
__attribute__((noinline)) void fn_0070f58b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1f8u));  /* 0070f58b MOV EAX,dword ptr [EDI + 0x1f8] */
    {   /* 0070f591 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f592 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070f593 MOV ECX,EBX */
    {   /* 0070f595 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f59au);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x70f595u; recomp_jump(c, 0x70f59au); return;
}
__attribute__((noinline)) void fn_0070f59a(X86 *RECOMP_CTX c) {
    {   /* 0070f59a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0070f59c MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x70f5a0u; recomp_jump(c, 0x70f5acu); return; }  /* 0070f5a0 JE 0x70f5ac */
    c->eip = 0x70f5a0u; recomp_jump(c, 0x70f5a2u); return;
}
__attribute__((noinline)) void fn_0070f5a2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0070f5a2 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0070f5a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f5a6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70f5acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f5a6u; recomp_jump(c, 0x70f5acu); return;
}
__attribute__((noinline)) void fn_0070f5ac(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x1f8u));  /* 0070f5ac MOV EBX,dword ptr [EDI + 0x1f8] */
    c->r[0] = rd32((c->r[7] + 0x1f4u));  /* 0070f5b2 MOV EAX,dword ptr [EDI + 0x1f4] */
    {   /* 0070f5b8 ADD EDI,0x1ec */
        uint32_t a_ = c->r[7], b_ = 0x1ecu;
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
    {   /* 0070f5be CMP EBX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0070f5c0 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_cf) { c->eip = 0x70f5c8u; recomp_jump(c, 0x70f5d7u); return; }  /* 0070f5c8 JB 0x70f5d7 */
    c->eip = 0x70f5c8u; recomp_jump(c, 0x70f5cau); return;
}
__attribute__((noinline)) void fn_0070f5ca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x14u));  /* 0070f5ca MOV EDX,dword ptr [EDI + 0x14] */
    {   /* 0070f5cd ADD EDX,EBX */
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
    {   /* 0070f5cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f5d0 MOV ECX,EDI */
    {   /* 0070f5d2 CALL 0x7066e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f5d7u);
        recomp_call(c, 0x7066e0u);
    }
    c->eip = 0x70f5d2u; recomp_jump(c, 0x70f5d7u); return;
}
__attribute__((noinline)) void fn_0070f5d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0070f5d7 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070f5db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f5dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f5dd MOV ECX,EDI */
    {   /* 0070f5df CALL 0x78e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f5e4u);
        recomp_call(c, 0x78e590u);
    }
    c->eip = 0x70f5dfu; recomp_jump(c, 0x70f5e4u); return;
}
__attribute__((noinline)) void fn_0070f5e4(X86 *RECOMP_CTX c) {
    {   /* 0070f5e4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0070f5e6 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x70f5eeu; recomp_jump(c, 0x70f606u); return; }  /* 0070f5ee JE 0x70f606 */
    c->eip = 0x70f5eeu; recomp_jump(c, 0x70f5f0u); return;
}
__attribute__((noinline)) void fn_0070f5f0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0070f5f0 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0070f5f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f5f4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70f5fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f5f4u; recomp_jump(c, 0x70f5fau); return;
}
__attribute__((noinline)) void fn_0070f5fa(X86 *RECOMP_CTX c) {
    {   /* 0070f5fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f5fcu; recomp_jump(c, 0x70f606u); return; }  /* 0070f5fc JNE 0x70f606 */
    c->eip = 0x70f5fcu; recomp_jump(c, 0x70f5feu); return;
}
__attribute__((noinline)) void fn_0070f5fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070f5fe MOV EDX,dword ptr [ESI] */
    {   /* 0070f600 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f602 MOV ECX,ESI */
    {   /* 0070f604 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f606u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f604u; recomp_jump(c, 0x70f606u); return;
}
__attribute__((noinline)) void fn_0070f606(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0070f606 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0070f60a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f60b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070f60c MOV AL,0x1 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f60e MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f615 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070f616 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070f619 RET 0x4 */
}
__attribute__((noinline)) void fn_0070f620(X86 *RECOMP_CTX c) {
    {   /* 0070f620 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f622 PUSH 0x9884ab */
        uint32_t v_ = 0x9884abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070f627 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070f62d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070f62e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070f635 SUB ESP,0x114 */
        uint32_t a_ = c->r[4], b_ = 0x114u;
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
    {   /* 0070f63b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f63c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f63d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f63e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070f63f MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070f641 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070f647 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0070f649 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0070f64d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f64e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0070f650 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0070f654 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f655 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x2u));  /* 0070f656 MOV dword ptr [ESP + 0x30],0x2 */
    {   /* 0070f65e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f661u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f65eu; recomp_jump(c, 0x70f661u); return;
}
__attribute__((noinline)) void fn_0070f661(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x28u)));  /* 0070f661 MOVZX EAX,word ptr [ESP + 0x28] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0070f666 SHL EAX,0x2 */
    {   /* 0070f669 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f66a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f66fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70f66au; recomp_jump(c, 0x70f66fu); return;
}
__attribute__((noinline)) void fn_0070f66f(X86 *RECOMP_CTX c) {
    {   /* 0070f66f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070f671 ADD ESP,0x18 */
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
    {   /* 0070f674 CMP word ptr [ESP + 0x14],BX */
        uint32_t ad_ = (c->r[4] + 0x14u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[0];  /* 0070f679 MOV EBP,EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0070f67b MOV dword ptr [ESP + 0x1c],EBP */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70f67fu; recomp_jump(c, 0x70f6f8u); return; }  /* 0070f67f JBE 0x70f6f8 */
    c->eip = 0x70f67fu; recomp_jump(c, 0x70f681u); return;
}
__attribute__((noinline)) void fn_0070f681(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5];  /* 0070f681 MOV EDI,EBP */
    c->eip = 0x70f681u; recomp_jump(c, 0x70f683u); return;
}
__attribute__((noinline)) void fn_0070f683(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070f683 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070f689 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0070f68b LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070f68f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f690 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0070f692 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0070f696 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f697 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0070f698 MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0070f6a0 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f6a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f6a0u; recomp_jump(c, 0x70f6a3u); return;
}
__attribute__((noinline)) void fn_0070f6a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0070f6a3 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070f6a7 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070f6ad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0070f6af LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0070f6b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f6b4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0070f6b5 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0070f6b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f6ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x1u));  /* 0070f6bb MOV dword ptr [ESP + 0x38],0x1 */
    {   /* 0070f6c3 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f6c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f6c3u; recomp_jump(c, 0x70f6c6u); return;
}
__attribute__((noinline)) void fn_0070f6c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0070f6c6 MOV EDX,dword ptr [ESP + 0x40] */
    c->r[1] = rd32(0xb48580u);  /* 0070f6ca MOV ECX,dword ptr [0xb48580] */
    {   /* 0070f6d0 ADD ESP,0x28 */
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
    {   /* 0070f6d3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0070f6d4 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0070f6d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + c->r[2] + 0x2cu), (uint8_t)(0x0u));  /* 0070f6d9 MOV byte ptr [ESP + EDX*0x1 + 0x2c],0x0 */
    {   /* 0070f6de CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f6e3u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x70f6deu; recomp_jump(c, 0x70f6e3u); return;
}
__attribute__((noinline)) void fn_0070f6e3(X86 *RECOMP_CTX c) {
    {   /* 0070f6e3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f6e5u; recomp_jump(c, 0x70f7e5u); return; }  /* 0070f6e5 JE 0x70f7e5 */
    c->eip = 0x70f6e5u; recomp_jump(c, 0x70f6ebu); return;
}
__attribute__((noinline)) void fn_0070f6eb(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0070f6eb MOVZX ECX,word ptr [ESP + 0x14] */
    {   /* 0070f6f0 INC EBX */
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
    {   /* 0070f6f1 ADD EDI,0x4 */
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
    {   /* 0070f6f4 CMP EBX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x70f6f6u; recomp_jump(c, 0x70f683u); return; }  /* 0070f6f6 JB 0x70f683 */
    c->eip = 0x70f6f6u; recomp_jump(c, 0x70f6f8u); return;
}
__attribute__((noinline)) void fn_0070f6f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0070f6f8 MOV EAX,dword ptr [ESI + 0x1f4] */
    {   /* 0070f6fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0070f700 MOV dword ptr [ESP + 0x18],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70f708u; recomp_jump(c, 0x70f7c1u); return; }  /* 0070f708 JBE 0x70f7c1 */
    c->eip = 0x70f708u; recomp_jump(c, 0x70f70eu); return;
}
__attribute__((noinline)) void fn_0070f70e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x1ecu);  /* 0070f70e LEA EBX,dword ptr [ESI + 0x1ec] */
    c->eip = 0x70f70eu; recomp_jump(c, 0x70f714u); return;
}
__attribute__((noinline)) void fn_0070f714(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0070f714 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0070f71a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0070f71c LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0070f720 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f721 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0070f723 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0070f727 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f728 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x2u));  /* 0070f729 MOV dword ptr [ESP + 0x24],0x2 */
    {   /* 0070f731 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f734u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f731u; recomp_jump(c, 0x70f734u); return;
}
__attribute__((noinline)) void fn_0070f734(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x34u)));  /* 0070f734 MOVZX EAX,word ptr [ESP + 0x34] */
    {   /* 0070f739 ADD ESP,0x14 */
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
    {   /* 0070f73c CALL dword ptr [EBP + EAX*0x4] */
        uint32_t t_ = rd32((c->r[5] + c->r[0] * 4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f740u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f73cu; recomp_jump(c, 0x70f740u); return;
}
__attribute__((noinline)) void fn_0070f740(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070f740 MOV EDI,EAX */
    {   /* 0070f742 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0070f744 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x70f748u; recomp_jump(c, 0x70f754u); return; }  /* 0070f748 JE 0x70f754 */
    c->eip = 0x70f748u; recomp_jump(c, 0x70f74au); return;
}
__attribute__((noinline)) void fn_0070f74a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0070f74a LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0070f74d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f74e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70f754u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f74eu; recomp_jump(c, 0x70f754u); return;
}
__attribute__((noinline)) void fn_0070f754(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0xcu));  /* 0070f754 MOV EBP,dword ptr [EBX + 0xc] */
    {   /* 0070f757 CMP EBP,dword ptr [EBX + 0x8] */
        uint32_t a_ = c->r[5], b_ = rd32((c->r[3] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(0x0u));  /* 0070f75a MOV dword ptr [ESP + 0x12c],0x0 */
    if (c->eflags_cf) { c->eip = 0x70f765u; recomp_jump(c, 0x70f774u); return; }  /* 0070f765 JB 0x70f774 */
    c->eip = 0x70f765u; recomp_jump(c, 0x70f767u); return;
}
__attribute__((noinline)) void fn_0070f767(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x14u));  /* 0070f767 MOV EDX,dword ptr [EBX + 0x14] */
    {   /* 0070f76a ADD EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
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
    {   /* 0070f76c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070f76d MOV ECX,EBX */
    {   /* 0070f76f CALL 0x7066e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f774u);
        recomp_call(c, 0x7066e0u);
    }
    c->eip = 0x70f76fu; recomp_jump(c, 0x70f774u); return;
}
__attribute__((noinline)) void fn_0070f774(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070f774 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070f778 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f779 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070f77a MOV ECX,EBX */
    {   /* 0070f77c CALL 0x78e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f781u);
        recomp_call(c, 0x78e590u);
    }
    c->eip = 0x70f77cu; recomp_jump(c, 0x70f781u); return;
}
__attribute__((noinline)) void fn_0070f781(X86 *RECOMP_CTX c) {
    {   /* 0070f781 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(0xffffffffu));  /* 0070f783 MOV dword ptr [ESP + 0x12c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x70f78eu; recomp_jump(c, 0x70f7a6u); return; }  /* 0070f78e JE 0x70f7a6 */
    c->eip = 0x70f78eu; recomp_jump(c, 0x70f790u); return;
}
__attribute__((noinline)) void fn_0070f790(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0070f790 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0070f793 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f794 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70f79au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f794u; recomp_jump(c, 0x70f79au); return;
}
__attribute__((noinline)) void fn_0070f79a(X86 *RECOMP_CTX c) {
    {   /* 0070f79a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f79cu; recomp_jump(c, 0x70f7a6u); return; }  /* 0070f79c JNE 0x70f7a6 */
    c->eip = 0x70f79cu; recomp_jump(c, 0x70f79eu); return;
}
__attribute__((noinline)) void fn_0070f79e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070f79e MOV EDX,dword ptr [EDI] */
    {   /* 0070f7a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f7a2 MOV ECX,EDI */
    {   /* 0070f7a4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f7a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f7a4u; recomp_jump(c, 0x70f7a6u); return;
}
__attribute__((noinline)) void fn_0070f7a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0070f7a6 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x1f4u));  /* 0070f7aa MOV ECX,dword ptr [ESI + 0x1f4] */
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0070f7b0 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 0070f7b4 INC EAX */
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
    {   /* 0070f7b5 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0070f7b7 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x70f7bbu; recomp_jump(c, 0x70f714u); return; }  /* 0070f7bb JB 0x70f714 */
    c->eip = 0x70f7bbu; recomp_jump(c, 0x70f7c1u); return;
}
__attribute__((noinline)) void fn_0070f7c1(X86 *RECOMP_CTX c) {
    {   /* 0070f7c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f7c2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f7c7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f7c2u; recomp_jump(c, 0x70f7c7u); return;
}
__attribute__((noinline)) void fn_0070f7c7(X86 *RECOMP_CTX c) {
    {   /* 0070f7c7 ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070f7ca MOV AL,0x1 */
    c->eip = 0x70f7cau; recomp_jump(c, 0x70f7ccu); return;
}
__attribute__((noinline)) void fn_0070f7cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x124u));  /* 0070f7cc MOV ECX,dword ptr [ESP + 0x124] */
    {   /* 0070f7d3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070f7d4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070f7d5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070f7d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f7d7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f7de ADD ESP,0x120 */
        uint32_t a_ = c->r[4], b_ = 0x120u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f7e4 RET */
}
__attribute__((noinline)) void fn_0070f7e5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x24u);  /* 0070f7e5 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0070f7e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f7ea MOV ECX,ESI */
    {   /* 0070f7ec CALL 0x70d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f7f1u);
        recomp_call(c, 0x70d440u);
    }
    c->eip = 0x70f7ecu; recomp_jump(c, 0x70f7f1u); return;
}
__attribute__((noinline)) void fn_0070f7f1(X86 *RECOMP_CTX c) {
    {   /* 0070f7f1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f7f2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f7f7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70f7f2u; recomp_jump(c, 0x70f7f7u); return;
}
__attribute__((noinline)) void fn_0070f7f7(X86 *RECOMP_CTX c) {
    {   /* 0070f7f7 ADD ESP,0x4 */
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
    {   /* 0070f7fa XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70f7fcu; recomp_jump(c, 0x70f7ccu); return;  /* 0070f7fc JMP 0x70f7cc */
}
__attribute__((noinline)) void fn_0070f800(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0070f800 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070f806 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f808 PUSH 0x9884cb */
        uint32_t v_ = 0x9884cbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070f80e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070f815 SUB ESP,0x104 */
        uint32_t a_ = c->r[4], b_ = 0x104u;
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
    {   /* 0070f81b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0070f81c LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0070f820 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0070f821 MOV EBP,ECX */
    {   /* 0070f823 CALL 0x70eff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f828u);
        recomp_call(c, 0x70eff0u);
    }
    c->eip = 0x70f823u; recomp_jump(c, 0x70f828u); return;
}
__attribute__((noinline)) void fn_0070f828(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0070f828 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0070f82c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb48580u);  /* 0070f82d MOV ECX,dword ptr [0xb48580] */
    c->r[2] = (c->r[4] + 0xcu);  /* 0070f833 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0070f837 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f838 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f83du);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x70f838u; recomp_jump(c, 0x70f83du); return;
}
__attribute__((noinline)) void fn_0070f83d(X86 *RECOMP_CTX c) {
    {   /* 0070f83d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f83fu; recomp_jump(c, 0x70f865u); return; }  /* 0070f83f JNE 0x70f865 */
    c->eip = 0x70f83fu; recomp_jump(c, 0x70f841u); return;
}
__attribute__((noinline)) void fn_0070f841(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 0070f841 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0070f845 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0070f846 MOV ECX,EBP */
    {   /* 0070f848 CALL 0x70d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f84du);
        recomp_call(c, 0x70d440u);
    }
    c->eip = 0x70f848u; recomp_jump(c, 0x70f84du); return;
}
__attribute__((noinline)) void fn_0070f84d(X86 *RECOMP_CTX c) {
    {   /* 0070f84d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070f84f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x104u));  /* 0070f850 MOV ECX,dword ptr [ESP + 0x104] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f857 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f85e ADD ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f864 RET */
}
__attribute__((noinline)) void fn_0070f865(X86 *RECOMP_CTX c) {
    {   /* 0070f865 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f866 CALL dword ptr [ESP + 0x8] */
        uint32_t t_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f86au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f866u; recomp_jump(c, 0x70f86au); return;
}
__attribute__((noinline)) void fn_0070f86a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0070f86a MOV EDI,EAX */
    {   /* 0070f86c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0070f86e MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x70f872u; recomp_jump(c, 0x70f87eu); return; }  /* 0070f872 JE 0x70f87e */
    c->eip = 0x70f872u; recomp_jump(c, 0x70f874u); return;
}
__attribute__((noinline)) void fn_0070f874(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0070f874 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0070f877 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f878 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x70f87eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f878u; recomp_jump(c, 0x70f87eu); return;
}
__attribute__((noinline)) void fn_0070f87e(X86 *RECOMP_CTX c) {
    {   /* 0070f87e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f87f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x1f8u));  /* 0070f880 MOV EBX,dword ptr [EBP + 0x1f8] */
    c->r[0] = rd32((c->r[5] + 0x1f4u));  /* 0070f886 MOV EAX,dword ptr [EBP + 0x1f4] */
    {   /* 0070f88c CMP EBX,EAX */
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
    c->r[6] = (c->r[5] + 0x1ecu);  /* 0070f88e LEA ESI,dword ptr [EBP + 0x1ec] */
    wr32((c->r[4] + 0x11cu), (uint32_t)(0x0u));  /* 0070f894 MOV dword ptr [ESP + 0x11c],0x0 */
    if (c->eflags_cf) { c->eip = 0x70f89fu; recomp_jump(c, 0x70f8aeu); return; }  /* 0070f89f JB 0x70f8ae */
    c->eip = 0x70f89fu; recomp_jump(c, 0x70f8a1u); return;
}
__attribute__((noinline)) void fn_0070f8a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 0070f8a1 MOV EDX,dword ptr [ESI + 0x14] */
    {   /* 0070f8a4 ADD EDX,EBX */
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
    {   /* 0070f8a6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f8a7 MOV ECX,ESI */
    {   /* 0070f8a9 CALL 0x7066e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f8aeu);
        recomp_call(c, 0x7066e0u);
    }
    c->eip = 0x70f8a9u; recomp_jump(c, 0x70f8aeu); return;
}
__attribute__((noinline)) void fn_0070f8ae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070f8ae LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070f8b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f8b3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070f8b4 MOV ECX,ESI */
    {   /* 0070f8b6 CALL 0x78e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f8bbu);
        recomp_call(c, 0x78e590u);
    }
    c->eip = 0x70f8b6u; recomp_jump(c, 0x70f8bbu); return;
}
__attribute__((noinline)) void fn_0070f8bb(X86 *RECOMP_CTX c) {
    {   /* 0070f8bb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070f8bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[4] + 0x118u), (uint32_t)(0xffffffffu));  /* 0070f8be MOV dword ptr [ESP + 0x118],0xffffffff */
    {   /* 0070f8c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x70f8cau; recomp_jump(c, 0x70f8e2u); return; }  /* 0070f8ca JE 0x70f8e2 */
    c->eip = 0x70f8cau; recomp_jump(c, 0x70f8ccu); return;
}
__attribute__((noinline)) void fn_0070f8cc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0070f8cc LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0070f8cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f8d0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70f8d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f8d0u; recomp_jump(c, 0x70f8d6u); return;
}
__attribute__((noinline)) void fn_0070f8d6(X86 *RECOMP_CTX c) {
    {   /* 0070f8d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f8d8u; recomp_jump(c, 0x70f8e2u); return; }  /* 0070f8d8 JNE 0x70f8e2 */
    c->eip = 0x70f8d8u; recomp_jump(c, 0x70f8dau); return;
}
__attribute__((noinline)) void fn_0070f8da(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0070f8da MOV EDX,dword ptr [EDI] */
    {   /* 0070f8dc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f8de MOV ECX,EDI */
    {   /* 0070f8e0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x70f8e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f8e0u; recomp_jump(c, 0x70f8e2u); return;
}
__attribute__((noinline)) void fn_0070f8e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070f8e2 MOV EAX,dword ptr [EDI] */
    {   /* 0070f8e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070f8e5 MOV ECX,EDI */
    {   /* 0070f8e7 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x70f8eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f8e7u; recomp_jump(c, 0x70f8eau); return;
}
__attribute__((noinline)) void fn_0070f8ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 0070f8ea MOV ECX,dword ptr [ESP + 0x10c] */
    {   /* 0070f8f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070f8f2 MOV AL,0x1 */
    {   /* 0070f8f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070f8f5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070f8fc ADD ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f902 RET */
}
__attribute__((noinline)) void fn_0070f910(X86 *RECOMP_CTX c) {
    {   /* 0070f910 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070f911 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0070f913 MOV EAX,dword ptr [ESI] */
    {   /* 0070f915 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f918u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f915u; recomp_jump(c, 0x70f918u); return;
}
__attribute__((noinline)) void fn_0070f918(X86 *RECOMP_CTX c) {
    {   /* 0070f918 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f91au; recomp_jump(c, 0x70f91eu); return; }  /* 0070f91a JNE 0x70f91e */
    c->eip = 0x70f91au; recomp_jump(c, 0x70f91cu); return;
}
__attribute__((noinline)) void fn_0070f91c(X86 *RECOMP_CTX c) {
    {   /* 0070f91c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f91d RET */
}
__attribute__((noinline)) void fn_0070f91e(X86 *RECOMP_CTX c) {
    {   /* 0070f91e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f91f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f920 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0070f922 MOV ECX,ESI */
    wr32((c->r[6] + 0x270u), (uint32_t)(c->r[5]));  /* 0070f924 MOV dword ptr [ESI + 0x270],EBP */
    wr32((c->r[6] + 0x26cu), (uint32_t)(c->r[5]));  /* 0070f92a MOV dword ptr [ESI + 0x26c],EBP */
    wr32((c->r[6] + 0x268u), (uint32_t)(c->r[5]));  /* 0070f930 MOV dword ptr [ESI + 0x268],EBP */
    {   /* 0070f936 CALL 0x70e350 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f93bu);
        recomp_call(c, 0x70e350u);
    }
    c->eip = 0x70f936u; recomp_jump(c, 0x70f93bu); return;
}
__attribute__((noinline)) void fn_0070f93b(X86 *RECOMP_CTX c) {
    {   /* 0070f93b CMP dword ptr [ESI + 0xd8],0x5000001 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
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
    {   /* 0070f945 SBB BL,BL */
        uint32_t a_ = (uint8_t)c->r[3], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070f947 INC BL */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f949u; recomp_jump(c, 0x70f95au); return; }  /* 0070f949 JE 0x70f95a */
    c->eip = 0x70f949u; recomp_jump(c, 0x70f94bu); return;
}
__attribute__((noinline)) void fn_0070f94b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070f94b MOV ECX,ESI */
    {   /* 0070f94d CALL 0x70f620 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f952u);
        recomp_call(c, 0x70f620u);
    }
    c->eip = 0x70f94du; recomp_jump(c, 0x70f952u); return;
}
__attribute__((noinline)) void fn_0070f952(X86 *RECOMP_CTX c) {
    {   /* 0070f952 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70f954u; recomp_jump(c, 0x70f95au); return; }  /* 0070f954 JNE 0x70f95a */
    c->eip = 0x70f954u; recomp_jump(c, 0x70f956u); return;
}
__attribute__((noinline)) void fn_0070f956(X86 *RECOMP_CTX c) {
    {   /* 0070f956 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070f957 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070f958 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070f959 RET */
}
__attribute__((noinline)) void fn_0070f95a(X86 *RECOMP_CTX c) {
    {   /* 0070f95a CMP dword ptr [ESI + 0xd8],0x5000006 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x5000006u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x70f964u; recomp_jump(c, 0x70f96du); return; }  /* 0070f964 JB 0x70f96d */
    c->eip = 0x70f964u; recomp_jump(c, 0x70f966u); return;
}
__attribute__((noinline)) void fn_0070f966(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070f966 MOV ECX,ESI */
    {   /* 0070f968 CALL 0x70e9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f96du);
        recomp_call(c, 0x70e9c0u);
    }
    c->eip = 0x70f968u; recomp_jump(c, 0x70f96du); return;
}
__attribute__((noinline)) void fn_0070f96d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x268u));  /* 0070f96d MOV EAX,dword ptr [ESI + 0x268] */
    {   /* 0070f973 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x1f4u));  /* 0070f974 MOV EDI,dword ptr [ESI + 0x1f4] */
    {   /* 0070f97a CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x70f97cu; recomp_jump(c, 0x70f9e2u); return; }  /* 0070f97c JAE 0x70f9e2 */
    c->eip = 0x70f97cu; recomp_jump(c, 0x70f97eu); return;
}
__attribute__((noinline)) void fn_0070f97e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0070f97e MOV EDI,EDI */
    c->eip = 0x70f97eu; recomp_jump(c, 0x70f980u); return;
}
__attribute__((noinline)) void fn_0070f980(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x260u));  /* 0070f980 MOV EAX,dword ptr [ESI + 0x260] */
    {   /* 0070f986 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x70f989u; recomp_jump(c, 0x70fa3fu); return; }  /* 0070f989 JE 0x70fa3f */
    c->eip = 0x70f989u; recomp_jump(c, 0x70f98fu); return;
}
__attribute__((noinline)) void fn_0070f98f(X86 *RECOMP_CTX c) {
    {   /* 0070f98f CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x70f992u; recomp_jump(c, 0x70f9a9u); return; }  /* 0070f992 JNE 0x70f9a9 */
    c->eip = 0x70f992u; recomp_jump(c, 0x70f994u); return;
}
__attribute__((noinline)) void fn_0070f994(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x274u));  /* 0070f994 MOV ECX,dword ptr [ESI + 0x274] */
    wr32((c->r[6] + 0x260u), (uint32_t)(0x4u));  /* 0070f99a MOV dword ptr [ESI + 0x260],0x4 */
    {   /* 0070f9a4 CALL 0x70c690 */
        c->r[4] -= 4; wr32(c->r[4], 0x70f9a9u);
        recomp_call(c, 0x70c690u);
    }
    c->eip = 0x70f9a4u; recomp_jump(c, 0x70f9a9u); return;
}
__attribute__((noinline)) void fn_0070f9a9(X86 *RECOMP_CTX c) {
    {   /* 0070f9a9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f9abu; recomp_jump(c, 0x70f9c4u); return; }  /* 0070f9ab JE 0x70f9c4 */
    c->eip = 0x70f9abu; recomp_jump(c, 0x70f9adu); return;
}
__attribute__((noinline)) void fn_0070f9ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x268u));  /* 0070f9ad MOV ECX,dword ptr [ESI + 0x268] */
    c->r[2] = rd32((c->r[6] + 0x1f0u));  /* 0070f9b3 MOV EDX,dword ptr [ESI + 0x1f0] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0070f9b9 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0070f9bc MOV EAX,dword ptr [ECX] */
    {   /* 0070f9be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070f9bf CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x70f9c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f9bfu; recomp_jump(c, 0x70f9c2u); return;
}
__attribute__((noinline)) void fn_0070f9c2(X86 *RECOMP_CTX c) {
    c->eip = 0x70f9c2u; recomp_jump(c, 0x70f9cfu); return;  /* 0070f9c2 JMP 0x70f9cf */
}
__attribute__((noinline)) void fn_0070f9c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070f9c4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070f9c6 MOV ECX,ESI */
    {   /* 0070f9c8 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f9cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f9c8u; recomp_jump(c, 0x70f9cbu); return;
}
__attribute__((noinline)) void fn_0070f9cb(X86 *RECOMP_CTX c) {
    {   /* 0070f9cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70f9cdu; recomp_jump(c, 0x70fa3fu); return; }  /* 0070f9cd JE 0x70fa3f */
    c->eip = 0x70f9cdu; recomp_jump(c, 0x70f9cfu); return;
}
__attribute__((noinline)) void fn_0070f9cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x268u));  /* 0070f9cf MOV ECX,dword ptr [ESI + 0x268] */
    {   /* 0070f9d5 INC ECX */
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
    c->r[0] = c->r[1];  /* 0070f9d6 MOV EAX,ECX */
    {   /* 0070f9d8 CMP EAX,EDI */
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
    wr32((c->r[6] + 0x268u), (uint32_t)(c->r[1]));  /* 0070f9da MOV dword ptr [ESI + 0x268],ECX */
    if (c->eflags_cf) { c->eip = 0x70f9e0u; recomp_jump(c, 0x70f980u); return; }  /* 0070f9e0 JB 0x70f980 */
    c->eip = 0x70f9e0u; recomp_jump(c, 0x70f9e2u); return;
}
__attribute__((noinline)) void fn_0070f9e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0070f9e2 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070f9e4 MOV ECX,ESI */
    {   /* 0070f9e6 CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x70f9e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70f9e6u; recomp_jump(c, 0x70f9e9u); return;
}
__attribute__((noinline)) void fn_0070f9e9(X86 *RECOMP_CTX c) {
    {   /* 0070f9e9 CMP dword ptr [ESI + 0x26c],EDI */
        uint32_t ad_ = (c->r[6] + 0x26cu);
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
    if (!c->eflags_cf) { c->eip = 0x70f9efu; recomp_jump(c, 0x70fa4du); return; }  /* 0070f9ef JAE 0x70fa4d */
    c->eip = 0x70f9efu; recomp_jump(c, 0x70f9f1u); return;
}
__attribute__((noinline)) void fn_0070f9f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x260u));  /* 0070f9f1 MOV EAX,dword ptr [ESI + 0x260] */
    c->r[3] = 0x3u;  /* 0070f9f7 MOV EBX,0x3 */
    {   /* 0070f9fc CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x70f9feu; recomp_jump(c, 0x70fa15u); return; }  /* 0070f9fe JNE 0x70fa15 */
    c->eip = 0x70f9feu; recomp_jump(c, 0x70fa00u); return;
}
__attribute__((noinline)) void fn_0070fa00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x274u));  /* 0070fa00 MOV ECX,dword ptr [ESI + 0x274] */
    wr32((c->r[6] + 0x260u), (uint32_t)(0x4u));  /* 0070fa06 MOV dword ptr [ESI + 0x260],0x4 */
    {   /* 0070fa10 CALL 0x70c690 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fa15u);
        recomp_call(c, 0x70c690u);
    }
    c->eip = 0x70fa10u; recomp_jump(c, 0x70fa15u); return;
}
__attribute__((noinline)) void fn_0070fa15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x26cu));  /* 0070fa15 MOV ECX,dword ptr [ESI + 0x26c] */
    c->r[2] = rd32((c->r[6] + 0x1f0u));  /* 0070fa1b MOV EDX,dword ptr [ESI + 0x1f0] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0070fa21 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0070fa24 MOV EAX,dword ptr [ECX] */
    {   /* 0070fa26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fa27 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x70fa2au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fa27u; recomp_jump(c, 0x70fa2au); return;
}
__attribute__((noinline)) void fn_0070fa2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x26cu));  /* 0070fa2a MOV ECX,dword ptr [ESI + 0x26c] */
    {   /* 0070fa30 INC ECX */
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
    c->r[0] = c->r[1];  /* 0070fa31 MOV EAX,ECX */
    {   /* 0070fa33 CMP EAX,EDI */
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
    wr32((c->r[6] + 0x26cu), (uint32_t)(c->r[1]));  /* 0070fa35 MOV dword ptr [ESI + 0x26c],ECX */
    if (c->eflags_cf) { c->eip = 0x70fa3bu; recomp_jump(c, 0x70f9f1u); return; }  /* 0070fa3b JB 0x70f9f1 */
    c->eip = 0x70fa3bu; recomp_jump(c, 0x70fa3du); return;
}
__attribute__((noinline)) void fn_0070fa3d(X86 *RECOMP_CTX c) {
    c->eip = 0x70fa3du; recomp_jump(c, 0x70fa52u); return;  /* 0070fa3d JMP 0x70fa52 */
}
__attribute__((noinline)) void fn_0070fa3f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070fa3f MOV ECX,ESI */
    {   /* 0070fa41 CALL 0x70eef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fa46u);
        recomp_call(c, 0x70eef0u);
    }
    c->eip = 0x70fa41u; recomp_jump(c, 0x70fa46u); return;
}
__attribute__((noinline)) void fn_0070fa46(X86 *RECOMP_CTX c) {
    {   /* 0070fa46 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070fa47 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070fa48 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070fa49 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fa4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070fa4c RET */
}
__attribute__((noinline)) void fn_0070fa4d(X86 *RECOMP_CTX c) {
    c->r[3] = 0x3u;  /* 0070fa4d MOV EBX,0x3 */
    c->eip = 0x70fa4du; recomp_jump(c, 0x70fa52u); return;
}
__attribute__((noinline)) void fn_0070fa52(X86 *RECOMP_CTX c) {
    {   /* 0070fa52 CMP dword ptr [ESI + 0x270],EDI */
        uint32_t ad_ = (c->r[6] + 0x270u);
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
    if (!c->eflags_cf) { c->eip = 0x70fa58u; recomp_jump(c, 0x70faa5u); return; }  /* 0070fa58 JAE 0x70faa5 */
    c->eip = 0x70fa58u; recomp_jump(c, 0x70fa5au); return;
}
__attribute__((noinline)) void fn_0070fa5a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0070fa5a LEA EBX,dword ptr [EBX] */
    c->eip = 0x70fa5au; recomp_jump(c, 0x70fa60u); return;
}
__attribute__((noinline)) void fn_0070fa60(X86 *RECOMP_CTX c) {
    {   /* 0070fa60 CMP dword ptr [ESI + 0x260],EBX */
        uint32_t ad_ = (c->r[6] + 0x260u);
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
    if (!c->eflags_zf) { c->eip = 0x70fa66u; recomp_jump(c, 0x70fa7du); return; }  /* 0070fa66 JNE 0x70fa7d */
    c->eip = 0x70fa66u; recomp_jump(c, 0x70fa68u); return;
}
__attribute__((noinline)) void fn_0070fa68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x274u));  /* 0070fa68 MOV ECX,dword ptr [ESI + 0x274] */
    wr32((c->r[6] + 0x260u), (uint32_t)(0x4u));  /* 0070fa6e MOV dword ptr [ESI + 0x260],0x4 */
    {   /* 0070fa78 CALL 0x70c690 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fa7du);
        recomp_call(c, 0x70c690u);
    }
    c->eip = 0x70fa78u; recomp_jump(c, 0x70fa7du); return;
}
__attribute__((noinline)) void fn_0070fa7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x270u));  /* 0070fa7d MOV ECX,dword ptr [ESI + 0x270] */
    c->r[2] = rd32((c->r[6] + 0x1f0u));  /* 0070fa83 MOV EDX,dword ptr [ESI + 0x1f0] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0070fa89 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0070fa8c MOV EAX,dword ptr [ECX] */
    {   /* 0070fa8e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fa8f CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x70fa92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fa8fu; recomp_jump(c, 0x70fa92u); return;
}
__attribute__((noinline)) void fn_0070fa92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x270u));  /* 0070fa92 MOV ECX,dword ptr [ESI + 0x270] */
    {   /* 0070fa98 INC ECX */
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
    c->r[0] = c->r[1];  /* 0070fa99 MOV EAX,ECX */
    {   /* 0070fa9b CMP EAX,EDI */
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
    wr32((c->r[6] + 0x270u), (uint32_t)(c->r[1]));  /* 0070fa9d MOV dword ptr [ESI + 0x270],ECX */
    if (c->eflags_cf) { c->eip = 0x70faa3u; recomp_jump(c, 0x70fa60u); return; }  /* 0070faa3 JB 0x70fa60 */
    c->eip = 0x70faa3u; recomp_jump(c, 0x70faa5u); return;
}
__attribute__((noinline)) void fn_0070faa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x260u));  /* 0070faa5 MOV EAX,dword ptr [ESI + 0x260] */
    {   /* 0070faab CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x70faaeu; recomp_jump(c, 0x70fb0fu); return; }  /* 0070faae JNE 0x70fb0f */
    c->eip = 0x70faaeu; recomp_jump(c, 0x70fab0u); return;
}
__attribute__((noinline)) void fn_0070fab0(X86 *RECOMP_CTX c) {
    {   /* 0070fab0 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fab5 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70fabbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fab5u; recomp_jump(c, 0x70fabbu); return;
}
__attribute__((noinline)) void fn_0070fabb(X86 *RECOMP_CTX c) {
    {   /* 0070fabb CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x70fac1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fabbu; recomp_jump(c, 0x70fac1u); return;
}
__attribute__((noinline)) void fn_0070fac1(X86 *RECOMP_CTX c) {
    {   /* 0070fac1 INC dword ptr [0xb4867c] */
        uint32_t ad_ = 0xb4867cu;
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
    c->r[1] = (c->r[6] + 0x1ecu);  /* 0070fac7 LEA ECX,dword ptr [ESI + 0x1ec] */
    wr32(0xb48678u, (uint32_t)(c->r[0]));  /* 0070facd MOV dword ptr [0xb48678],EAX */
    {   /* 0070fad2 CALL 0x70dd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fad7u);
        recomp_call(c, 0x70dd10u);
    }
    c->eip = 0x70fad2u; recomp_jump(c, 0x70fad7u); return;
}
__attribute__((noinline)) void fn_0070fad7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x240u), (uint32_t)(c->r[5]));  /* 0070fad7 MOV dword ptr [ESI + 0x240],EBP */
    wr32((c->r[6] + 0x230u), (uint32_t)(c->r[5]));  /* 0070fadd MOV dword ptr [ESI + 0x230],EBP */
    wr32((c->r[6] + 0x23cu), (uint32_t)(c->r[5]));  /* 0070fae3 MOV dword ptr [ESI + 0x23c],EBP */
    wr32((c->r[6] + 0x22cu), (uint32_t)(c->r[5]));  /* 0070fae9 MOV dword ptr [ESI + 0x22c],EBP */
    {   /* 0070faef DEC dword ptr [0xb4867c] */
        uint32_t ad_ = 0xb4867cu;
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
    if (!c->eflags_zf) { c->eip = 0x70faf5u; recomp_jump(c, 0x70fafdu); return; }  /* 0070faf5 JNE 0x70fafd */
    c->eip = 0x70faf5u; recomp_jump(c, 0x70faf7u); return;
}
__attribute__((noinline)) void fn_0070faf7(X86 *RECOMP_CTX c) {
    wr32(0xb48678u, (uint32_t)(c->r[5]));  /* 0070faf7 MOV dword ptr [0xb48678],EBP */
    c->eip = 0x70faf7u; recomp_jump(c, 0x70fafdu); return;
}
__attribute__((noinline)) void fn_0070fafd(X86 *RECOMP_CTX c) {
    {   /* 0070fafd PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fb02 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x70fb08u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fb02u; recomp_jump(c, 0x70fb08u); return;
}
__attribute__((noinline)) void fn_0070fb08(X86 *RECOMP_CTX c) {
    {   /* 0070fb08 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070fb09 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070fb0a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0070fb0b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fb0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070fb0e RET */
}
__attribute__((noinline)) void fn_0070fb0f(X86 *RECOMP_CTX c) {
    {   /* 0070fb0f CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x70fb11u; recomp_jump(c, 0x70fb28u); return; }  /* 0070fb11 JNE 0x70fb28 */
    c->eip = 0x70fb11u; recomp_jump(c, 0x70fb13u); return;
}
__attribute__((noinline)) void fn_0070fb13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x274u));  /* 0070fb13 MOV ECX,dword ptr [ESI + 0x274] */
    wr32((c->r[6] + 0x260u), (uint32_t)(0x4u));  /* 0070fb19 MOV dword ptr [ESI + 0x260],0x4 */
    {   /* 0070fb23 CALL 0x70c690 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fb28u);
        recomp_call(c, 0x70c690u);
    }
    c->eip = 0x70fb23u; recomp_jump(c, 0x70fb28u); return;
}
__attribute__((noinline)) void fn_0070fb28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb48584u);  /* 0070fb28 MOV ECX,dword ptr [0xb48584] */
    {   /* 0070fb2e CMP word ptr [ECX + 0xc],BP */
        uint32_t ad_ = (c->r[1] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70fb32u; recomp_jump(c, 0x70fb82u); return; }  /* 0070fb32 JBE 0x70fb82 */
    c->eip = 0x70fb32u; recomp_jump(c, 0x70fb34u); return;
}
__attribute__((noinline)) void fn_0070fb34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x210u));  /* 0070fb34 MOV EAX,dword ptr [ESI + 0x210] */
    {   /* 0070fb3a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fb3c CMP EAX,EBP */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70fb3eu; recomp_jump(c, 0x70fb82u); return; }  /* 0070fb3e JBE 0x70fb82 */
    c->eip = 0x70fb3eu; recomp_jump(c, 0x70fb40u); return;
}
__attribute__((noinline)) void fn_0070fb40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x208u));  /* 0070fb40 MOV EDX,dword ptr [ESI + 0x208] */
    c->r[5] = rd32((c->r[2] + c->r[3] * 4u));  /* 0070fb46 MOV EBP,dword ptr [EDX + EBX*0x4] */
    {   /* 0070fb49 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70fb4bu; recomp_jump(c, 0x70fb75u); return; }  /* 0070fb4b JE 0x70fb75 */
    c->eip = 0x70fb4bu; recomp_jump(c, 0x70fb4du); return;
}
__attribute__((noinline)) void fn_0070fb4d(X86 *RECOMP_CTX c) {
    {   /* 0070fb4d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fb4f CMP word ptr [ECX + 0xa],DI */
        uint32_t ad_ = (c->r[1] + 0xau);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70fb53u; recomp_jump(c, 0x70fb75u); return; }  /* 0070fb53 JBE 0x70fb75 */
    c->eip = 0x70fb53u; recomp_jump(c, 0x70fb55u); return;
}
__attribute__((noinline)) void fn_0070fb55(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0070fb55 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[0] = rd32((c->r[0] + c->r[7] * 4u));  /* 0070fb58 MOV EAX,dword ptr [EAX + EDI*0x4] */
    {   /* 0070fb5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70fb5du; recomp_jump(c, 0x70fb6cu); return; }  /* 0070fb5d JE 0x70fb6c */
    c->eip = 0x70fb5du; recomp_jump(c, 0x70fb5fu); return;
}
__attribute__((noinline)) void fn_0070fb5f(X86 *RECOMP_CTX c) {
    {   /* 0070fb5f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fb60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fb61 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x70fb63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fb61u; recomp_jump(c, 0x70fb63u); return;
}
__attribute__((noinline)) void fn_0070fb63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb48584u);  /* 0070fb63 MOV ECX,dword ptr [0xb48584] */
    {   /* 0070fb69 ADD ESP,0x8 */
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
    c->eip = 0x70fb69u; recomp_jump(c, 0x70fb6cu); return;
}
__attribute__((noinline)) void fn_0070fb6c(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0xau)));  /* 0070fb6c MOVZX EDX,word ptr [ECX + 0xa] */
    {   /* 0070fb70 INC EDI */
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
    {   /* 0070fb71 CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x70fb73u; recomp_jump(c, 0x70fb55u); return; }  /* 0070fb73 JB 0x70fb55 */
    c->eip = 0x70fb73u; recomp_jump(c, 0x70fb75u); return;
}
__attribute__((noinline)) void fn_0070fb75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x210u));  /* 0070fb75 MOV EAX,dword ptr [ESI + 0x210] */
    {   /* 0070fb7b INC EBX */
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
    {   /* 0070fb7c CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70fb7eu; recomp_jump(c, 0x70fb40u); return; }  /* 0070fb7e JB 0x70fb40 */
    c->eip = 0x70fb7eu; recomp_jump(c, 0x70fb80u); return;
}
__attribute__((noinline)) void fn_0070fb80(X86 *RECOMP_CTX c) {
    {   /* 0070fb80 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70fb80u; recomp_jump(c, 0x70fb82u); return;
}
__attribute__((noinline)) void fn_0070fb82(X86 *RECOMP_CTX c) {
    {   /* 0070fb82 CMP dword ptr [ESI + 0x260],0x2 */
        uint32_t ad_ = (c->r[6] + 0x260u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70fb89u; recomp_jump(c, 0x70fab0u); return; }  /* 0070fb89 JE 0x70fab0 */
    c->eip = 0x70fb89u; recomp_jump(c, 0x70fb8fu); return;
}
__attribute__((noinline)) void fn_0070fb8f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070fb8f MOV ECX,ESI */
    {   /* 0070fb91 CALL 0x70db80 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fb96u);
        recomp_call(c, 0x70db80u);
    }
    c->eip = 0x70fb91u; recomp_jump(c, 0x70fb96u); return;
}
__attribute__((noinline)) void fn_0070fb96(X86 *RECOMP_CTX c) {
    {   /* 0070fb96 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fb9b CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x70fba1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fb9bu; recomp_jump(c, 0x70fba1u); return;
}
__attribute__((noinline)) void fn_0070fba1(X86 *RECOMP_CTX c) {
    {   /* 0070fba1 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x70fba7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fba1u; recomp_jump(c, 0x70fba7u); return;
}
__attribute__((noinline)) void fn_0070fba7(X86 *RECOMP_CTX c) {
    {   /* 0070fba7 INC dword ptr [0xb4867c] */
        uint32_t ad_ = 0xb4867cu;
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
    c->r[1] = (c->r[6] + 0x1ecu);  /* 0070fbad LEA ECX,dword ptr [ESI + 0x1ec] */
    wr32(0xb48678u, (uint32_t)(c->r[0]));  /* 0070fbb3 MOV dword ptr [0xb48678],EAX */
    {   /* 0070fbb8 CALL 0x70dd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fbbdu);
        recomp_call(c, 0x70dd10u);
    }
    c->eip = 0x70fbb8u; recomp_jump(c, 0x70fbbdu); return;
}
__attribute__((noinline)) void fn_0070fbbd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x22cu), (uint32_t)(c->r[5]));  /* 0070fbbd MOV dword ptr [ESI + 0x22c],EBP */
    wr32((c->r[6] + 0x23cu), (uint32_t)(c->r[5]));  /* 0070fbc3 MOV dword ptr [ESI + 0x23c],EBP */
    wr32((c->r[6] + 0x230u), (uint32_t)(c->r[5]));  /* 0070fbc9 MOV dword ptr [ESI + 0x230],EBP */
    wr32((c->r[6] + 0x240u), (uint32_t)(c->r[5]));  /* 0070fbcf MOV dword ptr [ESI + 0x240],EBP */
    {   /* 0070fbd5 DEC dword ptr [0xb4867c] */
        uint32_t ad_ = 0xb4867cu;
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
    if (!c->eflags_zf) { c->eip = 0x70fbdbu; recomp_jump(c, 0x70fbe3u); return; }  /* 0070fbdb JNE 0x70fbe3 */
    c->eip = 0x70fbdbu; recomp_jump(c, 0x70fbddu); return;
}
__attribute__((noinline)) void fn_0070fbdd(X86 *RECOMP_CTX c) {
    wr32(0xb48678u, (uint32_t)(c->r[5]));  /* 0070fbdd MOV dword ptr [0xb48678],EBP */
    c->eip = 0x70fbddu; recomp_jump(c, 0x70fbe3u); return;
}
__attribute__((noinline)) void fn_0070fbe3(X86 *RECOMP_CTX c) {
    {   /* 0070fbe3 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fbe8 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x70fbeeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fbe8u; recomp_jump(c, 0x70fbeeu); return;
}
__attribute__((noinline)) void fn_0070fbee(X86 *RECOMP_CTX c) {
    {   /* 0070fbee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070fbef POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070fbf0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0070fbf1 MOV AL,0x1 */
    {   /* 0070fbf3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070fbf4 RET */
}
__attribute__((noinline)) void fn_0070fc00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb48584u);  /* 0070fc00 MOV ECX,dword ptr [0xb48584] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0070fc06 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0070fc0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fc0b CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fc10u);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x70fc0bu; recomp_jump(c, 0x70fc10u); return;
}
__attribute__((noinline)) void fn_0070fc10(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070fc10 RET */
}
__attribute__((noinline)) void fn_0070fc70(X86 *RECOMP_CTX c) {
    {   /* 0070fc70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fc72 PUSH 0x9884f6 */
        uint32_t v_ = 0x9884f6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070fc77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070fc7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070fc7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070fc85 SUB ESP,0x8 */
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
    {   /* 0070fc88 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fc89 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fc8a PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fc8c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fc91u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70fc8cu; recomp_jump(c, 0x70fc91u); return;
}
__attribute__((noinline)) void fn_0070fc91(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070fc91 MOV ESI,EAX */
    {   /* 0070fc93 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0070fc96 MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0070fc9a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fc9c CMP ESI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0070fc9e MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x70fca2u; recomp_jump(c, 0x70fce9u); return; }  /* 0070fca2 JE 0x70fce9 */
    c->eip = 0x70fca2u; recomp_jump(c, 0x70fca4u); return;
}
__attribute__((noinline)) void fn_0070fca4(X86 *RECOMP_CTX c) {
    {   /* 0070fca4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fca5 PUSH 0xec */
        uint32_t v_ = 0xecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa3c39cu));  /* 0070fcaa MOV dword ptr [ESI],0xa3c39c */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x3bu));  /* 0070fcb0 MOV dword ptr [ESI + 0x4],0x3b */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0070fcb7 MOV dword ptr [ESI + 0xc],EBX */
    {   /* 0070fcba CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fcbfu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70fcbau; recomp_jump(c, 0x70fcbfu); return;
}
__attribute__((noinline)) void fn_0070fcbf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0070fcbf MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0070fcc2 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 0070fcc5 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 0070fcc7 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0070fcc9 SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0070fccc MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0070fccf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 0070fcd1 STOSD.REP */
    {   /* 0070fcd3 ADD ESP,0x4 */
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
    c->r[1] = c->r[2];  /* 0070fcd6 MOV ECX,EDX */
    {   /* 0070fcd8 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0070fcdb STOSB.REP */
    wr8((c->r[6] + 0x10u), (uint8_t)((uint8_t)c->r[3]));  /* 0070fcdd MOV byte ptr [ESI + 0x10],BL */
    wr32(c->r[6], (uint32_t)(0xa3c58cu));  /* 0070fce0 MOV dword ptr [ESI],0xa3c58c */
    {   /* 0070fce6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x70fce7u; recomp_jump(c, 0x70fcebu); return;  /* 0070fce7 JMP 0x70fceb */
}
__attribute__((noinline)) void fn_0070fce9(X86 *RECOMP_CTX c) {
    {   /* 0070fce9 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70fce9u; recomp_jump(c, 0x70fcebu); return;
}
__attribute__((noinline)) void fn_0070fceb(X86 *RECOMP_CTX c) {
    {   /* 0070fceb PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0070fced MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32(0xb48580u, (uint32_t)(c->r[6]));  /* 0070fcf5 MOV dword ptr [0xb48580],ESI */
    {   /* 0070fcfb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fd00u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70fcfbu; recomp_jump(c, 0x70fd00u); return;
}
__attribute__((noinline)) void fn_0070fd00(X86 *RECOMP_CTX c) {
    {   /* 0070fd00 ADD ESP,0x4 */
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
    {   /* 0070fd03 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x70fd05u; recomp_jump(c, 0x70fd38u); return; }  /* 0070fd05 JE 0x70fd38 */
    c->eip = 0x70fd05u; recomp_jump(c, 0x70fd07u); return;
}
__attribute__((noinline)) void fn_0070fd07(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[3]));  /* 0070fd07 MOV word ptr [EAX + 0x8],BX */
    wr16((c->r[0] + 0xau), (uint16_t)((uint16_t)c->r[3]));  /* 0070fd0b MOV word ptr [EAX + 0xa],BX */
    wr16((c->r[0] + 0xcu), (uint16_t)((uint16_t)c->r[3]));  /* 0070fd0f MOV word ptr [EAX + 0xc],BX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0070fd13 MOV dword ptr [EAX + 0x4],EBX */
    {   /* 0070fd16 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0xa3c398u));  /* 0070fd17 MOV dword ptr [EAX],0xa3c398 */
    wr16((c->r[0] + 0xeu), (uint16_t)(0x3u));  /* 0070fd1d MOV word ptr [EAX + 0xe],0x3 */
    wr32(0xb48584u, (uint32_t)(c->r[0]));  /* 0070fd23 MOV dword ptr [0xb48584],EAX */
    {   /* 0070fd28 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0070fd29 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070fd2d MOV dword ptr FS:[0x0],ECX */
    {   /* 0070fd34 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070fd37 RET */
}
__attribute__((noinline)) void fn_0070fd38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0070fd38 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0070fd3c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xb48584u, (uint32_t)(c->r[3]));  /* 0070fd3d MOV dword ptr [0xb48584],EBX */
    {   /* 0070fd43 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070fd44 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070fd4b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070fd4e RET */
}
__attribute__((noinline)) void fn_0070fd50(X86 *RECOMP_CTX c) {
    {   /* 0070fd50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070fd51 MOV ESI,ECX */
    {   /* 0070fd53 CALL 0x70f310 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fd58u);
        recomp_call(c, 0x70f310u);
    }
    c->eip = 0x70fd53u; recomp_jump(c, 0x70fd58u); return;
}
__attribute__((noinline)) void fn_0070fd58(X86 *RECOMP_CTX c) {
    {   /* 0070fd58 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70fd5du; recomp_jump(c, 0x70fd68u); return; }  /* 0070fd5d JE 0x70fd68 */
    c->eip = 0x70fd5du; recomp_jump(c, 0x70fd5fu); return;
}
__attribute__((noinline)) void fn_0070fd5f(X86 *RECOMP_CTX c) {
    {   /* 0070fd5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fd60 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fd65u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70fd60u; recomp_jump(c, 0x70fd65u); return;
}
__attribute__((noinline)) void fn_0070fd65(X86 *RECOMP_CTX c) {
    {   /* 0070fd65 ADD ESP,0x4 */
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
    c->eip = 0x70fd65u; recomp_jump(c, 0x70fd68u); return;
}
__attribute__((noinline)) void fn_0070fd68(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0070fd68 MOV EAX,ESI */
    {   /* 0070fd6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0070fd6b RET 0x4 */
}
__attribute__((noinline)) void fn_0070fd70(X86 *RECOMP_CTX c) {
    {   /* 0070fd70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fd72 PUSH 0x988508 */
        uint32_t v_ = 0x988508u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0070fd77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070fd7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070fd7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0070fd85 SUB ESP,0x20 */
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
    {   /* 0070fd88 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fd89 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fd8a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fd8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fd8c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fd8e PUSH 0x94 */
        uint32_t v_ = 0x94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0070fd93 MOV EBX,ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xa3c3b8u));  /* 0070fd95 MOV dword ptr [ESP + 0x20],0xa3c3b8 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x25u));  /* 0070fd9d MOV dword ptr [ESP + 0x24],0x25 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0070fda5 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 0070fda9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fdaeu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70fda9u; recomp_jump(c, 0x70fdaeu); return;
}
__attribute__((noinline)) void fn_0070fdae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0070fdae MOV ECX,dword ptr [ESP + 0x24] */
    c->r[7] = c->r[0];  /* 0070fdb2 MOV EDI,EAX */
    {   /* 0070fdb4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0070fdb6 MOV dword ptr [ESP + 0x28],EDI */
    rep_stosd(c);  /* 0070fdba STOSD.REP */
    {   /* 0070fdbc ADD ESP,0x4 */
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
    wr8((c->r[4] + 0x2cu), (uint8_t)((uint8_t)c->r[0]));  /* 0070fdbf MOV byte ptr [ESP + 0x2c],AL */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xa3c5a8u));  /* 0070fdc3 MOV dword ptr [ESP + 0x1c],0xa3c5a8 */
    c->r[0] = rd32((c->r[3] + 0x1f8u));  /* 0070fdcb MOV EAX,dword ptr [EBX + 0x1f8] */
    {   /* 0070fdd1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fdd3 CMP EAX,EBP */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[5]));  /* 0070fdd5 MOV dword ptr [ESP + 0x38],EBP */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70fdd9u; recomp_jump(c, 0x70fe1du); return; }  /* 0070fdd9 JBE 0x70fe1d */
    c->eip = 0x70fdd9u; recomp_jump(c, 0x70fddbu); return;
}
__attribute__((noinline)) void fn_0070fddb(X86 *RECOMP_CTX c) {
    c->eip = 0x70fddbu; recomp_jump(c, 0x70fde0u); return;  /* 0070fddb JMP 0x70fde0 */
}
__attribute__((noinline)) void fn_0070fde0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1f0u));  /* 0070fde0 MOV EAX,dword ptr [EBX + 0x1f0] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 4u));  /* 0070fde6 MOV ECX,dword ptr [EAX + ESI*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070fde9 MOV EDX,dword ptr [ECX] */
    {   /* 0070fdeb CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70fdeeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fdebu; recomp_jump(c, 0x70fdeeu); return;
}
__attribute__((noinline)) void fn_0070fdee(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0070fdee MOV EDI,dword ptr [EAX] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0070fdf0 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070fdf4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fdf5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0070fdf6 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0070fdfa CALL 0x70d820 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fdffu);
        recomp_call(c, 0x70d820u);
    }
    c->eip = 0x70fdfau; recomp_jump(c, 0x70fdffu); return;
}
__attribute__((noinline)) void fn_0070fdff(X86 *RECOMP_CTX c) {
    {   /* 0070fdff TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70fe01u; recomp_jump(c, 0x70fe12u); return; }  /* 0070fe01 JNE 0x70fe12 */
    c->eip = 0x70fe01u; recomp_jump(c, 0x70fe03u); return;
}
__attribute__((noinline)) void fn_0070fe03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0070fe03 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0070fe07 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fe08 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0070fe09 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0070fe0d CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fe12u);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x70fe0du; recomp_jump(c, 0x70fe12u); return;
}
__attribute__((noinline)) void fn_0070fe12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1f8u));  /* 0070fe12 MOV EAX,dword ptr [EBX + 0x1f8] */
    {   /* 0070fe18 INC ESI */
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
    {   /* 0070fe19 CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70fe1bu; recomp_jump(c, 0x70fde0u); return; }  /* 0070fe1b JB 0x70fde0 */
    c->eip = 0x70fe1bu; recomp_jump(c, 0x70fe1du); return;
}
__attribute__((noinline)) void fn_0070fe1d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0070fe1d MOV EDX,dword ptr [ESP + 0x28] */
    c->r[0] = (uint32_t)((uint16_t)c->r[2]);  /* 0070fe21 MOVZX EAX,DX */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0070fe24 SHL EAX,0x2 */
    {   /* 0070fe27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0070fe28 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 0070fe2c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fe31u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70fe2cu; recomp_jump(c, 0x70fe31u); return;
}
__attribute__((noinline)) void fn_0070fe31(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0070fe31 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[7] = c->r[0];  /* 0070fe35 MOV EDI,EAX */
    {   /* 0070fe37 ADD ESP,0x4 */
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
    {   /* 0070fe3a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fe3c CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0070fe3e MOV dword ptr [ESP + 0x10],EDI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70fe42u; recomp_jump(c, 0x70fe5eu); return; }  /* 0070fe42 JBE 0x70fe5e */
    c->eip = 0x70fe42u; recomp_jump(c, 0x70fe44u); return;
}
__attribute__((noinline)) void fn_0070fe44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0070fe44 MOV ECX,dword ptr [ESP + 0x24] */
    c->eip = 0x70fe48u; recomp_jump(c, 0x70fe50u); return;  /* 0070fe48 JMP 0x70fe50 */
}
__attribute__((noinline)) void fn_0070fe50(X86 *RECOMP_CTX c) {
    {   /* 0070fe50 CMP dword ptr [ECX + EAX*0x4],EBP */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x70fe53u; recomp_jump(c, 0x70ff53u); return; }  /* 0070fe53 JNE 0x70ff53 */
    c->eip = 0x70fe53u; recomp_jump(c, 0x70fe59u); return;
}
__attribute__((noinline)) void fn_0070fe59(X86 *RECOMP_CTX c) {
    {   /* 0070fe59 INC EAX */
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
    {   /* 0070fe5a CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x70fe5cu; recomp_jump(c, 0x70fe50u); return; }  /* 0070fe5c JB 0x70fe50 */
    c->eip = 0x70fe5cu; recomp_jump(c, 0x70fe5eu); return;
}
__attribute__((noinline)) void fn_0070fe5e(X86 *RECOMP_CTX c) {
    {   /* 0070fe5e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70fe5eu; recomp_jump(c, 0x70fe60u); return;
}
__attribute__((noinline)) void fn_0070fe60(X86 *RECOMP_CTX c) {
    {   /* 0070fe60 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x70fe62u; recomp_jump(c, 0x70feb0u); return; }  /* 0070fe62 JE 0x70feb0 */
    c->eip = 0x70fe62u; recomp_jump(c, 0x70fe64u); return;
}
__attribute__((noinline)) void fn_0070fe64(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0070fe64 MOV ESI,dword ptr [EAX + 0x4] */
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 0070fe67 MOV BP,word ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0070fe6b MOV EAX,dword ptr [EAX] */
    {   /* 0070fe6d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70fe6fu; recomp_jump(c, 0x70fea6u); return; }  /* 0070fe6f JNE 0x70fea6 */
    c->eip = 0x70fe6fu; recomp_jump(c, 0x70fe71u); return;
}
__attribute__((noinline)) void fn_0070fe71(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0070fe71 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0070fe75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0070fe76 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0070fe7a CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70fe7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fe7au; recomp_jump(c, 0x70fe7du); return;
}
__attribute__((noinline)) void fn_0070fe7d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0070fe7d MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0070fe81 INC EAX */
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
    {   /* 0070fe82 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x70fe84u; recomp_jump(c, 0x70fea0u); return; }  /* 0070fe84 JAE 0x70fea0 */
    c->eip = 0x70fe84u; recomp_jump(c, 0x70fe86u); return;
}
__attribute__((noinline)) void fn_0070fe86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0070fe86 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[3] = c->r[3];  /* 0070fe8a LEA EBX,dword ptr [EBX] */
    c->eip = 0x70fe8au; recomp_jump(c, 0x70fe90u); return;
}
__attribute__((noinline)) void fn_0070fe90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + c->r[0] * 4u));  /* 0070fe90 MOV ECX,dword ptr [EDX + EAX*0x4] */
    {   /* 0070fe93 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70fe95u; recomp_jump(c, 0x70ff5bu); return; }  /* 0070fe95 JNE 0x70ff5b */
    c->eip = 0x70fe95u; recomp_jump(c, 0x70fe9bu); return;
}
__attribute__((noinline)) void fn_0070fe9b(X86 *RECOMP_CTX c) {
    {   /* 0070fe9b INC EAX */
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
    {   /* 0070fe9c CMP EAX,EDI */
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
    if (c->eflags_cf) { c->eip = 0x70fe9eu; recomp_jump(c, 0x70fe90u); return; }  /* 0070fe9e JB 0x70fe90 */
    c->eip = 0x70fe9eu; recomp_jump(c, 0x70fea0u); return;
}
__attribute__((noinline)) void fn_0070fea0(X86 *RECOMP_CTX c) {
    {   /* 0070fea0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70fea0u; recomp_jump(c, 0x70fea2u); return;
}
__attribute__((noinline)) void fn_0070fea2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0070fea2 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x70fea2u; recomp_jump(c, 0x70fea6u); return;
}
__attribute__((noinline)) void fn_0070fea6(X86 *RECOMP_CTX c) {
    {   /* 0070fea6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0070fea8 MOVZX ECX,BP */
    wr32((c->r[7] + c->r[1] * 4u), (uint32_t)(c->r[6]));  /* 0070feab MOV dword ptr [EDI + ECX*0x4],ESI */
    if (!c->eflags_zf) { c->eip = 0x70feaeu; recomp_jump(c, 0x70fe64u); return; }  /* 0070feae JNE 0x70fe64 */
    c->eip = 0x70feaeu; recomp_jump(c, 0x70feb0u); return;
}
__attribute__((noinline)) void fn_0070feb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x220u));  /* 0070feb0 MOV EAX,dword ptr [EBX + 0x220] */
    {   /* 0070feb6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070feb8 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070febc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070febd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0070febf LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0070fec3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fec4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x2u));  /* 0070fec5 MOV dword ptr [ESP + 0x24],0x2 */
    {   /* 0070fecd CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70fed0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70fecdu; recomp_jump(c, 0x70fed0u); return;
}
__attribute__((noinline)) void fn_0070fed0(X86 *RECOMP_CTX c) {
    {   /* 0070fed0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fed2 ADD ESP,0x14 */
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
    {   /* 0070fed5 CMP word ptr [ESP + 0x14],SI */
        uint32_t ad_ = (c->r[4] + 0x14u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70fedau; recomp_jump(c, 0x70fef5u); return; }  /* 0070feda JBE 0x70fef5 */
    c->eip = 0x70fedau; recomp_jump(c, 0x70fedcu); return;
}
__attribute__((noinline)) void fn_0070fedc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0070fedc LEA ESP,dword ptr [ESP] */
    c->eip = 0x70fedcu; recomp_jump(c, 0x70fee0u); return;
}
__attribute__((noinline)) void fn_0070fee0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + c->r[6] * 4u));  /* 0070fee0 MOV EDX,dword ptr [EDI + ESI*0x4] */
    {   /* 0070fee3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0070fee4 MOV ECX,EBX */
    {   /* 0070fee6 CALL 0x70f050 */
        c->r[4] -= 4; wr32(c->r[4], 0x70feebu);
        recomp_call(c, 0x70f050u);
    }
    c->eip = 0x70fee6u; recomp_jump(c, 0x70feebu); return;
}
__attribute__((noinline)) void fn_0070feeb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0070feeb MOVZX EAX,word ptr [ESP + 0x14] */
    {   /* 0070fef0 INC ESI */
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
    {   /* 0070fef1 CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70fef3u; recomp_jump(c, 0x70fee0u); return; }  /* 0070fef3 JB 0x70fee0 */
    c->eip = 0x70fef3u; recomp_jump(c, 0x70fef5u); return;
}
__attribute__((noinline)) void fn_0070fef5(X86 *RECOMP_CTX c) {
    {   /* 0070fef5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070fef6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fefbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x70fef6u; recomp_jump(c, 0x70fefbu); return;
}
__attribute__((noinline)) void fn_0070fefb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1f8u));  /* 0070fefb MOV EAX,dword ptr [EBX + 0x1f8] */
    {   /* 0070ff01 ADD ESP,0x4 */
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
    {   /* 0070ff04 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070ff06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ff08u; recomp_jump(c, 0x70ff9eu); return; }  /* 0070ff08 JBE 0x70ff9e */
    c->eip = 0x70ff08u; recomp_jump(c, 0x70ff0eu); return;
}
__attribute__((noinline)) void fn_0070ff0e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0070ff0e MOV EDI,EDI */
    c->eip = 0x70ff0eu; recomp_jump(c, 0x70ff10u); return;
}
__attribute__((noinline)) void fn_0070ff10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x1f0u));  /* 0070ff10 MOV ECX,dword ptr [EBX + 0x1f0] */
    c->r[1] = rd32((c->r[1] + c->r[7] * 4u));  /* 0070ff16 MOV ECX,dword ptr [ECX + EDI*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0070ff19 MOV EDX,dword ptr [ECX] */
    {   /* 0070ff1b CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ff1eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ff1bu; recomp_jump(c, 0x70ff1eu); return;
}
__attribute__((noinline)) void fn_0070ff1e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[0]);  /* 0070ff1e MOV EBP,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070ff20 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070ff24 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0070ff25 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0070ff29 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ff2cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ff29u; recomp_jump(c, 0x70ff2cu); return;
}
__attribute__((noinline)) void fn_0070ff2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0070ff2c MOV ECX,dword ptr [ESP + 0x24] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070ff30 MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 0070ff33 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x70ff35u; recomp_jump(c, 0x70ff6cu); return; }  /* 0070ff35 JE 0x70ff6c */
    c->eip = 0x70ff35u; recomp_jump(c, 0x70ff37u); return;
}
__attribute__((noinline)) void fn_0070ff37(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0070ff37 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070ff3a MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0070ff3e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ff3f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0070ff40 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0070ff44 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ff47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ff44u; recomp_jump(c, 0x70ff47u); return;
}
__attribute__((noinline)) void fn_0070ff47(X86 *RECOMP_CTX c) {
    {   /* 0070ff47 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ff49u; recomp_jump(c, 0x70ff62u); return; }  /* 0070ff49 JNE 0x70ff62 */
    c->eip = 0x70ff49u; recomp_jump(c, 0x70ff4bu); return;
}
__attribute__((noinline)) void fn_0070ff4b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0070ff4b MOV ESI,dword ptr [ESI] */
    {   /* 0070ff4d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70ff4fu; recomp_jump(c, 0x70ff37u); return; }  /* 0070ff4f JNE 0x70ff37 */
    c->eip = 0x70ff4fu; recomp_jump(c, 0x70ff51u); return;
}
__attribute__((noinline)) void fn_0070ff51(X86 *RECOMP_CTX c) {
    c->eip = 0x70ff51u; recomp_jump(c, 0x70ff6cu); return;  /* 0070ff51 JMP 0x70ff6c */
}
__attribute__((noinline)) void fn_0070ff53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0070ff53 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x70ff56u; recomp_jump(c, 0x70fe60u); return;  /* 0070ff56 JMP 0x70fe60 */
}
__attribute__((noinline)) void fn_0070ff5b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0070ff5b MOV EAX,ECX */
    c->eip = 0x70ff5du; recomp_jump(c, 0x70fea2u); return;  /* 0070ff5d JMP 0x70fea2 */
}
__attribute__((noinline)) void fn_0070ff62(X86 *RECOMP_CTX c) {
    {   /* 0070ff62 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 0070ff64 MOV CX,word ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0070ff68 MOV dword ptr [ESP + 0x18],ECX */
    c->eip = 0x70ff68u; recomp_jump(c, 0x70ff6cu); return;
}
__attribute__((noinline)) void fn_0070ff6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x220u));  /* 0070ff6c MOV EAX,dword ptr [EBX + 0x220] */
    {   /* 0070ff72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0070ff74 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0070ff78 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ff79 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0070ff7b LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0070ff7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ff80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x2u));  /* 0070ff81 MOV dword ptr [ESP + 0x24],0x2 */
    {   /* 0070ff89 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ff8cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ff89u; recomp_jump(c, 0x70ff8cu); return;
}
__attribute__((noinline)) void fn_0070ff8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1f8u));  /* 0070ff8c MOV EAX,dword ptr [EBX + 0x1f8] */
    {   /* 0070ff92 ADD ESP,0x14 */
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
    {   /* 0070ff95 INC EDI */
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
    {   /* 0070ff96 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x70ff98u; recomp_jump(c, 0x70ff10u); return; }  /* 0070ff98 JB 0x70ff10 */
    c->eip = 0x70ff98u; recomp_jump(c, 0x70ff9eu); return;
}
__attribute__((noinline)) void fn_0070ff9e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0070ff9e LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0xffffffffu));  /* 0070ffa2 MOV dword ptr [ESP + 0x38],0xffffffff */
    {   /* 0070ffaa CALL 0x70e090 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ffafu);
        recomp_call(c, 0x70e090u);
    }
    c->eip = 0x70ffaau; recomp_jump(c, 0x70ffafu); return;
}
__attribute__((noinline)) void fn_0070ffaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0070ffaf MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0070ffb3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0070ffb4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0070ffb5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0070ffb6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070ffb7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0070ffbe ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070ffc1 RET */
}
__attribute__((noinline)) void fn_0070ffd0(X86 *RECOMP_CTX c) {
    {   /* 0070ffd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0070ffd1 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0070ffd3 MOV EAX,dword ptr [ESI] */
    {   /* 0070ffd5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070ffd6 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ffd9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ffd6u; recomp_jump(c, 0x70ffd9u); return;
}
__attribute__((noinline)) void fn_0070ffd9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0070ffd9 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0070ffdb MOV ECX,ESI */
    {   /* 0070ffdd CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x70ffe0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70ffddu; recomp_jump(c, 0x70ffe0u); return;
}
__attribute__((noinline)) void fn_0070ffe0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070ffe0 MOV ECX,ESI */
    {   /* 0070ffe2 CALL 0x70fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ffe7u);
        recomp_call(c, 0x70fd70u);
    }
    c->eip = 0x70ffe2u; recomp_jump(c, 0x70ffe7u); return;
}
__attribute__((noinline)) void fn_0070ffe7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070ffe7 MOV ECX,ESI */
    {   /* 0070ffe9 CALL 0x70ed50 */
        c->r[4] -= 4; wr32(c->r[4], 0x70ffeeu);
        recomp_call(c, 0x70ed50u);
    }
    c->eip = 0x70ffe9u; recomp_jump(c, 0x70ffeeu); return;
}
__attribute__((noinline)) void fn_0070ffee(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0070ffee MOV ECX,ESI */
    {   /* 0070fff0 CALL 0x70ee60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70fff5u);
        recomp_call(c, 0x70ee60u);
    }
    c->eip = 0x70fff0u; recomp_jump(c, 0x70fff5u); return;
}
__attribute__((noinline)) void fn_0070fff5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f8u));  /* 0070fff5 MOV EAX,dword ptr [ESI + 0x1f8] */
    {   /* 0070fffb XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070fffd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x70ffffu; recomp_jump(c, 0x71001bu); return; }  /* 0070ffff JBE 0x71001b */
    c->eip = 0x70ffffu; recomp_jump(c, 0x710001u); return;
}
bool unit_0070c0c0(X86* c, uint32_t va) {
    switch (va) {
    case 0x70c0c0: fn_0070c0c0(c); return true;
    case 0x70c0d0: fn_0070c0d0(c); return true;
    case 0x70c0d7: fn_0070c0d7(c); return true;
    case 0x70c0e2: fn_0070c0e2(c); return true;
    case 0x70c0f0: fn_0070c0f0(c); return true;
    case 0x70c0fc: fn_0070c0fc(c); return true;
    case 0x70c105: fn_0070c105(c); return true;
    case 0x70c111: fn_0070c111(c); return true;
    case 0x70c160: fn_0070c160(c); return true;
    case 0x70c170: fn_0070c170(c); return true;
    case 0x70c177: fn_0070c177(c); return true;
    case 0x70c182: fn_0070c182(c); return true;
    case 0x70c197: fn_0070c197(c); return true;
    case 0x70c1a0: fn_0070c1a0(c); return true;
    case 0x70c1b0: fn_0070c1b0(c); return true;
    case 0x70c1b7: fn_0070c1b7(c); return true;
    case 0x70c1c2: fn_0070c1c2(c); return true;
    case 0x70c1d7: fn_0070c1d7(c); return true;
    case 0x70c1e0: fn_0070c1e0(c); return true;
    case 0x70c1f0: fn_0070c1f0(c); return true;
    case 0x70c1f7: fn_0070c1f7(c); return true;
    case 0x70c202: fn_0070c202(c); return true;
    case 0x70c217: fn_0070c217(c); return true;
    case 0x70c220: fn_0070c220(c); return true;
    case 0x70c230: fn_0070c230(c); return true;
    case 0x70c237: fn_0070c237(c); return true;
    case 0x70c242: fn_0070c242(c); return true;
    case 0x70c256: fn_0070c256(c); return true;
    case 0x70c260: fn_0070c260(c); return true;
    case 0x70c270: fn_0070c270(c); return true;
    case 0x70c277: fn_0070c277(c); return true;
    case 0x70c282: fn_0070c282(c); return true;
    case 0x70c296: fn_0070c296(c); return true;
    case 0x70c2a0: fn_0070c2a0(c); return true;
    case 0x70c2b0: fn_0070c2b0(c); return true;
    case 0x70c2b7: fn_0070c2b7(c); return true;
    case 0x70c2c2: fn_0070c2c2(c); return true;
    case 0x70c2d9: fn_0070c2d9(c); return true;
    case 0x70c2f0: fn_0070c2f0(c); return true;
    case 0x70c300: fn_0070c300(c); return true;
    case 0x70c307: fn_0070c307(c); return true;
    case 0x70c312: fn_0070c312(c); return true;
    case 0x70c326: fn_0070c326(c); return true;
    case 0x70c330: fn_0070c330(c); return true;
    case 0x70c33b: fn_0070c33b(c); return true;
    case 0x70c345: fn_0070c345(c); return true;
    case 0x70c34c: fn_0070c34c(c); return true;
    case 0x70c355: fn_0070c355(c); return true;
    case 0x70c35c: fn_0070c35c(c); return true;
    case 0x70c368: fn_0070c368(c); return true;
    case 0x70c378: fn_0070c378(c); return true;
    case 0x70c382: fn_0070c382(c); return true;
    case 0x70c390: fn_0070c390(c); return true;
    case 0x70c397: fn_0070c397(c); return true;
    case 0x70c3a2: fn_0070c3a2(c); return true;
    case 0x70c3b1: fn_0070c3b1(c); return true;
    case 0x70c3c0: fn_0070c3c0(c); return true;
    case 0x70c3e0: fn_0070c3e0(c); return true;
    case 0x70c3f0: fn_0070c3f0(c); return true;
    case 0x70c4f0: fn_0070c4f0(c); return true;
    case 0x70c50b: fn_0070c50b(c); return true;
    case 0x70c512: fn_0070c512(c); return true;
    case 0x70c516: fn_0070c516(c); return true;
    case 0x70c530: fn_0070c530(c); return true;
    case 0x70c53a: fn_0070c53a(c); return true;
    case 0x70c542: fn_0070c542(c); return true;
    case 0x70c546: fn_0070c546(c); return true;
    case 0x70c54c: fn_0070c54c(c); return true;
    case 0x70c552: fn_0070c552(c); return true;
    case 0x70c562: fn_0070c562(c); return true;
    case 0x70c580: fn_0070c580(c); return true;
    case 0x70c591: fn_0070c591(c); return true;
    case 0x70c5a7: fn_0070c5a7(c); return true;
    case 0x70c5b0: fn_0070c5b0(c); return true;
    case 0x70c5b7: fn_0070c5b7(c); return true;
    case 0x70c5c0: fn_0070c5c0(c); return true;
    case 0x70c5d0: fn_0070c5d0(c); return true;
    case 0x70c600: fn_0070c600(c); return true;
    case 0x70c608: fn_0070c608(c); return true;
    case 0x70c611: fn_0070c611(c); return true;
    case 0x70c65e: fn_0070c65e(c); return true;
    case 0x70c662: fn_0070c662(c); return true;
    case 0x70c66a: fn_0070c66a(c); return true;
    case 0x70c66e: fn_0070c66e(c); return true;
    case 0x70c680: fn_0070c680(c); return true;
    case 0x70c690: fn_0070c690(c); return true;
    case 0x70c6a0: fn_0070c6a0(c); return true;
    case 0x70c720: fn_0070c720(c); return true;
    case 0x70c728: fn_0070c728(c); return true;
    case 0x70c760: fn_0070c760(c); return true;
    case 0x70c770: fn_0070c770(c); return true;
    case 0x70c782: fn_0070c782(c); return true;
    case 0x70c790: fn_0070c790(c); return true;
    case 0x70c7d1: fn_0070c7d1(c); return true;
    case 0x70c80e: fn_0070c80e(c); return true;
    case 0x70c810: fn_0070c810(c); return true;
    case 0x70c838: fn_0070c838(c); return true;
    case 0x70c840: fn_0070c840(c); return true;
    case 0x70c84f: fn_0070c84f(c); return true;
    case 0x70c856: fn_0070c856(c); return true;
    case 0x70c85f: fn_0070c85f(c); return true;
    case 0x70c86e: fn_0070c86e(c); return true;
    case 0x70c87a: fn_0070c87a(c); return true;
    case 0x70c88a: fn_0070c88a(c); return true;
    case 0x70c891: fn_0070c891(c); return true;
    case 0x70c893: fn_0070c893(c); return true;
    case 0x70c8aa: fn_0070c8aa(c); return true;
    case 0x70c8b3: fn_0070c8b3(c); return true;
    case 0x70c8be: fn_0070c8be(c); return true;
    case 0x70c8d0: fn_0070c8d0(c); return true;
    case 0x70c958: fn_0070c958(c); return true;
    case 0x70c960: fn_0070c960(c); return true;
    case 0x70c96e: fn_0070c96e(c); return true;
    case 0x70c97b: fn_0070c97b(c); return true;
    case 0x70c983: fn_0070c983(c); return true;
    case 0x70c98d: fn_0070c98d(c); return true;
    case 0x70c9a0: fn_0070c9a0(c); return true;
    case 0x70c9a9: fn_0070c9a9(c); return true;
    case 0x70c9ab: fn_0070c9ab(c); return true;
    case 0x70c9b7: fn_0070c9b7(c); return true;
    case 0x70c9b9: fn_0070c9b9(c); return true;
    case 0x70c9cc: fn_0070c9cc(c); return true;
    case 0x70c9d3: fn_0070c9d3(c); return true;
    case 0x70c9e4: fn_0070c9e4(c); return true;
    case 0x70c9f8: fn_0070c9f8(c); return true;
    case 0x70ca04: fn_0070ca04(c); return true;
    case 0x70ca0e: fn_0070ca0e(c); return true;
    case 0x70ca22: fn_0070ca22(c); return true;
    case 0x70ca2e: fn_0070ca2e(c); return true;
    case 0x70ca38: fn_0070ca38(c); return true;
    case 0x70ca50: fn_0070ca50(c); return true;
    case 0x70ca5b: fn_0070ca5b(c); return true;
    case 0x70ca64: fn_0070ca64(c); return true;
    case 0x70ca74: fn_0070ca74(c); return true;
    case 0x70ca80: fn_0070ca80(c); return true;
    case 0x70ca8a: fn_0070ca8a(c); return true;
    case 0x70ca9f: fn_0070ca9f(c); return true;
    case 0x70cab4: fn_0070cab4(c); return true;
    case 0x70cabb: fn_0070cabb(c); return true;
    case 0x70cac3: fn_0070cac3(c); return true;
    case 0x70cacf: fn_0070cacf(c); return true;
    case 0x70cad9: fn_0070cad9(c); return true;
    case 0x70cae8: fn_0070cae8(c); return true;
    case 0x70caf0: fn_0070caf0(c); return true;
    case 0x70cb01: fn_0070cb01(c); return true;
    case 0x70cb03: fn_0070cb03(c); return true;
    case 0x70cb10: fn_0070cb10(c); return true;
    case 0x70cb4f: fn_0070cb4f(c); return true;
    case 0x70cc00: fn_0070cc00(c); return true;
    case 0x70cc0f: fn_0070cc0f(c); return true;
    case 0x70cc15: fn_0070cc15(c); return true;
    case 0x70cc1d: fn_0070cc1d(c); return true;
    case 0x70cc30: fn_0070cc30(c); return true;
    case 0x70cc3e: fn_0070cc3e(c); return true;
    case 0x70cc4c: fn_0070cc4c(c); return true;
    case 0x70cc57: fn_0070cc57(c); return true;
    case 0x70cc5f: fn_0070cc5f(c); return true;
    case 0x70cc70: fn_0070cc70(c); return true;
    case 0x70cc78: fn_0070cc78(c); return true;
    case 0x70cc7f: fn_0070cc7f(c); return true;
    case 0x70cc85: fn_0070cc85(c); return true;
    case 0x70cc88: fn_0070cc88(c); return true;
    case 0x70cc90: fn_0070cc90(c); return true;
    case 0x70ccb2: fn_0070ccb2(c); return true;
    case 0x70ccc5: fn_0070ccc5(c); return true;
    case 0x70cccc: fn_0070cccc(c); return true;
    case 0x70ccf7: fn_0070ccf7(c); return true;
    case 0x70cd20: fn_0070cd20(c); return true;
    case 0x70cd50: fn_0070cd50(c); return true;
    case 0x70cd71: fn_0070cd71(c); return true;
    case 0x70cd86: fn_0070cd86(c); return true;
    case 0x70cd8d: fn_0070cd8d(c); return true;
    case 0x70cdc0: fn_0070cdc0(c); return true;
    case 0x70cdc2: fn_0070cdc2(c); return true;
    case 0x70cdd7: fn_0070cdd7(c); return true;
    case 0x70cdf0: fn_0070cdf0(c); return true;
    case 0x70ce00: fn_0070ce00(c); return true;
    case 0x70ce09: fn_0070ce09(c); return true;
    case 0x70ce29: fn_0070ce29(c); return true;
    case 0x70ce38: fn_0070ce38(c); return true;
    case 0x70ce42: fn_0070ce42(c); return true;
    case 0x70ce45: fn_0070ce45(c); return true;
    case 0x70ce66: fn_0070ce66(c); return true;
    case 0x70ce89: fn_0070ce89(c); return true;
    case 0x70ce98: fn_0070ce98(c); return true;
    case 0x70ce99: fn_0070ce99(c); return true;
    case 0x70cea0: fn_0070cea0(c); return true;
    case 0x70ceb0: fn_0070ceb0(c); return true;
    case 0x70ceb9: fn_0070ceb9(c); return true;
    case 0x70ced8: fn_0070ced8(c); return true;
    case 0x70cee3: fn_0070cee3(c); return true;
    case 0x70cee5: fn_0070cee5(c); return true;
    case 0x70cf06: fn_0070cf06(c); return true;
    case 0x70cf29: fn_0070cf29(c); return true;
    case 0x70cf37: fn_0070cf37(c); return true;
    case 0x70cf40: fn_0070cf40(c); return true;
    case 0x70cf5d: fn_0070cf5d(c); return true;
    case 0x70cf73: fn_0070cf73(c); return true;
    case 0x70cf81: fn_0070cf81(c); return true;
    case 0x70cf8e: fn_0070cf8e(c); return true;
    case 0x70cf9b: fn_0070cf9b(c); return true;
    case 0x70cfab: fn_0070cfab(c); return true;
    case 0x70cfb9: fn_0070cfb9(c); return true;
    case 0x70cfc6: fn_0070cfc6(c); return true;
    case 0x70cfd3: fn_0070cfd3(c); return true;
    case 0x70cfe3: fn_0070cfe3(c); return true;
    case 0x70cff1: fn_0070cff1(c); return true;
    case 0x70cffe: fn_0070cffe(c); return true;
    case 0x70d00f: fn_0070d00f(c); return true;
    case 0x70d015: fn_0070d015(c); return true;
    case 0x70d020: fn_0070d020(c); return true;
    case 0x70d02a: fn_0070d02a(c); return true;
    case 0x70d05b: fn_0070d05b(c); return true;
    case 0x70d06a: fn_0070d06a(c); return true;
    case 0x70d078: fn_0070d078(c); return true;
    case 0x70d080: fn_0070d080(c); return true;
    case 0x70d08b: fn_0070d08b(c); return true;
    case 0x70d091: fn_0070d091(c); return true;
    case 0x70d095: fn_0070d095(c); return true;
    case 0x70d09e: fn_0070d09e(c); return true;
    case 0x70d0a4: fn_0070d0a4(c); return true;
    case 0x70d0ad: fn_0070d0ad(c); return true;
    case 0x70d0b1: fn_0070d0b1(c); return true;
    case 0x70d0da: fn_0070d0da(c); return true;
    case 0x70d0f0: fn_0070d0f0(c); return true;
    case 0x70d0f8: fn_0070d0f8(c); return true;
    case 0x70d110: fn_0070d110(c); return true;
    case 0x70d120: fn_0070d120(c); return true;
    case 0x70d130: fn_0070d130(c); return true;
    case 0x70d13b: fn_0070d13b(c); return true;
    case 0x70d142: fn_0070d142(c); return true;
    case 0x70d150: fn_0070d150(c); return true;
    case 0x70d15e: fn_0070d15e(c); return true;
    case 0x70d165: fn_0070d165(c); return true;
    case 0x70d170: fn_0070d170(c); return true;
    case 0x70d17e: fn_0070d17e(c); return true;
    case 0x70d182: fn_0070d182(c); return true;
    case 0x70d187: fn_0070d187(c); return true;
    case 0x70d18e: fn_0070d18e(c); return true;
    case 0x70d196: fn_0070d196(c); return true;
    case 0x70d1a0: fn_0070d1a0(c); return true;
    case 0x70d1ae: fn_0070d1ae(c); return true;
    case 0x70d1b9: fn_0070d1b9(c); return true;
    case 0x70d1c0: fn_0070d1c0(c); return true;
    case 0x70d1ce: fn_0070d1ce(c); return true;
    case 0x70d1d2: fn_0070d1d2(c); return true;
    case 0x70d1d9: fn_0070d1d9(c); return true;
    case 0x70d1dd: fn_0070d1dd(c); return true;
    case 0x70d1e1: fn_0070d1e1(c); return true;
    case 0x70d1e5: fn_0070d1e5(c); return true;
    case 0x70d1ec: fn_0070d1ec(c); return true;
    case 0x70d200: fn_0070d200(c); return true;
    case 0x70d20d: fn_0070d20d(c); return true;
    case 0x70d215: fn_0070d215(c); return true;
    case 0x70d21e: fn_0070d21e(c); return true;
    case 0x70d230: fn_0070d230(c); return true;
    case 0x70d252: fn_0070d252(c); return true;
    case 0x70d26b: fn_0070d26b(c); return true;
    case 0x70d273: fn_0070d273(c); return true;
    case 0x70d279: fn_0070d279(c); return true;
    case 0x70d290: fn_0070d290(c); return true;
    case 0x70d29f: fn_0070d29f(c); return true;
    case 0x70d2aa: fn_0070d2aa(c); return true;
    case 0x70d2bd: fn_0070d2bd(c); return true;
    case 0x70d2cb: fn_0070d2cb(c); return true;
    case 0x70d2d8: fn_0070d2d8(c); return true;
    case 0x70d2e0: fn_0070d2e0(c); return true;
    case 0x70d2f0: fn_0070d2f0(c); return true;
    case 0x70d301: fn_0070d301(c); return true;
    case 0x70d318: fn_0070d318(c); return true;
    case 0x70d326: fn_0070d326(c); return true;
    case 0x70d333: fn_0070d333(c); return true;
    case 0x70d341: fn_0070d341(c); return true;
    case 0x70d354: fn_0070d354(c); return true;
    case 0x70d362: fn_0070d362(c); return true;
    case 0x70d36f: fn_0070d36f(c); return true;
    case 0x70d380: fn_0070d380(c); return true;
    case 0x70d39f: fn_0070d39f(c); return true;
    case 0x70d3a1: fn_0070d3a1(c); return true;
    case 0x70d3b0: fn_0070d3b0(c); return true;
    case 0x70d3ba: fn_0070d3ba(c); return true;
    case 0x70d3cc: fn_0070d3cc(c); return true;
    case 0x70d3d3: fn_0070d3d3(c); return true;
    case 0x70d3e2: fn_0070d3e2(c); return true;
    case 0x70d400: fn_0070d400(c); return true;
    case 0x70d40a: fn_0070d40a(c); return true;
    case 0x70d410: fn_0070d410(c); return true;
    case 0x70d41a: fn_0070d41a(c); return true;
    case 0x70d420: fn_0070d420(c); return true;
    case 0x70d430: fn_0070d430(c); return true;
    case 0x70d440: fn_0070d440(c); return true;
    case 0x70d455: fn_0070d455(c); return true;
    case 0x70d45c: fn_0070d45c(c); return true;
    case 0x70d465: fn_0070d465(c); return true;
    case 0x70d46c: fn_0070d46c(c); return true;
    case 0x70d46d: fn_0070d46d(c); return true;
    case 0x70d47b: fn_0070d47b(c); return true;
    case 0x70d490: fn_0070d490(c); return true;
    case 0x70d497: fn_0070d497(c); return true;
    case 0x70d4ac: fn_0070d4ac(c); return true;
    case 0x70d4c0: fn_0070d4c0(c); return true;
    case 0x70d4d1: fn_0070d4d1(c); return true;
    case 0x70d4d8: fn_0070d4d8(c); return true;
    case 0x70d4e1: fn_0070d4e1(c); return true;
    case 0x70d4e8: fn_0070d4e8(c); return true;
    case 0x70d4e9: fn_0070d4e9(c); return true;
    case 0x70d4f7: fn_0070d4f7(c); return true;
    case 0x70d503: fn_0070d503(c); return true;
    case 0x70d512: fn_0070d512(c); return true;
    case 0x70d51e: fn_0070d51e(c); return true;
    case 0x70d527: fn_0070d527(c); return true;
    case 0x70d52e: fn_0070d52e(c); return true;
    case 0x70d532: fn_0070d532(c); return true;
    case 0x70d53a: fn_0070d53a(c); return true;
    case 0x70d544: fn_0070d544(c); return true;
    case 0x70d54d: fn_0070d54d(c); return true;
    case 0x70d555: fn_0070d555(c); return true;
    case 0x70d572: fn_0070d572(c); return true;
    case 0x70d590: fn_0070d590(c); return true;
    case 0x70d5bf: fn_0070d5bf(c); return true;
    case 0x70d5d3: fn_0070d5d3(c); return true;
    case 0x70d5e6: fn_0070d5e6(c); return true;
    case 0x70d600: fn_0070d600(c); return true;
    case 0x70d60f: fn_0070d60f(c); return true;
    case 0x70d613: fn_0070d613(c); return true;
    case 0x70d622: fn_0070d622(c); return true;
    case 0x70d62f: fn_0070d62f(c); return true;
    case 0x70d640: fn_0070d640(c); return true;
    case 0x70d650: fn_0070d650(c); return true;
    case 0x70d657: fn_0070d657(c); return true;
    case 0x70d660: fn_0070d660(c); return true;
    case 0x70d667: fn_0070d667(c); return true;
    case 0x70d668: fn_0070d668(c); return true;
    case 0x70d676: fn_0070d676(c); return true;
    case 0x70d683: fn_0070d683(c); return true;
    case 0x70d692: fn_0070d692(c); return true;
    case 0x70d69f: fn_0070d69f(c); return true;
    case 0x70d6a8: fn_0070d6a8(c); return true;
    case 0x70d6af: fn_0070d6af(c); return true;
    case 0x70d6b3: fn_0070d6b3(c); return true;
    case 0x70d6bb: fn_0070d6bb(c); return true;
    case 0x70d6c5: fn_0070d6c5(c); return true;
    case 0x70d6cd: fn_0070d6cd(c); return true;
    case 0x70d6d5: fn_0070d6d5(c); return true;
    case 0x70d6e0: fn_0070d6e0(c); return true;
    case 0x70d705: fn_0070d705(c); return true;
    case 0x70d719: fn_0070d719(c); return true;
    case 0x70d72e: fn_0070d72e(c); return true;
    case 0x70d745: fn_0070d745(c); return true;
    case 0x70d760: fn_0070d760(c); return true;
    case 0x70d772: fn_0070d772(c); return true;
    case 0x70d780: fn_0070d780(c); return true;
    case 0x70d790: fn_0070d790(c); return true;
    case 0x70d797: fn_0070d797(c); return true;
    case 0x70d79e: fn_0070d79e(c); return true;
    case 0x70d7a5: fn_0070d7a5(c); return true;
    case 0x70d7a6: fn_0070d7a6(c); return true;
    case 0x70d7b2: fn_0070d7b2(c); return true;
    case 0x70d7cc: fn_0070d7cc(c); return true;
    case 0x70d7d3: fn_0070d7d3(c); return true;
    case 0x70d7d9: fn_0070d7d9(c); return true;
    case 0x70d7ee: fn_0070d7ee(c); return true;
    case 0x70d7f5: fn_0070d7f5(c); return true;
    case 0x70d820: fn_0070d820(c); return true;
    case 0x70d82f: fn_0070d82f(c); return true;
    case 0x70d839: fn_0070d839(c); return true;
    case 0x70d840: fn_0070d840(c); return true;
    case 0x70d84c: fn_0070d84c(c); return true;
    case 0x70d850: fn_0070d850(c); return true;
    case 0x70d856: fn_0070d856(c); return true;
    case 0x70d85e: fn_0070d85e(c); return true;
    case 0x70d8e0: fn_0070d8e0(c); return true;
    case 0x70d8ed: fn_0070d8ed(c); return true;
    case 0x70d8fd: fn_0070d8fd(c); return true;
    case 0x70d90d: fn_0070d90d(c); return true;
    case 0x70d91d: fn_0070d91d(c); return true;
    case 0x70d921: fn_0070d921(c); return true;
    case 0x70d931: fn_0070d931(c); return true;
    case 0x70d935: fn_0070d935(c); return true;
    case 0x70d939: fn_0070d939(c); return true;
    case 0x70d93a: fn_0070d93a(c); return true;
    case 0x70d970: fn_0070d970(c); return true;
    case 0x70d98d: fn_0070d98d(c); return true;
    case 0x70d990: fn_0070d990(c); return true;
    case 0x70d9a0: fn_0070d9a0(c); return true;
    case 0x70d9c0: fn_0070d9c0(c); return true;
    case 0x70d9c8: fn_0070d9c8(c); return true;
    case 0x70d9ce: fn_0070d9ce(c); return true;
    case 0x70d9e7: fn_0070d9e7(c); return true;
    case 0x70d9f0: fn_0070d9f0(c); return true;
    case 0x70da05: fn_0070da05(c); return true;
    case 0x70da09: fn_0070da09(c); return true;
    case 0x70da0d: fn_0070da0d(c); return true;
    case 0x70da10: fn_0070da10(c); return true;
    case 0x70da20: fn_0070da20(c); return true;
    case 0x70da30: fn_0070da30(c); return true;
    case 0x70da3e: fn_0070da3e(c); return true;
    case 0x70da48: fn_0070da48(c); return true;
    case 0x70da4c: fn_0070da4c(c); return true;
    case 0x70da54: fn_0070da54(c); return true;
    case 0x70da56: fn_0070da56(c); return true;
    case 0x70da60: fn_0070da60(c); return true;
    case 0x70da75: fn_0070da75(c); return true;
    case 0x70da80: fn_0070da80(c); return true;
    case 0x70da90: fn_0070da90(c); return true;
    case 0x70db10: fn_0070db10(c); return true;
    case 0x70db35: fn_0070db35(c); return true;
    case 0x70db3b: fn_0070db3b(c); return true;
    case 0x70db49: fn_0070db49(c); return true;
    case 0x70db4d: fn_0070db4d(c); return true;
    case 0x70db5a: fn_0070db5a(c); return true;
    case 0x70db62: fn_0070db62(c); return true;
    case 0x70db6e: fn_0070db6e(c); return true;
    case 0x70db6f: fn_0070db6f(c); return true;
    case 0x70db80: fn_0070db80(c); return true;
    case 0x70db8f: fn_0070db8f(c); return true;
    case 0x70db9c: fn_0070db9c(c); return true;
    case 0x70dba0: fn_0070dba0(c); return true;
    case 0x70dbad: fn_0070dbad(c); return true;
    case 0x70dbb4: fn_0070dbb4(c); return true;
    case 0x70dbb8: fn_0070dbb8(c); return true;
    case 0x70dbbf: fn_0070dbbf(c); return true;
    case 0x70dbc6: fn_0070dbc6(c); return true;
    case 0x70dbc8: fn_0070dbc8(c); return true;
    case 0x70dbd2: fn_0070dbd2(c); return true;
    case 0x70dbda: fn_0070dbda(c); return true;
    case 0x70dbe5: fn_0070dbe5(c); return true;
    case 0x70dbe6: fn_0070dbe6(c); return true;
    case 0x70dbe7: fn_0070dbe7(c); return true;
    case 0x70dbf0: fn_0070dbf0(c); return true;
    case 0x70dc00: fn_0070dc00(c); return true;
    case 0x70dc0f: fn_0070dc0f(c); return true;
    case 0x70dc1a: fn_0070dc1a(c); return true;
    case 0x70dc20: fn_0070dc20(c); return true;
    case 0x70dc30: fn_0070dc30(c); return true;
    case 0x70dc36: fn_0070dc36(c); return true;
    case 0x70dc56: fn_0070dc56(c); return true;
    case 0x70dc5a: fn_0070dc5a(c); return true;
    case 0x70dc64: fn_0070dc64(c); return true;
    case 0x70dc68: fn_0070dc68(c); return true;
    case 0x70dc6c: fn_0070dc6c(c); return true;
    case 0x70dc74: fn_0070dc74(c); return true;
    case 0x70dc7e: fn_0070dc7e(c); return true;
    case 0x70dc88: fn_0070dc88(c); return true;
    case 0x70dc98: fn_0070dc98(c); return true;
    case 0x70dca2: fn_0070dca2(c); return true;
    case 0x70dcb0: fn_0070dcb0(c); return true;
    case 0x70dcc0: fn_0070dcc0(c); return true;
    case 0x70dcca: fn_0070dcca(c); return true;
    case 0x70dccf: fn_0070dccf(c); return true;
    case 0x70dd10: fn_0070dd10(c); return true;
    case 0x70dd35: fn_0070dd35(c); return true;
    case 0x70dd40: fn_0070dd40(c); return true;
    case 0x70dd51: fn_0070dd51(c); return true;
    case 0x70dd5b: fn_0070dd5b(c); return true;
    case 0x70dd5f: fn_0070dd5f(c); return true;
    case 0x70dd63: fn_0070dd63(c); return true;
    case 0x70dd6b: fn_0070dd6b(c); return true;
    case 0x70dd73: fn_0070dd73(c); return true;
    case 0x70dd83: fn_0070dd83(c); return true;
    case 0x70dd85: fn_0070dd85(c); return true;
    case 0x70ddc0: fn_0070ddc0(c); return true;
    case 0x70ddf0: fn_0070ddf0(c); return true;
    case 0x70de05: fn_0070de05(c); return true;
    case 0x70de0e: fn_0070de0e(c); return true;
    case 0x70df70: fn_0070df70(c); return true;
    case 0x70df77: fn_0070df77(c); return true;
    case 0x70df84: fn_0070df84(c); return true;
    case 0x70df85: fn_0070df85(c); return true;
    case 0x70df90: fn_0070df90(c); return true;
    case 0x70dfb7: fn_0070dfb7(c); return true;
    case 0x70dfe0: fn_0070dfe0(c); return true;
    case 0x70e010: fn_0070e010(c); return true;
    case 0x70e025: fn_0070e025(c); return true;
    case 0x70e02e: fn_0070e02e(c); return true;
    case 0x70e050: fn_0070e050(c); return true;
    case 0x70e065: fn_0070e065(c); return true;
    case 0x70e083: fn_0070e083(c); return true;
    case 0x70e090: fn_0070e090(c); return true;
    case 0x70e0ba: fn_0070e0ba(c); return true;
    case 0x70e0c4: fn_0070e0c4(c); return true;
    case 0x70e0c5: fn_0070e0c5(c); return true;
    case 0x70e0cf: fn_0070e0cf(c); return true;
    case 0x70e0d0: fn_0070e0d0(c); return true;
    case 0x70e0dd: fn_0070e0dd(c); return true;
    case 0x70e0e4: fn_0070e0e4(c); return true;
    case 0x70e0ec: fn_0070e0ec(c); return true;
    case 0x70e0ed: fn_0070e0ed(c); return true;
    case 0x70e0ee: fn_0070e0ee(c); return true;
    case 0x70e103: fn_0070e103(c); return true;
    case 0x70e118: fn_0070e118(c); return true;
    case 0x70e121: fn_0070e121(c); return true;
    case 0x70e140: fn_0070e140(c); return true;
    case 0x70e147: fn_0070e147(c); return true;
    case 0x70e154: fn_0070e154(c); return true;
    case 0x70e15b: fn_0070e15b(c); return true;
    case 0x70e166: fn_0070e166(c); return true;
    case 0x70e175: fn_0070e175(c); return true;
    case 0x70e17c: fn_0070e17c(c); return true;
    case 0x70e182: fn_0070e182(c); return true;
    case 0x70e186: fn_0070e186(c); return true;
    case 0x70e187: fn_0070e187(c); return true;
    case 0x70e18f: fn_0070e18f(c); return true;
    case 0x70e1a7: fn_0070e1a7(c); return true;
    case 0x70e210: fn_0070e210(c); return true;
    case 0x70e21e: fn_0070e21e(c); return true;
    case 0x70e227: fn_0070e227(c); return true;
    case 0x70e232: fn_0070e232(c); return true;
    case 0x70e238: fn_0070e238(c); return true;
    case 0x70e23b: fn_0070e23b(c); return true;
    case 0x70e250: fn_0070e250(c); return true;
    case 0x70e25e: fn_0070e25e(c); return true;
    case 0x70e267: fn_0070e267(c); return true;
    case 0x70e272: fn_0070e272(c); return true;
    case 0x70e278: fn_0070e278(c); return true;
    case 0x70e27b: fn_0070e27b(c); return true;
    case 0x70e2d0: fn_0070e2d0(c); return true;
    case 0x70e2de: fn_0070e2de(c); return true;
    case 0x70e2e7: fn_0070e2e7(c); return true;
    case 0x70e2f2: fn_0070e2f2(c); return true;
    case 0x70e2f8: fn_0070e2f8(c); return true;
    case 0x70e2fb: fn_0070e2fb(c); return true;
    case 0x70e310: fn_0070e310(c); return true;
    case 0x70e318: fn_0070e318(c); return true;
    case 0x70e31f: fn_0070e31f(c); return true;
    case 0x70e325: fn_0070e325(c); return true;
    case 0x70e328: fn_0070e328(c); return true;
    case 0x70e330: fn_0070e330(c); return true;
    case 0x70e338: fn_0070e338(c); return true;
    case 0x70e33f: fn_0070e33f(c); return true;
    case 0x70e345: fn_0070e345(c); return true;
    case 0x70e348: fn_0070e348(c); return true;
    case 0x70e350: fn_0070e350(c); return true;
    case 0x70e35e: fn_0070e35e(c); return true;
    case 0x70e364: fn_0070e364(c); return true;
    case 0x70e37a: fn_0070e37a(c); return true;
    case 0x70e388: fn_0070e388(c); return true;
    case 0x70e392: fn_0070e392(c); return true;
    case 0x70e39d: fn_0070e39d(c); return true;
    case 0x70e3a0: fn_0070e3a0(c); return true;
    case 0x70e3c5: fn_0070e3c5(c); return true;
    case 0x70e3cf: fn_0070e3cf(c); return true;
    case 0x70e3ee: fn_0070e3ee(c); return true;
    case 0x70e3fa: fn_0070e3fa(c); return true;
    case 0x70e404: fn_0070e404(c); return true;
    case 0x70e408: fn_0070e408(c); return true;
    case 0x70e410: fn_0070e410(c); return true;
    case 0x70e430: fn_0070e430(c); return true;
    case 0x70e456: fn_0070e456(c); return true;
    case 0x70e46f: fn_0070e46f(c); return true;
    case 0x70e473: fn_0070e473(c); return true;
    case 0x70e477: fn_0070e477(c); return true;
    case 0x70e47c: fn_0070e47c(c); return true;
    case 0x70e484: fn_0070e484(c); return true;
    case 0x70e4a0: fn_0070e4a0(c); return true;
    case 0x70e4c6: fn_0070e4c6(c); return true;
    case 0x70e4d2: fn_0070e4d2(c); return true;
    case 0x70e4d9: fn_0070e4d9(c); return true;
    case 0x70e4f0: fn_0070e4f0(c); return true;
    case 0x70e517: fn_0070e517(c); return true;
    case 0x70e530: fn_0070e530(c); return true;
    case 0x70e534: fn_0070e534(c); return true;
    case 0x70e538: fn_0070e538(c); return true;
    case 0x70e53d: fn_0070e53d(c); return true;
    case 0x70e545: fn_0070e545(c); return true;
    case 0x70e562: fn_0070e562(c); return true;
    case 0x70e569: fn_0070e569(c); return true;
    case 0x70e572: fn_0070e572(c); return true;
    case 0x70e580: fn_0070e580(c); return true;
    case 0x70e592: fn_0070e592(c); return true;
    case 0x70e596: fn_0070e596(c); return true;
    case 0x70e59a: fn_0070e59a(c); return true;
    case 0x70e59f: fn_0070e59f(c); return true;
    case 0x70e5a7: fn_0070e5a7(c); return true;
    case 0x70e5c0: fn_0070e5c0(c); return true;
    case 0x70e5de: fn_0070e5de(c); return true;
    case 0x70e5ed: fn_0070e5ed(c); return true;
    case 0x70e5f4: fn_0070e5f4(c); return true;
    case 0x70e611: fn_0070e611(c); return true;
    case 0x70e625: fn_0070e625(c); return true;
    case 0x70e634: fn_0070e634(c); return true;
    case 0x70e656: fn_0070e656(c); return true;
    case 0x70e665: fn_0070e665(c); return true;
    case 0x70e682: fn_0070e682(c); return true;
    case 0x70e698: fn_0070e698(c); return true;
    case 0x70e6a0: fn_0070e6a0(c); return true;
    case 0x70e6bc: fn_0070e6bc(c); return true;
    case 0x70e6cb: fn_0070e6cb(c); return true;
    case 0x70e6dd: fn_0070e6dd(c); return true;
    case 0x70e6e4: fn_0070e6e4(c); return true;
    case 0x70e6e7: fn_0070e6e7(c); return true;
    case 0x70e6ed: fn_0070e6ed(c); return true;
    case 0x70e6f2: fn_0070e6f2(c); return true;
    case 0x70e6f6: fn_0070e6f6(c); return true;
    case 0x70e716: fn_0070e716(c); return true;
    case 0x70e726: fn_0070e726(c); return true;
    case 0x70e72e: fn_0070e72e(c); return true;
    case 0x70e73b: fn_0070e73b(c); return true;
    case 0x70e747: fn_0070e747(c); return true;
    case 0x70e74d: fn_0070e74d(c); return true;
    case 0x70e75b: fn_0070e75b(c); return true;
    case 0x70e77b: fn_0070e77b(c); return true;
    case 0x70e78b: fn_0070e78b(c); return true;
    case 0x70e793: fn_0070e793(c); return true;
    case 0x70e7b3: fn_0070e7b3(c); return true;
    case 0x70e7c3: fn_0070e7c3(c); return true;
    case 0x70e7ce: fn_0070e7ce(c); return true;
    case 0x70e7e1: fn_0070e7e1(c); return true;
    case 0x70e7f7: fn_0070e7f7(c); return true;
    case 0x70e7fe: fn_0070e7fe(c); return true;
    case 0x70e808: fn_0070e808(c); return true;
    case 0x70e80f: fn_0070e80f(c); return true;
    case 0x70e816: fn_0070e816(c); return true;
    case 0x70e822: fn_0070e822(c); return true;
    case 0x70e828: fn_0070e828(c); return true;
    case 0x70e833: fn_0070e833(c); return true;
    case 0x70e843: fn_0070e843(c); return true;
    case 0x70e84e: fn_0070e84e(c); return true;
    case 0x70e85e: fn_0070e85e(c); return true;
    case 0x70e869: fn_0070e869(c); return true;
    case 0x70e87c: fn_0070e87c(c); return true;
    case 0x70e87f: fn_0070e87f(c); return true;
    case 0x70e894: fn_0070e894(c); return true;
    case 0x70e8b0: fn_0070e8b0(c); return true;
    case 0x70e8ed: fn_0070e8ed(c); return true;
    case 0x70e902: fn_0070e902(c); return true;
    case 0x70e910: fn_0070e910(c); return true;
    case 0x70e911: fn_0070e911(c); return true;
    case 0x70e931: fn_0070e931(c); return true;
    case 0x70e93d: fn_0070e93d(c); return true;
    case 0x70e941: fn_0070e941(c); return true;
    case 0x70e94a: fn_0070e94a(c); return true;
    case 0x70e952: fn_0070e952(c); return true;
    case 0x70e95c: fn_0070e95c(c); return true;
    case 0x70e971: fn_0070e971(c); return true;
    case 0x70e97d: fn_0070e97d(c); return true;
    case 0x70e987: fn_0070e987(c); return true;
    case 0x70e98b: fn_0070e98b(c); return true;
    case 0x70e993: fn_0070e993(c); return true;
    case 0x70e9a0: fn_0070e9a0(c); return true;
    case 0x70e9a1: fn_0070e9a1(c); return true;
    case 0x70e9c0: fn_0070e9c0(c); return true;
    case 0x70e9fd: fn_0070e9fd(c); return true;
    case 0x70ea17: fn_0070ea17(c); return true;
    case 0x70ea2d: fn_0070ea2d(c); return true;
    case 0x70ea3e: fn_0070ea3e(c); return true;
    case 0x70ea40: fn_0070ea40(c); return true;
    case 0x70ea60: fn_0070ea60(c); return true;
    case 0x70ea67: fn_0070ea67(c); return true;
    case 0x70ea7a: fn_0070ea7a(c); return true;
    case 0x70ea86: fn_0070ea86(c); return true;
    case 0x70ea88: fn_0070ea88(c); return true;
    case 0x70ea8a: fn_0070ea8a(c); return true;
    case 0x70ea9a: fn_0070ea9a(c); return true;
    case 0x70eaa5: fn_0070eaa5(c); return true;
    case 0x70eaab: fn_0070eaab(c); return true;
    case 0x70eaaf: fn_0070eaaf(c); return true;
    case 0x70eab8: fn_0070eab8(c); return true;
    case 0x70eabe: fn_0070eabe(c); return true;
    case 0x70eac7: fn_0070eac7(c); return true;
    case 0x70eacb: fn_0070eacb(c); return true;
    case 0x70eade: fn_0070eade(c); return true;
    case 0x70eaf0: fn_0070eaf0(c); return true;
    case 0x70eb06: fn_0070eb06(c); return true;
    case 0x70eb16: fn_0070eb16(c); return true;
    case 0x70eb3a: fn_0070eb3a(c); return true;
    case 0x70eb5a: fn_0070eb5a(c); return true;
    case 0x70eb74: fn_0070eb74(c); return true;
    case 0x70eb98: fn_0070eb98(c); return true;
    case 0x70eba8: fn_0070eba8(c); return true;
    case 0x70ebc1: fn_0070ebc1(c); return true;
    case 0x70ebd0: fn_0070ebd0(c); return true;
    case 0x70ebd7: fn_0070ebd7(c); return true;
    case 0x70ebf9: fn_0070ebf9(c); return true;
    case 0x70ec14: fn_0070ec14(c); return true;
    case 0x70ec20: fn_0070ec20(c); return true;
    case 0x70ec27: fn_0070ec27(c); return true;
    case 0x70ec49: fn_0070ec49(c); return true;
    case 0x70ec64: fn_0070ec64(c); return true;
    case 0x70ec72: fn_0070ec72(c); return true;
    case 0x70ec79: fn_0070ec79(c); return true;
    case 0x70ec9b: fn_0070ec9b(c); return true;
    case 0x70ecb6: fn_0070ecb6(c); return true;
    case 0x70ecbd: fn_0070ecbd(c); return true;
    case 0x70ecd1: fn_0070ecd1(c); return true;
    case 0x70ece0: fn_0070ece0(c); return true;
    case 0x70ed11: fn_0070ed11(c); return true;
    case 0x70ed1e: fn_0070ed1e(c); return true;
    case 0x70ed20: fn_0070ed20(c); return true;
    case 0x70ed31: fn_0070ed31(c); return true;
    case 0x70ed3a: fn_0070ed3a(c); return true;
    case 0x70ed50: fn_0070ed50(c); return true;
    case 0x70ed68: fn_0070ed68(c); return true;
    case 0x70ed7b: fn_0070ed7b(c); return true;
    case 0x70ed8b: fn_0070ed8b(c); return true;
    case 0x70ed90: fn_0070ed90(c); return true;
    case 0x70ed9e: fn_0070ed9e(c); return true;
    case 0x70eda8: fn_0070eda8(c); return true;
    case 0x70edb5: fn_0070edb5(c); return true;
    case 0x70edc0: fn_0070edc0(c); return true;
    case 0x70edc4: fn_0070edc4(c); return true;
    case 0x70edcc: fn_0070edcc(c); return true;
    case 0x70edce: fn_0070edce(c); return true;
    case 0x70edd2: fn_0070edd2(c); return true;
    case 0x70edde: fn_0070edde(c); return true;
    case 0x70edec: fn_0070edec(c); return true;
    case 0x70edf9: fn_0070edf9(c); return true;
    case 0x70ee03: fn_0070ee03(c); return true;
    case 0x70ee16: fn_0070ee16(c); return true;
    case 0x70ee22: fn_0070ee22(c); return true;
    case 0x70ee30: fn_0070ee30(c); return true;
    case 0x70ee36: fn_0070ee36(c); return true;
    case 0x70ee46: fn_0070ee46(c); return true;
    case 0x70ee4a: fn_0070ee4a(c); return true;
    case 0x70ee55: fn_0070ee55(c); return true;
    case 0x70ee60: fn_0070ee60(c); return true;
    case 0x70ee93: fn_0070ee93(c); return true;
    case 0x70eea4: fn_0070eea4(c); return true;
    case 0x70eed3: fn_0070eed3(c); return true;
    case 0x70eee2: fn_0070eee2(c); return true;
    case 0x70eef0: fn_0070eef0(c); return true;
    case 0x70eefe: fn_0070eefe(c); return true;
    case 0x70ef04: fn_0070ef04(c); return true;
    case 0x70ef21: fn_0070ef21(c); return true;
    case 0x70ef4b: fn_0070ef4b(c); return true;
    case 0x70ef50: fn_0070ef50(c); return true;
    case 0x70ef5b: fn_0070ef5b(c); return true;
    case 0x70ef60: fn_0070ef60(c); return true;
    case 0x70ef86: fn_0070ef86(c); return true;
    case 0x70ef91: fn_0070ef91(c); return true;
    case 0x70ef99: fn_0070ef99(c); return true;
    case 0x70efbe: fn_0070efbe(c); return true;
    case 0x70efd3: fn_0070efd3(c); return true;
    case 0x70eff0: fn_0070eff0(c); return true;
    case 0x70f017: fn_0070f017(c); return true;
    case 0x70f03a: fn_0070f03a(c); return true;
    case 0x70f050: fn_0070f050(c); return true;
    case 0x70f05d: fn_0070f05d(c); return true;
    case 0x70f062: fn_0070f062(c); return true;
    case 0x70f069: fn_0070f069(c); return true;
    case 0x70f071: fn_0070f071(c); return true;
    case 0x70f079: fn_0070f079(c); return true;
    case 0x70f099: fn_0070f099(c); return true;
    case 0x70f0a4: fn_0070f0a4(c); return true;
    case 0x70f0bf: fn_0070f0bf(c); return true;
    case 0x70f0c2: fn_0070f0c2(c); return true;
    case 0x70f0d0: fn_0070f0d0(c); return true;
    case 0x70f0d8: fn_0070f0d8(c); return true;
    case 0x70f0df: fn_0070f0df(c); return true;
    case 0x70f0e5: fn_0070f0e5(c); return true;
    case 0x70f0e8: fn_0070f0e8(c); return true;
    case 0x70f0f0: fn_0070f0f0(c); return true;
    case 0x70f1fe: fn_0070f1fe(c); return true;
    case 0x70f297: fn_0070f297(c); return true;
    case 0x70f29b: fn_0070f29b(c); return true;
    case 0x70f2a5: fn_0070f2a5(c); return true;
    case 0x70f2a9: fn_0070f2a9(c); return true;
    case 0x70f2ad: fn_0070f2ad(c); return true;
    case 0x70f2b5: fn_0070f2b5(c); return true;
    case 0x70f2bf: fn_0070f2bf(c); return true;
    case 0x70f2c9: fn_0070f2c9(c); return true;
    case 0x70f2da: fn_0070f2da(c); return true;
    case 0x70f310: fn_0070f310(c); return true;
    case 0x70f346: fn_0070f346(c); return true;
    case 0x70f34c: fn_0070f34c(c); return true;
    case 0x70f356: fn_0070f356(c); return true;
    case 0x70f35c: fn_0070f35c(c); return true;
    case 0x70f364: fn_0070f364(c); return true;
    case 0x70f374: fn_0070f374(c); return true;
    case 0x70f37a: fn_0070f37a(c); return true;
    case 0x70f37e: fn_0070f37e(c); return true;
    case 0x70f382: fn_0070f382(c); return true;
    case 0x70f38a: fn_0070f38a(c); return true;
    case 0x70f394: fn_0070f394(c); return true;
    case 0x70f39e: fn_0070f39e(c); return true;
    case 0x70f3a4: fn_0070f3a4(c); return true;
    case 0x70f3ae: fn_0070f3ae(c); return true;
    case 0x70f3b4: fn_0070f3b4(c); return true;
    case 0x70f3c3: fn_0070f3c3(c); return true;
    case 0x70f3c9: fn_0070f3c9(c); return true;
    case 0x70f3cd: fn_0070f3cd(c); return true;
    case 0x70f3d1: fn_0070f3d1(c); return true;
    case 0x70f3d9: fn_0070f3d9(c); return true;
    case 0x70f3e9: fn_0070f3e9(c); return true;
    case 0x70f3f5: fn_0070f3f5(c); return true;
    case 0x70f401: fn_0070f401(c); return true;
    case 0x70f41e: fn_0070f41e(c); return true;
    case 0x70f432: fn_0070f432(c); return true;
    case 0x70f438: fn_0070f438(c); return true;
    case 0x70f43b: fn_0070f43b(c); return true;
    case 0x70f451: fn_0070f451(c); return true;
    case 0x70f465: fn_0070f465(c); return true;
    case 0x70f46b: fn_0070f46b(c); return true;
    case 0x70f46e: fn_0070f46e(c); return true;
    case 0x70f484: fn_0070f484(c); return true;
    case 0x70f4a0: fn_0070f4a0(c); return true;
    case 0x70f4c6: fn_0070f4c6(c); return true;
    case 0x70f4d0: fn_0070f4d0(c); return true;
    case 0x70f4ee: fn_0070f4ee(c); return true;
    case 0x70f4fb: fn_0070f4fb(c); return true;
    case 0x70f508: fn_0070f508(c); return true;
    case 0x70f514: fn_0070f514(c); return true;
    case 0x70f51e: fn_0070f51e(c); return true;
    case 0x70f522: fn_0070f522(c); return true;
    case 0x70f52a: fn_0070f52a(c); return true;
    case 0x70f540: fn_0070f540(c); return true;
    case 0x70f571: fn_0070f571(c); return true;
    case 0x70f575: fn_0070f575(c); return true;
    case 0x70f58b: fn_0070f58b(c); return true;
    case 0x70f59a: fn_0070f59a(c); return true;
    case 0x70f5a2: fn_0070f5a2(c); return true;
    case 0x70f5ac: fn_0070f5ac(c); return true;
    case 0x70f5ca: fn_0070f5ca(c); return true;
    case 0x70f5d7: fn_0070f5d7(c); return true;
    case 0x70f5e4: fn_0070f5e4(c); return true;
    case 0x70f5f0: fn_0070f5f0(c); return true;
    case 0x70f5fa: fn_0070f5fa(c); return true;
    case 0x70f5fe: fn_0070f5fe(c); return true;
    case 0x70f606: fn_0070f606(c); return true;
    case 0x70f620: fn_0070f620(c); return true;
    case 0x70f661: fn_0070f661(c); return true;
    case 0x70f66f: fn_0070f66f(c); return true;
    case 0x70f681: fn_0070f681(c); return true;
    case 0x70f683: fn_0070f683(c); return true;
    case 0x70f6a3: fn_0070f6a3(c); return true;
    case 0x70f6c6: fn_0070f6c6(c); return true;
    case 0x70f6e3: fn_0070f6e3(c); return true;
    case 0x70f6eb: fn_0070f6eb(c); return true;
    case 0x70f6f8: fn_0070f6f8(c); return true;
    case 0x70f70e: fn_0070f70e(c); return true;
    case 0x70f714: fn_0070f714(c); return true;
    case 0x70f734: fn_0070f734(c); return true;
    case 0x70f740: fn_0070f740(c); return true;
    case 0x70f74a: fn_0070f74a(c); return true;
    case 0x70f754: fn_0070f754(c); return true;
    case 0x70f767: fn_0070f767(c); return true;
    case 0x70f774: fn_0070f774(c); return true;
    case 0x70f781: fn_0070f781(c); return true;
    case 0x70f790: fn_0070f790(c); return true;
    case 0x70f79a: fn_0070f79a(c); return true;
    case 0x70f79e: fn_0070f79e(c); return true;
    case 0x70f7a6: fn_0070f7a6(c); return true;
    case 0x70f7c1: fn_0070f7c1(c); return true;
    case 0x70f7c7: fn_0070f7c7(c); return true;
    case 0x70f7cc: fn_0070f7cc(c); return true;
    case 0x70f7e5: fn_0070f7e5(c); return true;
    case 0x70f7f1: fn_0070f7f1(c); return true;
    case 0x70f7f7: fn_0070f7f7(c); return true;
    case 0x70f800: fn_0070f800(c); return true;
    case 0x70f828: fn_0070f828(c); return true;
    case 0x70f83d: fn_0070f83d(c); return true;
    case 0x70f841: fn_0070f841(c); return true;
    case 0x70f84d: fn_0070f84d(c); return true;
    case 0x70f865: fn_0070f865(c); return true;
    case 0x70f86a: fn_0070f86a(c); return true;
    case 0x70f874: fn_0070f874(c); return true;
    case 0x70f87e: fn_0070f87e(c); return true;
    case 0x70f8a1: fn_0070f8a1(c); return true;
    case 0x70f8ae: fn_0070f8ae(c); return true;
    case 0x70f8bb: fn_0070f8bb(c); return true;
    case 0x70f8cc: fn_0070f8cc(c); return true;
    case 0x70f8d6: fn_0070f8d6(c); return true;
    case 0x70f8da: fn_0070f8da(c); return true;
    case 0x70f8e2: fn_0070f8e2(c); return true;
    case 0x70f8ea: fn_0070f8ea(c); return true;
    case 0x70f910: fn_0070f910(c); return true;
    case 0x70f918: fn_0070f918(c); return true;
    case 0x70f91c: fn_0070f91c(c); return true;
    case 0x70f91e: fn_0070f91e(c); return true;
    case 0x70f93b: fn_0070f93b(c); return true;
    case 0x70f94b: fn_0070f94b(c); return true;
    case 0x70f952: fn_0070f952(c); return true;
    case 0x70f956: fn_0070f956(c); return true;
    case 0x70f95a: fn_0070f95a(c); return true;
    case 0x70f966: fn_0070f966(c); return true;
    case 0x70f96d: fn_0070f96d(c); return true;
    case 0x70f97e: fn_0070f97e(c); return true;
    case 0x70f980: fn_0070f980(c); return true;
    case 0x70f98f: fn_0070f98f(c); return true;
    case 0x70f994: fn_0070f994(c); return true;
    case 0x70f9a9: fn_0070f9a9(c); return true;
    case 0x70f9ad: fn_0070f9ad(c); return true;
    case 0x70f9c2: fn_0070f9c2(c); return true;
    case 0x70f9c4: fn_0070f9c4(c); return true;
    case 0x70f9cb: fn_0070f9cb(c); return true;
    case 0x70f9cf: fn_0070f9cf(c); return true;
    case 0x70f9e2: fn_0070f9e2(c); return true;
    case 0x70f9e9: fn_0070f9e9(c); return true;
    case 0x70f9f1: fn_0070f9f1(c); return true;
    case 0x70fa00: fn_0070fa00(c); return true;
    case 0x70fa15: fn_0070fa15(c); return true;
    case 0x70fa2a: fn_0070fa2a(c); return true;
    case 0x70fa3d: fn_0070fa3d(c); return true;
    case 0x70fa3f: fn_0070fa3f(c); return true;
    case 0x70fa46: fn_0070fa46(c); return true;
    case 0x70fa4d: fn_0070fa4d(c); return true;
    case 0x70fa52: fn_0070fa52(c); return true;
    case 0x70fa5a: fn_0070fa5a(c); return true;
    case 0x70fa60: fn_0070fa60(c); return true;
    case 0x70fa68: fn_0070fa68(c); return true;
    case 0x70fa7d: fn_0070fa7d(c); return true;
    case 0x70fa92: fn_0070fa92(c); return true;
    case 0x70faa5: fn_0070faa5(c); return true;
    case 0x70fab0: fn_0070fab0(c); return true;
    case 0x70fabb: fn_0070fabb(c); return true;
    case 0x70fac1: fn_0070fac1(c); return true;
    case 0x70fad7: fn_0070fad7(c); return true;
    case 0x70faf7: fn_0070faf7(c); return true;
    case 0x70fafd: fn_0070fafd(c); return true;
    case 0x70fb08: fn_0070fb08(c); return true;
    case 0x70fb0f: fn_0070fb0f(c); return true;
    case 0x70fb13: fn_0070fb13(c); return true;
    case 0x70fb28: fn_0070fb28(c); return true;
    case 0x70fb34: fn_0070fb34(c); return true;
    case 0x70fb40: fn_0070fb40(c); return true;
    case 0x70fb4d: fn_0070fb4d(c); return true;
    case 0x70fb55: fn_0070fb55(c); return true;
    case 0x70fb5f: fn_0070fb5f(c); return true;
    case 0x70fb63: fn_0070fb63(c); return true;
    case 0x70fb6c: fn_0070fb6c(c); return true;
    case 0x70fb75: fn_0070fb75(c); return true;
    case 0x70fb80: fn_0070fb80(c); return true;
    case 0x70fb82: fn_0070fb82(c); return true;
    case 0x70fb8f: fn_0070fb8f(c); return true;
    case 0x70fb96: fn_0070fb96(c); return true;
    case 0x70fba1: fn_0070fba1(c); return true;
    case 0x70fba7: fn_0070fba7(c); return true;
    case 0x70fbbd: fn_0070fbbd(c); return true;
    case 0x70fbdd: fn_0070fbdd(c); return true;
    case 0x70fbe3: fn_0070fbe3(c); return true;
    case 0x70fbee: fn_0070fbee(c); return true;
    case 0x70fc00: fn_0070fc00(c); return true;
    case 0x70fc10: fn_0070fc10(c); return true;
    case 0x70fc70: fn_0070fc70(c); return true;
    case 0x70fc91: fn_0070fc91(c); return true;
    case 0x70fca4: fn_0070fca4(c); return true;
    case 0x70fcbf: fn_0070fcbf(c); return true;
    case 0x70fce9: fn_0070fce9(c); return true;
    case 0x70fceb: fn_0070fceb(c); return true;
    case 0x70fd00: fn_0070fd00(c); return true;
    case 0x70fd07: fn_0070fd07(c); return true;
    case 0x70fd38: fn_0070fd38(c); return true;
    case 0x70fd50: fn_0070fd50(c); return true;
    case 0x70fd58: fn_0070fd58(c); return true;
    case 0x70fd5f: fn_0070fd5f(c); return true;
    case 0x70fd65: fn_0070fd65(c); return true;
    case 0x70fd68: fn_0070fd68(c); return true;
    case 0x70fd70: fn_0070fd70(c); return true;
    case 0x70fdae: fn_0070fdae(c); return true;
    case 0x70fddb: fn_0070fddb(c); return true;
    case 0x70fde0: fn_0070fde0(c); return true;
    case 0x70fdee: fn_0070fdee(c); return true;
    case 0x70fdff: fn_0070fdff(c); return true;
    case 0x70fe03: fn_0070fe03(c); return true;
    case 0x70fe12: fn_0070fe12(c); return true;
    case 0x70fe1d: fn_0070fe1d(c); return true;
    case 0x70fe31: fn_0070fe31(c); return true;
    case 0x70fe44: fn_0070fe44(c); return true;
    case 0x70fe50: fn_0070fe50(c); return true;
    case 0x70fe59: fn_0070fe59(c); return true;
    case 0x70fe5e: fn_0070fe5e(c); return true;
    case 0x70fe60: fn_0070fe60(c); return true;
    case 0x70fe64: fn_0070fe64(c); return true;
    case 0x70fe71: fn_0070fe71(c); return true;
    case 0x70fe7d: fn_0070fe7d(c); return true;
    case 0x70fe86: fn_0070fe86(c); return true;
    case 0x70fe90: fn_0070fe90(c); return true;
    case 0x70fe9b: fn_0070fe9b(c); return true;
    case 0x70fea0: fn_0070fea0(c); return true;
    case 0x70fea2: fn_0070fea2(c); return true;
    case 0x70fea6: fn_0070fea6(c); return true;
    case 0x70feb0: fn_0070feb0(c); return true;
    case 0x70fed0: fn_0070fed0(c); return true;
    case 0x70fedc: fn_0070fedc(c); return true;
    case 0x70fee0: fn_0070fee0(c); return true;
    case 0x70feeb: fn_0070feeb(c); return true;
    case 0x70fef5: fn_0070fef5(c); return true;
    case 0x70fefb: fn_0070fefb(c); return true;
    case 0x70ff0e: fn_0070ff0e(c); return true;
    case 0x70ff10: fn_0070ff10(c); return true;
    case 0x70ff1e: fn_0070ff1e(c); return true;
    case 0x70ff2c: fn_0070ff2c(c); return true;
    case 0x70ff37: fn_0070ff37(c); return true;
    case 0x70ff47: fn_0070ff47(c); return true;
    case 0x70ff4b: fn_0070ff4b(c); return true;
    case 0x70ff51: fn_0070ff51(c); return true;
    case 0x70ff53: fn_0070ff53(c); return true;
    case 0x70ff5b: fn_0070ff5b(c); return true;
    case 0x70ff62: fn_0070ff62(c); return true;
    case 0x70ff6c: fn_0070ff6c(c); return true;
    case 0x70ff8c: fn_0070ff8c(c); return true;
    case 0x70ff9e: fn_0070ff9e(c); return true;
    case 0x70ffaf: fn_0070ffaf(c); return true;
    case 0x70ffd0: fn_0070ffd0(c); return true;
    case 0x70ffd9: fn_0070ffd9(c); return true;
    case 0x70ffe0: fn_0070ffe0(c); return true;
    case 0x70ffe7: fn_0070ffe7(c); return true;
    case 0x70ffee: fn_0070ffee(c); return true;
    case 0x70fff5: fn_0070fff5(c); return true;
    default: return false;
    }
}
